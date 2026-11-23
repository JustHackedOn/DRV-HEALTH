//! Platform probe interface and offline backends.
//!
//! A probe does one thing: collect raw bytes for a drive. Parsing, scoring and
//! rendering happen above this layer, so the same code path serves live
//! hardware, captures and fixtures.

#![forbid(unsafe_code)]

use hds_capture::Capture;
use hds_core::{DriveIdentity, DriveSnapshot, HostInfo, Result};
use hds_smart::{parse_raw, RawDriveData};

pub mod replay;

pub use replay::ReplayProbe;

/// A source of raw drive data.
///
/// Implementations must be safe to call without elevation; they return
/// [`hds_core::HdsError::PermissionDenied`] or [`hds_core::HdsError::NotElevated`]
/// instead of guessing.
pub trait Probe: Send + Sync {
    /// Short backend name for reports, e.g. `windows`, `linux`, `replay`.
    fn name(&self) -> &'static str;

    /// Whether the process currently has the privileges raw device access needs.
    fn is_elevated(&self) -> bool;

    /// Enumerate drives this backend can see.
    fn enumerate(&self) -> Result<Vec<DriveIdentity>>;

    /// Collect raw payloads for one drive.
    fn probe(&self, identity: &DriveIdentity) -> Result<RawDriveData>;

    /// Enumerate and probe every drive, keeping per-drive failures as warnings.
    ///
    /// A single unreadable drive must not hide the rest. The returned snapshots
    /// always carry a warning explaining any missing payload.
    fn snapshots(&self, host: HostInfo) -> Result<Vec<DriveSnapshot>> {
        let identities = self.enumerate()?;
        let mut out = Vec::with_capacity(identities.len());
        for identity in identities {
            match self.probe(&identity) {
                Ok(raw) => out.push(parse_raw(&raw, host.clone())),
                Err(error) => {
                    let mut snapshot = DriveSnapshot::new(identity, host.clone());
                    snapshot.add_warning(hds_core::Warning::error(
                        "probe_failed",
                        format!("{}: {error}", self.name()),
                    ));
                    out.push(snapshot);
                }
            }
        }
        Ok(out)
    }
}

/// In-memory probe used by tests and the `--from-capture` CLI path.
#[derive(Debug, Clone, Default)]
pub struct MockProbe {
    drives: Vec<RawDriveData>,
    elevated: bool,
}

impl MockProbe {
    pub fn new(drives: Vec<RawDriveData>) -> Self {
        Self {
            drives,
            elevated: true,
        }
    }

    pub fn from_capture(capture: &Capture) -> Self {
        Self::new(capture.drives.clone())
    }

    #[must_use]
    pub fn with_elevation(mut self, elevated: bool) -> Self {
        self.elevated = elevated;
        self
    }
}

impl Probe for MockProbe {
    fn name(&self) -> &'static str {
        "mock"
    }

    fn is_elevated(&self) -> bool {
        self.elevated
    }

    fn enumerate(&self) -> Result<Vec<DriveIdentity>> {
        Ok(self
            .drives
            .iter()
            .map(|drive| drive.identity.clone())
            .collect())
    }

    fn probe(&self, identity: &DriveIdentity) -> Result<RawDriveData> {
        self.drives
            .iter()
            .find(|drive| drive.identity.stable_id == identity.stable_id)
            .cloned()
            .ok_or_else(|| {
                hds_core::HdsError::DeviceNotFound(format!(
                    "mock probe has no drive {}",
                    identity.stable_id
                ))
            })
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{DriveIdentity, HostInfo};

    fn empty_drive(id: &str) -> RawDriveData {
        let identity = DriveIdentity {
            stable_id: id.to_string(),
            model: id.to_string(),
            ..DriveIdentity::default()
        };
        RawDriveData::new(identity)
    }

    #[test]
    fn mock_probe_round_trip() {
        let probe = MockProbe::new(vec![empty_drive("disk-a"), empty_drive("disk-b")]);
        assert_eq!(probe.enumerate().unwrap().len(), 2);
        let snapshots = probe.snapshots(HostInfo::current()).unwrap();
        assert_eq!(snapshots.len(), 2);
        assert!(snapshots[0]
            .warnings
            .iter()
            .any(|warning| warning.code == "no_smart_payload"));
    }

    #[test]
    fn missing_drive_is_an_error() {
        let probe = MockProbe::new(vec![empty_drive("disk-a")]);
        let identity = DriveIdentity {
            stable_id: "missing".to_string(),
            ..DriveIdentity::default()
        };
        assert!(probe.probe(&identity).is_err());
    }
}
