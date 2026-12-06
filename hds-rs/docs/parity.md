# Parity with Hard Disk Sentinel 5.30.8

This file records what our engine reproduces exactly and what it does not. It is
deliberately short and deliberately strict: a number either matches, or it is
listed here with the evidence for why.

**Linux half:** [`parity-linux.md`](parity-linux.md) contains the results of the
test plan T1–T10 on real hardware (Ubuntu 26.04, SATA SSD), including the three
`SG_IO` defects that first made live SMART impossible there.

## The measurement

Hard Disk Sentinel was run on this machine and left two independent artefacts
for the same drive:

* `fixtures/hds/DISKDATA_ST3500418AS_9VMEM09R_CC38.{hdd,dat,hdi}` — the raw
  SMART snapshot HDS stored;
* `fixtures/hds/parity/20261029-233520_CHANGE197-1-0_ST3500418AS_9VMEM09R_CC38.txt`
  — the report HDS printed at 2026-10-29 23:35:20, with its own health,
  performance, temperature, power-on time and remaining-lifetime figures.

`crates/hds-score/tests/parity.rs` re-derives the report's numbers from the
snapshot and asserts them. Run it with output:

```
cargo test -p hds-score --test parity -- --nocapture
```

## Result

| field | HDS report | ours | verdict |
|---|---|---|---|
| model | ST3500418AS | ST3500418AS | match |
| current temperature | 39 °C | 39 °C | **exact** |
| performance | 100 % | 100 % | **exact** |
| power-on time | 769 d 15 h (18 471 h) | 769 d 16 h (18 472 h) | +1 h sampling offset |
| remaining lifetime | 675 d | 1 055 d | formula matches, health factor differs |
| health | 80 % | 100 % | **documented gap** |

### The +1 h

The `.hdd` block is appended by HDS one monitoring cycle after the report was
printed, so the snapshot it holds is one hour newer. The harness allows exactly
one hour and no more (`POWER_ON_TOLERANCE_HOURS`), which is a sampling offset,
not a formula tolerance.

### The lifetime difference is entirely the health difference

Both sides use `remaining = (budget − power_on) × (health/100)²` with the same
1825-day budget and the same attribute-9 extrapolation, which for this drive
yields 1 055 days at 100 % health. HDS prints 675 days:
`1055 × 0.8² = 675.2 → 675`. The harness asserts that identity, so if the
lifetime formula ever drifts the test fails even while health stays unchanged.

### The health gap (open)

HDS: **80 %**. Ours: **100 %**. Both recovered health formulas disagree with
HDS here:

* the ATA defect accumulator is `0` for this drive (attributes 5, 183, 197, 198
  all have raw `0`), which maps to 100 %;
* the class-2 saturation mean over its pre-failure attributes is also 100 %.

Two facts about the capture point at the explanation:

1. The report says the drive was reached over **USB Attached SCSI (UASP) SAT
   Standard USB/ATA**, i.e. HDS's vendor/USB detection type `0x17` path, whose
   named counters this project has not recovered.
2. The same report states **"3161 errors occurred during data transfer"** —
   attribute 187 raw is exactly 3161 — so a transfer-error penalty is also
   plausible.

We do not know which of the two produced 80 %, so the engine reports 100 % and
the harness pins the pair `(80, 100)`. Any change on either side fails the test
and forces this file to be updated with new evidence. This is tracked as item 6
of §10.2 in the main report (the `FUN_0050c414` operand question is item 6's
neighbour and is documented in `docs/scoring.md` §2.3).

## What has no ground truth yet

The other eight fixture drives have raw snapshots but no exported HDS report, so
their scores are covered by unit tests only. `cargo test` proves they are
deterministic and sane; it does not prove they equal what HDS would show. Live
verification needs an elevated run of both programs on the same machine — that
is Phase 2 of the plan.

## Live verification attempt (elevated, this machine)

Elevation works: `hds probe` run through an administrator prompt reports
`ELEVATED=yes` and reads IDENTIFY from all three drives (model, serial,
firmware, capacity, rotation rate, transfer mode). **SMART is not available on
this host at all**, and the evidence says it is the host, not the code.

`crates/hds-probe-windows/examples/smart_matrix.rs` was run elevated against
`\.\PhysicalDrive0…2` and every variant failed identically
(`fixtures/live/matrix.txt`):

| request | result |
|---|---|
| IDENTIFY via `IOCTL_ATA_PASS_THROUGH` | **OK** (page returned, checksum-consistent) |
| SMART READ DATA via `IOCTL_ATA_PASS_THROUGH`, DRDY set | ATA status `0x51`, error `0x04` (ABRT) |
| …same, DRDY cleared | ATA status `0x51`, error `0x04` |
| …via `IOCTL_ATA_PASS_THROUGH_DIRECT` | ATA status `0x51`, error `0x04` |
| …via legacy `SMART_RCV_DRIVE_DATA` (the HDS path, §4.7) | Win32 `1117` (I/O device error) |
| SMART ENABLE (`0xB0`/`0xD8`) via `SMART_SEND_DRIVE_COMMAND` | Win32 `1117` |

**Correction (2026-12-06): this was a bug in our code, not the host.** Every
SMART request put the `0x4F`/`0xC2` signature one register too low (LBA Low/Mid
instead of LBA Mid/High, i.e. cylinder low/high), so the drives aborted the
command as ATA requires. `HypervisorPresent: True` on this Gigabyte H81M-DS2V
only means Windows runs with Hyper-V/VBS; the disks are physical. With the
registers fixed (`crates/hds-probe-windows/src/ata.rs`, regression test
`smart_signature_sits_in_lba_mid_and_high`), an elevated probe reads SMART data
and thresholds from all three drives:

| drive | health | perf | temp | power-on |
|---|---|---|---|---|
| SK hynix SC311 SATA 256GB | 95 % | 80 % | 31 °C | 1555 d |
| ST500LM021-1KJ152 | 100 % | 91 % | 31 °C | 754 d |
| ST4000VX000-2AG166 | 100 % | 91 % | 28 °C | 186 d |

The first two drives are in the HDS fixtures from this same machine (95 % and
1536 d, and 735 d): same health, 19 more days powered on. The matrix below is
kept as the record of the buggy run.

Original (wrong) reading, kept for history:

Consequences:

* `hds` is behaving correctly: it reports `n/a` for health and temperature and
  names the failing request in the warning, instead of inventing a score.
* Live SMART verification needs the **physical** machine. Nothing in the code
  can work around a hypervisor that aborts the command.
* The legacy `SMART_RCV_DRIVE_DATA` path is now implemented and tried first,
  because it is what HDS uses and it is the accepted path on miniports that
  reject SMART through the pass-through ioctl. It is unverified here only
  because this host rejects both.
