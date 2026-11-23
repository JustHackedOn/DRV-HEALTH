//! `SG_IO` transport for ATA and SCSI commands.
//!
//! ATA uses ATA PASS-THROUGH (16) first and falls back to the 12-byte form
//! for bridges that only understand the older CDB.

use std::fs::File;
use std::os::unix::io::AsRawFd;

use hds_core::Warning;
use hds_smart::raw::{ScsiRaw, ScsiRawPage};

const SENSE_LEN: usize = 32;
const TIMEOUT_MS: u32 = 10_000;
const SECTOR: usize = 512;

/// `SG_IO` request number.
const SG_IO: libc::c_ulong = 0x2285;
/// Transfer direction: device to host.
const SG_DXFER_FROM_DEV: libc::c_int = -3;
/// Transfer direction: no data phase.
const SG_DXFER_NONE: libc::c_int = -1;

/// `struct sg_io_hdr` from `<scsi/sg.h>`. `libc` does not expose it, so the
/// layout is repeated here field for field.
#[repr(C)]
#[derive(Debug)]
struct SgIoHdr {
    interface_id: libc::c_int,
    dxfer_direction: libc::c_int,
    cmd_len: libc::c_uchar,
    mx_sb_len: libc::c_uchar,
    iovec_count: libc::c_ushort,
    dxfer_len: libc::c_uint,
    dxferp: *mut libc::c_void,
    cmdp: *mut libc::c_uchar,
    sbp: *mut libc::c_uchar,
    timeout: libc::c_uint,
    flags: libc::c_uint,
    pack_id: libc::c_int,
    usr_ptr: *mut libc::c_void,
    status: libc::c_uchar,
    masked_status: libc::c_uchar,
    msg_status: libc::c_uchar,
    sb_len_wr: libc::c_uchar,
    host_status: libc::c_ushort,
    driver_status: libc::c_ushort,
    resid: libc::c_int,
    duration: libc::c_uint,
    info: libc::c_uint,
}

const ATA_IDENTIFY: u8 = 0xEC;
const ATA_SMART: u8 = 0xB0;
const SMART_READ_DATA: u8 = 0xD0;
const SMART_READ_THRESHOLDS: u8 = 0xD1;
const SMART_ENABLE: u8 = 0xD8;
/// The SMART signature lives in the *cylinder* registers: `CYL_LOW` is the
/// `LBA_MID` task-file byte (0x4F) and `CYL_HIGH` is `LBA_HIGH` (0xC2). Sending
/// them as `LBA_LOW`/`LBA_MID` makes the drive abort every SMART command with
/// status 0x51 / error 0x04.
const SMART_CYL_LOW: u8 = 0x4F;
const SMART_CYL_HIGH: u8 = 0xC2;
/// SAT PROTOCOL field value: 4 = PIO data-in (3 is *non-data*, which makes the
/// SATL reject a command that carries a data-in buffer). These are the values
/// smartmontools sends; see `sat_device::ata_pass_through` in `scsiata.cpp`.
const ATA_PROTOCOL_PIO_DATA_IN: u8 = 4;
/// SAT PROTOCOL field value for a command with no data phase (SMART ENABLE).
const ATA_PROTOCOL_NON_DATA: u8 = 3;
/// CDB byte 2 for a command with no data phase (`t_length` = 0).
const ATA_CDB_FLAGS_NO_DATA: u8 = 0x0C;
/// CDB byte 2 flags: `ck_cond` 0, `t_dir` = from device, `byte_block` set,
/// `t_length` = 2 (the transfer length comes from the `SECTOR_COUNT` task-file
/// register).
const ATA_CDB_FLAGS: u8 = 0x0E;

const LOG_PAGES: [u8; 5] = [0x02, 0x03, 0x0D, 0x2F, 0x37];
const INQUIRY_LEN: usize = 96;
const VPD_LEN: usize = 255;
const LOG_LEN: usize = 252;

#[derive(Debug, Default)]
pub struct AtaPages {
    pub identify: Option<Vec<u8>>,
    pub smart: Option<Vec<u8>>,
    pub thresholds: Option<Vec<u8>>,
    pub warnings: Vec<Warning>,
}

