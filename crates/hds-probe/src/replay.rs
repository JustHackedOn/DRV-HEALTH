//! Replay a saved capture as if it were a live probe.

use hds_capture::Capture;
use hds_core::{DriveIdentity, Result};
use hds_smart::RawDriveData;

use crate::Probe;

#[derive(Debug, Clone)]
pub struct ReplayProbe {
    capture: Capture,
}

impl ReplayProbe {
    pub fn new(capture: Capture) -> Self {
        Self { capture }
    }

    pub fn load(path: impl AsRef<std::path::Path>) -> Result<Self> {
        Ok(Self::new(Capture::load(path)?))
    }

    pub fn capture(&self) -> &Capture {
        &self.capture
    }
}

impl Probe for ReplayProbe {
    fn name(&self) -> &'static str {
        "replay"
    }

    fn is_elevated(&self) -> bool {
        false
    }

    fn enumerate(&self) -> Result<Vec<DriveIdentity>> {
        Ok(self
            .capture
            .drives
            .iter()
            .map(|drive| drive.identity.clone())
            .collect())
    }

    fn probe(&self, identity: &DriveIdentity) -> Result<RawDriveData> {
        self.capture
            .drives
            .iter()
            .find(|drive| drive.identity.stable_id == identity.stable_id)
            .cloned()
            .ok_or_else(|| {
                hds_core::HdsError::DeviceNotFound(format!(
                    "capture has no drive {}",
                    identity.stable_id
                ))
            })
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::HostInfo;

    #[test]
    fn replay_uses_capture_drives() {
        let capture = hds_capture::import_hds_dir(
            std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("../../fixtures/hds"),
        )
        .unwrap();
        let probe = ReplayProbe::new(capture);
        let snapshots = probe.snapshots(HostInfo::current()).unwrap();
        assert!(!snapshots.is_empty());
        assert!(snapshots
            .iter()
            .any(|snapshot| snapshot.identity.model.contains("ST500LM021")));
    }
}
