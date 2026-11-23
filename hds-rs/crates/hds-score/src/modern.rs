//! The `modern` profile: `NVMe`/SSD-aware scoring.
//!
//! HDS 5.30.8 predates the `NVMe` health log as a first-class source, and its
//! `NVMe` path was not decompiled. Rather than pretend to parity, this profile
//! implements a small, documented model built only from values the drive
//! reports itself:
//!
//! * `NVMe` health is the minimum of wear (`percentage_used`), the spare margin,
//!   a media-error constraint and the critical-warning bits.
//! * ATA/SSD health starts from the HDS accumulator and is additionally
//!   constrained by wear and by the defect counters that matter for flash.
//! * Performance is the HDS ATA formula when a transfer mode exists; `NVMe` has
//!   no negotiated mode, so no performance score is invented.

use hds_core::ScoreContributor;

use crate::context::DriveContext;
use crate::health::HealthOutcome;
use crate::performance::PerformanceOutcome;

/// `NVMe` critical-warning bits, from the `NVMe` base specification.
const WARN_SPARE_BELOW_THRESHOLD: u8 = 0x01;
const WARN_TEMPERATURE: u8 = 0x02;
const WARN_RELIABILITY_DEGRADED: u8 = 0x04;
const WARN_READ_ONLY: u8 = 0x08;
const WARN_VOLATILE_BACKUP_FAILED: u8 = 0x10;

pub(crate) fn nvme_health(ctx: &DriveContext<'_>) -> HealthOutcome {
    let mut outcome = HealthOutcome::default();

    let Some(nvme) = ctx.snapshot.nvme.as_ref() else {
        outcome
            .notes
            .push("no NVMe SMART/Health log was captured".to_string());
        return outcome;
    };

    let mut score = 100_i64;

    let wear = i64::from(nvme.percentage_used);
    let wear_score = (100 - wear).clamp(0, 100);
    if wear_score < score {
        score = wear_score;
    }
    outcome.contributors.push(ScoreContributor {
        key: "modern.wear".to_string(),
        value: wear_score.to_string(),
        weight: None,
        detail: format!("percentage_used is {} %", nvme.percentage_used),
    });

    // Spare margin: 20 % when the drive is at or below its own threshold.
    let spare = i64::from(nvme.available_spare);
    let threshold = i64::from(nvme.available_spare_threshold);
    let spare_score = if spare <= threshold {
        20
    } else if threshold >= 100 {
        100
    } else {
        (20 + 80 * (spare - threshold) / (100 - threshold)).clamp(0, 100)
    };
    if spare_score < score {
        score = spare_score;
    }
    outcome.contributors.push(ScoreContributor {
        key: "modern.spare".to_string(),
        value: spare_score.to_string(),
        weight: None,
        detail: format!("available spare {spare} % against the drive threshold {threshold} %"),
    });

    if nvme.media_errors > 0 {
        let capped = 40;
        if capped < score {
            score = capped;
        }
        outcome.contributors.push(ScoreContributor {
            key: "modern.media_errors".to_string(),
            value: capped.to_string(),
            weight: None,
            detail: format!("{} media errors were reported", nvme.media_errors),
        });
    }

    let warning = nvme.critical_warning;
    if warning & WARN_READ_ONLY != 0 {
        score = 0;
        outcome
            .notes
            .push("critical warning bit 0x08: the drive is in read-only mode".to_string());
    }
    if warning & WARN_RELIABILITY_DEGRADED != 0 && score > 20 {
        score = 20;
        outcome
            .notes
            .push("critical warning bit 0x04: reliability degraded".to_string());
    }
    if warning & WARN_SPARE_BELOW_THRESHOLD != 0 && score > 20 {
        score = 20;
        outcome
            .notes
            .push("critical warning bit 0x01: spare capacity below threshold".to_string());
    }
    if warning & WARN_VOLATILE_BACKUP_FAILED != 0 && score > 10 {
        score = 10;
        outcome
            .notes
            .push("critical warning bit 0x10: volatile memory backup failed".to_string());
    }
    if warning & WARN_TEMPERATURE != 0 {
        outcome.notes.push(
            "critical warning bit 0x02: the drive is above its thermal threshold".to_string(),
        );
    }

    if nvme.unsafe_shutdowns > 0 {
        outcome.notes.push(format!(
            "{} unsafe shutdowns were recorded",
            nvme.unsafe_shutdowns
        ));
    }

    outcome.score = Some(u8::try_from(score.clamp(0, 100)).unwrap_or(0));
    outcome
}

/// Extra constraints the modern profile layers on top of the HDS accumulator.
pub(crate) fn apply_flash_constraints(ctx: &DriveContext<'_>, outcome: &mut HealthOutcome) {
    let Some(score) = outcome.score else {
        return;
    };
    let mut current = i64::from(score);

    // Media wearout indicator: 100 is new, 0 is worn out.
    if let Some(attr) = ctx.attr(233) {
        let value = i64::from(attr.current).clamp(0, 100);
        if value < current {
            current = value;
            outcome.contributors.push(ScoreContributor {
                key: "modern.wearout".to_string(),
                value: value.to_string(),
                weight: None,
                detail: "attribute 233 media wearout indicator is the remaining endurance"
                    .to_string(),
            });
        }
    }

    // Defect counters, with flash-appropriate severity.
    for (id, key, severe_at, cap_at_severe, cap_at_any) in [
        (5_u8, "reallocated", 10_u64, 40_i64, 70_i64),
        (197, "pending", 10, 30, 60),
        (198, "uncorrectable", 1, 40, 60),
        (199, "crc", 1, 80, 80),
    ] {
        if let Some(raw) = ctx.raw(id) {
            if raw == 0 {
                continue;
            }
            let capped = if raw >= severe_at {
                cap_at_severe
            } else {
                cap_at_any
            };
            if capped < current {
                current = capped;
            }
            outcome.contributors.push(ScoreContributor {
                key: format!("modern.{key}"),
                value: raw.to_string(),
                weight: None,
                detail: format!("attribute {id} raw {raw} caps health at {capped}"),
            });
        }
    }

    outcome.score = Some(u8::try_from(current.clamp(0, 100)).unwrap_or(0));
}

