//! `diskutil` enumeration.
//!
//! `diskutil list -plist` names the whole disks; `diskutil info -plist` gives
//! the bus, size and media flags for each one. Both are stable, documented
//! interfaces present on every supported macOS version.

use std::io::Cursor;
use std::process::Command;

use hds_core::BusKind;
use plist::Value;

#[derive(Debug, Clone)]
pub struct DiskInfo {
    pub device_node: String,
    pub model: String,
    pub size_bytes: u64,
    pub block_size: Option<u32>,
    pub solid_state: Option<bool>,
    pub removable: bool,
    pub bus: BusKind,
    pub virtual_device: bool,
}

pub fn whole_disks() -> Result<Vec<String>, String> {
    let output = run(&["list", "-plist"])?;
    let value = Value::from_reader(Cursor::new(output))
        .map_err(|error| format!("diskutil plist: {error}"))?;
    let dictionary = value
        .as_dictionary()
        .ok_or_else(|| "diskutil list returned no dictionary".to_string())?;

    let Some(disks) = dictionary.get("WholeDisks").and_then(Value::as_array) else {
        return Ok(Vec::new());
    };

    Ok(disks
        .iter()
        .filter_map(Value::as_string)
        .map(str::to_string)
        .collect())
}

pub fn info(identifier: &str) -> Result<DiskInfo, String> {
    let output = run(&["info", "-plist", identifier])?;
    let value = Value::from_reader(Cursor::new(output))
        .map_err(|error| format!("diskutil plist: {error}"))?;
    let dictionary = value
        .as_dictionary()
        .ok_or_else(|| "diskutil info returned no dictionary".to_string())?;

    let device_node =
        string(dictionary, "DeviceNode").unwrap_or_else(|| format!("/dev/{identifier}"));
    let model = string(dictionary, "MediaName")
        .or_else(|| string(dictionary, "IORegistryEntryName"))
        .unwrap_or_else(|| identifier.to_string());
    let bus = map_bus(string(dictionary, "BusProtocol").as_deref().unwrap_or(""));

    Ok(DiskInfo {
        device_node,
        model,
        size_bytes: unsigned(dictionary, "TotalSize").unwrap_or(0),
        block_size: unsigned(dictionary, "DeviceBlockSize")
            .and_then(|value| u32::try_from(value).ok()),
        solid_state: dictionary.get("SolidState").and_then(Value::as_boolean),
        removable: dictionary
            .get("RemovableMedia")
            .and_then(Value::as_boolean)
            .unwrap_or(false),
        bus,
        virtual_device: string(dictionary, "VirtualOrPhysical")
            .is_some_and(|value| value.eq_ignore_ascii_case("virtual")),
    })
}

pub fn map_bus(protocol: &str) -> BusKind {
    let protocol = protocol.to_ascii_lowercase();
    if protocol.contains("nvme")
        || protocol.contains("pci-express")
        || protocol.contains("apple fabric")
        || protocol.contains("apple ans")
    {
        BusKind::Nvme
    } else if protocol.contains("sata") {
        BusKind::Sata
    } else if protocol.contains("ata") {
        BusKind::Ata
    } else if protocol.contains("usb") {
        BusKind::Usb
    } else if protocol.contains("sas") {
        BusKind::Sas
    } else if protocol.contains("scsi") {
        BusKind::Scsi
    } else {
        BusKind::Unknown
    }
}

fn run(arguments: &[&str]) -> Result<Vec<u8>, String> {
    let output = Command::new("diskutil")
        .args(arguments)
        .output()
        .map_err(|error| format!("could not run diskutil: {error}"))?;
    if !output.status.success() {
        return Err(format!(
            "diskutil {} failed: {}",
            arguments.join(" "),
            String::from_utf8_lossy(&output.stderr).trim()
        ));
    }
    Ok(output.stdout)
}

fn string(dictionary: &plist::Dictionary, key: &str) -> Option<String> {
    dictionary
        .get(key)
        .and_then(Value::as_string)
        .map(str::to_string)
}

fn unsigned(dictionary: &plist::Dictionary, key: &str) -> Option<u64> {
    dictionary.get(key).and_then(Value::as_unsigned_integer)
}
