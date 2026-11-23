//! Live Linux probe implementation.

use std::fs::File;
use std::path::Path;

use hds_core::{BusKind, DriveIdentity, HdsError, Result};
use hds_probe::Probe;
use hds_smart::raw::{AtaRaw, NvmeRaw, RawDriveData};

use crate::{enumerate, nvme, sg, LinuxProbe};

impl Probe for LinuxProbe {
    fn name(&self) -> &'static str {
        "linux"
    }

    fn is_elevated(&self) -> bool {
        // SAFETY: `geteuid` has no preconditions and cannot fail.
        unsafe { libc::geteuid() == 0 }
    }

    fn enumerate(&self) -> Result<Vec<DriveIdentity>> {
        enumerate::enumerate()
    }

    fn probe(&self, identity: &DriveIdentity) -> Result<RawDriveData> {
        let file = File::open(Path::new(&identity.os_path)).map_err(|error| {
            if error.kind() == std::io::ErrorKind::PermissionDenied {
                HdsError::PermissionDenied(identity.os_path.clone())
            } else {
                HdsError::from_io(identity.os_path.clone(), error)
            }
        })?;

        let mut raw = RawDriveData::new(identity.clone());

        if identity.bus == BusKind::Nvme {
            let pages = nvme::read_pages(&file);
            if pages.identify.is_some() || pages.smart.is_some() {
                raw.nvme = Some(NvmeRaw {
                    identify: pages.identify,
                    smart: pages.smart,
                    warnings: pages.warnings,
                });
            } else {
                raw.warnings.extend(pages.warnings);
            }
            return Ok(raw);
        }

        let pages = sg::read_ata_pages(&file);
        let ata_ok = pages.identify.is_some();
        if pages.identify.is_some() || pages.smart.is_some() || pages.thresholds.is_some() {
            raw.ata = Some(AtaRaw {
                identify: pages.identify,
                smart: pages.smart,
                thresholds: pages.thresholds,
                warnings: pages.warnings,
            });
        } else {
            raw.warnings.extend(pages.warnings);
        }

        // USB bridges and RAID volumes often expose SCSI rather than ATA.
        if !ata_ok {
            let scsi = sg::read_scsi_pages(&file);
            if scsi.inquiry.is_some() || !scsi.log_pages.is_empty() {
                raw.scsi = Some(scsi);
            } else {
                raw.warnings.extend(scsi.warnings);
            }
        }

        Ok(raw)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn elevation_check_never_panics() {
        let _ = LinuxProbe::new().is_elevated();
    }
}
