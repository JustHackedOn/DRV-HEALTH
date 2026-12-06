//! Desktop scan orchestration for the native `hds-gui` window.
//!
//! This module owns the only data path the window uses: enumerate (or open a
//! capture), probe raw bytes, parse with `hds-smart`, score with `hds-score` and
//! map the result to [`model::GuiScan`]. It is deliberately UI-free, so it
//! can be unit-tested without a display or a webview.

#![forbid(unsafe_code)]

pub mod model;

use std::path::Path;
#[cfg(any(target_os = "linux", test))]
use std::path::PathBuf;

use hds_capture::Capture;
use hds_core::{DriveIdentity, DriveSnapshot, HostInfo, ScoreProfile, Warning, WarningSeverity};
use hds_probe::Probe;
use hds_score::DISPLAY_CEILING_DAYS;
use hds_smart::parse_raw;
use model::{GuiAttribute, GuiContributor, GuiDrive, GuiHost, GuiNote, GuiScan, ScanSource};

/// Version of the view model the frontend expects.
pub const VIEW_SCHEMA_VERSION: u16 = 1;

/// Argument the elevated collector is started with. `main` handles it before
/// any window exists, so the privileged run never creates a webview.
pub const ELEVATED_SCAN_FLAG: &str = "--elevated-scan";

/// Temp-file prefix the elevated collector may write to; also the guard that
/// keeps the privileged helper from being pointed at an arbitrary path.
const HELPER_PREFIX: &str = "hds-gui-";

/// How long the window waits for the password prompt. After this the privileged
/// child is killed and the scan continues unprivileged, so a prompt nobody
/// answers cannot leave the window spinning forever.
#[cfg(target_os = "linux")]
const ELEVATION_TIMEOUT: std::time::Duration = std::time::Duration::from_secs(120);

/// Map a CLI-style profile name to the engine profile. Unknown names fall back
/// to the `hds` parity profile, never to "no scoring".
pub fn parse_profile(name: &str) -> ScoreProfile {
    match name {
        "modern" => ScoreProfile::Modern,
        "raw" => ScoreProfile::Raw,
        _ => ScoreProfile::Hds,
    }
}

/// The native probe for this platform, identical to the CLI's choice.
#[cfg(windows)]
pub fn native_probe() -> Box<dyn Probe> {
    Box::new(hds_probe_windows::WindowsProbe::new())
}

#[cfg(target_os = "linux")]
pub fn native_probe() -> Box<dyn Probe> {
    Box::new(hds_probe_linux::LinuxProbe::new())
}

#[cfg(target_os = "macos")]
pub fn native_probe() -> Box<dyn Probe> {
    Box::new(hds_probe_macos::MacOsProbe::new())
}

#[cfg(not(any(windows, target_os = "linux", target_os = "macos")))]
pub fn native_probe() -> Box<dyn Probe> {
    Box::new(hds_probe::MockProbe::default())
}

/// Probe every drive on this machine with the most rights available.
///
/// Raw SMART needs administrator rights. An unprivileged window therefore runs
/// the collector through the OS password prompt (polkit on Linux) and reads its
/// result, instead of living with half a drive's data — or running the webview
/// itself as root. When that is refused the unprivileged scan still happens,
/// and `elevation_note` says why, so the banner can explain itself.
pub fn scan_live(profile: ScoreProfile) -> Result<GuiScan, String> {
    let probe = native_probe();
    if probe.is_elevated() {
        return scan_with(probe.as_ref(), profile, None);
    }

    match elevated_scan(profile) {
        Ok(scan) => Ok(scan),
        Err(reason) => scan_with(probe.as_ref(), profile, Some(reason)),
    }
}

