//! Drive enumeration through `SetupAPI` and `IOCTL_STORAGE_QUERY_PROPERTY`.

use std::collections::BTreeMap;
use std::io;
use std::mem::{size_of, zeroed};
use std::ptr;

use hds_core::{BusKind, DriveIdentity, HdsError, Result};
use windows_sys::Win32::Devices::DeviceAndDriverInstallation::{
    SetupDiDestroyDeviceInfoList, SetupDiEnumDeviceInterfaces, SetupDiGetClassDevsW,
    SetupDiGetDeviceInterfaceDetailW, DIGCF_DEVICEINTERFACE, DIGCF_PRESENT,
    SP_DEVICE_INTERFACE_DATA, SP_DEVICE_INTERFACE_DETAIL_DATA_W,
};
use windows_sys::Win32::Storage::FileSystem::{
    BusTypeAta, BusTypeAtapi, BusTypeMmc, BusTypeNvme, BusTypeRAID, BusTypeSas, BusTypeSata,
    BusTypeScsi, BusTypeSpaces, BusTypeUfs, BusTypeUsb, BusTypeVirtual,
};
use windows_sys::Win32::System::Ioctl::{
    PropertyStandardQuery, StorageDeviceProperty, GUID_DEVINTERFACE_DISK,
    IOCTL_DISK_GET_LENGTH_INFO, IOCTL_STORAGE_GET_DEVICE_NUMBER, IOCTL_STORAGE_QUERY_PROPERTY,
    STORAGE_DEVICE_DESCRIPTOR, STORAGE_DEVICE_NUMBER, STORAGE_PROPERTY_QUERY,
};

use crate::device::Device;

const MAX_DESCRIPTOR: usize = 1024;

pub fn enumerate() -> Result<Vec<DriveIdentity>> {
    let mut found: BTreeMap<u32, DriveIdentity> = BTreeMap::new();

    // SAFETY: the GUID is a constant; null enumerator/parent request the
    // default device information set for present disk interfaces.
    let info_set = unsafe {
        SetupDiGetClassDevsW(
            &GUID_DEVINTERFACE_DISK,
            ptr::null(),
            ptr::null_mut(),
            DIGCF_PRESENT | DIGCF_DEVICEINTERFACE,
        )
    };

    if info_set == -1isize {
        return Err(HdsError::Other(format!(
            "SetupDiGetClassDevs failed: {}",
            io::Error::last_os_error()
        )));
    }

    let mut index = 0u32;
    let mut saw_interface = false;
    loop {
        // SAFETY: `info_set` is valid; the struct is fully initialized.
        let mut interface: SP_DEVICE_INTERFACE_DATA = unsafe { zeroed() };
        interface.cbSize = size_of::<SP_DEVICE_INTERFACE_DATA>() as u32;

        // SAFETY: standard SetupAPI enumeration loop.
        let ok = unsafe {
            SetupDiEnumDeviceInterfaces(
                info_set,
                ptr::null(),
                &GUID_DEVINTERFACE_DISK,
                index,
                &raw mut interface,
            )
        };
        if ok == 0 {
            let error = io::Error::last_os_error();
            if std::env::var_os("HDS_DEBUG").is_some() {
                eprintln!("SetupDiEnumDeviceInterfaces[{index}] stopped: {error}");
            }
            break;
        }
        index += 1;
        saw_interface = true;

        let Some(path) = interface_path(info_set, &interface) else {
            if std::env::var_os("HDS_DEBUG").is_some() {
                eprintln!("interface {index} had no path");
            }
            continue;
        };
        if let Some(identity) = identity_from_path(&path) {
            found.entry(identity.index).or_insert(identity);
        } else if std::env::var_os("HDS_DEBUG").is_some() {
            eprintln!("interface {index} path {path:?} could not be identified");
        }
    }

    // SAFETY: `info_set` came from SetupDiGetClassDevsW and is no longer used.
    unsafe {
        SetupDiDestroyDeviceInfoList(info_set);
    }

    if found.is_empty() && saw_interface {
        return Err(HdsError::Other(
            "disk interfaces were found but none could be queried; run as administrator"
                .to_string(),
        ));
    }

    Ok(found.into_values().collect())
}

