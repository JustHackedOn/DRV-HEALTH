//! Performance scoring: the HDS `hds` profile.
//!
//! Three unrelated formulas share only the 0…100 output convention:
//!
//! * ATA (`FUN_00508100`) — negotiated transfer-mode ratio, a fixed baseline,
//!   a pending-sector penalty, a seek component, and an SSD cap.
//! * Class 2 (`FUN_00507e80`) — the **maximum** threshold distance over the
//!   attributes flagged `flags & 4`.
//! * Vendor/USB `0x17` (`FUN_00549f78`) — a product of error-counter penalties.

use hds_core::ScoreContributor;

use crate::context::{DriveContext, TransportClass};
use crate::hds_trunc;
use crate::profile::ModelProfile;
use crate::saturation::saturation_fraction;

/// Result of one performance computation.
#[derive(Debug, Default)]
pub(crate) struct PerformanceOutcome {
    pub score: Option<u8>,
    pub components: Vec<ScoreContributor>,
    pub notes: Vec<String>,
}

/// HDS pins the base score to 50 when the transfer field holds the SATA-6G
/// generation sentinel `0x100`.
const SATA_6G_SENTINEL: &str = "6.0 GB/S";

pub(crate) fn hds_performance(
    ctx: &DriveContext<'_>,
    profile: &ModelProfile,
) -> PerformanceOutcome {
    match ctx.transport {
        TransportClass::Ata | TransportClass::NonAta => ata_performance(ctx, profile),
        TransportClass::ScsiClass2 => class2_performance(ctx),
        TransportClass::VendorUsb => vendor_performance(ctx),
        TransportClass::Nvme => {
            let mut outcome = PerformanceOutcome::default();
            outcome.notes.push(
                "NVMe exposes no negotiated transfer mode and HDS 5.30.8's NVMe performance path \
                 was not decompiled; no performance score is reported"
                    .to_string(),
            );
            outcome
        }
        TransportClass::Unknown => {
            let mut outcome = PerformanceOutcome::default();
            outcome
                .notes
                .push("transport class is unknown; no performance formula applies".to_string());
            outcome
        }
    }
}

