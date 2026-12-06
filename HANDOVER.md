# Handover guide — Rust-DRV

One file to read before touching this project. It explains what the code is,
where the truth lives, what is already proven, and exactly what to test on
Linux.

Read this top to bottom once. It is written for a person **and** for an AI
assistant with no prior context.

---

## 1. What this project is

Rust-DRV is a **cross-platform disk health inspector** in Rust: it reads ATA
SMART / NVMe health logs / SCSI log pages and reports

* **health** (0–100 %),
* **performance** (0–100 %),
* **temperature** (°C),
* **estimated remaining lifetime** (days),

plus the raw evidence behind every number.

It is a *reimplementation of observed behaviour* of **Hard Disk Sentinel 5.30.8
PRO**, reverse engineered statically in a report
(kept in the git history, see below). It contains **no HDS code, icons, language files or
vendors' binaries**, and no licensing/nag/update logic.

Two directories matter:

```
DRV-HEALTH/                     ← the GitHub repo = the Cargo workspace (Rust-DRV)
├── README.md                   ← project page: features, downloads, support
├── HANDOVER.md                 ← this guide
├── Cargo.toml, Cargo.lock      ← workspace
├── crates/                     ← every crate (engine, probes, CLI, GUI)
├── docs/                       ← scoring spec, parity, development guide
├── fixtures/                   ← reference data every test uses
└── assets/                     ← logo sources, icons, screenshot
```

The reverse-engineering report (`01..10-*.md`, `RUST-PLAN.md`, `evidence/`)
was removed from the tree for v0.7.0 to keep the repo to the project itself.
It is still in the git history: `git show 69c28d9:04-storage-and-smart-engine.md`.

**Golden rule for the whole project:** never print a number that was not
derived from evidence. If an input is missing, the score is `None`/`n/a` plus a
note saying why. A fabricated `100 %` is a bug, not a feature.

---

## 2. Architecture in one page

```
probe (per OS)  →  RawDriveData (raw bytes)  →  parser (hds-smart)  →  DriveSnapshot
                                                                         │
                                                          hds-score ─────┤ (health/perf/temp/lifetime)
                                                                         │
                                                          hds-report ────┴→ text / JSON
```

* **Raw bytes are the boundary.** A probe never interprets SMART; it collects
  pages (ATA IDENTIFY + SMART data + thresholds, NVMe identify + health log,
  SCSI INQUIRY + log pages). Everything downstream is a pure function of those
  bytes, which is why the whole pipeline can be replayed from fixtures.
* **Captures** (`hds capture`, `Capture` JSON) store exactly those bytes, so a
  bug reproduced on one machine becomes a test on every machine.

### Crate map

| crate | role |
|---|---|
| `hds-core` | data model (`DriveSnapshot`, `SmartAttribute`, reports), errors, ids |
| `hds-smart` | ATA/NVMe/SCSI parsers, attribute catalogue, HDS `.hdd`/`.dat`/`.hdi` import |
| `hds-capture` | capture JSON (schema v1), `import_hds_dir` |
| `hds-probe` | `Probe` trait + mock/replay probes |
| `hds-probe-windows` | SetupAPI enumeration, `IOCTL_ATA_PASS_THROUGH`, legacy `SMART_RCV_DRIVE_DATA`, NVMe/SCSI ioctls |
| `hds-probe-linux` | sysfs enumeration, `SG_IO` ATA pass-through, `NVME_IOCTL_ADMIN_CMD`, SCSI |
| `hds-probe-macos` | `diskutil -plist` enumeration + `smartctl -j` page bridge |
| `hds-score` | the scoring engine: health, performance, temperature, lifetime, saturation |
| `hds-history` | on-disk history/state |
| `hds-report` | text detail, summary table, JSON |
| `hds-cli` | the `hds` binary |
| `hds-view` | UI-free scan orchestration (live / capture / Linux polkit collector) and the `GuiScan` view model |
| `hds-gui` | native Rune desktop dashboard over `hds-view`; scenes for headless `--snap` checks |

### CLI surface today

```sh
hds list                       # enumerate drives (works unelevated)
hds report                     # one line per drive: health, perf, temp, hours, verdict
hds report --json              # same, stable JSON (schema 1)
hds probe --out cap.json       # raw capture of every drive (needs root/admin)
hds show --capture cap.json [filter]
hds import-hds <dir> [--out cap.json]
```

Global flags: `--profile hds|modern|raw`, `--json`.

---

## 3. Where the truth lives (do not re-derive it)

