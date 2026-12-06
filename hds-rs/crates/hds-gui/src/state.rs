//! Window state and the actions that change it.
//!
//! The window never computes a score. It asks `hds-view` for a [`GuiScan`]
//! (live hardware or a capture file) on a worker thread and renders what comes
//! back; every number on screen is a field of that view model.

use std::path::{Path, PathBuf};

use hds_core::ScoreProfile;
use hds_view::model::GuiScan;
use rune::Latest;

use crate::prefs::ScanEvery;
use crate::theme::{FontChoice, Material, Preset};

/// Where the current (or next) scan reads its drives from.
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum Source {
    Live,
    Capture(PathBuf),
}

/// What the main pane shows.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Page {
    Overview,
    Drive(usize),
    Settings,
}

/// Tabs of the drive detail page.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub enum Tab {
    #[default]
    Summary,
    Smart,
    Notes,
}

impl Tab {
    pub const LABELS: [&'static str; 3] = ["Summary", "SMART attributes", "Notes & warnings"];

    pub fn index(self) -> usize {
        match self {
            Tab::Summary => 0,
            Tab::Smart => 1,
            Tab::Notes => 2,
        }
    }

    pub fn from_index(i: usize) -> Self {
        match i {
            1 => Tab::Smart,
            2 => Tab::Notes,
            _ => Tab::Summary,
        }
    }
}

pub const PROFILE_LABELS: [&str; 3] = ["HDS", "Modern", "Raw"];

pub fn profile_index(profile: ScoreProfile) -> usize {
    match profile {
        ScoreProfile::Hds => 0,
        ScoreProfile::Modern => 1,
        ScoreProfile::Raw => 2,
    }
}

pub fn profile_from_index(i: usize) -> ScoreProfile {
    match i {
        1 => ScoreProfile::Modern,
        2 => ScoreProfile::Raw,
        _ => ScoreProfile::Hds,
    }
}

/// The scan lifecycle. Only one request is ever in flight; `Latest` drops
/// answers to superseded requests.
#[derive(Debug, Default)]
pub enum Status {
    #[default]
    Idle,
    Scanning(Source),
    Failed(String),
}

/// The answer a worker sends back.
pub type ScanAnswer = (Source, Result<GuiScan, String>);

pub struct State {
    pub scan: Option<GuiScan>,
    /// Source of `scan`, re-read when the scoring profile changes.
    pub source: Option<Source>,
    pub status: Status,
    pub page: Page,
    pub tab: Tab,
    pub profile: ScoreProfile,
    pub theme: Preset,
    pub material: Material,
    pub font: FontChoice,
    /// The window has keyboard focus (Windows only draws its material then).
    pub focused: bool,
    /// Click sounds on.
    pub sound: bool,
    /// Closing the window leaves the app in the tray.
    pub close_to_tray: bool,
    /// Automatic re-scan interval.
    pub scan_every: ScanEvery,
    pub worker: Latest<ScanAnswer>,
}

impl Default for State {
    fn default() -> Self {
        Self {
            scan: None,
            source: None,
            status: Status::Idle,
            page: Page::Overview,
            tab: Tab::Summary,
            profile: ScoreProfile::Hds,
            theme: Preset::default(),
            material: Material::default(),
            font: FontChoice::default(),
            focused: true,
            sound: true,
            close_to_tray: true,
            scan_every: ScanEvery::default(),
            worker: Latest::default(),
        }
    }
}

impl State {
    pub fn busy(&self) -> bool {
        matches!(self.status, Status::Scanning(_))
    }

    /// Start a scan of `source` off the UI thread.
    pub fn request(&mut self, source: Source) {
        let profile = self.profile;
        self.status = Status::Scanning(source.clone());
        self.worker.request(source, move |source| {
            let result = run(&source, profile);
            (source, result)
        });
    }

    pub fn rescan(&mut self) {
        let source = self.source.clone().unwrap_or(Source::Live);
        self.request(source);
    }

    pub fn set_profile(&mut self, profile: ScoreProfile) {
        if self.profile == profile {
            return;
        }
        self.profile = profile;
        if let Some(source) = self.source.clone() {
            self.request(source);
        }
    }

    /// Land a finished scan. Keeps the selected drive when it is still there.
    pub fn accept(&mut self, (source, result): ScanAnswer) {
        match result {
            Ok(scan) => {
                let keep = match (self.page, &self.scan) {
                    (Page::Drive(i), Some(old)) => old
                        .drives
                        .get(i)
                        .and_then(|d| scan.drives.iter().position(|n| n.id == d.id)),
                    _ => None,
                };
                if self.page != Page::Settings {
                    self.page = keep.map_or(Page::Overview, Page::Drive);
                }
                crate::systray::reflect(&scan, source == Source::Live);
                self.scan = Some(scan);
                self.source = Some(source);
                self.status = Status::Idle;
            }
            Err(error) => self.status = Status::Failed(error),
        }
    }

    /// Load a capture synchronously (scenes and tests).
    pub fn load_now(&mut self, path: &Path) {
        let source = Source::Capture(path.to_path_buf());
        let result = run(&source, self.profile);
        self.accept((source, result));
    }

    pub fn open(&mut self, page: Page) {
        if self.page != page {
            self.page = page;
            self.tab = Tab::Summary;
        }
    }
}

fn run(source: &Source, profile: ScoreProfile) -> Result<GuiScan, String> {
    match source {
        Source::Live => hds_view::scan_live(profile),
        Source::Capture(path) => hds_view::scan_capture(path, profile),
    }
}
