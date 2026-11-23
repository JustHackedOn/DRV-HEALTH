//! ATA IDENTIFY and SMART page parsers.
//!
//! References: ATA/ATAPI-8, and the reverse-engineering report §4.5.2, §4.7.1,
//! §8.1. The SMART data page is 512 bytes with 30 twelve-byte attribute
//! records; thresholds live in a separate 512-byte page.

use hds_core::{AttrStatus, SmartAttribute, TransferMode};
use serde::{Deserialize, Serialize};

use crate::{catalog, SmartError, SmartResult};

pub const IDENTIFY_LEN: usize = 512;
pub const SMART_PAGE_LEN: usize = 512;
pub const THRESHOLD_PAGE_LEN: usize = 512;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct RawSmartAttribute {
    pub id: u8,
    pub flags: u16,
    pub current: u8,
    pub worst: u8,
    pub raw: [u8; 6],
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SmartThreshold {
    pub id: u8,
    pub threshold: u8,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SmartPage {
    pub revision: u16,
    pub attributes: Vec<RawSmartAttribute>,
    pub offline_data_collection: u8,
    pub self_test_execution: u8,
    pub total_time_minutes: u16,
    pub offline_data_collection_capability: u8,
    pub self_test_capability: u8,
    pub error_logging_capability: u16,
    pub short_test_minutes: u8,
    pub extended_test_minutes: u8,
    pub conveyance_test_minutes: u8,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct AtaIdentify {
    pub general_configuration: u16,
    pub serial: Option<String>,
    pub firmware: Option<String>,
    pub model: Option<String>,
    pub capabilities: u16,
    pub lba28_sectors: u32,
    pub lba48_sectors: u64,
    pub logical_sector_size: u32,
    pub physical_sector_size: u32,
    pub rotation_rpm: Option<u32>,
    pub form_factor: Option<String>,
    pub wwn: Option<String>,
    pub major_version: u16,
    pub minor_version: u16,
    pub command_sets: [u16; 4],
    pub trim_supported: bool,
    pub ncq_supported: bool,
    pub sata_generation: Option<u8>,
    pub transfer: Option<TransferMode>,
    pub is_ssd: Option<bool>,
}

impl AtaIdentify {
    pub fn capacity_bytes(&self) -> u64 {
        let sectors = if self.lba48_sectors > 0 {
            self.lba48_sectors
        } else {
            u64::from(self.lba28_sectors)
        };
        sectors.saturating_mul(u64::from(self.logical_sector_size.max(512)))
    }
}

fn word(buf: &[u8], index: usize) -> u16 {
    let offset = index * 2;
    u16::from_le_bytes([buf[offset], buf[offset + 1]])
}

/// ATA strings are stored as byte pairs in word order; the raw bytes are
/// already in display order, so copy them directly instead of byte-swapping.
fn ata_string(buf: &[u8], start_word: usize, words: usize) -> Option<String> {
    let start = start_word * 2;
    let end = start + words * 2;
    let bytes = buf.get(start..end)?;
    let text = String::from_utf8_lossy(bytes)
        .trim_matches(|ch: char| ch == ' ' || ch == '\0')
        .to_string();
    if text.is_empty() {
        None
    } else {
        Some(text)
    }
}

pub fn parse_smart_page(data: &[u8]) -> SmartResult<SmartPage> {
    if data.len() < SMART_PAGE_LEN {
        return Err(SmartError::TooShort {
            need: SMART_PAGE_LEN,
            got: data.len(),
        });
    }

    let mut attributes = Vec::with_capacity(30);
    for index in 0..30 {
        let offset = 2 + index * 12;
        let id = data[offset];
        if id == 0 {
            continue;
        }
        attributes.push(RawSmartAttribute {
            id,
            flags: u16::from_le_bytes([data[offset + 1], data[offset + 2]]),
            current: data[offset + 3],
            worst: data[offset + 4],
            raw: [
                data[offset + 5],
                data[offset + 6],
                data[offset + 7],
                data[offset + 8],
                data[offset + 9],
                data[offset + 10],
            ],
        });
    }

    Ok(SmartPage {
        revision: word(data, 0),
        attributes,
        offline_data_collection: data[362],
        self_test_execution: data[363],
        total_time_minutes: word(data, 182),
        offline_data_collection_capability: data[366],
        self_test_capability: data[367],
        error_logging_capability: word(data, 184),
        short_test_minutes: data[370],
        extended_test_minutes: data[371],
        conveyance_test_minutes: data[372],
    })
}

pub fn parse_thresholds(data: &[u8]) -> SmartResult<Vec<SmartThreshold>> {
    if data.len() < THRESHOLD_PAGE_LEN {
        return Err(SmartError::TooShort {
            need: THRESHOLD_PAGE_LEN,
            got: data.len(),
        });
    }

    let mut thresholds = Vec::with_capacity(30);
    for index in 0..30 {
        let offset = 2 + index * 12;
        let id = data[offset];
        if id == 0 {
            continue;
        }
        thresholds.push(SmartThreshold {
            id,
            threshold: data[offset + 1],
        });
    }
    Ok(thresholds)
}

/// Classify an attribute from its flags, normalized value and threshold.
///
/// A drive is only marked failing when the normalized value has actually
/// reached the published threshold. Values close to it are `PreFail`; a
/// pre-failure attribute without a threshold stays informational.
pub fn attribute_status(flags: u16, current: u8, threshold: u8) -> AttrStatus {
    if threshold > 0 {
        if current <= threshold {
            return AttrStatus::Failing;
        }
        if current <= threshold.saturating_add(10) {
            return AttrStatus::PreFail;
        }
    }
    if flags & 0x0001 != 0 && threshold == 0 {
        // Pre-failure attribute without a published threshold: informational
        // only. Do not invent a failure.
        return AttrStatus::Unknown;
    }
    AttrStatus::Ok
}

/// Merge a SMART data page with its threshold page into the public model.
pub fn merge_attributes(page: &SmartPage, thresholds: &[SmartThreshold]) -> Vec<SmartAttribute> {
    page.attributes
        .iter()
        .map(|raw| {
            let threshold = thresholds
                .iter()
                .find(|entry| entry.id == raw.id)
                .map_or(0, |entry| entry.threshold);
            SmartAttribute {
                id: raw.id,
                name: catalog::attribute_name_or_vendor(raw.id),
                class: catalog::attribute_class(raw.id),
                flags: raw.flags,
                current: raw.current,
                worst: raw.worst,
                threshold,
                raw: raw.raw,
                status: attribute_status(raw.flags, raw.current, threshold),
            }
        })
        .collect()
}

pub fn parse_identify(data: &[u8]) -> SmartResult<AtaIdentify> {
    if data.len() < IDENTIFY_LEN {
        return Err(SmartError::TooShort {
            need: IDENTIFY_LEN,
            got: data.len(),
        });
    }

    let word_106 = word(data, 106);
    let logical_sector_size = if word_106 & 0x1000 != 0 {
        let from_words = u32::from(word(data, 118)).saturating_mul(2);
        if from_words >= 256 {
            from_words
        } else {
            512
        }
    } else {
        512
    };

    let sectors_per_physical = if word_106 & 0x4000 != 0 {
        1_u32.checked_shl(u32::from(word_106 & 0x000f)).unwrap_or(1)
    } else {
        1
    };
    let physical_sector_size = logical_sector_size.saturating_mul(sectors_per_physical);

    let lba28_sectors = u32::from(word(data, 60)) | (u32::from(word(data, 61)) << 16);
    let lba48_sectors = u64::from(word(data, 100))
        | (u64::from(word(data, 101)) << 16)
        | (u64::from(word(data, 102)) << 32)
        | (u64::from(word(data, 103)) << 48);

    let rotation_rpm = match word(data, 217) {
        // 0x0001 is the ATA "non-rotating media" marker.
        1 => Some(0),
        // 0 and 0xFFFF mean unknown.
        0 | 0xffff => None,
        // Some drives report the nominal RPM directly (e.g. 0x1C20 = 7200).
        rpm if rpm >= 100 => Some(u32::from(rpm)),
        // Small reserved/legacy encodings are not RPM values.
        _ => None,
    };

    let form_factor = match word(data, 168) & 0x000f {
        1 => Some("5.25\"".to_string()),
        2 => Some("3.5\"".to_string()),
        3 => Some("2.5\"".to_string()),
        4 => Some("1.8\"".to_string()),
        5 => Some("<1.8\"".to_string()),
        _ => None,
    };

    let wwn_raw = u64::from(word(data, 108))
        | (u64::from(word(data, 109)) << 16)
        | (u64::from(word(data, 110)) << 32)
        | (u64::from(word(data, 111)) << 48);
    let wwn = (wwn_raw != 0).then(|| format!("0x{wwn_raw:016X}"));

    let sata_generation = if word(data, 76) != 0 {
        Some(1)
    } else if word(data, 77) != 0 {
        Some(2)
    } else if word(data, 78) != 0 {
        Some(3)
    } else if word(data, 79) != 0 {
        Some(4)
    } else {
        None
    };

    let trim_supported = word(data, 169) & 0x0001 != 0;
    let ncq_supported = word(data, 76) & 0x0100 != 0;

    let transfer = parse_transfer_mode(data, sata_generation);

    let is_ssd = rotation_rpm.map(|rpm| rpm == 0);

    Ok(AtaIdentify {
        general_configuration: word(data, 0),
        serial: ata_string(data, 10, 10),
        firmware: ata_string(data, 23, 4),
        model: ata_string(data, 27, 20),
        capabilities: word(data, 49),
        lba28_sectors,
        lba48_sectors,
        logical_sector_size,
        physical_sector_size,
        rotation_rpm,
        form_factor,
        wwn,
        major_version: word(data, 80),
        minor_version: word(data, 81),
        command_sets: [
            word(data, 82),
            word(data, 83),
            word(data, 84),
            word(data, 87),
        ],
        trim_supported,
        ncq_supported,
        sata_generation,
        transfer,
        is_ssd,
    })
}

fn highest_bit(mask: u16, limit: u8) -> Option<u8> {
    (0..limit).rev().find(|bit| mask & (1 << bit) != 0)
}

fn parse_transfer_mode(data: &[u8], sata_generation: Option<u8>) -> Option<TransferMode> {
    let udma = word(data, 88);
    let udma_supported = udma & 0x007f;
    if udma_supported != 0 {
        let max = highest_bit(udma_supported, 7);
        let current = highest_bit((udma >> 8) & 0x007f, 7);
        let label = match sata_generation {
            Some(3) => Some("SATA/600".to_string()),
            Some(2) => Some("SATA/300".to_string()),
            Some(1) => Some("SATA/150".to_string()),
            _ => max.map(|mode| format!("UDMA{mode}")),
        };
        return Some(TransferMode {
            current,
            max,
            label,
        });
    }

    let mdma = word(data, 63);
    let mdma_supported = mdma & 0x0007;
    if mdma_supported != 0 {
        let max = highest_bit(mdma_supported, 3);
        let current = highest_bit((mdma >> 8) & 0x0007, 3);
        return Some(TransferMode {
            current,
            max,
            label: max.map(|mode| format!("MDMA{mode}")),
        });
    }

    None
}

#[cfg(test)]
mod tests {
    use super::*;

    fn set_word(buf: &mut [u8], index: usize, value: u16) {
        let offset = index * 2;
        buf[offset..offset + 2].copy_from_slice(&value.to_le_bytes());
    }

    fn set_ata_string(buf: &mut [u8], start_word: usize, text: &str) {
        let start = start_word * 2;
        let bytes = text.as_bytes();
        for (index, byte) in bytes.iter().enumerate() {
            buf[start + index] = *byte;
        }
        for byte in &mut buf[start + bytes.len()..start + bytes.len() + 2] {
            *byte = b' ';
        }
    }

    #[test]
    fn identify_parses_synthetic_buffer() {
        let mut buf = vec![0u8; 512];
        set_word(&mut buf, 0, 0x0c5a);
        set_ata_string(&mut buf, 10, "W62D6F0R");
        set_ata_string(&mut buf, 23, "0002YXM1");
        set_ata_string(&mut buf, 27, "ST500LM021-1KJ152");
        set_word(&mut buf, 60, 0xffff);
        set_word(&mut buf, 61, 0x0fff);
        set_word(&mut buf, 100, 0x1234);
        set_word(&mut buf, 101, 0x5678);
        set_word(&mut buf, 106, 0x4000 | 0x0003);
        set_word(&mut buf, 118, 256);
        set_word(&mut buf, 76, 0x0100);
        set_word(&mut buf, 169, 0x0001);
        set_word(&mut buf, 217, 0x1c20);
        set_word(&mut buf, 88, 0x7f | (0x3f << 8));

        let identify = parse_identify(&buf).unwrap();
        assert_eq!(identify.serial.as_deref(), Some("W62D6F0R"));
        assert_eq!(identify.firmware.as_deref(), Some("0002YXM1"));
        assert_eq!(identify.model.as_deref(), Some("ST500LM021-1KJ152"));
        assert_eq!(identify.lba48_sectors, 0x5678_1234);
        assert_eq!(identify.logical_sector_size, 512);
        assert_eq!(identify.physical_sector_size, 4096);
        assert_eq!(identify.rotation_rpm, Some(7200));
        assert!(identify.trim_supported);
        assert!(identify.ncq_supported);
        assert_eq!(identify.sata_generation, Some(1));
        assert_eq!(
            identify.transfer.as_ref().and_then(|t| t.label.as_deref()),
            Some("SATA/150")
        );
    }

    #[test]
    fn smart_page_and_thresholds_merge() {
        let mut page = vec![0u8; 512];
        set_word(&mut page, 0, 0x0010);
        let mut put = |index: usize, id: u8, flags: u16, current: u8, worst: u8, raw: u64| {
            let offset = 2 + index * 12;
            page[offset] = id;
            page[offset + 1..offset + 3].copy_from_slice(&flags.to_le_bytes());
            page[offset + 3] = current;
            page[offset + 4] = worst;
            page[offset + 5..offset + 11].copy_from_slice(&raw.to_le_bytes()[..6]);
        };
        put(0, 5, 0x0033, 100, 100, 0);
        put(1, 9, 0x0032, 80, 80, 17_654);
        put(2, 194, 0x0022, 66, 34, 34);
        put(3, 197, 0x0032, 100, 100, 0);
        put(4, 199, 0x0032, 200, 200, 0);
        page[362] = 0;
        page[363] = 0;
        set_word(&mut page, 182, 120);
        page[366] = 0x7b;
        page[367] = 0x03;
        set_word(&mut page, 184, 0x0001);
        page[370] = 2;
        page[371] = 120;
        page[372] = 5;

        let mut thresholds = vec![0u8; 512];
        set_word(&mut thresholds, 0, 0x0010);
        let mut put_threshold = |index: usize, id: u8, threshold: u8| {
            let offset = 2 + index * 12;
            thresholds[offset] = id;
            thresholds[offset + 1] = threshold;
        };
        put_threshold(0, 5, 10);
        put_threshold(1, 197, 0);
        put_threshold(2, 199, 0);

        let page = parse_smart_page(&page).unwrap();
        let thresholds = parse_thresholds(&thresholds).unwrap();
        assert_eq!(page.attributes.len(), 5);
        assert_eq!(page.total_time_minutes, 120);
        assert_eq!(page.short_test_minutes, 2);

        let merged = merge_attributes(&page, &thresholds);
        assert_eq!(merged.len(), 5);
        assert_eq!(merged[0].name, "Reallocated Sector Count");
        assert_eq!(merged[0].threshold, 10);
        assert_eq!(merged[0].status, AttrStatus::Ok);
        assert_eq!(merged[1].raw_u64(), 17_654);
        assert_eq!(merged[2].name, "Temperature");
        assert_eq!(merged[2].raw_u64(), 34);
        assert_eq!(merged[3].status, AttrStatus::Ok);
    }

    #[test]
    fn threshold_failure_is_detected() {
        let mut page = vec![0u8; 512];
        let offset = 2;
        page[offset] = 5;
        page[offset + 1..offset + 3].copy_from_slice(&0x0033u16.to_le_bytes());
        page[offset + 3] = 5;
        page[offset + 4] = 5;

        let page = parse_smart_page(&page).unwrap();
        let merged = merge_attributes(
            &page,
            &[SmartThreshold {
                id: 5,
                threshold: 10,
            }],
        );
        assert_eq!(merged[0].status, AttrStatus::Failing);
    }

    #[test]
    fn too_short_is_rejected() {
        assert!(parse_smart_page(&[0u8; 10]).is_err());
        assert!(parse_thresholds(&[0u8; 10]).is_err());
        assert!(parse_identify(&[0u8; 10]).is_err());
    }

    #[test]
    fn real_hdi_identify_fixture() {
        let data = include_bytes!(
            "../../../fixtures/hds/DISKDATA_ST500LM021-1KJ152_W62D6F0R_0002YXM1.hdi"
        );
        let identify = parse_identify(data).unwrap();
        assert_eq!(identify.model.as_deref(), Some("ST500LM021-1KJ152"));
        assert_eq!(identify.serial.as_deref(), Some("W62D6F0R"));
        assert_eq!(identify.firmware.as_deref(), Some("0002YXM1"));
        assert_eq!(identify.logical_sector_size, 512);
        assert!(identify.capacity_bytes() > 400_000_000_000);
        assert_eq!(identify.rotation_rpm, Some(7200));
    }
}
