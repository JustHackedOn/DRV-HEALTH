<p align="center">
  <img src="hds-rs/assets/logo-256.png" width="128" height="128" alt="Rust-DRV logo">
</p>

<h1 align="center">Rust-DRV</h1>

<p align="center">
  <b>Drive health for HDD, SSD and NVMe, written in Rust.</b><br>
  SMART, temperature, performance and remaining life, in a native desktop app and a CLI.
</p>

<p align="center">
  <a href="https://github.com/JustHackedOn/DRV-HEALTH/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/JustHackedOn/DRV-HEALTH?label=download&color=22d3ee"></a>
  <a href="https://github.com/JustHackedOn/DRV-HEALTH/stargazers"><img alt="Stars" src="https://img.shields.io/github/stars/JustHackedOn/DRV-HEALTH?style=flat&color=3b82f6"></a>
  <a href="https://github.com/JustHackedOn"><img alt="Follow @JustHackedOn" src="https://img.shields.io/github/followers/JustHackedOn?label=follow&style=flat"></a>
  <img alt="License" src="https://img.shields.io/badge/license-MIT%20OR%20Apache--2.0-blue">
</p>

<p align="center">
  <img src="hds-rs/assets/screenshot-overview.png" alt="Rust-DRV overview" width="900">
</p>

## Features

- **Health, performance, temperature and life left** for every drive, scored by an
  engine that reproduces Hard Disk Sentinel 5.30.8's published behaviour, plus
  `modern` (NVMe/SSD-aware) and `raw` profiles.
- **Native desktop app**, GPU-rendered with [Rune](https://github.com/anomalyco/rune):
  no webview, no Electron. Glass look with six themes (five dark, one light), Windows 11
  Acrylic/Mica, Inter or Segoe UI Variable, and synthesized click sounds.
- **SMART attribute table** with thresholds, pre-fail flags and a plain-language
  explanation of every point added to or taken off a score.
- **Tray icon and background scans**: stays in the notification area, re-scans on a
  schedule and turns red when a drive reads warning or critical.
- **Read-only, always.** It never writes to a drive. Settings are remembered between runs.
- **Never guesses.** A value the drive did not report is shown as `n/a` with the reason,
  not as a made-up number.
- **CLI** (`hds`) for scripts and servers: `list`, `report`, `show`, `probe`, `--json`.

## Download

Get the latest build from **[Releases](https://github.com/JustHackedOn/DRV-HEALTH/releases/latest)**:

| platform | file | run |
|---|---|---|
| Windows 10/11 x64 | `rust-drv-<version>-windows-x86_64.zip` | `rust-drv.exe` (asks for administrator once, for raw SMART access) |
| Linux x86_64 | `rust-drv-<version>-linux-x86_64.tar.gz` | `./rust-drv` (asks through polkit for the drive read) |

Both archives also contain the `hds` command-line tool. Linux needs only the usual
desktop libraries (`libwayland-client0` or X11, `libxkbcommon0`), loaded at runtime.

## Build from source

```sh
cd hds-rs
cargo build --release          # target/release/rust-drv and target/release/hds
cargo test --workspace
```

On Windows the GNU toolchain needs MinGW-w64 binutils (`dlltool`, `as`, `windres`) on
`PATH`. Developer notes, architecture and the test plan are in
[`hds-rs/HANDOVER.md`](hds-rs/HANDOVER.md); the scoring specification is in
[`hds-rs/docs/scoring.md`](hds-rs/docs/scoring.md).

## Support the project

Rust-DRV is free and open source, built by [@JustHackedOn](https://github.com/JustHackedOn).
If it helped you catch a failing drive:

- ⭐ **[Star this repo](https://github.com/JustHackedOn/DRV-HEALTH)**: it helps others find it.
- 👤 **[Follow @JustHackedOn](https://github.com/JustHackedOn)** for updates and new tools.
- 🐞 **[Open an issue](https://github.com/JustHackedOn/DRV-HEALTH/issues)** with your drive
  model and `hds probe --out capture.json` output if a score looks wrong.

The app has the same links under **Appearance & settings → Support Rust-DRV**.

## Notice

Rust-DRV is an independent implementation. It is not Hard Disk Sentinel, is not
affiliated with its authors, and contains no HDS code, icons, language files or
licensing logic. Its HDS-compatible formulas come from a static analysis report that
lived in this repository until v0.7.0 and remains in the git history.

Licensed under either of MIT or Apache-2.0, at your option.