| question | answer |
|---|---|
| which formula, which constant? | `docs/scoring.md` — every branch, every guard, every assumption |
| why do we believe the formula? | report §4.5.3–§4.5.5, §4.7 with function addresses: `git show 69c28d9:04-storage-and-smart-engine.md` |
| what evidence backs a claim? | evidence table E-01…E-21 (`git show 69c28d9:README.md`) + `evidence/ghidra/` dumps at the same commit |
| how close are we to HDS? | `docs/parity.md` — measured, with the one open gap |
| what is left to build? | `RUST-PLAN.md` §11–§13 at `69c28d9`, plus the open items in §8 below |

### The three health formulas (short form)

* **ATA** (`FUN_0050aad4`): sum of defect counters (attr 5, 183 `>>1`, 197+196,
  198) → curve `11…99 → ((v−10)/90)×50`, `100…300 → v/2`, `>300 → 9 %`, then
  `min()` with a per-attribute verdict and the model cap.
* **Class 2** (`FUN_0050c4d4`): mean of per-attribute saturation fractions
  (`FUN_0050c414`), fallback to a multiplicative counter model (`FUN_0050878c`).
* **Non-ATA** (`FUN_005091a0`): same accumulator, curve `71…99 → ((v−70)/30)×10`,
  `100…1200 → v/10`, `>1200 → 9 %`.

Performance has three unrelated formulas by transport class; temperature is a
resolution chain with a hard 2…98 °C sanity gate; lifetime is
`(budget − temp_days − power_on) × (health/100)²`. Details in
`docs/scoring.md`.

---

## 4. Current state: what is proven, what is not

**Proven (tests exist, numbers checked against an external source):**

* SMART/`.hdd`/`.dat`/`.hdi` parsing, including the corrected 66-byte record
  layout (raw starts at byte 6, not 5 — the report §8.1 was wrong there).
* `hds report` table on 7 real HDS fixtures.
* **Parity against HDS's own printed report** for one drive
  (`ST3500418AS`, `crates/hds-score/tests/parity.rs`):
  temperature **39 °C = 39 °C**, performance **100 % = 100 %**, power-on time
  within the documented 1 h sampling offset, remaining lifetime identical once
  HDS's health factor is applied (`1055 × 0.8² = 675`).
* Elevated Windows probes: enumeration + IDENTIFY work on real disks.

**Known open items (do not paper over):**

1. **Health parity gap on USB/vendor drives.** HDS printed 80 % where every
   recovered formula says 100 %. The capture was USB-attached (HDS's vendor
   `0x17` path) and the report also notes 3161 transfer errors, so the cause is
   either vendor counters we have not recovered or a transfer-error penalty.
   Pinned in `KNOWN_HEALTH_GAP` in `tests/parity.rs`.
2. **`FUN_0050c414` operand labels.** The arithmetic is exact (188-byte body,
   1.0 constant verified); whether the two bytes are "threshold" and "current"
   is conventional. Every class-2 score carries a note saying so.
3. **`(1 − v/30)` penalty factor** is read from an FPU constant (`[INF]`).
4. **Live SMART on Windows works** (verified 2026-12-06 on three SATA drives).
   The old "hypervisor guest" explanation was wrong: the SMART signature
   `0x4F`/`0xC2` was in the wrong task-file registers. See `docs/parity.md`.
5. No self-test, no watch/alerts, no GUI yet.

---

## 5. Linux: setup

### 5.1 Install Rust and build

```sh
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh -s -- -y --profile minimal
. "$HOME/.cargo/env"

cd DRV-HEALTH
rustc --version          # 1.85+ works; the workspace pins rust-version = 1.85
cargo build --release -p hds-cli
```

Binary: `target/release/hds`.

Prerequisites: `pkg-config` and a C toolchain are **not** needed (pure Rust, no
C deps); `git` is not needed either.

### 5.2 Privileges

Raw `SG_IO` / NVMe admin ioctls need root or `CAP_SYS_RAWIO`:

```sh
sudo ./target/release/hds report
# or, permanently, for one binary:
sudo setcap cap_sys_rawio,cap_dac_read_search+ep ./target/release/hds
```

`hds list` should work unprivileged (sysfs only).

### 5.3 Hardware expectations

* `hds` needs **real block devices** (`/dev/sdX`, `/dev/nvme0`). Containers,
  WSL and most VM guests do not expose SMART to the guest — expect the same
  `n/a` + warning behaviour described in `docs/parity.md`.
