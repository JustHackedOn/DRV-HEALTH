//! Temperature resolution: the HDS four-stage chain.
//!
//! HDS never shows a raw byte as a temperature. The order is
//!
//! 1. attribute 194 (`0xC2`) raw word, with the per-model offset subtraction on
//!    drives that expose fewer than ten attributes, and a normalized-value
//!    fallback when the raw word is above 1024;
//! 2. attribute 231 (`0xE7`), rejecting the bogus 58 °C reading on VERTEX2;
//! 3. attribute 190 (`0xBE`);
//! 4. Samsung linear decoders and the 140…160 "sum" encoding;
//! 5. a hard 2…98 °C sanity gate.
//!
//! A value that fails the gate is reported as unknown with the reason, never
//! clamped into range.

use hds_core::{Confidence, TemperatureReading, TemperatureReport};

use crate::context::DriveContext;
use crate::profile::ModelProfile;

/// Plausibility window. HDS discards anything outside it.
const MIN_PLAUSIBLE_C: i32 = 2;
const MAX_PLAUSIBLE_C: i32 = 98;

/// `SMS200S3120G` firmware reports a shifted scale; HDS relaxes the upper bound.
const WHITELIST_MODEL: &str = "SMS200S3120G";

/// Result of the resolution chain.
#[derive(Debug, Default)]
pub(crate) struct TemperatureOutcome {
    pub report: TemperatureReport,
    pub notes: Vec<String>,
}

pub(crate) fn resolve(ctx: &DriveContext<'_>, profile: &ModelProfile) -> TemperatureOutcome {
    let mut outcome = TemperatureOutcome::default();
    let mut report = TemperatureReport::default();

    if let Some(nvme) = &ctx.snapshot.nvme {
        if let Some(value) = nvme.composite_temperature_c {
            report.current_c = Some(value);
            report.source = Some("nvme:composite".to_string());
            report.confidence = Confidence::High;
            report.sensors.push(TemperatureReading {
                sensor: "composite".to_string(),
                celsius: value,
                source: "nvme:smart_log".to_string(),
            });
            for (index, sensor) in nvme.sensors_c.iter().enumerate() {
                report.sensors.push(TemperatureReading {
                    sensor: format!("sensor{index}"),
                    celsius: *sensor,
                    source: "nvme:smart_log".to_string(),
                });
            }
            let mut all = vec![value];
            all.extend(nvme.sensors_c.iter().copied());
            report.min_c = all.iter().copied().reduce(f32::min);
            report.max_c = all.iter().copied().reduce(f32::max);
            outcome.report = report;
            return outcome;
        }
    }

    if let Some(scsi) = &ctx.snapshot.scsi {
        if let Some(value) = scsi.temperature_c {
            if let Some(value) = sanitize(i32::from(value), &ctx.model_upper) {
                report.current_c = Some(value as f32);
                report.source = Some("scsi:log_page_0x0d".to_string());
                report.confidence = Confidence::Medium;
                outcome.report = report;
                return outcome;
            }
            outcome.notes.push(format!(
                "SCSI reported {value} °C, outside the 2…98 °C sanity window, so it was discarded"
            ));
        }
    }

    let resolved = resolve_ata(ctx, profile, &mut outcome);
    if let Some((value, source)) = resolved {
        report.current_c = Some(value as f32);
        report.source = Some(source.clone());
        report.confidence = Confidence::High;
        report.sensors.push(TemperatureReading {
            sensor: source,
            celsius: value as f32,
            source: "smart".to_string(),
        });
    } else {
        report.confidence = Confidence::Unknown;
        outcome
            .notes
            .push("no temperature source passed the sanity gate".to_string());
    }

    outcome.report = report;
    outcome
}

