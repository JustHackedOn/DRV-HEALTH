//! Health scoring: the HDS `hds` profile.
//!
//! Two unrelated families exist in HDS 5.30.8 and the transport class picks
//! one:
//!
//! * ATA (`FUN_0050aad4`): a **defect-counter accumulator** mapped through a
//!   two-segment curve, then `min()` with a per-attribute verdict.
//! * Class 2 (`FUN_0050c4d4`): the **arithmetic mean** of a saturation-ratio
//!   fraction over the pre-failure attributes.
//!
//! The non-ATA curve (`FUN_005091a0`) uses the same accumulator with different
//! constants; it is exposed here for captures that pin the transport class.

use hds_core::ScoreContributor;

use crate::context::{DriveContext, TransportClass};
use crate::profile::ModelProfile;
use crate::saturation::saturation_percent;
use crate::{hds_round, hds_trunc};

/// Result of one health computation.
#[derive(Debug, Default)]
pub(crate) struct HealthOutcome {
    pub score: Option<u8>,
    pub contributors: Vec<ScoreContributor>,
    pub notes: Vec<String>,
}

/// Piecewise curve that maps the accumulator to a percentage.
#[derive(Debug, Clone, Copy)]
pub(crate) struct Curve {
    /// First accumulator value in the low band (inclusive).
    low_start: u64,
    /// Last accumulator value in the low band (inclusive).
    low_end: u64,
    low_base: f64,
    low_span: f64,
    low_scale: f64,
    /// Last accumulator value in the middle band (inclusive).
    mid_end: u64,
    mid_divisor: f64,
    /// Above this the score collapses to 9 %.
    cutoff: u64,
}

/// `FUN_0050aad4`: 11…99 → 0.5…49 %, 100…300 → 50…100 %, >300 → 9 %.
const ATA_CURVE: Curve = Curve {
    low_start: 11,
    low_end: 99,
    low_base: 10.0,
    low_span: 90.0,
    low_scale: 50.0,
    mid_end: 300,
    mid_divisor: 2.0,
    cutoff: 300,
};

/// `FUN_005091a0`: 71…99 → 0.3…9.7 %, 100…1200 → 10…100 %, >1200 → 9 %.
const NON_ATA_CURVE: Curve = Curve {
    low_start: 71,
    low_end: 99,
    low_base: 70.0,
    low_span: 30.0,
    low_scale: 10.0,
    mid_end: 1200,
    mid_divisor: 10.0,
    cutoff: 1200,
};

/// Dispatch on the transport class.
pub(crate) fn hds_health(ctx: &DriveContext<'_>, profile: &ModelProfile) -> HealthOutcome {
    match ctx.transport {
        TransportClass::Ata => ata_health(ctx, profile, &ATA_CURVE),
        TransportClass::NonAta => ata_health(ctx, profile, &NON_ATA_CURVE),
        TransportClass::ScsiClass2 => class2_health(ctx, profile),
        TransportClass::Nvme => {
            let mut outcome = crate::modern::nvme_health(ctx);
            outcome.notes.push(
                "HDS 5.30.8's NVMe health routine was not decompiled, so this value comes from \
                 the documented modern model rather than HDS parity."
                    .to_string(),
            );
            outcome
        }
        TransportClass::VendorUsb => vendor_health(ctx, profile),
        TransportClass::Unknown => {
            let mut outcome = HealthOutcome::default();
            outcome.notes.push(format!(
                "transport class is unknown ({}); no health formula applies",
                ctx.transport_reason
            ));
            outcome
        }
    }
}

