//! Human and machine output.
//!
//! JSON is the stable contract; the text form is for terminals and is allowed
//! to change between minor versions.

#![forbid(unsafe_code)]

use hds_core::{DriveSnapshot, HdsError, Result};

pub fn to_json(snapshot: &DriveSnapshot) -> Result<String> {
    serde_json::to_string(snapshot).map_err(|error| HdsError::Other(error.to_string()))
}

pub fn to_json_pretty(snapshot: &DriveSnapshot) -> Result<String> {
    serde_json::to_string_pretty(snapshot).map_err(|error| HdsError::Other(error.to_string()))
}

pub fn snapshots_to_json(snapshots: &[DriveSnapshot]) -> Result<String> {
    serde_json::to_string_pretty(snapshots).map_err(|error| HdsError::Other(error.to_string()))
}

pub fn format_bytes(bytes: u64) -> String {
    const UNITS: [&str; 6] = ["B", "KiB", "MiB", "GiB", "TiB", "PiB"];
    let mut value = bytes as f64;
    let mut unit = 0;
    while value >= 1024.0 && unit + 1 < UNITS.len() {
        value /= 1024.0;
        unit += 1;
    }
    if unit == 0 {
        format!("{bytes} {}", UNITS[unit])
    } else {
        format!("{value:.1} {}", UNITS[unit])
    }
}

pub fn format_hours(hours: u64) -> String {
    let days = hours / 24;
    let rest = hours % 24;
    if days == 0 {
        format!("{hours} h")
    } else {
        format!("{hours} h ({days} d {rest} h)")
    }
}

fn score_line(label: &str, score: Option<u8>, verdict: Option<&str>) -> String {
    match (score, verdict) {
        (Some(score), Some(verdict)) => format!("{label:<10}: {score}% ({verdict})"),
        (Some(score), None) => format!("{label:<10}: {score}%"),
        _ => format!("{label:<10}: not computed"),
    }
}

/// Render one snapshot as an aligned plain-text block.
pub fn to_text(snapshot: &DriveSnapshot) -> String {
    let identity = &snapshot.identity;
    let mut out = String::new();

    out.push_str(&format!("{}  ({})\n", identity.model, identity.bus));
    out.push_str(&format!("  id        : {}\n", identity.stable_id));
    out.push_str(&format!("  path      : {}\n", identity.os_path));
    if let Some(serial) = &identity.serial {
        out.push_str(&format!("  serial    : {serial}\n"));
    }
    if let Some(firmware) = &identity.firmware {
        out.push_str(&format!("  firmware  : {firmware}\n"));
    }
    if identity.capacity_bytes > 0 {
        out.push_str(&format!(
            "  capacity  : {}\n",
            format_bytes(identity.capacity_bytes)
        ));
    }
    if let Some(hours) = snapshot.power_on_hours() {
        out.push_str(&format!("  power-on  : {}\n", format_hours(hours)));
    }
    if let Some(rpm) = identity.rotation_rpm {
        if rpm == 0 {
            out.push_str("  media     : solid state\n");
        } else {
            out.push_str(&format!("  media     : {rpm} RPM\n"));
        }
    }

    out.push_str(&format!(
        "  {}\n",
        score_line(
            "health",
            snapshot.health.score,
            Some(snapshot.health.verdict.as_str())
        )
    ));
    out.push_str(&format!(
        "  {}\n",
        score_line("perf", snapshot.performance.score, None)
    ));

    match (snapshot.temperature.current_c, &snapshot.temperature.source) {
        (Some(value), Some(source)) => {
            out.push_str(&format!("  temp      : {value:.1} C ({source})\n"));
        }
        (Some(value), None) => out.push_str(&format!("  temp      : {value:.1} C\n")),
        (None, _) => out.push_str("  temp      : unavailable\n"),
    }

    if let Some(smart) = &snapshot.smart {
        out.push_str(&format!(
            "  smart     : {} attributes\n",
            smart.attributes.len()
        ));
    }
    if let Some(nvme) = &snapshot.nvme {
        out.push_str(&format!(
            "  nvme      : used {}%, spare {}%, media errors {}\n",
            nvme.percentage_used, nvme.available_spare, nvme.media_errors
        ));
    }
    if let Some(scsi) = &snapshot.scsi {
        if let Some(defects) = scsi.grown_defects {
            out.push_str(&format!("  defects   : {defects} grown\n"));
        }
    }

    for warning in &snapshot.warnings {
        out.push_str(&format!(
            "  warning   : [{}] {}\n",
            warning.severity_str(),
            warning.message
        ));
    }

    out
}