/// The read-only probe loop. A drive that cannot be read becomes an error
/// warning on its own card; it never hides the other drives.
fn scan_with(
    probe: &dyn Probe,
    profile: ScoreProfile,
    elevation_note: Option<String>,
) -> Result<GuiScan, String> {
    let host = HostInfo::current();
    let identities = probe
        .enumerate()
        .map_err(|error| format!("enumerating drives: {error}"))?;

    let mut snapshots = Vec::with_capacity(identities.len());
    for identity in identities {
        match probe.probe(&identity) {
            Ok(raw) => {
                let mut snapshot = parse_raw(&raw, host.clone());
                hds_score::score_snapshot(&mut snapshot, profile);
                snapshots.push(snapshot);
            }
            Err(error) => {
                let mut snapshot = DriveSnapshot::new(identity, host.clone());
                snapshot.add_warning(Warning::error("probe_failed", error.to_string()));
                hds_score::score_snapshot(&mut snapshot, profile);
                snapshots.push(snapshot);
            }
        }
    }

    let mut scan = build_scan(
        &snapshots,
        "live",
        "live hardware",
        host,
        probe.is_elevated(),
    );
    scan.host.elevation_note = elevation_note;
    Ok(scan)
}

/// Run this same executable as root through polkit and return what it saw.
#[cfg(target_os = "linux")]
fn elevated_scan(profile: ScoreProfile) -> Result<GuiScan, String> {
    elevated_scan_with(Path::new("pkexec"), profile)
}

#[cfg(target_os = "linux")]
fn elevated_scan_with(polkit: &Path, profile: ScoreProfile) -> Result<GuiScan, String> {
    let exe =
        std::env::current_exe().map_err(|error| format!("locating the hds executable: {error}"))?;
    let path = helper_path();
    let _ = std::fs::remove_file(&path);

    let mut child = std::process::Command::new(polkit)
        .arg(&exe)
        .arg(ELEVATED_SCAN_FLAG)
        .arg(&path)
        .arg(profile_name(profile))
        .spawn()
        .map_err(|error| format!("the elevated collector could not start: {error}"))?;

    // polkit exits non-zero when the password prompt is dismissed; the caller
    // then falls back rather than reporting a failed scan.
    let status = wait_with_timeout(&mut child, ELEVATION_TIMEOUT)?;
    if !status.success() {
        return Err(format!("the elevated collector exited with {status}"));
    }

    let text = std::fs::read_to_string(&path)
        .map_err(|error| format!("reading the elevated result: {error}"))?;
    let _ = std::fs::remove_file(&path);
    serde_json::from_str(&text).map_err(|error| format!("decoding the elevated result: {error}"))
}

/// Wait for the privileged child, killing it instead of blocking the scan
/// forever when the prompt is ignored.
#[cfg(target_os = "linux")]
fn wait_with_timeout(
    child: &mut std::process::Child,
    timeout: std::time::Duration,
) -> Result<std::process::ExitStatus, String> {
    let deadline = std::time::Instant::now() + timeout;
    loop {
        match child.try_wait() {
            Ok(Some(status)) => return Ok(status),
            Ok(None) => {}
            Err(error) => return Err(format!("waiting for the elevated collector: {error}")),
        }

        if std::time::Instant::now() >= deadline {
            let _ = child.kill();
            let _ = child.wait();
            return Err(format!(
                "the elevated collector did not answer within {} seconds",
                timeout.as_secs()
            ));
        }

        std::thread::sleep(std::time::Duration::from_millis(50));
    }
}

#[cfg(not(target_os = "linux"))]
fn elevated_scan(_profile: ScoreProfile) -> Result<GuiScan, String> {
    Err("no elevated collector on this platform; start hds as administrator".to_string())
}

#[cfg(target_os = "linux")]
fn profile_name(profile: ScoreProfile) -> &'static str {
    match profile {
        ScoreProfile::Modern => "modern",
        ScoreProfile::Raw => "raw",
        ScoreProfile::Hds => "hds",
    }
}

/// Temp file the elevated collector writes. The name carries the window's pid
/// so two open windows cannot overwrite each other's result.
#[cfg(any(target_os = "linux", test))]
fn helper_path() -> PathBuf {
    std::env::temp_dir().join(format!("{HELPER_PREFIX}{}.json", std::process::id()))
}

