//! Windows backend.
//!
//! Enumeration uses `SetupAPI`; payload collection uses ATA/NVMe/SCSI
//! pass-through through `DeviceIoControl`. Every failure is reported as a
//! warning on the drive, so one unreadable device never hides the others.

#![cfg(windows)]
#![deny(unsafe_op_in_unsafe_fn)]

mod ata;
mod device;
mod enumerate;
mod nvme;
mod scsi;

use hds_core::{BusKind, DriveIdentity, HdsError, Result};
use hds_probe::Probe;
use hds_smart::raw::{AtaRaw, NvmeRaw, RawDriveData};

use device::Device;

#[derive(Debug, Default, Clone, Copy)]
pub struct WindowsProbe;

impl WindowsProbe {
    pub const fn new() -> Self {
        Self
    }
}

impl Probe for WindowsProbe {
    fn name(&self) -> &'static str {
        "windows"
    }

    fn is_elevated(&self) -> bool {
        // Raw device write access is the practical test for elevation.
        Device::open("\\\\.\\PhysicalDrive0", true).is_ok()
    }

    fn enumerate(&self) -> Result<Vec<DriveIdentity>> {
        enumerate::enumerate()
    }

    fn probe(&self, identity: &DriveIdentity) -> Result<RawDriveData> {
        let device = Device::open(&identity.os_path, true)
            .or_else(|_| Device::open(&identity.os_path, false))
            .map_err(|error| {
                if error.kind() == std::io::ErrorKind::PermissionDenied {
                    HdsError::PermissionDenied(identity.os_path.clone())
                } else {
                    HdsError::from_io(identity.os_path.clone(), error)
                }
            })?;

        let mut raw = RawDriveData::new(identity.clone());

        if identity.bus == BusKind::Nvme {
            let pages = nvme::read_pages(&device);
            if pages.identify.is_some() || pages.smart.is_some() {
                raw.nvme = Some(NvmeRaw {
                    identify: pages.identify,
                    smart: pages.smart,
                    warnings: pages.warnings,
                });
            }
            return Ok(raw);
        }

        let pages = ata::read_pages(&device, u8::try_from(identity.index).unwrap_or(0));
        let ata_ok = pages.identify.is_some();
        if pages.identify.is_some() || pages.smart.is_some() || pages.thresholds.is_some() {
            raw.ata = Some(AtaRaw {
                identify: pages.identify,
                smart: pages.smart,
                thresholds: pages.thresholds,
                warnings: pages.warnings,
            });
        }

        // USB bridges and RAID volumes often expose SCSI rather than ATA.
        if !ata_ok {
            let scsi = scsi::read_pages(&device);
            if scsi.inquiry.is_some() || !scsi.log_pages.is_empty() {
                raw.scsi = Some(scsi);
            }
        }

        Ok(raw)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn probe_name_is_stable() {
        assert_eq!(WindowsProbe::new().name(), "windows");
    }

    #[test]
    fn elevation_check_never_panics() {
        let _ = WindowsProbe::new().is_elevated();
    }
}
