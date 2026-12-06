# Rust-DRV — the `hds-rs` workspace

Cross-platform HDD/SSD/NVMe health inspector: SMART, temperature, performance
score and estimated remaining life, as a desktop app (`rust-drv`) and a CLI
(`hds`). The project overview, downloads and screenshots are in the
[top-level README](../README.md).

This is an independent Rust implementation. It is **not** Hard Disk Sentinel and
contains no HDS code, assets or language files. The formulas come from the
static reverse-engineering report that lived in this repository until v0.7.0
(still in the git history, commit `69c28d9`); `docs/scoring.md` is the
specification.

**Start here:** [`HANDOVER.md`](HANDOVER.md) — project map, current state, and
the Linux test plan (T1–T10) in one file. The measured results of that plan are
in [`docs/parity-linux.md`](docs/parity-linux.md).

## Status

| part | state |
|---|---|
| 0 — workspace, CI, lints | done |
| 1 — core model, ATA/NVMe/SCSI parsers, HDS import | done |
| 2 — capture/replay harness | done |
| 3 — Windows probe | done; elevated IDENTIFY + SMART data/thresholds verified on three SATA drives |
| 4 — Linux probe (`sysfs` + `SG_IO` + NVMe admin ioctl) | **verified on hardware** (Ubuntu 26.04, SATA SSD): health, performance, temperature, power-on — see `docs/parity-linux.md` |
| 5 — macOS probe (`diskutil` + `smartctl -j` bridge) | done, cross-checked only |
| 6 — scoring engine (`0.6.1+hds-5.30.8`) + parity harness | done, one documented gap |
| 7 — CLI: `list`, `report`, `probe`, `show`, `import-hds`, `--json` | done; `explain` / `watch` not written |
| 8 — history, 9 — reports, 10 — self-tests | not started |
| 12 — GUI: Rust-DRV, a native Rune desktop app (crate `hds-gui`, binary `rust-drv`, logic in `hds-view`) | done — overview, drive detail (identity, SMART table, notes), capture open/drop, six themes, glass, click sounds, saved settings, tray icon with background scans; read-only |
| 13 — packaging | release archives for Windows and Linux x86_64 (v0.7.0) |

## Build and verify

```sh
cargo fmt --all -- --check
cargo clippy --workspace --all-targets -- -D warnings
cargo test --workspace          # 163 tests
```

## Usage

```sh
# a saved HDS installation folder, no hardware needed
cargo run -p hds-cli -- import-hds fixtures/hds --out /tmp/hds.json
cargo run -p hds-cli -- report --capture /tmp/hds.json
cargo run -p hds-cli -- show --capture /tmp/hds.json ST500LM021

# live hardware (administrator / root)
hds report
hds probe --out live.json

# desktop dashboard — same engine, same numbers as the CLI
cargo run -p hds-gui
```

### Desktop UI

Rust-DRV (crate `hds-gui`, binary `rust-drv`) is a native, GPU-rendered window built with
[Rune](https://github.com/anomalyco/rune) (pure Rust: no webview, no HTML/JS).
It calls `hds-view` → `hds-probe` → `hds-smart` → `hds-score` and renders the
result, so a card and a `hds report` line can never disagree. `hds-view` holds
all scan orchestration and the view model and has no UI dependency, so it is
unit-tested on its own. The window is **read-only**, and raw devices are read
by an elevated copy of the same binary where needed:

- **Linux**: the unprivileged window collects through the desktop's polkit
  prompt (`pkexec rust-drv --elevated-scan <temp.json> [profile]`) and reads the
  result file. If the prompt is dismissed, the window still lists the drives,
  shows `n/a` scores, and the banner says why the elevated read did not run.
- **Windows**: release builds embed a manifest requesting administrator rights
  (`requireAdministrator`, `crates/hds-gui/build.rs`), so one UAC prompt gives
  complete SMART data. Debug builds leave it out so `cargo run` works from an
  ordinary shell (scores then show `n/a` with the "limited" banner).

A capture file (`sudo hds probe --out live.json`) can still be dropped on the
window, which is how you view data collected on another machine.

The privileged collector refuses to run without rights (so it can never stack a
second password prompt), and the window stops waiting after 120 s, kills the
child and falls back to the unprivileged scan. The Windows manifest/UAC steps
that need a real machine are in `docs/gui-windows-checklist.md`.

Rune is pre-release and pinned to one `dev` revision in the workspace
`Cargo.toml`, together with its `[patch.crates-io]` list (same rev). Bump them
together. Linux needs only the runtime libraries `libxkbcommon0` and
`libwayland-client0` (loaded with `dlopen`); no `-dev` packages. On Windows the
GNU toolchain needs MinGW-w64 binutils (`dlltool`, `as`) on `PATH`.

The logo lives in `assets/`: `make-logo.py` draws it (Pillow) and writes the
PNGs, the Windows `.ico` embedded by `build.rs` and the tray bitmaps;
`crates/hds-gui/src/logo.rs` draws the same geometry in the app. Settings are
kept in `%APPDATA%/rust-drv/settings.json` (Linux: `~/.config/rust-drv/`).

Headless checks, no display needed (debug builds):

```sh
cargo run -p hds-gui -- --list-scenes
cargo run -p hds-gui -- --scene overview --snap overview.png --size 1240x800
cargo run -p hds-gui -- --capture live.json   # open a capture at start
```

Without administrator rights the dashboard lists drives, shows `n/a` scores and
states which request was refused — the same rule as the CLI.

`hds report` prints one line per drive:

```
DEVICE                     MODEL                      BUS     HEALTH  PERF   TEMP   POWER-ON  VERDICT
\\.\PhysicalDrive0         SK hynix SC311 SATA 256GB  sata       n/a   n/a      -          -  unknown
```

## What it does not do

It does not guess. When a drive, a transport or a privilege level does not give
it the bytes, the score is `n/a` and a warning names the failing request. The
parity test in `crates/hds-score/tests/parity.rs` pins every number we claim to
reproduce from HDS, and `docs/parity.md` records the one known gap (health on
USB/vendor-attached drives: HDS 80 %, ours 100 %).

Raw SMART access needs administrator/root on every OS:

* **Windows** — an elevated shell; `hds list` works unelevated.
* **Linux** — root, or `setcap cap_sys_rawio+ep` on the binary.
* **macOS** — root; the probe currently delegates SMART to `smartctl`.