pub fn read_ata_pages(file: &File) -> AtaPages {
    let mut pages = AtaPages::default();

    // IDENTIFY returns one 512-byte block, so SECTOR_COUNT must be 1 (the
    // transfer length lives there when t_length = 2).
    match ata_read(file, ATA_IDENTIFY, 0, 0, 0, 0, 1) {
        Ok(data) => pages.identify = Some(data),
        Err(error) => pages.warnings.push(Warning::warn(
            "linux_ata_identify",
            format!("ATA IDENTIFY failed: {error}"),
        )),
    }

    match smart_page(file, SMART_READ_DATA) {
        Ok(data) => pages.smart = Some(data),
        Err(error) => pages.warnings.push(Warning::warn(
            "linux_ata_smart",
            format!("SMART READ DATA failed: {error}"),
        )),
    }

    match smart_page(file, SMART_READ_THRESHOLDS) {
        Ok(data) => pages.thresholds = Some(data),
        Err(error) => pages.warnings.push(Warning::warn(
            "linux_ata_thresholds",
            format!("SMART READ THRESHOLDS failed: {error}"),
        )),
    }

    pages
}

pub fn read_scsi_pages(file: &File) -> ScsiRaw {
    let mut raw = ScsiRaw::default();

    match inquiry(file, 0, INQUIRY_LEN) {
        Ok(data) => raw.inquiry = Some(data),
        Err(error) => raw.warnings.push(Warning::warn(
            "linux_scsi_inquiry",
            format!("SCSI INQUIRY failed: {error}"),
        )),
    }

    match inquiry(file, 0x80, VPD_LEN) {
        Ok(data) => raw.vpd80 = Some(data),
        Err(error) => raw.warnings.push(Warning::warn(
            "linux_scsi_vpd80",
            format!("SCSI VPD 0x80 failed: {error}"),
        )),
    }

    match inquiry(file, 0x83, VPD_LEN) {
        Ok(data) => raw.vpd83 = Some(data),
        Err(error) => raw.warnings.push(Warning::warn(
            "linux_scsi_vpd83",
            format!("SCSI VPD 0x83 failed: {error}"),
        )),
    }

    for page in LOG_PAGES {
        match log_sense(file, page) {
            Ok(data) => raw.log_pages.push(ScsiRawPage { page, data }),
            Err(error) => raw.warnings.push(Warning::warn(
                format!("linux_scsi_log_{page:02x}"),
                format!("SCSI LOG SENSE page 0x{page:02X} failed: {error}"),
            )),
        }
    }

    raw
}

#[allow(clippy::too_many_arguments)]
fn ata_read(
    file: &File,
    command: u8,
    features: u8,
    lba_low: u8,
    lba_mid: u8,
    lba_high: u8,
    sector_count: u8,
) -> Result<Vec<u8>, String> {
    let mut data = vec![0u8; SECTOR];
    let cdb = ata_cdb16(command, features, sector_count, lba_low, lba_mid, lba_high);

    match send(file, &cdb, &mut data, SG_DXFER_FROM_DEV) {
        Ok(_) => Ok(data),
        Err(error16) => {
            let cdb = ata_cdb12(command, features, sector_count, lba_low, lba_mid, lba_high);
            send(file, &cdb, &mut data, SG_DXFER_FROM_DEV)
                .map(|_| data)
                .map_err(|error12| format!("ATA-16: {error16}; ATA-12: {error12}"))
        }
    }
}

/// A SMART data page (READ DATA `0xD0`, READ THRESHOLDS `0xD1`).
///
/// Many drives ship with SMART operations disabled and then abort READ DATA
/// with status 0x51 / error 0x04 until `SMART ENABLE OPERATIONS` (0xB0 / 0xD8)
/// has been issued. HDS and smartctl both enable it, so we retry once.
fn smart_page(file: &File, features: u8) -> Result<Vec<u8>, String> {
    let read = || {
        ata_read(
            file,
            ATA_SMART,
            features,
            0,
            SMART_CYL_LOW,
            SMART_CYL_HIGH,
            1,
        )
    };

    match read() {
        Ok(data) => Ok(data),
        Err(first) => match ata_enable_smart(file) {
            Ok(()) => read().map_err(|second| {
                format!("{first}; retried after SMART ENABLE, still failing: {second}")
            }),
            Err(enable) => Err(format!("{first}; SMART ENABLE failed: {enable}")),
        },
    }
}

