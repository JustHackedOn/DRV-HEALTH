//! SMART / ATA / `NVMe` / SCSI parsers and the raw-to-snapshot pipeline.
//!
//! Platform probes collect bytes; this crate turns them into the normalized
//! [`hds_core::DriveSnapshot`] model. Every parser is total over its input and
//! reports malformed data as an error or a warning, never a panic.

#![forbid(unsafe_code)]

pub mod ata;
pub mod catalog;
pub mod hds_snapshot;
pub mod nvme;
pub mod quirks;
pub mod raw;
pub mod scsi;

use hds_core::{BusKind, DriveIdentity, DriveSnapshot, HostInfo, SmartData, Warning};

pub use ata::{attribute_status, parse_identify, parse_smart_page, parse_thresholds, AtaIdentify};
pub use hds_snapshot::{
    dat_record_text, parse_dat_snapshot, parse_hdd_snapshot, parse_hdd_snapshots,
    parse_hdi_identify, parse_hds_scsi_identity, HdsScsiIdentity,
};
pub use nvme::{parse_identify_controller, parse_smart_log, NvmeIdentify};
pub use raw::{AtaRaw, HdsRaw, NvmeRaw, RawDriveData, ScsiRaw, ScsiRawPage};
pub use scsi::{parse_inquiry, parse_log_sense, parse_scsi_health, parse_vpd};

#[derive(Debug, thiserror::Error)]
pub enum SmartError {
    #[error("buffer too short: need {need} bytes, got {got}")]
    TooShort { need: usize, got: usize },

    #[error("invalid data: {0}")]
    Invalid(String),

