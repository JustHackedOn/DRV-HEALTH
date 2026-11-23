# Rust reimplementation plan — cross-platform disk health CLI (HDS-class)

Status: **plan only, no code yet**
Source of truth: this report (`README.md` … `10-method-limitations-reproduction.md`) plus the
Ghidra dumps under `evidence/ghidra/`.
Target: a Rust tool that reports **real** HDD/SSD/NVMe health, performance score,
temperature, SMART data and estimated remaining life on **Windows, Linux and macOS** —
CLI first, GUI later.

---

## 0. What we are building, and what we are not

**Building**

- A native, memory-safe, read-only-by-default disk health tool.
- The same *class* of information Hard Disk Sentinel (HDS) 5.30.8 produces:
  drive identity, ATA/SMART/NVMe/SCSI data, health %, performance %, temperature,
  max/min temperature, power-on hours, estimated remaining lifetime, self-tests,
  history, alerts, reports.
- A transparent scoring engine with three profiles:
  - `hds` — reproduces the reverse-engineered HDS 5.30.8 arithmetic as closely as the
    evidence allows (default, for parity).
  - `modern` — NVMe/SSD-aware scoring based on vendor-standard fields
    (`percentage_used`, spare, media errors, critical warning, thermal throttle).
  - `raw` — no score, only measured values.

**Not building / not copying**

- No HDS code, icons, language files, help text, `.lng` strings, or bundled vendor CLIs.
- No licensing/activation/evaluation/nag logic, no affiliate links, no update channel.
- No `_Ransom` scheduled task, no Defender Controlled Folder Access exemption,
  no kernel driver (HDS shipped EldoS RawDisk as `detrd64.dll`), no arbitrary
  "execute program on alert" sink, no plaintext credentials in an INI.
- No claim that a 100 % heuristic score means the drive is safe. Raw evidence is always
  shown next to every score.

**Legal note:** HDS is proprietary. This is a functional reimplementation from observed
behaviour, not a code copy. Get a legal review before public distribution, especially for
the name ("HDS-compatible" may be a trademark problem) and for any vendor CLI integration.
Do not redistribute third-party RAID CLIs; detect and invoke an installed copy, or parse
their public JSON output only.

---

## 1. What the report actually gives us (engineering extract)

| # | HDS behaviour (report section) | Consequence for our design |
|---|---|---|
| 1 | Raw device handles + `DeviceIoControl`: `\\.\PhysicalDriveN`, `\\.\SCSI*`, ATA/SMART/NVMe/SCSI pass-through (§4.1–4.3) | Native per-OS backends; no WMI as the primary path. Privilege is unavoidable for raw SMART. |
| 2 | ATA IDENTIFY + SMART READ DATA `0xD0` + SMART READ THRESHOLDS `0xD1`; 512-byte pages; cached 66-byte records (§4.5.2, §4.7.1) | Parse the standard 512-byte pages ourselves; keep raw bytes for audit. |
| 3 | Attribute semantics: id, flags (bit 0 = pre-failure), current, worst, threshold, 6-byte raw, vendor status text (§4.4, §8.1–8.2) | Own attribute catalog (names/descriptions in our words), data-driven quirks table. |
| 4 | Health is a per-attribute verdict switch + 4 defect-attribute accumulator + two-segment curve + `min()` (§4.5.3) | Implement `hds` profile exactly; keep every constant and guard in one documented module. |
| 5 | Three different performance formulas by transport class (§4.5.4) | Model transport class explicitly; do not force one formula on all drives. |
| 6 | Temperature is a 4-stage resolution with per-model offsets, Samsung decoders, sanity window 2…98 °C (§4.7) | Temperature module separate from SMART table; source + confidence recorded. |
| 7 | Remaining lifetime = attr 9 linear extrapolation, 5-year budget, temperature-day penalty, `(health/100)²`, 1000-day cap (§4.5.5) | Needs persistent history (temperature days) and a documented date model. |
| 8 | Self-tests: short/extended/conveyance, surface test, seek test; background thread (§3.4, §4.7) | P1: SMART self-test; P2: benchmark/surface test with strong warnings. |
| 9 | On-disk state: `.hdd` snapshots, `.dat` interpretation, `.hdi` identify, `.sta` history, INI (§8) | SQLite + JSON; plus `hds import-hds` to migrate/compare existing data. |
| 10 | Alerts: SMTP, sound, event log, NET SEND, run-program, shutdown/panic; HTTP 61220 / TCP 61230; DDNS (§6) | Modern secure subset: desktop notify, e-mail (TLS), webhook, syslog/journald/Event Log; HTTPS-only read API, token auth, localhost default. |
| 11 | RAID layer = vendor console tools renamed `.dll`, spawned hidden, stdout scraped (§5.1.1) | Optional adapters; prefer vendor JSON/XML output; never ship their binaries; read-only first. |
| 12 | Security posture: no ASLR/DEP/CFG, SYSTEM service, single-password HTTP, INI secrets (§9) | Our design must be the opposite: memory-safe, least privilege, helper RPC, keychain, TLS, signed builds. |

### Parity matrix

| capability | HDS | v1 CLI | later |
|---|---|---|---|
| enumerate internal/external/USB drives | yes | **P0** | — |
| ATA identify (model/serial/fw/RPM/transfer mode/NCQ/TRIM) | yes | **P0** | — |
| SMART attributes + thresholds + raw | yes | **P0** | — |
| health % | yes | **P0** | — |
| performance % | yes | **P0** | — |
| current temperature | yes | **P0** | — |
| max/min temperature, daily history | yes | P1 | — |
| remaining lifetime estimate | yes | P1 | — |
| SMART self-test (short/extended) | yes | P1 | — |
| JSON / text / HTML report | yes | P1 | — |
| watch/monitor + alerts | yes | P1 | — |
| NVMe full SMART log | partial | **P0** | — |
| SCSI/SAS log pages | partial | P1 | — |
| RAID vendor arrays | yes (aggregator) | — | P2 |
| surface/seek benchmark | yes | — | P2 |
| GUI + tray + desktop panel | yes | — | P2 |
| remote web status | yes (insecure) | — | P2 (secure) |
| multi-language UI | 40 languages | — | P3 |
| licensing / affiliate / updater | yes | **never** | — |

