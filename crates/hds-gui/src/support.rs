//! Project branding: who makes Rust-DRV and how to support it.
//!
//! Links open in the user's browser; the app itself never talks to GitHub.

use rune::{col, row, text, El, Tx};

use crate::state::State;
use crate::theme::{ty, Look};
use crate::widgets::{ghost_button, primary_button};

pub const GITHUB_USER: &str = "JustHackedOn";
pub const PROFILE_URL: &str = "https://github.com/JustHackedOn";
pub const REPO_URL: &str = "https://github.com/JustHackedOn/DRV-HEALTH";
pub const ISSUES_URL: &str = "https://github.com/JustHackedOn/DRV-HEALTH/issues";

fn open(tx: &mut Tx, url: &str) {
    let _ = tx.open_url(url);
}

/// Settings card: the project, its author and the two ways to support it.
pub fn card(l: &Look) -> El {
    let badge = l
        .accent_fill(col().size(52.0, 52.0).radius(16.0).center())
        .shadow(6.0, 24.0, l.accent.alpha(0.45))
        .child(text("★").font(ty::H1).color(rune::Color::WHITE));
    let star = primary_button(
        l,
        "support/star",
        "★  Star the repo",
        false,
        |_: &mut State, tx| {
            open(tx, REPO_URL);
        },
    )
    .w(200.0);
    let follow = ghost_button(
        l,
        "support/follow",
        &format!("Follow @{GITHUB_USER}"),
        |_: &mut State, tx| open(tx, PROFILE_URL),
    );
    let issues = ghost_button(
        l,
        "support/issues",
        "Report an issue",
        |_: &mut State, tx| {
            open(tx, ISSUES_URL);
        },
    );
    let sheen = l.accent.alpha(if l.dark { 0.14 } else { 0.10 });
    l.glass(col(), 16.0)
        .key("support")
        .padding(22.0)
        .gap(16.0)
        .linear_gradient(
            std::f32::consts::FRAC_PI_2,
            [(0.0, sheen), (0.6, l.accent2.alpha(0.04)), (1.0, sheen.alpha(0.0))],
        )
        .border_gradient(1.0, l.accent.alpha(0.55), l.accent2.alpha(0.20))
        .child(
            row()
                .w_full()
                .gap(16.0)
                .items_center()
                .child(badge)
                .child(
                    col()
                        .shrink()
                        .gap(4.0)
                        .child(text("Support Rust-DRV").font(ty::H2).color(l.text))
                        .child(
                            text(format!(
                                "Free and open source, built by @{GITHUB_USER}. If it saved a drive (or your data), follow on GitHub and star the repo; it helps the project reach more people and keeps it going."
                            ))
                            .font(ty::SMALL)
                            .color(l.muted)
                            .wrap(),
                        ),
                ),
        )
        .child(
            row()
                .gap(10.0)
                .flex_wrap()
                .items_center()
                .child(star)
                .child(follow)
                .child(issues),
        )
        .child(
            text(format!("github.com/{GITHUB_USER}/DRV-HEALTH"))
                .font(ty::MONO)
                .color(l.faint)
                .selectable(true),
        )
}

/// Small footer link in the sidebar.
pub fn sidebar_link(l: &Look) -> El {
    row()
        .key("support/sidebar")
        .role("link")
        .label("Star Rust-DRV on GitHub")
        .focusable(true)
        .w_full()
        .px(10.0)
        .py(7.0)
        .gap(8.0)
        .radius(9.0)
        .items_center()
        .justify_between()
        .hover_fill(l.hover)
        .on_press_tx(|_: &mut State, tx: &mut Tx| {
            crate::sound::play(crate::sound::Sound::Tap);
            open(tx, REPO_URL);
        })
        .child(
            row()
                .gap(8.0)
                .items_center()
                .child(text("★").font(ty::BODY).color(l.warn))
                .child(text("Star on GitHub").font(ty::SMALL_STRONG).color(l.text)),
        )
        .child(
            text(format!("@{GITHUB_USER}"))
                .font(ty::SMALL)
                .color(l.faint),
        )
}