* If you are in a VM, read `fixtures/live/matrix.txt` first: it shows exactly
  what "SMART not forwarded" looks like on Windows. On Linux the equivalent
  symptom is `SG_IO` returning `EIO`/`EPERM` or the drive aborting.

---

## 6. Linux test plan (run in this order)

Record command, output and verdict for each; put results in a new
`docs/parity-linux.md`.

### T1 — build and unit tests (no hardware, must be 100 % green)

```sh
cargo fmt --all -- --check
cargo clippy --workspace --all-targets -- -D warnings
cargo test --workspace
```

Expected: fmt silent, clippy no output, **143 tests passed, 0 failed**.
If any test fails, stop and read the failing name — each maps to one formula.

### T2 — fixture replay (no hardware)

```sh
./target/release/hds import-hds fixtures/hds --out /tmp/hds.json >/dev/null
./target/release/hds report --capture /tmp/hds.json
```

Expected table (this exact text is the regression baseline):

```
DEVICE  MODEL  BUS  HEALTH  PERF  TEMP  POWER-ON  VERDICT
hds://…SAMSUNG…   SAMSUNG MZ7TE128HMGR-000L1  sata  96%   80%   30 C     33 d  healthy
hds://…SK_hynix…  SK hynix SC311 SATA 256GB   sata  95%   80%   36 C   1536 d  healthy
hds://…ST3500…    ST3500418AS                 sata 100%  100%   39 C    769 d  healthy
hds://…ST500…     ST500LM021-1KJ152           sata 100%   91%   37 C    735 d  healthy
hds://…WDC…       WDC WD2500AAKX-083CA1       sata  41%   75%   28 C   1840 d  critical
(+ two SCSI entries with `n/a` — they have no SMART table in the fixture)
```

Any difference here is a scoring regression, not a platform issue.

### T3 — parity test in detail

```sh
cargo test -p hds-score --test parity -- --nocapture
```

Expected lines (exact numbers):

```
temperature  HDS 39.0    ours 39.0
performance  HDS 100     ours 100
power-on     HDS 18471 h ours 18472 h
remaining    HDS 675 d   ours 1055 d
health       HDS 80%     ours 100%      ← documented gap, must stay 80/100
```

### T4 — enumeration on real hardware

```sh
sudo ./target/release/hds list
```

Expected: one line per physical disk, `sata`/`nvme` bus, model, serial, stable
id. Compare with `lsblk -d -o NAME,MODEL,SERIAL,SIZE,TRAN`.

Check specifically:

* every disk in `lsblk -d` appears (except `loop*`, `zram*`, `sr*`),
* `TRAN` matches `bus` (`sata`/`nvme`),
* **USB sticks**: they usually appear as `usb`/`scsi`; SMART may or may not work.

### T5 — live SMART read

```sh
sudo ./target/release/hds report
sudo ./target/release/hds probe --out /tmp/live-linux.json
```

Expected for each real disk:

* `health` a number (unless no defect attributes and no thresholds — then check
  `show` for the note),
* `temp` a plausible °C (2…98),
* `power-on` hours,
* no `probe_failed` warning.

If a drive shows `n/a`, run the detail view and read the warning:

```sh
sudo ./target/release/hds show --capture /tmp/live-linux.json <model>
```

Warning → cause map:

| warning | meaning |
|---|---|
| `SG_IO … EPERM` / `PermissionDenied` | not root, or missing `CAP_SYS_RAWIO` |
| `SG_IO … EIO` | drive/controller aborted the ATA pass-through (RAID mode, USB bridge, or hypervisor) |
| `SMART READ DATA failed: … status 0x51` | drive aborted SMART — usually a bridge or a controller in RAID mode |
| `NVMe admin command failed` | wrong device node, or kernel without `CAP_SYS_ADMIN` |
| `no temperature source passed the sanity gate` | SMART returned something outside 2…98 °C; the rejected value is in the note |

### T6 — cross-check against `smartctl` (independent second opinion)

If `smartmontools` is installed:

```sh
sudo smartctl -a /dev/sdX | head -40     # compare model, temp, power-on hours, attributes
```

Values must agree; if they disagree, capture both and open an issue — the
parsers live in `crates/hds-smart/src/ata.rs`.

### T7 — permission degradation (must not crash, must not fake)

```sh
./target/release/hds report        # as a normal user
```

Expected: exit code 0, drives listed, health/temp `n/a`, warnings naming the
privilege problem. **Never** a plausible-looking score.

### T8 — NVMe path (if the machine has an NVMe disk)

```sh
sudo ./target/release/hds show --capture /tmp/live-linux.json nvme
```