/// Body of the privileged run: scan, then hand the finished view model back to
/// the window through a temp file. Refuses any path outside the temp directory
/// with our prefix, so the helper cannot be aimed at `/etc/...` as root.
pub fn run_elevated_scan_helper(path: &Path, profile: ScoreProfile) -> Result<(), String> {
    let temp = std::env::temp_dir();
    let name_ok = path
        .extension()
        .is_some_and(|ext| ext.eq_ignore_ascii_case("json"))
        && path
            .file_name()
            .and_then(std::ffi::OsStr::to_str)
            .is_some_and(|name| name.starts_with(HELPER_PREFIX));

    if path.parent() != Some(temp.as_path()) || !name_ok {
        return Err(format!(
            "refusing to write {}: the elevated collector only writes {HELPER_PREFIX}*.json inside {}",
            path.display(),
            temp.display()
        ));
    }

    // The helper is already the escalated process: running the normal scan here
    // would try to escalate a second time and stack polkit prompts. Refuse
    // instead, and say what happened.
    let probe = native_probe();
    if !probe.is_elevated() {
        return Err(
            "the elevated collector needs administrator rights; it was started without \
             them, so nothing was scanned and nothing was written"
                .to_string(),
        );
    }

    let scan = scan_with(probe.as_ref(), profile, None)?;
    let json =
        serde_json::to_string(&scan).map_err(|error| format!("encoding the scan: {error}"))?;
    std::fs::write(path, json).map_err(|error| format!("writing {}: {error}", path.display()))
}

/// Score a saved capture — the way to look at data collected with `sudo hds
/// probe` from an unprivileged window.
pub fn scan_capture(path: &Path, profile: ScoreProfile) -> Result<GuiScan, String> {
    let capture = Capture::load(path)
        .map_err(|error| format!("loading capture {}: {error}", path.display()))?;
    let host = capture.host.clone();
    let elevated = host.elevated;

    let snapshots = capture
        .drives
        .iter()
        .map(|raw| {
            let mut snapshot = parse_raw(raw, host.clone());
            hds_score::score_snapshot(&mut snapshot, profile);
            snapshot
        })
        .collect::<Vec<_>>();

    let mut scan = build_scan(
        &snapshots,
        "capture",
        &path.display().to_string(),
        host,
        elevated,
    );

    // The capture format carries no timestamp and parsing sets `collected_at`
    // to now, so the file's own time is the only honest "captured at" we have.
    if let Some(stamp) = capture_timestamp(path) {
        scan.scanned_at = stamp
            .format(&time::format_description::well_known::Rfc3339)
            .unwrap_or(scan.scanned_at);
    }

    Ok(scan)
}

/// Modification time of the capture file, or `None` when it cannot be read.
fn capture_timestamp(path: &Path) -> Option<time::OffsetDateTime> {
    let modified = std::fs::metadata(path).ok()?.modified().ok()?;
    Some(time::OffsetDateTime::from(modified))
}

/// Map already-scored snapshots into the view model.
pub fn build_scan(
    snapshots: &[DriveSnapshot],
    kind: &str,
    label: &str,
    host: HostInfo,
    elevated: bool,
) -> GuiScan {
    GuiScan {
        schema_version: VIEW_SCHEMA_VERSION,
        engine: hds_score::ENGINE_VERSION.to_string(),
        source: ScanSource {
            kind: kind.to_string(),
            label: label.to_string(),
        },
        scanned_at: time::OffsetDateTime::now_utc()
            .format(&time::format_description::well_known::Rfc3339)
            .unwrap_or_default(),
        host: GuiHost {
            os: host.os,
            arch: host.arch,
            elevated,
            hostname: host.hostname,
            elevation_note: None,
        },
        drives: snapshots.iter().map(drive_from).collect(),
    }
}