fn resolve_ata(
    ctx: &DriveContext<'_>,
    profile: &ModelProfile,
    outcome: &mut TemperatureOutcome,
) -> Option<(i32, String)> {
    let mut best: Option<(i32, String)> = None;

    // 1. Attribute 194.
    if let Some(attr) = ctx.attr(194) {
        let raw_word = i32::try_from(attr.raw_u64() & 0xffff).unwrap_or(0);
        let mut candidate = raw_word;

        if ctx.attribute_count() < 10 && (0x13..=0x3C).contains(&attr.current) && attr.worst == 0 {
            let offset = profile.temperature_offset(194);
            if offset != 0 {
                candidate -= offset;
                outcome.notes.push(format!(
                    "attribute 194 raw {raw_word} minus the model offset {offset}"
                ));
            }
        }

        if candidate > 1024 {
            candidate = i32::from(attr.current);
            outcome.notes.push(
                "attribute 194 raw word is above 1024, so the normalized value is used".to_string(),
            );
        }

        if let Some(value) = sanitize(candidate, &ctx.model_upper) {
            best = Some((value, "smart:194".to_string()));
        } else {
            outcome.notes.push(format!(
                "attribute 194 produced {candidate} °C, which failed the sanity gate"
            ));
        }
    }

    // 2. Attribute 231, with the OCZ VERTEX2 false reading rejected.
    if best.is_none() {
        if let Some(attr) = ctx.attr(231) {
            let raw_word = i32::try_from(attr.raw_u64() & 0xffff).unwrap_or(0);
            let candidate = if raw_word > 1024 {
                i32::from(attr.current)
            } else {
                raw_word
            };
            if candidate == 58 && ctx.model_contains("VERTEX2") {
                outcome.notes.push(
                    "attribute 231 reported the known VERTEX2 false 58 °C reading, which was \
                     rejected"
                        .to_string(),
                );
            } else if let Some(value) = sanitize(candidate, &ctx.model_upper) {
                best = Some((value, "smart:231".to_string()));
            }
        }
    }

    // 3. Attribute 190.
    if best.is_none() {
        if let Some(attr) = ctx.attr(190) {
            let raw_word = i32::try_from(attr.raw_u64() & 0xffff).unwrap_or(0);
            if let Some(value) = sanitize(raw_word, &ctx.model_upper) {
                best = Some((value, "smart:190".to_string()));
            }
        }
    }

    // 4. Samsung cross-check: `FUN_0051c17c` raises the primary value with the
    // linear decoders, it does not replace it.
    if ctx.model_contains("SAMSUNG") {
        if let Some(attr) = ctx.attr(194) {
            let raw_word = i32::try_from(attr.raw_u64() & 0xffff).unwrap_or(0);
            let raw_byte = raw_word & 0xff;
            let normalized = i32::from(attr.current);

            let mut decoded: Option<(i32, &str)> = None;
            if normalized + raw_word * 3 == 0xEE {
                // normalized + 3*raw == 238  ->  T = (238 - raw) / 3
                decoded = Some(((0xEE - raw_byte) / 3, "smart:194:samsung-238"));
            } else if normalized + raw_word * 3 == 0xFD {
                // normalized + 3*raw == 253  ->  T = (253 - raw) / 3
                decoded = Some(((0xFD - raw_byte) / 3, "smart:194:samsung-253"));
            } else {
                // Sum encoding: 140…160 means normalized + raw == 3T.
                let sum = normalized + raw_word;
                if (0x8B..0xA1).contains(&sum) {
                    decoded = Some((sum - raw_byte, "smart:194:samsung-sum"));
                }
            }

            if let Some((value, source)) = decoded {
                if let Some(value) = sanitize(value, &ctx.model_upper) {
                    let raise = best.as_ref().is_none_or(|(current, _)| value > *current);
                    if raise {
                        outcome.notes.push(format!(
                            "Samsung cross-check raised the temperature to {value} °C via {source}"
                        ));
                        best = Some((value, source.to_string()));
                    }
                }
            }
        }
    }

    best
}