fn ata_performance(ctx: &DriveContext<'_>, profile: &ModelProfile) -> PerformanceOutcome {
    let mut outcome = PerformanceOutcome::default();

    // Without a SMART attribute table the pending-sector term would read a
    // missing attribute 197 as zero and the score would be 75 % of a guess.
    // A table that exists but lacks 197 is still scored (HDS counts it as 0).
    if ctx
        .snapshot
        .smart
        .as_ref()
        .is_none_or(|smart| smart.attributes.is_empty())
    {
        outcome.notes.push(
            "no SMART attribute table was read, so the pending-sector term is unknown and              performance is not computed"
                .to_string(),
        );
        return outcome;
    }

    // No transfer mode at all means the probe could not read IDENTIFY (a raw
    // read without privileges, or a bus that does not report one). The rest of
    // the formula would then add its 25-point baseline and 25-point seek term
    // to an unknown ratio and print a confident 100 %, so refuse to score
    // instead of inventing one.
    let Some(transfer) = ctx.snapshot.identity.transfer.as_ref() else {
        outcome.notes.push(
            "no negotiated transfer mode was captured (raw access unavailable or not reported by \
             the probe), so performance is not computed"
                .to_string(),
        );
        return outcome;
    };
    if transfer.current.is_none() && transfer.max.is_none() {
        outcome
            .notes
            .push("the transfer-mode record is empty, so performance is not computed".to_string());
        return outcome;
    }

    let current = transfer.current.unwrap_or(0);
    let max = transfer.max.unwrap_or(0);

    // (1) transfer-mode ratio, ceiling 50.
    let mut perf = if current == 0 {
        // HDS also accepts a second mode pair (`+0x22` vs `+0x25`) here; we do
        // not carry that pair, so an unknown current mode scores 0.
        if max == 0 {
            50.0
        } else {
            0.0
        }
    } else if max == 0 {
        0.0
    } else {
        (f64::from(current) / f64::from(max)) * 50.0
    };
    if perf > 50.0 {
        perf = 50.0;
    }

    // The SATA-6G sentinel replaces the ratio with a flat 50.
    let label = transfer.label.as_deref().unwrap_or_default().to_uppercase();
    if label.contains(SATA_6G_SENTINEL) {
        perf = 50.0;
        outcome.notes.push(
            "transfer mode reports SATA 6 Gb/s, which HDS treats as the generation sentinel and \
             pins to a base of 50"
                .to_string(),
        );
    }

    outcome.components.push(ScoreContributor {
        key: "perf.transfer_mode".to_string(),
        value: format!("{perf:.2}"),
        weight: None,
        detail: format!("current mode {current} against maximum mode {max}, scaled to 50"),
    });

    // (2) fixed +25 baseline and (3) pending-sector penalty.
    let pending = ctx.raw(197).unwrap_or(0);
    let pending_penalty = f64::from(u32::try_from(pending.min(25)).unwrap_or(25));
    perf += 25.0 - pending_penalty;
    outcome.components.push(ScoreContributor {
        key: "perf.pending_sectors".to_string(),
        value: format!("-{pending_penalty:.0}"),
        weight: None,
        detail: format!(
            "attribute 197 reports {pending} pending sectors; HDS charges 25 minus the count, \
             capped at 25"
        ),
    });

    // (4) seek component: 25 by default, replaced by the truncated saturation
    // fraction when the model counts attribute 8.
    let mut seek = 25.0_f64;
    if let Some(attr) = ctx.attr(8) {
        if ctx.model_contains_any(&profile.seek_counted_models) {
            seek = hds_trunc(saturation_fraction(attr.threshold, attr.current)).clamp(0, 1) as f64;
            outcome.notes.push(
                "the model profile counts attribute 8, so HDS replaces the 25-point seek \
                 component with the truncated 0…1 saturation fraction"
                    .to_string(),
            );
        }
    }
    perf += seek;
    outcome.components.push(ScoreContributor {
        key: "perf.seek".to_string(),
        value: format!("+{seek:.0}"),
        weight: None,
        detail: "seek-time component (25 unless attribute 8 is counted for this model)".to_string(),
    });

    let mut score = hds_trunc(perf).clamp(0, 100);

    // (5) SSD cap at 80 unless the model profile exempts it.
    if ctx.is_ssd() && !ctx.model_contains_any(&profile.ssd_perf_exempt) && score > 80 {
        score = 80;
        outcome.components.push(ScoreContributor {
            key: "perf.ssd_cap".to_string(),
            value: "80".to_string(),
            weight: None,
            detail: "HDS caps an SSD whose controller is not in its known list at 80".to_string(),
        });
    }

    outcome.score = Some(u8::try_from(score).unwrap_or(0));
    outcome
}

fn class2_performance(ctx: &DriveContext<'_>) -> PerformanceOutcome {
    let mut outcome = PerformanceOutcome::default();

    let Some(smart) = ctx.snapshot.smart.as_ref() else {
        outcome
            .notes
            .push("no SMART attribute table; class-2 performance cannot be computed".to_string());
        return outcome;
    };

    let mut score = 0_i64;
    let mut considered = 0_u32;

    for attr in &smart.attributes {
        if attr.id == 0 || attr.flags & 4 != 4 {
            continue;
        }
        considered += 1;

        let worst = i32::from(attr.worst);
        let threshold = i32::from(attr.threshold);

        if worst < threshold {
            outcome.notes.push(format!(
                "attribute {} reports worst {worst} below its threshold {threshold}, which HDS \
                 scores as 0",
                attr.id
            ));
            outcome.score = Some(0);
            return outcome;
        }

        let value = if worst > 100 {
            100.0
        } else if threshold == 100 {
            0.0
        } else {
            (f64::from(worst - threshold) / f64::from(100 - threshold)) * 100.0
        };
        let rounded = hds_trunc(value);
        if rounded > score {
            score = rounded;
        }
        outcome.components.push(ScoreContributor {
            key: format!("perf.class2.{}", attr.id),
            value: format!("{value:.2}"),
            weight: None,
            detail: format!("worst {worst} against threshold {threshold}"),
        });
    }

    if considered == 0 {
        outcome.notes.push(
            "no attribute is flagged for performance scoring, which HDS treats as 100".to_string(),
        );
        score = 100;
    }

    outcome.score = Some(u8::try_from(score.clamp(0, 100)).unwrap_or(0));
    outcome
}

