//! `NVMe` Identify Controller and SMART/Health log page parsers.
//!
//! Log page 0x02 layout follows `NVMe` Base Specification 2.x. The 128-bit
//! counters are saturated to `u64`; real-world values fit comfortably.

use hds_core::NvmeSmart;
use serde::{Deserialize, Serialize};

use crate::{SmartError, SmartResult};

pub const NVME_SMART_LEN: usize = 512;
pub const NVME_IDENTIFY_MIN_LEN: usize = 72;

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct NvmeIdentify {
    pub vid: u16,
    pub ssvid: u16,
    pub serial: Option<String>,
    pub model: Option<String>,
    pub firmware: Option<String>,
    pub version: u32,
    pub warning_temp_k: Option<u16>,
    pub critical_temp_k: Option<u16>,
}

fn ascii_field(data: &[u8], start: usize, len: usize) -> Option<String> {
    if start + len > data.len() {
        return None;
    }
    let text = String::from_utf8_lossy(&data[start..start + len])
        .trim_matches(|ch: char| ch == '\0' || ch == ' ')
        .to_string();
    if text.is_empty() {
        None
    } else {
        Some(text)
    }
}

fn le_u16(data: &[u8], offset: usize) -> u16 {
    u16::from_le_bytes([data[offset], data[offset + 1]])
}

fn le_u32(data: &[u8], offset: usize) -> u32 {
    u32::from_le_bytes([
        data[offset],
        data[offset + 1],
        data[offset + 2],
        data[offset + 3],
    ])
}

fn le_u128(data: &[u8], offset: usize) -> u128 {
    let mut value: u128 = 0;
    for index in 0..16 {
        value |= u128::from(data[offset + index]) << (index * 8);
    }
    value
}

fn le_u128_u64(data: &[u8], offset: usize) -> u64 {
    u64::try_from(le_u128(data, offset)).unwrap_or(u64::MAX)
}

fn kelvin_to_celsius(kelvin: u16) -> f32 {
    let celsius = f32::from(kelvin) - 273.15;
    (celsius * 10.0).round() / 10.0
}

pub fn parse_identify_controller(data: &[u8]) -> SmartResult<NvmeIdentify> {
    if data.len() < NVME_IDENTIFY_MIN_LEN {
        return Err(SmartError::TooShort {
            need: NVME_IDENTIFY_MIN_LEN,
            got: data.len(),
        });
    }

    let (version, warning_temp_k, critical_temp_k) = if data.len() >= 270 {
        (
            le_u32(data, 80),
            Some(le_u16(data, 266)),
            Some(le_u16(data, 268)),
        )
    } else if data.len() >= 84 {
        (le_u32(data, 80), None, None)
    } else {
        (0, None, None)
    };

    Ok(NvmeIdentify {
        vid: le_u16(data, 0),
        ssvid: le_u16(data, 2),
        serial: ascii_field(data, 4, 20),
        model: ascii_field(data, 24, 40),
        firmware: ascii_field(data, 64, 8),
        version,
        warning_temp_k,
        critical_temp_k,
    })
}

pub fn parse_smart_log(data: &[u8]) -> SmartResult<NvmeSmart> {
    if data.len() < NVME_SMART_LEN {
        return Err(SmartError::TooShort {
            need: NVME_SMART_LEN,
            got: data.len(),
        });
    }

    let composite_k = le_u16(data, 1);
    let mut sensors_k = Vec::with_capacity(8);
    let mut sensors_c = Vec::with_capacity(8);
    for index in 0..8 {
        let value = le_u16(data, 200 + index * 2);
        if value != 0 {
            sensors_k.push(value);
            sensors_c.push(kelvin_to_celsius(value));
        }
    }

    Ok(NvmeSmart {
        critical_warning: data[0],
        composite_temperature_k: (composite_k != 0).then_some(composite_k),
        composite_temperature_c: (composite_k != 0).then(|| kelvin_to_celsius(composite_k)),
        sensors_k,
        sensors_c,
        available_spare: data[3],
        available_spare_threshold: data[4],
        percentage_used: data[5],
        data_units_read: le_u128_u64(data, 32),
        data_units_written: le_u128_u64(data, 48),
        host_read_commands: le_u128_u64(data, 64),
        host_write_commands: le_u128_u64(data, 80),
        controller_busy_minutes: le_u128_u64(data, 96),
        power_cycles: le_u128_u64(data, 112),
        power_on_hours: le_u128_u64(data, 128),
        unsafe_shutdowns: le_u128_u64(data, 144),
        media_errors: le_u128_u64(data, 160),
        error_log_entries: le_u128_u64(data, 176),
        warning_temp_minutes: le_u32(data, 192),
        critical_temp_minutes: le_u32(data, 196),
    })
}

