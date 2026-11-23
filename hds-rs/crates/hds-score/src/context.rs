//! Shared read-only view over a snapshot.
//!
//! The decompiled HDS routines all take `(drive_index, model_string, record
//! pointer)` and then index a 66-byte attribute table by attribute id. Our
//! equivalent is a thin wrapper over [`hds_core::DriveSnapshot`] that answers
//! the same questions: which attribute, what raw/normalized/worst/threshold,
//! how many attributes, which transport class, which model.

use hds_core::{BusKind, DriveSnapshot, SmartAttribute};

/// Transport classification.
///
/// HDS keeps its own per-drive `type` byte and switches on it in every scoring
/// routine: `0` is ATA, `2` is the SCSI/ATAPI family, `0x17` is the vendor USB
/// bridge class, and the remaining values select the "non-ATA" curve. We do not
/// have that byte, so it is *derived* from the bus and the shape of the
/// attribute table. The derivation is reported in `hds explain` so a wrong
/// guess is visible instead of silent.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub enum TransportClass {
    /// ATA/SATA: the `FUN_0050aad4` accumulator and `FUN_00508100` performance.
    #[default]
    Ata,
    /// `FUN_005091a0`: the same accumulator with the non-ATA calibration
    /// (71…99 / 100…1200 / >1200). HDS reaches it for transports that are
    /// neither class 0 nor class 2; we never derive it, but a capture can pin
    /// it when the HDS transport byte is known.
    NonAta,
    /// Class 2 (`FUN_0050c4d4` / `FUN_00507e80`): the saturation-ratio family.
    ScsiClass2,
    /// Detection type `0x17`: vendor/USB counter penalties.
    VendorUsb,
    /// `NVMe`: no HDS formula exists; the `modern` profile covers it.
    Nvme,
    /// Nothing to score.
    Unknown,
}

impl TransportClass {
    pub const fn as_str(self) -> &'static str {
        match self {
            Self::Ata => "ata",
            Self::NonAta => "non-ata",
            Self::ScsiClass2 => "scsi-class2",
            Self::VendorUsb => "vendor-usb",
            Self::Nvme => "nvme",
            Self::Unknown => "unknown",
        }
    }
}

impl std::fmt::Display for TransportClass {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(self.as_str())
    }
}

/// Normalize a model string the way HDS does before its substring tests:
/// upper-case it and collapse every non-alphanumeric run to a single
/// underscore. `"Samsung SSD 840 PRO"` therefore becomes
/// `"SAMSUNG_SSD_840_PRO"`, which matches the `_840_` and `SAMSUNG_SSD`
/// predicates quoted in the report.
#[must_use]
pub fn normalize_model(model: &str) -> String {
    let mut out = String::with_capacity(model.len() + 4);
    for ch in model.chars() {
        if ch.is_ascii_alphanumeric() {
            out.push(ch.to_ascii_uppercase());
        } else if !out.ends_with('_') {
            out.push('_');
        }
    }
    out
}

/// A snapshot plus the derived facts the scoring formulas need.
#[derive(Debug)]
pub struct DriveContext<'a> {
    pub snapshot: &'a DriveSnapshot,
    pub transport: TransportClass,
    /// Why the transport class was chosen, for `hds explain`.
    pub transport_reason: String,
    /// Uppercased model string as the drive reports it.
    pub model_upper: String,
    /// [`normalize_model`] form, used for the HDS substring predicates.
    pub model_key: String,
}

impl<'a> DriveContext<'a> {
    #[must_use]
    pub fn new(snapshot: &'a DriveSnapshot) -> Self {
        let (transport, transport_reason) = classify(snapshot);
        Self {
            snapshot,
            transport,
            transport_reason,
            model_upper: snapshot.identity.model.to_uppercase(),
            model_key: normalize_model(&snapshot.identity.model),
        }
    }

    /// Override the derived transport class, e.g. from an HDS-imported capture.
    #[must_use]
    pub fn with_transport(mut self, transport: TransportClass) -> Self {
        if transport != self.transport {
            self.transport_reason = format!(
                "{} (overridden; derived value was {})",
                transport, self.transport
            );
            self.transport = transport;
        }
        self
    }

