//! ATA pass-through: IDENTIFY DEVICE and the two SMART pages.

use std::io;
use std::mem::size_of;

use hds_core::Warning;
use windows_sys::Win32::Storage::IscsiDisc::{
    ATA_FLAGS_DATA_IN, ATA_FLAGS_DRDY_REQUIRED, ATA_PASS_THROUGH_EX, IOCTL_ATA_PASS_THROUGH,
};

use crate::device::Device;

const SECTOR: usize = 512;
const HEADER: usize = size_of::<ATA_PASS_THROUGH_EX>();
const BUFFER: usize = HEADER + SECTOR;

const ATA_IDENTIFY: u8 = 0xEC;
const ATA_SMART: u8 = 0xB0;
const SMART_READ_DATA: u8 = 0xD0;
const SMART_READ_THRESHOLDS: u8 = 0xD1;
const SMART_LBA_LOW: u8 = 0x4F;
const SMART_LBA_MID: u8 = 0xC2;

#[derive(Debug, Default)]
pub struct AtaPages {
    pub identify: Option<Vec<u8>>,
    pub smart: Option<Vec<u8>>,
    pub thresholds: Option<Vec<u8>>,
    pub warnings: Vec<Warning>,
}

pub fn read_pages(device: &Device, drive_number: u8) -> AtaPages {
    let mut pages = AtaPages::default();

    match ata_command(device, ATA_IDENTIFY, 0, 0, 0, 0) {
        Ok(data) => pages.identify = Some(data),
        Err(error) => pages.warnings.push(Warning::warn(
            "windows_ata_identify",
            format!("ATA IDENTIFY failed: {error}"),
        )),
    }

    // SMART goes through the legacy `SMART_RCV_DRIVE_DATA` ioctl first: it is
    // what HDS itself uses (§4.7) and it is accepted by miniports that abort a
    // SMART opcode submitted through `IOCTL_ATA_PASS_THROUGH` (observed here as
    // status 0x51 / error 0x04 on three SATA drives).
    let mut legacy_error = String::new();
    let smart = smart_legacy(device, drive_number, SMART_READ_DATA)
        .inspect_err(|error| legacy_error = error.to_string())
        .or_else(|_| {
            ata_command(
                device,
                ATA_SMART,
                SMART_READ_DATA,
                SMART_LBA_LOW,
                SMART_LBA_MID,
                1,
            )
        });
    match smart {
        Ok(data) => pages.smart = Some(data),
        Err(error) => pages.warnings.push(Warning::warn(
            "windows_ata_smart",
            format!("SMART READ DATA failed: legacy ({legacy_error}), pass-through ({error})"),
        )),
    }

    let thresholds = smart_legacy(device, drive_number, SMART_READ_THRESHOLDS).or_else(|_| {
        ata_command(
            device,
            ATA_SMART,
            SMART_READ_THRESHOLDS,
            SMART_LBA_LOW,
            SMART_LBA_MID,
            1,
        )
    });
    match thresholds {
        Ok(data) => pages.thresholds = Some(data),
        Err(error) => pages.warnings.push(Warning::warn(
            "windows_ata_thresholds",
            format!("SMART READ THRESHOLDS failed: {error}"),
        )),
    }

    pages
}

/// `SMART_RCV_DRIVE_DATA`: the pre-Vista ioctl HDS uses for both SMART pages.
///
/// Input is `SENDCMDINPARAMS` with a 512-byte trailing buffer; output is
/// `SENDCMDOUTPARAMS` (16-byte header, then the page). The ioctl needs the
/// handle to carry `GENERIC_READ | GENERIC_WRITE`.
const SMART_RCV_DRIVE_DATA: u32 = 0x0007_C088;
const SEND_IN_HEADER: usize = 32;
const SEND_OUT_HEADER: usize = 16;

