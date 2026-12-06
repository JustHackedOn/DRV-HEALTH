//! Settings page: theme preset, window material, font and scoring profile.

use rune::{col, el, row, text, El, Tx};
use rune_kit::SegmentedControl;

use crate::state::{self, State};
use crate::theme::{ty, FontChoice, Look, Material, Preset};
use crate::widgets::{caps, card, heading};

const GAP: f32 = 14.0;

pub fn view(s: &State, l: &Look, width: f32) -> El {
    col()
        .w_full()
        .gap(20.0)
        .child(
            col()
                .gap(4.0)
                .child(text("Appearance & settings").font(ty::H1).color(l.text))
                .child(
                    text("Changes apply at once and are remembered next time. Scores never depend on how the window looks.")
                        .font(ty::SMALL)
                        .color(l.muted),
                ),
        )
        .child(themes(s, l, width))
        .child(
            row()
                .w_full()
                .gap(16.0)
                .flex_wrap()
                .child(material(s, l).grow(1.0).min_w(320.0))
                .child(font(s, l).grow(1.0).min_w(320.0))
                .child(sounds(s, l).grow(1.0).min_w(320.0)),
        )
        .child(
            row()
                .w_full()
                .gap(16.0)
                .flex_wrap()
                .child(background(s, l).grow(1.0).min_w(320.0))
                .child(profile(s, l).grow(1.0).min_w(320.0)),
        )
        .child(crate::support::card(l))
}

fn themes(s: &State, l: &Look, width: f32) -> El {
    // Theme tiles in rows of 3 (2 when narrow), each an explicit width.
    let inner = width - 36.0;
    let columns: usize = if inner >= 720.0 { 3 } else { 2 };
    let tile_w = (inner - GAP * (columns as f32 - 1.0)) / columns as f32;
    let mut grid = col().w_full().gap(GAP);
    for chunk in Preset::ALL.chunks(columns) {
        let mut line = row().w_full().gap(GAP);
        for &p in chunk {
            line = line.child(swatch(l, p, s.theme == p).w(tile_w));
        }
        grid = grid.child(line);
    }
    card(l)
        .child(heading(l, "Theme", None))
        .child(caps(l, "Six presets · five dark, one light"))
        .child(grid)
}

fn swatch(l: &Look, p: Preset, active: bool) -> El {
    let (a, b) = p.accents();
    let page = p.page();
    let ink = if p.is_dark() {
        rune::Color::WHITE
    } else {
        rune::Color::BLACK
    };
    // A miniature window: page colour, a glowing accent blob and two glass bars.
    let preview = el()
        .w_full()
        .h(78.0)
        .radius(10.0)
        .fill(page)
        .radial_gradient(
            [0.78, 0.15],
            [150.0, 90.0],
            [
                (0.0, a.alpha(0.55)),
                (0.6, b.alpha(0.18)),
                (1.0, b.alpha(0.0)),
            ],
        )
        .border(1.0, ink.alpha(0.10))
        .clip_rounded(10.0)
        .child(
            col()
                .absolute(12.0, 14.0)
                .gap(7.0)
                .child(el().size(64.0, 8.0).radius(4.0).fill(ink.alpha(0.55)))
                .child(el().size(96.0, 6.0).radius(3.0).fill(ink.alpha(0.18)))
                .child(
                    el().size(44.0, 14.0)
                        .radius(7.0)
                        .mt(6.0)
                        .fill(a)
                        .linear_gradient(std::f32::consts::FRAC_PI_2, [(0.0, a), (1.0, b)]),
                ),
        );
    col()
        .key(format!("theme/{}", p.name().to_lowercase()))
        .role("radio")
        .checked(active)
        .focusable(true)
        .label(format!("{} theme", p.name()))
        .gap(10.0)
        .padding(10.0)
        .radius(14.0)
        .fill(if active {
            a.alpha(0.10)
        } else {
            l.hover.alpha(0.0)
        })
        .border(
            if active { 1.5 } else { 1.0 },
            if active { a.alpha(0.75) } else { l.card_border },
        )
        .hover_border(a.alpha(0.55))
        .on_press(move |s: &mut State| {
            if s.theme != p {
                crate::sound::play(crate::sound::Sound::Toggle);
            }
            s.theme = p;
        })
        .child(preview)
        .child(
            row()
                .w_full()
                .items_center()
                .justify_between()
                .child(
                    col()
                        .gap(1.0)
                        .shrink()
                        .child(text(p.name()).font(ty::BODY_STRONG).color(l.text))
                        .child(text(p.blurb()).font(ty::SMALL).color(l.faint).truncate()),
                )
                .child(if active {
                    el().size(10.0, 10.0)
                        .radius(5.0)
                        .fill(a)
                        .shadow(0.0, 10.0, a.alpha(0.8))
                } else {
                    el()
                }),
        )
}

