//! Wire types for the desktop UI.
//!
//! The window is a pure renderer of what the engine decided. Every score is an
//! `Option`, and the label that the UI prints is computed here, once, next to
//! the value — so the GUI can never invent a number the CLI would not show.

use serde::{Deserialize, Serialize};

/// Everything one scan produced.
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct GuiScan {
    pub schema_version: u16,
    /// `hds-score` engine version, so a screenshot is traceable to a build.
    pub engine: String,
    pub source: ScanSource,
    pub scanned_at: String,
    pub host: GuiHost,
    pub drives: Vec<GuiDrive>,
}

/// Where the data came from.
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ScanSource {
    /// `live` or `capture`.
    pub kind: String,
    pub label: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct GuiHost {
    pub os: String,
    pub arch: String,
    pub elevated: bool,
    pub hostname: Option<String>,
    /// Why the elevated collector did not run, when one was attempted.
    #[serde(default)]
    pub elevation_note: Option<String>,
}

/// One drive, with pre-formatted labels for the cards and the detail view.
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct GuiDrive {
    pub id: String,
    pub model: String,
    pub serial: Option<String>,
    pub firmware: Option<String>,
    pub bus: String,
    pub os_path: String,
    pub capacity_bytes: u64,
    pub capacity_label: String,
    /// `SSD`, `<n> RPM` or `unknown`.
    pub media: String,
    pub power_on_hours: Option<u64>,
    pub power_on_label: String,
    pub health: Option<u8>,
    pub verdict: String,
    pub performance: Option<u8>,
    pub temperature_c: Option<f32>,
    pub temperature_label: String,
    pub temperature_source: Option<String>,
    pub lifetime_days: Option<i64>,
    pub lifetime_label: String,
    pub lifetime_basis: Option<String>,
    pub health_notes: Vec<String>,
    pub performance_notes: Vec<String>,
    pub temperature_notes: Vec<String>,
    pub contributors: Vec<GuiContributor>,
    pub performance_components: Vec<GuiContributor>,
    pub attributes: Vec<GuiAttribute>,
    pub warnings: Vec<GuiNote>,
    /// True when at least one warning is an error (a failed probe or read).
    pub has_error: bool,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct GuiAttribute {
    pub id: u8,
    pub name: String,
    /// `life`, `defect`, `performance`, `temperature`, `informational`, `vendor`.
    pub class: String,
    pub current: u8,
    pub worst: u8,
    pub threshold: u8,
    pub raw: u64,
    pub raw_hex: String,
    /// `ok`, `pre_fail`, `failing` or `unknown`.
    pub status: String,
    /// SMART flag bit 0, "pre-failure warning".
    pub pre_failure: bool,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct GuiContributor {
    pub key: String,
    pub value: String,
    pub weight: Option<f32>,
    pub detail: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct GuiNote {
    /// `info`, `warning` or `error`.
    pub level: String,
    pub code: String,
    pub message: String,
}
