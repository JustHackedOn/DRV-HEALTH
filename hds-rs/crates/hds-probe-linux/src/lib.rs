//! Linux backend.
//!
//! Enumeration reads `/sys/block`; ATA and SCSI commands go through `SG_IO`,
//! and `NVMe` admin commands use `NVME_IOCTL_ADMIN_CMD`. Every failure becomes a
//! warning on the drive, so one unreadable device never hides the others.
//!
//! The real implementation is compiled only on Linux. Other platforms get a
//! stub that reports `Unsupported` instead of failing at link time.

#![deny(unsafe_op_in_unsafe_fn)]

#[cfg(target_os = "linux")]
mod enumerate;
#[cfg(target_os = "linux")]
mod linux;
#[cfg(target_os = "linux")]
mod nvme;
#[cfg(target_os = "linux")]
mod sg;

#[cfg(not(target_os = "linux"))]
use hds_core::{DriveIdentity, HdsError, Result};
#[cfg(not(target_os = "linux"))]
use hds_probe::Probe;
#[cfg(not(target_os = "linux"))]
use hds_smart::raw::RawDriveData;

#[derive(Debug, Default, Clone, Copy)]
pub struct LinuxProbe;

impl LinuxProbe {
    pub const fn new() -> Self {
        Self
    }
}

#[cfg(not(target_os = "linux"))]
impl Probe for LinuxProbe {
    fn name(&self) -> &'static str {
        "linux"
    }

    fn is_elevated(&self) -> bool {
        false
    }

    fn enumerate(&self) -> Result<Vec<DriveIdentity>> {
        Err(HdsError::Unsupported(
            "the Linux probe only runs on Linux".to_string(),
        ))
    }

    fn probe(&self, _identity: &DriveIdentity) -> Result<RawDriveData> {
        Err(HdsError::Unsupported(
            "the Linux probe only runs on Linux".to_string(),
        ))
    }
}

#[cfg(test)]
mod tests {
    use hds_probe::Probe;

    use super::*;

    #[test]
    fn probe_name_is_stable() {
        assert_eq!(LinuxProbe::new().name(), "linux");
    }
}
