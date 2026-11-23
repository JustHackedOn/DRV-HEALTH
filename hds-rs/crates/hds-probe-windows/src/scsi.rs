//! SCSI pass-through for USB bridges, SAS and RAID volumes.

use std::io;
use std::mem::size_of;

use hds_core::Warning;
use hds_smart::raw::{ScsiRaw, ScsiRawPage};
use windows_sys::Win32::Storage::IscsiDisc::{
    IOCTL_SCSI_PASS_THROUGH_DIRECT, SCSI_IOCTL_DATA_IN, SCSI_PASS_THROUGH_DIRECT,
};

use crate::device::Device;

const HEADER: usize = size_of::<SCSI_PASS_THROUGH_DIRECT>();
const SENSE: usize = 32;
const INQUIRY_LEN: usize = 96;
const VPD_LEN: usize = 255;
const LOG_LEN: usize = 252;

const LOG_PAGES: [u8; 5] = [0x02, 0x03, 0x0D, 0x2F, 0x37];

pub fn read_pages(device: &Device) -> ScsiRaw {
    let mut raw = ScsiRaw::default();

    match inquiry(device, 0, INQUIRY_LEN) {
        Ok(data) => raw.inquiry = Some(data),
        Err(error) => raw.warnings.push(Warning::warn(
            "windows_scsi_inquiry",
            format!("SCSI INQUIRY failed: {error}"),
        )),
    }

    match inquiry(device, 0x80, VPD_LEN) {
        Ok(data) => raw.vpd80 = Some(data),
        Err(error) => raw.warnings.push(Warning::warn(
            "windows_scsi_vpd80",
            format!("SCSI VPD 0x80 failed: {error}"),
        )),
    }

    match inquiry(device, 0x83, VPD_LEN) {
        Ok(data) => raw.vpd83 = Some(data),
        Err(error) => raw.warnings.push(Warning::warn(
            "windows_scsi_vpd83",
            format!("SCSI VPD 0x83 failed: {error}"),
        )),
    }

    for page in LOG_PAGES {
        match log_sense(device, page) {
            Ok(data) => raw.log_pages.push(ScsiRawPage { page, data }),
            Err(error) => raw.warnings.push(Warning::warn(
                format!("windows_scsi_log_{page:02x}"),
                format!("SCSI LOG SENSE page 0x{page:02X} failed: {error}"),
            )),
        }
    }

    raw
}

fn inquiry(device: &Device, page: u8, length: usize) -> io::Result<Vec<u8>> {
    let mut cdb = [0u8; 16];
    cdb[0] = 0x12;
    cdb[1] = u8::from(page != 0);
    cdb[2] = page;
    cdb[3] = u8::try_from(length >> 8).unwrap_or(0);
    cdb[4] = u8::try_from(length & 0xFF).unwrap_or(0);
    transfer(device, &cdb, 6, length)
}

fn log_sense(device: &Device, page: u8) -> io::Result<Vec<u8>> {
    let mut cdb = [0u8; 16];
    cdb[0] = 0x4D;
    cdb[2] = page & 0x3F;
    cdb[7] = u8::try_from(LOG_LEN >> 8).unwrap_or(0);
    cdb[8] = u8::try_from(LOG_LEN & 0xFF).unwrap_or(0);
    transfer(device, &cdb, 10, LOG_LEN)
}

fn transfer(device: &Device, cdb: &[u8; 16], cdb_len: u8, length: usize) -> io::Result<Vec<u8>> {
    let total = HEADER + length + SENSE;
    let mut storage = vec![0u64; total.div_ceil(8)];
    let header = storage.as_mut_ptr().cast::<SCSI_PASS_THROUGH_DIRECT>();

    // SAFETY: the allocation holds the header, payload and sense area.
    unsafe {
        (*header).Length = HEADER as u16;
        (*header).CdbLength = cdb_len;
        (*header).DataIn = SCSI_IOCTL_DATA_IN as u8;
        (*header).DataTransferLength = length as u32;
        (*header).TimeOutValue = 10;
        (*header).DataBuffer = storage.as_mut_ptr().add(HEADER).cast();
        (*header).SenseInfoLength = SENSE as u8;
        (*header).SenseInfoOffset = (HEADER + length) as u32;
        (*header).Cdb.copy_from_slice(cdb);
    }

    // SAFETY: `storage` is used as both input and output for the IOCTL.
    let bytes = unsafe { std::slice::from_raw_parts_mut(storage.as_mut_ptr().cast::<u8>(), total) };
    device.ioctl_in_place(IOCTL_SCSI_PASS_THROUGH_DIRECT, bytes)?;

    // SAFETY: the header was written in place by the driver.
    let status = unsafe { (*header).ScsiStatus };
    if status != 0 {
        return Err(io::Error::other(format!("SCSI status 0x{status:02X}")));
    }

    // SAFETY: the payload starts after the header and has `length` bytes.
    let payload = unsafe { std::slice::from_raw_parts(bytes.as_ptr().add(HEADER), length) };
    Ok(payload.to_vec())
}
