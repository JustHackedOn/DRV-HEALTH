//! `hds` command-line interface.

use std::path::PathBuf;

use anyhow::{bail, Context, Result};
use clap::{Parser, Subcommand, ValueEnum};
use hds_capture::Capture;
use hds_core::{DriveIdentity, DriveSnapshot, HostInfo, ScoreProfile};
use hds_probe::Probe;
use hds_report::{snapshots_to_json, snapshots_to_text, summary_json, summary_table};
use hds_smart::{parse_raw, RawDriveData};

#[derive(Debug, Clone, Copy, ValueEnum)]
enum Profile {
    /// Numeric parity with Hard Disk Sentinel's formulas.
    Hds,
    /// NVMe/SSD-aware scoring.
    Modern,
    /// Measured values only, no derived score.
    Raw,
}

impl From<Profile> for ScoreProfile {
    fn from(value: Profile) -> Self {
        match value {
            Profile::Hds => Self::Hds,
            Profile::Modern => Self::Modern,
            Profile::Raw => Self::Raw,
        }
    }
}

#[derive(Debug, Parser)]
#[command(
    name = "hds",
    version,
    about = "HDD/SSD/NVMe health, SMART and temperature inspector",
    long_about = "Cross-platform drive health inspector. Raw SMART access needs \
                  administrator/root; without it the tool reports the missing \
                  privilege instead of guessing."
)]
struct Cli {
    /// Scoring profile.
    #[arg(long, global = true, value_enum, default_value_t = Profile::Hds)]
    profile: Profile,

    /// Emit JSON instead of text.
    #[arg(long, global = true)]
    json: bool,

    #[command(subcommand)]
    command: Command,
}

#[derive(Debug, Subcommand)]
enum Command {
    /// List drives visible to the native probe.
    List {
        /// List the drives inside a saved capture instead of live hardware.
        #[arg(long)]
        capture: Option<PathBuf>,
    },

    /// Show parsed health for a capture (or one drive from it).
    Show {
        /// Capture file created by `hds probe` or `hds import-hds`.
        #[arg(long)]
        capture: PathBuf,

        /// Stable id, model or serial substring.
        filter: Option<String>,
    },

    /// Import an existing Hard Disk Sentinel data folder.
    ImportHds {
        /// Folder containing .hdd/.hdi/.dat files.
        dir: PathBuf,

        /// Write a replayable capture JSON file.
        #[arg(long)]
        out: Option<PathBuf>,
    },

    /// One line per drive: health, performance, temperature and verdict.
    Report {
        /// Read a saved capture instead of live hardware.
        #[arg(long)]
        capture: Option<PathBuf>,

        /// Stable id, model or serial substring.
        filter: Option<String>,
    },

    /// Probe live hardware and optionally save a capture.
    Probe {
        /// Write the raw capture here for later replay.
        #[arg(long)]
        out: Option<PathBuf>,
    },
}

fn main() -> Result<()> {
    let cli = Cli::parse();
    let profile: ScoreProfile = cli.profile.into();

    match cli.command {
        Command::List { capture } => {
            let identities = match capture {
                Some(path) => Capture::load(&path)
                    .with_context(|| format!("loading capture {}", path.display()))?
                    .drives
                    .into_iter()
                    .map(|drive| drive.identity)
                    .collect::<Vec<_>>(),
                None => native_probe().enumerate().context("enumerating drives")?,
            };
            print_identities(&identities, cli.json)?;
        }

        Command::Show { capture, filter } => {
            let capture = Capture::load(&capture)
                .with_context(|| format!("loading capture {}", capture.display()))?;
            let mut snapshots = parse_capture(&capture, profile);
            if let Some(filter) = filter {
                retain_matching(&mut snapshots, &filter);
            }
            if snapshots.is_empty() {
                bail!("no drive matched");
            }
            print_snapshots(&snapshots, cli.json)?;
        }

        Command::ImportHds { dir, out } => {
            let capture = hds_capture::import_hds_dir(&dir)
                .with_context(|| format!("importing HDS folder {}", dir.display()))?;
            if let Some(path) = &out {
                capture
                    .save(path)
                    .with_context(|| format!("writing capture {}", path.display()))?;
                eprintln!("capture written: {}", path.display());
            }
            let snapshots = parse_capture(&capture, profile);
            print_snapshots(&snapshots, cli.json)?;
        }

        Command::Report { capture, filter } => {
            let mut snapshots = if let Some(path) = capture {
                let capture = Capture::load(&path)
                    .with_context(|| format!("loading capture {}", path.display()))?;
                parse_capture(&capture, profile)
            } else {
                collect_live(profile)?.1
            };
            if let Some(filter) = filter.as_deref() {
                retain_matching(&mut snapshots, filter);
            }
            if snapshots.is_empty() {
                bail!("no drive matched");
            }
            if cli.json {
                println!("{}", summary_json(&snapshots, hds_score::ENGINE_VERSION)?);
            } else {
                print!("{}", summary_table(&snapshots));
            }
        }

        Command::Probe { out } => {
            let (capture, snapshots) = collect_live(profile)?;

            if let Some(path) = &out {
                capture
                    .save(path)
                    .with_context(|| format!("writing capture {}", path.display()))?;
                eprintln!("capture written: {}", path.display());
            }
            print_snapshots(&snapshots, cli.json)?;
        }
    }

    Ok(())
}

