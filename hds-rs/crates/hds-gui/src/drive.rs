//! Drive detail page: hero gauge, metric tiles and three tabs.

use hds_view::model::{GuiContributor, GuiDrive, GuiNote};
use rune::{col, el, row, text, El};
use rune_kit::{Button, ButtonVariant, Callout, SegmentedControl};

use crate::smart;
use crate::state::{State, Tab};
use crate::theme::{ty, Look};
use crate::widgets::{
    bar, caps, card, fact, heading, or_dash, percent, pill, ring, rule, verdict_label,
};

pub fn view(s: &State, l: &Look, d: &GuiDrive) -> El {
    let tabs = SegmentedControl::new(&Tab::LABELS, Some(s.tab.index()))
        .as_tabs()
        .fit()
        .label("Drive sections")
        .on_pick(|s: &mut State, i, _| {
            crate::sound::play(crate::sound::Sound::Select);
            s.tab = Tab::from_index(i);
        });
    let body = match s.tab {
        Tab::Summary => summary(l, d),
        Tab::Smart => smart::view(l, d),
        Tab::Notes => notes(l, d),
    };
    let mut page = col().w_full().gap(20.0);
    if let Some(callout) = access_callout(s, l) {
        page = page.child(callout);
    }
    page.child(hero(l, d))
        .child(tiles(l, d))
        .child(tabs.build(&l.k))
        .child(body)
}

/// Banner shown when the scan ran without the rights raw SMART needs.
pub fn access_callout(s: &State, l: &Look) -> Option<El> {
    let scan = s.scan.as_ref()?;
    if scan.host.elevated || scan.source.kind != "live" {
        return None;
    }
    // On Windows the engine's note is about the (Linux-only) polkit collector;
    // the plain explanation below is the useful one there.
    let note = if cfg!(windows) {
        None
    } else {
        scan.host.elevation_note.clone()
    };
    let why = note.unwrap_or_else(|| {
        "Only an administrator (root) may read raw SMART data, so every drive answered \
         \"permission denied\". Drives are listed, but health, temperature and the other \
         scores stay n/a until the app runs as administrator."
            .to_string()
    });
    let mut callout = Callout::warning()
        .title("Running without administrator rights")
        .description(why);
    if crate::elevate::available() {
        callout = callout.action(
            Button::new("Restart as administrator")
                .variant(ButtonVariant::Warning)
                .on_press(|_: &mut State| {
                    crate::sound::play(crate::sound::Sound::Confirm);
                    crate::elevate::relaunch();
                })
                .build(&l.k),
        );
    }
    Some(callout.build(&l.k))
}

/// The first error a probe recorded, e.g. `permission denied: \.\PhysicalDrive2`.
fn first_error(d: &GuiDrive) -> Option<&str> {
    d.warnings
        .iter()
        .find(|w| w.level == "error")
        .map(|w| w.message.as_str())
}

fn hero(l: &Look, d: &GuiDrive) -> El {
    let color = l.verdict(&d.verdict);
    let mut badges = row()
        .gap(8.0)
        .items_center()
        .child(pill(l, verdict_label(&d.verdict), color));
    if d.has_error {
        badges = badges.child(pill(l, "read error", l.bad));
    }
    card(l).w_full().padding(24.0).child(
        row()
            .w_full()
            .gap(28.0)
            .items_center()
            .child(ring(l, "hero/ring", 148.0, 12.0, d.health, color))
            .child(
                col()
                    .shrink()
                    .grow(1.0)
                    .gap(8.0)
                    .child(caps(l, "Health"))
                    .child(
                        text(d.model.clone())
                            .font(ty::H1)
                            .color(l.text)
                            .wrap()
                            .selectable(true),
                    )
                    .child(badges)
                    .child(match first_error(d) {
                        Some(error) => text(format!("Read failed: {error}"))
                            .font(ty::SMALL)
                            .color(l.bad)
                            .wrap(),
                        None => el(),
                    })
                    .child(
                        text(format!(
                            "{} · {} · {} · {}",
                            d.bus.to_uppercase(),
                            d.media,
                            d.capacity_label,
                            d.os_path
                        ))
                        .font(ty::SMALL)
                        .color(l.muted)
                        .wrap(),
                    ),
            ),
    )
}

fn tiles(l: &Look, d: &GuiDrive) -> El {
    let tile = |label: &str, value: String, sub: Option<String>| {
        let mut c = card(l)
            .grow(1.0)
            .min_w(150.0)
            .gap(6.0)
            .child(caps(l, label))
            .child(text(value).font(ty::METRIC).color(l.text));
        if let Some(sub) = sub {
            c = c.child(text(sub).font(ty::SMALL).color(l.faint).wrap());
        }
        c
    };
    let perf = card(l)
        .grow(1.0)
        .min_w(150.0)
        .gap(6.0)
        .child(caps(l, "Performance"))
        .child(text(percent(d.performance)).font(ty::METRIC).color(l.text))
        .child(bar(l, d.performance, l.score(d.performance), 6.0));
    row()
        .w_full()
        .gap(16.0)
        .child(perf)
        .child(tile(
            "Temperature",
            d.temperature_label.clone(),
            d.temperature_source.clone(),
        ))
        .child(tile(
            "Power-on time",
            d.power_on_label.clone(),
            d.power_on_hours.map(|h| format!("{h} hours")),
        ))
        .child(tile(
            "Remaining life",
            d.lifetime_label.clone(),
            d.lifetime_basis.clone(),
        ))
}

