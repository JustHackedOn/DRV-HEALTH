//! Diagnostic matrix: which Windows ioctl variant actually returns SMART pages?
//!
//! Run elevated:
//!   `cargo run -p hds-probe-windows --example smart_matrix`
//!
//! Every variant is tried on the same handle so differences come from the
//! request, not from access rights. Output is plain text: `OK` plus the byte sum
//! of the returned page, or the ATA status/error (or Win32 error).

// The example is a Windows ioctl matrix and must not break the Linux/macOS
// `--all-targets` build, so every item is gated and other hosts get a stub.
#[cfg(windows)]
use std::ffi::OsStr;
#[cfg(windows)]
use std::os::windows::ffi::OsStrExt;
#[cfg(windows)]
use std::ptr;

#[cfg(windows)]
use windows_sys::Win32::Foundation::{CloseHandle, GENERIC_READ, GENERIC_WRITE, HANDLE};
#[cfg(windows)]
use windows_sys::Win32::Storage::FileSystem::{
    CreateFileW, FILE_SHARE_READ, FILE_SHARE_WRITE, OPEN_EXISTING,
};
#[cfg(windows)]
use windows_sys::Win32::Storage::IscsiDisc::{
    ATA_FLAGS_DATA_IN, ATA_FLAGS_DRDY_REQUIRED, ATA_PASS_THROUGH_EX, IOCTL_ATA_PASS_THROUGH,
    IOCTL_ATA_PASS_THROUGH_DIRECT,
};
#[cfg(windows)]
use windows_sys::Win32::System::IO::DeviceIoControl;

#[cfg(windows)]
const SECTOR: usize = 512;
#[cfg(windows)]
const SMART_RCV_DRIVE_DATA: u32 = 0x0007_C088;
#[cfg(windows)]
const SMART_SEND_DRIVE_COMMAND: u32 = 0x0007_C084;

#[cfg(not(windows))]
fn main() {
    println!("smart_matrix is a Windows-only diagnostic; nothing to do on this host.");
}

#[cfg(windows)]
fn open(path: &str) -> HANDLE {
    let wide: Vec<u16> = OsStr::new(path).encode_wide().chain(Some(0)).collect();
    let handle = unsafe {
        CreateFileW(
            wide.as_ptr(),
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            ptr::null(),
            OPEN_EXISTING,
            0,
            ptr::null_mut(),
        )
    };
    assert!(
        handle != windows_sys::Win32::Foundation::INVALID_HANDLE_VALUE,
        "open {path}: {:?}",
        std::io::Error::last_os_error()
    );
    handle
}

#[cfg(windows)]
/// Order: features, count, LBA low, LBA mid, LBA high, device, command, reserved.
fn task_file(
    command: u8,
    features: u8,
    count: u8,
    lba_low: u8,
    lba_mid: u8,
    lba_high: u8,
) -> [u8; 8] {
    [
        features, count, lba_low, lba_mid, lba_high, 0xA0, command, 0,
    ]
}

/// ATA pass-through in place (header + 512-byte payload in one buffer).
#[cfg(windows)]
fn pass_through(handle: HANDLE, code: u32, tf: [u8; 8], drdy: bool) -> Result<u64, String> {
    let header_len = std::mem::size_of::<ATA_PASS_THROUGH_EX>();
    let total = header_len + SECTOR;
    let mut storage = vec![0u64; total.div_ceil(8)];
    let header = storage.as_mut_ptr().cast::<ATA_PASS_THROUGH_EX>();
    unsafe {
        (*header).Length = u16::try_from(header_len).unwrap();
        (*header).AtaFlags =
            (ATA_FLAGS_DATA_IN | if drdy { ATA_FLAGS_DRDY_REQUIRED } else { 0 }) as u16;
        (*header).DataTransferLength = SECTOR as u32;
        (*header).TimeOutValue = 15;
        (*header).DataBufferOffset = header_len;
        (*header).CurrentTaskFile = tf;
    }
    let mut returned = 0u32;
    let bytes = unsafe { std::slice::from_raw_parts_mut(storage.as_mut_ptr().cast::<u8>(), total) };
    let ok = unsafe {
        DeviceIoControl(
            handle,
            code,
            bytes.as_mut_ptr().cast(),
            u32::try_from(total).unwrap(),
            bytes.as_mut_ptr().cast(),
            u32::try_from(total).unwrap(),
            &raw mut returned,
            ptr::null_mut(),
        )
    };
    if ok == 0 {
        return Err(format!("win32 {:?}", std::io::Error::last_os_error()));
    }
    let status = unsafe { (*header).CurrentTaskFile[6] };
    let error = unsafe { (*header).CurrentTaskFile[0] };
    if status & 0x01 != 0 {
        return Err(format!("ATA status 0x{status:02X} error 0x{error:02X}"));
    }
    let sum = bytes[header_len..].iter().map(|b| u64::from(*b)).sum();
    Ok(sum)
}

