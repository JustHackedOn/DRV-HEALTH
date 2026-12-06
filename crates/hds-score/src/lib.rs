//! Scoring engine.
//!
//! Three profiles:
//!
//! * [`ScoreProfile::Hds`] — numeric parity with the reverse-engineered HDS
//!   5.30.8 formulas. Every constant comes from `04-storage-and-smart-engine.md`
//!   (in the git history at commit `69c28d9`)
//!   and the Ghidra dumps it cites; the places where an operand could not be
//!   recovered are listed in `docs/scoring.md` and marked `assumed`.
//! * [`ScoreProfile::Modern`] — NVMe/SSD-aware scoring built from values the
//!   drive reports itself (wear, spare, media errors, critical warnings).
//! * [`ScoreProfile::Raw`] — no derived score at all, only measured values.
//!
//! Nothing here fabricates a number. When a formula has no input the score is
//! `None` and the reason is a note, not a zero.

#![forbid(unsafe_code)]

mod context;
mod health;
mod lifetime;
mod modern;
mod performance;
mod profile;
mod saturation;
mod temperature;

pub use context::{normalize_model, DriveContext, TransportClass};
pub use lifetime::{temperature_penalty_days, DEFAULT_BUDGET_DAYS, DISPLAY_CEILING_DAYS};
pub use profile::ModelProfile;
pub use saturation::{saturation_fraction, saturation_percent};

use hds_core::{
    DriveSnapshot, HealthReport, PerformanceReport, ScoreContributor, ScoreProfile, Verdict,
    Warning,
};

/// Bumped whenever a score changes for identical input.
pub const ENGINE_VERSION: &str = "0.6.1+hds-5.30.8";

/// Verdict thresholds. HDS turns red below 50 %.
pub const VERDICT_WARNING_BELOW: u8 = 80;
pub const VERDICT_CRITICAL_BELOW: u8 = 50;

/// Inputs that are not part of the snapshot itself.
#[derive(Debug, Clone, Default)]
pub struct ScoreOptions {
    /// Pin the transport class instead of deriving it from the bus.
    pub transport: Option<TransportClass>,
    /// Per-model tuning tables. Empty means the documented defaults.
    pub model: ModelProfile,
    /// Remaining-life budget in days; `None` uses the 1825-day default.
    pub budget_days: Option<u32>,
    /// Daily maximum temperatures from the drive's history, in °C.
    pub temperature_samples_c: Vec<f32>,
}

/// Fill `health`, `performance`, `temperature` and `lifetime` on a snapshot.
pub fn score_snapshot(snapshot: &mut DriveSnapshot, profile: ScoreProfile) {
    score_snapshot_with(snapshot, profile, &ScoreOptions::default());
}

/// Same as [`score_snapshot`] with explicit options.
pub fn score_snapshot_with(
    snapshot: &mut DriveSnapshot,
    profile: ScoreProfile,
    options: &ScoreOptions,
) {
    let (health_outcome, performance_outcome, temperature_outcome, lifetime_report, transport_note) = {
        let context = DriveContext::new(snapshot);
        let context = match options.transport {
            Some(transport) => context.with_transport(transport),
            None => context,
        };

        let temperature_outcome = temperature::resolve(&context, &options.model);

        let mut health_outcome = match profile {
            ScoreProfile::Raw => raw_health(&context),
            ScoreProfile::Hds => health::hds_health(&context, &options.model),
            ScoreProfile::Modern => {
                let mut outcome = health::hds_health(&context, &options.model);
                if context.transport != TransportClass::Nvme {
                    modern::apply_flash_constraints(&context, &mut outcome);
                }
                outcome
            }
        };

        let mut performance_outcome = match profile {
            ScoreProfile::Raw => raw_performance(&context),
            ScoreProfile::Hds | ScoreProfile::Modern => {
                performance::hds_performance(&context, &options.model)
            }
        };
        if profile == ScoreProfile::Modern {
            modern::annotate_performance(&mut performance_outcome);
        }

        let lifetime_report = lifetime::estimate(
            &context,
            health_outcome.score,
            options.budget_days,
            &options.temperature_samples_c,
        );

        health_outcome.notes.push(format!(
            "scoring engine {ENGINE_VERSION}; transport class {} ({})",
            context.transport, context.transport_reason
        ));

        (
            health_outcome,
            performance_outcome,
            temperature_outcome,
            lifetime_report,
            context.transport_reason.clone(),
        )
    };

    snapshot.temperature = temperature_outcome.report;
    snapshot.temperature.notes = temperature_outcome.notes.clone();
    for note in temperature_outcome.notes {
        snapshot
            .warnings
            .push(Warning::info("temperature_resolution", note));
    }

    snapshot.health = build_health_report(profile, health_outcome);
    snapshot.performance = build_performance_report(profile, performance_outcome);
    snapshot.lifetime = lifetime_report;

    if snapshot.health.score.is_none() && profile != ScoreProfile::Raw {
        snapshot.warnings.push(Warning::warn(
            "health_not_computed",
            format!("no health score could be derived; transport class: {transport_note}"),
        ));
    }
}

