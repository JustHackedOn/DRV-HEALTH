//! `NVMe` Identify and SMART/Health log retrieval.

use std::io;
use std::mem::size_of;
use std::ptr;

use hds_core::Warning;
use windows_sys::Win32::System::Ioctl::{
    NVMeDataTypeIdentify, NVMeDataTypeLogPage, PropertyStandardQuery, ProtocolTypeNvme,
    StorageAdapterProtocolSpecificProperty, StorageDeviceProtocolSpecificProperty,
    IOCTL_STORAGE_QUERY_PROPERTY, STORAGE_PROTOCOL_SPECIFIC_DATA,
};

use crate::device::Device;

/// `FIELD_OFFSET(STORAGE_PROPERTY_QUERY, AdditionalParameters)`.
const QUERY_OFFSET: usize = 8;
const SPECIFIC_LEN: usize = size_of::<STORAGE_PROTOCOL_SPECIFIC_DATA>();
const IDENTIFY_LEN: usize = 4096;
const SMART_LEN: usize = 512;

#[derive(Debug, Default)]
pub struct NvmePages {
    pub identify: Option<Vec<u8>>,
    pub smart: Option<Vec<u8>>,
    pub warnings: Vec<Warning>,
}

pub fn read_pages(device: &Device) -> NvmePages {
    let mut pages = NvmePages::default();

    match query(
        device,
        StorageAdapterProtocolSpecificProperty,
        NVMeDataTypeIdentify,
        1,
        0,
        IDENTIFY_LEN,
    )
    .or_else(|_| {
        query(
            device,
            StorageDeviceProtocolSpecificProperty,
            NVMeDataTypeIdentify,
            1,
            0,
            IDENTIFY_LEN,
        )
    }) {
        Ok(data) => pages.identify = Some(data),
        Err(error) => pages.warnings.push(Warning::warn(
            "windows_nvme_identify",
            format!("NVMe Identify failed: {error}"),
        )),
    }

    match query(
        device,
        StorageAdapterProtocolSpecificProperty,
        NVMeDataTypeLogPage,
        0x02,
        0,
        SMART_LEN,
    )
    .or_else(|_| {
        query(
            device,
            StorageDeviceProtocolSpecificProperty,
            NVMeDataTypeLogPage,
            0x02,
            0,
            SMART_LEN,
        )
    }) {
        Ok(data) => pages.smart = Some(data),
        Err(error) => pages.warnings.push(Warning::warn(
            "windows_nvme_smart",
            format!("NVMe SMART/Health log failed: {error}"),
        )),
    }

    pages
}

fn query(
    device: &Device,
    property_id: i32,
    data_type: i32,
    request_value: u32,
    request_sub_value: u32,
    length: usize,
) -> io::Result<Vec<u8>> {
    let total = QUERY_OFFSET + SPECIFIC_LEN + length;
    let mut storage = vec![0u64; total.div_ceil(8)];

    // SAFETY: the allocation is large enough for the query, the protocol
    // descriptor and the requested payload.
    let bytes = unsafe { std::slice::from_raw_parts_mut(storage.as_mut_ptr().cast::<u8>(), total) };

    // STORAGE_PROPERTY_QUERY: PropertyId at 0, QueryType at 4.
    bytes[0..4].copy_from_slice(&property_id.to_le_bytes());
    bytes[4..8].copy_from_slice(&PropertyStandardQuery.to_le_bytes());

    let specific = STORAGE_PROTOCOL_SPECIFIC_DATA {
        ProtocolType: ProtocolTypeNvme,
        DataType: u32::try_from(data_type).unwrap_or(0),
        ProtocolDataRequestValue: request_value,
        ProtocolDataRequestSubValue: request_sub_value,
        ProtocolDataOffset: SPECIFIC_LEN as u32,
        ProtocolDataLength: length as u32,
        FixedProtocolReturnData: 0,
        ProtocolDataRequestSubValue2: 0,
        ProtocolDataRequestSubValue3: 0,
        ProtocolDataRequestSubValue4: 0,
    };
    // SAFETY: the local is a plain-old-data struct; copy its bytes into the
    // query buffer at the documented `AdditionalParameters` offset.
    let specific_bytes =
        unsafe { std::slice::from_raw_parts((&raw const specific).cast::<u8>(), SPECIFIC_LEN) };
    bytes[QUERY_OFFSET..QUERY_OFFSET + SPECIFIC_LEN].copy_from_slice(specific_bytes);

    let returned = device.ioctl_in_place(IOCTL_STORAGE_QUERY_PROPERTY, bytes)? as usize;
    if returned < QUERY_OFFSET + SPECIFIC_LEN {
        return Err(io::Error::other("short NVMe protocol descriptor"));
    }

    // SAFETY: the descriptor was written by the driver into the same buffer.
    let descriptor = unsafe {
        ptr::read_unaligned(
            bytes
                .as_ptr()
                .add(QUERY_OFFSET)
                .cast::<STORAGE_PROTOCOL_SPECIFIC_DATA>(),
        )
    };
    let offset = if descriptor.ProtocolDataOffset == 0 {
        SPECIFIC_LEN
    } else {
        descriptor.ProtocolDataOffset as usize
    };
    let available = descriptor.ProtocolDataLength as usize;
    let start = QUERY_OFFSET + offset;
    let end = start.saturating_add(available).min(returned).min(total);
    if start >= end {
        return Err(io::Error::other("NVMe protocol query returned no payload"));
    }

    Ok(bytes[start..end].to_vec())
}