fn drive_from(snapshot: &DriveSnapshot) -> GuiDrive {
    let identity = &snapshot.identity;
    let power_on_hours = snapshot.power_on_hours();
    let lifetime = snapshot.lifetime.as_ref();

    GuiDrive {
        id: identity.stable_id.clone(),
        model: identity.model.clone(),
        serial: identity.serial.clone(),
        firmware: identity.firmware.clone(),
        bus: identity.bus.as_str().to_string(),
        os_path: identity.os_path.clone(),
        capacity_bytes: identity.capacity_bytes,
        capacity_label: capacity_label(identity.capacity_bytes),
        media: media_label(identity),
        power_on_hours,
        power_on_label: power_on_label(power_on_hours),
        health: snapshot.health.score,
        verdict: snapshot.health.verdict.as_str().to_string(),
        performance: snapshot.performance.score,
        temperature_c: snapshot.temperature.current_c,
        temperature_label: temperature_label(snapshot.temperature.current_c),
        temperature_source: snapshot.temperature.source.clone(),
        lifetime_days: lifetime.and_then(|report| report.remaining_days),
        lifetime_label: lifetime_label(lifetime),
        lifetime_basis: lifetime.map(|report| report.basis.clone()),
        health_notes: snapshot.health.notes.clone(),
        performance_notes: snapshot.performance.notes.clone(),
        temperature_notes: snapshot.temperature.notes.clone(),
        contributors: snapshot
            .health
            .contributors
            .iter()
            .map(contributor_from)
            .collect(),
        performance_components: snapshot
            .performance
            .components
            .iter()
            .map(contributor_from)
            .collect(),
        attributes: snapshot
            .smart
            .as_ref()
            .map(|smart| smart.attributes.iter().map(attribute_from).collect())
            .unwrap_or_default(),
        warnings: snapshot.warnings.iter().map(note_from).collect(),
        has_error: snapshot
            .warnings
            .iter()
            .any(|warning| warning.severity == WarningSeverity::Error),
    }
}

fn attribute_from(attribute: &hds_core::SmartAttribute) -> GuiAttribute {
    // Explicit tokens, not `Debug`: the UI styles and labels depend on these
    // names, and `Debug` would give `PreFail` -> `prefail`.
    let class = match attribute.class {
        hds_core::AttributeClass::Life => "life",
        hds_core::AttributeClass::Defect => "defect",
        hds_core::AttributeClass::Performance => "performance",
        hds_core::AttributeClass::Temperature => "temperature",
        hds_core::AttributeClass::Informational => "informational",
        hds_core::AttributeClass::Vendor => "vendor",
        hds_core::AttributeClass::Unknown => "unknown",
    };
    let status = match attribute.status {
        hds_core::AttrStatus::Ok => "ok",
        hds_core::AttrStatus::PreFail => "pre_fail",
        hds_core::AttrStatus::Failing => "failing",
        hds_core::AttrStatus::Unknown => "unknown",
    };

    GuiAttribute {
        id: attribute.id,
        name: attribute.name.clone(),
        class: class.to_string(),
        current: attribute.current,
        worst: attribute.worst,
        threshold: attribute.threshold,
        raw: attribute.raw_u64(),
        raw_hex: format!("0x{:x}", attribute.raw_u64()),
        status: status.to_string(),
        pre_failure: attribute.is_pre_failure(),
    }
}

fn contributor_from(contributor: &hds_core::ScoreContributor) -> GuiContributor {
    GuiContributor {
        key: contributor.key.clone(),
        value: contributor.value.clone(),
        weight: contributor.weight,
        detail: contributor.detail.clone(),
    }
}

fn note_from(warning: &Warning) -> GuiNote {
    GuiNote {
        level: match warning.severity {
            WarningSeverity::Info => "info",
            WarningSeverity::Warning => "warning",
            WarningSeverity::Error => "error",
        }
        .to_string(),
        code: warning.code.clone(),
        message: warning.message.clone(),
    }
}

fn media_label(identity: &DriveIdentity) -> String {
    if identity.is_ssd() {
        return "SSD".to_string();
    }
    match identity.rotation_rpm {
        Some(rpm) if rpm > 0 => format!("{rpm} RPM"),
        _ => "unknown".to_string(),
    }
}