pub fn snapshots_to_text(snapshots: &[DriveSnapshot]) -> String {
    let mut out = String::new();
    for (index, snapshot) in snapshots.iter().enumerate() {
        if index > 0 {
            out.push('\n');
        }
        out.push_str(&to_text(snapshot));
    }
    out
}

/// Column widths for [`summary_table`]. Fixed so the output is stable enough to
/// use as a golden file.
const COL_DEVICE: usize = 26;
const COL_MODEL: usize = 26;
const COL_BUS: usize = 7;

fn truncate(value: &str, width: usize) -> String {
    if value.chars().count() <= width {
        value.to_string()
    } else {
        let kept: String = value.chars().take(width.saturating_sub(1)).collect();
        format!("{kept}~")
    }
}

/// One line per drive: health, performance, temperature and the verdict.
///
/// This is the table a person reads first; `to_text` is the per-drive detail.
pub fn summary_table(snapshots: &[DriveSnapshot]) -> String {
    let mut out = String::new();
    out.push_str(&format!(
        "{:<COL_DEVICE$} {:<COL_MODEL$} {:<COL_BUS$} {:>6} {:>5} {:>6} {:>10}  {}\n",
        "DEVICE", "MODEL", "BUS", "HEALTH", "PERF", "TEMP", "POWER-ON", "VERDICT"
    ));

    for snapshot in snapshots {
        let identity = &snapshot.identity;
        let health = snapshot
            .health
            .score
            .map_or_else(|| "n/a".to_string(), |score| format!("{score}%"));
        let performance = snapshot
            .performance
            .score
            .map_or_else(|| "n/a".to_string(), |score| format!("{score}%"));
        let temperature = snapshot
            .temperature
            .current_c
            .map_or_else(|| "-".to_string(), |value| format!("{value:.0} C"));
        let power_on = snapshot.power_on_hours().map_or_else(
            || "-".to_string(),
            |hours| {
                let days = hours / 24;
                if days == 0 {
                    format!("{hours} h")
                } else {
                    format!("{days} d")
                }
            },
        );

        out.push_str(&format!(
            "{:<COL_DEVICE$} {:<COL_MODEL$} {:<COL_BUS$} {:>6} {:>5} {:>6} {:>10}  {}\n",
            truncate(&identity.os_path, COL_DEVICE),
            truncate(&identity.model, COL_MODEL),
            identity.bus.as_str(),
            health,
            performance,
            temperature,
            power_on,
            snapshot.health.verdict.as_str()
        ));
    }

    out
}

/// Compact machine-readable form of [`summary_table`].
///
/// The full snapshot (with contributors and notes) stays available through
/// `--json` on the detail commands; this is the shape a GUI or a status bar
/// consumes.
pub fn summary_json(snapshots: &[DriveSnapshot], engine: &str) -> Result<String> {
    let drives: Vec<serde_json::Value> = snapshots
        .iter()
        .map(|snapshot| {
            serde_json::json!({
                "id": snapshot.identity.stable_id,
                "model": snapshot.identity.model,
                "bus": snapshot.identity.bus.as_str(),
                "health": snapshot.health.score,
                "verdict": snapshot.health.verdict.as_str(),
                "performance": snapshot.performance.score,
                "temperature_c": snapshot.temperature.current_c,
                "power_on_hours": snapshot.power_on_hours(),
                "remaining_days": snapshot.lifetime.as_ref().and_then(|life| life.remaining_days),
                "warnings": snapshot.warnings.len(),
            })
        })
        .collect();

    let document = serde_json::json!({
        "schema_version": 1,
        "engine": engine,
        "drives": drives,
    });
    serde_json::to_string_pretty(&document).map_err(|error| HdsError::Other(error.to_string()))
}