---

## 2. Architecture

```
┌────────────┐   ┌────────────┐   ┌────────────┐
│  hds CLI   │   │  hds GUI   │   │ hds-agent  │   (later)
└─────┬──────┘   └─────┬──────┘   └─────┬──────┘
      └────────────────┼────────────────┘
                       ▼
              ┌─────────────────┐
              │   hds-engine    │  orchestration, timeouts, merge, history
              └────┬───────┬────┘
                   │       │
        ┌──────────▼─┐   ┌─▼────────────┐
        │ hds-score  │   │ hds-report   │
        └────────────┘   └──────────────┘
                   │
        ┌──────────▼─────────────────────────────┐
        │ hds-probe (trait + replay backend)     │
        └───┬──────────────┬──────────────┬──────┘
            ▼              ▼              ▼
     hds-probe-win   hds-probe-linux  hds-probe-macos
            └──────────────┴──────────────┘
                           ▼
                    hds-smart (parsers, catalog)
                           ▼
                       hds-core (model)
```

**Core rules**

- `hds-core`, `hds-smart`, `hds-score`, `hds-report` are platform-independent and
  `unsafe`-free.
- `unsafe` only in the three platform crates, behind a narrow trait.
- One `DriveProbe` trait; each OS returns the same normalized model plus raw pages.
- Every probe has a timeout. A hung `DeviceIoControl`/`ioctl` is a real failure mode on a
  dying disk; run each drive on its own worker and mark it `unresponsive`, never freeze
  the whole scan.
- Parsers are total functions over bytes: no panic, no unbounded allocation, fuzz targets.
- The engine can run without root and return `permission_denied` with a clear hint;
  it never silently fabricates values.

---

## 3. Workspace layout

```
hds-rs/
  Cargo.toml                     # workspace, shared lints, MSRV
  rust-toolchain.toml
  crates/
    hds-core/                    # model, ids, units, errors, config, time
    hds-smart/                   # ATA SMART/IDENTIFY, NVMe, SCSI parsers + catalog
    hds-probe/                   # DriveProbe trait, registry, replay backend, orchestrator
    hds-probe-windows/           # SetupAPI, DeviceIoControl, ATA/NVMe/SCSI pass-through
    hds-probe-linux/             # sysfs, SG_IO, NVMe ioctl, /proc, optional CLI adapters
    hds-probe-macos/             # IOKit, DiskArbitration, ATA SMART, NVMe SMART
    hds-score/                   # hds/modern/raw profiles, lifetime, explainability
    hds-history/                 # SQLite schema, migrations, retention
    hds-report/                  # text, JSON, HTML, CSV, HDS-report diff
    hds-cli/                     # binary `hds`
    hds-agent/                   # (P1) daemon, rules, alert sinks, HTTPS API
    hds-gui/                     # (P2) Tauri v2 app
    hds-capture/                 # capture/replay bundles for tests and bug reports
  fixtures/
    ata/  nvme/  scsi/  hds/     # sanitized raw pages + golden JSON
  docs/
    scoring.md  json-schema.md  platforms.md  threat-model.md
```

Recommended crates: `clap`, `serde`/`serde_json`, `thiserror`, `tracing`,
`rusqlite` (bundled), `time`/`chrono`, `tabled` or `comfy-table`, `minijinja`,
`rayon`, `insta`, `proptest`, `cargo-fuzz`, `windows`/`windows-sys`, `libc`/`nix`,
`core-foundation`/`io-kit-sys`, `keyring`, `lettre`, `reqwest`, `axum`.
License: dual MIT/Apache-2.0 for our code; audit dependencies with `cargo-deny`.

---

## 4. Data model (schema v1)

```rust
pub struct DriveSnapshot {
    pub schema_version: u16,
    pub collected_at: OffsetDateTime,
    pub host: HostInfo,
    pub drive: DriveIdentity,
    pub smart: Option<SmartData>,
    pub nvme: Option<NvmeSmart>,
    pub scsi: Option<ScsiHealth>,
    pub health: HealthReport,
    pub performance: PerformanceReport,
    pub temperature: TemperatureReport,
    pub lifetime: Option<LifetimeReport>,
    pub partitions: Vec<Partition>,
    pub warnings: Vec<Warning>,
}

pub struct DriveIdentity {
    pub stable_id: String,          // model:serial:wwn, hashed short form for CLI
    pub os_path: String,            // \\.\PhysicalDrive0 | /dev/sda | disk0
    pub index: u32,
    pub bus: BusKind,               // Ata | Sata | Nvme | Scsi | Sas | Usb | Virtual | Unknown
    pub model: String,
    pub serial: Option<String>,
    pub firmware: Option<String>,
    pub wwn: Option<String>,
    pub capacity_bytes: u64,
    pub logical_sector: u32,
    pub physical_sector: u32,
    pub rotation_rpm: Option<u32>,  // 0 / None = SSD
    pub power_on_hours: Option<u64>,
    pub smart_capable: bool,
    pub smart_enabled: bool,
    pub transfer: Option<TransferMode>,
}

pub struct SmartAttribute {
    pub id: u8,
    pub name: &'static str,         // our catalog, not HDS text
    pub flags: u16,
    pub current: u8,
    pub worst: u8,
    pub threshold: u8,
    pub raw: [u8; 6],
    pub raw_u64: u64,
    pub status: AttrStatus,         // Ok | PreFail | Failing | Unknown
}
```

JSON shape (stable, versioned):

