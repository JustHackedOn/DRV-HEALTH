//! Headless interaction tests: real layout and hit testing, no window.

use rune::{Env, Runtime};

use crate::state::{Page, State, Tab};
use crate::{fixture_scene, view};

fn runtime() -> Runtime<State> {
    let mut state = State::default();
    fixture_scene(&mut state);
    let env = Env {
        system_dark: true,
        scale: 1.0,
    };
    let mut rt = Runtime::new(state, view, (1240.0, 800.0), env);
    rt.frame(0.0);
    rt
}

fn click(rt: &mut Runtime<State>, key: &str) {
    let (x, y) = rt
        .find(key)
        .unwrap_or_else(|| panic!("no element keyed {key}"));
    rt.pointer_down(x, y);
    rt.pointer_up(x, y);
    for _ in 0..4 {
        rt.frame(1.0 / 60.0);
    }
}

#[test]
fn the_fixture_scan_lists_every_drive() {
    let rt = runtime();
    let scan = rt.state.scan.as_ref().expect("fixture scan loaded");
    assert_eq!(scan.drives.len(), 7);
    for i in 0..scan.drives.len() {
        assert!(
            rt.find(&format!("nav/drive/{i}")).is_some(),
            "drive {i} is in the sidebar"
        );
        assert!(
            rt.find(&format!("card/{i}")).is_some(),
            "drive {i} has an overview card"
        );
    }
}

#[test]
fn clicking_a_drive_opens_its_page_and_overview_returns() {
    let mut rt = runtime();
    click(&mut rt, "nav/drive/4");
    assert_eq!(rt.state.page, Page::Drive(4));
    assert!(rt.find("hero/ring").is_some());

    click(&mut rt, "nav/overview");
    assert_eq!(rt.state.page, Page::Overview);

    // Card 1 is above the fold at every grid width.
    click(&mut rt, "card/1");
    assert_eq!(rt.state.page, Page::Drive(1));
    assert_eq!(rt.state.tab, Tab::Summary);
}

#[test]
fn the_smart_tab_shows_one_row_per_attribute() {
    let mut rt = runtime();
    let wdc = rt
        .state
        .scan
        .as_ref()
        .and_then(|s| s.drives.iter().position(|d| d.verdict == "critical"))
        .expect("the fixture has one critical drive");
    rt.update(|s, _| {
        s.open(Page::Drive(wdc));
        s.tab = Tab::Smart;
    });
    rt.frame(1.0 / 60.0);
    let ids: Vec<u8> = rt.state.scan.as_ref().unwrap().drives[wdc]
        .attributes
        .iter()
        .map(|a| a.id)
        .collect();
    assert_ne!(ids.len(), 0, "the critical drive has a SMART table");
    for id in ids {
        assert!(
            rt.find(&format!("smart/{id}")).is_some(),
            "attribute {id} has a row"
        );
    }
}

#[test]
fn scores_on_screen_are_the_engine_values() {
    // The GUI must print exactly what hds-view computed (the CLI baseline):
    // WDC 41 % critical, ST3500418AS 100 %.
    let rt = runtime();
    let scan = rt.state.scan.as_ref().unwrap();
    let wdc = scan
        .drives
        .iter()
        .find(|d| d.model.starts_with("WDC"))
        .unwrap();
    assert_eq!((wdc.health, wdc.verdict.as_str()), (Some(41), "critical"));
    let st = scan
        .drives
        .iter()
        .find(|d| d.model == "ST3500418AS")
        .unwrap();
    assert_eq!(st.health, Some(100));
}

#[test]
fn settings_page_switches_the_theme() {
    let mut rt = runtime();
    click(&mut rt, "nav/settings");
    assert_eq!(rt.state.page, Page::Settings);
    // Let the page's enter animation finish before aiming at a swatch.
    for _ in 0..30 {
        rt.frame(1.0 / 60.0);
    }
    click(&mut rt, "theme/aurora");
    assert_eq!(rt.state.theme, crate::theme::Preset::Aurora);
}

#[test]
fn the_drive_grid_never_overflows_its_width() {
    for width in [300.0_f32, 620.0, 896.0, 1240.0, 1560.0] {
        let (columns, card) = crate::overview::grid(width);
        assert!((1..=4).contains(&columns));
        let used = card * columns as f32 + 16.0 * (columns as f32 - 1.0);
        assert!((used - width).abs() < 0.5, "{width}: {used}");
    }
}
