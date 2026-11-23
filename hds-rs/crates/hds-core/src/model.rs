use serde::{Deserialize, Serialize};
use time::OffsetDateTime;

/// Wire-format version of [`DriveSnapshot`].
pub const SCHEMA_VERSION: u16 = 1;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, Serialize, Deserialize, Default)]
#[serde(rename_all = "snake_case")]
pub enum BusKind {
    Ata,
    Sata,
    Nvme,
    Scsi,
    Sas,
    Usb,
    Mmc,
    Virtual,
    #[default]
    Unknown,
}

impl BusKind {
    pub const fn as_str(self) -> &'static str {
        match self {
            Self::Ata => "ata",
            Self::Sata => "sata",
            Self::Nvme => "nvme",
            Self::Scsi => "scsi",
            Self::Sas => "sas",
            Self::Usb => "usb",
            Self::Mmc => "mmc",
            Self::Virtual => "virtual",
            Self::Unknown => "unknown",
        }
    }

    pub const fn is_nvme(self) -> bool {
        matches!(self, Self::Nvme)
    }

    pub const fn is_scsi_family(self) -> bool {
        matches!(self, Self::Scsi | Self::Sas)
    }
}

impl std::fmt::Display for BusKind {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(self.as_str())
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "snake_case")]
pub enum AttrStatus {
    Ok,
    PreFail,
    Failing,
    #[default]
    Unknown,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "snake_case")]
pub enum AttributeClass {
    Life,
    Defect,
    Performance,
    Temperature,
    Informational,
    Vendor,
    #[default]
    Unknown,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "snake_case")]
pub enum ScoreProfile {
    #[default]
    Hds,
    Modern,
    Raw,
}

impl ScoreProfile {
    pub const fn as_str(self) -> &'static str {
        match self {
            Self::Hds => "hds",
            Self::Modern => "modern",
            Self::Raw => "raw",
        }
    }
}

impl std::fmt::Display for ScoreProfile {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(self.as_str())
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "snake_case")]
pub enum Verdict {
    Healthy,
    Warning,
    Critical,
    Unknown,
    #[default]
    NotComputed,
}

impl Verdict {
    /// Default thresholds: >= 80 healthy, >= 50 warning, below 50 critical.
    /// HDS turns red below 50, so `critical_below` defaults to 50.
    pub fn from_score(score: u8, warning_below: u8, critical_below: u8) -> Self {
        if score < critical_below {
            Self::Critical
        } else if score < warning_below {
            Self::Warning
        } else {
            Self::Healthy
        }
    }

    pub const fn as_str(self) -> &'static str {
        match self {
            Self::Healthy => "healthy",
            Self::Warning => "warning",
            Self::Critical => "critical",
            Self::Unknown => "unknown",
            Self::NotComputed => "not_computed",
        }
    }
}