/// The modern profile has no independent performance model for drives without a
/// negotiated transfer mode; it reuses the HDS one and says so.
pub(crate) fn annotate_performance(outcome: &mut PerformanceOutcome) {
    if outcome.score.is_none() {
        outcome.notes.push(
            "the modern profile does not invent a performance score without a measured \
             transfer mode or a throughput benchmark"
                .to_string(),
        );
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{
        AttrStatus, AttributeClass, BusKind, DriveIdentity, DriveSnapshot, HostInfo, NvmeSmart,
        SmartAttribute, SmartData,
    };

    fn nvme(percentage_used: u8, spare: u8, threshold: u8, media_errors: u64) -> NvmeSmart {
        NvmeSmart {
            percentage_used,
            available_spare: spare,
            available_spare_threshold: threshold,
            media_errors,
            ..NvmeSmart::default()
        }
    }

    fn snapshot(nvme: NvmeSmart) -> DriveSnapshot {
        let mut snapshot = DriveSnapshot::new(
            DriveIdentity {
                bus: BusKind::Nvme,
                model: "TEST NVME".to_string(),
                is_ssd: Some(true),
                ..DriveIdentity::default()
            },
            HostInfo::current(),
        );
        snapshot.nvme = Some(nvme);
        snapshot
    }

    fn attr(id: u8, current: u8, raw: u64) -> SmartAttribute {
        let mut bytes = [0_u8; 6];
        bytes[..6].copy_from_slice(&raw.to_le_bytes()[..6]);
        SmartAttribute {
            id,
            name: format!("attr{id}"),
            class: AttributeClass::Unknown,
            flags: 0x0003,
            current,
            worst: current,
            threshold: 0,
            raw: bytes,
            status: AttrStatus::Ok,
        }
    }

    #[test]
    fn fresh_nvme_scores_one_hundred() {
        let snapshot = snapshot(nvme(0, 100, 10, 0));
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(nvme_health(&ctx).score, Some(100));
    }

    #[test]
    fn wear_drives_the_score() {
        let snapshot = snapshot(nvme(30, 100, 10, 0));
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(nvme_health(&ctx).score, Some(70));
    }

    #[test]
    fn media_errors_cap_at_forty() {
        let snapshot = snapshot(nvme(0, 100, 10, 3));
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(nvme_health(&ctx).score, Some(40));
    }

    #[test]
    fn read_only_warning_is_zero() {
        let mut log = nvme(0, 100, 10, 0);
        log.critical_warning = WARN_READ_ONLY;
        let snapshot = snapshot(log);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(nvme_health(&ctx).score, Some(0));
    }

    #[test]
    fn spare_below_threshold_caps_at_twenty() {
        let snapshot = snapshot(nvme(0, 5, 10, 0));
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(nvme_health(&ctx).score, Some(20));
    }

    #[test]
    fn spare_margin_is_linear_above_the_threshold() {
        // spare 55, threshold 10 -> 20 + 80*45/90 = 60
        let snapshot = snapshot(nvme(0, 55, 10, 0));
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(nvme_health(&ctx).score, Some(60));
    }

    #[test]
    fn flash_constraints_lower_an_ata_score() {
        let mut snapshot = DriveSnapshot::new(
            DriveIdentity {
                bus: BusKind::Sata,
                model: "TEST SSD".to_string(),
                is_ssd: Some(true),
                ..DriveIdentity::default()
            },
            HostInfo::current(),
        );
        snapshot.smart = Some(SmartData {
            attributes: vec![attr(233, 60, 0), attr(5, 100, 0)],
            ..SmartData::default()
        });
        let ctx = DriveContext::new(&snapshot);
        let mut outcome = HealthOutcome {
            score: Some(100),
            ..HealthOutcome::default()
        };
        apply_flash_constraints(&ctx, &mut outcome);
        assert_eq!(outcome.score, Some(60));
    }

    #[test]
    fn pending_sectors_cap_an_ata_ssd() {
        let mut snapshot = DriveSnapshot::new(
            DriveIdentity {
                bus: BusKind::Sata,
                model: "TEST SSD".to_string(),
                is_ssd: Some(true),
                ..DriveIdentity::default()
            },
            HostInfo::current(),
        );
        snapshot.smart = Some(SmartData {
            attributes: vec![attr(197, 100, 12)],
            ..SmartData::default()
        });
        let ctx = DriveContext::new(&snapshot);
        let mut outcome = HealthOutcome {
            score: Some(100),
            ..HealthOutcome::default()
        };
        apply_flash_constraints(&ctx, &mut outcome);
        assert_eq!(outcome.score, Some(30));
    }
}
