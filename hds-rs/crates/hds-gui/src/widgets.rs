//! Small drawing primitives shared by the pages: the health ring, score bars,
//! status pills, cards and label/value rows.

use std::f32::consts::{FRAC_PI_2, TAU};

use rune::{canvas, col, el, row, text, Color, El, Shape};
use rune_kit::Spinner;

use crate::theme::{ty, Look};

/// Points on a circle arc, starting at 12 o'clock and running clockwise.
fn arc(center: f32, radius: f32, fraction: f32) -> Vec<[f32; 2]> {
    let fraction = fraction.clamp(0.0, 1.0);
    let steps = ((96.0 * fraction).ceil() as usize).max(2);
    (0..=steps)
        .map(|i| {
            let a = -FRAC_PI_2 + TAU * fraction * (i as f32 / steps as f32);
            [center + radius * a.cos(), center + radius * a.sin()]
        })
        .collect()
}

/// Circular gauge for a 0–100 score. `None` draws an empty track and `n/a`,
/// never a guessed value.
pub fn ring(l: &Look, key: &str, size: f32, stroke: f32, value: Option<u8>, color: Color) -> El {
    let c = size / 2.0;
    let r = c - stroke / 2.0 - 1.0;
    // Opaque tones: a translucent polyline darkens where its segments meet.
    let track = l.page.mix(l.text, if l.dark { 0.10 } else { 0.08 });
    let mut shape =
        Shape::new().stroke_with(arc(c, r, 1.0), true, stroke, rune::LineCap::Round, track);
    if let Some(v) = value.filter(|v| *v > 0) {
        let points = arc(c, r, f32::from(v) / 100.0);
        if size >= 56.0 {
            // A wide, faint stroke under the arc reads as a glow.
            shape = shape.stroke_with(
                points.clone(),
                false,
                stroke * 2.4,
                rune::LineCap::Round,
                l.page.mix(color, if l.dark { 0.22 } else { 0.18 }),
            );
        }
        shape = shape.stroke_with(points, false, stroke, rune::LineCap::Round, color);
    }
    let label = value.map_or_else(|| "n/a".to_string(), |v| format!("{v}%"));
    let font = if size >= 120.0 {
        ty::DISPLAY
    } else if size >= 56.0 {
        ty::H2
    } else {
        ty::SMALL_STRONG
    };
    let gauge = el()
        .key(key)
        .size(size, size)
        .child(canvas(shape).size(size, size).absolute(0.0, 0.0));
    if size < 40.0 {
        // Too small to hold a label; the caller prints the number beside it.
        return gauge;
    }
    gauge.child(
        col()
            .size(size, size)
            .center()
            .child(
                text(label)
                    .font(font)
                    .color(if value.is_some() { l.text } else { l.faint }),
            ),
    )
}

/// Horizontal score bar.
pub fn bar(l: &Look, value: Option<u8>, color: Color, height: f32) -> El {
    let fill = value.map_or(0.0, |v| f32::from(v.min(100)) / 100.0);
    let mut track = row().w_full().h(height).radius(height / 2.0).fill(l.track);
    if fill > 0.0 {
        track = track.child(el().h_full().w_frac(fill).radius(height / 2.0).fill(color));
    }
    track
}

/// Small rounded status chip with a coloured dot.
pub fn pill(l: &Look, label: &str, color: Color) -> El {
    // Wrapped in a row so a column parent cannot stretch the chip.
    row().child(chip(l, label, color))
}

fn chip(l: &Look, label: &str, color: Color) -> El {
    row()
        .items_center()
        .gap(6.0)
        .px(8.0)
        .py(3.0)
        .radius(999.0)
        .fill(color.alpha(if l.dark { 0.14 } else { 0.11 }))
        .border(1.0, color.alpha(if l.dark { 0.30 } else { 0.22 }))
        .child(el().size(6.0, 6.0).radius(3.0).fill(color))
        .child(text(label).font(ty::SMALL_STRONG).color(color))
}

/// Frosted glass surface used for every grouped block.
pub fn card(l: &Look) -> El {
    l.glass(col(), 16.0).padding(18.0).gap(12.0)
}