impl std::fmt::Display for Verdict {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        f.write_str(self.as_str())
    }
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "snake_case")]
pub enum Confidence {
    High,
    Medium,
    Low,
    #[default]
    Unknown,
}

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize, Default)]
#[serde(rename_all = "snake_case")]
pub enum WarningSeverity {
    Info,
    #[default]
    Warning,
    Error,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct HostInfo {
    pub os: String,
    pub arch: String,
    pub elevated: bool,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub hostname: Option<String>,
}

impl HostInfo {
    pub fn current() -> Self {
        Self {
            os: std::env::consts::OS.to_string(),
            arch: std::env::consts::ARCH.to_string(),
            elevated: false,
            hostname: std::env::var("COMPUTERNAME")
                .ok()
                .or_else(|| std::env::var("HOSTNAME").ok()),
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct TransferMode {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub current: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub max: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub label: Option<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct DriveIdentity {
    pub stable_id: String,
    pub os_path: String,
    pub index: u32,
    pub bus: BusKind,
    pub model: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub serial: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub firmware: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub wwn: Option<String>,
    pub capacity_bytes: u64,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub logical_sector_size: Option<u32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub physical_sector_size: Option<u32>,
    /// `Some(0)` means solid state; `Some(n)` is the nominal RPM.
    #[serde(skip_serializing_if = "Option::is_none")]
    pub rotation_rpm: Option<u32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub power_on_hours: Option<u64>,
    pub smart_capable: bool,
    pub smart_enabled: bool,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub transfer: Option<TransferMode>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub vendor: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub product: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub revision: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub is_ssd: Option<bool>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub is_removable: Option<bool>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub is_virtual: Option<bool>,
}

impl Default for DriveIdentity {
    fn default() -> Self {
        Self {
            stable_id: String::new(),
            os_path: String::new(),
            index: 0,
            bus: BusKind::Unknown,
            model: "Unknown".to_string(),
            serial: None,
            firmware: None,
            wwn: None,
            capacity_bytes: 0,
            logical_sector_size: None,
            physical_sector_size: None,
            rotation_rpm: None,
            power_on_hours: None,
            smart_capable: false,
            smart_enabled: false,
            transfer: None,
            vendor: None,
            product: None,
            revision: None,
            is_ssd: None,
            is_removable: None,
            is_virtual: None,
        }
    }
}

impl DriveIdentity {
    pub fn is_ssd(&self) -> bool {
        self.is_ssd
            .unwrap_or_else(|| self.bus.is_nvme() || self.rotation_rpm == Some(0))
    }

    pub fn capacity_gib(&self) -> f64 {
        self.capacity_bytes as f64 / 1024.0_f64.powi(3)
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SmartAttribute {
    pub id: u8,
    pub name: String,
    pub class: AttributeClass,
    pub flags: u16,
    pub current: u8,
    pub worst: u8,
    pub threshold: u8,
    pub raw: [u8; 6],
    pub status: AttrStatus,
}

impl SmartAttribute {
    /// Raw value assembled from the six little-endian bytes.
    pub fn raw_u64(&self) -> u64 {
        let mut buf = [0u8; 8];
        buf[..6].copy_from_slice(&self.raw);
        u64::from_le_bytes(buf)
    }

    pub fn is_pre_failure(&self) -> bool {
        self.flags & 0x0001 != 0
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct SmartData {
    pub revision: u16,
    pub attributes: Vec<SmartAttribute>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub offline_data_collection: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub self_test_execution: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub total_time_minutes: Option<u16>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub offline_data_collection_capability: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub self_test_capability: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub error_logging_capability: Option<u16>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub short_test_minutes: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub extended_test_minutes: Option<u8>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub conveyance_test_minutes: Option<u8>,
}

impl SmartData {
    pub fn attribute(&self, id: u8) -> Option<&SmartAttribute> {
        self.attributes.iter().find(|attr| attr.id == id)
    }

    pub fn current(&self, id: u8) -> Option<u8> {
        self.attribute(id).map(|attr| attr.current)
    }

    pub fn raw(&self, id: u8) -> Option<u64> {
        self.attribute(id).map(SmartAttribute::raw_u64)
    }

    pub fn threshold(&self, id: u8) -> Option<u8> {
        self.attribute(id).map(|attr| attr.threshold)
    }

    pub fn power_on_hours(&self) -> Option<u64> {
        self.raw(9)
    }

    pub fn temperature_c(&self) -> Option<i16> {
        // The full HDS resolution chain lives in hds-score. This is the simple
        // attribute-194-first reading used before scoring is available, and it
        // keeps one rule from that chain: a raw word above 1024 is a packed
        // value, so the normalized `current` byte carries the temperature.
        fn sane(raw: u64) -> Option<i16> {
            i16::try_from(raw & 0xffff)
                .ok()
                .filter(|value| (2..=98).contains(value))
        }

        if let Some(value) = self.raw(194).and_then(sane) {
            return Some(value);
        }

        if self.raw(194).is_some_and(|raw| (raw & 0xffff) > 1024) {
            let normalized = self.current(194).map(i16::from);
            if let Some(value) = normalized.filter(|value| (2..=98).contains(value)) {
                return Some(value);
            }
        }

        self.raw(190).and_then(sane)
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct NvmeSmart {
    pub critical_warning: u8,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub composite_temperature_k: Option<u16>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub composite_temperature_c: Option<f32>,
    pub sensors_k: Vec<u16>,
    pub sensors_c: Vec<f32>,
    pub available_spare: u8,
    pub available_spare_threshold: u8,
    pub percentage_used: u8,
    pub data_units_read: u64,
    pub data_units_written: u64,
    pub host_read_commands: u64,
    pub host_write_commands: u64,
    pub controller_busy_minutes: u64,
    pub power_cycles: u64,
    pub power_on_hours: u64,
    pub unsafe_shutdowns: u64,
    pub media_errors: u64,
    pub error_log_entries: u64,
    pub warning_temp_minutes: u32,
    pub critical_temp_minutes: u32,
}

impl NvmeSmart {
    pub fn temperature_c(&self) -> Option<f32> {
        self.composite_temperature_c
    }

    pub fn data_read_bytes(&self) -> u128 {
        u128::from(self.data_units_read) * 1000 * 512
    }

    pub fn data_written_bytes(&self) -> u128 {
        u128::from(self.data_units_written) * 1000 * 512
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct ScsiHealth {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub temperature_c: Option<i16>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub power_on_hours: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub grown_defects: Option<u32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub read_errors_corrected: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub read_errors_uncorrected: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub write_errors_corrected: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub write_errors_uncorrected: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub verify_errors_corrected: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub verify_errors_uncorrected: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub non_medium_errors: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub informational_exceptions: Option<u32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub background_scan_progress: Option<f32>,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct Partition {
    pub name: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub mount_point: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub filesystem: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub size_bytes: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub free_bytes: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub disk_index: Option<u32>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ScoreContributor {
    pub key: String,
    pub value: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub weight: Option<f32>,
    pub detail: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct HealthReport {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub score: Option<u8>,
    pub profile: ScoreProfile,
    pub verdict: Verdict,
    pub contributors: Vec<ScoreContributor>,
    pub notes: Vec<String>,
}

impl Default for HealthReport {
    fn default() -> Self {
        Self::not_computed()
    }
}

impl HealthReport {
    pub fn not_computed() -> Self {
        Self {
            score: None,
            profile: ScoreProfile::Hds,
            verdict: Verdict::NotComputed,
            contributors: Vec::new(),
            notes: Vec::new(),
        }
    }

    pub fn new(score: u8, profile: ScoreProfile) -> Self {
        Self {
            score: Some(score),
            profile,
            verdict: Verdict::from_score(score, 80, 50),
            contributors: Vec::new(),
            notes: Vec::new(),
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct PerformanceReport {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub score: Option<u8>,
    pub profile: ScoreProfile,
    pub components: Vec<ScoreContributor>,
    pub notes: Vec<String>,
}

impl Default for PerformanceReport {
    fn default() -> Self {
        Self::not_computed()
    }
}

impl PerformanceReport {
    pub fn not_computed() -> Self {
        Self {
            score: None,
            profile: ScoreProfile::Hds,
            components: Vec::new(),
            notes: Vec::new(),
        }
    }

    pub fn new(score: u8, profile: ScoreProfile) -> Self {
        Self {
            score: Some(score),
            profile,
            components: Vec::new(),
            notes: Vec::new(),
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct TemperatureReading {
    pub sensor: String,
    pub celsius: f32,
    pub source: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct TemperatureReport {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub current_c: Option<f32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub min_c: Option<f32>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub max_c: Option<f32>,
    pub sensors: Vec<TemperatureReading>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub source: Option<String>,
    pub confidence: Confidence,
    pub notes: Vec<String>,
}

impl Default for TemperatureReport {
    fn default() -> Self {
        Self {
            current_c: None,
            min_c: None,
            max_c: None,
            sensors: Vec::new(),
            source: None,
            confidence: Confidence::Unknown,
            notes: Vec::new(),
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct LifetimeReport {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub remaining_days: Option<i64>,
    pub capped: bool,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub wear_pct: Option<f32>,
    pub temp_penalty_days: u32,
    pub health_factor: f32,
    pub basis: String,
    pub notes: Vec<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct Warning {
    pub code: String,
    pub message: String,
    pub severity: WarningSeverity,
}

impl Warning {
    pub fn info(code: impl Into<String>, message: impl Into<String>) -> Self {
        Self {
            code: code.into(),
            message: message.into(),
            severity: WarningSeverity::Info,
        }
    }

    pub fn warn(code: impl Into<String>, message: impl Into<String>) -> Self {
        Self {
            code: code.into(),
            message: message.into(),
            severity: WarningSeverity::Warning,
        }
    }

    pub fn error(code: impl Into<String>, message: impl Into<String>) -> Self {
        Self {
            code: code.into(),
            message: message.into(),
            severity: WarningSeverity::Error,
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct DriveSnapshot {
    pub schema_version: u16,
    #[serde(with = "time::serde::rfc3339")]
    pub collected_at: OffsetDateTime,
    pub host: HostInfo,
    pub identity: DriveIdentity,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub smart: Option<SmartData>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub nvme: Option<NvmeSmart>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub scsi: Option<ScsiHealth>,
    pub health: HealthReport,
    pub performance: PerformanceReport,
    pub temperature: TemperatureReport,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub lifetime: Option<LifetimeReport>,
    pub partitions: Vec<Partition>,
    pub warnings: Vec<Warning>,
}

impl DriveSnapshot {
    pub fn new(identity: DriveIdentity, host: HostInfo) -> Self {
        Self {
            schema_version: SCHEMA_VERSION,
            collected_at: OffsetDateTime::now_utc(),
            host,
            identity,
            smart: None,
            nvme: None,
            scsi: None,
            health: HealthReport::not_computed(),
            performance: PerformanceReport::not_computed(),
            temperature: TemperatureReport::default(),
            lifetime: None,
            partitions: Vec::new(),
            warnings: Vec::new(),
        }
    }

    pub fn attribute(&self, id: u8) -> Option<&SmartAttribute> {
        self.smart.as_ref().and_then(|smart| smart.attribute(id))
    }

    pub fn power_on_hours(&self) -> Option<u64> {
        self.identity
            .power_on_hours
            .or_else(|| self.smart.as_ref().and_then(SmartData::power_on_hours))
            .or_else(|| self.nvme.as_ref().map(|nvme| nvme.power_on_hours))
    }

    pub fn temperature_c(&self) -> Option<f32> {
        self.temperature
            .current_c
            .or_else(|| self.nvme.as_ref().and_then(NvmeSmart::temperature_c))
    }

    pub fn add_warning(&mut self, warning: Warning) {
        self.warnings.push(warning);
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn raw_attribute_assembly_is_little_endian() {
        let attr = SmartAttribute {
            id: 9,
            name: "Power-On Hours".to_string(),
            class: AttributeClass::Life,
            flags: 0x32,
            current: 80,
            worst: 80,
            threshold: 0,
            raw: [0xf6, 0x44, 0, 0, 0, 0],
            status: AttrStatus::Ok,
        };
        assert_eq!(attr.raw_u64(), 0x44f6);
    }

    #[test]
    fn verdict_thresholds() {
        assert_eq!(Verdict::from_score(100, 80, 50), Verdict::Healthy);
        assert_eq!(Verdict::from_score(60, 80, 50), Verdict::Warning);
        assert_eq!(Verdict::from_score(49, 80, 50), Verdict::Critical);
    }

    #[test]
    fn smart_data_lookup() {
        let mut smart = SmartData::default();
        smart.attributes.push(SmartAttribute {
            id: 194,
            name: "Temperature".to_string(),
            class: AttributeClass::Temperature,
            flags: 0x22,
            current: 66,
            worst: 34,
            threshold: 0,
            raw: [34, 0, 0, 0, 0, 0],
            status: AttrStatus::Ok,
        });
        assert_eq!(smart.temperature_c(), Some(34));
        assert_eq!(smart.current(194), Some(66));
    }
}
