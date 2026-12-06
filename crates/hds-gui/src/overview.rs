//! Overview page: scan summary, notices and one card per drive.

use hds_view::model::{GuiDrive, GuiScan};
use rune::{col, el, row, text, El};
use rune_kit::{Button, ButtonVariant, Callout};

use crate::state::{Page, Source, State, Status};
use crate::theme::{ty, Look};
use crate::widgets::{bar, caps, card, percent, pill, primary_button, ring, verdict_label};

/// Narrowest a drive card gets before the grid drops a column.
const CARD_MIN: f32 = 330.0;
const MAX_COLUMNS: usize = 4;
const GAP: f32 = 16.0;

/// Columns and card width for a content area `width` points wide. Cards get
/// an explicit width so a short last row lines up with the rows above.
pub fn grid(width: f32) -> (usize, f32) {
    let fit = ((width + GAP) / (CARD_MIN + GAP)).floor() as usize;
    let columns = fit.clamp(1, MAX_COLUMNS);
    let card = (width - GAP * (columns as f32 - 1.0)) / columns as f32;
    (columns, card.max(0.0))
}

pub fn view(s: &State, l: &Look, width: f32) -> El {
    let Some(scan) = &s.scan else {
        return empty(s, l);
    };
    let mut page = col().w_full().gap(20.0).child(header(scan, l));
    for notice in notices(s, l) {
        page = page.child(notice);
    }
    page = page.child(summary(scan, l));
    if scan.drives.is_empty() {
        page =
            page.child(card(l).child(text("No drives were found.").font(ty::BODY).color(l.muted)));
    } else {
        let (columns, card_w) = grid(width);
        let mut rows = col().w_full().gap(GAP);
        for (r, chunk) in scan.drives.chunks(columns).enumerate() {
            let mut line = row().w_full().gap(GAP);
            for (j, d) in chunk.iter().enumerate() {
                line = line.child(drive_card(l, r * columns + j, d).w(card_w));
            }
            rows = rows.child(line);
        }
        page = page
            .child(caps(l, &format!("Drives · {}", scan.drives.len())))
            .child(rows);
    }
    page
}

fn header(scan: &GuiScan, l: &Look) -> El {
    let source = if scan.source.kind == "live" {
        "Live hardware".to_string()
    } else {
        let name = std::path::Path::new(&scan.source.label)
            .file_name()
            .map_or_else(
                || scan.source.label.clone(),
                |n| n.to_string_lossy().into_owned(),
            );
        format!("Capture · {name}")
    };
    let title = row()
        .w_full()
        .items_center()
        .justify_between()
        .child(text("Overview").font(ty::H1).color(l.text))
        .child(
            Button::new("Refresh")
                .variant(ButtonVariant::Outline)
                .on_press(|s: &mut State| {
                    crate::sound::play(crate::sound::Sound::Confirm);
                    if !s.busy() {
                        s.rescan();
                    }
                })
                .build(&l.k),
        );
    col().gap(4.0).child(title).child(
        text(format!(
            "{source} · scanned {} · engine {}",
            short_time(&scan.scanned_at),
            scan.engine
        ))
        .font(ty::SMALL)
        .color(l.muted)
        .wrap(),
    )
}

fn notices(s: &State, l: &Look) -> Vec<El> {
    let mut out = Vec::new();
    if let Status::Failed(error) = &s.status {
        out.push(
            Callout::danger()
                .title("The last scan failed")
                .description(error.clone())
                .closable()
                .on_close(|s: &mut State| {
                    crate::sound::play(crate::sound::Sound::Close);
                    s.status = Status::Idle;
                })
                .build(&l.k),
        );
    }
    if let Some(callout) = crate::drive::access_callout(s, l) {
        out.push(callout);
    }
    out
}