fn interface_path(
    info_set: isize,
    interface: &SP_DEVICE_INTERFACE_DATA,
) -> Option<std::ffi::OsString> {
    let mut required = 0u32;
    // SAFETY: first call asks only for the required buffer size.
    unsafe {
        SetupDiGetDeviceInterfaceDetailW(
            info_set,
            interface,
            ptr::null_mut(),
            0,
            &raw mut required,
            ptr::null_mut(),
        );
    }
    if required == 0 {
        return None;
    }

    let mut buffer = vec![0u8; required as usize];
    let detail = buffer
        .as_mut_ptr()
        .cast::<SP_DEVICE_INTERFACE_DETAIL_DATA_W>();
    // SAFETY: the buffer is at least `required` bytes, as reported above.
    unsafe {
        (*detail).cbSize = size_of::<SP_DEVICE_INTERFACE_DETAIL_DATA_W>() as u32;
        let ok = SetupDiGetDeviceInterfaceDetailW(
            info_set,
            interface,
            detail,
            required,
            ptr::null_mut(),
            ptr::null_mut(),
        );
        if ok == 0 {
            return None;
        }
        Some(wide_string(&buffer[4..]))
    }
}

fn wide_string(bytes: &[u8]) -> std::ffi::OsString {
    use std::os::windows::ffi::OsStringExt;
    let mut units = Vec::new();
    for chunk in bytes.chunks_exact(2) {
        let value = u16::from_le_bytes([chunk[0], chunk[1]]);
        if value == 0 {
            break;
        }
        units.push(value);
    }
    std::ffi::OsString::from_wide(&units)
}

fn identity_from_path(path: &std::ffi::OsStr) -> Option<DriveIdentity> {
    let debug = std::env::var_os("HDS_DEBUG").is_some();
    let device = match Device::open_attributes(&path.to_string_lossy()) {
        Ok(device) => device,
        Err(error) => {
            if debug {
                eprintln!("open {path:?} failed: {error}");
            }
            return None;
        }
    };

    let Some(number) = query_device_number(&device) else {
        if debug {
            eprintln!("device number query failed for {path:?}");
        }
        return None;
    };
    if number.PartitionNumber != 0 {
        return None;
    }

    let descriptor = query_descriptor(&device);
    let capacity = query_capacity(&device);

    let vendor = descriptor
        .as_ref()
        .and_then(|d| d.vendor.as_deref())
        .unwrap_or("");
    let product = descriptor
        .as_ref()
        .and_then(|d| d.product.as_deref())
        .unwrap_or("");
    let model = format!("{vendor} {product}").trim().to_string();
    let model = if model.is_empty() {
        format!("Disk {}", number.DeviceNumber)
    } else {
        model
    };

    let bus = descriptor
        .as_ref()
        .map_or(BusKind::Unknown, |d| map_bus(d.bus_type));
    let serial = descriptor.as_ref().and_then(|d| d.serial.clone());
    let firmware = descriptor.as_ref().and_then(|d| d.revision.clone());

    let mut identity = DriveIdentity {
        index: number.DeviceNumber,
        os_path: format!("\\\\.\\PhysicalDrive{}", number.DeviceNumber),
        bus,
        model,
        serial,
        firmware,
        capacity_bytes: capacity,
        is_removable: descriptor.as_ref().map(|d| d.removable),
        ..DriveIdentity::default()
    };
    identity.is_ssd = match bus {
        BusKind::Nvme => Some(true),
        _ => None,
    };
    identity.stable_id = hds_core::id::stable_drive_id(
        &identity.model,
        identity.serial.as_deref(),
        identity.wwn.as_deref(),
        identity.capacity_bytes,
    );
    Some(identity)
}