```json
{
  "schema_version": 1,
  "collected_at": "2026-11-22T13:00:00Z",
  "host": { "os": "windows", "arch": "x86_64", "elevated": true },
  "drives": [{
    "stable_id": "samsung-ssd-870-evo:S6PENX0T123456",
    "os_path": "\\\\.\\PhysicalDrive1",
    "identity": { "model": "Samsung SSD 870 EVO 1TB", "serial": "S6PENX0T123456",
                  "firmware": "SVT02B6Q", "bus": "sata", "capacity_bytes": 1000204886016,
                  "rotation_rpm": null, "power_on_hours": 4210 },
    "smart": { "attributes": [ { "id": 5, "name": "Reallocated Sector Count",
                                 "current": 100, "worst": 100, "threshold": 10,
                                 "raw": 0, "status": "ok" } ] },
    "health": { "score": 100, "profile": "hds", "verdict": "healthy",
                "contributors": [] },
    "performance": { "score": 100, "profile": "hds", "components": {} },
    "temperature": { "current_c": 34, "max_c": 41, "source": "smart:194",
                     "confidence": "high" },
    "lifetime": { "remaining_days": 1200, "capped": true, "health_factor": 1.0 }
  }]
}
```

Units: bytes, °C, hours, days, seconds. No locale-dependent numbers in JSON.

---

## 5. Part-by-part plan

Estimates assume one experienced Rust developer with access to the hardware matrix.
Hardware access, not code, is the long pole.

### Part 0 — Decisions, skeleton, CI (0.5–1 day)

- Confirm 3 open decisions (§14): GUI stack, default profile, v1 scope.
- `cargo new` workspace, crate skeletons, shared lints:
  `#![forbid(unsafe_code)]` in safe crates, `unsafe_op_in_unsafe_fn` deny,
  `clippy::pedantic` selected, rustfmt, MSRV pinned.
- CI: Linux + Windows + macOS build/test, `cargo-deny`, `cargo-audit`, `insta` review.
- `docs/scoring.md` stub with report references and a "verified vs assumed" table.

**Done when:** `cargo test --workspace` passes on all three OSes with empty stubs.

### Part 1 — Core model, SMART parsers, attribute catalog (3–4 days)

- 1a **ATA SMART page parser** (512 bytes, 30 × 12-byte entries):
  id, flags, current, worst, raw[6], threshold from the thresholds page.
- 1b **ATA IDENTIFY parser**: words 10–19 serial, 23–26 firmware, 27–46 model,
  49 capabilities, 60–61 LBA28, 63/88 transfer modes, 76/77/80/81/82/83/84/86/87
  command sets, 100–103 LBA48, 106 physical/logical sector size, 169 TRIM,
  217 nominal RPM, 222 transport major.
- 1c **NVMe**: Identify Controller (0x06 CNS=1), SMART/Health log page 0x02:
  critical warning, composite temperature + 8 sensors, available spare/threshold,
  percentage used, data units read/written, host commands, busy time, power cycles,
  power-on hours, unsafe shutdowns, media errors, error log entries, warning/critical
  composite time.
- 1d **SCSI/SAS**: INQUIRY standard + VPD 0x80/0x83, READ CAPACITY 0x25/0x9E,
  LOG SENSE pages 0x02/0x03/0x0D/0x2F/0x37 (write/read errors, temperature,
  informational exceptions, background scan).
- 1e **Attribute catalog**: id → our name, class (life/defect/performance/
  temperature/informational), flags semantics, threshold expectation, quirk notes.
  Keep vendor quirks in a data table (Samsung 840 wear bug, Crucial CT128, VERTEX2
  58 °C, per-model temperature offsets), not scattered `if model.contains(...)`.
- 1f **Tests**: known-good pages from the report, all-0x00/all-0xFF, truncated,
  random; `proptest` invariants; `cargo-fuzz` targets for each parser.

**Done when:** every parser has fixtures and fuzz targets; no parser can panic on
arbitrary bytes; `hds-smart` has ≥ 90 % line coverage on parser paths.

### Part 2 — Capture / replay harness (1–2 days)

- `hds-capture` writes a sanitized bundle: OS, permissions, enumeration, raw pages
  (base64), identify, NVMe log, SCSI pages, ioctl status, errors, timestamps.
- `hds-probe` gets a `ReplayBackend` that serves bundles as drives.
- Use it for CI without hardware, bug reports, and parity tests.
- Add `hds capture --out bundle.json` to the CLI later (Part 7).

**Done when:** a captured bundle reproduces the exact JSON report on a machine with no
drives/permissions.

### Part 3 — Windows backend (4–6 days)

- Enumeration: SetupAPI `GUID_DEVINTERFACE_DISK`, `SetupDiGetDeviceInterfaceDetail`,
  `CreateFileW`; `IOCTL_STORAGE_GET_DEVICE_NUMBER`,
  `IOCTL_STORAGE_QUERY_PROPERTY` (device/adapter/protocol-specific),
  `IOCTL_DISK_GET_DRIVE_GEOMETRY_EX`, `IOCTL_DISK_GET_LENGTH_INFO`,
  `IOCTL_STORAGE_GET_HOTPLUG_INFO`; volume → disk extents via
  `IOCTL_VOLUME_GET_VOLUME_DISK_EXTENTS`.
- ATA SMART: `IOCTL_SMART_GET_VERSION`, `IOCTL_SMART_RCV_DRIVE_DATA`
  (0xD0/0xD1) **and** `IOCTL_ATA_PASS_THROUGH_DIRECT` with `ATA_PASS_THROUGH_EX`
  (Features 0xD0/0xD1, Command 0xB0) — whichever the device accepts.
- SCSI fallback: `IOCTL_SCSI_PASS_THROUGH_DIRECT` + ATA PASS-THROUGH (16) 0x85
  (SAT), INQUIRY, LOG SENSE.
- NVMe: `IOCTL_STORAGE_PROTOCOL_COMMAND` (`ProtocolTypeNvme`,
  `NvmeDataTypeLogPage`, health log 0x02; Identify 0x06), plus
  `StorageDeviceProtocolSpecificProperty` where available.
- Optional WMI/COM fallback for friendly names and `MSFT_StorageReliabilityCounter`
  (wear/temperature/power-on hours on some NVMe); never the only path.
- Admin: detect elevation; `--elevate` relaunch via `ShellExecuteW runas` (CLI only);
  clear error text otherwise.
- Hotplug: rescan on demand; optional `CM_Register_Notification` for the agent/GUI.
- Timeouts: per-drive worker + watchdog; `CancelIoEx` best-effort; `unresponsive` state.

