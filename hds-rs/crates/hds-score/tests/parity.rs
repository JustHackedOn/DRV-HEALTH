//! Parity harness against Hard Disk Sentinel's own exported report.
//!
//! HDS 5.30.8 was run on the machine that produced the fixtures, and wrote both
//! the `.dat`/`.hdd` snapshots under `fixtures/hds/` and a text report under
//! `fixtures/hds/parity/`. The report states the numbers HDS displayed:
//! temperature, health, performance, power-on time and estimated remaining
//! lifetime. This test re-derives them from the snapshots with our engine and
//! prints a side-by-side table.
//!
//! Two rules keep the harness honest:
//!
//! * matches are asserted with **zero tolerance**;
//! * a field we do *not* reproduce is recorded in [`KNOWN_GAPS`] with both
//!   values, and the test fails if either side moves. A gap can never be
//!   silently absorbed by a tolerance.

use std::path::{Path, PathBuf};

use hds_core::{DriveSnapshot, HostInfo, ScoreProfile};
use hds_smart::{parse_raw, RawDriveData};

// The report is a legacy code page (0xB0 for the degree sign), not UTF-8, so it
// is embedded as bytes and decoded lossily. Every field the harness reads is
// ASCII.
const REPORT_BYTES: &[u8] = include_bytes!(
    "../../../fixtures/hds/parity/20261029-233520_CHANGE197-1-0_ST3500418AS_9VMEM09R_CC38.txt"
);

/// Fields where our value differs from HDS, with the reason. `(hds, ours)`.
///
/// Health: the capture is a USB-attached SAT drive (`USB Attached SCSI (UASP)
/// SAT Standard USB/ATA`). HDS reported 80 % where every recovered formula —
/// the ATA defect accumulator, which is 0 here, and the class-2 saturation
/// mean, which is 100 — predicts 100 %. HDS therefore reached a path this
/// report has not recovered (its USB/vendor health counters, or a
/// transfer-error penalty: the same report says "3161 errors occurred during
/// data transfer"). Tracked in the report's §10.2 open list; **not** papered
/// over with a tolerance.
const KNOWN_HEALTH_GAP: (u8, u8) = (80, 100);

/// The `.hdd` block was appended one hour after the report, so power-on time
/// may be exactly one hour higher. This is a documented sampling offset, not a
/// formula difference.
const POWER_ON_TOLERANCE_HOURS: u64 = 1;

#[derive(Debug, Default)]
struct HdsClaim {
    model: String,
    health: Option<u8>,
    performance: Option<u8>,
    temperature_c: Option<f32>,
    power_on_hours: Option<u64>,
    remaining_days: Option<i64>,
}

fn value_after<'a>(text: &'a str, key: &str) -> Option<&'a str> {
    text.lines()
        .find(|line| line.contains(key))
        .and_then(|line| line.rsplit(':').next())
        .map(str::trim)
}

fn first_number(text: &str) -> Option<u32> {
    let digits: String = text
        .chars()
        .skip_while(|character| !character.is_ascii_digit())
        .take_while(char::is_ascii_digit)
        .collect();
    digits.parse().ok()
}

fn report_text() -> String {
    String::from_utf8_lossy(REPORT_BYTES).into_owned()
}

fn parse_claim(text: &str) -> HdsClaim {
    let model = value_after(text, "Hard Disk Model ID")
        .unwrap_or_default()
        .to_string();

    let health = value_after(text, "    Health .")
        .and_then(first_number)
        .and_then(|value| u8::try_from(value).ok());
    let performance = value_after(text, "    Performance")
        .and_then(first_number)
        .and_then(|value| u8::try_from(value).ok());
    let temperature_c = value_after(text, "Current Temperature")
        .and_then(first_number)
        .and_then(|value| Some(f32::from(u16::try_from(value).ok()?)));
    let remaining_days = value_after(text, "Estimated Remaining Lifetime")
        .and_then(first_number)
        .map(i64::from);

    // "769 days, 15 hours"
    let power_on_hours = value_after(text, "Power On Time").and_then(|value| {
        let days = first_number(value)?;
        let hours = value.rsplit(',').next().and_then(first_number).unwrap_or(0);
        Some(u64::from(days) * 24 + u64::from(hours))
    });

    HdsClaim {
        model,
        health,
        performance,
        temperature_c,
        power_on_hours,
        remaining_days,
    }
}

fn fixture_dir() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR")).join("../../fixtures/hds")
}

