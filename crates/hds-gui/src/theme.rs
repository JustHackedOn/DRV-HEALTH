//! The hds look: six theme presets, glass surfaces, the font choices and the
//! status colours every view uses for verdicts and attribute states.
//!
//! A preset is four seed colours; everything else (cards, borders, sheens,
//! glows) is derived here so the views never pick a raw colour.

use std::f32::consts::PI;

use rune::tok::TextStyle;
use rune::{el, Color, El};
use rune_kit::{Kit, PaletteSeed};

fn hex(s: &str) -> Color {
    rune::color::hex(s).unwrap_or(Color::BLACK)
}

/// The theme presets offered in Settings.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub enum Preset {
    /// Deep blue-black with a cyan accent (default).
    #[default]
    Midnight,
    /// True black for OLED panels, violet accent.
    Obsidian,
    /// Indigo night with a violet-to-pink accent.
    Aurora,
    /// Green-black with an emerald accent.
    Emerald,
    /// Warm black with an amber accent.
    Ember,
    /// The light theme.
    Daylight,
}

impl Preset {
    pub const ALL: [Preset; 6] = [
        Preset::Midnight,
        Preset::Obsidian,
        Preset::Aurora,
        Preset::Emerald,
        Preset::Ember,
        Preset::Daylight,
    ];

    pub fn name(self) -> &'static str {
        match self {
            Preset::Midnight => "Midnight",
            Preset::Obsidian => "Obsidian",
            Preset::Aurora => "Aurora",
            Preset::Emerald => "Emerald",
            Preset::Ember => "Ember",
            Preset::Daylight => "Daylight",
        }
    }

    pub fn blurb(self) -> &'static str {
        match self {
            Preset::Midnight => "Deep blue-black, cyan glow",
            Preset::Obsidian => "Pure black for OLED",
            Preset::Aurora => "Indigo night, violet to pink",
            Preset::Emerald => "Forest black, emerald",
            Preset::Ember => "Warm black, amber",
            Preset::Daylight => "Bright and clean",
        }
    }

    /// `(page, rail, accent, accent2)`.
    fn seeds(self) -> (&'static str, &'static str, &'static str, &'static str) {
        match self {
            Preset::Midnight => ("#05070d", "#03050a", "#22d3ee", "#3b82f6"),
            Preset::Obsidian => ("#000000", "#000000", "#a78bfa", "#6366f1"),
            Preset::Aurora => ("#07061a", "#040312", "#8b5cf6", "#ec4899"),
            Preset::Emerald => ("#030c09", "#020806", "#34d399", "#14b8a6"),
            Preset::Ember => ("#0c0705", "#080403", "#fb923c", "#f43f5e"),
            Preset::Daylight => ("#eef1f7", "#f8fafc", "#0284c7", "#7c3aed"),
        }
    }

    pub fn is_dark(self) -> bool {
        self != Preset::Daylight
    }

    /// The two accent colours, for swatches.
    pub fn accents(self) -> (Color, Color) {
        let (_, _, a, b) = self.seeds();
        (hex(a), hex(b))
    }

    /// The page colour, for swatches.
    pub fn page(self) -> Color {
        hex(self.seeds().0)
    }
}

/// Theme for one frame: the kit plus app-specific tokens.
pub struct Look {
    pub k: Kit,
    pub dark: bool,
    /// The OS draws a translucent material behind the window right now.
    pub glass_window: bool,
    /// Window background behind the sidebar and pages.
    pub page: Color,
    /// Sidebar surface.
    pub rail: Color,
    /// Glass card fill (translucent).
    pub card: Color,
    /// Border of glass surfaces.
    pub card_border: Color,
    /// Top highlight of a glass edge.
    pub edge_hi: Color,
    /// Hover fill for list rows and nav items.
    pub hover: Color,
    pub text: Color,
    pub muted: Color,
    pub faint: Color,
    pub accent: Color,
    pub accent2: Color,
    pub good: Color,
    pub warn: Color,
    pub bad: Color,
    pub unknown: Color,
    /// Track behind rings and bars.
    pub track: Color,
    pub shadow: Color,
}