**Done when:** on a test box, SATA HDD, SATA SSD and NVMe each produce correct
identity + SMART/NVMe + temperature; USB-SATA bridge works via SAT or reports a precise
"bridge does not pass SMART" warning; non-elevated run fails gracefully.

### Part 4 — Linux backend (3–5 days)

- Enumeration: `/sys/block/*`, `/sys/class/nvme/*`, `/dev/disk/by-id`,
  `queue/rotational`, sector sizes, `device/{model,vendor,rev,serial,wwid}`,
  `vpd_pg80/83`, `/proc/partitions`, `/proc/mounts`.
- ATA: `SG_IO` with `ATA PASS-THROUGH (16)` 0x85 (protocol 4, PIO Data-In,
  command 0xB0, features 0xD0/0xD1), 12-byte 0xA1 fallback, `HDIO_DRIVE_CMD`
  fallback for old kernels.
- NVMe: `NVME_IOCTL_ADMIN_CMD` with `nvme_admin_cmd` (Get Log Page 0x02,
  Identify 0x06), `NVME_IOCTL_IO_CMD` fallback.
- SCSI: `SG_IO` INQUIRY/LOG SENSE/READ CAPACITY.
- Permissions: root or `CAP_SYS_RAWIO`/`CAP_SYS_ADMIN`; ship a sample udev rule
  for a `disk-health` group (read-only open) and a polkit policy for the agent.
- RAID: `/proc/mdstat`, `mdadm --detail --scan`, `dmsetup`, `dmraid`; vendor
  adapters (`storcli`, `perccli`, `ssacli`, `arcconf`, `tw_cli`, `sas2ircu`,
  `sas3ircu`) only if installed, JSON/XML preferred, read-only.
- Containers/VMs: detect virtual disks and report `smart_capable=false` honestly.

**Done when:** same acceptance as Windows on Ubuntu/Fedora/Arch, including
mdraid/LVM/dm-crypt member mapping and a USB bridge.

### Part 5 — macOS backend (4–6 days, includes a spike)

- Enumeration: IOKit `IOBlockStorageDevice`/`IOMedia` properties (`BSD Name`,
  vendor/product/revision/serial, size, removable, whole), DiskArbitration for
  volumes, `diskutil list -plist` optional.
- ATA SMART: open `IOATASMARTInterface` user client on the ATA/AHCI storage
  service, `SMARTEnableDisableOperations`, `SMARTExecuteCommand` with
  0xD0/0xD1, 512-byte buffer. Requires root.
- NVMe: **spike first** — determine the supported IOKit NVMe SMART path on the
  target macOS versions (Intel + Apple Silicon). If no stable public interface,
  fall back to `smartctl -j` when installed and clearly label the source.
  `system_profiler SPNVMeDataType -json` gives identity but not full SMART.
- Temperature: ATA 194/190; NVMe composite; never fake.
- USB: most bridges do not expose SMART on macOS; report the limitation.
- Privilege/packaging: root CLI; GUI helper via `SMAppService` (macOS 13+) or
  `SMJobBless`; hardened runtime + notarization.

**Done when:** Intel Mac with SATA SSD and Apple Silicon Mac with internal NVMe
both report identity + temperature + health; unsupported USB bridge gives a
precise warning, not a wrong number.

### Part 6 — Scoring engine (3–4 days)

- 6a **Formal spec extraction**: turn the decompiled functions into a table of
  constants/guards with line references; resolve the known ambiguities:
  seek-component default (the dump sets 25 before the attr-8 loop), class-2
  operand roles, `0x5d/0x0b` overrides, per-model offset table, HDS history cadence.
- 6b **`hds` profile**:
  - ATA health: accumulator over attrs 5, 183 (`>>1`), 197+196 (both >99 and
    5/198 absent), 198; two-segment curve; `>300 → 9`; clamp; `min()` with
    per-attribute candidates (0xAD/3000, 0xB1 band + Samsung 840, 0xCA +
    Crucial CT128, 0xFF type 0x1a, 0xBB MTRON); quirks table.
  - Non-ATA health: same machinery, different curve (71…99, 100…1200, >1200).
  - Class-2 health: mean of saturation-ratio fractions `1 − (sat−b)/(sat−a)`,
    sat 100/200/253; special cases; or multiplicative counter model when no table.
  - ATA performance: `min(50, cur/max×50)` + 25 − `min(25,pending)` + seek
    (default 25, attr 8 override), SATA-6G sentinel, clamp, SSD 80 cap.
  - Class-2 performance: max over `flags & 4` attributes of
    `(cur−thr)/(100−thr)×100`, 0 if under threshold, 100 if none qualify.
  - Vendor/USB 0x17 performance: `100 × Π(1 − min(count,200)/30)`, floor 7.
- 6c **`modern` profile**: NVMe `percentage_used`, spare, critical warning,
  media errors, unsafe shutdowns, thermal throttle; ATA pending/reallocated/
  uncorrectable weighting; documented, not pretending to be HDS.
