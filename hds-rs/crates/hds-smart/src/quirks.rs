//! Vendor quirks and per-model temperature profiles.
//!
//! The reverse-engineering report found a handful of model-specific hacks in
//! HDS. They live here as data/helpers instead of scattered string checks.

use std::collections::BTreeMap;

/// Uppercase, collapse non-alphanumeric runs to `_`.
pub fn normalize_model(model: &str) -> String {
    let mut out = String::with_capacity(model.len());
    for ch in model.chars() {
        if ch.is_ascii_alphanumeric() {
            out.push(ch.to_ascii_uppercase());
        } else if !out.ends_with('_') {
            out.push('_');
        }
    }
    out.trim_matches('_').to_string()
}

pub fn is_samsung_ssd(model: &str) -> bool {
    normalize_model(model).contains("SAMSUNG_SSD")
}

pub fn is_samsung_840(model: &str) -> bool {
    let normalized = normalize_model(model);
    normalized.contains("_840_") || normalized.contains("SAMSUNG_840")
}

pub fn is_crucial_ct128(model: &str) -> bool {
    let normalized = normalize_model(model);
    normalized.contains("CRUCIAL") && normalized.contains("CT128")
}

pub fn is_vertex2(model: &str) -> bool {
    let normalized = normalize_model(model);
    normalized.contains("VERTEX2") || normalized.contains("VERTEX_2")
}

pub fn is_sms200s3120g(model: &str) -> bool {
    normalize_model(model).contains("SMS200S3120G")
}

pub fn is_mtron(model: &str) -> bool {
    normalize_model(model).contains("MTRON")
}

/// Parse HDS-style model profiles such as `194=32,190=0`.
pub fn parse_model_profile(profile: &str) -> BTreeMap<u8, i16> {
    let mut map = BTreeMap::new();
    for field in profile.split(',') {
        let Some((key, value)) = field.trim().split_once('=') else {
            continue;
        };
        let (Ok(id), Ok(value)) = (key.trim().parse::<u8>(), value.trim().parse::<i16>()) else {
            continue;
        };
        map.insert(id, value);
    }
    map
}

pub fn temperature_offset(profile: &str, id: u8) -> i16 {
    parse_model_profile(profile).get(&id).copied().unwrap_or(0)
}

pub fn apply_temperature_offset(raw: i16, offset: i16) -> i16 {
    raw.saturating_sub(offset)
}

/// Samsung reports temperature through a linear relation between the
/// normalized byte and the raw byte, not as `raw = °C`.
///
/// The report gives two relations: `normalized = 238 - 3*T` and
/// `normalized = 253 - 3*T`. When one matches, the raw byte is the temperature.
pub fn samsung_temperature_from_relation(raw_word: u16, normalized: u8) -> Option<i16> {
    let raw = i32::from((raw_word & 0x00ff) as u8);
    let normalized = i32::from(normalized);
    if 238 - 3 * raw == normalized || 253 - 3 * raw == normalized {
        i16::try_from(raw).ok()
    } else {
        None
    }
}

/// Samsung "sum" encoding: `(normalized + raw_word) - raw_byte` when the sum
/// lands in the 140…160 band.
pub fn samsung_sum_encoding(normalized: u8, raw_word: u16, raw_byte: u8) -> Option<i16> {
    let sum = i32::from(normalized) + i32::from((raw_word & 0x00ff) as u8);
    if (140..=160).contains(&sum) {
        i16::try_from(sum - i32::from(raw_byte)).ok()
    } else {
        None
    }
}

/// HDS rejects values outside 2…98 °C, with one whitelisted model.
pub fn is_sane_temperature(value: i16, model: &str) -> bool {
    if (2..=98).contains(&value) {
        return true;
    }
    is_sms200s3120g(model) && (98..=150).contains(&value)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn model_normalization() {
        assert_eq!(
            normalize_model("Samsung SSD 840 EVO 250GB"),
            "SAMSUNG_SSD_840_EVO_250GB"
        );
        assert!(is_samsung_ssd("Samsung SSD 870 EVO"));
        assert!(is_samsung_840("Samsung SSD 840 EVO 250GB"));
        assert!(!is_samsung_840("Samsung SSD 870 EVO"));
        assert!(is_crucial_ct128("Crucial CT128MX100SSD1"));
        assert!(is_vertex2("OCZ-VERTEX2"));
        assert!(is_sms200s3120g("SMS200S3120G"));
        assert!(is_mtron("MTRON SSD"));
    }

    #[test]
    fn profile_parsing() {
        let map = parse_model_profile("194=32, 190=0, bad, 231=-5");
        assert_eq!(map.get(&194), Some(&32));
        assert_eq!(map.get(&190), Some(&0));
        assert_eq!(map.get(&231), Some(&-5));
        assert_eq!(temperature_offset("194=32", 194), 32);
        assert_eq!(temperature_offset("194=32", 190), 0);
        assert_eq!(apply_temperature_offset(50, 32), 18);
    }

    #[test]
    fn samsung_relations() {
        assert_eq!(samsung_temperature_from_relation(50, 88), Some(50)); // 238 - 150
        assert_eq!(samsung_temperature_from_relation(50, 103), Some(50)); // 253 - 150
        assert_eq!(samsung_temperature_from_relation(50, 90), None);
    }

    #[test]
    fn samsung_sum_encoding_works() {
        assert_eq!(samsung_sum_encoding(100, 50, 115), Some(35));
        assert_eq!(samsung_sum_encoding(10, 50, 10), None);
    }

    #[test]
    fn temperature_sanity() {
        assert!(is_sane_temperature(35, "Any"));
        assert!(!is_sane_temperature(1, "Any"));
        assert!(!is_sane_temperature(99, "Any"));
        assert!(is_sane_temperature(120, "SMS200S3120G"));
        assert!(!is_sane_temperature(120, "Other"));
    }
}