fn sanitize(value: i32, model_upper: &str) -> Option<i32> {
    if (MIN_PLAUSIBLE_C..=MAX_PLAUSIBLE_C).contains(&value) {
        return Some(value);
    }
    if model_upper.contains(WHITELIST_MODEL) && (0x62..=0x96).contains(&value) {
        return Some(value);
    }
    None
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{
        AttrStatus, AttributeClass, BusKind, DriveIdentity, DriveSnapshot, HostInfo,
        SmartAttribute, SmartData,
    };

    fn attr(id: u8, current: u8, worst: u8, raw: u64) -> SmartAttribute {
        let mut bytes = [0_u8; 6];
        bytes[..6].copy_from_slice(&raw.to_le_bytes()[..6]);
        SmartAttribute {
            id,
            name: format!("attr{id}"),
            class: AttributeClass::Temperature,
            flags: 0x22,
            current,
            worst,
            threshold: 0,
            raw: bytes,
            status: AttrStatus::Ok,
        }
    }

    fn snapshot(model: &str, attributes: Vec<SmartAttribute>) -> DriveSnapshot {
        let mut snapshot = DriveSnapshot::new(
            DriveIdentity {
                bus: BusKind::Sata,
                model: model.to_string(),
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
    fn attribute_194_raw_is_the_temperature() {
        let snapshot = snapshot("ST500LM021-1KJ152", vec![attr(194, 66, 34, 37)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = resolve(&ctx, &ModelProfile::default());
        assert_eq!(outcome.report.current_c, Some(37.0));
        assert_eq!(outcome.report.source.as_deref(), Some("smart:194"));
    }

    #[test]
    fn attribute_190_is_the_fallback() {
        let snapshot = snapshot("ST3500418AS", vec![attr(190, 61, 45, 41)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = resolve(&ctx, &ModelProfile::default());
        assert_eq!(outcome.report.current_c, Some(41.0));
        assert_eq!(outcome.report.source.as_deref(), Some("smart:190"));
    }

    #[test]
    fn implausible_values_are_discarded() {
        let snapshot = snapshot("TEST", vec![attr(194, 66, 34, 200)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = resolve(&ctx, &ModelProfile::default());
        assert_eq!(outcome.report.current_c, None);
        assert!(outcome
            .notes
            .iter()
            .any(|note| note.contains("failed the sanity gate")));
    }

    #[test]
    fn raw_above_1024_falls_back_to_the_normalized_value() {
        let snapshot = snapshot("TEST", vec![attr(194, 42, 0, 0x1234)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = resolve(&ctx, &ModelProfile::default());
        assert_eq!(outcome.report.current_c, Some(42.0));
    }

    #[test]
    fn model_offset_applies_on_small_attribute_tables() {
        let snapshot = snapshot("TEST", vec![attr(194, 32, 0, 65)]);
        let ctx = DriveContext::new(&snapshot);
        let profile = ModelProfile {
            temperature_offsets: vec![(194, 32)],
            ..ModelProfile::default()
        };
        let outcome = resolve(&ctx, &profile);
        assert_eq!(outcome.report.current_c, Some(33.0));
    }

    #[test]
    fn vertex2_fifty_eight_is_rejected() {
        let snapshot = snapshot("OCZ VERTEX2", vec![attr(231, 58, 58, 58)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = resolve(&ctx, &ModelProfile::default());
        assert_eq!(outcome.report.current_c, None);
        assert!(outcome.notes.iter().any(|note| note.contains("VERTEX2")));
    }

    #[test]
    fn samsung_238_relation_is_decoded() {
        // 3T = 238 - 37 = 201 -> raw byte 201; normalized 238 - 3*201 < 0, so
        // pick a value the relation can express: T = 40 -> rawbyte 118,
        // normalized must satisfy normalized + 3*118 == 238 -> normalized = -116
        // which is impossible for a u8, so use T = 60 -> rawbyte 58,
        // normalized + 174 == 238 -> normalized 64.
        let snapshot = snapshot("SAMSUNG SSD", vec![attr(194, 64, 0, 58)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = resolve(&ctx, &ModelProfile::default());
        assert_eq!(outcome.report.current_c, Some(60.0));
        assert!(outcome
            .report
            .source
            .as_deref()
            .is_some_and(|source| source.contains("samsung-238")));
    }

    #[test]
    fn sum_encoding_is_decoded() {
        // normalized + raw = 3T; choose T = 50 -> 150, raw = 150 - 100 = 50,
        // rawbyte 50 -> 150 - 50 = 100, too hot. Choose raw = 100, rawbyte 100,
        // normalized 50 -> sum 150 -> value 50.
        let snapshot = snapshot("SAMSUNG SSD", vec![attr(194, 50, 0, 100)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = resolve(&ctx, &ModelProfile::default());
        assert_eq!(outcome.report.current_c, Some(50.0));
    }

    #[test]
    fn whitelist_model_accepts_a_hotter_reading() {
        let snapshot = snapshot("SMS200S3120G", vec![attr(190, 61, 45, 120)]);
        let ctx = DriveContext::new(&snapshot);
        let outcome = resolve(&ctx, &ModelProfile::default());
        assert_eq!(outcome.report.current_c, Some(120.0));
    }
}
