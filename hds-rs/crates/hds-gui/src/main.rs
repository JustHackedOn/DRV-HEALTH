//! Desktop entry point: a read-only Tauri window over the `hds` engine.
//!
//! Only two commands are exposed — scan the machine, or open a capture file —
//! and neither can write to a device, run a program or touch the file system
//! beyond reading the capture the user names.
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use std::path::{Path, PathBuf};

use hds_core::ScoreProfile;
use hds_gui::model::GuiScan;
use hds_gui::{
    parse_profile, run_elevated_scan_helper, scan_capture, scan_live, ELEVATED_SCAN_FLAG,
};

/// Probe the live hardware. Blocking device I/O runs off the UI thread.
#[tauri::command]
async fn scan(profile: String) -> Result<GuiScan, String> {
    tauri::async_runtime::spawn_blocking(move || scan_live(parse_profile(&profile)))
        .await
        .map_err(|error| format!("scan task failed: {error}"))?
}

/// Score a capture produced by `hds probe` (or `hds import-hds`).
#[tauri::command]
async fn load_capture(path: String, profile: String) -> Result<GuiScan, String> {
    tauri::async_runtime::spawn_blocking(move || {
        scan_capture(Path::new(&path), parse_profile(&profile))
    })
    .await
    .map_err(|error| format!("capture task failed: {error}"))?
}

fn main() {
    // The privileged run is a headless collector: no window, no webview, just
    // the scan and its result file.
    if let Some((path, profile)) = elevated_request() {
        if let Err(error) = run_elevated_scan_helper(&path, profile) {
            eprintln!("hds: elevated scan failed: {error}");
            std::process::exit(1);
        }
        return;
    }

    tauri::Builder::default()
        .invoke_handler(tauri::generate_handler![scan, load_capture])
        .run(tauri::generate_context!())
        .expect("the hds desktop window could not start");
}

/// `hds-gui --elevated-scan <path> [profile]`, as started by the window.
fn elevated_request() -> Option<(PathBuf, ScoreProfile)> {
    let mut args = std::env::args().skip(1);
    if args.next().as_deref() != Some(ELEVATED_SCAN_FLAG) {
        return None;
    }
    let path = PathBuf::from(args.next()?);
    let profile = parse_profile(&args.next().unwrap_or_else(|| "hds".to_string()));
    Some((path, profile))
}
