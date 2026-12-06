//! Notification-area icon and background scans.
//!
//! The icon is a small health ring: cyan while every drive is fine, red as
//! soon as one reads warning or critical. Its tooltip summarises the last
//! scan. Closing the window can leave the app here ("close to tray"), and a
//! scheduler thread re-scans this machine on the chosen interval, while the
//! window is open or hidden alike. Scans stay read-only, as everywhere else.

use std::sync::atomic::{AtomicBool, AtomicU32, AtomicU8, Ordering};
use std::sync::{Mutex, PoisonError};
use std::time::{Duration, Instant};

use hds_view::model::GuiScan;
use rune::{AppHandle, Tray, TrayEvent, TrayIcon, TrayItem, TraySpec};

use crate::prefs::ScanEvery;
use crate::state::{self, Source, State};

static TRAY: Mutex<Option<Tray>> = Mutex::new(None);
/// Mirrors of the window state the tray thread needs without the UI thread.
static SCAN_EVERY: AtomicU32 = AtomicU32::new(0);
static PROFILE: AtomicU8 = AtomicU8::new(0);
static CLOSE_TO_TRAY: AtomicBool = AtomicBool::new(true);
static LIVE_SOURCE: AtomicBool = AtomicBool::new(true);
static SCANNING: AtomicBool = AtomicBool::new(false);
static LAST_SCAN: Mutex<Option<Instant>> = Mutex::new(None);
/// The last tooltip and alert state shown, to skip redundant updates.
static SHOWN: Mutex<Option<(String, bool)>> = Mutex::new(None);

fn with_tray(f: impl FnOnce(&Tray)) {
    if let Some(tray) = TRAY.lock().unwrap_or_else(PoisonError::into_inner).as_ref() {
        f(tray);
    }
}

/// Whether a tray icon is up (so closing the window may hide to it).
pub fn present() -> bool {
    TRAY.lock()
        .unwrap_or_else(PoisonError::into_inner)
        .is_some()
}

/// Put the icon up and start the scheduler. Call once for a real window.
pub fn start(handle: &AppHandle<State>, s: &State) {
    sync(s);
    let events = handle.clone();
    let spec = TraySpec::new("dev.rust-drv", "Rust-DRV", icon(false))
        .tooltip("Rust-DRV — starting…")
        .menu(menu());
    match Tray::new(spec, move |event| on_event(&events, event)) {
        Ok(tray) => *TRAY.lock().unwrap_or_else(PoisonError::into_inner) = Some(tray),
        Err(error) => eprintln!("hds: no tray icon: {error}"),
    }

    let scheduler = handle.clone();
    std::thread::spawn(move || loop {
        std::thread::sleep(Duration::from_secs(20));
        let minutes = SCAN_EVERY.load(Ordering::Relaxed);
        if minutes == 0 || !LIVE_SOURCE.load(Ordering::Relaxed) {
            continue;
        }
        let due = LAST_SCAN
            .lock()
            .unwrap_or_else(PoisonError::into_inner)
            .is_none_or(|t| t.elapsed() >= Duration::from_secs(u64::from(minutes) * 60));
        if due {
            scan_in_background(&scheduler);
        }
    });
}

/// Take the icon down (before the process exits).
pub fn stop() {
    drop(TRAY.lock().unwrap_or_else(PoisonError::into_inner).take());
}

fn on_event(handle: &AppHandle<State>, event: TrayEvent) {
    match event {
        TrayEvent::Activate { .. } => handle.open(),
        TrayEvent::Menu(id) => match id.as_str() {
            "open" => handle.open(),
            "scan" => scan_in_background(handle),
            "close_to_tray" => {
                let next = !CLOSE_TO_TRAY.load(Ordering::Relaxed);
                CLOSE_TO_TRAY.store(next, Ordering::Relaxed);
                handle.update(move |s, _| s.close_to_tray = next);
                with_tray(|t| t.set_menu(menu()));
            }
            "quit" => {
                stop();
                handle.quit();
            }
            other => {
                if let Some(every) = other
                    .strip_prefix("every/")
                    .and_then(|i| i.parse::<usize>().ok())
                    .and_then(|i| ScanEvery::ALL.get(i).copied())
                {
                    SCAN_EVERY.store(every.minutes(), Ordering::Relaxed);
                    handle.update(move |s, _| s.scan_every = every);
                    with_tray(|t| t.set_menu(menu()));
                }
            }
        },
        _ => {}
    }
}

fn menu() -> Vec<TrayItem> {
    let every = SCAN_EVERY.load(Ordering::Relaxed);
    let mut items = vec![
        TrayItem::action("open", "Open Rust-DRV"),
        TrayItem::action("scan", "Scan now").enabled(!SCANNING.load(Ordering::Relaxed)),
        TrayItem::Separator,
    ];
    for (i, e) in ScanEvery::ALL.iter().enumerate() {
        let label = match e {
            ScanEvery::Off => "Auto-scan: off".to_string(),
            _ => format!("Auto-scan every {}", ScanEvery::LABELS[i]),
        };
        items.push(TrayItem::check(
            format!("every/{i}"),
            label,
            e.minutes() == every,
        ));
    }
    items.push(TrayItem::Separator);
    items.push(TrayItem::check(
        "close_to_tray",
        "Keep running when closed",
        CLOSE_TO_TRAY.load(Ordering::Relaxed),
    ));
    items.push(TrayItem::action("quit", "Quit"));
    items
}

