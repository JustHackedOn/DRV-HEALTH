//! Capture files: the reproducible hand-off between a platform probe and the
//! parsers.
//!
//! A capture is plain JSON. It contains the exact bytes a probe read, plus the
//! host and tool metadata needed to interpret them. Captures are what CI and
//! golden tests replay; no test needs real hardware.

#![forbid(unsafe_code)]

use std::fs;
use std::path::{Path, PathBuf};

use hds_core::{BusKind, DriveIdentity, HdsError, HostInfo, Result};
use hds_smart::raw::{AtaRaw, HdsRaw, RawDriveData};
use hds_smart::{
    parse_dat_snapshot, parse_hdd_snapshot, parse_hdi_identify, parse_hds_scsi_identity,
};
use serde::{Deserialize, Serialize};
use time::OffsetDateTime;

pub const CAPTURE_SCHEMA_VERSION: u16 = 1;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct Capture {
    pub schema_version: u16,
    #[serde(with = "time::serde::rfc3339")]
    pub created_at: OffsetDateTime,
    pub host: HostInfo,
    pub tool: String,
    pub drives: Vec<RawDriveData>,
}

impl Capture {
    pub fn new(host: HostInfo) -> Self {
        Self {
            schema_version: CAPTURE_SCHEMA_VERSION,
            created_at: OffsetDateTime::now_utc(),
            host,
            tool: format!("hds-rs {}", env!("CARGO_PKG_VERSION")),
            drives: Vec::new(),
        }
    }

    pub fn push(&mut self, drive: RawDriveData) {
        self.drives.push(drive);
    }

    pub fn is_empty(&self) -> bool {
        self.drives.is_empty()
    }

    pub fn to_json_pretty(&self) -> Result<String> {
        serde_json::to_string_pretty(self).map_err(|error| HdsError::Other(error.to_string()))
    }

    pub fn from_json(text: &str) -> Result<Self> {
        let capture: Self =
            serde_json::from_str(text).map_err(|error| HdsError::Parse(error.to_string()))?;
        if capture.schema_version > CAPTURE_SCHEMA_VERSION {
            return Err(HdsError::Unsupported(format!(
                "capture schema {} is newer than supported schema {}",
                capture.schema_version, CAPTURE_SCHEMA_VERSION
            )));
        }
        Ok(capture)
    }

    pub fn save(&self, path: impl AsRef<Path>) -> Result<()> {
        let path = path.as_ref();
        if let Some(parent) = path.parent() {
            if !parent.as_os_str().is_empty() {
                fs::create_dir_all(parent)
                    .map_err(|error| HdsError::from_io(parent.display().to_string(), error))?;
            }
        }
        fs::write(path, self.to_json_pretty()?)
            .map_err(|error| HdsError::from_io(path.display().to_string(), error))
    }

    pub fn load(path: impl AsRef<Path>) -> Result<Self> {
        let path = path.as_ref();
        let text = fs::read_to_string(path)
            .map_err(|error| HdsError::from_io(path.display().to_string(), error))?;
        Self::from_json(&text)
    }
}

#[derive(Debug, Default)]
struct Group {
    base: String,
    hdd: Option<PathBuf>,
    dat: Option<PathBuf>,
    hdi: Option<PathBuf>,
    scsi_hdi: Option<PathBuf>,
}

fn collect_files(dir: &Path, out: &mut Vec<PathBuf>) -> Result<()> {
    let entries =
        fs::read_dir(dir).map_err(|error| HdsError::from_io(dir.display().to_string(), error))?;
    for entry in entries {
        let entry = entry.map_err(|error| HdsError::from_io(dir.display().to_string(), error))?;
        let path = entry.path();
        let file_type = entry
            .file_type()
            .map_err(|error| HdsError::from_io(path.display().to_string(), error))?;
        if file_type.is_dir() {
            collect_files(&path, out)?;
        } else if file_type.is_file() {
            out.push(path);
        }
    }
    Ok(())
}

fn group_hds_files(dir: &Path) -> Result<Vec<Group>> {
    let mut files = Vec::new();
    collect_files(dir, &mut files)?;

    let mut groups: Vec<Group> = Vec::new();
    for path in files {
        let Some(extension) = path.extension().and_then(|value| value.to_str()) else {
            continue;
        };
        let extension = extension.to_ascii_lowercase();
        let Some(stem) = path.file_stem().and_then(|value| value.to_str()) else {
            continue;
        };

        let (base, is_scsi) = if extension == "hdi" {
            match stem.strip_suffix("_scsi") {
                Some(base) => (base.to_string(), true),
                None => (stem.to_string(), false),
            }
        } else {
            (stem.to_string(), false)
        };

        let group = if let Some(group) = groups.iter_mut().find(|group| group.base == base) {
            group
        } else {
            groups.push(Group {
                base: base.clone(),
                ..Group::default()
            });
            groups.last_mut().expect("just pushed")
        };

        match extension.as_str() {
            "hdd" => group.hdd = Some(path),
            "dat" => group.dat = Some(path),
            "hdi" if is_scsi => group.scsi_hdi = Some(path),
            "hdi" => group.hdi = Some(path),
            _ => {}
        }
    }

    groups.retain(|group| group.hdd.is_some() || group.dat.is_some());
    groups.sort_by(|left, right| left.base.cmp(&right.base));
    Ok(groups)
}