fn summary(scan: &GuiScan, l: &Look) -> El {
    let count = |v: &str| scan.drives.iter().filter(|d| d.verdict == v).count();
    let tile = |label: &str, value: String, color: rune::Color| {
        card(l)
            .grow(1.0)
            .min_w(140.0)
            .gap(6.0)
            .child(
                row()
                    .gap(8.0)
                    .items_center()
                    .child(el().size(8.0, 8.0).radius(4.0).fill(color).shadow(
                        0.0,
                        8.0,
                        color.alpha(0.6),
                    ))
                    .child(caps(l, label)),
            )
            .child(text(value).font(ty::METRIC).color(l.text))
    };
    let unknown = scan.drives.len() - count("healthy") - count("warning") - count("critical");
    row()
        .w_full()
        .gap(16.0)
        .child(tile("Drives", scan.drives.len().to_string(), l.text))
        .child(tile("Healthy", count("healthy").to_string(), l.good))
        .child(tile("Warning", count("warning").to_string(), l.warn))
        .child(tile("Critical", count("critical").to_string(), l.bad))
        .child(tile("No score", unknown.to_string(), l.unknown))
}

fn drive_card(l: &Look, i: usize, d: &GuiDrive) -> El {
    let color = l.verdict(&d.verdict);
    let metric = |label: &str, value: String| {
        col()
            .gap(2.0)
            .grow(1.0)
            .child(caps(l, label))
            .child(text(value).font(ty::NUM).color(l.text))
    };
    card(l)
        .key(format!("card/{i}"))
        .role("button")
        .label(format!("{} details", d.model))
        .focusable(true)
        .min_w(0.0)
        .gap(14.0)
        .hover_border(l.accent.alpha(0.6))
        .hover_brightness(1.08)
        .on_press(move |s: &mut State| {
            crate::sound::play(crate::sound::Sound::Tap);
            s.open(Page::Drive(i));
        })
        .child(
            row()
                .w_full()
                .gap(14.0)
                .items_center()
                .child(ring(
                    l,
                    &format!("card/ring/{i}"),
                    72.0,
                    7.0,
                    d.health,
                    color,
                ))
                .child(
                    col()
                        .shrink()
                        .grow(1.0)
                        .gap(4.0)
                        .child(
                            text(d.model.clone())
                                .font(ty::BODY_STRONG)
                                .color(l.text)
                                .truncate(),
                        )
                        .child(
                            text(format!(
                                "{} · {} · {}",
                                d.bus.to_uppercase(),
                                d.media,
                                d.capacity_label
                            ))
                            .font(ty::SMALL)
                            .color(l.muted)
                            .truncate(),
                        )
                        .child(pill(l, verdict_label(&d.verdict), color)),
                ),
        )
        .child(
            col()
                .gap(6.0)
                .child(
                    row()
                        .w_full()
                        .justify_between()
                        .child(text("Performance").font(ty::SMALL).color(l.muted))
                        .child(text(percent(d.performance)).font(ty::NUM).color(l.text)),
                )
                .child(bar(l, d.performance, l.score(d.performance), 6.0)),
        )
        .child(
            row()
                .w_full()
                .gap(8.0)
                .child(metric("Temp", d.temperature_label.clone()))
                .child(metric("Power-on", d.power_on_label.clone()))
                .child(metric("Life left", d.lifetime_label.clone())),
        )
}

fn empty(s: &State, l: &Look) -> El {
    let busy = matches!(s.status, Status::Scanning(_));
    let scan = primary_button(
        l,
        "empty/scan",
        if busy {
            "Scanning…"
        } else {
            "Scan this machine"
        },
        busy,
        |s: &mut State, _| s.request(Source::Live),
    )
    .w(220.0);
    let mut c = col()
        .w_full()
        .min_h(620.0)
        .center()
        .gap(14.0)
        .child(ring(l, "empty/ring", 120.0, 10.0, None, l.accent))
        .child(text("No drives scanned yet").font(ty::H1).color(l.text))
        .child(
            text("Scan this machine (administrator rights give full SMART data), or drop an hds capture file anywhere on the window.")
                .font(ty::BODY)
                .color(l.muted)
                .max_w(460.0)
                .wrap()
                .align(rune::Align::Center),
        )
        .child(scan);
    if let Status::Failed(error) = &s.status {
        c = c.child(
            Callout::danger()
                .title("The scan failed")
                .description(error.clone())
                .build(&l.k)
                .max_w(520.0),
        );
    }
    c
}

/// `2026-12-06T10:30:00Z` → `2026-12-06 10:30`.
pub fn short_time(iso: &str) -> String {
    let t = iso.replace('T', " ");
    t.get(..16).map_or(t.clone(), str::to_string)
}
