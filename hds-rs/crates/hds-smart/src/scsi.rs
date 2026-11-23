//! SCSI/SAS INQUIRY, VPD and LOG SENSE parsers.
//!
//! These pages are used for SAS/SCSI drives and for USB bridges that expose a
//! SCSI device instead of ATA pass-through.

use std::fmt::Write as _;

use hds_core::ScsiHealth;
use serde::{Deserialize, Serialize};

use crate::raw::ScsiRawPage;
use crate::{SmartError, SmartResult};

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct ScsiInquiry {
    pub peripheral_device_type: u8,
    pub removable: bool,
    pub version: u8,
    pub vendor: Option<String>,
    pub product: Option<String>,
    pub revision: Option<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct VpdPage {
    pub page_code: u8,
    pub data: Vec<u8>,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct LogParameter {
    pub code: u16,
    pub control: u8,
    pub data: Vec<u8>,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct LogSensePage {
    pub page_code: u8,
    pub subpage_code: u8,
    pub parameters: Vec<LogParameter>,
}

impl LogSensePage {
    pub fn parameter(&self, code: u16) -> Option<&LogParameter> {
        self.parameters.iter().find(|param| param.code == code)
    }

    pub fn value_u64(&self, code: u16) -> Option<u64> {
        self.parameter(code).map(|param| {
            param
                .data
                .iter()
                .fold(0u64, |acc, byte| (acc << 8) | u64::from(*byte))
        })
    }

    pub fn value_u32(&self, code: u16) -> Option<u32> {
        self.value_u64(code)
            .and_then(|value| u32::try_from(value).ok())
    }
}

fn ascii_trim(data: &[u8]) -> Option<String> {
    let text = String::from_utf8_lossy(data)
        .trim_matches(|ch: char| ch == '\0' || ch == ' ')
        .to_string();
    if text.is_empty() {
        None
    } else {
        Some(text)
    }
}

pub fn parse_inquiry(data: &[u8]) -> SmartResult<ScsiInquiry> {
    if data.len() < 36 {
        return Err(SmartError::TooShort {
            need: 36,
            got: data.len(),
        });
    }

    Ok(ScsiInquiry {
        peripheral_device_type: data[0] & 0x1f,
        removable: data[1] & 0x80 != 0,
        version: data[2],
        vendor: ascii_trim(&data[8..16]),
        product: ascii_trim(&data[16..32]),
        revision: ascii_trim(&data[32..36]),
    })
}

pub fn parse_vpd(data: &[u8]) -> SmartResult<VpdPage> {
    if data.len() < 4 {
        return Err(SmartError::TooShort {
            need: 4,
            got: data.len(),
        });
    }
    let page_code = data[1];
    let length = usize::from(u16::from_be_bytes([data[2], data[3]]));
    let end = (4 + length).min(data.len());
    Ok(VpdPage {
        page_code,
        data: data[4..end].to_vec(),
    })
}

pub fn vpd_serial(data: &[u8]) -> SmartResult<Option<String>> {
    let page = parse_vpd(data)?;
    if page.page_code != 0x80 {
        return Ok(None);
    }
    Ok(ascii_trim(&page.data))
}

/// Extract the first NAA designator from a VPD page 0x83 response.
pub fn vpd_naa(data: &[u8]) -> SmartResult<Option<String>> {
    let page = parse_vpd(data)?;
    if page.page_code != 0x83 {
        return Ok(None);
    }

    let mut offset = 0;
    while offset + 4 <= page.data.len() {
        let descriptor = &page.data[offset..];
        let code_set = descriptor[1] & 0x0f;
        let designator_type = descriptor[1] >> 4;
        let length = usize::from(descriptor[3]);
        if offset + 4 + length > page.data.len() {
            break;
        }
        let payload = &descriptor[4..4 + length];
        if code_set == 1 && designator_type == 3 {
            let hex: String =
                payload
                    .iter()
                    .fold(String::with_capacity(payload.len() * 2), |mut out, byte| {
                        let _ = write!(out, "{byte:02x}");
                        out
                    });
            return Ok(Some(format!("0x{hex}")));
        }
        offset += 4 + length;
    }
    Ok(None)
}

pub fn parse_log_sense(data: &[u8]) -> SmartResult<LogSensePage> {
    if data.len() < 4 {
        return Err(SmartError::TooShort {
            need: 4,
            got: data.len(),
        });
    }

    let page_code = data[0] & 0x3f;
    let subpage_code = data[1];
    let length = usize::from(u16::from_be_bytes([data[2], data[3]]));
    let end = (4 + length).min(data.len());

    let mut parameters = Vec::new();
    let mut offset = 4;
    while offset + 4 <= end {
        let code = u16::from_be_bytes([data[offset], data[offset + 1]]);
        let control = data[offset + 2];
        let param_len = usize::from(data[offset + 3]);
        if offset + 4 + param_len > end {
            break;
        }
        parameters.push(LogParameter {
            code,
            control,
            data: data[offset + 4..offset + 4 + param_len].to_vec(),
        });
        offset += 4 + param_len;
    }

    Ok(LogSensePage {
        page_code,
        subpage_code,
        parameters,
    })
}

fn read_error_page(
    page: &LogSensePage,
    corrected: &mut Option<u64>,
    uncorrected: &mut Option<u64>,
) {
    if let Some(value) = page.value_u64(0x0002) {
        *corrected = Some(value);
    }
    if let Some(value) = page.value_u64(0x0003) {
        *uncorrected = Some(value);
    }
}

/// Fold raw SCSI log pages into the normalized health model.
pub fn parse_scsi_health(pages: &[ScsiRawPage]) -> ScsiHealth {
    let mut health = ScsiHealth::default();

    for raw in pages {
        let Ok(page) = parse_log_sense(&raw.data) else {
            continue;
        };
        match page.page_code {
            0x02 => read_error_page(
                &page,
                &mut health.write_errors_corrected,
                &mut health.write_errors_uncorrected,
            ),
            0x03 => read_error_page(
                &page,
                &mut health.read_errors_corrected,
                &mut health.read_errors_uncorrected,
            ),
            0x05 => read_error_page(
                &page,
                &mut health.verify_errors_corrected,
                &mut health.verify_errors_uncorrected,
            ),
            0x06 => {
                health.non_medium_errors = page.value_u64(0x0000);
            }
            0x0d => {
                if let Some(value) = page.value_u32(0x0000) {
                    health.temperature_c = i16::try_from(value).ok();
                }
            }
            0x2f => {
                health.informational_exceptions = page.value_u32(0x0000);
            }
            0x37 => {
                if let Some(value) = page.value_u32(0x0000) {
                    health.background_scan_progress = Some(value as f32);
                }
            }
            _ => {}
        }
    }

    health
}

#[cfg(test)]
mod tests {
    use super::*;

    fn vpd(page: u8, payload: &[u8]) -> Vec<u8> {
        let mut data = vec![0u8, page, 0, 0];
        data[2..4].copy_from_slice(&(payload.len() as u16).to_be_bytes());
        data.extend_from_slice(payload);
        data
    }

    fn log_page(page: u8, params: &[(u16, &[u8])]) -> Vec<u8> {
        let mut payload = Vec::new();
        for (code, data) in params {
            payload.extend_from_slice(&code.to_be_bytes());
            payload.push(0);
            payload.push(data.len() as u8);
            payload.extend_from_slice(data);
        }
        let mut page_data = vec![page, 0, 0, 0];
        page_data[2..4].copy_from_slice(&(payload.len() as u16).to_be_bytes());
        page_data.extend_from_slice(&payload);
        page_data
    }

    #[test]
    fn inquiry_parses_strings() {
        let mut data = vec![0u8; 96];
        data[0] = 0x00;
        data[1] = 0x80;
        data[2] = 0x06;
        data[8..16].copy_from_slice(b"SEAGATE ");
        data[16..32].copy_from_slice(b"ST4000NM000A    ");
        data[32..36].copy_from_slice(b"SN02");
        let inquiry = parse_inquiry(&data).unwrap();
        assert_eq!(inquiry.peripheral_device_type, 0);
        assert!(inquiry.removable);
        assert_eq!(inquiry.vendor.as_deref(), Some("SEAGATE"));
        assert_eq!(inquiry.product.as_deref(), Some("ST4000NM000A"));
        assert_eq!(inquiry.revision.as_deref(), Some("SN02"));
    }

    #[test]
    fn vpd_serial_and_naa() {
        let serial = vpd(0x80, b"S6PENX0T123456");
        assert_eq!(
            vpd_serial(&serial).unwrap().as_deref(),
            Some("S6PENX0T123456")
        );

        let mut descriptor = vec![0u8, 0x31, 0, 8];
        descriptor.extend_from_slice(&[0x50, 0x00, 0xc5, 0x00, 0xaa, 0xbb, 0xcc, 0xdd]);
        let naa = vpd(0x83, &descriptor);
        assert_eq!(
            vpd_naa(&naa).unwrap().as_deref(),
            Some("0x5000c500aabbccdd")
        );
    }

    #[test]
    fn log_sense_parses_parameters() {
        let data = log_page(0x0d, &[(0x0000, &[35]), (0x0001, &[40])]);
        let page = parse_log_sense(&data).unwrap();
        assert_eq!(page.page_code, 0x0d);
        assert_eq!(page.parameters.len(), 2);
        assert_eq!(page.value_u32(0x0000), Some(35));
        assert_eq!(page.value_u32(0x0001), Some(40));
    }

    #[test]
    fn scsi_health_folds_pages() {
        let pages = vec![
            ScsiRawPage {
                page: 0x0d,
                data: log_page(0x0d, &[(0x0000, &[36])]),
            },
            ScsiRawPage {
                page: 0x03,
                data: log_page(0x03, &[(0x0002, &[0, 0, 0, 5]), (0x0003, &[0, 0, 0, 0])]),
            },
            ScsiRawPage {
                page: 0x02,
                data: log_page(0x02, &[(0x0002, &[0, 0, 0, 1]), (0x0003, &[0, 0, 0, 2])]),
            },
            ScsiRawPage {
                page: 0x2f,
                data: log_page(0x2f, &[(0x0000, &[0, 0, 0, 3])]),
            },
        ];
        let health = parse_scsi_health(&pages);
        assert_eq!(health.temperature_c, Some(36));
        assert_eq!(health.read_errors_corrected, Some(5));
        assert_eq!(health.read_errors_uncorrected, Some(0));
        assert_eq!(health.write_errors_corrected, Some(1));
        assert_eq!(health.write_errors_uncorrected, Some(2));
        assert_eq!(health.informational_exceptions, Some(3));
    }

    #[test]
    fn too_short_is_rejected() {
        assert!(parse_inquiry(&[0u8; 4]).is_err());
        assert!(parse_vpd(&[0u8; 2]).is_err());
        assert!(parse_log_sense(&[0u8; 2]).is_err());
    }
}
