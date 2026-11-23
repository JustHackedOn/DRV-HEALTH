//! macOS backend.
//!
//! Whole disks are enumerated with `diskutil`; SMART values are read with
//! `smartctl -j` when it is installed and converted back into the same raw
//! ATA/NVMe pages the other backends produce, so parsing and scoring stay in
//! one place. If `smartctl` is missing, the drive is still listed and the
//! missing tool is reported instead of a guessed value.
//!
//! The real implementation is compiled only on macOS. Other platforms get a
//! stub that reports `Unsupported` instead of failing at link time.

#![forbid(unsafe_code)]

#[cfg(target_os = "macos")]
mod diskutil;
#[cfg(target_os = "macos")]
mod macos;
mod smartctl;

#[cfg(not(target_os = "macos"))]
use hds_core::{DriveIdentity, HdsError, Result};
#[cfg(not(target_os = "macos"))]
use hds_probe::Probe;
#[cfg(not(target_os = "macos"))]
use hds_smart::raw::RawDriveData;

#[derive(Debug, Default, Clone, Copy)]
pub struct MacOsProbe;

impl MacOsProbe {
    pub const fn new() -> Self {
        Self
    }
}

#[cfg(not(target_os = "macos"))]
impl Probe for MacOsProbe {
    fn name(&self) -> &'static str {
        "macos"
    }

    fn is_elevated(&self) -> bool {
        false
    }

    fn enumerate(&self) -> Result<Vec<DriveIdentity>> {
        Err(HdsError::Unsupported(
            "the macOS probe only runs on macOS".to_string(),
        ))
    }

    fn probe(&self, _identity: &DriveIdentity) -> Result<RawDriveData> {
        Err(HdsError::Unsupported(
            "the macOS probe only runs on macOS".to_string(),
        ))
    }
}

#[cfg(test)]
mod tests {
    use hds_probe::Probe;

    use super::*;

    #[test]
    fn probe_name_is_stable() {
        assert_eq!(MacOsProbe::new().name(), "macos");
    }
}
