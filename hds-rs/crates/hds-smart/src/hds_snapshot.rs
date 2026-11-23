//! Parsers for HDS's own snapshot files (used for migration and fixtures).
//!
//! Two layouts are handled:
//!
//! * `.hdd` — 480-byte blocks of 16-byte attribute records:
//!   `id, flags:u16, current, worst, threshold, raw:[u8;6], spare:[u8;4]`.
//! * `.dat` — 66-byte interpreted records:
//!   `id, class, flags:u16, current, worst, threshold, raw:[u8;6],
//!    status_code, text[52]`.
//!
//! The report (`§8.1`, `§8.2`) placed the raw value at byte 5. Re-parsing the
//! shipped samples shows that byte 5 is the threshold: for
//! `ST3500418AS` the report prints threshold 6 / raw `0x096274FF`, which only
//! line up when raw starts at byte 6. The corrected layout is used here.
//!
//! `.hdi` files start with a 512-byte ATA IDENTIFY image followed by HDS
//! metadata (662 bytes total for SATA devices).

use hds_core::{AttrStatus, SmartAttribute};

use crate::ata::{attribute_status, parse_identify, AtaIdentify};
use crate::{catalog, SmartError, SmartResult};

pub const HDD_BLOCK_LEN: usize = 480;
pub const HDD_RECORD_LEN: usize = 16;
pub const DAT_RECORD_LEN: usize = 66;
const DAT_TEXT_OFFSET: usize = 14;

fn record_attribute(
    id: u8,
    flags: u16,
    current: u8,
    worst: u8,
    threshold: u8,
    raw: [u8; 6],
    status: Option<AttrStatus>,
) -> SmartAttribute {
    SmartAttribute {
        id,
        name: catalog::attribute_name_or_vendor(id),
        class: catalog::attribute_class(id),
        flags,
        current,
        worst,
        threshold,
        raw,
        status: status.unwrap_or_else(|| attribute_status(flags, current, threshold)),
    }
}

/// Parse the first 480-byte block of a `.hdd` file.
pub fn parse_hdd_snapshot(data: &[u8]) -> SmartResult<Vec<SmartAttribute>> {
    if data.len() < HDD_RECORD_LEN {
        return Err(SmartError::TooShort {
            need: HDD_RECORD_LEN,
            got: data.len(),
        });
    }

    let mut attributes = Vec::with_capacity(30);
    let end = data.len().min(HDD_BLOCK_LEN);
    for chunk in data[..end].chunks_exact(HDD_RECORD_LEN) {
        let id = chunk[0];
        if id == 0 {
            break;
        }
        attributes.push(record_attribute(
            id,
            u16::from_le_bytes([chunk[1], chunk[2]]),
            chunk[3],
            chunk[4],
            chunk[5],
            [chunk[6], chunk[7], chunk[8], chunk[9], chunk[10], chunk[11]],
            None,
        ));
    }

    if attributes.is_empty() {
        return Err(SmartError::Invalid(
            "no SMART records in .hdd file".to_string(),
        ));
    }
    Ok(attributes)
}

/// Parse every 480-byte block in a multi-snapshot `.hdd` file.
///
/// HDS appends one block per monitoring cycle for drives it has seen while
/// running, so a 17 280-byte file holds 36 snapshots.
pub fn parse_hdd_snapshots(data: &[u8]) -> SmartResult<Vec<Vec<SmartAttribute>>> {
    if data.len() < HDD_RECORD_LEN {
        return Err(SmartError::TooShort {
            need: HDD_RECORD_LEN,
            got: data.len(),
        });
    }

    let mut snapshots = Vec::new();
    for block in data.chunks(HDD_BLOCK_LEN) {
        if block.len() < HDD_RECORD_LEN {
            break;
        }
        match parse_hdd_snapshot(block) {
            Ok(attributes) => snapshots.push(attributes),
            Err(_) => break,
        }
    }

    if snapshots.is_empty() {
        return Err(SmartError::Invalid(
            "no SMART snapshots in .hdd file".to_string(),
        ));
    }
    Ok(snapshots)
}

fn dat_status(code: u8, flags: u16, current: u8, threshold: u8) -> AttrStatus {
    match code {
        // HDS uses 0x02 for "OK" and 0x13 for "OK (Always passing)".
        0x02 | 0x13 => AttrStatus::Ok,
        // Everything else (including the 0x00 "no verdict" marker) is derived
        // from the attribute flags and threshold comparison.
        _ => attribute_status(flags, current, threshold),
    }
}

fn dat_text(record: &[u8]) -> String {
    let end = record
        .iter()
        .position(|byte| *byte == 0)
        .unwrap_or(record.len());
    String::from_utf8_lossy(&record[..end]).trim().to_string()
}

