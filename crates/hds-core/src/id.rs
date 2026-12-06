//! Stable drive identifiers.
//!
//! A drive must keep the same id across reboots and port changes. We prefer
//! model + serial, then model + WWN, then a deterministic hash of the identity
//! fields. The id is deliberately human-readable so it can be typed on a CLI.

/// Lowercase ASCII slug. Non-alphanumeric runs become a single `-`.
pub fn slugify(input: &str) -> String {
    let mut out = String::with_capacity(input.len());
    let mut last_dash = false;

    for ch in input.chars() {
        if ch.is_ascii_alphanumeric() {
            out.push(ch.to_ascii_lowercase());
            last_dash = false;
        } else if !out.is_empty() && !last_dash {
            out.push('-');
            last_dash = true;
        }
    }

    while out.ends_with('-') {
        out.pop();
    }
    out
}

/// FNV-1a 64-bit. Stable across Rust versions, unlike `DefaultHasher`.
pub fn fnv1a64(bytes: &[u8]) -> u64 {
    let mut hash: u64 = 0xcbf2_9ce4_8422_2325;
    for byte in bytes {
        hash ^= u64::from(*byte);
        hash = hash.wrapping_mul(0x0000_0100_0000_01b3);
    }
    hash
}

pub fn short_hash(input: &str) -> String {
    format!("{:016x}", fnv1a64(input.as_bytes()))
}

/// Build a stable id such as `samsung-ssd-870-evo:s6penx0t123456`.
pub fn stable_drive_id(
    model: &str,
    serial: Option<&str>,
    wwn: Option<&str>,
    capacity_bytes: u64,
) -> String {
    let model_slug = slugify(model);
    let model_part = if model_slug.is_empty() {
        "disk".to_string()
    } else {
        model_slug
    };

    let unique = serial
        .map(str::trim)
        .filter(|value| !value.is_empty() && *value != "?" && *value != "0000")
        .map(slugify)
        .filter(|value| !value.is_empty())
        .or_else(|| {
            wwn.map(str::trim)
                .filter(|value| !value.is_empty())
                .map(slugify)
                .filter(|value| !value.is_empty())
        })
        .unwrap_or_else(|| {
            let seed = format!("{model}|{capacity_bytes}");
            short_hash(&seed)
        });

    format!("{model_part}:{unique}")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn slugify_basic() {
        assert_eq!(
            slugify("Samsung SSD 870 EVO 1TB"),
            "samsung-ssd-870-evo-1tb"
        );
        assert_eq!(slugify("  WDC WD2500AAKX-083CA1 "), "wdc-wd2500aakx-083ca1");
        assert_eq!(slugify("???"), "");
    }

    #[test]
    fn stable_id_prefers_serial() {
        let id = stable_drive_id("ST500LM021-1KJ152", Some("W62D6F0R"), None, 500_107_862_016);
        assert_eq!(id, "st500lm021-1kj152:w62d6f0r");
    }

    #[test]
    fn stable_id_falls_back_to_wwn() {
        let id = stable_drive_id("Disk", None, Some("0x5000C500AABBCCDD"), 1);
        assert_eq!(id, "disk:0x5000c500aabbccdd");
    }

    #[test]
    fn stable_id_hashes_when_no_unique_field() {
        let a = stable_drive_id("Disk", Some("?"), None, 1000);
        let b = stable_drive_id("Disk", Some("?"), None, 1000);
        assert_eq!(a, b);
        assert!(a.starts_with("disk:"));
        assert_ne!(a, stable_drive_id("Disk", Some("?"), None, 2000));
    }
}