Expected: `nvme` block with `percentage_used`, `available_spare`,
`media_errors`, composite temperature; health comes from the modern model (HDS's
NVMe routine was never decompiled — the note says so).

### T9 — determinism

Run T5 twice, 30 s apart:

```sh
diff <(sudo ./target/release/hds report --json) <(sudo ./target/release/hds report --json)
```

Temperature may move; **health/performance must be identical**. A change there
means an unstable input (e.g. a counter that moves) or a sorting bug.

### T10 — record results

Create `docs/parity-linux.md` with: distro, kernel, `lsblk` output,
drive models, the table from T5, T6 comparison, and every `n/a` with its
warning. That file is the Linux half of `docs/parity.md`.

---

## 7. Troubleshooting

| symptom | cause / fix |
|---|---|
| `cargo: command not found` | `. "$HOME/.cargo/env"` |
| `error: linker 'cc' not found` | `sudo apt install build-essential` (only needed for `windows-sys`-free builds it is not — but harmless) |
| all drives `n/a`, no warnings | probe returned no raw payload; check `hds show` for `probe_failed` |
| `open /dev/sda: Permission denied` | run with `sudo` |
| SMART works in `smartctl` but not here | compare the task file: `crates/hds-probe-linux/src/sg.rs` should send `0xB0/0xD0`, features `0xD0`, LBA low `0x4F`, mid `0xC2`, count 1 |
| scores differ from the fixture baseline | `cargo test -p hds-score` first; the fixtures are the reference |
| `hds report` prints nothing | no drives enumerated; check `hds list` |

---

## 8. Next steps (in order)

1. **Linux verification** (T1–T10). Expected to pass unchanged; the only
   platform-specific code is `crates/hds-probe-linux`.
2. **Fill `docs/parity-linux.md`** and merge its numbers into `docs/parity.md`.
3. **Close the health gap** for USB/vendor drives — needs a capture from a real
   USB-attached drive plus an HDS report of the same moment (§10.2 item 6 in the
   report).
4. **macOS**: decide between the `smartctl` bridge (current, recommended) and a
   native IOKit binding, then run the same T1–T10 there.
5. **`hds explain <drive>`** — print the contributor list that the engine already
   collects (`health.contributors`, `performance.components`).
6. **`hds watch --interval`** — only print changes.
7. **Packaging**: `cargo-dist` or plain CI artefacts (Windows MSVC+GNU, Linux
   musl static, macOS universal).
8. **GUI**: done as a native Rune window (`hds-gui`); next is history graphs once Part 8 lands.

---

## 9. Rules for an AI assistant working here

1. **Read `docs/scoring.md` before changing any formula.** It names every
   assumption; changing a constant without updating it makes the docs lie.
2. **`crates/hds-score/tests/parity.rs` is a contract.** If your change moves a
   parity number, the test must fail — update `KNOWN_HEALTH_GAP` *and*
   `docs/parity.md` with the new evidence, never a tolerance.
3. **`ENGINE_VERSION`** in `crates/hds-score/src/lib.rs` must be bumped when a
   score changes for identical input.
4. **Never invent a value.** Missing input → `None` + note. The performance
   "no transfer mode → 100 %" bug was exactly this mistake.
5. **Keep raw bytes.** If you need new data, extend the probe and the capture
   schema, not the parser's assumptions.
6. **No HDS assets.** No `.lng`, icons, help text, or vendor CLIs in the repo.
7. Run the three checks before claiming success:
   `cargo fmt --all -- --check`, `cargo clippy --workspace --all-targets -- -D warnings`,
   `cargo test --workspace`.

---

## 10. Quick reference

```sh
# everything at once
cd DRV-HEALTH
cargo fmt --all -- --check && \
cargo clippy --workspace --all-targets -- -D warnings && \
cargo test --workspace

# the three commands that matter on a new machine
sudo ./target/release/hds list
sudo ./target/release/hds report
sudo ./target/release/hds probe --out live.json

# desktop dashboard (same engine, same numbers; read-only)
cargo run -p hds-gui
```

| file | why you would open it |
|---|---|
| `docs/scoring.md` | every formula and assumption |
| `docs/parity.md` | measured agreement with HDS + the open gap |
| `git show 69c28d9:04-storage-and-smart-engine.md` | the disassembly evidence |
| `crates/hds-score/src/{health,performance,temperature,lifetime,saturation}.rs` | the implementation |
| `crates/hds-probe-linux/src/{sg,nvme,enumerate}.rs` | Linux hardware access |
| `fixtures/hds/` | the reference data every test uses |