/// The ATA accumulator. `curve` selects the ATA or the non-ATA calibration.
fn ata_health(ctx: &DriveContext<'_>, profile: &ModelProfile, curve: &Curve) -> HealthOutcome {
    let mut outcome = HealthOutcome::default();

    if ctx.attribute_count() == 0 {
        outcome
            .notes
            .push("no SMART attributes were captured; health cannot be computed".to_string());
        return outcome;
    }

    let accumulator = defect_accumulator(ctx, &mut outcome);
    let curve_value = curve_score(accumulator, curve);
    let mut score = hds_round(curve_value).clamp(0, 100);

    outcome.contributors.push(ScoreContributor {
        key: "health.accumulator".to_string(),
        value: accumulator.to_string(),
        weight: None,
        detail: format!(
            "defect counters sum to {accumulator}; the {}-curve maps that to {curve_value:.2}",
            if curve.cutoff == 300 {
                "ATA"
            } else {
                "non-ATA"
            }
        ),
    });

    let (candidate, candidate_notes) = attribute_candidate(ctx);
    outcome.notes.extend(candidate_notes);
    if i64::from(candidate) < score {
        score = i64::from(candidate);
        outcome.contributors.push(ScoreContributor {
            key: "health.attribute_verdict".to_string(),
            value: candidate.to_string(),
            weight: None,
            detail: "a per-attribute verdict is lower than the accumulator result and wins"
                .to_string(),
        });
    }

    if let Some(cap) = profile.health_cap(&ctx.model_upper) {
        if i64::from(cap) < score {
            score = i64::from(cap);
            outcome.contributors.push(ScoreContributor {
                key: "health.model_cap".to_string(),
                value: cap.to_string(),
                weight: None,
                detail: "model profile caps the health score".to_string(),
            });
        }
    }

    outcome.score = Some(u8::try_from(score).unwrap_or(0));
    outcome
}

/// Exactly four branches add to the accumulator, and all four are defect
/// counters. `FUN_0051c7b0` / `FUN_00529644` / `FUN_004debac` are model
/// predicates we cannot recover; they default to "counted", which is the
/// behaviour for the drives in our fixture set.
fn defect_accumulator(ctx: &DriveContext<'_>, outcome: &mut HealthOutcome) -> u64 {
    let mut acc = 0_u64;

    // Attribute 5 (reallocated sector count), full weight.
    if let Some(attr) = ctx.attr(5) {
        let value = attr.raw_u64();
        if ctx.model_contains("SAMSUNG_SSD") {
            outcome.notes.push(
                "attribute 5 is ignored for SAMSUNG_SSD models, reproducing the HDS exemption"
                    .to_string(),
            );
        } else if value > 0 {
            acc = acc.saturating_add(value);
            outcome.contributors.push(ScoreContributor {
                key: "health.attr5".to_string(),
                value: value.to_string(),
                weight: Some(1.0),
                detail: "reallocated sector count, added in full".to_string(),
            });
        }
    }

    // Attribute 183 (runtime bad block), half weight.
    if let Some(attr) = ctx.attr(183) {
        let value = attr.raw_u64();
        if value > 0 {
            let half = value >> 1;
            acc = acc.saturating_add(half);
            outcome.contributors.push(ScoreContributor {
                key: "health.attr183".to_string(),
                value: value.to_string(),
                weight: Some(0.5),
                detail: "runtime bad block count, added at half weight".to_string(),
            });
        }
    }

    // Attributes 197 + 196, only when *both* pending counters are saturated and
    // both 5 and 198 are absent or zero.
    let pending = ctx.raw(197).unwrap_or(0);
    let offline_pending = ctx.raw(196).unwrap_or(0);
    let reallocated = ctx.raw(5).unwrap_or(0);
    let offline_uncorrectable = ctx.raw(198).unwrap_or(0);
    if pending > 99 && offline_pending > 99 && reallocated == 0 && offline_uncorrectable == 0 {
        let added = pending.saturating_add(offline_pending);
        acc = acc.saturating_add(added);
        outcome.contributors.push(ScoreContributor {
            key: "health.attr197+196".to_string(),
            value: added.to_string(),
            weight: Some(1.0),
            detail: "both pending-sector counters are saturated, so both are added".to_string(),
        });
    }

    // Attribute 198 (offline uncorrectable), full weight.
    if let Some(attr) = ctx.attr(198) {
        let value = attr.raw_u64();
        if value > 0 {
            acc = acc.saturating_add(value);
            outcome.contributors.push(ScoreContributor {
                key: "health.attr198".to_string(),
                value: value.to_string(),
                weight: Some(1.0),
                detail: "offline uncorrectable count, added in full".to_string(),
            });
        }
    }

    acc
}