    #[error(transparent)]
    Core(#[from] hds_core::HdsError),
}

pub type SmartResult<T> = std::result::Result<T, SmartError>;

/// Turn raw platform payloads into a normalized snapshot.
///
/// Parser failures become warnings on the snapshot. This function never fails:
/// a drive with unreadable SMART data is still a valid (but unhealthy-looking)
/// result, and the caller can decide what to do.
pub fn parse_raw(raw: &RawDriveData, host: HostInfo) -> DriveSnapshot {
    let mut identity = raw.identity.clone();
    let mut warnings = raw.warnings.clone();
    let mut snapshot = DriveSnapshot::new(identity.clone(), host);

    if let Some(hds) = &raw.hds {
        if hds.attributes.is_empty() {
            warnings.push(Warning::warn(
                "hds_import_empty",
                format!("{} contained no SMART attributes.", hds.source),
            ));
        } else {
            snapshot.smart = Some(SmartData {
                revision: 0,
                attributes: hds.attributes.clone(),
                ..SmartData::default()
            });
            identity.smart_capable = true;
            identity.smart_enabled = true;
            if identity.power_on_hours.is_none() {
                identity.power_on_hours =
                    snapshot.smart.as_ref().and_then(SmartData::power_on_hours);
            }
        }
    }

    if let Some(ata) = &raw.ata {
        warnings.extend(ata.warnings.iter().cloned());
        parse_ata(ata, &mut identity, &mut snapshot, &mut warnings);
    }

    if let Some(nvme) = &raw.nvme {
        warnings.extend(nvme.warnings.iter().cloned());
        parse_nvme(nvme, &mut identity, &mut snapshot, &mut warnings);
    }

    if let Some(scsi) = &raw.scsi {
        warnings.extend(scsi.warnings.iter().cloned());
        parse_scsi(scsi, &mut identity, &mut snapshot, &mut warnings);
    }

    if !raw.has_payload() {
        warnings.push(Warning::warn(
            "no_smart_payload",
            "No ATA/NVMe/SCSI payload was captured for this drive.",
        ));
    }

    if identity.stable_id.is_empty() {
        identity.stable_id = hds_core::id::stable_drive_id(
            &identity.model,
            identity.serial.as_deref(),
            identity.wwn.as_deref(),
            identity.capacity_bytes,
        );
    }

    if identity.power_on_hours.is_none() {
        identity.power_on_hours = snapshot.power_on_hours();
    }

    apply_temperature_fallback(&mut snapshot, &mut warnings);

    snapshot.identity = identity;
    snapshot.warnings = warnings;
    snapshot
}

fn parse_ata(
    ata: &AtaRaw,
    identity: &mut DriveIdentity,
    snapshot: &mut DriveSnapshot,
    warnings: &mut Vec<Warning>,
) {
    if let Some(data) = &ata.identify {
        match parse_identify(data) {
            Ok(identify) => merge_ata_identity(identity, &identify),
            Err(error) => warnings.push(Warning::warn(
                "ata_identify_parse",
                format!("Could not parse ATA IDENTIFY: {error}"),
            )),
        }
    }

    let page = ata
        .smart
        .as_ref()
        .and_then(|data| match parse_smart_page(data) {
            Ok(page) => Some(page),
            Err(error) => {
                warnings.push(Warning::warn(
                    "ata_smart_parse",
                    format!("Could not parse SMART data page: {error}"),
                ));
                None
            }
        });

    let thresholds = ata
        .thresholds
        .as_ref()
        .and_then(|data| match parse_thresholds(data) {
            Ok(thresholds) => Some(thresholds),
            Err(error) => {
                warnings.push(Warning::warn(
                    "ata_threshold_parse",
                    format!("Could not parse SMART threshold page: {error}"),
                ));
                None
            }
        })
        .unwrap_or_default();

    if let Some(page) = page {
        let attributes = ata::merge_attributes(&page, &thresholds);
        snapshot.smart = Some(SmartData {
            revision: page.revision,
            attributes,
            offline_data_collection: Some(page.offline_data_collection),
            self_test_execution: Some(page.self_test_execution),
            total_time_minutes: Some(page.total_time_minutes),
            offline_data_collection_capability: Some(page.offline_data_collection_capability),
            self_test_capability: Some(page.self_test_capability),
            error_logging_capability: Some(page.error_logging_capability),
            short_test_minutes: Some(page.short_test_minutes),
            extended_test_minutes: Some(page.extended_test_minutes),
            conveyance_test_minutes: Some(page.conveyance_test_minutes),
        });
        identity.smart_capable = true;
        identity.smart_enabled = true;
        if identity.power_on_hours.is_none() {
            identity.power_on_hours = snapshot.smart.as_ref().and_then(SmartData::power_on_hours);
        }
    } else if ata.smart.is_some() {
        warnings.push(Warning::warn(
            "ata_smart_unavailable",
            "SMART page was captured but could not be used.",
        ));
    }
}

fn merge_ata_identity(identity: &mut DriveIdentity, identify: &AtaIdentify) {
    if identity.model.is_empty() || identity.model == "Unknown" {
        if let Some(model) = &identify.model {
            identity.model.clone_from(model);
        }
    }
    if identity.serial.is_none() {
        identity.serial.clone_from(&identify.serial);
    }
    if identity.firmware.is_none() {
        identity.firmware.clone_from(&identify.firmware);
    }
    if identity.wwn.is_none() {
        identity.wwn.clone_from(&identify.wwn);
    }
    if identity.capacity_bytes == 0 {
        identity.capacity_bytes = identify.capacity_bytes();
    }
    if identity.logical_sector_size.is_none() {
        identity.logical_sector_size = Some(identify.logical_sector_size);
    }
    if identity.physical_sector_size.is_none() {
        identity.physical_sector_size = Some(identify.physical_sector_size);
    }
    if identity.rotation_rpm.is_none() {
        identity.rotation_rpm = identify.rotation_rpm;
    }
    if identity.transfer.is_none() {
        identity.transfer.clone_from(&identify.transfer);
    }
    if identity.is_ssd.is_none() {
        identity.is_ssd = identify.is_ssd;
    }
    identity.smart_capable = true;
}

fn parse_nvme(
    nvme: &NvmeRaw,
    identity: &mut DriveIdentity,
    snapshot: &mut DriveSnapshot,
    warnings: &mut Vec<Warning>,
) {
    if let Some(data) = &nvme.identify {
        match parse_identify_controller(data) {
            Ok(identify) => {
                if identity.model.is_empty() || identity.model == "Unknown" {
                    if let Some(model) = &identify.model {
                        identity.model.clone_from(model);
                    }
                }
                if identity.serial.is_none() {
                    identity.serial.clone_from(&identify.serial);
                }
                if identity.firmware.is_none() {
                    identity.firmware.clone_from(&identify.firmware);
                }
                identity.bus = BusKind::Nvme;
                identity.is_ssd = Some(true);
            }
            Err(error) => warnings.push(Warning::warn(
                "nvme_identify_parse",
                format!("Could not parse NVMe Identify Controller: {error}"),
            )),
        }
    }

    if let Some(data) = &nvme.smart {
        match parse_smart_log(data) {
            Ok(smart) => {
                if smart.critical_warning != 0 {
                    let reasons = nvme::critical_warning_text(smart.critical_warning);
                    warnings.push(Warning::warn(
                        "nvme_critical_warning",
                        format!(
                            "NVMe critical warning 0x{:02X}: {}",
                            smart.critical_warning,
                            reasons.join(", ")
                        ),
                    ));
                }
                if identity.power_on_hours.is_none() {
                    identity.power_on_hours = Some(smart.power_on_hours);
                }
                snapshot.nvme = Some(smart);
                identity.smart_capable = true;
                identity.smart_enabled = true;
            }
            Err(error) => warnings.push(Warning::warn(
                "nvme_smart_parse",
                format!("Could not parse NVMe SMART log: {error}"),
            )),
        }
    }
}

fn parse_scsi(
    scsi: &ScsiRaw,
    identity: &mut DriveIdentity,
    snapshot: &mut DriveSnapshot,
    warnings: &mut Vec<Warning>,
) {
    if let Some(data) = &scsi.inquiry {
        match parse_inquiry(data) {
            Ok(inquiry) => {
                if identity.model.is_empty() || identity.model == "Unknown" {
                    identity.model = match (&inquiry.vendor, &inquiry.product) {
                        (Some(vendor), Some(product)) => format!("{vendor} {product}"),
                        (None, Some(product)) => product.clone(),
                        (Some(vendor), None) => vendor.clone(),
                        (None, None) => identity.model.clone(),
                    };
                }
                identity.vendor = identity.vendor.clone().or(inquiry.vendor);
                identity.product = identity.product.clone().or(inquiry.product);
                identity.revision = identity.revision.clone().or(inquiry.revision);
                identity.is_removable = Some(inquiry.removable);
            }
            Err(error) => warnings.push(Warning::warn(
                "scsi_inquiry_parse",
                format!("Could not parse SCSI INQUIRY: {error}"),
            )),
        }
    }

    if let Some(data) = &scsi.vpd80 {
        match scsi::vpd_serial(data) {
            Ok(Some(serial)) => {
                if identity.serial.is_none() {
                    identity.serial = Some(serial);
                }
            }
            Ok(None) => {}
            Err(error) => warnings.push(Warning::warn(
                "scsi_vpd80_parse",
                format!("Could not parse SCSI VPD page 0x80: {error}"),
            )),
        }
    }

    if let Some(data) = &scsi.vpd83 {
        match scsi::vpd_naa(data) {
            Ok(Some(naa)) => {
                if identity.wwn.is_none() {
                    identity.wwn = Some(naa);
                }
            }
            Ok(None) => {}
            Err(error) => warnings.push(Warning::warn(
                "scsi_vpd83_parse",
                format!("Could not parse SCSI VPD page 0x83: {error}"),
            )),
        }
    }

    if !scsi.log_pages.is_empty() {
        let health = parse_scsi_health(&scsi.log_pages);
        if identity.power_on_hours.is_none() {
            identity.power_on_hours = health.power_on_hours;
        }
        snapshot.scsi = Some(health);
        identity.smart_capable = true;
    }
}

fn apply_temperature_fallback(snapshot: &mut DriveSnapshot, warnings: &mut Vec<Warning>) {
    if let Some(smart) = &snapshot.smart {
        if let Some(value) = smart.temperature_c() {
            snapshot.temperature.current_c = Some(f32::from(value));
            snapshot.temperature.source = Some("smart:194/190".to_string());
            snapshot.temperature.confidence = hds_core::Confidence::High;
            return;
        }
    }

    if let Some(nvme) = &snapshot.nvme {
        if let Some(value) = nvme.temperature_c() {
            snapshot.temperature.current_c = Some(value);
            snapshot.temperature.source = Some("nvme:composite".to_string());
            snapshot.temperature.confidence = hds_core::Confidence::High;
            return;
        }
    }

    if let Some(scsi) = &snapshot.scsi {
        if let Some(value) = scsi.temperature_c {
            snapshot.temperature.current_c = Some(f32::from(value));
            snapshot.temperature.source = Some("scsi:log_page_0x0d".to_string());
            snapshot.temperature.confidence = hds_core::Confidence::Medium;
            return;
        }
    }

    warnings.push(Warning::info(
        "temperature_unavailable",
        "No temperature sensor produced a value inside the sanity window.",
    ));
}

/// Convenience for tests and replay: parse a snapshot and keep the host simple.
pub fn parse_raw_default_host(raw: &RawDriveData) -> DriveSnapshot {
    parse_raw(raw, HostInfo::current())
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::BusKind;

    #[test]
    fn parse_raw_merges_ata_identify_and_smart() {
        let identify = include_bytes!(
            "../../../fixtures/hds/DISKDATA_ST500LM021-1KJ152_W62D6F0R_0002YXM1.hdi"
        );
        let hdd = include_bytes!(
            "../../../fixtures/hds/DISKDATA_ST500LM021-1KJ152_W62D6F0R_0002YXM1.hdd"
        );

        // Build a SMART page from the real snapshot records so the pipeline is
        // tested end to end without a device.
        let mut smart = vec![0u8; 512];
        smart[0..2].copy_from_slice(&0x0010u16.to_le_bytes());
        let mut thresholds = vec![0u8; 512];
        thresholds[0..2].copy_from_slice(&0x0010u16.to_le_bytes());
        for (index, chunk) in hdd[..480].chunks_exact(16).enumerate() {
            if index >= 30 || chunk[0] == 0 {
                break;
            }
            let offset = 2 + index * 12;
            smart[offset] = chunk[0];
            smart[offset + 1..offset + 3].copy_from_slice(&chunk[1..3]);
            smart[offset + 3] = chunk[3];
            smart[offset + 4] = chunk[4];
            smart[offset + 5..offset + 11].copy_from_slice(&chunk[6..12]);

            thresholds[offset] = chunk[0];
            thresholds[offset + 1] = chunk[5];
        }

        let identity = DriveIdentity {
            bus: BusKind::Sata,
            os_path: "\\\\.\\PhysicalDrive0".to_string(),
            ..DriveIdentity::default()
        };

        let raw = RawDriveData {
            identity,
            ata: Some(AtaRaw {
                identify: Some(identify.to_vec()),
                smart: Some(smart),
                thresholds: Some(thresholds),
                warnings: Vec::new(),
            }),
            ..RawDriveData::default()
        };

        let snapshot = parse_raw_default_host(&raw);
        assert_eq!(snapshot.identity.model, "ST500LM021-1KJ152");
        assert_eq!(snapshot.identity.serial.as_deref(), Some("W62D6F0R"));
        assert_eq!(snapshot.identity.firmware.as_deref(), Some("0002YXM1"));
        assert_eq!(snapshot.identity.rotation_rpm, Some(7200));
        assert!(snapshot.identity.smart_enabled);
        assert_eq!(snapshot.power_on_hours(), Some(0x44f6));
        assert_eq!(snapshot.temperature.current_c, Some(37.0));
        assert!(snapshot
            .identity
            .stable_id
            .starts_with("st500lm021-1kj152:"));
    }

    #[test]
    fn parse_raw_without_payload_warns_but_succeeds() {
        let raw = RawDriveData::default();
        let snapshot = parse_raw_default_host(&raw);
        assert!(snapshot.smart.is_none());
        assert!(snapshot
            .warnings
            .iter()
            .any(|warning| warning.code == "no_smart_payload"));
    }

    #[test]
    fn parse_raw_nvme_merges_identity() {
        let mut identify = vec![0u8; 4096];
        identify[4..24].copy_from_slice(b"S6PENX0T123456      ");
        identify[24..64].copy_from_slice(b"Samsung SSD 970 EVO Plus 1TB            ");
        identify[64..72].copy_from_slice(b"2B2QEXM7");

        let mut smart = vec![0u8; 512];
        smart[1..3].copy_from_slice(&310u16.to_le_bytes());
        smart[3] = 100;
        smart[4] = 10;
        smart[5] = 2;
        smart[128..144].copy_from_slice(&[0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]);

        let identity = DriveIdentity {
            os_path: "\\\\.\\PhysicalDrive1".to_string(),
            ..DriveIdentity::default()
        };

        let raw = RawDriveData {
            identity,
            nvme: Some(NvmeRaw {
                identify: Some(identify),
                smart: Some(smart),
                warnings: Vec::new(),
            }),
            ..RawDriveData::default()
        };

        let snapshot = parse_raw_default_host(&raw);
        assert_eq!(snapshot.identity.bus, BusKind::Nvme);
        assert_eq!(snapshot.identity.model, "Samsung SSD 970 EVO Plus 1TB");
        assert_eq!(snapshot.identity.serial.as_deref(), Some("S6PENX0T123456"));
        assert_eq!(snapshot.power_on_hours(), Some(16));
        assert_eq!(snapshot.temperature.current_c, Some(36.9));
        assert!(snapshot.nvme.is_some());
    }
}