fn build_health_report(profile: ScoreProfile, outcome: health::HealthOutcome) -> HealthReport {
    let mut report = if let Some(score) = outcome.score {
        let mut report = HealthReport::new(score, profile);
        report.verdict = Verdict::from_score(score, VERDICT_WARNING_BELOW, VERDICT_CRITICAL_BELOW);
        report
    } else {
        let mut report = HealthReport::not_computed();
        report.verdict = Verdict::Unknown;
        report
    };
    report.profile = profile;
    report.contributors = outcome.contributors;
    report.notes.extend(outcome.notes);
    report
}

fn build_performance_report(
    profile: ScoreProfile,
    outcome: performance::PerformanceOutcome,
) -> PerformanceReport {
    let mut report = match outcome.score {
        Some(score) => PerformanceReport::new(score, profile),
        None => PerformanceReport::not_computed(),
    };
    report.profile = profile;
    report.components = outcome.components;
    report.notes.extend(outcome.notes);
    report
}

/// `raw` profile health: the measured attributes, no verdict.
fn raw_health(context: &DriveContext<'_>) -> health::HealthOutcome {
    let mut outcome = health::HealthOutcome::default();
    outcome.notes.push(
        "the raw profile reports measured values only and deliberately derives no health score"
            .to_string(),
    );

    if let Some(smart) = context.snapshot.smart.as_ref() {
        for attr in &smart.attributes {
            outcome.contributors.push(ScoreContributor {
                key: format!("smart.{}", attr.id),
                value: attr.current.to_string(),
                weight: None,
                detail: format!(
                    "{}: normalized {}, worst {}, threshold {}, raw {}",
                    attr.name,
                    attr.current,
                    attr.worst,
                    attr.threshold,
                    attr.raw_u64()
                ),
            });
        }
    }
    outcome
}

/// `raw` profile performance: the measured transfer mode, no verdict.
fn raw_performance(context: &DriveContext<'_>) -> performance::PerformanceOutcome {
    let mut outcome = performance::PerformanceOutcome::default();
    outcome.notes.push(
        "the raw profile reports measured values only and deliberately derives no performance \
         score"
            .to_string(),
    );
    if let Some(transfer) = context.snapshot.identity.transfer.as_ref() {
        outcome.components.push(ScoreContributor {
            key: "transfer.mode".to_string(),
            value: format!(
                "{}/{}",
                transfer
                    .current
                    .map_or_else(|| "?".to_string(), |value| value.to_string()),
                transfer
                    .max
                    .map_or_else(|| "?".to_string(), |value| value.to_string())
            ),
            weight: None,
            detail: transfer
                .label
                .clone()
                .unwrap_or_else(|| "negotiated/maximum transfer mode".to_string()),
        });
    }
    outcome
}

/// Rounding used where HDS calls `FUN_00434130`.
pub(crate) fn hds_round(value: f64) -> i64 {
    value.round() as i64
}

/// Truncation used where HDS calls `FUN_00402d64`.
pub(crate) fn hds_trunc(value: f64) -> i64 {
    value.trunc() as i64
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{DriveIdentity, HostInfo};

    fn empty_snapshot() -> DriveSnapshot {
        DriveSnapshot::new(DriveIdentity::default(), HostInfo::current())
    }

    #[test]
    fn engine_version_is_stable() {
        assert_eq!(ENGINE_VERSION, "0.6.1+hds-5.30.8");
    }

    #[test]
    fn empty_snapshot_reports_no_score_instead_of_zero() {
        let mut snapshot = empty_snapshot();
        score_snapshot(&mut snapshot, ScoreProfile::Hds);
        assert!(snapshot.health.score.is_none());
        assert_eq!(snapshot.health.verdict, Verdict::Unknown);
        assert!(snapshot
            .warnings
            .iter()
            .any(|warning| warning.code == "health_not_computed"));
    }

    #[test]
    fn raw_profile_never_scores() {
        let mut snapshot = empty_snapshot();
        score_snapshot(&mut snapshot, ScoreProfile::Raw);
        assert!(snapshot.health.score.is_none());
        assert!(snapshot.performance.score.is_none());
        assert!(snapshot
            .health
            .notes
            .iter()
            .any(|note| note.contains("deliberately derives no health score")));
    }

    #[test]
    fn verdict_follows_the_hds_thresholds() {
        let mut report = HealthReport::new(100, ScoreProfile::Hds);
        report.verdict = Verdict::from_score(100, VERDICT_WARNING_BELOW, VERDICT_CRITICAL_BELOW);
        assert_eq!(report.verdict, Verdict::Healthy);
        report.verdict = Verdict::from_score(60, VERDICT_WARNING_BELOW, VERDICT_CRITICAL_BELOW);
        assert_eq!(report.verdict, Verdict::Warning);
        report.verdict = Verdict::from_score(40, VERDICT_WARNING_BELOW, VERDICT_CRITICAL_BELOW);
        assert_eq!(report.verdict, Verdict::Critical);
    }

    #[test]
    fn scoring_is_deterministic() {
        let mut first = empty_snapshot();
        let mut second = empty_snapshot();
        score_snapshot(&mut first, ScoreProfile::Hds);
        score_snapshot(&mut second, ScoreProfile::Hds);
        assert_eq!(first.health.score, second.health.score);
        assert_eq!(first.performance.score, second.performance.score);
    }
}
