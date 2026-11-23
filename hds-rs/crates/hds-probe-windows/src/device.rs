//! Thin RAII wrapper around a Windows device handle.

use std::ffi::OsStr;
use std::io;
use std::os::windows::ffi::OsStrExt;
use std::ptr;

use windows_sys::Win32::Foundation::{
    CloseHandle, GENERIC_READ, GENERIC_WRITE, HANDLE, INVALID_HANDLE_VALUE,
};
use windows_sys::Win32::Storage::FileSystem::{
    CreateFileW, FILE_READ_ATTRIBUTES, FILE_SHARE_READ, FILE_SHARE_WRITE, OPEN_EXISTING,
};
use windows_sys::Win32::System::IO::DeviceIoControl;

pub struct Device {
    handle: HANDLE,
}

impl std::fmt::Debug for Device {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.debug_struct("Device")
            .field("handle", &self.handle)
            .finish()
    }
}

impl Device {
    /// Open a device path such as `\\.\PhysicalDrive0`.
    ///
    /// `write_access` is required for ATA pass-through on most drivers; the
    /// caller retries with read-only access when it is denied.
    pub fn open(path: &str, write_access: bool) -> io::Result<Self> {
        Self::open_with_access(
            path,
            GENERIC_READ | if write_access { GENERIC_WRITE } else { 0 },
        )
    }

    /// Open with only `FILE_READ_ATTRIBUTES`, enough for identity queries on
    /// systems where read access to the raw disk is restricted.
    pub fn open_attributes(path: &str) -> io::Result<Self> {
        Self::open_with_access(path, FILE_READ_ATTRIBUTES)
    }

    fn open_with_access(path: &str, access: u32) -> io::Result<Self> {
        let wide: Vec<u16> = OsStr::new(path).encode_wide().chain(Some(0)).collect();

        // SAFETY: `wide` is NUL-terminated and outlives the call. A null
        // security descriptor and template handle are documented defaults.
        let handle = unsafe {
            CreateFileW(
                wide.as_ptr(),
                access,
                FILE_SHARE_READ | FILE_SHARE_WRITE,
                ptr::null(),
                OPEN_EXISTING,
                0,
                ptr::null_mut(),
            )
        };

        if handle == INVALID_HANDLE_VALUE {
            Err(io::Error::last_os_error())
        } else {
            Ok(Self { handle })
        }
    }

    pub fn ioctl(&self, code: u32, input: &[u8], output: &mut [u8]) -> io::Result<u32> {
        let mut returned = 0u32;
        // SAFETY: both buffers are valid for their stated lengths for the
        // duration of the call; `returned` points to a live local.
        let ok = unsafe {
            DeviceIoControl(
                self.handle,
                code,
                input.as_ptr().cast(),
                u32::try_from(input.len()).unwrap_or(u32::MAX),
                output.as_mut_ptr().cast(),
                u32::try_from(output.len()).unwrap_or(u32::MAX),
                &raw mut returned,
                ptr::null_mut(),
            )
        };

        if ok == 0 {
            Err(io::Error::last_os_error())
        } else {
            Ok(returned)
        }
    }

    /// Issue an IOCTL that uses one buffer for both input and output.
    pub fn ioctl_in_place(&self, code: u32, buffer: &mut [u8]) -> io::Result<u32> {
        let mut returned = 0u32;
        let length = u32::try_from(buffer.len()).unwrap_or(u32::MAX);
        // SAFETY: the buffer is valid for reads and writes for `length` bytes.
        let ok = unsafe {
            DeviceIoControl(
                self.handle,
                code,
                buffer.as_mut_ptr().cast(),
                length,
                buffer.as_mut_ptr().cast(),
                length,
                &raw mut returned,
                ptr::null_mut(),
            )
        };

        if ok == 0 {
            Err(io::Error::last_os_error())
        } else {
            Ok(returned)
        }
    }
}

impl Drop for Device {
    fn drop(&mut self) {
        // SAFETY: the handle was returned by CreateFileW and is closed once.
        unsafe {
            CloseHandle(self.handle);
        }
    }
}
