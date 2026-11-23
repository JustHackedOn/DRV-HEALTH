# Linux verification (T1–T10)

The Linux half of `docs/parity.md`. Everything here was produced on one real
machine, in the order of the test plan in `HANDOVER.md` §6. Numbers, commands
and failures are recorded as they happened; nothing is inferred.

## Environment

| item | value |
|---|---|
| distro | Ubuntu 26.04.1 LTS |
| kernel | `7.0.0-44-generic` (`x86_64`) |
| hardware | Lenovo `20HRCTO1WW`, bare metal (`systemd-detect-virt` → `none`) |
| storage controller | Intel Sunrise Point-LP SATA, AHCI mode (`8086:9d03`) |
| drive | SSSTC `CV8-8E128-HP`, serial `UHANC01ZTDVV5M`, firmware `V881`, 119.2 GiB, SATA, SSD |
| devices | one disk (`/dev/sda`, `/dev/sg0`); no NVMe, no USB, no RAID |
| toolchain | `cargo`/`rustc` 1.100.0 |
| privileges | tests marked *root* were run through an elevated prompt; everything else as uid 1000 |
| other tools | `hdparm` 9.x installed; `smartmontools` **not** installed |

## T1 — build, fmt, clippy, unit tests

```sh
cargo fmt --all -- --check                          # exit 0
cargo clippy --workspace --all-targets -- -D warnings   # exit 0
cargo test --workspace                              # 146 passed, 0 failed
```

Two Linux-only blockers were found on the first run and fixed before the rest of
the plan could pass:

1. `crates/hds-probe-windows/examples/smart_matrix.rs` was not cfg-gated, so
   `--all-targets` tried to compile a Windows ioctl matrix on Linux
   (`windows_sys` / `OsStrExt` unresolved, 7 errors). Every item is now
   `#[cfg(windows)]` and other hosts get a one-line stub `main`.
2. Two clippy `doc_markdown` findings introduced by the fixes below.

The count is 146 in this tree (the handover's 143 predates the tests added with
the fixes below).

## T2 — fixture replay (no hardware)

```sh
./target/release/hds import-hds fixtures/hds --out /tmp/hds.json
./target/release/hds report --capture /tmp/hds.json
```

Matches the baseline in `HANDOVER.md` §6 T2 exactly, including the two SCSI
entries with `n/a`:

```
DEVICE                     MODEL                      BUS     HEALTH  PERF   TEMP  POWER-ON  VERDICT
hds://DISKDATA_Generic_Fl~ Generic Flash Disk         scsi       n/a   n/a      -         -  unknown
hds://DISKDATA_SAMSUNG_MZ~ SAMSUNG MZ7TE128HMGR-000L1 sata       96%   80%   30 C      33 d  healthy
hds://DISKDATA_SCSI____DI~ SCSI    DISK               scsi       n/a   n/a      -         -  unknown
hds://DISKDATA_SK_hynix_S~ SK hynix SC311 SATA 256GB  sata       95%   80%   36 C    1536 d  healthy
hds://DISKDATA_ST3500418A~ ST3500418AS                sata      100%  100%   39 C     769 d  healthy
hds://DISKDATA_ST500LM021~ ST500LM021-1KJ152          sata      100%   91%   37 C     735 d  healthy
hds://DISKDATA_WDC_WD2500~ WDC WD2500AAKX-083CA1      sata       41%   75%   28 C    1840 d  critical
```

## T3 — parity harness

```sh
cargo test -p hds-score --test parity -- --nocapture
```

```
power-on       HDS 18471 h      ours 18472 h
health         HDS 80%          ours 100%
remaining      HDS Some(675) d  ours Some(1055) d
temperature    HDS Some(39.0)   ours Some(39.0)
performance    HDS Some(100)    ours Some(100)
test result: ok. 5 passed; 0 failed
```

Identical to `docs/parity.md`: the +1 h sampling offset, the health gap
pinned as `(80, 100)`, and the lifetime difference fully explained by it.

## T4 — enumeration

```sh
./target/release/hds list          # unelevated
lsblk -d -o NAME,MODEL,SERIAL,SIZE,TRAN,ROTA
```

| field | ours | `lsblk` |
|---|---|---|
| node | `/dev/sda` | `sda` |
| bus | `sata` | `sata` |
| serial | `UHANC01ZTDVV5M` | `UHANC01ZTDVV5M` |
| rotational | solid state (`rota 0`) | `ROTA 0` |
| capacity | 119.2 GiB | 119.2G |
| **model** | `ATA SSSTC CV8-8E128-` | `SSSTC CV8-8E128-HP` |

`loop*` pseudo-devices are filtered correctly; every real disk appears once.

**Open finding (cosmetic).** The model is truncated because it is built from
sysfs, where `/sys/block/sda/device/model` is literally `SSSTC CV8-8E128-`
(18 chars). The ATA IDENTIFY page this probe now reads successfully carries the
full `SSSTC CV8-8E128-HP` — `hdparm -I` prints it. Identity assembly should
prefer IDENTIFY model/serial/firmware when the page is present; until then the
short form is what the report shows, and the stable id is built from it.

## T5 — live SMART read (*root*)

First run, unfixed `SG_IO` path:

```
ATA IDENTIFY failed:      ATA-16: status=0x02 … sense=[70,00,0B,…]; ATA-12: …
SMART READ DATA failed:   ATA-16: status=0x02 … sense=[F0,00,0B,04,51,A0,01,0A,…]
```

