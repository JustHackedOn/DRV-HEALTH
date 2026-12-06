//! Desktop entry point: a native, GPU-rendered (Rune) window over the `hds`
//! engine.
//!
//! The window is read-only. It can scan this machine or open a capture file;
//! it never writes to a device, runs another program (except the Linux polkit
//! collector, which is this same binary) or touches files beyond the capture
//! the user picks.
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]
#![forbid(unsafe_code)]

mod drive;
mod elevate;
mod logo;
mod overview;
mod prefs;
mod settings;
mod sidebar;
mod smart;
mod sound;
mod state;
mod support;
mod systray;
mod theme;
mod widgets;

#[cfg(test)]
mod tests;

use std::path::{Path, PathBuf};

use hds_core::ScoreProfile;
use hds_view::{parse_profile, run_elevated_scan_helper, ELEVATED_SCAN_FLAG};
use rune::{col, row, text, App, AppSpec, Cx, El, ScrollSpec, Tx, WindowOptions};

use state::{Page, Source, State};
use theme::{ty, Look, Material, Preset};

/// Space around the page content.
const PAD_X: f32 = 36.0;
/// Widest the page content grows on very large or maximized windows; past
/// this it stays centred instead of stretching lines across the screen.
const CONTENT_MAX: f32 = 1560.0;

/// Width of the page content for a window `window_w` points wide.
fn content_width(window_w: f32) -> f32 {
    (window_w - sidebar::WIDTH - 2.0 * PAD_X).clamp(300.0, CONTENT_MAX)
}

fn view(s: &State, cx: &mut Cx<State>) -> El {
    // Windows draws its material only for the foreground window; elsewhere
    // (and with "Solid") the window stays opaque.
    let glass = s.focused && s.material != Material::Off && cx.window_backdrop().is_active();
    let l = Look::new(s.theme, glass);
    let (win_w, win_h) = cx.window_size();
    let width = content_width(win_w);
    let content = match (s.page, &s.scan) {
        (Page::Drive(i), Some(scan)) if i < scan.drives.len() => {
            drive::view(s, &l, &scan.drives[i])
        }
        (Page::Settings, _) => settings::view(s, &l, width),
        _ => overview::view(s, &l, width),
    };
    let main = col()
        .key("main")
        .grow(1.0)
        .h_full()
        .min_h(0.0)
        .min_w(0.0)
        .scroll(ScrollSpec::default())
        .child(
            row()
                .w_full()
                .justify_center()
                .px(PAD_X)
                .pt(30.0)
                .pb(40.0)
                .child(col().w(width).min_w(0.0).child(content)),
        );
    let mut root = row()
        .key("root")
        .w_full()
        .h_full()
        .fill(l.window_fill())
        .accepts_extensions(&["json"])
        .on_drop_files(|s: &mut State, paths: &[PathBuf], _: &mut Tx| {
            if let Some(path) = paths.first() {
                s.request(Source::Capture(path.clone()));
            }
        })
        .child(l.ambient(win_w, win_h))
        .child(sidebar::view(s, &l))
        .child(main);
    if s.busy() && s.scan.is_some() {
        root = root.child(
            l.glass(row(), 999.0)
                .absolute(win_w - 160.0, 16.0)
                .px(14.0)
                .py(7.0)
                .child(text("Refreshing…").font(ty::SMALL_STRONG).color(l.muted)),
        );
    }
    root
}

/// Fixture capture for headless scenes: the same HDS folder the tests use.
fn fixture_scene(s: &mut State) {
    // Unique temp file per call: tests load the fixture from several threads.
    static NEXT: std::sync::atomic::AtomicUsize = std::sync::atomic::AtomicUsize::new(0);
    let dir = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../fixtures/hds");
    let Ok(capture) = hds_capture::import_hds_dir(&dir) else {
        return;
    };
    let n = NEXT.fetch_add(1, std::sync::atomic::Ordering::Relaxed);
    let path = std::env::temp_dir().join(format!("hds-gui-scene-{}-{n}.json", std::process::id()));
    if capture.save(&path).is_ok() {
        s.load_now(&path);
        let _ = std::fs::remove_file(&path);
    }
}

fn worst_drive(s: &State) -> usize {
    s.scan
        .as_ref()
        .and_then(|scan| scan.drives.iter().position(|d| d.verdict == "critical"))
        .unwrap_or(0)
}