/// Mirror the window's settings for the tray thread; refreshes the menu when
/// they changed.
pub fn sync(s: &State) {
    let every = s.scan_every.minutes();
    let profile = state::profile_index(s.profile) as u8;
    let live = matches!(s.source, None | Some(Source::Live));
    let changed = SCAN_EVERY.swap(every, Ordering::Relaxed) != every
        || CLOSE_TO_TRAY.swap(s.close_to_tray, Ordering::Relaxed) != s.close_to_tray;
    PROFILE.store(profile, Ordering::Relaxed);
    LIVE_SOURCE.store(live, Ordering::Relaxed);
    if changed {
        with_tray(|t| t.set_menu(menu()));
    }
}

/// Scan this machine on a worker thread and hand the result to the window
/// (which applies it even while hidden). At most one runs at a time.
pub fn scan_in_background(handle: &AppHandle<State>) {
    if SCANNING.swap(true, Ordering::Relaxed) {
        return;
    }
    with_tray(|t| {
        t.set_menu(menu());
        t.set_tooltip("Rust-DRV — scanning…");
    });
    let handle = handle.clone();
    std::thread::spawn(move || {
        let profile = state::profile_from_index(usize::from(PROFILE.load(Ordering::Relaxed)));
        let result = hds_view::scan_live(profile);
        SCANNING.store(false, Ordering::Relaxed);
        if let Err(error) = &result {
            with_tray(|t| t.set_tooltip(format!("Rust-DRV — scan failed: {error}")));
        }
        handle.update(move |s, _| {
            // A capture on screen, or a scan the user started, wins.
            if !s.busy() && matches!(s.source, None | Some(Source::Live)) {
                s.accept((Source::Live, result));
            }
        });
        with_tray(|t| t.set_menu(menu()));
    });
}

/// Show a finished scan on the icon: tooltip summary and alert colour.
pub fn reflect(scan: &GuiScan, live: bool) {
    if live {
        *LAST_SCAN.lock().unwrap_or_else(PoisonError::into_inner) = Some(Instant::now());
    }
    let (tip, alert) = summary(scan);
    let mut shown = SHOWN.lock().unwrap_or_else(PoisonError::into_inner);
    if shown.as_ref() == Some(&(tip.clone(), alert)) {
        return;
    }
    with_tray(|t| {
        t.set_tooltip(tip.clone());
        if let Err(error) = t.set_icon(icon(alert)) {
            eprintln!("hds: tray icon update failed: {error}");
        }
    });
    *shown = Some((tip, alert));
}

/// `("Rust-DRV — 3 drives · all healthy", false)`.
pub fn summary(scan: &GuiScan) -> (String, bool) {
    let count = |v: &str| scan.drives.iter().filter(|d| d.verdict == v).count();
    let (critical, warning, healthy) = (count("critical"), count("warning"), count("healthy"));
    let n = scan.drives.len();
    let drives = if n == 1 {
        "1 drive".to_string()
    } else {
        format!("{n} drives")
    };
    let state = if critical + warning > 0 {
        let mut parts = Vec::new();
        if critical > 0 {
            parts.push(format!("{critical} critical"));
        }
        if warning > 0 {
            parts.push(format!("{warning} warning"));
        }
        parts.join(", ")
    } else if n > 0 && healthy == n {
        "all healthy".to_string()
    } else if healthy > 0 {
        format!("{healthy} healthy, {} not scored", n - healthy)
    } else {
        "no health score".to_string()
    };
    // Windows cuts tooltips at 127 characters.
    let mut tip = format!("Rust-DRV — {drives} · {state}");
    if tip.chars().count() > 120 {
        tip = tip.chars().take(120).collect();
    }
    (tip, critical + warning > 0)
}

/// The logo as a 32×32 tray bitmap: accent gradient normally, red on alert.
fn icon(alert: bool) -> TrayIcon {
    let pixels = if alert {
        crate::logo::TRAY_ALERT
    } else {
        crate::logo::TRAY_OK
    };
    TrayIcon::rgba(32, 32, pixels.to_vec())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn the_fixture_summary_names_the_bad_drive() {
        let mut s = State::default();
        crate::fixture_scene(&mut s);
        let (tip, alert) = summary(s.scan.as_ref().unwrap());
        assert!(alert);
        assert!(
            tip.starts_with("Rust-DRV") && tip.contains("7 drives") && tip.contains("1 critical"),
            "{tip}"
        );
        assert!(tip.chars().count() <= 127);
    }

    #[test]
    fn the_icon_is_a_valid_bitmap() {
        // Validated again by Tray::new; this keeps the size honest.
        let _ = icon(false);
        let _ = icon(true);
    }
}