pub fn critical_warning_text(warning: u8) -> Vec<&'static str> {
    let mut out = Vec::new();
    if warning & 0x01 != 0 {
        out.push("available spare below threshold");
    }
    if warning & 0x02 != 0 {
        out.push("temperature above threshold");
    }
    if warning & 0x04 != 0 {
        out.push("degraded reliability");
    }
    if warning & 0x08 != 0 {
        out.push("media placed in read-only mode");
    }
    if warning & 0x10 != 0 {
        out.push("volatile memory backup failed");
    }
    if warning & 0x20 != 0 {
        out.push("persistent memory region read-only");
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    fn put_u128(buf: &mut [u8], offset: usize, value: u128) {
        for index in 0..16 {
            buf[offset + index] = ((value >> (index * 8)) & 0xff) as u8;
        }
    }

    #[test]
    fn smart_log_parses_fields() {
        let mut page = vec![0u8; 512];
        page[0] = 0x03;
        page[1..3].copy_from_slice(&300u16.to_le_bytes());
        page[3] = 100;
        page[4] = 10;
        page[5] = 5;
        put_u128(&mut page, 32, 1_000);
        put_u128(&mut page, 48, 2_000);
        put_u128(&mut page, 64, 30_000);
        put_u128(&mut page, 80, 40_000);
        put_u128(&mut page, 96, 123);
        put_u128(&mut page, 112, 456);
        put_u128(&mut page, 128, 4_210);
        put_u128(&mut page, 144, 7);
        put_u128(&mut page, 160, 0);
        put_u128(&mut page, 176, 2);
        page[192..196].copy_from_slice(&5u32.to_le_bytes());
        page[196..200].copy_from_slice(&1u32.to_le_bytes());
        page[200..202].copy_from_slice(&301u16.to_le_bytes());
        page[202..204].copy_from_slice(&302u16.to_le_bytes());

        let smart = parse_smart_log(&page).unwrap();
        assert_eq!(smart.critical_warning, 0x03);
        assert_eq!(smart.composite_temperature_k, Some(300));
        assert!((smart.composite_temperature_c.unwrap() - 26.9).abs() < 0.01);
        assert_eq!(smart.available_spare, 100);
        assert_eq!(smart.available_spare_threshold, 10);
        assert_eq!(smart.percentage_used, 5);
        assert_eq!(smart.data_units_read, 1_000);
        assert_eq!(smart.data_read_bytes(), 1_000 * 1000 * 512);
        assert_eq!(smart.power_on_hours, 4_210);
        assert_eq!(smart.media_errors, 0);
        assert_eq!(smart.warning_temp_minutes, 5);
        assert_eq!(smart.critical_temp_minutes, 1);
        assert_eq!(smart.sensors_k, vec![301, 302]);
        assert_eq!(smart.sensors_c.len(), 2);
    }

    #[test]
    fn identify_controller_parses_strings() {
        let mut data = vec![0u8; 4096];
        data[0..2].copy_from_slice(&0x144d_u16.to_le_bytes());
        data[2..4].copy_from_slice(&0x144d_u16.to_le_bytes());
        data[4..4 + 20].copy_from_slice(b"S6PENX0T123456      ");
        data[24..24 + 40].copy_from_slice(b"Samsung SSD 970 EVO Plus 1TB            ");
        data[64..64 + 8].copy_from_slice(b"2B2QEXM7");
        data[80..84].copy_from_slice(&0x0001_0400_u32.to_le_bytes());
        data[266..268].copy_from_slice(&353u16.to_le_bytes());
        data[268..270].copy_from_slice(&358u16.to_le_bytes());

        let identify = parse_identify_controller(&data).unwrap();
        assert_eq!(identify.vid, 0x144d);
        assert_eq!(identify.serial.as_deref(), Some("S6PENX0T123456"));
        assert_eq!(
            identify.model.as_deref(),
            Some("Samsung SSD 970 EVO Plus 1TB")
        );
        assert_eq!(identify.firmware.as_deref(), Some("2B2QEXM7"));
        assert_eq!(identify.version, 0x0001_0400);
        assert_eq!(identify.warning_temp_k, Some(353));
        assert_eq!(identify.critical_temp_k, Some(358));
    }

    #[test]
    fn too_short_is_rejected() {
        assert!(parse_smart_log(&[0u8; 10]).is_err());
        assert!(parse_identify_controller(&[0u8; 10]).is_err());
    }

    #[test]
    fn warning_bits_are_named() {
        let names = critical_warning_text(0x01 | 0x02 | 0x08);
        assert_eq!(names.len(), 3);
        assert!(names[0].contains("spare"));
        assert!(names[1].contains("temperature"));
        assert!(names[2].contains("read-only"));
    }
}