/// Probe every drive once. Failures become warnings on the snapshot, so one
/// unreadable disk never hides the others.
fn collect_live(profile: ScoreProfile) -> Result<(Capture, Vec<DriveSnapshot>)> {
    let probe = native_probe();
    // `HostInfo::current` cannot know the rights; record what the probe has,
    // so a capture opened later says whether its SMART reads were privileged.
    let mut host = HostInfo::current();
    host.elevated = probe.is_elevated();
    let identities = probe.enumerate().context("enumerating drives")?;
    let mut capture = Capture::new(host.clone());
    let mut snapshots = Vec::with_capacity(identities.len());

    for identity in identities {
        match probe.probe(&identity) {
            Ok(raw) => {
                let mut snapshot = parse_raw(&raw, host.clone());
                hds_score::score_snapshot(&mut snapshot, profile);
                capture.push(raw);
                snapshots.push(snapshot);
            }
            Err(error) => {
                let mut snapshot = DriveSnapshot::new(identity, host.clone());
                snapshot.add_warning(hds_core::Warning::error("probe_failed", format!("{error}")));
                hds_score::score_snapshot(&mut snapshot, profile);
                snapshots.push(snapshot);
            }
        }
    }

    Ok((capture, snapshots))
}

fn retain_matching(snapshots: &mut Vec<DriveSnapshot>, filter: &str) {
    let needle = filter.to_ascii_lowercase();
    snapshots.retain(|snapshot| {
        let identity = &snapshot.identity;
        identity.stable_id.to_ascii_lowercase().contains(&needle)
            || identity.model.to_ascii_lowercase().contains(&needle)
            || identity
                .serial
                .as_deref()
                .is_some_and(|serial| serial.to_ascii_lowercase().contains(&needle))
    });
}

fn parse_capture(capture: &Capture, profile: ScoreProfile) -> Vec<DriveSnapshot> {
    capture
        .drives
        .iter()
        .map(|drive: &RawDriveData| {
            let mut snapshot = parse_raw(drive, capture.host.clone());
            hds_score::score_snapshot(&mut snapshot, profile);
            snapshot
        })
        .collect()
}

fn print_identities(identities: &[DriveIdentity], json: bool) -> Result<()> {
    if json {
        println!("{}", serde_json::to_string_pretty(identities)?);
        return Ok(());
    }
    if identities.is_empty() {
        println!("no drives found");
        return Ok(());
    }
    for identity in identities {
        println!(
            "{:<10} {:<40} {:<16} {}",
            identity.bus.as_str(),
            identity.model,
            identity.serial.as_deref().unwrap_or("-"),
            identity.stable_id
        );
    }
    Ok(())
}

fn print_snapshots(snapshots: &[DriveSnapshot], json: bool) -> Result<()> {
    if json {
        println!("{}", snapshots_to_json(snapshots)?);
    } else {
        print!("{}", snapshots_to_text(snapshots));
    }
    Ok(())
}

#[cfg(windows)]
fn native_probe() -> Box<dyn Probe> {
    Box::new(hds_probe_windows::WindowsProbe::new())
}

#[cfg(target_os = "linux")]
fn native_probe() -> Box<dyn Probe> {
    Box::new(hds_probe_linux::LinuxProbe::new())
}

#[cfg(target_os = "macos")]
fn native_probe() -> Box<dyn Probe> {
    Box::new(hds_probe_macos::MacOsProbe::new())
}

#[cfg(not(any(windows, target_os = "linux", target_os = "macos")))]
fn native_probe() -> Box<dyn Probe> {
    Box::new(hds_probe::MockProbe::default())
}