Status `0x51` / error `0x04` (ABRT) for *every* ATA command, IDENTIFY included,
on a bare-metal AHCI laptop whose SMART answer `hdparm` reads happily — i.e. not
the bridge/RAID/hypervisor case the warning map lists. Two defects in
`crates/hds-probe-linux/src/sg.rs` (see “Defects fixed” below).

After the fix:

```sh
sudo ./target/release/hds report
sudo ./target/release/hds probe --out /tmp/live-linux3.json
```

```
DEVICE      MODEL                 BUS   HEALTH  PERF  TEMP  POWER-ON  VERDICT
/dev/sda    ATA SSSTC CV8-8E128-   sata     98%   80%  41 C    19 d    healthy
```

Detail view: 21 SMART attributes, `power-on 472 h`, `temp 41.0 C (smart:194)`,
`health 98% (healthy)`, `perf 80%`, no `probe_failed` warning, and the remaining
notes are the two informational ones about the packed attribute-194 word.

Every expected field is present: health is a number, the temperature is inside
2…98 °C, power-on hours are read, and the drive is not reported `n/a`.

## T6 — independent cross-check

`smartmontools` is not installed, so the second opinion came from `hdparm -I`
(legacy `HDIO_DRIVE_CMD` path, independent of our `SG_IO`):

| field | `hdparm -I` | ours |
|---|---|---|
| model | `SSSTC CV8-8E128-HP` | `ATA SSSTC CV8-8E128-` (sysfs, see T4) |
| serial | `UHANC01ZTDVV5M` | `UHANC01ZTDVV5M` |
| firmware | `V881` | `V881` |
| transport | Serial ATA, SATA 3.0 | `sata`, solid state |
| SMART supported | `SMART feature set`, `error logging`, `self-test`, `SCT` | health/perf/temperature derived from the SMART table |

`hdparm -I` does not print the SMART attribute table on this version, so there
is no second opinion for individual attributes or for the 41 °C reading. That
comparison needs `smartmontools`; it is the next thing to install on this host.

## T7 — permission degradation (unelevated)

```sh
./target/release/hds report      # exit 0
```

```
/dev/sda   ATA SSSTC CV8-8E128-   sata   n/a  n/a  -  -  unknown
```

with `[error] permission denied: /dev/sda` and
`[warn] no health score could be derived`. No fabricated score, no crash,
exit code 0 — exactly the required behaviour.

## T8 — NVMe path

Not exercised: this machine has no NVMe device (one SATA SSD). The NVMe code
path remains covered only by unit tests and cross-target compilation.

## T9 — determinism

```sh
sudo ./target/release/hds report --json > a.json; sleep 30
sudo ./target/release/hds report --json > b.json
diff a.json b.json      # no output
```

Health, performance, power-on hours and remaining days are identical across the
two runs 30 s apart.

## Defects found and fixed in this pass

All three are in the Linux path and were found by following this test plan; none
of them changes a scoring formula, so `ENGINE_VERSION` is unchanged.

1. **Wrong SAT protocol number** (`sg.rs`). `cdb[1]` used `3 << 1` (non-data) for
   a PIO data-in command, so the SATL sent a data-in transfer as non-data. Now
   `4 << 1`, matching `sat_device::ata_pass_through` in smartmontools'
   `scsiata.cpp`.
2. **Wrong CDB flags and IDENTIFY length** (`sg.rs`). `cdb[2]` is now `0x0E`
   (`t_dir` from device, `byte_block`, `t_length` = 2, no `ck_cond`), and
   IDENTIFY sends `SECTOR_COUNT` = 1 because the transfer length comes from that
   register when `t_length` = 2.
3. **SMART signature in the wrong task-file registers** (`sg.rs`). The 0x4F/0xC2
   signature is `CYL_LOW`/`CYL_HIGH`, i.e. `LBA_MID`/`LBA_HIGH`; sending it as
   `LBA_LOW`/`LBA_MID` makes every drive abort SMART with `0x51`/`0x04`. This was
   the difference between `n/a` and real health on this machine.

Also added while here:

* **`SMART ENABLE OPERATIONS` retry** (`sg.rs`): if a SMART read is aborted, the
  probe now issues `0xB0`/`0xD8` (no data phase) and retries once, like HDS and
  smartctl. Not needed on this drive — the retry path is still unexercised live.
* **Packed attribute-194 handling in `SmartData::temperature_c`**
  (`hds-core/src/model.rs`): the parser now applies the documented “raw word
  above 1024 → use the normalized value” rule, so it no longer emits
  “No temperature sensor produced a value inside the sanity window.” for a drive
  whose temperature the scoring chain then reports correctly (41 °C here). The
  reported value is unchanged; the contradictory warning is gone.

Every fix has a CDB-level unit test pinning the exact bytes smartmontools sends,
so a future edit cannot silently reintroduce them.

## Open items from this run

1. **Identity should prefer ATA IDENTIFY** over sysfs for model/serial/firmware
   (T4): the sysfs model is truncated on this drive.
2. **`smartmontools` cross-check (T6) not done** — install it and compare
   attributes, temperature and power-on hours against `hds smart`.
3. **NVMe (T8) untested** — needs a machine with an NVMe device.
4. **USB bridge** untested; the ABRT warning map assumes the bridge/RAID case,
   which this run disproved as the only cause of `0x51`.
5. **Health parity for this drive** is unknown, not verified: there is no HDS
   report for it. 98 % / 80 % / 41 °C are our numbers, consistent across runs,
   not yet compared with Hard Disk Sentinel.