fn material(s: &State, l: &Look) -> El {
    let pick = SegmentedControl::new(&Material::LABELS, Some(s.material.index()))
        .width(None)
        .label("Window material")
        .on_pick(|s: &mut State, i, tx: &mut Tx| {
            let m = Material::ALL[i.min(Material::ALL.len() - 1)];
            crate::sound::play(crate::sound::Sound::Toggle);
            s.material = m;
            tx.set_window_backdrop(m.backdrop());
        });
    card(l)
        .child(heading(l, "Glass", None))
        .child(
            text("Acrylic frosts the desktop behind the window; Mica tints it with your wallpaper. Windows 11 draws either only while the window is in front.")
                .font(ty::SMALL)
                .color(l.muted)
                .wrap(),
        )
        .child(pick.build(&l.k))
}

fn font(s: &State, l: &Look) -> El {
    let pick = SegmentedControl::new(&FontChoice::LABELS, Some(s.font.index()))
        .width(None)
        .label("Font")
        .on_pick(|s: &mut State, i, tx: &mut Tx| {
            let f = FontChoice::ALL[i.min(FontChoice::ALL.len() - 1)];
            crate::sound::play(crate::sound::Sound::Toggle);
            s.font = f;
            let (sans, mono) = f.families();
            tx.set_font_families(sans, mono);
        });
    card(l)
        .child(heading(l, "Typeface", None))
        .child(
            text("Inter is built in and tuned for screens; Segoe UI Variable matches Windows 11. Numbers always use tabular figures.")
                .font(ty::SMALL)
                .color(l.muted)
                .wrap(),
        )
        .child(pick.build(&l.k))
}

fn sounds(s: &State, l: &Look) -> El {
    let pick = SegmentedControl::new(&["On", "Off"], Some(usize::from(!s.sound)))
        .width(None)
        .label("Click sounds")
        .on_pick(|s: &mut State, i, _| {
            s.sound = i == 0;
            crate::sound::set_enabled(s.sound);
            crate::sound::play(crate::sound::Sound::Select);
        });
    card(l)
        .child(heading(l, "Click sounds", None))
        .child(
            text("Short haptic-style ticks on every press, generated in the app. PCs have no haptic motor, so the feedback is audible.")
                .font(ty::SMALL)
                .color(l.muted)
                .wrap(),
        )
        .child(pick.build(&l.k))
}

fn background(s: &State, l: &Look) -> El {
    use crate::prefs::ScanEvery;
    let close = SegmentedControl::new(
        &["Keep in tray", "Quit"],
        Some(usize::from(!s.close_to_tray)),
    )
    .width(None)
    .label("When the window closes")
    .on_pick(|s: &mut State, i, _| {
        crate::sound::play(crate::sound::Sound::Select);
        s.close_to_tray = i == 0;
    });
    let every = SegmentedControl::new(&ScanEvery::LABELS, Some(s.scan_every.index()))
        .width(None)
        .label("Automatic scan")
        .on_pick(|s: &mut State, i, _| {
            crate::sound::play(crate::sound::Sound::Select);
            s.scan_every = ScanEvery::ALL[i.min(ScanEvery::ALL.len() - 1)];
        });
    card(l)
        .child(heading(l, "Background & tray", None))
        .child(
            text("Rust-DRV can stay in the notification area and re-scan this machine on its own. The tray icon turns red when a drive reads warning or critical; hover it for a summary.")
                .font(ty::SMALL)
                .color(l.muted)
                .wrap(),
        )
        .child(caps(l, "When the window closes"))
        .child(close.build(&l.k))
        .child(caps(l, "Automatic scan"))
        .child(every.build(&l.k))
}

fn profile(s: &State, l: &Look) -> El {
    let pick = SegmentedControl::new(
        &state::PROFILE_LABELS,
        Some(state::profile_index(s.profile)),
    )
    .fit()
    .label("Scoring profile")
    .on_pick(|s: &mut State, i, _| {
        crate::sound::play(crate::sound::Sound::Select);
        s.set_profile(state::profile_from_index(i));
    });
    card(l)
        .child(heading(l, "Scoring profile", None))
        .child(
            text("HDS reproduces Hard Disk Sentinel 5.30.8. Modern and Raw re-score the same data; changing it re-reads the current source.")
                .font(ty::SMALL)
                .color(l.muted)
                .wrap(),
        )
        .child(row().child(pick.build(&l.k)))
}
