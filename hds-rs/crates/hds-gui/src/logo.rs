//! The Rust-DRV mark, drawn as vectors in the theme's accent colours: a
//! white cog (Rust) around a disk platter with its spindle and read-head arm
//! (drive), on a rounded gradient tile.
//!
//! Geometry is on a 64-unit square and matches `assets/make-logo.py`, which
//! renders the same mark for the exe icon, the tray and the README.

use std::f32::consts::{FRAC_PI_2, TAU};

use rune::{canvas, el, Color, El, FillRule, LineCap, Path, Shape};

use crate::theme::Look;

const TILE_RADIUS: f32 = 14.0;
const CENTER: f32 = 32.0;
const TEETH: usize = 10;
const GEAR_OUTER: f32 = 23.0;
const GEAR_ROOT: f32 = 18.5;
const GEAR_HOLE: f32 = 14.5;
const TOOTH_TIP: f32 = 0.13;
const TOOTH_BASE: f32 = 0.21;
const PLATTER: f32 = 11.0;
const SPINDLE: f32 = 3.2;
const ARM_PIVOT: [f32; 2] = [41.0, 41.5];
const ARM_TIP: [f32; 2] = [33.8, 29.6];
const ARM_WIDTH: f32 = 2.6;
const PIVOT: f32 = 2.7;

fn circle(c: [f32; 2], r: f32, k: f32) -> Vec<[f32; 2]> {
    (0..64)
        .map(|i| {
            let a = TAU * i as f32 / 64.0;
            [(c[0] + r * a.cos()) * k, (c[1] + r * a.sin()) * k]
        })
        .collect()
}

fn gear(k: f32) -> Vec<[f32; 2]> {
    let step = TAU / TEETH as f32;
    let mut pts = Vec::with_capacity(TEETH * 5);
    for i in 0..TEETH {
        let a = i as f32 * step - FRAC_PI_2;
        for (r, da) in [
            (GEAR_ROOT, -step / 2.0),
            (GEAR_ROOT, -TOOTH_BASE),
            (GEAR_OUTER, -TOOTH_TIP),
            (GEAR_OUTER, TOOTH_TIP),
            (GEAR_ROOT, TOOTH_BASE),
        ] {
            pts.push([
                (CENTER + r * (a + da).cos()) * k,
                (CENTER + r * (a + da).sin()) * k,
            ]);
        }
    }
    pts
}

/// The mark at `size` points, with a soft accent glow.
pub fn mark(l: &Look, size: f32) -> El {
    let k = size / 64.0;
    let c = [CENTER, CENTER];
    // The tile's colour where the arm and spindle sit (they read as cut-outs).
    let cut = l.accent.mix(l.accent2, 0.5);
    let white = Color::WHITE;
    let cog = Path::new()
        .polygon(gear(k))
        .close()
        .polygon(circle(c, GEAR_HOLE, k))
        .close();
    let shape = Shape::new()
        .fill_path_with(&cog, FillRule::EvenOdd, white)
        .fill(circle(c, PLATTER, k), white.alpha(0.92))
        .fill(circle(c, SPINDLE, k), cut)
        .line(
            [ARM_PIVOT[0] * k, ARM_PIVOT[1] * k],
            [ARM_TIP[0] * k, ARM_TIP[1] * k],
            ARM_WIDTH * k,
            LineCap::Round,
            cut,
        )
        .fill(circle(ARM_PIVOT, PIVOT, k), white);
    l.accent_fill(el().size(size, size).radius(TILE_RADIUS * k))
        .shadow(size * 0.12, size * 0.45, l.accent.alpha(0.42))
        .child(canvas(shape).size(size, size).absolute(0.0, 0.0))
}

/// Raw 32×32 RGBA tray bitmaps rendered by `assets/make-logo.py`.
pub const TRAY_OK: &[u8] = include_bytes!("../../../assets/tray-ok.rgba");
pub const TRAY_ALERT: &[u8] = include_bytes!("../../../assets/tray-alert.rgba");
