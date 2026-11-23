# hds-rs

Cross-platform HDD/SSD/NVMe health inspector: SMART, temperature, performance
score and estimated remaining life. CLI first; GUI later.

This is an independent Rust implementation. It is **not** Hard Disk Sentinel and
contains no HDS code, assets or language files. The formulas come from the
static reverse-engineering report in `../` — see `../RUST-PLAN.md` for the plan
and `docs/scoring.md` for the specification.

**Start here:** [`HANDOVER.md`](HANDOVER.md) — project map, current state, and
the Linux test plan (T1–T10) in one file. The measured results of that plan are
in [`docs/parity-linux.md`](docs/parity-linux.md).

## Status

| part | state |
|---|---|
| 0 — workspace, CI, lints | done |
| 1 — core model, ATA/NVMe/SCSI parsers, HDS import | done |
| 2 — capture/replay harness | done |
| 3 — Windows probe | done; elevated IDENTIFY/NVMe/SCSI verified, SMART blocked because this host is a VM guest |
| 4 — Linux probe (`sysfs` + `SG_IO` + NVMe admin ioctl) | **verified on hardware** (Ubuntu 26.04, SATA SSD): health, performance, temperature, power-on — see `docs/parity-linux.md` |
| 5 — macOS probe (`diskutil` + `smartctl -j` bridge) | done, cross-checked only |
| 6 — scoring engine (`0.6.0+hds-5.30.8`) + parity harness | done, one documented gap |
| 7 — CLI: `list`, `report`, `probe`, `show`, `import-hds`, `--json` | done; `explain` / `watch` not written |
| 8 — history, 9 — reports, 10 — self-tests | not started |
| 12 — GUI: Tauri v2 desktop dashboard (`hds-gui`) | done — dashboard, drive detail (identity, SMART table, notes), capture replay; read-only |
| 13 — packaging | later |

## Build and verify

```sh
cargo fmt --all -- --check
cargo clippy --workspace --all-targets -- -D warnings
cargo test --workspace          # 143 tests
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

`hds-gui` is a Tauri v2 window over the existing engine: it calls
`hds-probe` → `hds-smart` → `hds-score` and renders the result, so a card and a
`hds report` line can never disagree. It is **read-only**, and it never runs the
webview as root — raw devices are read by an elevated copy of the same binary:

- **Linux**: the unprivileged window collects through the desktop's polkit
  prompt (`pkexec hds-gui --elevated-scan <temp.json> [profile]`) and reads the
  result file. If the prompt is dismissed, the window still lists the drives,
  shows `n/a` scores, and the banner says why the elevated read did not run.
- **Windows**: the app manifest requests administrator rights at launch
  (`requireAdministrator`), so one UAC prompt gives complete SMART data.

A capture file (`sudo hds probe --out live.json`) can still be dropped on the
window, which is how you view data collected on another machine.

The privileged collector refuses to run without rights (so it can never stack a
second password prompt), and the window stops waiting after 120 s, kills the
child and falls back to the unprivileged scan. The Windows manifest/UAC steps
that need a real machine are in `docs/gui-windows-checklist.md`.

Linux build prerequisites (build only, not runtime): `pkg-config`,
`libwebkit2gtk-4.1-dev`, `libgtk-3-dev`, `libsoup-3.0-dev`,
`libjavascriptcoregtk-4.1-dev`. The UI itself has no bundler and no npm
packages: `crates/hds-gui/ui` is static HTML/CSS/JS, embedded at build time.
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
