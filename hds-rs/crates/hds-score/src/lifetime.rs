//! Estimated remaining lifetime (`FUN_007d5a3c`).
//!
//! ```text
//! budget = configured_days > 0 ? configured_days : 1825
//! if 0 <= attr9 < 100:
//!     total_life = power_on_seconds / ((100 - attr9) / 100)
//!     if not ssd_family and total_life < budget: budget = total_life
//! remaining = budget - temperature_days*86400 - power_on_seconds
//! remaining = remaining * (health/100)^2
//! ```
//!
//! Two independent wear signals meet here: the linear extrapolation of
//! attribute 9 can only *shorten* the nominal budget, and the temperature
//! history can only shorten it further. Anything at or above 1000 days is
//! rendered as "more than 1000 days" — a real hard-coded ceiling in HDS, not a
//! rounding of a huge number.

use hds_core::LifetimeReport;

use crate::context::DriveContext;

/// Five-year nominal budget: `0x9660180` seconds.
pub const DEFAULT_BUDGET_DAYS: u32 = 1825;

/// HDS renders anything at or above this as "more than 1000 days".
pub const DISPLAY_CEILING_DAYS: i64 = 1000;

const SECONDS_PER_DAY: f64 = 86_400.0;

/// Temperature-stress days charged by `FUN_005d5ca4`.
///
/// HDS reads the drive's `Dates` history section and charges each record; we
/// charge each supplied sample. With no history the penalty is zero.
#[must_use]
pub fn temperature_penalty_days(samples_c: &[f32]) -> u32 {
    samples_c
        .iter()
        .map(|value| {
            if *value >= 56.0 {
                30
            } else if *value >= 52.0 {
                15
            } else if *value >= 48.0 {
                5
            } else {
                u32::from(*value >= 44.0)
            }
        })
        .sum()
}