fn query_device_number(device: &Device) -> Option<STORAGE_DEVICE_NUMBER> {
    let mut output = [0u8; size_of::<STORAGE_DEVICE_NUMBER>()];
    let returned = device
        .ioctl(IOCTL_STORAGE_GET_DEVICE_NUMBER, &[], &mut output)
        .ok()?;
    if (returned as usize) < size_of::<STORAGE_DEVICE_NUMBER>() {
        return None;
    }
    // SAFETY: the output buffer is exactly the struct size and aligned to 4.
    Some(unsafe { ptr::read_unaligned(output.as_ptr().cast::<STORAGE_DEVICE_NUMBER>()) })
}

#[derive(Debug, Default)]
struct Descriptor {
    vendor: Option<String>,
    product: Option<String>,
    revision: Option<String>,
    serial: Option<String>,
    bus_type: i32,
    removable: bool,
}

fn query_descriptor(device: &Device) -> Option<Descriptor> {
    let mut query: STORAGE_PROPERTY_QUERY = unsafe { zeroed() };
    query.PropertyId = StorageDeviceProperty;
    query.QueryType = PropertyStandardQuery;

    // SAFETY: the query is a plain-old-data struct; treat it as bytes.
    let input = unsafe {
        std::slice::from_raw_parts(
            (&raw const query).cast::<u8>(),
            size_of::<STORAGE_PROPERTY_QUERY>(),
        )
    };
    let mut output = vec![0u8; MAX_DESCRIPTOR];
    let returned = device
        .ioctl(IOCTL_STORAGE_QUERY_PROPERTY, input, &mut output)
        .ok()?;
    if (returned as usize) < size_of::<STORAGE_DEVICE_DESCRIPTOR>() {
        return None;
    }

    // SAFETY: the buffer starts with a STORAGE_DEVICE_DESCRIPTOR.
    let header =
        unsafe { ptr::read_unaligned(output.as_ptr().cast::<STORAGE_DEVICE_DESCRIPTOR>()) };
    let size = (header.Size as usize).min(output.len());

    Some(Descriptor {
        vendor: read_string(&output[..size], header.VendorIdOffset),
        product: read_string(&output[..size], header.ProductIdOffset),
        revision: read_string(&output[..size], header.ProductRevisionOffset),
        serial: read_string(&output[..size], header.SerialNumberOffset),
        bus_type: header.BusType,
        removable: header.RemovableMedia,
    })
}

fn read_string(buffer: &[u8], offset: u32) -> Option<String> {
    if offset == 0 {
        return None;
    }
    let start = offset as usize;
    if start >= buffer.len() {
        return None;
    }
    let end = buffer[start..]
        .iter()
        .position(|byte| *byte == 0)
        .map_or(buffer.len(), |position| start + position);
    let text = String::from_utf8_lossy(&buffer[start..end])
        .trim()
        .to_string();
    if text.is_empty() {
        None
    } else {
        Some(text)
    }
}

fn query_capacity(device: &Device) -> u64 {
    let mut output = [0u8; size_of::<i64>()];
    let Ok(returned) = device.ioctl(IOCTL_DISK_GET_LENGTH_INFO, &[], &mut output) else {
        return 0;
    };
    if (returned as usize) < size_of::<i64>() {
        return 0;
    }
    let length = i64::from_le_bytes(output);
    u64::try_from(length).unwrap_or(0)
}

#[allow(non_upper_case_globals)]
fn map_bus(bus_type: i32) -> BusKind {
    match bus_type {
        BusTypeScsi | BusTypeRAID => BusKind::Scsi,
        BusTypeAtapi | BusTypeAta => BusKind::Ata,
        BusTypeSas => BusKind::Sas,
        BusTypeSata => BusKind::Sata,
        BusTypeUsb => BusKind::Usb,
        BusTypeMmc | BusTypeUfs => BusKind::Mmc,
        BusTypeVirtual | BusTypeSpaces => BusKind::Virtual,
        BusTypeNvme => BusKind::Nvme,
        _ => BusKind::Unknown,
    }
}