fn vendor_performance(ctx: &DriveContext<'_>) -> PerformanceOutcome {
    let mut outcome = PerformanceOutcome::default();
    let counters = ["FF_0015", "FF_0016", "FF_001A"];
    outcome.notes.push(format!(
        "HDS would multiply three vendor counters ({}) as 1 − count/30 each with a floor of 7; \
         those counters are not exposed by this backend, so no performance score is reported",
        counters.join(", ")
    ));
    let _ = ctx;
    outcome
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{
        AttrStatus, AttributeClass, BusKind, DriveIdentity, DriveSnapshot, HostInfo,
        SmartAttribute, SmartData, TransferMode,
    };

    fn attr(id: u8, current: u8, worst: u8, threshold: u8, raw: u64, flags: u16) -> SmartAttribute {
        let mut bytes = [0_u8; 6];
        bytes[..6].copy_from_slice(&raw.to_le_bytes()[..6]);
        SmartAttribute {
            id,
            name: format!("attr{id}"),
            class: AttributeClass::Unknown,
            flags,
            current,
            worst,
            threshold,
            raw: bytes,
            status: AttrStatus::Ok,
        }
    }

    fn snapshot(
        bus: BusKind,
        attributes: Vec<SmartAttribute>,
        transfer: Option<TransferMode>,
    ) -> DriveSnapshot {
        let mut snapshot = DriveSnapshot::new(
            DriveIdentity {
                bus,
                model: "TEST DRIVE".to_string(),
                rotation_rpm: Some(7200),
                transfer,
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
    fn full_mode_clean_drive_scores_one_hundred() {
        let snapshot = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 0, 3)],
            Some(TransferMode {
                current: Some(100),
                max: Some(100),
                label: None,
            }),
        );
        let ctx = DriveContext::new(&snapshot);
        let outcome = hds_performance(&ctx, &ModelProfile::default());
        assert_eq!(outcome.score, Some(100));
    }

    /// Regression: a drive whose SMART read failed scored 80 % because the
    /// missing attribute 197 was read as zero pending sectors.
    #[test]
    fn no_smart_table_means_no_performance_score() {
        let mut snapshot = snapshot(
            BusKind::Sata,
            Vec::new(),
            Some(TransferMode {
                current: Some(5),
                max: Some(6),
                label: None,
            }),
        );
        let ctx = DriveContext::new(&snapshot);
        let outcome = hds_performance(&ctx, &ModelProfile::default());
        assert_eq!(outcome.score, None);
        assert!(outcome
            .notes
            .iter()
            .any(|n| n.contains("no SMART attribute table")));

        snapshot.smart = None;
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_performance(&ctx, &ModelProfile::default()).score, None);
    }

    #[test]
    fn downshifted_mode_loses_half_of_the_base() {
        let snapshot = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 0, 3)],
            Some(TransferMode {
                current: Some(50),
                max: Some(100),
                label: None,
            }),
        );
        let ctx = DriveContext::new(&snapshot);
        // 25 ratio + 25 baseline + 25 seek = 75
        assert_eq!(
            hds_performance(&ctx, &ModelProfile::default()).score,
            Some(75)
        );
    }

    #[test]
    fn pending_sectors_cost_up_to_twenty_five() {
        let snapshot = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 10, 3)],
            Some(TransferMode {
                current: Some(100),
                max: Some(100),
                label: None,
            }),
        );
        let ctx = DriveContext::new(&snapshot);
        // 50 + 25 - 10 + 25 = 90
        assert_eq!(
            hds_performance(&ctx, &ModelProfile::default()).score,
            Some(90)
        );
    }

    #[test]
    fn unknown_current_mode_with_a_maximum_scores_zero_base() {
        let snapshot = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 0, 3)],
            Some(TransferMode {
                current: None,
                max: Some(100),
                label: None,
            }),
        );
        let ctx = DriveContext::new(&snapshot);
        // 0 ratio + 25 baseline + 25 seek
        assert_eq!(
            hds_performance(&ctx, &ModelProfile::default()).score,
            Some(50)
        );
    }

    #[test]
    fn sata_6g_label_pins_the_base_to_fifty() {
        let snapshot = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 0, 3)],
            Some(TransferMode {
                current: Some(1),
                max: Some(10),
                label: Some("SATA 6.0 Gb/s".to_string()),
            }),
        );
        let ctx = DriveContext::new(&snapshot);
        // 50 sentinel base + 25 baseline + 25 seek
        assert_eq!(
            hds_performance(&ctx, &ModelProfile::default()).score,
            Some(100)
        );
    }

    #[test]
    fn ssd_is_capped_at_eighty() {
        let mut snapshot = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 0, 3)],
            Some(TransferMode {
                current: Some(100),
                max: Some(100),
                label: None,
            }),
        );
        snapshot.identity.is_ssd = Some(true);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(
            hds_performance(&ctx, &ModelProfile::default()).score,
            Some(80)
        );
    }

    #[test]
    fn exempt_ssd_keeps_one_hundred() {
        let mut snapshot = snapshot(
            BusKind::Sata,
            vec![attr(197, 100, 100, 0, 0, 3)],
            Some(TransferMode {
                current: Some(100),
                max: Some(100),
                label: None,
            }),
        );
        snapshot.identity.is_ssd = Some(true);
        let ctx = DriveContext::new(&snapshot);
        let profile = ModelProfile {
            ssd_perf_exempt: vec!["TEST DRIVE".to_string()],
            ..ModelProfile::default()
        };
        assert_eq!(hds_performance(&ctx, &profile).score, Some(100));
    }

    #[test]
    fn missing_transfer_mode_yields_no_performance_score() {
        // A drive with no SMART table and no negotiated mode used to score a
        // confident 100 %; it must report nothing instead.
        let snapshot = snapshot(BusKind::Sata, Vec::new(), None);
        let ctx = DriveContext::new(&snapshot);
        let outcome = hds_performance(&ctx, &ModelProfile::default());
        assert_eq!(outcome.score, None);
        assert!(outcome
            .notes
            .iter()
            .any(|note| note.contains("performance is not computed")));
    }

    #[test]
    fn empty_transfer_record_yields_no_performance_score() {
        let snapshot = snapshot(
            BusKind::Sata,
            Vec::new(),
            Some(TransferMode {
                current: None,
                max: None,
                label: None,
            }),
        );
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(hds_performance(&ctx, &ModelProfile::default()).score, None);
    }

    #[test]
    fn class2_takes_the_maximum_threshold_distance() {
        // flags & 4 set, worst 61 threshold 45 -> (16/55)*100 = 29.09 -> 29
        let snapshot = snapshot(
            BusKind::Sas,
            vec![attr(190, 61, 61, 45, 0, 4), attr(1, 100, 100, 6, 0, 4)],
            None,
        );
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(
            hds_performance(&ctx, &ModelProfile::default()).score,
            Some(100)
        );
    }

    #[test]
    fn class2_below_threshold_is_zero() {
        let snapshot = snapshot(BusKind::Sas, vec![attr(190, 40, 40, 45, 0, 4)], None);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(
            hds_performance(&ctx, &ModelProfile::default()).score,
            Some(0)
        );
    }

    #[test]
    fn class2_without_flagged_attributes_is_one_hundred() {
        let snapshot = snapshot(BusKind::Sas, vec![attr(190, 61, 61, 45, 0, 0)], None);
        let ctx = DriveContext::new(&snapshot);
        assert_eq!(
            hds_performance(&ctx, &ModelProfile::default()).score,
            Some(100)
        );
    }
}
