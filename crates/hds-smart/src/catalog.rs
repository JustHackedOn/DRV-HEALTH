//! Data-driven SMART attribute catalog.
//!
//! Names are our own plain-English labels. They are intentionally not copied
//! from any proprietary language file. Unknown/vendor ids get a stable fallback.

use hds_core::AttributeClass;

#[derive(Debug, Clone, Copy)]
pub struct AttributeInfo {
    pub id: u8,
    pub name: &'static str,
    pub class: AttributeClass,
    pub description: &'static str,
    pub threshold_expected: bool,
}

macro_rules! attr {
    ($id:expr, $name:expr, $class:expr, $desc:expr, $thr:expr) => {
        AttributeInfo {
            id: $id,
            name: $name,
            class: $class,
            description: $desc,
            threshold_expected: $thr,
        }
    };
}

pub static ATTRIBUTES: &[AttributeInfo] = &[
    attr!(
        1,
        "Raw Read Error Rate",
        AttributeClass::Performance,
        "Uncorrected read errors reported by the drive.",
        true
    ),
    attr!(
        2,
        "Throughput Performance",
        AttributeClass::Performance,
        "Relative throughput of the drive.",
        true
    ),
    attr!(
        3,
        "Spin-Up Time",
        AttributeClass::Performance,
        "Average time needed to spin up the platters.",
        true
    ),
    attr!(
        4,
        "Start/Stop Count",
        AttributeClass::Informational,
        "Number of spindle start/stop cycles.",
        false
    ),
    attr!(
        5,
        "Reallocated Sector Count",
        AttributeClass::Defect,
        "Sectors remapped to the spare area.",
        true
    ),
    attr!(
        6,
        "Read Channel Margin",
        AttributeClass::Vendor,
        "Vendor-specific read channel margin.",
        false
    ),
    attr!(
        7,
        "Seek Error Rate",
        AttributeClass::Performance,
        "Rate of seek positioning errors.",
        true
    ),
    attr!(
        8,
        "Seek Time Performance",
        AttributeClass::Performance,
        "Average seek performance relative to nominal.",
        true
    ),
    attr!(
        9,
        "Power-On Hours",
        AttributeClass::Life,
        "Total hours the drive has been powered on.",
        false
    ),
    attr!(
        10,
        "Spin Retry Count",
        AttributeClass::Performance,
        "Retries needed to reach full spin speed.",
        true
    ),
    attr!(
        11,
        "Recalibration Retries",
        AttributeClass::Performance,
        "Drive recalibration retries.",
        true
    ),
    attr!(
        12,
        "Power Cycle Count",
        AttributeClass::Informational,
        "Number of full power cycles.",
        false
    ),
    attr!(
        13,
        "Soft Read Error Rate",
        AttributeClass::Defect,
        "Read errors recovered by retry or ECC.",
        true
    ),
    attr!(
        22,
        "Helium Level",
        AttributeClass::Vendor,
        "Helium fill level (helium-filled drives).",
        false
    ),
    attr!(
        23,
        "Helium Level",
        AttributeClass::Vendor,
        "Helium fill level (helium-filled drives).",
        false
    ),
    attr!(
        24,
        "Helium Temperature",
        AttributeClass::Vendor,
        "Helium temperature sensor.",
        false
    ),
    attr!(
        160,
        "Uncorrectable Error Count",
        AttributeClass::Defect,
        "Uncorrectable errors seen by the drive.",
        true
    ),
    attr!(
        161,
        "Valid Spare Blocks",
        AttributeClass::Life,
        "Remaining valid spare blocks.",
        false
    ),
    attr!(
        162,
        "Data Address Mark Errors",
        AttributeClass::Defect,
        "Data address mark errors.",
        true
    ),
    attr!(
        163,
        "Number of ECC Errors",
        AttributeClass::Defect,
        "ECC errors reported by the controller.",
        true
    ),
    attr!(
        164,
        "Total ECC Errors",
        AttributeClass::Defect,
        "Total ECC errors.",
        true
    ),
    attr!(
        165,
        "Maximum ECC Error Count",
        AttributeClass::Defect,
        "Maximum ECC error count.",
        true
    ),
    attr!(
        166,
        "Minimum ECC Error Count",
        AttributeClass::Defect,
        "Minimum ECC error count.",
        true
    ),
    attr!(
        167,
        "Average ECC Error Count",
        AttributeClass::Defect,
        "Average ECC error count.",
        true
    ),
    attr!(
        168,
        "Available Reserved Space",
        AttributeClass::Life,
        "Reserved space still available.",
        true
    ),
    attr!(
        169,
        "Remaining Lifetime Percentage",
        AttributeClass::Life,
        "Vendor remaining-life estimate.",
        true
    ),
    attr!(
        170,
        "Reserved Block Count",
        AttributeClass::Life,
        "Reserved block count.",
        false
    ),
    attr!(
        171,
        "Program Fail Count",
        AttributeClass::Defect,
        "Flash program failures.",
        true
    ),
    attr!(
        172,
        "Erase Fail Count",
        AttributeClass::Defect,
        "Flash erase failures.",
        true
    ),
    attr!(
        173,
        "SSD Wear Leveling Count",
        AttributeClass::Life,
        "Wear-leveling cycles on flash media.",
        true
    ),
    attr!(
        174,
        "Unexpected Power Loss Count",
        AttributeClass::Life,
        "Unexpected power-loss events.",
        false
    ),
    attr!(
        175,
        "Program Fail Count",
        AttributeClass::Defect,
        "Flash program failures.",
        true
    ),
    attr!(
        176,
        "Erase Fail Count",
        AttributeClass::Defect,
        "Flash erase failures.",
        true
    ),
    attr!(
        177,
        "Wear Leveling Count",
        AttributeClass::Life,
        "Wear-leveling count.",
        true
    ),
    attr!(
        178,
        "Used Reserved Block Count",
        AttributeClass::Life,
        "Used reserved blocks.",
        true
    ),
    attr!(
        179,
        "Used Reserved Block Count Total",
        AttributeClass::Life,
        "Total used reserved blocks.",
        true
    ),
    attr!(
        180,
        "Unused Reserved Block Count Total",
        AttributeClass::Life,
        "Total unused reserved blocks.",
        true
    ),
    attr!(
        181,
        "Program Fail Count",
        AttributeClass::Defect,
        "Flash program failures.",
        true
    ),
    attr!(
        182,
        "Erase Fail Count",
        AttributeClass::Defect,
        "Flash erase failures.",
        true
    ),
    attr!(
        183,
        "Runtime Bad Block",
        AttributeClass::Defect,
        "Bad blocks found during runtime.",
        true
    ),
    attr!(
        184,
        "End-to-End Error",
        AttributeClass::Defect,
        "End-to-end data-path errors.",
        true
    ),
    attr!(
        185,
        "Head Stability",
        AttributeClass::Vendor,
        "Head stability metric.",
        false
    ),
    attr!(
        186,
        "Induced Op-Vibration Detection",
        AttributeClass::Vendor,
        "Induced vibration detection.",
        false
    ),
    attr!(
        187,
        "Reported Uncorrectable Errors",
        AttributeClass::Defect,
        "Uncorrectable errors reported to the host.",
        true
    ),
    attr!(
        188,
        "Command Timeout",
        AttributeClass::Performance,
        "Commands that timed out.",
        true
    ),
    attr!(
        189,
        "High Fly Writes",
        AttributeClass::Defect,
        "Writes at an unsafe flying height.",
        true
    ),
    attr!(
        190,
        "Airflow Temperature",
        AttributeClass::Temperature,
        "Airflow temperature sensor.",
        false
    ),
    attr!(
        191,
        "Temperature Difference",
        AttributeClass::Temperature,
        "Temperature difference between sensors.",
        false
    ),
    attr!(
        192,
        "Power-Off Retract Count",
        AttributeClass::Informational,
        "Head retract events on power-off.",
        false
    ),
    attr!(
        193,
        "Load/Unload Cycle Count",
        AttributeClass::Informational,
        "Head load/unload cycles.",
        false
    ),
    attr!(
        194,
        "Temperature",
        AttributeClass::Temperature,
        "Drive temperature sensor.",
        false
    ),
    attr!(
        195,
        "Hardware ECC Recovered",
        AttributeClass::Defect,
        "Errors recovered by hardware ECC.",
        false
    ),
    attr!(
        196,
        "Reallocation Event Count",
        AttributeClass::Defect,
        "Reallocation events.",
        true
    ),
    attr!(
        197,
        "Current Pending Sector Count",
        AttributeClass::Defect,
        "Sectors waiting for reallocation.",
        true
    ),
    attr!(
        198,
        "Offline Uncorrectable",
        AttributeClass::Defect,
        "Uncorrectable sectors found offline.",
        true
    ),
    attr!(
        199,
        "Ultra DMA CRC Error Count",
        AttributeClass::Performance,
        "Interface CRC errors.",
        true
    ),
    attr!(
        200,
        "Multi-Zone Error Rate",
        AttributeClass::Performance,
        "Multi-zone error rate.",
        true
    ),
    attr!(
        201,
        "Soft Read Error Rate",
        AttributeClass::Defect,
        "Read errors recovered by retry.",
        true
    ),
    attr!(
        202,
        "Percent Lifetime Remaining",
        AttributeClass::Life,
        "Vendor remaining-life percentage.",
        true
    ),
    attr!(
        203,
        "Run Out Of Spec",
        AttributeClass::Vendor,
        "Drive ran outside its specification.",
        false
    ),
    attr!(
        204,
        "Soft ECC Correction",
        AttributeClass::Defect,
        "ECC corrections performed in software.",
        true
    ),
    attr!(
        205,
        "Thermal Asperity Rate",
        AttributeClass::Defect,
        "Thermal asperity events.",
        true
    ),
    attr!(
        206,
        "Flying Height",
        AttributeClass::Vendor,
        "Head flying height.",
        false
    ),
    attr!(
        207,
        "Spin High Current",
        AttributeClass::Vendor,
        "Spin-up high-current events.",
        false
    ),
    attr!(
        208,
        "Spin Buzz",
        AttributeClass::Vendor,
        "Spin buzz events.",
        false
    ),
    attr!(
        209,
        "Offline Seek Performance",
        AttributeClass::Performance,
        "Offline seek performance.",
        false
    ),
    attr!(
        210,
        "Vibration During Write",
        AttributeClass::Vendor,
        "Vibration during write.",
        false
    ),
    attr!(
        211,
        "Vibration During Write",
        AttributeClass::Vendor,
        "Vibration during write.",
        false
    ),
    attr!(
        212,
        "Shock During Write",
        AttributeClass::Vendor,
        "Shock during write.",
        false
    ),
    attr!(
        213,
        "Shock During Write",
        AttributeClass::Vendor,
        "Shock during write.",
        false
    ),
    attr!(
        220,
        "Disk Shift",
        AttributeClass::Vendor,
        "Disk shift metric.",
        false
    ),
    attr!(
        221,
        "G-Sense Error Rate",
        AttributeClass::Defect,
        "Errors caused by physical shock.",
        false
    ),
    attr!(
        222,
        "Loaded Hours",
        AttributeClass::Informational,
        "Hours with heads loaded.",
        false
    ),
    attr!(
        223,
        "Load/Unload Retry Count",
        AttributeClass::Vendor,
        "Load/unload retries.",
        false
    ),
    attr!(
        224,
        "Load Friction",
        AttributeClass::Vendor,
        "Load friction metric.",
        false
    ),
    attr!(
        225,
        "Load/Unload Cycle Count",
        AttributeClass::Informational,
        "Head load/unload cycles.",
        false
    ),
    attr!(
        226,
        "Load-In Time",
        AttributeClass::Vendor,
        "Head load-in time.",
        false
    ),
    attr!(
        227,
        "Torque Amplification Count",
        AttributeClass::Vendor,
        "Torque amplification events.",
        false
    ),
    attr!(
        228,
        "Power-Off Retract Count",
        AttributeClass::Informational,
        "Head retract events.",
        false
    ),
    attr!(
        229,
        "Head Amplitude",
        AttributeClass::Vendor,
        "Head amplitude.",
        false
    ),
    attr!(
        230,
        "GMR Head Amplitude",
        AttributeClass::Vendor,
        "GMR head amplitude.",
        false
    ),
    attr!(
        231,
        "Temperature",
        AttributeClass::Temperature,
        "Alternate temperature sensor.",
        false
    ),
    attr!(
        232,
        "Endurance Remaining",
        AttributeClass::Life,
        "Vendor endurance remaining.",
        true
    ),
    attr!(
        233,
        "Media Wearout Indicator",
        AttributeClass::Life,
        "Flash media wearout indicator.",
        true
    ),
    attr!(
        234,
        "Average Seek Time",
        AttributeClass::Performance,
        "Average seek time.",
        false
    ),
    attr!(
        235,
        "Good Block Count",
        AttributeClass::Life,
        "Good block count.",
        false
    ),
    attr!(
        236,
        "Unused Reserved Block Count",
        AttributeClass::Life,
        "Unused reserved blocks.",
        false
    ),
    attr!(
        240,
        "Head Flying Hours",
        AttributeClass::Informational,
        "Hours the heads have been flying.",
        false
    ),
    attr!(
        241,
        "Total LBAs Written",
        AttributeClass::Life,
        "Total logical blocks written.",
        false
    ),
    attr!(
        242,
        "Total LBAs Read",
        AttributeClass::Life,
        "Total logical blocks read.",
        false
    ),
    attr!(
        250,
        "Read Error Retry Rate",
        AttributeClass::Performance,
        "Read error retry rate.",
        false
    ),
    attr!(
        254,
        "Free Fall Sensor",
        AttributeClass::Vendor,
        "Free-fall sensor events.",
        false
    ),
];