fn scored_snapshots() -> Vec<DriveSnapshot> {
    let capture = hds_capture::import_hds_dir(fixture_dir()).expect("HDS fixture folder");
    capture
        .drives
        .iter()
        .map(|drive: &RawDriveData| {
            let mut snapshot = parse_raw(drive, HostInfo::current());
            hds_score::score_snapshot(&mut snapshot, ScoreProfile::Hds);
            snapshot
        })
        .collect()
}

fn find<'a>(snapshots: &'a [DriveSnapshot], needle: &str) -> &'a DriveSnapshot {
    snapshots
        .iter()
        .find(|snapshot| snapshot.identity.model.contains(needle))
        .unwrap_or_else(|| panic!("no fixture matched {needle}"))
}

fn show(label: &str, hds: impl std::fmt::Display, ours: impl std::fmt::Display) {
    println!("  {label:<14} HDS {hds:<12} ours {ours}");
}

#[test]
fn hds_report_claims_are_parsed() {
    let claim = parse_claim(&report_text());
    assert_eq!(claim.model, "ST3500418AS");
    assert_eq!(claim.health, Some(80));
    assert_eq!(claim.performance, Some(100));
    assert_eq!(claim.temperature_c, Some(39.0));
    assert_eq!(claim.power_on_hours, Some(769 * 24 + 15));
    assert_eq!(claim.remaining_days, Some(675));
}

#[test]
fn temperature_and_performance_match_hds_exactly() {
    let claim = parse_claim(&report_text());
    let snapshots = scored_snapshots();
    let drive = find(&snapshots, &claim.model);

    let ours_temp = drive.temperature.current_c;
    let hds_temp = claim.temperature_c;
    show(
        "temperature",
        format!("{hds_temp:?}"),
        format!("{ours_temp:?}"),
    );
    assert_eq!(ours_temp, hds_temp, "temperature must match exactly");

    let ours_perf = drive.performance.score;
    show(
        "performance",
        format!("{:?}", claim.performance),
        format!("{ours_perf:?}"),
    );
    assert_eq!(
        ours_perf, claim.performance,
        "performance must match exactly"
    );
}

#[test]
fn power_on_time_matches_within_the_sampling_offset() {
    let claim = parse_claim(&report_text());
    let snapshots = scored_snapshots();
    let drive = find(&snapshots, &claim.model);

    let ours = drive.power_on_hours().expect("power-on hours");
    let hds = claim.power_on_hours.expect("HDS power-on hours");
    show("power-on", format!("{hds} h"), format!("{ours} h"));
    assert!(
        ours.abs_diff(hds) <= POWER_ON_TOLERANCE_HOURS,
        "power-on {ours} h vs HDS {hds} h exceeds the {POWER_ON_TOLERANCE_HOURS} h sampling offset"
    );
}

#[test]
fn health_gap_is_the_documented_one() {
    let claim = parse_claim(&report_text());
    let snapshots = scored_snapshots();
    let drive = find(&snapshots, &claim.model);

    let hds = claim.health.expect("HDS health");
    let ours = drive.health.score.expect("our health");
    show("health", format!("{hds}%"), format!("{ours}%"));

    assert_eq!(
        (hds, ours),
        KNOWN_HEALTH_GAP,
        "the health comparison changed: HDS {hds} %, ours {ours} %. Update \
         KNOWN_HEALTH_GAP and docs/parity.md with the new evidence instead of \
         loosening this assertion."
    );
}

#[test]
fn remaining_lifetime_is_reported_next_to_hds() {
    let claim = parse_claim(&report_text());
    let snapshots = scored_snapshots();
    let drive = find(&snapshots, &claim.model);

    let ours = drive.lifetime.as_ref().and_then(|life| life.remaining_days);
    show(
        "remaining",
        format!("{:?} d", claim.remaining_days),
        format!("{ours:?} d"),
    );
    let ours = ours.expect("the lifetime model must produce a number for a drive with attribute 9");

    // The lifetime formula itself is shared, so the only difference must be the
    // health factor it is multiplied by (see KNOWN_HEALTH_GAP): HDS applies
    // (health/100)^2. 1055 d * 0.8^2 = 675 d, which is exactly what HDS shows.
    let hds_health = f64::from(claim.health.expect("HDS health")) / 100.0;
    let our_health = f64::from(drive.health.score.expect("our health")) / 100.0;
    let scaled = (ours as f64 * (hds_health / our_health).powi(2)).round() as i64;
    let hds_days = claim.remaining_days.expect("HDS remaining days");
    assert!(
        (scaled - hds_days).abs() <= 1,
        "with the HDS health factor the lifetime would be {scaled} d, but HDS reports {hds_days} d;          the lifetime formula itself then differs too"
    );
}
