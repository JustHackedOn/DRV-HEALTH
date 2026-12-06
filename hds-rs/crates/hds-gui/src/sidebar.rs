//! Left rail: brand, host, drive list, settings and the scan controls.

use rune::{col, el, row, text, El, FileDialogOptions, ScrollSpec, Tx};
use rune_kit::{Button, ButtonVariant, Spinner};

use crate::state::{self, Page, Source, State};
use crate::theme::{ty, Look};
use crate::widgets::{caps, percent, primary_button, ring};

pub const WIDTH: f32 = 272.0;

pub fn view(s: &State, l: &Look) -> El {
    col()
        .key("rail")
        .w(WIDTH)
        .h_full()
        .min_h(0.0)
        .fill(l.rail_fill())
        .backdrop_blur(32.0)
        .border_sides([0.0, 1.0, 0.0, 0.0], l.card_border)
        .child(brand(l))
        .child(host(s, l))
        .child(drives(s, l))
        .child(controls(s, l))
}

fn brand(l: &Look) -> El {
    let mark = crate::logo::mark(l, 36.0);
    row()
        .px(18.0)
        .pt(20.0)
        .pb(14.0)
        .gap(10.0)
        .items_center()
        .child(mark)
        .child(
            col()
                .gap(1.0)
                .child(
                    text("Rust-DRV")
                        .font(ty::H2)
                        .color(l.text)
                        .text_gradient(rune::Gradient::linear(
                            std::f32::consts::FRAC_PI_2,
                            [(0.0, l.text), (1.0, l.accent)],
                        )),
                )
                .child(text("Drive health · SMART").font(ty::SMALL).color(l.faint)),
        )
}

fn host(s: &State, l: &Look) -> El {
    let Some(scan) = &s.scan else {
        return el();
    };
    let fallback = if scan.source.kind == "live" {
        "this machine"
    } else {
        "captured host"
    };
    let name = scan
        .host
        .hostname
        .clone()
        .unwrap_or_else(|| fallback.to_string());
    let (label, color) = if scan.host.elevated {
        ("admin", l.good)
    } else {
        ("limited", l.warn)
    };
    l.glass(row(), 10.0)
        .shadow(0.0, 0.0, rune::Color::TRANSPARENT)
        .mx(12.0)
        .mb(8.0)
        .px(12.0)
        .py(9.0)
        .items_center()
        .justify_between()
        .child(
            col()
                .shrink()
                .gap(1.0)
                .child(text(name).font(ty::SMALL_STRONG).color(l.text).truncate())
                .child(
                    text(format!("{} · {}", scan.host.os, scan.host.arch))
                        .font(ty::SMALL)
                        .color(l.faint),
                ),
        )
        .child(text(label).font(ty::CAPS).color(color))
}

fn nav_item(l: &Look, key: String, active: bool, page: Page, body: El) -> El {
    row()
        .key(key)
        .role("tab")
        .checked(active)
        .focusable(true)
        .w_full()
        .px(10.0)
        .py(8.0)
        .gap(10.0)
        .radius(10.0)
        .items_center()
        .fill(if active {
            l.accent.alpha(if l.dark { 0.13 } else { 0.10 })
        } else {
            rune::Color::TRANSPARENT
        })
        .border(
            1.0,
            if active {
                l.accent.alpha(0.28)
            } else {
                rune::Color::TRANSPARENT
            },
        )
        .hover_fill(if active { l.accent.alpha(0.18) } else { l.hover })
        .on_press(move |s: &mut State| {
            if s.page != page {
                crate::sound::play(crate::sound::Sound::Select);
            }
            s.open(page);
        })
        .child(body)
}

fn icon_label(l: &Look, icon: &str, label: &str, active: bool) -> El {
    let tile = col().size(28.0, 28.0).radius(8.0).center();
    let tile = if active {
        l.accent_fill(tile)
    } else {
        tile.fill(l.track)
    };
    row()
        .gap(10.0)
        .items_center()
        .child(tile.child(text(icon).font(ty::BODY).color(if active {
            rune::Color::WHITE
        } else {
            l.muted
        })))
        .child(text(label).font(ty::BODY_STRONG).color(l.text))
}

fn drives(s: &State, l: &Look) -> El {
    let mut list = col().w_full().gap(2.0).px(10.0);
    let overview_active = s.page == Page::Overview;
    list = list.child(nav_item(
        l,
        "nav/overview".into(),
        overview_active,
        Page::Overview,
        icon_label(l, "▦", "Overview", overview_active),
    ));
    list = list.child(nav_item(
        l,
        "nav/settings".into(),
        s.page == Page::Settings,
        Page::Settings,
        icon_label(l, "⚙", "Appearance & settings", s.page == Page::Settings),
    ));

    if let Some(scan) = &s.scan {
        list = list.child(
            caps(l, &format!("Drives · {}", scan.drives.len()))
                .mt(14.0)
                .mb(4.0)
                .px(10.0),
        );
        for (i, d) in scan.drives.iter().enumerate() {
            let color = l.verdict(&d.verdict);
            let body = row()
                .w_full()
                .gap(10.0)
                .items_center()
                .child(ring(
                    l,
                    &format!("nav/ring/{i}"),
                    30.0,
                    3.0,
                    d.health,
                    color,
                ))
                .child(
                    col()
                        .shrink()
                        .grow(1.0)
                        .gap(1.0)
                        .child(
                            text(d.model.clone())
                                .font(ty::SMALL_STRONG)
                                .color(l.text)
                                .truncate(),
                        )
                        .child(
                            text(format!("{} · {}", d.bus.to_uppercase(), d.capacity_label))
                                .font(ty::SMALL)
                                .color(l.faint)
                                .truncate(),
                        ),
                )
                .child(text(percent(d.health)).font(ty::NUM).color(color));
            list = list.child(nav_item(
                l,
                format!("nav/drive/{i}"),
                s.page == Page::Drive(i),
                Page::Drive(i),
                body,
            ));
        }
    }

    col()
        .w_full()
        .grow(1.0)
        .min_h(0.0)
        .scroll(ScrollSpec::default())
        .child(list)
}

fn controls(s: &State, l: &Look) -> El {
    let scan_label = if matches!(s.status, state::Status::Scanning(Source::Live)) {
        "Scanning…"
    } else {
        "Scan this machine"
    };
    let scan = primary_button(l, "scan", scan_label, s.busy(), |s: &mut State, _| {
        s.request(Source::Live);
    });
    let open = Button::new("Open capture…")
        .variant(ButtonVariant::Outline)
        .on_press_tx(|_: &mut State, tx: &mut Tx| {
            crate::sound::play(crate::sound::Sound::Confirm);
            let options = FileDialogOptions {
                title: "Open an hds capture".into(),
                ..FileDialogOptions::default()
            }
            .filter("hds capture", &["json"]);
            tx.open_file(options, |s: &mut State, answer, _| {
                if let Ok(Some(path)) = answer {
                    s.request(Source::Capture(path));
                }
            });
        });

    let mut c = col()
        .w_full()
        .padding(14.0)
        .gap(10.0)
        .border_sides([1.0, 0.0, 0.0, 0.0], l.card_border)
        .child(scan)
        .child(open.build(&l.k).w_full())
        .child(crate::support::sidebar_link(l));
    if s.busy() {
        c = c.child(
            row()
                .gap(8.0)
                .items_center()
                .child(Spinner::new().size(12.0).color(l.muted).build(&l.k))
                .child(text("Reading drives…").font(ty::SMALL).color(l.muted)),
        );
    }
    c
}