/// `SMART ENABLE OPERATIONS`: a no-data `0xB0` command with feature `0xD8`.
fn ata_enable_smart(file: &File) -> Result<(), String> {
    let no_data = |cdb: &[u8]| {
        let mut empty: [u8; 0] = [];
        send(file, cdb, &mut empty, SG_DXFER_NONE).map(|_| ())
    };

    let mut cdb = ata_cdb16(ATA_SMART, SMART_ENABLE, 0, 0, SMART_CYL_LOW, SMART_CYL_HIGH);
    cdb[1] = ATA_PROTOCOL_NON_DATA << 1;
    cdb[2] = ATA_CDB_FLAGS_NO_DATA;

    match no_data(&cdb) {
        Ok(()) => Ok(()),
        Err(error16) => {
            let mut cdb = ata_cdb12(ATA_SMART, SMART_ENABLE, 0, 0, SMART_CYL_LOW, SMART_CYL_HIGH);
            cdb[1] = ATA_PROTOCOL_NON_DATA << 1;
            cdb[2] = ATA_CDB_FLAGS_NO_DATA;
            no_data(&cdb).map_err(|error12| format!("ATA-16: {error16}; ATA-12: {error12}"))
        }
    }
}

fn ata_cdb16(
    command: u8,
    features: u8,
    sector_count: u8,
    lba_low: u8,
    lba_mid: u8,
    lba_high: u8,
) -> [u8; 16] {
    let mut cdb = [0u8; 16];
    cdb[0] = 0x85;
    cdb[1] = ATA_PROTOCOL_PIO_DATA_IN << 1;
    cdb[2] = ATA_CDB_FLAGS;
    cdb[4] = features;
    cdb[6] = sector_count;
    cdb[8] = lba_low;
    cdb[10] = lba_mid;
    cdb[12] = lba_high;
    cdb[13] = 0xA0;
    cdb[14] = command;
    cdb
}

fn ata_cdb12(
    command: u8,
    features: u8,
    sector_count: u8,
    lba_low: u8,
    lba_mid: u8,
    lba_high: u8,
) -> [u8; 12] {
    let mut cdb = [0u8; 12];
    cdb[0] = 0xA1;
    cdb[1] = ATA_PROTOCOL_PIO_DATA_IN << 1;
    cdb[2] = ATA_CDB_FLAGS;
    cdb[3] = features;
    cdb[4] = sector_count;
    cdb[5] = lba_low;
    cdb[6] = lba_mid;
    cdb[7] = lba_high;
    cdb[8] = 0xA0;
    cdb[9] = command;
    cdb
}

fn inquiry(file: &File, page: u8, length: usize) -> Result<Vec<u8>, String> {
    let mut data = vec![0u8; length];
    let cdb = [
        0x12,
        u8::from(page != 0),
        page,
        u8::try_from(length >> 8).unwrap_or(0),
        u8::try_from(length & 0xFF).unwrap_or(0),
        0,
    ];
    send(file, &cdb, &mut data, SG_DXFER_FROM_DEV)?;
    Ok(data)
}

fn log_sense(file: &File, page: u8) -> Result<Vec<u8>, String> {
    let mut data = vec![0u8; LOG_LEN];
    let cdb = [
        0x4D,
        0,
        page & 0x3F,
        0,
        0,
        0,
        0,
        u8::try_from(LOG_LEN >> 8).unwrap_or(0),
        u8::try_from(LOG_LEN & 0xFF).unwrap_or(0),
        0,
    ];
    send(file, &cdb, &mut data, SG_DXFER_FROM_DEV)?;
    Ok(data)
}