/// A named state the headless tooling can render (`--scene <name>`).
type Scene = (&'static str, fn(&mut State));

const SCENES: &[Scene] = &[
    ("empty", |_| {}),
    // A real, unprivileged scan of this machine (what a debug build sees).
    ("live-limited", |s| {
        let result = hds_view::scan_live(s.profile);
        s.accept((Source::Live, result));
        s.page = Page::Drive(0);
    }),
    ("overview", fixture_scene),
    ("overview-light", |s| {
        fixture_scene(s);
        s.theme = Preset::Daylight;
    }),
    ("overview-aurora", |s| {
        fixture_scene(s);
        s.theme = Preset::Aurora;
    }),
    ("overview-ember", |s| {
        fixture_scene(s);
        s.theme = Preset::Ember;
    }),
    ("overview-obsidian", |s| {
        fixture_scene(s);
        s.theme = Preset::Obsidian;
    }),
    ("overview-emerald", |s| {
        fixture_scene(s);
        s.theme = Preset::Emerald;
    }),
    ("settings", |s| {
        fixture_scene(s);
        s.page = Page::Settings;
    }),
    ("drive", |s| {
        fixture_scene(s);
        s.page = Page::Drive(worst_drive(s));
    }),
    ("smart", |s| {
        fixture_scene(s);
        s.page = Page::Drive(worst_drive(s));
        s.tab = state::Tab::Smart;
    }),
    ("notes", |s| {
        fixture_scene(s);
        s.page = Page::Drive(0);
        s.tab = state::Tab::Notes;
    }),
    ("drive-light", |s| {
        fixture_scene(s);
        s.theme = Preset::Daylight;
        s.page = Page::Drive(worst_drive(s));
    }),
];

/// Initial state: the defaults plus the saved preferences of a real window.
fn init_state() -> State {
    let mut s = State::default();
    if let Some(p) = prefs::loaded() {
        p.apply(&mut s);
    }
    s
}

/// Runs headless (snapshots, scenes, scripted runs): no preferences, no tray.
fn headless_run() -> bool {
    std::env::args().any(|a| {
        matches!(
            a.as_str(),
            "--snap"
                | "--scene"
                | "--tree"
                | "--script"
                | "--list-scenes"
                | "--trace"
                | "--strip"
                | "--video"
                | "--html"
        )
    })
}

/// `--capture <path>` (or `HDS_CAPTURE`) opens a capture at start instead of
/// scanning the hardware.
fn startup_capture() -> Option<PathBuf> {
    let args = rune::extra_args();
    if let Some(i) = args.iter().position(|a| a == "--capture") {
        return args.get(i + 1).map(PathBuf::from);
    }
    std::env::var_os("HDS_CAPTURE").map(PathBuf::from)
}

/// `rust-drv --elevated-scan <path> [profile]`, as started by the window.
fn elevated_request() -> Option<(PathBuf, ScoreProfile)> {
    let mut args = std::env::args().skip(1);
    if args.next().as_deref() != Some(ELEVATED_SCAN_FLAG) {
        return None;
    }
    let path = PathBuf::from(args.next()?);
    let profile = parse_profile(&args.next().unwrap_or_else(|| "hds".to_string()));
    Some((path, profile))
}

fn main() {
    // The privileged run is a headless collector: no window, just the scan
    // and its result file.
    if let Some((path, profile)) = elevated_request() {
        if let Err(error) = run_elevated_scan_helper(&path, profile) {
            eprintln!("hds: elevated scan failed: {error}");
            std::process::exit(1);
        }
        return;
    }

    let real_window = !headless_run();
    if real_window {
        // Loads the saved preferences and turns on saving them.
        let _ = prefs::load();
    }
    let mut spec = AppSpec::new("Rust-DRV", (1240.0, 800.0), init_state, view);
    spec.scenes = SCENES;
    spec.min_size = Some((980.0, 640.0));
    let start = init_state();
    spec.families = start.font.families();
    sound::set_enabled(start.sound);
    spec.setup = Some(|s: &mut State, waker| s.worker.set_waker(waker));
    spec.poll = Some(|s: &mut State, _, tx: &mut Tx| {
        prefs::save_if_changed(s);
        systray::sync(s);
        let Some(answer) = s.worker.take() else {
            return false;
        };
        let first = s.scan.is_none();
        s.accept(answer);
        if first {
            tx.instant();
        }
        true
    });
    let app = App::new(spec)
        .window_options(WindowOptions {
            transparent: true,
            ..WindowOptions::default()
        })
        .window_backdrop(start.material.backdrop())
        .on_focus(|s: &mut State, focused, _| s.focused = focused)
        // Closing hides to the tray when that is on and an icon is up.
        .keep_running()
        .on_close(|s: &mut State, tx: &mut Tx| {
            if !(s.close_to_tray && systray::present()) {
                systray::stop();
                tx.quit();
            }
        });
    let handle = app.handle();
    let tray_handle = app.handle();
    app.on_ready(move |_| {
        sound::warm();
        if real_window {
            let h = tray_handle.clone();
            tray_handle.update(move |s, _| systray::start(&h, s));
        }
        handle.update(|s, _| {
            if s.scan.is_some() || s.busy() {
                return;
            }
            match startup_capture() {
                Some(path) => s.request(Source::Capture(path)),
                None => s.request(Source::Live),
            }
        });
    })
    .run();
    systray::stop();
}