fn read_file(path: &Path) -> Result<Vec<u8>> {
    fs::read(path).map_err(|error| HdsError::from_io(path.display().to_string(), error))
}

fn parse_smart_table(
    group: &Group,
    warnings: &mut Vec<hds_core::Warning>,
) -> (Vec<hds_core::SmartAttribute>, &'static str) {
    let mut attributes = Vec::new();
    let mut source = "hds:unknown";

    if let Some(path) = &group.hdd {
        match read_file(path) {
            Ok(data) => match parse_hdd_snapshot(&data) {
                Ok(parsed) => {
                    attributes = parsed;
                    source = "hds:.hdd";
                }
                Err(error) => warnings.push(hds_core::Warning::warn(
                    "hds_hdd_parse",
                    format!("{}: {error}", path.display()),
                )),
            },
            Err(error) => warnings.push(hds_core::Warning::warn("hds_hdd_read", error.to_string())),
        }
    }

    if attributes.is_empty() {
        if let Some(path) = &group.dat {
            match read_file(path) {
                Ok(data) => match parse_dat_snapshot(&data) {
                    Ok(parsed) => {
                        attributes = parsed;
                        source = "hds:.dat";
                    }
                    Err(error) => warnings.push(hds_core::Warning::warn(
                        "hds_dat_parse",
                        format!("{}: {error}", path.display()),
                    )),
                },
                Err(error) => {
                    warnings.push(hds_core::Warning::warn("hds_dat_read", error.to_string()));
                }
            }
        }
    }

    (attributes, source)
}

fn apply_ata_identity(
    group: &Group,
    identity: &mut DriveIdentity,
    warnings: &mut Vec<hds_core::Warning>,
) -> Option<AtaRaw> {
    let path = group.hdi.as_ref()?;
    let data = match read_file(path) {
        Ok(data) => data,
        Err(error) => {
            warnings.push(hds_core::Warning::warn("hds_hdi_read", error.to_string()));
            return None;
        }
    };
    let identify = match parse_hdi_identify(&data) {
        Ok(identify) => identify,
        Err(error) => {
            warnings.push(hds_core::Warning::warn(
                "hds_hdi_parse",
                format!("{}: {error}", path.display()),
            ));
            return None;
        }
    };

    let capacity_bytes = identify.capacity_bytes();
    let logical_sector_size = identify.logical_sector_size;
    let physical_sector_size = identify.physical_sector_size;
    let rotation_rpm = identify.rotation_rpm;
    let is_ssd = identify.is_ssd;

    identity.model = identify.model.unwrap_or_else(|| group.base.clone());
    identity.serial = identify.serial;
    identity.firmware = identify.firmware;
    identity.wwn = identify.wwn;
    identity.transfer = identify.transfer;
    identity.capacity_bytes = capacity_bytes;
    identity.logical_sector_size = Some(logical_sector_size);
    identity.physical_sector_size = Some(physical_sector_size);
    identity.rotation_rpm = rotation_rpm;
    identity.is_ssd = is_ssd;
    identity.bus = BusKind::Sata;
    identity.smart_capable = true;
    identity.smart_enabled = true;

    Some(AtaRaw {
        identify: Some(data),
        ..AtaRaw::default()
    })
}

fn apply_scsi_identity(
    group: &Group,
    identity: &mut DriveIdentity,
    warnings: &mut Vec<hds_core::Warning>,
) {
    let Some(path) = &group.scsi_hdi else {
        return;
    };
    let data = match read_file(path) {
        Ok(data) => data,
        Err(error) => {
            warnings.push(hds_core::Warning::warn(
                "hds_scsi_hdi_read",
                error.to_string(),
            ));
            return;
        }
    };
    match parse_hds_scsi_identity(&data) {
        Ok(scsi) => {
            identity.model = scsi.model;
            identity.vendor = scsi.vendor;
            identity.product = scsi.product;
            identity.revision = scsi.revision;
            identity.bus = BusKind::Scsi;
        }
        Err(error) => warnings.push(hds_core::Warning::warn(
            "hds_scsi_hdi_parse",
            format!("{}: {error}", path.display()),
        )),
    }
}

