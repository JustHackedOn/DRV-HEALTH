//! HDS `FUN_0050c414`: the saturation-ratio fraction.
//!
//! Ghidra prints this function as an empty body because its only exit is a
//! shared `FLD/FSTP` tail. The listing is 188 bytes and returns a `float` in
//! `ST(0)`, so the report disassembled it by hand:
//!
//! ```text
//! 0050c414  ... [EBP-2] = arg2 (DL), [EBP-1] = arg1 (AL)
//! 0050c42c  CMP arg2, arg1 / JC ret          ; value < limit  -> 0.0
//! 0050c438  arg1 - 0x3F / JZ sat = 253
//!           sat = 100 for arg1 <= 100, 200 for 101..200, 253 for >= 201
//! 0050c45f  arg1 in {0x9D, 0xBB, 0xB4} -> sat = 253
//! 0050c478  CMP arg1, sat / JNC ret          ; limit >= sat  -> 0.0
//! 0050c47d  CMP arg2, sat / JBE calc / else  ; value > sat   -> 1.0
//! 0050c499  FILD (sat - value) / FILD (sat - limit) / FDIVP
//! 0050c4bf  FSUBR 1.0
//! ```
//!
//! so `f(limit, value) = 1 - (sat - value) / (sat - limit)` with `sat` derived
//! from `limit`, and hard 0.0 / 1.0 ends.
//!
//! The two call sites pass `(record[+6], record[+4])`, which is
//! `(threshold, normalized current)` in the 66-byte record layout, and
//! `(record[+6], record[+5])` is never used — the performance seek loop uses the
//! same `+6`/`+4` pair as health. The *meaning* of the operands is therefore
//! "the attribute's floor and its current value"; the arithmetic is exact.

/// Saturation ceiling HDS picks from the limit byte.
const fn saturation_ceiling(limit: u8) -> u8 {
    match limit {
        // Hard-coded vendor overrides from the disassembly.
        0x3F | 0x9D | 0xBB | 0xB4 => 253,
        0..=100 => 100,
        101..=200 => 200,
        _ => 253,
    }
}

/// `FUN_0050c414` in floating point: a fraction in `0.0..=1.0`.
///
/// * `limit` is the attribute's floor (its threshold byte).
/// * `value` is the attribute's current normalized value.
#[must_use]
pub fn saturation_fraction(limit: u8, value: u8) -> f64 {
    if value < limit {
        return 0.0;
    }
    let sat = saturation_ceiling(limit);
    if limit >= sat {
        return 0.0;
    }
    if value > sat {
        return 1.0;
    }
    let span = f64::from(sat - limit);
    let remaining = f64::from(sat - value);
    1.0 - remaining / span
}

/// The same fraction scaled to 0…100, as the class-2 health mean consumes it.
#[must_use]
pub fn saturation_percent(limit: u8, value: u8) -> f64 {
    saturation_fraction(limit, value) * 100.0
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn below_the_limit_is_zero() {
        assert!(saturation_fraction(50, 40).abs() < f64::EPSILON);
    }

    #[test]
    fn at_the_limit_is_zero() {
        assert!(saturation_fraction(50, 50).abs() < f64::EPSILON);
    }

    #[test]
    fn at_the_ceiling_is_one() {
        assert!((saturation_fraction(0, 100) - 1.0).abs() < f64::EPSILON);
    }

    #[test]
    fn above_the_ceiling_is_one() {
        assert!((saturation_fraction(0, 200) - 1.0).abs() < f64::EPSILON);
    }

    #[test]
    fn halfway_is_one_half() {
        // limit 0 -> sat 100, value 50 -> 1 - 50/100
        assert!((saturation_fraction(0, 50) - 0.5).abs() < 1e-12);
    }

    #[test]
    fn ceiling_depends_on_the_limit_band() {
        // limit 150 -> sat 200; value 175 -> 1 - 25/50
        assert!((saturation_fraction(150, 175) - 0.5).abs() < 1e-12);
        // limit 250 -> sat 253; value 252 -> 1 - 1/3
        assert!((saturation_fraction(250, 252) - (2.0 / 3.0)).abs() < 1e-12);
    }

    #[test]
    fn vendor_limit_overrides_use_253() {
        for limit in [0x3F, 0x9D, 0xBB, 0xB4] {
            // With sat 253 the midpoint of limit..253 is exactly halfway.
            let mid = u8::try_from(u16::midpoint(u16::from(limit), 253)).unwrap();
            assert!((saturation_fraction(limit, mid) - 0.5).abs() < 0.01);
        }
    }

    #[test]
    fn limit_equal_to_ceiling_is_zero_not_a_division() {
        assert!(saturation_fraction(253, 253).abs() < f64::EPSILON);
        assert!(saturation_fraction(100, 100).abs() < f64::EPSILON);
    }
}
