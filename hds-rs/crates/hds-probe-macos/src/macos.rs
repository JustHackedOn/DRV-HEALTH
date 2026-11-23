//! Live macOS probe implementation.

use std::process::Command;

use hds_core::{id::stable_drive_id, DriveIdentity, HdsError, Result};
use hds_probe::Probe;
use hds_smart::raw::{AtaRaw, NvmeRaw, RawDriveData};

use crate::{diskutil, smartctl, MacOsProbe};

impl Probe for MacOsProbe {
    fn name(&self) -> &'static str {
        "macos"
    }

    fn is_elevated(&self) -> bool {
        Command::new("id")
            .arg("-u")
            .output()
            .ok()
            .and_then(|output| String::from_utf8(output.stdout).ok())
            .is_some_and(|text| text.trim() == "0")
    }

    fn enumerate(&self) -> Result<Vec<DriveIdentity>> {
        let identifiers = diskutil::whole_disks().map_err(HdsError::Other)?;
        let mut drives = Vec::with_capacity(identifiers.len());

        for (index, identifier) in identifiers.iter().enumerate() {
            let Ok(info) = diskutil::info(identifier) else {
                continue;
            };
            if info.virtual_device {
                continue;
            }
            drives.push(identity_from(info, index as u32));
        }

        Ok(drives)
    }

    fn probe(&self, identity: &DriveIdentity) -> Result<RawDriveData> {
        let mut raw = RawDriveData::new(identity.clone());

        match smartctl::read(&identity.os_path) {
            Ok(report) => {
                if let Some(model) = report.model.clone() {
                    raw.identity.model = model;
                }
                if let Some(serial) = report.serial.clone() {
                    raw.identity.serial = Some(serial);
                }
                if let Some(firmware) = report.firmware.clone() {
                    raw.identity.firmware = Some(firmware);
                }
                if let Some(rate) = report.rotation_rate {
                    raw.identity.rotation_rpm = Some(rate);
                    raw.identity.is_ssd = Some(rate == 0);
                }
                raw.identity.power_on_hours = report.power_on_hours;
                raw.identity.stable_id = stable_drive_id(
                    &raw.identity.model,
                    raw.identity.serial.as_deref(),
                    raw.identity.wwn.as_deref(),
                    raw.identity.capacity_bytes,
                );

                if let Some(smart) = report.ata_smart {
                    raw.ata = Some(AtaRaw {
                        identify: None,
                        smart: Some(smart),
                        thresholds: report.ata_thresholds,
                        warnings: report.warnings,
                    });
                } else if let Some(log) = report.nvme_smart {
                    raw.nvme = Some(NvmeRaw {
                        identify: None,
                        smart: Some(log),
                        warnings: report.warnings,
                    });
                } else {
                    raw.warnings.extend(report.warnings);
                    raw.warnings.push(hds_core::Warning::warn(
                        "macos_smart_unavailable",
                        "smartctl returned no SMART attributes for this drive.",
                    ));
                }
            }
            Err(error) => raw.warnings.push(hds_core::Warning::warn(
                "macos_smartctl",
                format!(
                    "SMART data could not be read: {error}. Install smartmontools \
                     (`brew install smartmontools`) and run again as root."
                ),
            )),
        }

        Ok(raw)
    }
}

fn identity_from(info: diskutil::DiskInfo, index: u32) -> DriveIdentity {
    let mut identity = DriveIdentity {
        index,
        os_path: info.device_node,
        bus: info.bus,
        model: info.model,
        capacity_bytes: info.size_bytes,
        logical_sector_size: info.block_size,
        is_ssd: info.solid_state,
        is_removable: Some(info.removable),
        is_virtual: Some(info.virtual_device),
        ..DriveIdentity::default()
    };
    identity.stable_id = stable_drive_id(
        &identity.model,
        identity.serial.as_deref(),
        identity.wwn.as_deref(),
        identity.capacity_bytes,
    );
    identity
}

#[cfg(test)]
mod tests {
    use hds_core::BusKind;

    use super::*;

    #[test]
    fn apple_fabric_maps_to_nvme() {
        assert_eq!(diskutil::map_bus("Apple Fabric"), BusKind::Nvme);
        assert_eq!(diskutil::map_bus("PCI-Express"), BusKind::Nvme);
        assert_eq!(diskutil::map_bus("SATA"), BusKind::Sata);
        assert_eq!(diskutil::map_bus("USB"), BusKind::Usb);
    }
}
