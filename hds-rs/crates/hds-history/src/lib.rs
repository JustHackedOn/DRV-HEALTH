//! Compact, append-only health history.
//!
//! Part 8 adds sampling cadence, retention and charts. The on-disk shape is
//! defined now so captures and CLI output stay stable.

#![forbid(unsafe_code)]

use std::collections::BTreeMap;
use std::fs;
use std::path::Path;

use hds_core::{DriveSnapshot, HdsError, Result};
use serde::{Deserialize, Serialize};
use time::OffsetDateTime;

pub const HISTORY_SCHEMA_VERSION: u16 = 1;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct HistoryEntry {
    #[serde(with = "time::serde::rfc3339")]
    pub at: OffsetDateTime,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub health: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub performance: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub temperature_c: Option<f32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub power_on_hours: Option<u64>,
}

impl HistoryEntry {
    pub fn from_snapshot(snapshot: &DriveSnapshot) -> Self {
        Self {
            at: snapshot.collected_at,
            health: snapshot.health.score,
            performance: snapshot.performance.score,
            temperature_c: snapshot.temperature.current_c,
            power_on_hours: snapshot.power_on_hours(),
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct DriveHistory {
    pub stable_id: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub model: Option<String>,
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub entries: Vec<HistoryEntry>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct History {
    pub schema_version: u16,
    #[serde(default)]
    pub drives: BTreeMap<String, DriveHistory>,
}

impl Default for History {
    fn default() -> Self {
        Self {
            schema_version: HISTORY_SCHEMA_VERSION,
            drives: BTreeMap::new(),
        }
    }
}

impl History {
    pub fn record(&mut self, snapshot: &DriveSnapshot) {
        let id = snapshot.identity.stable_id.clone();
        let entry = HistoryEntry::from_snapshot(snapshot);
        let drive = self
            .drives
            .entry(id.clone())
            .or_insert_with(|| DriveHistory {
                stable_id: id,
                model: Some(snapshot.identity.model.clone()),
                entries: Vec::new(),
            });
        if drive.model.is_none() {
            drive.model = Some(snapshot.identity.model.clone());
        }
        drive.entries.push(entry);
    }

    pub fn entries(&self, stable_id: &str) -> &[HistoryEntry] {
        self.drives
            .get(stable_id)
            .map_or(&[], |drive| drive.entries.as_slice())
    }

    pub fn to_json_pretty(&self) -> Result<String> {
        serde_json::to_string_pretty(self).map_err(|error| HdsError::Other(error.to_string()))
    }

    pub fn from_json(text: &str) -> Result<Self> {
        let history: Self =
            serde_json::from_str(text).map_err(|error| HdsError::Parse(error.to_string()))?;
        if history.schema_version > HISTORY_SCHEMA_VERSION {
            return Err(HdsError::Unsupported(format!(
                "history schema {} is newer than supported schema {}",
                history.schema_version, HISTORY_SCHEMA_VERSION
            )));
        }
        Ok(history)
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

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{DriveIdentity, HostInfo};

    fn snapshot(id: &str, health: u8) -> DriveSnapshot {
        let identity = DriveIdentity {
            stable_id: id.to_string(),
            model: "Test Disk".to_string(),
            ..DriveIdentity::default()
        };
        let mut snapshot = DriveSnapshot::new(identity, HostInfo::current());
        snapshot.health.score = Some(health);
        snapshot.temperature.current_c = Some(35.0);
        snapshot
    }

    #[test]
    fn record_and_round_trip() {
        let mut history = History::default();
        history.record(&snapshot("disk:a", 95));
        history.record(&snapshot("disk:a", 94));
        history.record(&snapshot("disk:b", 80));
        assert_eq!(history.entries("disk:a").len(), 2);
        assert_eq!(history.entries("disk:b")[0].health, Some(80));

        let json = history.to_json_pretty().unwrap();
        let again = History::from_json(&json).unwrap();
        assert_eq!(again.entries("disk:a").len(), 2);
        assert_eq!(again.drives["disk:a"].model.as_deref(), Some("Test Disk"));
    }

    #[test]
    fn save_and_load() {
        let dir = tempfile::tempdir().unwrap();
        let path = dir.path().join("history.json");
        let mut history = History::default();
        history.record(&snapshot("disk:a", 90));
        history.save(&path).unwrap();
        let loaded = History::load(&path).unwrap();
        assert_eq!(loaded.entries("disk:a").len(), 1);
    }

    #[test]
    fn newer_schema_is_rejected() {
        let history = History {
            schema_version: HISTORY_SCHEMA_VERSION + 1,
            ..History::default()
        };
        let json = serde_json::to_string(&history).unwrap();
        assert!(History::from_json(&json).is_err());
    }
}