/// Parse a `.dat` interpreted-attribute table.
pub fn parse_dat_snapshot(data: &[u8]) -> SmartResult<Vec<SmartAttribute>> {
    if data.len() < DAT_RECORD_LEN {
        return Err(SmartError::TooShort {
            need: DAT_RECORD_LEN,
            got: data.len(),
        });
    }

    let mut attributes = Vec::with_capacity(data.len() / DAT_RECORD_LEN);
    for record in data.chunks_exact(DAT_RECORD_LEN) {
        // Byte 0 is a record marker (0x01); the attribute id is byte 1.
        if record[0] != 0x01 {
            continue;
        }
        let id = record[1];
        if id == 0 {
            continue;
        }
        let flags = u16::from_le_bytes([record[2], record[3]]);
        let current = record[4];
        let worst = record[5];
        let threshold = record[6];
        let raw = [
            record[7], record[8], record[9], record[10], record[11], record[12],
        ];
        attributes.push(record_attribute(
            id,
            flags,
            current,
            worst,
            threshold,
            raw,
            Some(dat_status(record[13], flags, current, threshold)),
        ));
    }

    if attributes.is_empty() {
        return Err(SmartError::Invalid(
            "no SMART records in .dat file".to_string(),
        ));
    }
    Ok(attributes)
}

/// Parse the status text stored in a `.dat` record (e.g. `OK (Always passing)`).
pub fn dat_record_text(data: &[u8], index: usize) -> Option<String> {
    let start = index.checked_mul(DAT_RECORD_LEN)?;
    let record = data.get(start..start + DAT_RECORD_LEN)?;
    Some(dat_text(&record[DAT_TEXT_OFFSET..]))
}

pub fn parse_hdi_identify(data: &[u8]) -> SmartResult<AtaIdentify> {
    parse_identify(data)
}

/// Identity stored in HDS's `_scsi.hdi` files.
///
/// These are not raw SCSI INQUIRY responses. They start with a length-prefixed
/// product string, then a length-prefixed revision string:
/// `[len][name...] 00 [len][revision...]`.
#[derive(Debug, Clone, PartialEq, Eq)]
pub struct HdsScsiIdentity {
    pub model: String,
    pub vendor: Option<String>,
    pub product: Option<String>,
    pub revision: Option<String>,
}

fn length_prefixed_ascii(data: &[u8], offset: usize) -> Option<(String, usize)> {
    let length = usize::from(*data.get(offset)?);
    if length == 0 || length > 64 {
        return None;
    }
    let start = offset + 1;
    let end = start.checked_add(length)?;
    let bytes = data.get(start..end)?;
    let text = String::from_utf8_lossy(bytes).trim().to_string();
    if text.is_empty() {
        None
    } else {
        Some((text, end))
    }
}