    pub fn attr(&self, id: u8) -> Option<&'a SmartAttribute> {
        self.snapshot.attribute(id)
    }

    pub fn has(&self, id: u8) -> bool {
        self.attr(id).is_some()
    }

    /// Raw value of an attribute, or `None` when the attribute is absent.
    pub fn raw(&self, id: u8) -> Option<u64> {
        self.attr(id).map(SmartAttribute::raw_u64)
    }

    pub fn current(&self, id: u8) -> Option<u8> {
        self.attr(id).map(|attr| attr.current)
    }

    pub fn worst(&self, id: u8) -> Option<u8> {
        self.attr(id).map(|attr| attr.worst)
    }

    pub fn threshold(&self, id: u8) -> Option<u8> {
        self.attr(id).map(|attr| attr.threshold)
    }

    /// Number of attributes the drive exposed.
    pub fn attribute_count(&self) -> usize {
        self.snapshot
            .smart
            .as_ref()
            .map_or(0, |smart| smart.attributes.len())
    }

    pub fn power_on_hours(&self) -> Option<u64> {
        self.snapshot.power_on_hours()
    }

    pub fn power_on_seconds(&self) -> Option<u64> {
        self.power_on_hours()
            .map(|hours| hours.saturating_mul(3600))
    }

    pub fn is_ssd(&self) -> bool {
        self.snapshot.identity.is_ssd()
    }

    /// True when the model string contains `needle`, case-insensitively and
    /// with punctuation treated as `_` (see [`normalize_model`]).
    pub fn model_contains(&self, needle: &str) -> bool {
        self.model_key.contains(&normalize_model(needle))
    }

    /// True when the model string contains any of `needles`.
    pub fn model_contains_any(&self, needles: &[String]) -> bool {
        needles
            .iter()
            .any(|needle| self.model_contains(needle.as_str()))
    }
}

fn classify(snapshot: &DriveSnapshot) -> (TransportClass, String) {
    let attributes = snapshot
        .smart
        .as_ref()
        .map_or(0, |smart| smart.attributes.len());

    match snapshot.identity.bus {
        BusKind::Nvme => (
            TransportClass::Nvme,
            "bus is NVMe, which has no HDS formula".to_string(),
        ),
        BusKind::Ata | BusKind::Sata => (
            TransportClass::Ata,
            "bus is ATA/SATA, which uses the HDS attribute accumulator".to_string(),
        ),
        BusKind::Scsi | BusKind::Sas => (
            TransportClass::ScsiClass2,
            "bus is SCSI/SAS, which uses the HDS class-2 saturation model".to_string(),
        ),
        BusKind::Usb => {
            let any_raw = snapshot.smart.as_ref().is_some_and(|smart| {
                smart
                    .attributes
                    .iter()
                    .any(|attr| attr.raw.iter().any(|byte| *byte != 0))
            });
            if any_raw {
                (
                    TransportClass::Ata,
                    "USB bridge exposes raw ATA counters, so the ATA model applies".to_string(),
                )
            } else {
                (
                    TransportClass::ScsiClass2,
                    "USB bridge exposes only normalized values, so the class-2 model applies"
                        .to_string(),
                )
            }
        }
        BusKind::Mmc | BusKind::Virtual => (
            TransportClass::Unknown,
            "MMC/virtual device has no SMART attribute model".to_string(),
        ),
        BusKind::Unknown => {
            if attributes == 0 {
                (
                    TransportClass::Unknown,
                    "bus is unknown and no SMART attributes were captured".to_string(),
                )
            } else {
                (
                    TransportClass::Ata,
                    "bus is unknown but ATA-style attributes are present".to_string(),
                )
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use hds_core::{DriveIdentity, HostInfo};

    fn snapshot_with(bus: BusKind) -> DriveSnapshot {
        DriveSnapshot::new(
            DriveIdentity {
                bus,
                ..DriveIdentity::default()
            },
            HostInfo::current(),
        )
    }

    #[test]
    fn bus_selects_transport_class() {
        assert_eq!(
            DriveContext::new(&snapshot_with(BusKind::Sata)).transport,
            TransportClass::Ata
        );
        assert_eq!(
            DriveContext::new(&snapshot_with(BusKind::Sas)).transport,
            TransportClass::ScsiClass2
        );
        assert_eq!(
            DriveContext::new(&snapshot_with(BusKind::Nvme)).transport,
            TransportClass::Nvme
        );
        assert_eq!(
            DriveContext::new(&snapshot_with(BusKind::Virtual)).transport,
            TransportClass::Unknown
        );
    }

    #[test]
    fn transport_override_is_recorded() {
        let snapshot = snapshot_with(BusKind::Sata);
        let context = DriveContext::new(&snapshot).with_transport(TransportClass::ScsiClass2);
        assert_eq!(context.transport, TransportClass::ScsiClass2);
        assert!(context.transport_reason.contains("overridden"));
    }

    #[test]
    fn model_normalization_matches_the_hds_predicates() {
        assert_eq!(
            normalize_model("Samsung SSD 840 PRO"),
            "SAMSUNG_SSD_840_PRO"
        );
        assert_eq!(
            normalize_model("  ST500LM021-1KJ152 "),
            "_ST500LM021_1KJ152_"
        );

        let mut snapshot = snapshot_with(BusKind::Sata);
        snapshot.identity.model = "Samsung SSD 840 PRO".to_string();
        let context = DriveContext::new(&snapshot);
        assert!(context.model_contains("SAMSUNG_SSD"));
        assert!(context.model_contains("_840_"));
        assert!(!context.model_contains("SAMSUNG_SSD_850"));
    }
}