impl Look {
    pub fn new(preset: Preset, glass_window: bool) -> Self {
        let (page, rail, accent, accent2) = preset.seeds();
        let (page, rail, accent, accent2) = (hex(page), hex(rail), hex(accent), hex(accent2));
        let dark = preset.is_dark();
        let fg = if dark { hex("#eef2f8") } else { hex("#0f172a") };
        let k = Kit::from_palette(PaletteSeed {
            bg: page,
            fg,
            accent,
        });
        let white = Color::WHITE;
        if dark {
            Self {
                k,
                dark,
                glass_window,
                page,
                rail,
                card: white.alpha(0.04),
                card_border: white.alpha(0.07),
                edge_hi: white.alpha(0.17),
                hover: white.alpha(0.06),
                text: fg,
                muted: hex("#a3adbd"),
                faint: hex("#6b7586"),
                accent,
                accent2,
                good: hex("#34d399"),
                warn: hex("#fbbf24"),
                bad: hex("#f87171"),
                unknown: hex("#7c8696"),
                track: white.alpha(0.08),
                shadow: Color::BLACK.alpha(0.5),
            }
        } else {
            let ink = hex("#0f172a");
            Self {
                k,
                dark,
                glass_window,
                page,
                rail,
                card: white.alpha(0.66),
                card_border: ink.alpha(0.08),
                edge_hi: white.alpha(0.95),
                hover: ink.alpha(0.05),
                text: fg,
                muted: hex("#475569"),
                faint: hex("#8792a2"),
                accent,
                accent2,
                good: hex("#059669"),
                warn: hex("#b45309"),
                bad: hex("#dc2626"),
                unknown: hex("#64748b"),
                track: ink.alpha(0.07),
                shadow: ink.alpha(0.10),
            }
        }
    }

    /// Fill of the whole window. Translucent while the OS material shows, so
    /// the wallpaper glows through tinted by the theme.
    pub fn window_fill(&self) -> Color {
        if self.glass_window {
            self.page.alpha(if self.dark { 0.72 } else { 0.62 })
        } else {
            self.page
        }
    }

    /// Fill of the sidebar.
    pub fn rail_fill(&self) -> Color {
        let a = match (self.dark, self.glass_window) {
            (true, true) => 0.45,
            (true, false) => 0.70,
            (false, true) => 0.55,
            (false, false) => 0.80,
        };
        self.rail.alpha(a)
    }

    /// Soft coloured light behind the content: radial glows in the accent
    /// colours, sized to the window. Decorative only; it gives the glass
    /// surfaces something to frost.
    pub fn ambient(&self, w: f32, h: f32) -> El {
        let a = if self.dark { 0.20 } else { 0.14 };
        let glow = |c: Color, d: f32, x: f32, y: f32| {
            el().size(d, d).absolute(x, y).radial_gradient(
                [0.5, 0.5],
                d / 2.0,
                [
                    (0.0, c.alpha(a)),
                    (0.55, c.alpha(a * 0.35)),
                    (1.0, c.alpha(0.0)),
                ],
            )
        };
        el().size(w, h)
            .absolute(0.0, 0.0)
            .clip_soft(0.0)
            .child(glow(self.accent, 900.0, w * 0.42 - 450.0, -420.0))
            .child(glow(self.accent2, 820.0, w - 520.0, h - 420.0))
            .child(glow(self.accent, 600.0, -260.0, h * 0.62 - 300.0))
    }

    /// Glass treatment for a surface: translucent fill frosting what lies
    /// behind it, a top sheen, a lit top edge and a soft drop shadow.
    pub fn glass(&self, e: El, radius: f32) -> El {
        let sheen = Color::WHITE.alpha(if self.dark { 0.05 } else { 0.4 });
        e.radius(radius)
            .fill(self.card)
            .backdrop_blur(28.0)
            .linear_gradient(PI, [(0.0, sheen), (0.5, sheen.alpha(0.0))])
            .border_gradient(1.0, self.edge_hi, self.card_border)
            .shadow(12.0, 32.0, self.shadow)
    }

    /// Accent gradient fill (brand mark, primary emphasis).
    pub fn accent_fill(&self, e: El) -> El {
        e.fill(self.accent)
            .linear_gradient(PI * 0.75, [(0.0, self.accent), (1.0, self.accent2)])
    }