fn import_group(group: &Group) -> RawDriveData {
    let mut warnings = Vec::new();
    let mut identity = DriveIdentity::default();

    let (mut attributes, source) = parse_smart_table(group, &mut warnings);
    let ata = apply_ata_identity(group, &mut identity, &mut warnings);

    if identity.model.is_empty() || identity.model == "Unknown" {
        apply_scsi_identity(group, &mut identity, &mut warnings);
    }

    if identity.model.is_empty() || identity.model == "Unknown" {
        identity.model.clone_from(&group.base);
        identity.bus = BusKind::Unknown;
        warnings.push(hds_core::Warning::warn(
            "hds_identity_unknown",
            format!("No .hdi identity file for {}", group.base),
        ));
    }

    identity.stable_id = hds_core::id::stable_drive_id(
        &identity.model,
        identity.serial.as_deref(),
        identity.wwn.as_deref(),
        identity.capacity_bytes,
    );
    identity.os_path = format!("hds://{}", group.base);

    if identity.power_on_hours.is_none() {
        identity.power_on_hours = attributes
            .iter()
            .find(|attr| attr.id == 9)
            .map(hds_core::SmartAttribute::raw_u64);
    }

    // Keep the parsed table as the authoritative payload. Re-encoding it into
    // a fake 512-byte SMART page would lose the .dat status codes.
    let mut raw = RawDriveData::new(identity);
    if attributes.is_empty() {
        raw.warnings.push(hds_core::Warning::warn(
            "hds_no_smart",
            format!("{} has no usable SMART table", group.base),
        ));
    } else {
        attributes.shrink_to_fit();
        raw.hds = Some(HdsRaw {
            attributes,
            source: source.to_string(),
        });
    }
    raw.ata = ata;
    raw.warnings.extend(warnings);
    raw
}

/// Import an HDS installation/data folder into a replayable capture.
pub fn import_hds_dir(dir: impl AsRef<Path>) -> Result<Capture> {
    let dir = dir.as_ref();
    if !dir.is_dir() {
        return Err(HdsError::InvalidArgument(format!(
            "{} is not a directory",
            dir.display()
        )));
    }

    let mut capture = Capture::new(HostInfo {
        os: std::env::consts::OS.to_string(),
        arch: std::env::consts::ARCH.to_string(),
        elevated: false,
        hostname: None,
    });

    for group in group_hds_files(dir)? {
        capture.push(import_group(&group));
    }

    if capture.is_empty() {
        return Err(HdsError::InvalidArgument(format!(
            "no .hdd or .dat files found under {}",
            dir.display()
        )));
    }
    Ok(capture)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn fixture_dir() -> PathBuf {
        Path::new(env!("CARGO_MANIFEST_DIR")).join("../../fixtures/hds")
    }

    #[test]
    fn import_real_hds_folder() {
        let capture = import_hds_dir(fixture_dir()).unwrap();
        assert!(!capture.is_empty());
        assert_eq!(capture.schema_version, CAPTURE_SCHEMA_VERSION);

        let st500 = capture
            .drives
            .iter()
            .find(|drive| drive.identity.model.contains("ST500LM021"))
            .expect("ST500LM021 fixture");
        assert_eq!(st500.identity.serial.as_deref(), Some("W62D6F0R"));
        assert_eq!(st500.identity.bus, BusKind::Sata);
        let hds = st500.hds.as_ref().unwrap();
        let attr9 = hds.attributes.iter().find(|attr| attr.id == 9).unwrap();
        assert_eq!(attr9.raw_u64(), 0x44f6);
        assert_eq!(
            hds.attributes.iter().find(|a| a.id == 5).unwrap().threshold,
            36
        );
        assert!(st500.ata.as_ref().unwrap().identify.is_some());
    }

    #[test]
    fn import_scsi_identity() {
        let capture = import_hds_dir(fixture_dir()).unwrap();
        let scsi = capture
            .drives
            .iter()
            .find(|drive| drive.identity.bus == BusKind::Scsi)
            .expect("SCSI fixture");
        assert_ne!(scsi.identity.model, "");
    }

    #[test]
    fn capture_json_round_trip() {
        let capture = import_hds_dir(fixture_dir()).unwrap();
        let json = capture.to_json_pretty().unwrap();
        let again = Capture::from_json(&json).unwrap();
        assert_eq!(again.drives.len(), capture.drives.len());
        assert_eq!(
            again.drives[0].identity.model,
            capture.drives[0].identity.model
        );
    }

    #[test]
    fn newer_schema_is_rejected() {
        let mut capture = Capture::new(HostInfo::current());
        capture.schema_version = CAPTURE_SCHEMA_VERSION + 1;
        let json = serde_json::to_string(&capture).unwrap();
        assert!(Capture::from_json(&json).is_err());
    }

    #[test]
    fn missing_directory_is_an_error() {
        assert!(import_hds_dir("this/does/not/exist").is_err());
    }
}