trait WarningSeverityText {
    fn severity_str(&self) -> &'static str;
}

impl WarningSeverityText for hds_core::Warning {
    fn severity_str(&self) -> &'static str {
        match self.severity {
            hds_core::WarningSeverity::Info => "info",
            hds_core::WarningSeverity::Warning => "warn",
            hds_core::WarningSeverity::Error => "error",
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{DriveIdentity, HostInfo};
    use hds_smart::{parse_raw, RawDriveData};

    fn imported_snapshots() -> Vec<DriveSnapshot> {
        let capture = hds_capture::import_hds_dir(
            std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("../../fixtures/hds"),
        )
        .unwrap();
        capture
            .drives
            .iter()
            .map(|drive: &RawDriveData| parse_raw(drive, HostInfo::current()))
            .collect()
    }

    #[test]
    fn text_contains_core_fields() {
        let snapshots = imported_snapshots();
        let st500 = snapshots
            .iter()
            .find(|snapshot| snapshot.identity.model.contains("ST500LM021"))
            .unwrap();
        let text = to_text(st500);
        assert!(text.contains("ST500LM021-1KJ152"));
        assert!(text.contains("W62D6F0R"));
        assert!(text.contains("17654 h"));
        assert!(text.contains("37.0 C"));
        assert!(text.contains("not computed"));
    }

    #[test]
    fn json_round_trips() {
        let snapshots = imported_snapshots();
        let json = snapshots_to_json(&snapshots).unwrap();
        let decoded: Vec<DriveSnapshot> = serde_json::from_str(&json).unwrap();
        assert_eq!(decoded.len(), snapshots.len());
        assert_eq!(decoded[0].identity.model, snapshots[0].identity.model);
    }

    #[test]
    fn byte_and_hour_formatting() {
        assert_eq!(format_bytes(512), "512 B");
        assert_eq!(format_bytes(500_107_862_016), "465.8 GiB");
        assert_eq!(format_hours(0), "0 h");
        assert_eq!(format_hours(25), "25 h (1 d 1 h)");
    }

    #[test]
    fn summary_table_has_a_header_and_one_row_per_drive() {
        let snapshots = imported_snapshots();
        let text = summary_table(&snapshots);
        let lines: Vec<&str> = text.lines().collect();
        assert_eq!(lines.len(), snapshots.len() + 1);
        assert!(lines[0].starts_with("DEVICE"));
        assert!(lines[0].contains("HEALTH"));
        assert!(lines[0].contains("PERF"));
        assert!(lines[0].contains("TEMP"));
        assert!(text.contains("n/a"), "unscored drives print n/a");
        assert!(text.contains("ST3500418AS"));
    }

    #[test]
    fn summary_json_carries_the_schema_version() {
        let snapshots = imported_snapshots();
        let json = summary_json(&snapshots, "test-engine").unwrap();
        let decoded: serde_json::Value = serde_json::from_str(&json).unwrap();
        assert_eq!(decoded["schema_version"], 1);
        assert_eq!(decoded["engine"], "test-engine");
        assert_eq!(decoded["drives"].as_array().unwrap().len(), snapshots.len());
    }

    #[test]
    fn long_values_are_trimmed_with_a_tilde() {
        assert_eq!(truncate("short", 10), "short");
        let trimmed = truncate("a-very-long-model-name", 10);
        assert_eq!(trimmed.chars().count(), 10);
        assert!(trimmed.ends_with('~'));
    }

    #[test]
    fn empty_snapshot_is_renderable() {
        let snapshot = DriveSnapshot::new(DriveIdentity::default(), HostInfo::current());
        let text = to_text(&snapshot);
        assert!(text.contains("Unknown"));
        assert!(text.contains("not computed"));
    }
}