fn summary(l: &Look, d: &GuiDrive) -> El {
    let identity = card(l)
        .grow(1.0)
        .min_w(300.0)
        .gap(2.0)
        .child(heading(l, "Identity", None).mb(8.0))
        .child(fact(l, "Model", &d.model))
        .child(fact(l, "Serial", &or_dash(d.serial.as_deref())))
        .child(fact(l, "Firmware", &or_dash(d.firmware.as_deref())))
        .child(fact(l, "Interface", &d.bus.to_uppercase()))
        .child(fact(l, "Media", &d.media))
        .child(fact(l, "Capacity", &d.capacity_label))
        .child(fact(l, "Device path", &d.os_path))
        .child(fact(l, "Stable id", &d.id));

    let factors = card(l)
        .grow(1.0)
        .min_w(300.0)
        .child(heading(l, "Why this health score", None))
        .child(contributors(
            l,
            &d.contributors,
            "The engine recorded no health contributors for this drive.",
        ))
        .child(rule(l))
        .child(heading(l, "Performance components", None))
        .child(contributors(
            l,
            &d.performance_components,
            "No performance components were recorded.",
        ));

    row()
        .w_full()
        .gap(16.0)
        .flex_wrap()
        .items_start()
        .child(identity)
        .child(factors)
}

fn contributors(l: &Look, items: &[GuiContributor], empty: &str) -> El {
    if items.is_empty() {
        return text(empty).font(ty::SMALL).color(l.faint).wrap();
    }
    let mut c = col().w_full().gap(10.0);
    for item in items {
        let mut top = row()
            .w_full()
            .gap(8.0)
            .items_center()
            .child(
                text(item.key.clone())
                    .font(ty::SMALL_STRONG)
                    .color(l.text)
                    .shrink()
                    .truncate()
                    .grow(1.0),
            )
            .child(text(item.value.clone()).font(ty::NUM).color(l.text));
        if let Some(w) = item.weight {
            top = top.child(text(format!("×{w:.2}")).font(ty::NUM).color(l.faint));
        }
        let mut entry = col().w_full().gap(2.0).child(top);
        if !item.detail.is_empty() {
            entry = entry.child(
                text(item.detail.clone())
                    .font(ty::SMALL)
                    .color(l.muted)
                    .wrap(),
            );
        }
        c = c.child(entry);
    }
    c
}

fn notes(l: &Look, d: &GuiDrive) -> El {
    let mut c = col().w_full().gap(16.0);
    let warnings = card(l).w_full().child(heading(
        l,
        "Warnings",
        Some(caps(l, &d.warnings.len().to_string())),
    ));
    c = c.child(if d.warnings.is_empty() {
        warnings.child(
            text("No warnings for this drive.")
                .font(ty::SMALL)
                .color(l.faint),
        )
    } else {
        d.warnings.iter().fold(warnings, |w, n| w.child(note(l, n)))
    });

    for (title, items) in [
        ("Health notes", &d.health_notes),
        ("Performance notes", &d.performance_notes),
        ("Temperature notes", &d.temperature_notes),
    ] {
        if items.is_empty() {
            continue;
        }
        let block = items
            .iter()
            .fold(card(l).w_full().child(heading(l, title, None)), |b, n| {
                b.child(
                    row()
                        .w_full()
                        .gap(8.0)
                        .child(el().size(4.0, 4.0).radius(2.0).fill(l.faint).mt(7.0))
                        .child(
                            text(n.clone())
                                .font(ty::BODY)
                                .color(l.text)
                                .shrink()
                                .wrap()
                                .selectable(true),
                        ),
                )
            });
        c = c.child(block);
    }
    c
}

fn note(l: &Look, n: &GuiNote) -> El {
    let color = l.note(&n.level);
    row()
        .w_full()
        .gap(12.0)
        .padding(12.0)
        .radius(8.0)
        .fill(color.alpha(if l.dark { 0.10 } else { 0.07 }))
        .child(el().w(3.0).h_full().radius(2.0).fill(color))
        .child(
            col()
                .shrink()
                .grow(1.0)
                .gap(3.0)
                .child(
                    row()
                        .gap(8.0)
                        .child(text(n.level.to_uppercase()).font(ty::CAPS).color(color))
                        .child(text(n.code.clone()).font(ty::MONO).color(l.muted)),
                )
                .child(
                    text(n.message.clone())
                        .font(ty::BODY)
                        .color(l.text)
                        .wrap()
                        .selectable(true),
                ),
        )
}
