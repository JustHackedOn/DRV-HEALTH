//! `smartctl -j` bridge.
//!
//! smartctl already knows how to talk to ATA, `NVMe` and USB bridges on macOS.
//! Instead of duplicating its `IOKit` user-client code, we read its JSON and
//! rebuild the same 512-byte pages the native backends capture, so the parsers
//! and scoring below this layer stay identical on every platform.
//!
//! The module compiles on every host so its page-rebuilding tests run on any
//! developer machine. Only the macOS backend calls it at runtime, so the
//! non-macOS build is allowed to have no callers.

#![cfg_attr(not(target_os = "macos"), allow(dead_code))]

use std::process::Command;

use hds_core::Warning;
use serde_json::Value;

const PAGE_LEN: usize = 512;
const MAX_ATTRIBUTES: usize = 30;
const ATA_SMART_REVISION: u16 = 0x0010;

#[derive(Debug, Default)]
pub struct SmartctlReport {
    pub model: Option<String>,
    pub serial: Option<String>,
    pub firmware: Option<String>,
    pub rotation_rate: Option<u32>,
    pub power_on_hours: Option<u64>,
    pub ata_smart: Option<Vec<u8>>,
    pub ata_thresholds: Option<Vec<u8>>,
    pub nvme_smart: Option<Vec<u8>>,
    pub warnings: Vec<Warning>,
}

pub fn read(device: &str) -> Result<SmartctlReport, String> {
    let output = Command::new("smartctl")
        .args(["-j", "-a", device])
        .output()
        .map_err(|error| {
            if error.kind() == std::io::ErrorKind::NotFound {
                "smartctl is not installed".to_string()
            } else {
                format!("could not run smartctl: {error}")
            }
        })?;

    let text = String::from_utf8_lossy(&output.stdout);
    if text.trim().is_empty() {
        return Err(format!(
            "smartctl produced no JSON ({}){}",
            output.status,
            stderr_suffix(&output.stderr)
        ));
    }

    let value: Value =
        serde_json::from_str(&text).map_err(|error| format!("smartctl JSON: {error}"))?;

    let mut report = SmartctlReport {
        model: string(&value, "model_name"),
        serial: string(&value, "serial_number"),
        firmware: string(&value, "firmware_version"),
        rotation_rate: unsigned(&value, "rotation_rate")
            .and_then(|value| u32::try_from(value).ok()),
        power_on_hours: value
            .get("power_on_time")
            .and_then(|time| time.get("hours"))
            .and_then(Value::as_u64),
        ..SmartctlReport::default()
    };

    let exit_status = value
        .get("smartctl")
        .and_then(|smartctl| smartctl.get("exit_status"))
        .and_then(Value::as_i64)
        .unwrap_or(0);
    if exit_status & 0x03 != 0 {
        report.warnings.push(Warning::warn(
            "macos_smartctl_status",
            format!("smartctl exit status {exit_status}"),
        ));
    }

    if let Some(messages) = value.get("messages").and_then(Value::as_array) {
        for message in messages {
            if let Some(text) = message.get("string").and_then(Value::as_str) {
                report
                    .warnings
                    .push(Warning::info("macos_smartctl_message", text));
            }
        }
    }

    if value
        .get("smart_status")
        .and_then(|status| status.get("passed"))
        .and_then(Value::as_bool)
        == Some(false)
    {
        report.warnings.push(Warning::warn(
            "macos_smart_failing",
            "smartctl reports that the drive's SMART overall-health test has failed.",
        ));
    }

    if let Some(table) = value
        .get("ata_smart_attributes")
        .and_then(|attributes| attributes.get("table"))
        .and_then(Value::as_array)
    {
        let (page, thresholds) = build_ata_pages(table);
        report.ata_smart = Some(page);
        report.ata_thresholds = Some(thresholds);
    }

    if let Some(log) = value.get("nvme_smart_health_information_log") {
        report.nvme_smart = Some(build_nvme_log(log));
    }

    report.warnings.push(Warning::info(
        "macos_smart_source",
        "SMART values were read through smartctl.",
    ));

    Ok(report)
}

fn stderr_suffix(stderr: &[u8]) -> String {
    let text = String::from_utf8_lossy(stderr);
    let text = text.trim();
    if text.is_empty() {
        String::new()
    } else {
        format!(": {text}")
    }
}

fn string(value: &Value, key: &str) -> Option<String> {
    value.get(key).and_then(Value::as_str).map(str::to_string)
}

fn unsigned(value: &Value, key: &str) -> Option<u64> {
    value.get(key).and_then(Value::as_u64)
}

fn u8_at(value: &Value, key: &str) -> u8 {
    unsigned(value, key).map_or(0, |value| u8::try_from(value).unwrap_or(u8::MAX))
}

fn u32_at(value: &Value, key: &str) -> u32 {
    unsigned(value, key).map_or(0, |value| u32::try_from(value).unwrap_or(u32::MAX))
}

fn u128_at(value: &Value, key: &str) -> u128 {
    unsigned(value, key).map_or(0, u128::from)
}