/// ATA pass-through direct: header only, payload in its own buffer.
#[cfg(windows)]
fn pass_through_direct(handle: HANDLE, tf: [u8; 8]) -> Result<u64, String> {
    let header_len = std::mem::size_of::<ATA_PASS_THROUGH_EX>();
    let mut header = vec![0u64; header_len.div_ceil(8)];
    let data = vec![0u64; SECTOR.div_ceil(8)];
    let head = header.as_mut_ptr().cast::<ATA_PASS_THROUGH_EX>();
    unsafe {
        (*head).Length = u16::try_from(header_len).unwrap();
        (*head).AtaFlags = (ATA_FLAGS_DATA_IN | ATA_FLAGS_DRDY_REQUIRED) as u16;
        (*head).DataTransferLength = SECTOR as u32;
        (*head).TimeOutValue = 15;
        (*head).DataBufferOffset = data.as_ptr() as usize;
        (*head).CurrentTaskFile = tf;
    }
    let mut returned = 0u32;
    let ok = unsafe {
        DeviceIoControl(
            handle,
            IOCTL_ATA_PASS_THROUGH_DIRECT,
            head.cast(),
            u32::try_from(header_len).unwrap(),
            head.cast(),
            u32::try_from(header_len).unwrap(),
            &raw mut returned,
            ptr::null_mut(),
        )
    };
    if ok == 0 {
        return Err(format!("win32 {:?}", std::io::Error::last_os_error()));
    }
    let status = unsafe { (*head).CurrentTaskFile[6] };
    let error = unsafe { (*head).CurrentTaskFile[0] };
    if status & 0x01 != 0 {
        return Err(format!("ATA status 0x{status:02X} error 0x{error:02X}"));
    }
    let bytes = unsafe { std::slice::from_raw_parts(data.as_ptr().cast::<u8>(), SECTOR) };
    Ok(bytes.iter().map(|b| u64::from(*b)).sum())
}

/// Legacy `SMART_SEND_DRIVE_COMMAND` / `SMART_RCV_DRIVE_DATA`.
#[cfg(windows)]
fn legacy(handle: HANDLE, drive: u8, feature: u8, send: bool) -> Result<u64, String> {
    let mut input = vec![0u8; 32 + SECTOR];
    input[0..4].copy_from_slice(&(SECTOR as u32).to_le_bytes());
    input[4] = feature;
    input[5] = 1;
    // SMART signature: cylinder low 0x4F, cylinder high 0xC2.
    input[6] = 1;
    input[7] = 0x4F;
    input[8] = 0xC2;
    input[9] = 0xA0;
    input[10] = 0xB0;
    input[12] = drive;
    let mut output = vec![0u8; 16 + SECTOR];
    let mut returned = 0u32;
    let code = if send {
        SMART_SEND_DRIVE_COMMAND
    } else {
        SMART_RCV_DRIVE_DATA
    };
    let ok = unsafe {
        DeviceIoControl(
            handle,
            code,
            input.as_ptr().cast(),
            u32::try_from(input.len()).unwrap(),
            output.as_mut_ptr().cast(),
            u32::try_from(output.len()).unwrap(),
            &raw mut returned,
            ptr::null_mut(),
        )
    };
    if ok == 0 {
        return Err(format!("win32 {:?}", std::io::Error::last_os_error()));
    }
    let driver_error = output[4];
    let ide_status = output[5];
    if driver_error != 0 {
        return Err(format!(
            "driver error {driver_error}, IDE status 0x{ide_status:02X}"
        ));
    }
    Ok(output[16..].iter().map(|b| u64::from(*b)).sum())
}

#[cfg(windows)]
fn main() {
    for (index, path) in [
        (0u8, "\\\\.\\PhysicalDrive0"),
        (1, "\\\\.\\PhysicalDrive1"),
        (2, "\\\\.\\PhysicalDrive2"),
    ] {
        println!("--- drive {index} ({path}) ---");
        let handle = open(path);

        let identify = task_file(0xEC, 0, 0, 0, 0, 0);
        println!(
            "identify pass-through      : {:?}",
            pass_through(handle, IOCTL_ATA_PASS_THROUGH, identify, true)
        );

        let smart = task_file(0xB0, 0xD0, 1, 0x01, 0x4F, 0xC2);
        println!(
            "smart  pass-through drdy   : {:?}",
            pass_through(handle, IOCTL_ATA_PASS_THROUGH, smart, true)
        );
        println!(
            "smart  pass-through nodrdy : {:?}",
            pass_through(handle, IOCTL_ATA_PASS_THROUGH, smart, false)
        );
        println!(
            "smart  pass-through direct : {:?}",
            pass_through_direct(handle, smart)
        );
        println!(
            "smart  legacy drv={index}      : {:?}",
            legacy(handle, index, 0xD0, false)
        );

        // Enable SMART, then retry: some BIOSes leave it disabled.
        println!(
            "smart  enable send         : {:?}",
            legacy(handle, index, 0xD8, true)
        );
        println!(
            "smart  pass-through retry  : {:?}",
            pass_through(handle, IOCTL_ATA_PASS_THROUGH, smart, true)
        );

        unsafe { CloseHandle(handle) };
    }
}