    /// Colour for an engine verdict string (`healthy`, `warning`, `critical`, …).
    pub fn verdict(&self, verdict: &str) -> Color {
        match verdict {
            "healthy" => self.good,
            "warning" => self.warn,
            "critical" => self.bad,
            _ => self.unknown,
        }
    }

    /// Colour for a 0–100 score when there is no verdict (performance).
    pub fn score(&self, value: Option<u8>) -> Color {
        match value {
            Some(v) if v >= 80 => self.good,
            Some(v) if v >= 50 => self.warn,
            Some(_) => self.bad,
            None => self.unknown,
        }
    }

    /// Colour for a SMART attribute status.
    pub fn attribute(&self, status: &str) -> Color {
        match status {
            "ok" => self.good,
            "pre_fail" => self.warn,
            "failing" => self.bad,
            _ => self.unknown,
        }
    }

    pub fn note(&self, level: &str) -> Color {
        match level {
            "error" => self.bad,
            "warning" => self.warn,
            _ => self.accent,
        }
    }
}

/// OS material behind the window (Windows 11; elsewhere it falls back to an
/// opaque window).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub enum Material {
    #[default]
    Acrylic,
    Mica,
    Off,
}

impl Material {
    pub const ALL: [Material; 3] = [Material::Acrylic, Material::Mica, Material::Off];
    pub const LABELS: [&'static str; 3] = ["Acrylic", "Mica", "Solid"];

    pub fn index(self) -> usize {
        match self {
            Material::Acrylic => 0,
            Material::Mica => 1,
            Material::Off => 2,
        }
    }

    pub fn backdrop(self) -> rune::WindowBackdrop {
        match self {
            Material::Acrylic => rune::WindowBackdrop::Acrylic,
            Material::Mica => rune::WindowBackdrop::Mica,
            Material::Off => rune::WindowBackdrop::None,
        }
    }
}

/// Font families offered in Settings, as CSS family lists for
/// `Tx::set_font_families`. Inter is bundled with Rune, so every list ends
/// in a family that exists.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default)]
pub enum FontChoice {
    #[default]
    Inter,
    Segoe,
    System,
}

impl FontChoice {
    pub const ALL: [FontChoice; 3] = [FontChoice::Inter, FontChoice::Segoe, FontChoice::System];
    pub const LABELS: [&'static str; 3] = ["Inter", "Segoe UI Variable", "System"];

    pub fn index(self) -> usize {
        match self {
            FontChoice::Inter => 0,
            FontChoice::Segoe => 1,
            FontChoice::System => 2,
        }
    }

    /// `(sans, mono)` CSS family lists.
    pub fn families(self) -> (&'static str, &'static str) {
        const MONO: &str = "Cascadia Mono, JetBrains Mono, Consolas, ui-monospace";
        match self {
            FontChoice::Inter => ("Inter", MONO),
            FontChoice::Segoe => (
                "Segoe UI Variable Text, Segoe UI Variable, Segoe UI, Inter",
                MONO,
            ),
            FontChoice::System => ("system-ui, Segoe UI, Cantarell, Inter", MONO),
        }
    }
}

/// Type scale. Numbers use tabular figures so columns line up; display sizes
/// get slightly negative tracking, as modern UI type does.
pub mod ty {
    use super::TextStyle;

    pub const DISPLAY: TextStyle = TextStyle::new(38.0, 700.0).features("tnum").tracking(-0.8);
    pub const H1: TextStyle = TextStyle::new(26.0, 700.0).tracking(-0.5);
    pub const H2: TextStyle = TextStyle::new(15.0, 620.0).tracking(-0.1);
    pub const BODY: TextStyle = TextStyle::new(13.0, 420.0);
    pub const BODY_STRONG: TextStyle = TextStyle::new(13.5, 620.0);
    pub const SMALL: TextStyle = TextStyle::new(12.0, 420.0);
    pub const SMALL_STRONG: TextStyle = TextStyle::new(12.0, 620.0);
    pub const CAPS: TextStyle = TextStyle::new(10.5, 680.0).tracking(0.9);
    pub const METRIC: TextStyle = TextStyle::new(24.0, 700.0).features("tnum").tracking(-0.4);
    pub const NUM: TextStyle = TextStyle::new(12.5, 560.0).features("tnum");
    pub const MONO: TextStyle = TextStyle::new(12.0, 420.0).mono();
}