pub(crate) fn estimate(
    ctx: &DriveContext<'_>,
    health: Option<u8>,
    budget_days: Option<u32>,
    temperature_samples_c: &[f32],
) -> Option<LifetimeReport> {
    let power_on_seconds = ctx.power_on_seconds()?;

    let mut notes = Vec::new();
    let mut basis = String::from("nominal budget");
    let configured = budget_days.filter(|days| *days > 0);
    let mut budget = f64::from(configured.unwrap_or(DEFAULT_BUDGET_DAYS)) * SECONDS_PER_DAY;
    if configured.is_some() {
        basis = "configured budget".to_string();
    }

    // Attribute 9 is the normalized power-on-hours percentage; the consumed
    // share is 100 - attr9.
    let mut wear_pct = None;
    if let Some(normalized) = ctx.current(9) {
        if normalized < 100 {
            let wear = 100 - normalized;
            wear_pct = Some(f32::from(wear));
            let consumed = f64::from(wear) / 100.0;
            let total_life = power_on_seconds as f64 / consumed;
            notes.push(format!(
                "attribute 9 is at {normalized}/100, so {wear} % of life is consumed; that \
                 extrapolates to {:.0} days of total life",
                total_life / SECONDS_PER_DAY
            ));
            if !ctx.is_ssd() && total_life < budget {
                budget = total_life;
                basis = "wear extrapolation from attribute 9".to_string();
            }
        } else {
            notes.push(
                "attribute 9 is still at 100/100, so no wear extrapolation is applied".to_string(),
            );
        }
    } else {
        notes.push("attribute 9 is absent, so the nominal budget is used unchanged".to_string());
    }

    let penalty_days = temperature_penalty_days(temperature_samples_c);
    if penalty_days > 0 {
        notes.push(format!(
            "{penalty_days} temperature-stress days were charged from {:.0} history samples",
            temperature_samples_c.len() as f64
        ));
    }

    let health_factor = f64::from(health.unwrap_or(100)) / 100.0;
    let mut remaining =
        budget - f64::from(penalty_days) * SECONDS_PER_DAY - power_on_seconds as f64;
    remaining *= health_factor * health_factor;

    if remaining < 0.0 {
        notes.push("the estimate is negative, which HDS reports as exhausted life".to_string());
    }

    let capped = remaining
        >= f64::from(i32::try_from(DISPLAY_CEILING_DAYS).unwrap_or(1000)) * SECONDS_PER_DAY;
    let days = (remaining / SECONDS_PER_DAY).floor();
    let remaining_days = if days.is_finite() {
        Some(i64::try_from(days as i128).unwrap_or(i64::MAX))
    } else {
        None
    };

    Some(LifetimeReport {
        remaining_days,
        capped,
        wear_pct,
        temp_penalty_days: penalty_days,
        health_factor: health_factor as f32,
        basis,
        notes,
    })
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{
        AttrStatus, AttributeClass, BusKind, DriveIdentity, DriveSnapshot, HostInfo,
        SmartAttribute, SmartData,
    };

    fn attr(id: u8, current: u8, raw: u64) -> SmartAttribute {
        let mut bytes = [0_u8; 6];
        bytes[..6].copy_from_slice(&raw.to_le_bytes()[..6]);
        SmartAttribute {
            id,
            name: format!("attr{id}"),
            class: AttributeClass::Life,
            flags: 0x32,
            current,
            worst: current,
            threshold: 0,
            raw: bytes,
            status: AttrStatus::Ok,
        }
    }

    fn snapshot(bus: BusKind, attributes: Vec<SmartAttribute>) -> DriveSnapshot {
        let mut snapshot = DriveSnapshot::new(
            DriveIdentity {
                bus,
                model: "TEST DRIVE".to_string(),
                rotation_rpm: Some(7200),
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
    fn new_drive_gets_the_nominal_budget() {
        // 1000 hours powered on, attribute 9 still at 100 -> 1825 days minus
        // the time already used, scaled by health.
        let snapshot = snapshot(BusKind::Sata, vec![attr(9, 100, 1000)]);
        let ctx = DriveContext::new(&snapshot);
        let report = estimate(&ctx, Some(100), None, &[]).unwrap();
        let expected = (1825.0_f64 - 1000.0 / 24.0).floor() as i64;
        assert_eq!(report.remaining_days, Some(expected));
        assert!(report.capped);
    }

    #[test]
    fn wear_shortens_the_budget() {
        // attr 9 at 50 -> half of life consumed in 1000 h -> 2000 h total.
        let snapshot = snapshot(BusKind::Sata, vec![attr(9, 50, 1000)]);
        let ctx = DriveContext::new(&snapshot);
        let report = estimate(&ctx, Some(100), None, &[]).unwrap();
        // 2000 h - 1000 h = 1000 h = 41.6 days
        assert_eq!(report.remaining_days, Some(41));
        assert!(!report.capped);
        assert_eq!(report.wear_pct, Some(50.0));
    }

    #[test]
    fn health_scales_quadratically() {
        let snapshot = snapshot(BusKind::Sata, vec![attr(9, 100, 0)]);
        let ctx = DriveContext::new(&snapshot);
        let report = estimate(&ctx, Some(50), None, &[]).unwrap();
        // 1825 * 0.25 = 456.25 -> 456
        assert_eq!(report.remaining_days, Some(456));
        assert!((report.health_factor - 0.5).abs() < 1e-6);
    }

    #[test]
    fn configured_budget_overrides_the_default() {
        let snapshot = snapshot(BusKind::Sata, vec![attr(9, 100, 0)]);
        let ctx = DriveContext::new(&snapshot);
        let report = estimate(&ctx, Some(100), Some(365), &[]).unwrap();
        assert_eq!(report.remaining_days, Some(365));
    }

    #[test]
    fn temperature_samples_cost_days() {
        assert_eq!(
            temperature_penalty_days(&[60.0, 53.0, 49.0, 45.0, 40.0]),
            51
        );
        let snapshot = snapshot(BusKind::Sata, vec![attr(9, 100, 0)]);
        let ctx = DriveContext::new(&snapshot);
        let report = estimate(&ctx, Some(100), None, &[60.0, 53.0]).unwrap();
        assert_eq!(report.temp_penalty_days, 45);
        assert_eq!(report.remaining_days, Some(1825 - 45));
    }

    #[test]
    fn no_power_on_hours_means_no_estimate() {
        let snapshot = snapshot(BusKind::Sata, Vec::new());
        let ctx = DriveContext::new(&snapshot);
        assert!(estimate(&ctx, Some(100), None, &[]).is_none());
    }

    #[test]
    fn hds_st3500418as_report_is_reproduced() {
        // `fixtures/hds/reports/st3500418as.txt`: power-on 769 days 15 hours
        // (18 472 h), health 80 %, estimated remaining lifetime 675 days.
        // (1825 - 18472/24) * 0.8^2 = 675.41 -> 675.
        let snapshot = snapshot(BusKind::Sata, vec![attr(9, 79, 18_472)]);
        let ctx = DriveContext::new(&snapshot);
        let report = estimate(&ctx, Some(80), None, &[]).unwrap();
        assert_eq!(report.remaining_days, Some(675));
        assert!(!report.capped);
        assert_eq!(report.wear_pct, Some(21.0));
    }
}