fn curve_score(accumulator: u64, curve: &Curve) -> f64 {
    let mut score = 100.0_f64;
    if (curve.low_start..=curve.low_end).contains(&accumulator) {
        score = ((accumulator as f64 - curve.low_base) / curve.low_span) * curve.low_scale;
    } else if accumulator > curve.low_end && accumulator <= curve.mid_end {
        score = accumulator as f64 / curve.mid_divisor;
    }
    if accumulator > curve.cutoff && score > 9.0 {
        score = 9.0;
    }
    score.clamp(0.0, 100.0)
}

/// The per-attribute verdict (`uVar21`), which starts at 100.
///
/// HDS assigns rather than minimises, so when a drive exposes two of these
/// attributes the last one in table order wins. We take the minimum instead:
/// it is order-independent and never optimistic. That deviation is recorded in
/// `docs/scoring.md`.
fn attribute_candidate(ctx: &DriveContext<'_>) -> (u8, Vec<String>) {
    let mut candidate = 100_u8;
    let mut notes = Vec::new();

    // 0xAD / 173: SSD wear leveling count, linear against a 3000-unit design life.
    if let Some(attr) = ctx.attr(0xAD) {
        let raw = attr.raw_u64();
        if raw > 0 {
            candidate = candidate.min(if raw < 3000 {
                u8::try_from(100_u64.saturating_sub(raw * 100 / 3000)).unwrap_or(0)
            } else {
                0
            });
            notes.push(format!(
                "attribute 173 raw {raw} maps linearly against a 3000-unit design life"
            ));
        }
    }

    // 0xB1 / 177: wear leveling count, used only inside 90…99.
    if let Some(attr) = ctx.attr(0xB1) {
        let value = attr.current;
        if value > 0x59 && value < 100 {
            candidate = candidate.min(value);
            notes.push(format!(
                "attribute 177 normalized {value} is used as the wear verdict (band 90…99)"
            ));
            if ctx.model_contains("_840_") && ctx.power_on_hours().unwrap_or(u64::MAX) < 720 {
                candidate = 100;
                notes.push(
                    "Samsung 840 firmware workaround: under 720 power-on hours the wear verdict \
                     is forced to 100"
                        .to_string(),
                );
            }
        }
    }

    // 0xCA / 202: percent lifetime remaining.
    if let Some(attr) = ctx.attr(0xCA) {
        let raw = attr.raw_u64();
        if raw <= 100 {
            candidate = candidate.min(u8::try_from(100_u64.saturating_sub(raw)).unwrap_or(0));
            notes.push(format!(
                "attribute 202 raw {raw} is a remaining-lifetime percentage, inverted"
            ));
        }
    }

    // Hard vendor exception: Crucial CT128 reports a bogus lifetime.
    if ctx.model_contains("CRUCIAL") && ctx.model_contains("CT128") {
        candidate = 0;
        notes.push("Crucial CT128 is forced to 0 by the HDS vendor exception".to_string());
    }

    // 0xBB / 187: MTRON exposes its normalized value directly.
    if let Some(attr) = ctx.attr(0xBB) {
        if ctx.model_contains("MTRON") {
            candidate = candidate.min(attr.current);
            notes.push("MTRON reports attribute 187 as the health percentage directly".to_string());
        }
    }

    (candidate, notes)
}

