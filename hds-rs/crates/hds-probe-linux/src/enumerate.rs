//! Drive enumeration from sysfs.

use std::fs;
use std::path::Path;

use hds_core::{id::stable_drive_id, BusKind, DriveIdentity, HdsError, Result};

/// Pseudo devices that never expose useful SMART data.
const SKIP_PREFIXES: &[&str] = &["loop", "ram", "zram", "dm-", "md", "sr", "fd", "nbd", "rbd"];

pub fn enumerate() -> Result<Vec<DriveIdentity>> {
    let entries =
        fs::read_dir("/sys/block").map_err(|error| HdsError::from_io("/sys/block", error))?;

    let mut names = Vec::new();
    for entry in entries {
        let entry = entry.map_err(|error| HdsError::from_io("/sys/block", error))?;
        names.push(entry.file_name().to_string_lossy().into_owned());
    }
    names.sort();

    let mut drives = Vec::new();
    for name in names {
        if SKIP_PREFIXES.iter().any(|prefix| name.starts_with(prefix)) {
            continue;
        }
        if let Some(identity) = identity_for(&name, drives.len() as u32) {
            drives.push(identity);
        }
    }

    Ok(drives)
}

fn identity_for(name: &str, index: u32) -> Option<DriveIdentity> {
    let base = Path::new("/sys/block").join(name);
    let device = base.join("device");
    if !device.exists() {
        return None;
    }

    let capacity = read_u64(&base.join("size"))?.saturating_mul(512);
    if capacity == 0 {
        return None;
    }

    let canonical = fs::canonicalize(&base).ok();
    let bus = bus_from_path(canonical.as_deref());
    let is_nvme = bus == BusKind::Nvme;

    let vendor = read_trimmed(&device.join("vendor"));
    let product = read_trimmed(&device.join("model"));
    let model = match (&vendor, &product) {
        (Some(vendor), Some(product)) => format!("{vendor} {product}"),
        (None, Some(product)) => product.clone(),
        (Some(vendor), None) => vendor.clone(),
        (None, None) => name.to_string(),
    };
    let model = model.trim().to_string();

    let serial =
        read_trimmed(&device.join("serial")).or_else(|| read_vpd80(&device.join("vpd_pg80")));
    let firmware =
        read_trimmed(&device.join("rev")).or_else(|| read_trimmed(&device.join("firmware_rev")));
    let wwn = read_trimmed(&device.join("wwid"))
        .filter(|value| value.starts_with("naa.") || value.starts_with("eui."));

    let rotational = read_trimmed(&base.join("queue/rotational")).map(|value| value == "1");
    let logical_sector_size = read_u64(&base.join("queue/logical_block_size"))
        .and_then(|value| u32::try_from(value).ok());
    let physical_sector_size = read_u64(&base.join("queue/physical_block_size"))
        .and_then(|value| u32::try_from(value).ok());
    let removable = read_trimmed(&base.join("removable")).map(|value| value == "1");

    let os_path = if is_nvme {
        format!("/dev/{}", nvme_controller(name))
    } else {
        format!("/dev/{name}")
    };

    let mut identity = DriveIdentity {
        index,
        os_path,
        bus,
        model,
        serial,
        firmware,
        wwn,
        capacity_bytes: capacity,
        logical_sector_size,
        physical_sector_size,
        is_removable: removable,
        is_virtual: Some(false),
        ..DriveIdentity::default()
    };

    if let Some(rotational) = rotational {
        identity.is_ssd = Some(!rotational);
        identity.rotation_rpm = if rotational { None } else { Some(0) };
    }

    identity.stable_id = stable_drive_id(
        &identity.model,
        identity.serial.as_deref(),
        identity.wwn.as_deref(),
        identity.capacity_bytes,
    );

    Some(identity)
}

/// `nvme0n1` -> `nvme0`; the controller node is the one that accepts admin
/// commands.
fn nvme_controller(name: &str) -> &str {
    if let Some(position) = name.rfind('n') {
        if position > 4
            && name[position + 1..]
                .bytes()
                .all(|byte| byte.is_ascii_digit())
        {
            return &name[..position];
        }
    }
    name
}

fn bus_from_path(path: Option<&Path>) -> BusKind {
    let Some(path) = path else {
        return BusKind::Unknown;
    };
    let text = path.to_string_lossy().to_ascii_lowercase();
    if text.contains("/nvme") {
        BusKind::Nvme
    } else if text.contains("/usb") {
        BusKind::Usb
    } else if text.contains("/ata") {
        BusKind::Sata
    } else if text.contains("sas") {
        BusKind::Sas
    } else if text.contains("/mmc") {
        BusKind::Mmc
    } else if text.contains("/virtual") {
        BusKind::Virtual
    } else {
        BusKind::Scsi
    }
}

fn read_trimmed(path: &Path) -> Option<String> {
    let text = fs::read_to_string(path).ok()?;
    let text = text.trim();
    if text.is_empty() {
        None
    } else {
        Some(text.to_string())
    }
}

fn read_u64(path: &Path) -> Option<u64> {
    read_trimmed(path)?.parse().ok()
}

/// VPD page 0x80: `[qualifier/type][0x80][len:u16 BE][serial...]`.
fn read_vpd80(path: &Path) -> Option<String> {
    let bytes = fs::read(path).ok()?;
    if bytes.len() < 4 || bytes[1] != 0x80 {
        return None;
    }
    let length = usize::from(u16::from_be_bytes([bytes[2], bytes[3]]));
    let end = (4 + length).min(bytes.len());
    let text = String::from_utf8_lossy(&bytes[4..end]).trim().to_string();
    if text.is_empty() {
        None
    } else {
        Some(text)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn nvme_controller_strips_namespace() {
        assert_eq!(nvme_controller("nvme0n1"), "nvme0");
        assert_eq!(nvme_controller("nvme12n3"), "nvme12");
        assert_eq!(nvme_controller("nvme0"), "nvme0");
    }

    #[test]
    fn bus_detection_prefers_specific_buses() {
        assert_eq!(
            bus_from_path(Some(Path::new(
                "/sys/devices/pci0000:00/0000:00:1d.0/usb2/2-1/block/sdb"
            ))),
            BusKind::Usb
        );
        assert_eq!(
            bus_from_path(Some(Path::new(
                "/sys/devices/pci0000:00/0000:00:17.0/ata1/host0/target0:0:0/block/sda"
            ))),
            BusKind::Sata
        );
    }
}
