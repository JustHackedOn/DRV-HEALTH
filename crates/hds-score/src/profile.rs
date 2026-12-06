//! Model-dependent tuning tables.
//!
//! HDS keeps these in an encrypted, model-keyed database. We deliberately do
//! not copy it, so every table here starts **empty** and the caller can extend
//! it. Empty means "the documented default behaviour", never a guessed value:
//!
//! * `health_zero_models` / `health_half_models` reproduce the `0x5d → 0` and
//!   `0x0b → 50` score caps. HDS keys those on an internal model id, not on a
//!   model string, so the mapping is unknown; list model substrings here to
//!   apply the cap to a family you have confirmed.
//! * `ssd_perf_exempt` reproduces the list of SSD controllers that are *not*
//!   capped at 80 % performance. With an empty list every SSD is capped, which
//!   is exactly what `FUN_00508100` does for a model it does not recognise.
//! * `temperature_offsets` reproduces the per-model `194=32,190=0,…` profile
//!   string that is subtracted from the attribute-194 raw word on drives that
//!   expose fewer than ten attributes.
//! * `seek_counted_models` reproduces `FUN_0050fc28` returning true for
//!   attribute 8. Empty keeps the seek component at its 25-point default, which
//!   is the value HDS shows for a healthy drive.

/// Editable, per-model tuning. All fields are substring matches on the
/// uppercased model string, so `"ST500"` matches `ST500LM021-1KJ152`.
#[derive(Debug, Clone, Default)]
pub struct ModelProfile {
    /// Models whose health score HDS pins to 0 (internal model id `0x5d`).
    pub health_zero_models: Vec<String>,
    /// Models whose health score HDS pins to 50 (internal model id `0x0b`).
    pub health_half_models: Vec<String>,
    /// SSD models that keep their performance score above 80.
    pub ssd_perf_exempt: Vec<String>,
    /// `(attribute id, offset)` subtracted from the raw value, in profile order.
    pub temperature_offsets: Vec<(u8, i32)>,
    /// Models for which attribute 8 counts towards the seek component.
    pub seek_counted_models: Vec<String>,
}

impl ModelProfile {
    /// Look up the temperature offset for `attribute_id`, if configured.
    #[must_use]
    pub fn temperature_offset(&self, attribute_id: u8) -> i32 {
        self.temperature_offsets
            .iter()
            .find(|(id, _)| *id == attribute_id)
            .map_or(0, |(_, offset)| *offset)
    }

    /// Health cap implied by the model tables.
    #[must_use]
    pub fn health_cap(&self, model_upper: &str) -> Option<u8> {
        if contains_any(model_upper, &self.health_zero_models) {
            Some(0)
        } else if contains_any(model_upper, &self.health_half_models) {
            Some(50)
        } else {
            None
        }
    }
}

fn contains_any(model_upper: &str, needles: &[String]) -> bool {
    if needles.is_empty() {
        return false;
    }
    let model = crate::context::normalize_model(model_upper);
    needles
        .iter()
        .any(|needle| model.contains(&crate::context::normalize_model(needle)))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn empty_profile_has_no_caps_or_offsets() {
        let profile = ModelProfile::default();
        assert_eq!(profile.health_cap("ANY MODEL"), None);
        assert_eq!(profile.temperature_offset(194), 0);
    }

    #[test]
    fn caps_match_case_insensitively_on_substrings() {
        let profile = ModelProfile {
            health_zero_models: vec!["ct128".to_string()],
            health_half_models: vec!["_840_".to_string()],
            ..ModelProfile::default()
        };
        assert_eq!(profile.health_cap("CRUCIAL CT128MX100SSD1"), Some(0));
        assert_eq!(profile.health_cap("SAMSUNG SSD 840 PRO"), Some(50));
        assert_eq!(profile.health_cap("ST4000VX000"), None);
    }

    #[test]
    fn zero_cap_wins_over_half_cap() {
        let profile = ModelProfile {
            health_zero_models: vec!["x".to_string()],
            health_half_models: vec!["x".to_string()],
            ..ModelProfile::default()
        };
        assert_eq!(profile.health_cap("X"), Some(0));
    }

    #[test]
    fn temperature_offsets_are_looked_up_by_id() {
        let profile = ModelProfile {
            temperature_offsets: vec![(194, 32), (190, 0)],
            ..ModelProfile::default()
        };
        assert_eq!(profile.temperature_offset(194), 32);
        assert_eq!(profile.temperature_offset(190), 0);
        assert_eq!(profile.temperature_offset(231), 0);
    }
}