/// Upper-case section label.
pub fn caps(l: &Look, label: &str) -> El {
    text(label.to_uppercase()).font(ty::CAPS).color(l.faint)
}

/// Card heading with an optional right-hand element.
pub fn heading(l: &Look, title: &str, trailing: Option<El>) -> El {
    let mut r = row()
        .w_full()
        .items_center()
        .justify_between()
        .child(text(title).font(ty::H2).color(l.text));
    if let Some(t) = trailing {
        r = r.child(t);
    }
    r
}

/// One label/value line in a facts card.
pub fn fact(l: &Look, label: &str, value: &str) -> El {
    row()
        .w_full()
        .gap(12.0)
        .py(4.0)
        .child(text(label).font(ty::SMALL).color(l.muted).w(120.0))
        .child(
            text(value)
                .font(ty::BODY)
                .color(l.text)
                .selectable(true)
                .shrink()
                .wrap(),
        )
}

/// Thin horizontal rule.
pub fn rule(l: &Look) -> El {
    el().w_full().h(1.0).fill(l.card_border)
}

/// Optional text, shown as an em dash when missing.
pub fn or_dash(value: Option<&str>) -> String {
    match value {
        Some(v) if !v.trim().is_empty() => v.trim().to_string(),
        _ => "—".to_string(),
    }
}

/// `85%` or `n/a`.
pub fn percent(value: Option<u8>) -> String {
    value.map_or_else(|| "n/a".to_string(), |v| format!("{v}%"))
}

/// Human verdict text.
pub fn verdict_label(verdict: &str) -> &'static str {
    match verdict {
        "healthy" => "Healthy",
        "warning" => "Warning",
        "critical" => "Critical",
        "not_computed" => "Not computed",
        _ => "Unknown",
    }
}

/// Glossy accent button: gradient fill, a top sheen and a soft glow. While
/// `busy` it shows a spinner and ignores presses.
pub fn primary_button<S: 'static>(
    l: &Look,
    key: &str,
    label: &str,
    busy: bool,
    on_press: impl Fn(&mut S, &mut rune::Tx) + 'static,
) -> El {
    let mut b = l
        .accent_fill(row())
        .key(key)
        .role("button")
        .label(label)
        .focusable(true)
        .w_full()
        .h(38.0)
        .radius(11.0)
        .gap(8.0)
        .center()
        .border_gradient(1.0, Color::WHITE.alpha(0.35), Color::WHITE.alpha(0.05))
        .shadow(6.0, 22.0, l.accent.alpha(if l.dark { 0.35 } else { 0.30 }));
    if busy {
        b = b
            .opacity(0.75)
            .child(Spinner::new().size(12.0).color(Color::WHITE).build(&l.k));
    } else {
        b = b
            .hover_brightness(1.12)
            .on_press_tx(move |s: &mut S, tx: &mut rune::Tx| {
                crate::sound::play(crate::sound::Sound::Confirm);
                on_press(s, tx);
            });
    }
    b.child(text(label).font(ty::BODY_STRONG).color(Color::WHITE))
}

/// Quiet glass button with an optional leading glyph; for secondary actions.
pub fn ghost_button<S: 'static>(
    l: &Look,
    key: &str,
    label: &str,
    on_press: impl Fn(&mut S, &mut rune::Tx) + 'static,
) -> El {
    row()
        .key(key)
        .role("button")
        .label(label)
        .focusable(true)
        .h(38.0)
        .px(16.0)
        .radius(11.0)
        .gap(8.0)
        .center()
        .fill(l.hover)
        .border_gradient(1.0, l.edge_hi, l.card_border)
        .hover_fill(l.accent.alpha(0.12))
        .hover_border(l.accent.alpha(0.5))
        .on_press_tx(move |s: &mut S, tx: &mut rune::Tx| {
            crate::sound::play(crate::sound::Sound::Tap);
            on_press(s, tx);
        })
        .child(text(label).font(ty::BODY_STRONG).color(l.text))
}