fn capacity_label(bytes: u64) -> String {
    const GIB: f64 = 1024.0 * 1024.0 * 1024.0;
    // Zero means the size was not read (an unprivileged probe), not an empty disk.
    if bytes == 0 {
        return "unknown".to_string();
    }
    let gib = bytes as f64 / GIB;
    if gib >= 1.0 {
        format!("{gib:.1} GiB")
    } else {
        format!("{:.0} MiB", bytes as f64 / (1024.0 * 1024.0))
    }
}

/// Same shape the CLI prints: `472 h`, `19 d 16 h`.
fn power_on_label(hours: Option<u64>) -> String {
    let Some(hours) = hours else {
        return "n/a".to_string();
    };
    let days = hours / 24;
    if days == 0 {
        format!("{hours} h")
    } else {
        format!("{days} d {} h", hours % 24)
    }
}

fn temperature_label(celsius: Option<f32>) -> String {
    celsius.map_or_else(|| "n/a".to_string(), |value| format!("{value:.0} °C"))
}

fn lifetime_label(report: Option<&hds_core::LifetimeReport>) -> String {
    let Some(report) = report else {
        return "n/a".to_string();
    };
    match report.remaining_days {
        Some(days) if report.capped || days >= DISPLAY_CEILING_DAYS => {
            "more than 1000 days".to_string()
        }
        Some(days) if days <= 0 => "budget used up".to_string(),
        Some(days) => format!("{days} days"),
        None => "n/a".to_string(),
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{DriveIdentity, HostInfo};

    fn snapshot() -> DriveSnapshot {
        DriveSnapshot::new(DriveIdentity::default(), HostInfo::current())
    }

    #[test]
    fn missing_input_becomes_na_not_zero() {
        let scan = build_scan(&[snapshot()], "live", "test", HostInfo::current(), false);
        let drive = &scan.drives[0];
        assert_eq!(drive.health, None);
        // Never scored at all: the engine says "not computed", not a number.
        assert_eq!(drive.verdict, "not_computed");
        assert_eq!(drive.temperature_label, "n/a");
        assert_eq!(drive.lifetime_label, "n/a");
        assert_eq!(drive.power_on_label, "n/a");
        assert!(drive.attributes.is_empty());
    }

    #[test]
    fn labels_follow_the_engine_values() {
        let mut snapshot = snapshot();
        hds_score::score_snapshot(&mut snapshot, ScoreProfile::Hds);
        let scan = build_scan(&[snapshot], "live", "test", HostInfo::current(), true);
        assert_eq!(scan.source.kind, "live");
        assert!(scan.host.elevated);
        assert_eq!(scan.engine, hds_score::ENGINE_VERSION);
        assert_eq!(scan.drives[0].verdict, "unknown");
    }

    #[test]
    fn formatting_helpers_are_explicit() {
        assert_eq!(power_on_label(Some(472)), "19 d 16 h");
        assert_eq!(power_on_label(Some(5)), "5 h");
        assert_eq!(power_on_label(None), "n/a");
        assert_eq!(temperature_label(Some(41.4)), "41 °C");
        assert_eq!(temperature_label(None), "n/a");
        assert_eq!(capacity_label(128_035_676_160), "119.2 GiB");
    }

    /// The GUI must show the same numbers as the CLI for the reference
    /// fixtures. These are the values `hds report --capture` prints in
    /// `docs/parity-linux.md` (T2).
    #[test]
    fn fixture_values_match_the_cli_baseline() {
        let dir = std::path::Path::new(env!("CARGO_MANIFEST_DIR"))
            .join("../../fixtures/hds")
            .canonicalize()
            .expect("fixtures/hds must exist");
        let capture = hds_capture::import_hds_dir(&dir).expect("import fixtures");

        let mut snapshots = Vec::new();
        for raw in &capture.drives {
            let mut snapshot = parse_raw(raw, capture.host.clone());
            hds_score::score_snapshot(&mut snapshot, ScoreProfile::Hds);
            snapshots.push(snapshot);
        }
        let scan = build_scan(
            &snapshots,
            "capture",
            "fixtures",
            capture.host.clone(),
            false,
        );

        let find = |needle: &str| {
            scan.drives
                .iter()
                .find(|drive| drive.model.contains(needle))
                .unwrap_or_else(|| panic!("drive {needle} missing from the scan"))
        };

        let seagate = find("ST3500418AS");
        assert_eq!(seagate.health, Some(100));
        assert_eq!(seagate.performance, Some(100));
        assert_eq!(seagate.temperature_label, "39 °C");
        assert_eq!(seagate.power_on_label, "769 d 16 h");
        assert_eq!(seagate.verdict, "healthy");
        assert!(!seagate.attributes.is_empty());

        let wdc = find("WD2500AAKX");
        assert_eq!(wdc.health, Some(41));
        assert_eq!(wdc.verdict, "critical");

        let samsung = find("MZ7TE128HMGR");
        assert_eq!(samsung.health, Some(96));
        assert_eq!(samsung.performance, Some(80));
    }

    #[test]
    fn the_elevated_collector_refuses_to_write_outside_its_temp_file() {
        let error = run_elevated_scan_helper(Path::new("/etc/hds-gui-1.json"), ScoreProfile::Hds)
            .expect_err("a path outside the temp directory must be refused");
        assert!(error.contains("refusing to write"), "{error}");

        let wrong_name = std::env::temp_dir().join("elsewhere.json");
        assert!(
            run_elevated_scan_helper(&wrong_name, ScoreProfile::Hds).is_err(),
            "a file without our prefix must be refused"
        );
    }

    #[test]
    #[cfg(target_os = "linux")]
    fn a_silent_helper_is_killed_after_the_timeout() {
        let mut child = std::process::Command::new("sleep")
            .arg("30")
            .spawn()
            .expect("sleep must start");
        let started = std::time::Instant::now();

        let error = wait_with_timeout(&mut child, std::time::Duration::from_millis(200))
            .expect_err("a helper that never answers must time out");

        assert!(error.contains("did not answer"), "{error}");
        assert!(started.elapsed() < std::time::Duration::from_secs(5));
        assert!(
            child.try_wait().expect("try_wait").is_some(),
            "the helper must be killed, not left running"
        );
    }

    #[test]
    fn the_collector_refuses_to_scan_without_administrator_rights() {
        if native_probe().is_elevated() {
            return; // running as root: the refusal is not reachable
        }

        let path = helper_path();
        let error = run_elevated_scan_helper(&path, ScoreProfile::Hds)
            .expect_err("an unprivileged collector must refuse instead of asking again");

        assert!(error.contains("administrator rights"), "{error}");
        assert!(!path.exists(), "nothing may be written without rights");
    }

    #[test]
    #[cfg(target_os = "linux")]
    fn a_missing_polkit_helper_is_reported_not_panicked() {
        let error = elevated_scan_with(
            Path::new("/nonexistent/pkexec-for-tests"),
            ScoreProfile::Hds,
        )
        .expect_err("an absent polkit binary must be an error string");
        assert!(error.contains("could not start"), "{error}");
    }

    #[test]
    fn the_elevated_result_file_lives_in_the_temp_directory() {
        let path = helper_path();
        assert_eq!(path.parent(), Some(std::env::temp_dir().as_path()));
        assert_eq!(path.extension(), Some(std::ffi::OsStr::new("json")));
        assert!(path
            .file_name()
            .and_then(std::ffi::OsStr::to_str)
            .is_some_and(|name| name.starts_with(HELPER_PREFIX)));
    }

    #[test]
    fn profile_names_map_to_the_engine() {
        assert_eq!(parse_profile("modern"), ScoreProfile::Modern);
        assert_eq!(parse_profile("raw"), ScoreProfile::Raw);
        assert_eq!(parse_profile("hds"), ScoreProfile::Hds);
        assert_eq!(parse_profile("nonsense"), ScoreProfile::Hds);
    }
}