/// `FUN_0050c4d4`: mean saturation ratio over the pre-failure attributes.
fn class2_health(ctx: &DriveContext<'_>, profile: &ModelProfile) -> HealthOutcome {
    let mut outcome = HealthOutcome::default();

    let Some(smart) = ctx.snapshot.smart.as_ref() else {
        outcome
            .notes
            .push("no SMART attribute table; class-2 health cannot be computed".to_string());
        return outcome;
    };

    let mut total = 0.0_f64;
    let mut considered = 0_u32;

    for attr in &smart.attributes {
        if attr.id == 0 || !attr.is_pre_failure() {
            continue;
        }
        // `FUN_0050c4d4` skips 0xE8 (232) with current 0 and the sentinel
        // threshold 5, but only for the `_PSSD` / ` PSSD` families.
        if attr.id == 0xE8
            && ctx.model_contains("_PSSD")
            && attr.current == 0
            && attr.threshold == 5
        {
            outcome.notes.push(
                "attribute 232 is skipped (current 0 with threshold 5 is the HDS PSSD sentinel)"
                    .to_string(),
            );
            continue;
        }
        let percent = saturation_percent(attr.threshold, attr.current);
        total += percent;
        considered += 1;
        outcome.contributors.push(ScoreContributor {
            key: format!("health.class2.{}", attr.id),
            value: format!("{percent:.2}"),
            weight: None,
            detail: format!(
                "current {} against threshold {}",
                attr.current, attr.threshold
            ),
        });
    }

    let mut score = if considered == 0 {
        outcome.notes.push(
            "no pre-failure attribute qualified, which HDS treats as a healthy 100".to_string(),
        );
        100
    } else {
        outcome.notes.push(
            "each term is FUN_0050c414(threshold, current); both call sites use the same \
             (+6, +4) record pair, but those field labels are conventional rather than proven \
             (docs/scoring.md 2.3)"
                .to_string(),
        );
        hds_trunc(total / f64::from(considered)).clamp(0, 100)
    };

    if let Some(cap) = profile.health_cap(&ctx.model_upper) {
        if i64::from(cap) < score {
            score = i64::from(cap);
        }
    }

    outcome.score = Some(u8::try_from(score).unwrap_or(0));
    outcome
}