pub fn attribute_info(id: u8) -> Option<&'static AttributeInfo> {
    ATTRIBUTES.iter().find(|info| info.id == id)
}

pub fn attribute_name(id: u8) -> Option<&'static str> {
    attribute_info(id).map(|info| info.name)
}

pub fn attribute_name_or_vendor(id: u8) -> String {
    attribute_name(id).map_or_else(|| format!("Vendor Specific (0x{id:02X})"), str::to_string)
}

pub fn attribute_class(id: u8) -> AttributeClass {
    attribute_info(id).map_or(AttributeClass::Vendor, |info| info.class)
}

pub fn is_known(id: u8) -> bool {
    attribute_info(id).is_some()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn common_ids_are_known() {
        for id in [1, 5, 9, 183, 194, 197, 198, 199, 202, 231, 241, 242] {
            assert!(is_known(id), "attribute {id} should be known");
            assert_ne!(attribute_name_or_vendor(id), "");
        }
    }

    #[test]
    fn unknown_id_falls_back() {
        assert_eq!(attribute_name(0xEE), None);
        assert_eq!(attribute_name_or_vendor(0xEE), "Vendor Specific (0xEE)");
        assert_eq!(attribute_class(0xEE), AttributeClass::Vendor);
    }

    #[test]
    fn catalog_ids_are_unique_and_nonzero() {
        let mut seen = std::collections::BTreeSet::new();
        for info in ATTRIBUTES {
            assert_ne!(info.id, 0);
            assert!(seen.insert(info.id), "duplicate attribute id {}", info.id);
            assert_ne!(info.name, "");
            assert_ne!(info.description, "");
        }
    }
}