- 6d **Lifetime**: attr 9 linear extrapolation, 1825-day budget (or configured),
  temperature-day penalty, `(health/100)²`, 1000-day display cap, <95 days
  suppression. Charge the temperature penalty **once per calendar day** using the
  daily max (documented deviation from HDS's per-record charging).
- 6e **Explainability**: every score returns contributors with input, formula,
  weight, and a one-line reason. `hds explain` prints them.

**Done when:** golden tests from real drives match HDS integers on the `hds`
profile (or the mismatch is explained in `docs/scoring.md`), and `modern` is
covered by NVMe spec tests.

### Part 7 — CLI v1 (3–4 days)

```
hds scan [--json] [--all] [--no-usb] [--timeout 10s]
hds list
hds show <drive> [--smart] [--identify] [--json] [--explain]
hds health [<drive>] [--profile hds|modern|raw] [--watch 5s]
hds temp [<drive>] [--watch] [--max]
hds smart <drive> [--raw] [--thresholds] [--csv]
hds test <drive> --short|--extended|--conveyance [--wait] [--abort]
hds report [--format text|json|html|md|csv] [--out FILE] [--all]
hds history <drive> [--days 30] [--csv]
hds explain <drive>
hds doctor
hds capture --out bundle.json
hds import-hds <dir>          # seed history from .sta/.hdd/.hdi
hds parity --hds-report FILE  # diff our report against an HDS text report
hds config get|set
hds completions bash|zsh|fish|powershell
```

- Drive selectors: stable id, short hash, `pd0`, `/dev/sda`, `nvme0`, `disk0`,
  model substring; ambiguous input lists candidates.
- Global flags: `--json`, `--jsonl`, `--quiet`, `--verbose`, `--color auto|always|never`,
  `--timeout`, `--no-elevate`.
- Exit codes: `0` healthy, `1` warning, `2` critical, `3` permission/IO error,
  `4` drive not found, `5` unsupported, `64` usage.
- TTY: colored table; pipe: plain TSV/JSON. No color codes in JSON.
- `hds doctor` checks: elevation, pass-through support, driver/filter issues,
  USB bridge, NVMe protocol support, `smartctl` presence, DB writability.
- Never auto-run destructive tests; `--yes` required for write/self-test actions.

**Done when:** a user can run `hds scan`, `hds show`, `hds health`, `hds temp`,
`hds report --format json` on all three OSes and script against the JSON.

### Part 8 — History, state, migration (2–3 days)

- SQLite (WAL) with migrations:
  `drives`, `samples`, `attributes`, `daily_temps`, `events`, `tests`, `settings`.
- Stable identity: model + serial + WWN; fallback model + capacity + port, flagged.
- Sampling default 300 s; retention config; daily rollups for min/max/avg temp.
- Import HDS `.sta` (history counters), `.hdd`/`.dat` (snapshots/interpretation),
  `.hdi` (identify), and the INI thresholds, so existing users keep history and
  we can validate parity.
- Export/backup as JSON; no proprietary binary format.

**Done when:** 30 days of samples survive restarts; `hds history` and max/min temp
work; HDS import is idempotent.

### Part 9 — Reports (2 days)

- Text: fixed-width summary, identity, health/performance, temperature extremes,
  SMART table, partitions, warnings.
- JSON: schema v1, stable field names, no locale formatting.
- HTML: single file, inline CSS, no external assets, printable.
- CSV: attributes and history.
- `hds parity`: parse an HDS text report and diff health/performance/temp/
  lifetime/SMART fields; print a table of matches and mismatches with inputs.

**Done when:** report snapshots are stable and `hds parity` catches a deliberately
changed attribute.

### Part 10 — Self-tests and benchmarks (3–4 days)

- SMART self-test: short (0x01), extended (0x02), conveyance (0x03), abort (0x00),
  status via SMART READ DATA (self-test log 0x06), progress + LBA.
- Surface/read benchmark: sequential/random read, optional verify; **off by
  default**, explicit warning, read-only first. Do not implement write/refresh
  until there is a strong safety design (HDS shipped a kernel driver for this;
  we will not).
- Seek/response-time benchmark with temperature + CPU overlay (GUI later).
- Results stored in `tests` and included in reports.

**Done when:** self-test runs on SATA and NVMe, survives disconnect, and never
blocks the scan thread.

### Part 11 — Monitor daemon and alerts (4–5 days)

- `hds-agent`: interval collection, rule engine, state machine, alert dedupe.
- Rules: health below threshold, temp above threshold, pending/reallocated growth,
  attribute below threshold, self-test failed, drive disappeared, lifetime < 90 d,
  SMART read failure.
- Sinks: desktop notification, e-mail (lettre, TLS/STARTTLS), webhook/ntfy,
  Slack/Discord, syslog/journald/Windows Event Log.
- Secrets in OS keychain (`keyring`), config file 0600, no plaintext passwords.
- Optional HTTPS read-only API: bind `127.0.0.1` by default, bearer token,
  TLS required for non-loopback, no command execution, audit log.
- No DDNS/updater/affiliate code.

**Done when:** a temperature threshold fires once, not every sample; credentials
never appear in logs; API cannot mutate drives.

### Part 12 — GUI (10–15 days, after CLI is stable)

- Recommended: **Tauri v2** (Rust core reused directly, React/Svelte front-end,
  uPlot charts, native tray via plugin). Alternatives: `egui` (pure Rust, less
  polished), `Slint` (small, declarative).
- Screens: Dashboard (drive cards: health/perf/temp/lifetime/verdict),
  Drive detail tabs (Overview, SMART, Temperature, Performance, Information, Log,
  Tests), History, Alerts, Settings, About.
- Charts: temperature (current/daily min/max/avg), health/performance trend,
  transfer rate (optional benchmark).
- Tray: temperature + color state; click → dashboard; alerts via native notify.
- Privilege: unprivileged UI + privileged helper from the start
  (Windows service, Linux systemd + polkit, macOS `SMAppService`) exposing a
  narrow RPC: enumerate, read snapshot, start/stop self-test. No raw IOCTL RPC.
- Design: own visual language, no HDS icons/layout; accessibility, dark/light,
  keyboard navigation; use the `frontend-design` skill when we get there.

**Done when:** GUI and CLI show identical numbers from the same snapshot; helper
can be uninstalled cleanly; app works without admin for viewing cached data.

### Part 13 — Packaging, signing, CI, hardware matrix (4–6 days)

- Windows: MSI/MSIX (WiX or Tauri bundler), signed; optional winget manifest.
- Linux: `.deb`, `.rpm`, AppImage; systemd unit for agent; udev/polkit files.
- macOS: universal `.dmg`, notarized, hardened runtime, helper signed.
- Reproducible builds, SBOM (`cargo-cyclonedx`), `cargo-audit`, `cargo-deny`,
  checksums, signed release notes.
- CI: build/test all OSes; self-hosted hardware runner for nightly SMART tests.
- Hardware matrix: SATA HDD (Seagate/WD/Toshiba), SATA SSD (Samsung/SK hynix/
  Crucial), NVMe (Samsung/WD/Kioxia), USB-SATA (JMicron/ASMedia/Realtek),
  USB-NVMe, SAS/RAID (LSI/Adaptec/HP), Apple Silicon, VMs (VMware/VirtualBox/
  Hyper-V/QEMU), eMMC/SD.

**Done when:** a fresh user on each OS can install, run `hds doctor`, and get a
correct report; uninstall leaves no service/driver/task behind.

### Part 14 — Hardening and v1 release (2–3 days)

- Threat model: untrusted device strings, malformed SMART pages, vendor CLI
  output, config files, remote API. Parsers fuzzed; lengths checked; no shell.
- No `unsafe` outside FFI; `cargo-geiger` review; dependency audit.
- Least privilege: read-only default; write/test actions explicit; helper RPC
  allowlist; no arbitrary exec; no kernel driver.
- Privacy: no telemetry by default; opt-in diagnostics bundle (sanitized).
- Docs: install, permissions, supported hardware, scoring formulas, JSON schema,
  troubleshooting, limitations (USB bridges, RAID, VMs, Apple Silicon).
- v1.0 tag; changelog; known-issues list.

**Done when:** security review checklist is green and the hardware matrix has no
open P0 bug.

---

## 6. Platform implementation notes

### Windows

- Prefer `IOCTL_ATA_PASS_THROUGH_DIRECT` (buffer alignment matters) and fall back
  to `IOCTL_SMART_RCV_DRIVE_DATA`; the report observed both `0x7C084`/`0x7C088`
  and ATA taskfile commands 0xD0/0xD1.
- `IOCTL_STORAGE_PROTOCOL_COMMAND` is the NVMe path; some drivers reject it, so
  keep `StorageDeviceProtocolSpecificProperty` and WMI as fallbacks.
- Intel RST / RAID mode can hide physical drives; report "controller hides member
  disks" instead of guessing.
- `\\.\PhysicalDriveN` needs admin; do not run the whole GUI elevated.

### Linux

- `SG_IO` is the portable path; `HDIO_DRIVE_CMD` is legacy. Some USB bridges need
  the 12-byte ATA pass-through or only support a subset of log pages.
- NVMe ioctl structs must match the kernel UAPI; use `libc`/`nix` and static
  asserts on size/offset.
- `/dev/nvmeX` permissions are usually root-only; document the udev rule and
  warn that group access is a security trade-off.
- Device-mapper/LVM/mdraid: map logical volumes to members; never claim a
  member is healthy because the array is healthy.

### macOS

- ATA SMART user client is the only native path for SATA; it is root-only.
- Apple Silicon internal NVMe is the biggest unknown: spike IOKit NVMe SMART
  early, and keep `smartctl -j` as an explicit, labelled fallback.
- Most USB bridges cannot pass SMART; do not infer temperature from the bridge.
- Notarization and helper signing are release blockers, not afterthoughts.

### Replay and CI

- Every backend returns raw pages; the replay backend feeds them back. This keeps
  scoring tests deterministic and lets users attach a bundle to a bug report.

---

## 7. Scoring specification (v1 target)

This is the port target; Part 6 turns it into code + tests. Report references in
brackets. All outputs are integers 0…100 unless stated.

### 7.1 Inputs

- SMART attribute record: `id`, `flags`, `current` (normalized), `worst`,
  `threshold`, `raw[6]` (little-endian words at +7/+9/+0xB in the cached record).
- ATA IDENTIFY: current/max transfer mode fields, SATA generation sentinel,
  rotation rate, power-on hours fallback.
- NVMe SMART log, SCSI log pages.
- History: first sample, daily max temperature, power-on seconds.

### 7.2 ATA health (`hds` profile) [§4.5.3]

```
acc = 0
if attr5 present and model not SAMSUNG_SSD and guard5==0:        acc += raw5
if attr183 present and guard183:                                 acc += raw183 >> 1
if raw197 > 99 and raw196 > 99 and attr5==0 and attr198==0:      acc += raw197 + raw196
if attr198 present and guard198:                                 acc += raw198

score = 100
if 11 <= acc <= 99:   score = ((acc - 10) / 90) * 100 / 2
elif 100 <= acc <= 300: score = acc / 2
if acc > 300 and score > 9: score = 9
clamp(score, 0, 100)
score = min(score, candidate)   # candidate starts at 100
```

Candidates: 0xAD raw/3000 → `100 − pct`; 0xB1 normalized in 90…99 with Samsung
840 POH<720 workaround; 0xCA `100 − raw` with Crucial CT128 → 0; 0xFF only for
type 0x1a; 0xBB MTRON path. Non-ATA uses the same accumulator with the
71…99 / 100…1200 / >1200 curve. Class 2 is the mean saturation-ratio model.
Vendor 0x17 is multiplicative counters.

### 7.3 Performance [§4.5.4]

```
# ATA
perf = min(50, cur_mode / max_mode * 50)      # 50 if both 0 or fields equal
if sata6g_sentinel: perf = 50
perf += 25 - min(25, pending_sectors)
seek = 25                                     # default; attr 8 may override
perf += seek
perf = clamp(perf, 0, 100)
if ssd_with_known_controller and model in list and perf > 80: perf = 80

# class 2
score = 0; considered = 0
for attr in 1..30 where flags & 4:
    if current < worst: return 0
    v = current >= 101 ? 100 : (worst == 100 ? 0 : (current-worst)/(100-worst)*100)
    score = max(score, round(v)); considered += 1
if considered == 0: score = 100

# vendor/USB 0x17
score = 100
for counter in [DRQ Time Outs, Other Time Outs, Bus Faults]:
    score *= (1 - min(counter, 200)/30)
score = max(score, 7); clamp(score, 0, 100)
```

Open item: the dump sets the seek accumulator to 25 before the attr-8 loop, so
"clean" drives stay at 100; confirm the exact override condition and rounding in
Part 6 before locking the constant.

### 7.4 Temperature [§4.7]

1. attr 194 raw word; for drives with <10 attributes, subtract the per-model
   offset (`194=32,...` profile); if raw > 1024, use normalized.
2. attr 231 fallback; reject 58 °C for VERTEX2.
3. attr 190 fallback.
4. transport fallback (vendor slots / vendor data block).
5. Samsung decoders: `(238 − raw)/3`, `(253 − raw)/3`, sum encoding
   `(normalized + raw) − rawbyte` when the sum is 140…160.
6. sanity: outside 2…98 °C → unknown (`?`), except the SMS200S3120G whitelist.
7. NVMe: composite sensor + individual sensors; source recorded.

Never display a value that failed the sanity gate; show `?` and the reason.

### 7.5 Lifetime [§4.5.5]

```
budget = configured_days > 0 ? configured_days : 1825
if 0 <= attr9 < 100:
    total_life = power_on_seconds / ((100 - attr9) / 100)
    if not ssd_family and total_life < budget: budget = total_life
remaining = budget - temp_penalty_days*86400 - power_on_seconds
remaining = remaining * (health/100)^2
if remaining < 1000 days: display days (suppress <95)
else: "more than 1000 days"
```

Temperature-day penalty: ≥56 °C +30, ≥52 +15, ≥48 +5, ≥44 +1; integer field
≥70 +30, ≥65 +15, ≥60 +3, >54 +1. We charge once per day from the daily max
(documented deviation; HDS charges per history record).

### 7.6 Known ambiguities (status after Part 6)

| ambiguity | state |
|---|---|
| seek-component default and attr-8 override semantics | **closed**: default 25, replaced by `trunc(saturation_fraction)` only for the model-profile list (`docs/scoring.md` §3.1) |
| which two record bytes `FUN_0050c414` compares, score or residual | **half open**: the call sites consistently pass `(+6, +4)` and the output is a 0…1 fraction used as a score; the *label* of each byte stays an assumption (`docs/scoring.md` §2.3), reported in every class-2 note |
| `0x5d → 0`, `0x0b → 50` override scope | **open**, applied as transport-level overrides |
| per-model temperature offset table contents | **open**: shipped empty and editable, no encrypted database |
| HDS history sampling cadence, per-record temperature charge | **open**: each supplied sample is charged; the cadence is not modelled |

If an ambiguity cannot be resolved from the dumps, implement the most defensible
interpretation, mark it `assumed` in `docs/scoring.md`, and expose it in
`hds explain`.

---

## 8. Security and privilege model

| concern | HDS 5.30.8 | our design |
|---|---|---|
| process privilege | GUI/service often SYSTEM/admin | unprivileged CLI/UI + narrow privileged helper |
| memory safety | C++/Delphi, no ASLR/DEP/CFG | Rust, ASLR/DEP/CFG by default, fuzzed parsers |
| remote access | plaintext HTTP, single password, TCP control port | HTTPS-only, token auth, localhost default, read-only |
| secrets | INI `0000` obfuscation | OS keychain, 0600 config |
| alert actions | arbitrary `ExecuteApp` as SYSTEM | fixed sinks only; no shell |
| kernel driver | EldoS RawDisk shipped as `.dll` | none; read-only user-mode pass-through |
| system changes | scheduled task, Defender exemption, drive icons | none by default; explicit opt-in only |
| supply chain | renamed vendor CLIs, UPX, encrypted DB | no bundled vendor binaries; SBOM + signed builds |

Helper RPC (v1): `list()`, `snapshot(id)`, `start_self_test(id, kind)`,
`abort_self_test(id)`, `status()`. No generic IOCTL, no file write, no exec.
Windows: named pipe with ACL; Linux: Unix socket + polkit; macOS: XPC via
`SMAppService`.

---

## 9. Testing and "exactness" validation

**Layers**

1. Parser unit tests with real pages from fixtures.
2. Property tests: never panic, lengths, monotonic invariants.
3. Fuzz: ATA SMART, thresholds, IDENTIFY, NVMe log, SCSI pages, HDS text report.
4. Snapshot tests for JSON/text/HTML (`insta`).
5. Replay integration tests on all OSes in CI.
6. Hardware tests on the matrix, nightly.
7. Fault injection: truncated page, all 0xFF, random, huge counters, hung ioctl,
   permission denied, drive removed mid-scan.
8. Soak: 7-day watch, memory/FD stability.
9. Performance: 8-drive scan < 2 s warm, binary < 15 MB, RSS < 50 MB.

**Parity definition**

For the same drive and the same raw pages, with the `hds` profile:

- SMART current/worst/threshold/raw: exact match.
- Temperature: exact integer match, or a documented source difference.
- Health/performance: exact integer match to HDS; if not, the mismatch is a
  known ambiguity listed in `docs/scoring.md`, and `hds explain` shows why.
- Lifetime: exact day count, or ±1 day due to sampling/time zone.
- `hds parity --hds-report` automates the diff and stores the inputs.

Capture at least one HDS report per drive class (SATA HDD, SATA SSD, NVMe, USB,
SAS) during Part 2/6; sanitize serials before committing.

---

## 10. Risks and mitigations

| risk | impact | mitigation |
|---|---|---|
| USB-SATA bridges block SMART | no health/temp on many externals | SAT pass-through, multiple CDB variants, precise "unsupported" message, optional `smartctl` fallback |
| NVMe protocol differences / drivers | missing NVMe data | `IOCTL_STORAGE_PROTOCOL_COMMAND` + protocol-specific property + WMI fallback; per-drive capability flag |
| Apple Silicon NVMe SMART is undocumented | macOS gap | early IOKit spike; labelled `smartctl` fallback; document limitation |
| RAID hides members | wrong/missing drives | detect controller, list arrays, do not guess; optional vendor adapters (P2) |
| HDS formulas are heuristics | false confidence | show raw evidence + contributors; `modern` profile; verdict text; no "safe" claim |
| Ambiguous decompiled branches | parity mismatch | formal spec + golden tests + `assumed` markers + explain output |
| Hung disk I/O | frozen tool | per-drive worker + watchdog + `unresponsive` state; optional process isolation |
| Privilege escalation via parsers | serious | Rust + fuzz + narrow helper RPC + no exec + least privilege |
| Vendor CLI licensing | legal | never bundle; invoke installed tools only; prefer JSON; legal review |
| Trademark/name | legal | own brand; "compatible" wording reviewed; no HDS assets |
| Hardware matrix cost | schedule | start with 3 drives per OS; expand with community bundles |

---

## 11. Milestones

| milestone | scope | target |
|---|---|---|
| M0 | Parts 0–2: workspace, parsers, fixtures, replay | week 1–2 |
| M1 | Windows + Linux probe, `hds scan/list/show/health/temp` | week 2–4 |
| M2 | macOS probe, scoring `hds` profile, JSON/text report | week 4–5 |
| M3 | history, `hds parity`, self-test, beta CLI | week 5–6 |
| M4 | monitor/alerts, hardening, packages, **v1.0 CLI** | week 7–8 |
| M5 | GUI + helper, tray, charts | week 9–12 |
| M6 | RAID adapters, benchmark, polish | after v1.1 |

If a Windows-only CLI MVP is needed sooner: Parts 0–1, a minimal Windows probe,
and `hds scan/list/show/health/temp` can ship in ~2 weeks; Linux/macOS follow.

---

## 12. Open decisions

1. **GUI stack:** Tauri v2 (recommended: reuse Rust core, good charts, native
   tray) vs `egui` (pure Rust, simpler) vs `Slint`.
2. **Default scoring:** `hds` parity (recommended for "same tool" fidelity) vs
   `modern` (recommended for NVMe accuracy) vs show both side by side.
3. **v1 scope:** core CLI only (recommended first) vs include monitor + alerts vs
   include RAID adapters.

---

## 13. Immediate next actions (after approval)

- [ ] Confirm §12 decisions.
- [x] Create the workspace and CI (Part 0). Workspace, lints, rustfmt, toolchain
      pin, `.gitignore` and a GitHub Actions workflow exist; only Windows has been
      exercised locally so far.
- [x] Write the parser fixtures from the report's hex samples and capture one real
      drive per class. Real HDS `.hdd`/`.hdi`/`.dat`/`.sta` snapshots are copied to
      `hds-rs/fixtures/hds/`, and the corrected `.hdd`/`.dat`/`_scsi.hdi` layouts are
      documented in §8.
- [x] Build the replay backend and a `hds-smart` CLI test harness (Part 2).
      `hds capture`/`ReplayProbe`/`import-hds`/`show`/`list`/`--json` work against
      the fixtures, and the capture JSON round-trips.
- [x] Implement the Windows probe proof-of-concept: enumerate, ATA SMART, NVMe log,
      temperature, JSON output (Part 3). Enumeration, ATA IDENTIFY/SMART,
      NVMe Identify/Health and SCSI INQUIRY/LOG SENSE are implemented; raw
      payload collection still needs an elevated real-hardware run.
- [x] Implement the Linux backend (Part 4): sysfs enumeration, `SG_IO` ATA
      PASS-THROUGH (16) with a 12-byte `0xA1` fallback, SCSI INQUIRY/VPD/LOG
      SENSE, and `NVME_IOCTL_ADMIN_CMD` Identify / Get Log Page. Cross-checked
      with `cargo clippy --target x86_64-unknown-linux-gnu`.
- [x] Implement the macOS backend (Part 5): `diskutil -plist` enumeration and the
      `smartctl -j` bridge that rebuilds native ATA/NVMe pages. Cross-checked
      with `cargo clippy --target aarch64-apple-darwin`.
- [x] Extract the formal scoring spec (Part 6). `hds-rs/docs/scoring.md` states every
      constant, guard and assumption for health, performance, temperature and
      lifetime, including the `FUN_0050c414` operand question; the engine ships as
      `0.6.0+hds-5.30.8`.
- [x] Parity harness against HDS's own exported report (part of Part 6):
      `crates/hds-score/tests/parity.rs` + `hds-rs/docs/parity.md`. Temperature,
      performance and power-on time match; the remaining lifetime formula matches
      once the health factor is applied; health itself is a documented gap
      (HDS 80 %, ours 100 %) on a USB-attached capture.
- [ ] Run HDS and our tool on the same machine **live** and store an elevated
      parity report (Phase 2). Blocked on elevation, not on code.

### Progress log

| date | part | state |
|---|---|---|
| 2026-11-22 | Part 0 | workspace, CI, lint/format policy, crate skeletons |
| 2026-11-22 | Part 1 | core model, ATA/NVMe/SCSI parsers, attribute catalog, HDS snapshot import, real fixtures |
| 2026-11-22 | Part 2 | capture schema v1, replay/mock probes, CLI `import-hds`/`show`/`list`/`probe` |
| 2026-11-23 | Part 3 | Windows backend: SetupAPI enumeration, ATA/NVMe/SCSI pass-through; `hds list` verified on three real drives |
| 2026-11-23 | Part 4 | Linux backend: sysfs + `SG_IO` + NVMe admin ioctl; cross-target clippy clean |
| 2026-11-23 | Part 5 | macOS backend: `diskutil` + `smartctl -j` page bridge; cross-target clippy clean |
| 2026-11-23 | Part 6 | scoring spec `docs/scoring.md`, parity harness + `docs/parity.md` against the real HDS report; engine 0.6.0 |
| 2026-11-23 | Part 7 | CLI `report` summary table (text + `--json` schema 1); `hds-report` golden-style tests |
| 2026-11-23 | handover | `hds-rs/HANDOVER.md` (project map + Linux test plan T1–T10), legacy `SMART_RCV_DRIVE_DATA` path, `smart_matrix` diagnostic, live-run evidence in `fixtures/live/` |

Known gaps carried forward:

* `hds-smart` has fixture coverage but no fuzz targets or coverage gate yet.
* Live SMART payloads are still unverified: an elevated run *did* happen
  (`ELEVATED=yes`), IDENTIFY works on all three disks, but every `0xB0` SMART
  command aborts. The host is a hypervisor guest (`HypervisorPresent: True`) with
  emulated SATA disks, so SMART is never forwarded — see
  `hds-rs/docs/parity.md` and `fixtures/live/matrix.txt`. Verification needs the
  physical machine; the tool reports `n/a` plus the failing request in the
  meantime.
* Health parity is open for USB/vendor-attached drives (see `docs/parity.md`);
  the ATA and class-2 formulas themselves are covered by the harness.
* `hds explain` and `hds watch` from Part 7 are not written yet.