/// Rebuild the ATA SMART READ DATA and READ THRESHOLDS pages from smartctl's
/// attribute table.
fn build_ata_pages(table: &[Value]) -> (Vec<u8>, Vec<u8>) {
    let mut page = vec![0u8; PAGE_LEN];
    let mut thresholds = vec![0u8; PAGE_LEN];
    page[0..2].copy_from_slice(&ATA_SMART_REVISION.to_le_bytes());
    thresholds[0..2].copy_from_slice(&ATA_SMART_REVISION.to_le_bytes());

    let mut slot = 0;
    for attribute in table {
        if slot >= MAX_ATTRIBUTES {
            break;
        }
        let Some(id) = unsigned(attribute, "id").and_then(|value| u8::try_from(value).ok()) else {
            continue;
        };
        if id == 0 {
            continue;
        }

        let offset = 2 + slot * 12;
        page[offset] = id;

        let flags = attribute
            .get("flags")
            .and_then(|flags| flags.get("value"))
            .and_then(Value::as_u64)
            .unwrap_or(0);
        page[offset + 1..offset + 3].copy_from_slice(&(flags as u16).to_le_bytes());
        page[offset + 3] = u8_at(attribute, "value");
        page[offset + 4] = u8_at(attribute, "worst");

        let raw = attribute
            .get("raw")
            .and_then(|raw| raw.get("value"))
            .and_then(Value::as_u64)
            .unwrap_or(0);
        page[offset + 5..offset + 11].copy_from_slice(&raw.to_le_bytes()[..6]);

        thresholds[offset] = id;
        thresholds[offset + 1] = u8_at(attribute, "thresh");
        slot += 1;
    }

    (page, thresholds)
}

/// Rebuild the `NVMe` SMART/Health log page (log id 0x02) from smartctl's JSON.
fn build_nvme_log(log: &Value) -> Vec<u8> {
    let mut page = vec![0u8; PAGE_LEN];

    page[0] = u8_at(log, "critical_warning");
    if let Some(celsius) = log.get("temperature").and_then(Value::as_f64) {
        let kelvin = (celsius + 273.0).round().clamp(0.0, 65535.0) as u16;
        page[1..3].copy_from_slice(&kelvin.to_le_bytes());
    }
    page[3] = u8_at(log, "available_spare");
    page[4] = u8_at(log, "available_spare_threshold");
    page[5] = u8_at(log, "percentage_used");

    put_u128(&mut page, 32, u128_at(log, "data_units_read"));
    put_u128(&mut page, 48, u128_at(log, "data_units_written"));
    put_u128(&mut page, 64, u128_at(log, "host_reads"));
    put_u128(&mut page, 80, u128_at(log, "host_writes"));
    put_u128(&mut page, 96, u128_at(log, "controller_busy_time"));
    put_u128(&mut page, 112, u128_at(log, "power_cycles"));
    put_u128(&mut page, 128, u128_at(log, "power_on_hours"));
    put_u128(&mut page, 144, u128_at(log, "unsafe_shutdowns"));
    put_u128(&mut page, 160, u128_at(log, "media_errors"));
    put_u128(&mut page, 176, u128_at(log, "num_err_log_entries"));

    page[192..196].copy_from_slice(&u32_at(log, "warning_temp_time").to_le_bytes());
    page[196..200].copy_from_slice(&u32_at(log, "critical_comp_time").to_le_bytes());

    if let Some(sensors) = log.get("temperature_sensors").and_then(Value::as_array) {
        for (index, sensor) in sensors.iter().take(8).enumerate() {
            if let Some(celsius) = sensor.as_f64() {
                let kelvin = (celsius + 273.0).round().clamp(0.0, 65535.0) as u16;
                page[200 + index * 2..202 + index * 2].copy_from_slice(&kelvin.to_le_bytes());
            }
        }
    }

    page
}

fn put_u128(buffer: &mut [u8], offset: usize, value: u128) {
    for index in 0..16 {
        buffer[offset + index] = ((value >> (index * 8)) & 0xFF) as u8;
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn ata_table_becomes_smart_pages() {
        let table = vec![
            serde_json::json!({
                "id": 5, "value": 100, "worst": 100, "thresh": 10,
                "flags": {"value": 51}, "raw": {"value": 0}
            }),
            serde_json::json!({
                "id": 9, "value": 80, "worst": 80, "thresh": 0,
                "flags": {"value": 50}, "raw": {"value": 17654}
            }),
        ];

        let (page, thresholds) = build_ata_pages(&table);
        let smart = hds_smart::parse_smart_page(&page).unwrap();
        let threshold_page = hds_smart::parse_thresholds(&thresholds).unwrap();
        let merged = hds_smart::ata::merge_attributes(&smart, &threshold_page);

        assert_eq!(merged.len(), 2);
        assert_eq!(merged[0].id, 5);
        assert_eq!(merged[0].threshold, 10);
        assert_eq!(merged[1].id, 9);
        assert_eq!(merged[1].raw_u64(), 17654);
        assert_eq!(merged[1].flags, 50);
    }

    #[test]
    fn nvme_log_round_trips() {
        let log = serde_json::json!({
            "critical_warning": 0,
            "temperature": 37,
            "available_spare": 100,
            "available_spare_threshold": 10,
            "percentage_used": 3,
            "data_units_read": 1000,
            "data_units_written": 2000,
            "host_reads": 30000,
            "host_writes": 40000,
            "controller_busy_time": 123,
            "power_cycles": 456,
            "power_on_hours": 4210,
            "unsafe_shutdowns": 7,
            "media_errors": 0,
            "num_err_log_entries": 2,
            "warning_temp_time": 5,
            "critical_comp_time": 1,
            "temperature_sensors": [37, 38]
        });

        let page = build_nvme_log(&log);
        let smart = hds_smart::parse_smart_log(&page).unwrap();

        assert_eq!(smart.available_spare, 100);
        assert_eq!(smart.percentage_used, 3);
        assert_eq!(smart.power_on_hours, 4210);
        assert_eq!(smart.data_units_read, 1000);
        assert_eq!(smart.media_errors, 0);
        assert_eq!(smart.warning_temp_minutes, 5);
        assert_eq!(smart.sensors_k.len(), 2);
        assert!((smart.temperature_c().unwrap() - 37.0).abs() < 0.5);
    }
}
