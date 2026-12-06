//! Window preferences kept between runs: look, sounds, scoring profile and
//! tray behaviour, as a small JSON file in the user's config folder
//! (`%APPDATA%\rust-drv\settings.json` on Windows).
//!
//! Only real windows read or write it: tests and headless scenes start from
//! the defaults and leave the file alone, so snapshots stay reproducible.
//! A missing, unreadable or partly unknown file falls back field by field to
//! the defaults; it never stops the app.

use std::path::PathBuf;
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::{Mutex, OnceLock};

use hds_core::ScoreProfile;
use serde::{Deserialize, Serialize};

use crate::state::State;
use crate::theme::{FontChoice, Material, Preset};

/// How often the app re-scans this machine on its own (also while it sits
/// in the tray).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub enum ScanEvery {
    Off,
    Minutes15,
    #[default]
    Hour1,
    Hours6,
}

impl ScanEvery {
    pub const ALL: [ScanEvery; 4] = [
        ScanEvery::Off,
        ScanEvery::Minutes15,
        ScanEvery::Hour1,
        ScanEvery::Hours6,
    ];
    pub const LABELS: [&'static str; 4] = ["Off", "15 min", "1 hour", "6 hours"];

    pub fn index(self) -> usize {
        Self::ALL.iter().position(|e| *e == self).unwrap_or(0)
    }

    pub fn minutes(self) -> u32 {
        match self {
            ScanEvery::Off => 0,
            ScanEvery::Minutes15 => 15,
            ScanEvery::Hour1 => 60,
            ScanEvery::Hours6 => 360,
        }
    }

    fn id(self) -> &'static str {
        match self {
            ScanEvery::Off => "off",
            ScanEvery::Minutes15 => "15m",
            ScanEvery::Hour1 => "1h",
            ScanEvery::Hours6 => "6h",
        }
    }

    fn from_id(id: &str) -> Self {
        Self::ALL
            .into_iter()
            .find(|e| e.id() == id)
            .unwrap_or_default()
    }
}

/// The file's shape. Strings, not enums, so a file written by a newer
/// version with values this one does not know still loads.
#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
#[serde(default)]
pub struct Prefs {
    pub theme: String,
    pub material: String,
    pub font: String,
    pub sound: bool,
    pub profile: String,
    pub close_to_tray: bool,
    pub scan_every: String,
}

impl Default for Prefs {
    fn default() -> Self {
        Self::of(&State::default())
    }
}

impl Prefs {
    /// The preferences `s` currently shows.
    pub fn of(s: &State) -> Self {
        Self {
            theme: s.theme.name().to_lowercase(),
            material: Material::LABELS[s.material.index()].to_lowercase(),
            font: match s.font {
                FontChoice::Inter => "inter",
                FontChoice::Segoe => "segoe",
                FontChoice::System => "system",
            }
            .to_string(),
            sound: s.sound,
            profile: match s.profile {
                ScoreProfile::Hds => "hds",
                ScoreProfile::Modern => "modern",
                ScoreProfile::Raw => "raw",
            }
            .to_string(),
            close_to_tray: s.close_to_tray,
            scan_every: s.scan_every.id().to_string(),
        }
    }

    /// Put these preferences into `s`; unknown values keep the defaults.
    pub fn apply(&self, s: &mut State) {
        if let Some(p) = Preset::ALL
            .into_iter()
            .find(|p| p.name().eq_ignore_ascii_case(&self.theme))
        {
            s.theme = p;
        }
        if let Some(i) = Material::LABELS
            .iter()
            .position(|l| l.eq_ignore_ascii_case(&self.material))
        {
            s.material = Material::ALL[i];
        }
        s.font = match self.font.as_str() {
            "segoe" => FontChoice::Segoe,
            "system" => FontChoice::System,
            _ => FontChoice::Inter,
        };
        s.sound = self.sound;
        s.profile = hds_view::parse_profile(&self.profile);
        s.close_to_tray = self.close_to_tray;
        s.scan_every = ScanEvery::from_id(&self.scan_every);
    }
}

/// Set by `main` for a real window; nothing is read or written otherwise.
static ACTIVE: AtomicBool = AtomicBool::new(false);
/// What was last loaded or written, so unchanged frames never touch disk.
static LAST: Mutex<Option<Prefs>> = Mutex::new(None);
static LOADED: OnceLock<Prefs> = OnceLock::new();

fn path() -> Option<PathBuf> {
    let base = std::env::var_os("APPDATA")
        .map(PathBuf::from)
        .or_else(|| std::env::var_os("XDG_CONFIG_HOME").map(PathBuf::from))
        .or_else(|| std::env::var_os("HOME").map(|h| PathBuf::from(h).join(".config")))?;
    Some(base.join("rust-drv").join("settings.json"))
}

/// Load the file (once) and enable saving. Call from `main` for a real
/// window only.
pub fn load() -> &'static Prefs {
    ACTIVE.store(true, Ordering::Relaxed);
    LOADED.get_or_init(|| {
        let prefs = path()
            .and_then(|p| std::fs::read_to_string(p).ok())
            .and_then(|text| serde_json::from_str::<Prefs>(&text).ok())
            .unwrap_or_default();
        *LAST
            .lock()
            .unwrap_or_else(std::sync::PoisonError::into_inner) = Some(prefs.clone());
        prefs
    })
}

/// The preferences loaded at start, if this is a real window.
pub fn loaded() -> Option<&'static Prefs> {
    LOADED.get()
}

/// Write `s`'s preferences if they changed since the last write.
pub fn save_if_changed(s: &State) {
    if !ACTIVE.load(Ordering::Relaxed) {
        return;
    }
    let now = Prefs::of(s);
    let mut last = LAST
        .lock()
        .unwrap_or_else(std::sync::PoisonError::into_inner);
    if last.as_ref() == Some(&now) {
        return;
    }
    let Some(path) = path() else {
        return;
    };
    let written = path
        .parent()
        .map_or(Ok(()), std::fs::create_dir_all)
        .and_then(|()| {
            let text = serde_json::to_string_pretty(&now).map_err(std::io::Error::other)?;
            // Write then rename, so a crash mid-write never leaves half a file.
            let tmp = path.with_extension("json.tmp");
            std::fs::write(&tmp, text)?;
            std::fs::rename(&tmp, &path)
        });
    if written.is_ok() {
        *last = Some(now);
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn preferences_round_trip_through_json() {
        let s = State {
            theme: Preset::Ember,
            material: Material::Mica,
            font: FontChoice::Segoe,
            sound: false,
            profile: ScoreProfile::Modern,
            close_to_tray: false,
            scan_every: ScanEvery::Hours6,
            ..State::default()
        };
        let text = serde_json::to_string(&Prefs::of(&s)).unwrap();

        let mut back = State::default();
        serde_json::from_str::<Prefs>(&text)
            .unwrap()
            .apply(&mut back);
        assert_eq!(Prefs::of(&back), Prefs::of(&s));
    }

    #[test]
    fn unknown_or_missing_fields_fall_back_to_defaults() {
        let prefs: Prefs = serde_json::from_str(r#"{"theme":"neon","sound":false}"#).unwrap();
        let mut s = State::default();
        prefs.apply(&mut s);
        assert_eq!(s.theme, Preset::default());
        assert!(!s.sound);
        assert_eq!(s.scan_every, ScanEvery::default());
    }
}