fn send(file: &File, cdb: &[u8], data: &mut [u8], direction: libc::c_int) -> Result<usize, String> {
    let mut sense = [0u8; SENSE_LEN];
    // SAFETY: `SgIoHdr` is plain-old-data; zero is a valid base that we fill
    // in below.
    let mut header: SgIoHdr = unsafe { std::mem::zeroed() };

    header.interface_id = i32::from(b'S');
    header.dxfer_direction = direction;
    header.cmd_len = u8::try_from(cdb.len()).unwrap_or(0);
    header.mx_sb_len = u8::try_from(SENSE_LEN).unwrap_or(0);
    header.dxfer_len = u32::try_from(data.len()).unwrap_or(0);
    header.dxferp = data.as_mut_ptr().cast();
    header.cmdp = cdb.as_ptr().cast_mut();
    header.sbp = sense.as_mut_ptr();
    header.timeout = TIMEOUT_MS;

    // SAFETY: the header points at live buffers for the duration of the call.
    let result = unsafe { libc::ioctl(file.as_raw_fd(), SG_IO, &raw mut header) };
    if result < 0 {
        return Err(std::io::Error::last_os_error().to_string());
    }

    if header.status != 0 || header.host_status != 0 || header.driver_status != 0 {
        let written = usize::from(header.sb_len_wr).min(SENSE_LEN);
        return Err(format!(
            "status=0x{:02X} host=0x{:04X} driver=0x{:04X} sense={:02X?}",
            header.status,
            header.host_status,
            header.driver_status,
            &sense[..written]
        ));
    }

    let residual = usize::try_from(header.resid).unwrap_or(0);
    Ok(data.len().saturating_sub(residual))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn identify_cdb_is_pio_data_in() {
        let cdb = ata_cdb16(ATA_IDENTIFY, 0, 1, 0, 0, 0);
        assert_eq!(cdb[0], 0x85);
        assert_eq!(cdb[1], ATA_PROTOCOL_PIO_DATA_IN << 1);
        assert_eq!(cdb[2], 0x0E);
        assert_eq!(cdb[14], ATA_IDENTIFY);
        assert_eq!(cdb[13], 0xA0);
    }

    /// The exact bytes `smartctl -r ioctl,2` prints for IDENTIFY through SAT on
    /// Linux (`85 08 0e 00 00 00 01 00 00 00 00 00 00 00 ec 00`), except that we
    /// send the device register as `0xA0` (the ATA value, and what libata's own
    /// pass-through users send) where smartctl leaves it `0`. A drive that
    /// answers smartctl must answer this.
    #[test]
    fn identify_cdb_matches_smartctl_bytes() {
        let cdb = ata_cdb16(ATA_IDENTIFY, 0, 1, 0, 0, 0);
        assert_eq!(
            cdb,
            [
                0x85, 0x08, 0x0E, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA0,
                0xEC, 0x00
            ]
        );
    }

    /// The bytes `smartctl` sends for SMART READ DATA (kernel log:
    /// `85 08 0e 00 d0 00 01 00 00 00 4f 00 c2 00 b0 00`): the 0x4F/0xC2
    /// signature sits in `LBA_MID`/`LBA_HIGH`, not `LBA_LOW`/`LBA_MID`.
    #[test]
    fn smart_cdb_carries_signature() {
        let cdb = ata_cdb16(
            ATA_SMART,
            SMART_READ_DATA,
            1,
            0,
            SMART_CYL_LOW,
            SMART_CYL_HIGH,
        );
        assert_eq!(cdb[0], 0x85);
        assert_eq!(cdb[1], 0x08);
        assert_eq!(cdb[2], 0x0E);
        assert_eq!(cdb[4], SMART_READ_DATA);
        assert_eq!(cdb[6], 1);
        assert_eq!(cdb[8], 0);
        assert_eq!(cdb[10], SMART_CYL_LOW);
        assert_eq!(cdb[12], SMART_CYL_HIGH);
        assert_eq!(cdb[13], 0xA0);
        assert_eq!(cdb[14], ATA_SMART);
    }

    #[test]
    fn enable_smart_cdb_has_no_data_phase() {
        let mut cdb = ata_cdb16(ATA_SMART, SMART_ENABLE, 0, 0, SMART_CYL_LOW, SMART_CYL_HIGH);
        cdb[1] = ATA_PROTOCOL_NON_DATA << 1;
        cdb[2] = ATA_CDB_FLAGS_NO_DATA;
        assert_eq!(cdb[1], 0x06);
        assert_eq!(cdb[2], 0x0C);
        assert_eq!(cdb[4], SMART_ENABLE);
        assert_eq!(cdb[10], SMART_CYL_LOW);
        assert_eq!(cdb[12], SMART_CYL_HIGH);
        assert_eq!(cdb[14], ATA_SMART);
    }

    #[test]
    fn twelve_byte_fallback_matches_layout() {
        let cdb = ata_cdb12(
            ATA_SMART,
            SMART_READ_THRESHOLDS,
            1,
            0,
            SMART_CYL_LOW,
            SMART_CYL_HIGH,
        );
        assert_eq!(cdb[0], 0xA1);
        assert_eq!(cdb[1], 0x08);
        assert_eq!(cdb[2], 0x0E);
        assert_eq!(cdb[3], SMART_READ_THRESHOLDS);
        assert_eq!(cdb[4], 1);
        assert_eq!(cdb[5], 0);
        assert_eq!(cdb[6], SMART_CYL_LOW);
        assert_eq!(cdb[7], SMART_CYL_HIGH);
        assert_eq!(cdb[9], ATA_SMART);
    }
}