pub fn parse_hds_scsi_identity(data: &[u8]) -> SmartResult<HdsScsiIdentity> {
    if data.len() < 4 {
        return Err(SmartError::TooShort {
            need: 4,
            got: data.len(),
        });
    }

    let (model, mut offset) = length_prefixed_ascii(data, 0)
        .ok_or_else(|| SmartError::Invalid("missing HDS SCSI product string".to_string()))?;

    // Skip padding spaces, then the NUL separator, then read the revision.
    while data.get(offset) == Some(&b' ') {
        offset += 1;
    }
    if data.get(offset) == Some(&0) {
        offset += 1;
    }
    let revision = length_prefixed_ascii(data, offset).map(|(text, _)| text);

    let (vendor, product) = match model.split_once(' ') {
        Some((vendor, product)) if !product.trim().is_empty() => (
            Some(vendor.trim().to_string()),
            Some(product.trim().to_string()),
        ),
        _ => (None, Some(model.clone())),
    };

    Ok(HdsScsiIdentity {
        model,
        vendor,
        product,
        revision,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn real_hdd_snapshot_fixture() {
        let data = include_bytes!(
            "../../../fixtures/hds/DISKDATA_ST500LM021-1KJ152_W62D6F0R_0002YXM1.hdd"
        );
        let attributes = parse_hdd_snapshot(data).unwrap();
        assert!(attributes.len() >= 10);

        let attr5 = attributes.iter().find(|a| a.id == 5).unwrap();
        assert_eq!(attr5.raw_u64(), 0);
        assert_eq!(attr5.threshold, 36);

        let attr9 = attributes.iter().find(|a| a.id == 9).unwrap();
        assert_eq!(attr9.raw_u64(), 0x44f6);
        assert_eq!(attr9.current, 0x50);
        assert_eq!(attr9.worst, 0x50);
        assert_eq!(attr9.threshold, 0);

        let attr194 = attributes.iter().find(|a| a.id == 194).unwrap();
        assert_eq!(attr194.raw_u64() & 0xff, 37);
        assert_eq!(attr194.threshold, 0);
    }

    #[test]
    fn hdd_attr9_matches_hds_report_for_st3500418as() {
        let data = include_bytes!("../../../fixtures/hds/DISKDATA_ST3500418AS_9VMEM09R_CC38.hdd");
        let attributes = parse_hdd_snapshot(data).unwrap();
        let attr9 = attributes.iter().find(|a| a.id == 9).unwrap();
        // The HDSTest report was captured one hour earlier and shows 0x4827.
        assert_eq!(attr9.raw_u64(), 0x4828);
        assert_eq!(attr9.threshold, 0);

        let attr1 = attributes.iter().find(|a| a.id == 1).unwrap();
        assert_eq!(attr1.threshold, 6);

        let attr190 = attributes.iter().find(|a| a.id == 190).unwrap();
        assert_eq!(attr190.threshold, 45);
        assert_eq!(attr190.current, 61);
    }

    #[test]
    fn multi_snapshot_file_is_split() {
        let data = include_bytes!(
            "../../../fixtures/hds/DISKDATA_ST500LM021-1KJ152_W62D6F0R_0002YXM1.hdd"
        );
        let snapshots = parse_hdd_snapshots(data).unwrap();
        assert_eq!(snapshots.len(), data.len() / HDD_BLOCK_LEN);

        let hours: Vec<u64> = snapshots
            .iter()
            .map(|snapshot| {
                snapshot
                    .iter()
                    .find(|attr| attr.id == 9)
                    .map_or(0, SmartAttribute::raw_u64)
            })
            .collect();
        assert!(hours.windows(2).all(|pair| pair[0] <= pair[1]));
        assert!(hours.last().copied().unwrap() > hours[0]);
    }

    #[test]
    fn dat_matches_hdd_and_report() {
        let hdd = include_bytes!("../../../fixtures/hds/DISKDATA_ST3500418AS_9VMEM09R_CC38.hdd");
        let dat = include_bytes!("../../../fixtures/hds/DISKDATA_ST3500418AS_9VMEM09R_CC38.dat");

        let from_hdd = parse_hdd_snapshot(hdd).unwrap();
        let from_dat = parse_dat_snapshot(dat).unwrap();
        assert_eq!(from_hdd.len(), from_dat.len());

        let attr9 = from_dat.iter().find(|a| a.id == 9).unwrap();
        // The .dat table matches the HDSTest report (0x4827); the .hdd block
        // was appended one hour later (0x4828).
        assert_eq!(attr9.raw_u64(), 0x4827);
        assert_eq!(attr9.current, 0x4f);
        assert_eq!(attr9.worst, 0x4f);
        assert_eq!(attr9.status, AttrStatus::Ok);

        let attr1 = from_dat.iter().find(|a| a.id == 1).unwrap();
        assert_eq!(attr1.raw_u64(), 0x0962_74ff);
        assert_eq!(attr1.threshold, 6);

        assert_eq!(dat_record_text(dat, 0).as_deref(), Some("OK"));
        assert_eq!(
            dat_record_text(dat, 1).as_deref(),
            Some("OK (Always passing)")
        );
    }

    #[test]
    fn real_hdi_fixture_parses() {
        let data = include_bytes!(
            "../../../fixtures/hds/DISKDATA_ST500LM021-1KJ152_W62D6F0R_0002YXM1.hdi"
        );
        let identify = parse_hdi_identify(data).unwrap();
        assert_eq!(identify.model.as_deref(), Some("ST500LM021-1KJ152"));
    }

    #[test]
    fn hds_scsi_identity_parses() {
        let data = include_bytes!("../../../fixtures/hds/DISKDATA_SCSI____DISK_1.00_1.00_scsi.hdi");
        let identity = parse_hds_scsi_identity(data).unwrap();
        assert_eq!(identity.model, "SCSI    DISK");
        assert_eq!(identity.vendor.as_deref(), Some("SCSI"));
        assert_eq!(identity.product.as_deref(), Some("DISK"));
        assert_eq!(identity.revision.as_deref(), Some("1.00"));

        let data =
            include_bytes!("../../../fixtures/hds/DISKDATA_Generic_Flash_Disk___8.07_scsi.hdi");
        let identity = parse_hds_scsi_identity(data).unwrap();
        assert_eq!(identity.model, "Generic Flash Disk");
        assert_eq!(identity.vendor.as_deref(), Some("Generic"));
        assert_eq!(identity.product.as_deref(), Some("Flash Disk"));
        assert_eq!(identity.revision.as_deref(), Some("8.07"));
    }

    #[test]
    fn hds_scsi_identity_rejects_short_data() {
        assert!(parse_hds_scsi_identity(&[0u8; 2]).is_err());
        assert!(parse_hds_scsi_identity(&[0u8; 16]).is_err());
    }

    #[test]
    fn short_snapshot_is_rejected() {
        assert!(parse_hdd_snapshot(&[0u8; 4]).is_err());
        assert!(parse_hdd_snapshot(&[0u8; 16]).is_err());
        assert!(parse_dat_snapshot(&[0u8; 4]).is_err());
    }

    #[test]
    fn threshold_breach_is_failing() {
        let mut block = [0u8; HDD_BLOCK_LEN];
        block[0] = 5;
        block[1..3].copy_from_slice(&0x0033u16.to_le_bytes());
        block[3] = 5;
        block[4] = 5;
        block[5] = 10;
        let attributes = parse_hdd_snapshot(&block).unwrap();
        assert_eq!(attributes[0].status, AttrStatus::Failing);
    }
}