/// Detection type `0x17`. HDS reads named vendor counters (`FF_0015` and
/// friends); we have no vendor counter table, so we fall back to the class-2
/// mean and say so instead of inventing a number.
fn vendor_health(ctx: &DriveContext<'_>, profile: &ModelProfile) -> HealthOutcome {
    let mut outcome = class2_health(ctx, profile);
    outcome.notes.push(
        "this drive is classified as the HDS vendor/USB type 0x17; HDS would read named vendor \
         counters, which are not implemented, so the class-2 mean is reported instead"
            .to_string(),
    );
    outcome
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{
        AttrStatus, AttributeClass, BusKind, DriveIdentity, DriveSnapshot, HostInfo,
        SmartAttribute, SmartData,
    };

    fn attr(id: u8, current: u8, worst: u8, threshold: u8, raw: u64) -> SmartAttribute {
        let mut bytes = [0_u8; 6];
        bytes[..6].copy_from_slice(&raw.to_le_bytes()[..6]);
        SmartAttribute {
            id,
            name: format!("attr{id}"),
            class: AttributeClass::Unknown,
            flags: 0x0003,
            current,
            worst,
            threshold,
            raw: bytes,
            status: AttrStatus::Ok,
        }
    }

    fn snapshot(bus: BusKind, attributes: Vec<SmartAttribute>) -> DriveSnapshot {
        let mut snapshot = DriveSnapshot::new(
            DriveIdentity {
                bus,
                model: "TEST DRIVE".to_string(),
                ..DriveIdentity::default()
            },
            HostInfo::current(),
        );
        snapshot.smart = Some(SmartData {
            attributes,
            ..SmartData::default()
        });
        snapshot
    }

    #[test]
    fn clean_drive_scores_one_hundred() {
        let snapshot = snapshot(
            BusKind::Sata,
            vec![attr(5, 100, 100, 10, 0), attr(9, 90, 90, 0, 1000)],
        );
        let ctx = DriveContext::new(&snapshot);
        let outcome = hds_health(&ctx, &ModelProfile::default());
        assert_eq!(outcome.score, Some(100));
    }

    #[test]
    fn reallocated_sectors_land_in_the_low_band() {
        // 11 reallocated sectors -> ((11-10)/90)*50 = 0.56 -> 1
        let snapshot = snapshot(BusKind::Sata, vec![attr(5, 100, 100, 10, 11)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = hds_health(&ctx, &ModelProfile::default());
        assert_eq!(outcome.score, Some(1));
    }

    #[test]
    fn ten_reallocated_sectors_stay_clean() {
        // The low band starts at 11, so 10 is still 100.
        let snapshot = snapshot(BusKind::Sata, vec![attr(5, 100, 100, 10, 10)]);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(100));
    }

    #[test]
    fn two_hundred_accumulator_is_one_hundred_percent() {
        let snapshot = snapshot(BusKind::Sata, vec![attr(5, 100, 100, 10, 200)]);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(100));
    }

    #[test]
    fn above_three_hundred_collapses_to_nine() {
        let snapshot = snapshot(BusKind::Sata, vec![attr(5, 100, 100, 10, 400)]);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(9));
    }

    #[test]
    fn runtime_bad_blocks_count_half() {
        // 20 bad blocks -> 10 -> below the low band -> 100.
        let snap = snapshot(BusKind::Sata, vec![attr(183, 100, 100, 0, 20)]);
        let ctx = DriveContext::new(&snap);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(100));

        // 40 -> 20 -> (20-10)/90*50 = 5.56 -> 6
        let snap = snapshot(BusKind::Sata, vec![attr(183, 100, 100, 0, 40)]);
        let ctx = DriveContext::new(&snap);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(6));
    }

    #[test]
    fn saturated_pending_pair_adds_both_counters() {
        // 197 = 100, 196 = 100 -> acc 200 -> 100 %.
        let snap = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 100), attr(196, 100, 100, 0, 100)],
        );
        let ctx = DriveContext::new(&snap);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(100));

        // One counter below 100 disables the whole branch.
        let snap = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 99), attr(196, 100, 100, 0, 100)],
        );
        let ctx = DriveContext::new(&snap);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(100));
    }

    #[test]
    fn wear_leveling_verdict_wins_over_the_accumulator() {
        let snapshot = snapshot(BusKind::Sata, vec![attr(177, 95, 95, 0, 0)]);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(95));
    }

    #[test]
    fn wear_leveling_outside_the_band_is_ignored() {
        let snapshot = snapshot(BusKind::Sata, vec![attr(177, 89, 89, 0, 0)]);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(100));
    }

    #[test]
    fn percent_lifetime_is_inverted() {
        let snapshot = snapshot(BusKind::Sata, vec![attr(202, 100, 100, 0, 40)]);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(60));
    }

    #[test]
    fn class2_is_the_mean_saturation_ratio() {
        // Two attributes: current 100/threshold 0 -> 1.0, current 50/threshold 0 -> 0.5.
        let snapshot = snapshot(
            BusKind::Sas,
            vec![attr(1, 100, 100, 0, 0), attr(3, 50, 50, 0, 0)],
        );
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(75));
    }

    #[test]
    fn class2_with_no_pre_failure_attribute_is_one_hundred() {
        let mut plain = attr(3, 50, 50, 0, 0);
        plain.flags = 0;
        let snapshot = snapshot(BusKind::Sas, vec![plain]);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(100));
    }

    #[test]
    fn class2_skips_attribute_232_only_for_pssd_models() {
        // PSSD with the 0/5 sentinel: the attribute is skipped, so only the
        // clean attribute contributes and the score stays 100.
        let mut snap = snapshot(
            BusKind::Sas,
            vec![attr(1, 100, 100, 0, 0), attr(0xE8, 0, 0, 5, 0)],
        );
        snap.identity.model = "TEST PSSD".to_string();
        let ctx = DriveContext::new(&snap);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(100));

        // The same table on a non-PSSD model counts 232 (fraction 0) and drags
        // the mean down to 50.
        let mut snap = snapshot(
            BusKind::Sas,
            vec![attr(1, 100, 100, 0, 0), attr(0xE8, 0, 0, 5, 0)],
        );
        snap.identity.model = "TEST DRIVE".to_string();
        let ctx = DriveContext::new(&snap);
        assert_eq!(hds_health(&ctx, &ModelProfile::default()).score, Some(50));
    }

    #[test]
    fn no_attributes_yields_no_score() {
        let snapshot = snapshot(BusKind::Sata, Vec::new());
        let ctx = DriveContext::new(&snapshot);
        let outcome = hds_health(&ctx, &ModelProfile::default());
        assert_eq!(outcome.score, None);
    }
}