fn smart_legacy(device: &Device, drive_number: u8, feature: u8) -> io::Result<Vec<u8>> {
    let mut input = vec![0_u8; SEND_IN_HEADER + SECTOR];
    input[0..4].copy_from_slice(&(SECTOR as u32).to_le_bytes());
    // IDEREGS: features, sector count, sector number, cylinder low/high,
    // drive/head, command.
    input[4] = feature;
    input[5] = 1;
    input[6] = SMART_LBA_LOW;
    input[7] = SMART_LBA_MID;
    input[8] = 0;
    input[9] = 0xA0;
    input[10] = ATA_SMART;
    input[12] = drive_number;

    let mut output = vec![0_u8; SEND_OUT_HEADER + SECTOR];
    device.ioctl(SMART_RCV_DRIVE_DATA, &input, &mut output)?;

    // DRIVERSTATUS: bDriverError, bIDEStatus, reserved[2], reserved[2].
    let driver_error = output[4];
    let ide_status = output[5];
    if driver_error != 0 {
        return Err(io::Error::other(format!(
            "SMART_RCV_DRIVE_DATA driver error {driver_error}, IDE status 0x{ide_status:02X}"
        )));
    }

    Ok(output[SEND_OUT_HEADER..].to_vec())
}

fn ata_command(
    device: &Device,
    command: u8,
    features: u8,
    lba_low: u8,
    lba_mid: u8,
    sector_count: u8,
) -> io::Result<Vec<u8>> {
    // `ATA_PASS_THROUGH_EX` embeds the data buffer by offset, so keep the
    // header and payload in one 8-byte-aligned allocation.
    let mut storage = vec![0u64; BUFFER.div_ceil(8)];
    let header = storage.as_mut_ptr().cast::<ATA_PASS_THROUGH_EX>();

    // SAFETY: the allocation is large enough for the header, and the pointer
    // is 8-byte aligned by construction.
    unsafe {
        (*header).Length = HEADER as u16;
        (*header).AtaFlags = (ATA_FLAGS_DATA_IN | ATA_FLAGS_DRDY_REQUIRED) as u16;
        (*header).DataTransferLength = SECTOR as u32;
        (*header).TimeOutValue = 10;
        (*header).DataBufferOffset = HEADER;
        (*header).CurrentTaskFile = task_file(command, features, sector_count, lba_low, lba_mid);
    }

    // SAFETY: `storage` is a single allocation used as both the input and
    // output buffer, which is the documented contract of the IOCTL.
    let bytes =
        unsafe { std::slice::from_raw_parts_mut(storage.as_mut_ptr().cast::<u8>(), BUFFER) };
    device.ioctl_in_place(IOCTL_ATA_PASS_THROUGH, bytes)?;

    // SAFETY: the driver wrote the task-file result back into the header.
    // Output layout: 0 = error, 1 = sector count, 2 = sector number,
    // 3 = cylinder low, 4 = cylinder high, 5 = device/head, 6 = status.
    let status = unsafe { (*header).CurrentTaskFile[6] };
    if status & 0x01 != 0 {
        // SAFETY: the error register is the first output byte.
        let error = unsafe { (*header).CurrentTaskFile[0] };
        return Err(io::Error::other(format!(
            "ATA status 0x{status:02X}, error 0x{error:02X}"
        )));
    }

    // SAFETY: the buffer is at least HEADER + SECTOR bytes.
    let payload = unsafe { std::slice::from_raw_parts(bytes.as_ptr().add(HEADER), SECTOR) };
    Ok(payload.to_vec())
}

/// Build the ATA task file for a PIO read command.
///
/// Order: features, sector count, LBA low, LBA mid, LBA high, device,
/// command, reserved.
fn task_file(command: u8, features: u8, sector_count: u8, lba_low: u8, lba_mid: u8) -> [u8; 8] {
    [
        features,
        sector_count,
        lba_low,
        lba_mid,
        0,
        0xA0,
        command,
        0,
    ]
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn identify_task_file_matches_ata() {
        assert_eq!(
            task_file(ATA_IDENTIFY, 0, 0, 0, 0),
            [0, 0, 0, 0, 0, 0xA0, 0xEC, 0]
        );
    }

    #[test]
    fn smart_read_data_task_file_matches_ata() {
        assert_eq!(
            task_file(ATA_SMART, SMART_READ_DATA, 1, SMART_LBA_LOW, SMART_LBA_MID),
            [0xD0, 1, 0x4F, 0xC2, 0, 0xA0, 0xB0, 0]
        );
    }

    #[test]
    fn smart_thresholds_task_file_matches_ata() {
        assert_eq!(
            task_file(
                ATA_SMART,
                SMART_READ_THRESHOLDS,
                1,
                SMART_LBA_LOW,
                SMART_LBA_MID
            ),
            [0xD1, 1, 0x4F, 0xC2, 0, 0xA0, 0xB0, 0]
        );
    }
}
