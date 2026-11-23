//! `NVMe` Identify and SMART/Health log retrieval through the admin ioctl.

use std::fs::File;
use std::os::unix::io::AsRawFd;

use hds_core::Warning;

/// `_IOWR('N', 0x41, struct nvme_admin_cmd)`.
const NVME_IOCTL_ADMIN_CMD: libc::c_ulong = 0xC048_4E41;
const IDENTIFY_LEN: usize = 4096;
const SMART_LEN: usize = 512;
const TIMEOUT_MS: u32 = 10_000;

#[repr(C)]
#[derive(Debug, Default)]
#[allow(dead_code)] // Fields are read by the kernel through the ioctl.
struct NvmeAdminCmd {
    opcode: u8,
    flags: u8,
    rsvd1: u16,
    nsid: u32,
    cdw2: u32,
    cdw3: u32,
    metadata: u64,
    addr: u64,
    metadata_len: u32,
    data_len: u32,
    cdw10: u32,
    cdw11: u32,
    cdw12: u32,
    cdw13: u32,
    cdw14: u32,
    cdw15: u32,
    timeout_ms: u32,
    result: u32,
}

#[derive(Debug, Default)]
pub struct NvmePages {
    pub identify: Option<Vec<u8>>,
    pub smart: Option<Vec<u8>>,
    pub warnings: Vec<Warning>,
}

pub fn read_pages(file: &File) -> NvmePages {
    let mut pages = NvmePages::default();

    let mut identify = vec![0u8; IDENTIFY_LEN];
    match admin(file, 0x06, 0, 1, &mut identify) {
        Ok(()) => pages.identify = Some(identify),
        Err(error) => pages.warnings.push(Warning::warn(
            "linux_nvme_identify",
            format!("NVMe Identify failed: {error}"),
        )),
    }

    let mut smart = vec![0u8; SMART_LEN];
    // Get Log Page, log id 0x02, NUMD = (512 / 4) - 1 = 127.
    let cdw10 = 0x02 | (127 << 16);
    match admin(file, 0x02, u32::MAX, cdw10, &mut smart) {
        Ok(()) => pages.smart = Some(smart),
        Err(error) => pages.warnings.push(Warning::warn(
            "linux_nvme_smart",
            format!("NVMe SMART/Health log failed: {error}"),
        )),
    }

    pages
}

fn admin(file: &File, opcode: u8, nsid: u32, cdw10: u32, data: &mut [u8]) -> Result<(), String> {
    let mut command = NvmeAdminCmd {
        opcode,
        nsid,
        addr: data.as_mut_ptr() as u64,
        data_len: u32::try_from(data.len()).unwrap_or(0),
        cdw10,
        timeout_ms: TIMEOUT_MS,
        ..NvmeAdminCmd::default()
    };

    // SAFETY: the command describes a live buffer and the ioctl only writes
    // through it for `data_len` bytes.
    let result = unsafe { libc::ioctl(file.as_raw_fd(), NVME_IOCTL_ADMIN_CMD, &raw mut command) };
    if result < 0 {
        return Err(std::io::Error::last_os_error().to_string());
    }
    Ok(())
}
