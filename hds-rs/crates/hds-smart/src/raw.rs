//! Raw device payloads captured by a platform probe.
//!
//! Platform crates only collect bytes; every interpretation lives in this
//! crate. That keeps capture/replay and scoring deterministic and testable.

use hds_core::{DriveIdentity, Warning};
use serde::{Deserialize, Serialize};

/// Base64 serde for `Vec<u8>`.
pub mod b64 {
    use base64::engine::general_purpose::STANDARD;
    use base64::Engine as _;
    use serde::{Deserialize, Deserializer, Serializer};

    pub fn serialize<S>(value: &Vec<u8>, serializer: S) -> Result<S::Ok, S::Error>
    where
        S: Serializer,
    {
        serializer.serialize_str(&STANDARD.encode(value))
    }

    pub fn deserialize<'de, D>(deserializer: D) -> Result<Vec<u8>, D::Error>
    where
        D: Deserializer<'de>,
    {
        let text = String::deserialize(deserializer)?;
        STANDARD.decode(text).map_err(serde::de::Error::custom)
    }
}

/// Base64 serde for `Option<Vec<u8>>`.
pub mod opt_b64 {
    use base64::engine::general_purpose::STANDARD;
    use base64::Engine as _;
    use serde::{Deserialize, Deserializer, Serializer};

    pub fn serialize<S>(value: &Option<Vec<u8>>, serializer: S) -> Result<S::Ok, S::Error>
    where
        S: Serializer,
    {
        match value {
            Some(bytes) => serializer.serialize_some(&STANDARD.encode(bytes)),
            None => serializer.serialize_none(),
        }
    }

    pub fn deserialize<'de, D>(deserializer: D) -> Result<Option<Vec<u8>>, D::Error>
    where
        D: Deserializer<'de>,
    {
        let text = Option::<String>::deserialize(deserializer)?;
        text.map(|value| STANDARD.decode(value).map_err(serde::de::Error::custom))
            .transpose()
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct AtaRaw {
    #[serde(default, with = "opt_b64", skip_serializing_if = "Option::is_none")]
    pub identify: Option<Vec<u8>>,
    #[serde(default, with = "opt_b64", skip_serializing_if = "Option::is_none")]
    pub smart: Option<Vec<u8>>,
    #[serde(default, with = "opt_b64", skip_serializing_if = "Option::is_none")]
    pub thresholds: Option<Vec<u8>>,
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub warnings: Vec<Warning>,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct NvmeRaw {
    #[serde(default, with = "opt_b64", skip_serializing_if = "Option::is_none")]
    pub identify: Option<Vec<u8>>,
    #[serde(default, with = "opt_b64", skip_serializing_if = "Option::is_none")]
    pub smart: Option<Vec<u8>>,
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub warnings: Vec<Warning>,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct ScsiRawPage {
    pub page: u8,
    #[serde(with = "b64")]
    pub data: Vec<u8>,
}

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct ScsiRaw {
    #[serde(default, with = "opt_b64", skip_serializing_if = "Option::is_none")]
    pub inquiry: Option<Vec<u8>>,
    #[serde(default, with = "opt_b64", skip_serializing_if = "Option::is_none")]
    pub vpd80: Option<Vec<u8>>,
    #[serde(default, with = "opt_b64", skip_serializing_if = "Option::is_none")]
    pub vpd83: Option<Vec<u8>>,
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub log_pages: Vec<ScsiRawPage>,
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub warnings: Vec<Warning>,
}

/// Pre-parsed SMART attributes, used when importing HDS's own `.hdd`/`.dat`
/// files or another tool's exported table.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct HdsRaw {
    pub attributes: Vec<hds_core::SmartAttribute>,
    /// Where the table came from, e.g. `hds:.hdd`.
    pub source: String,
}

/// Everything a platform probe can return for one drive.
#[derive(Debug, Clone, Serialize, Deserialize, Default)]
pub struct RawDriveData {
    pub identity: DriveIdentity,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub ata: Option<AtaRaw>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub nvme: Option<NvmeRaw>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub scsi: Option<ScsiRaw>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub hds: Option<HdsRaw>,
    #[serde(default, skip_serializing_if = "Vec::is_empty")]
    pub warnings: Vec<Warning>,
}

impl RawDriveData {
    pub fn new(identity: DriveIdentity) -> Self {
        Self {
            identity,
            ..Self::default()
        }
    }

    pub fn has_payload(&self) -> bool {
        self.ata.is_some() || self.nvme.is_some() || self.scsi.is_some() || self.hds.is_some()
    }
}
