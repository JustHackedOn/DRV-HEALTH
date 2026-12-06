# Scoring specification (`hds` profile)

Everything here is implemented in `crates/hds-score`. The source of truth is the
reverse-engineering report (removed from the tree for v0.7.0; read it with
`git show 69c28d9:04-storage-and-smart-engine.md`) — sections §4.5.3 (health), §4.5.4
(performance), §4.5.5 (lifetime) and §4.7 (temperature) — plus the Ghidra
listings under `evidence/ghidra/`. `ENGINE_VERSION` in
`crates/hds-score/src/lib.rs` is bumped whenever a number changes for identical
input.

Three profiles exist: `hds` (parity with Hard Disk Sentinel 5.30.8), `modern`
(NVMe/SSD-aware) and `raw` (measured values, no score). This document describes
`hds`, because that is the one a parity claim can be made about.

## 0. Two rules that shape everything

1. **No fabricated numbers.** If the inputs for a formula are missing, the score
   is `None`, the verdict is `unknown`, and a note says why. A missing attribute
   never becomes `0 %`.
2. **Assumptions are labelled.** Where an operand could not be recovered, the
   note text says so and this document says so. Nothing is guessed silently.

## 1. Transport class selection

`DAT_007dc6b8` in HDS picks the formula family. `DriveContext::new` rebuilds it
from the snapshot:

| bus / identity | class | HDS routine family |
|---|---|---|
| SATA/ATA | `Ata` | `FUN_0050aad4`, `FUN_00508100` |
| NVMe | `Nvme` | not decompiled → modern model |
| SCSI/SAS | `ScsiClass2` | `FUN_0050c4d4`, `FUN_00507e80` |
| detection type `0x17` (vendor/USB) | `VendorUsb` | `FUN_00549f78` and friends |
| anything else | `Unknown` | no formula, note only |

The class is recorded in `health.notes` on every snapshot, so a saved JSON file
explains which formula produced its numbers.

## 2. Health

### 2.1 ATA (`FUN_0050aad4`) and non-ATA (`FUN_005091a0`)

```
score = curve(accumulator)                     # clamp 0..100, rounded
score = min(score, attribute_verdict)          # 100 unless a wear attribute says less
score = min(score, model_cap)                  # per-model table, empty by default
```

Accumulator — exactly four branches, all defect counters:

| source | contribution | condition |
|---|---|---|
| attribute 5 (reallocated) | `raw` | `raw > 0`, skipped for `SAMSUNG_SSD` |
| attribute 183 (runtime bad block) | `raw >> 1` | `raw > 0` |
| attributes 197 + 196 | `raw197 + raw196` | both raw values `> 99` and both attribute 5 and 198 raw are `0` |
| attribute 198 (offline uncorrectable) | `raw` | `raw > 0` |

Curves:

| class | accumulator | score |
|---|---|---|
| ATA | 0 | 100 |
| ATA | 11…99 | `((v − 10) / 90) × 50` |
| ATA | 100…300 | `v / 2` |
| ATA | > 300 | 9 % |
| non-ATA | 0 | 100 |
| non-ATA | 71…99 | `((v − 70) / 30) × 10` |
| non-ATA | 100…1200 | `v / 10` |
| non-ATA | > 1200 | 9 % |

Attribute verdict (`uVar21`, starts at 100):

* `0xAD` (173) — `100 − raw×100/3000`, or 0 when `raw ≥ 3000`
* `0xB1` (177) — the normalized value, only inside the 90…99 band; forced to 100
  for `_840_` models below 720 power-on hours
* `0xCA` (202) — `100 − raw` while `raw ≤ 100`
* `0xBB` (187) — normalized value, MTRON only
* Crucial `CT128` — forced to 0 (vendor exception)

HDS *assigns* `uVar21` (last writer wins); we take the minimum, which is
order-independent and never optimistic.

### 2.2 Class 2 (`FUN_0050c4d4`)

Mean of per-attribute saturation fractions over the attributes flagged
pre-failure (`flags & 1`). `0xE8` is skipped for `_PSSD`/` PSSD` models when
`current == 0 && threshold == 5`. No qualifying attribute means 100. The result
is truncated, clamped, then capped by the model table.

### 2.3 The saturation fraction (`FUN_0050c414`)

Ghidra shows an empty body; the listing does not. The function is 188 bytes
(`0050c414…0050c4cf`), returns `float` in `ST(0)` and computes:

```
sat = 100   if limit <= 100
      200   if 101 <= limit <= 200
      253   if limit >= 201, or limit in {0x3F, 0x9D, 0xBB, 0xB4}
f(limit, value) = 0.0                              if value <  limit
                = 0.0                              if limit >= sat
                = 1.0                              if value >  sat
                = 1 − (sat − value) / (sat − limit) otherwise
```

`FSUBR dword [0050c4d0]` subtracts from the constant at `0050c4d0`, verified as
`00 00 80 3F` = `1.0`.

**Assumption (open in the report's §10.2, item 6):** the two operands come from
the record bytes at `+6` and `+4`, which the record layout labels *threshold*
and *normalized current*. Both call sites use the same pair, so the operand
pairing is consistent, but the labels themselves are conventional. The class-2
mean therefore carries a note saying so. The arithmetic is exact; which byte is
which is the assumption.

### 2.4 NVMe and vendor/USB

* NVMe: HDS 5.30.8's NVMe health routine was not decompiled. The `hds` profile
  reports the modern model's value and says it is not parity.
* Vendor/USB `0x17`: HDS reads named vendor counters we have no table for, so the
  class-2 mean is reported and flagged. This is the source of the one health
  mismatch in `docs/parity.md`.

## 3. Performance

### 3.1 ATA (`FUN_00508100`)

```
base  = current_mode / max_mode × 50        ceiling 50
        = 50 when both modes are 0          (no transfer field at all)
        = 0  when only one of them is known
        = 50 when the label says "6.0 GB/S" (HDS generation sentinel)
base += 25 − min(raw197, 25)                pending-sector penalty
base += seek                                default 25
```

`seek` stays 25 unless the model profile lists the drive as counting attribute 8,
in which case it becomes `trunc(saturation_fraction(threshold, current))`, which
is 0 or 1.

**No transfer mode means no score.** If the probe never obtained the
transfer-mode field (for example a raw read without privileges), every term
above would still add up to a confident 100 %, so the engine returns `None` and
a note instead. HDS itself always has the field, so this guard only ever fires
on our side; it was added after a live run on this machine printed 100 % for
drives whose SMART pages could not be read at all.

### 3.2 Class 2 (`FUN_00507e80`)

`max` over the attributes with `flags & 4` of
`(current − threshold) / (100 − threshold) × 100`; 100 when no attribute
qualifies; clamped 0…100.

### 3.3 Vendor/USB (`FUN_00549f78`)

`100 × Π (1 − min(raw, 200) / 30)` over the counter keys, floor 7 %, with the
alternate key families (`FF_1203`…, `FF_220A`…) taking a minimum instead.

> The `(1 − v/30)` form is `[INF]` in the report: it is read from FPU constant
> `0x1e`, not from a comparison chain. No fixture exercises this path.

### 3.4 NVMe

No negotiated transfer mode exists and HDS's NVMe performance path was not
decompiled, so `hds` reports no performance score for NVMe rather than inventing
one.

## 4. Temperature

Order: NVMe composite → SCSI log page `0x0D` → ATA chain
(attribute 194, then 231, then 190, then the Samsung decoders and the
`140…160` sum encoding). Every candidate passes a hard `2…98 °C` sanity gate;
`SMS200S3120G` widens the top of the window. A rejected value is reported as
unavailable **with the rejected number in the notes** — never clamped into range.

Per-model offsets subtract from attribute 194 only when the drive exposes fewer
than ten attributes, `current` is inside `0x13…0x3C` and `worst == 0`.

## 5. Remaining lifetime (`FUN_007d5a3c`)

```
budget = configured_budget > 0 ? configured_budget : 1825 days
if 0 <= attr9 < 100:
    total_life = power_on / ((100 − attr9)/100)
    if not SSD and total_life < budget: budget = total_life
remaining = budget − temperature_days − power_on
remaining *= (health / 100)²
```

`temperature_days` charges each supplied history sample: ≥56 °C → 30 d,
≥52 → 15 d, ≥48 → 5 d, ≥44 → 1 d, below that 0. Anything at or above 1000 days
is rendered as "more than 1000 days", which is a real HDS ceiling.

## 6. Verdicts

`score < 50` → `critical`, `< 80` → `warning`, otherwise `healthy`. HDS turns
red below 50, which is why that boundary is the critical one.

## 7. What is verified, and how

`crates/hds-score/tests/parity.rs` compares the engine against an HDS report
captured on the same machine as the fixtures, with zero tolerance for anything
we claim to match:

| field | HDS | ours | status |
|---|---|---|---|
| temperature | 39 °C | 39 °C | **match** |
| performance | 100 % | 100 % | **match** |
| power-on time | 18 471 h | 18 472 h | match within the 1 h sampling offset |
| remaining lifetime | 675 d | 1 055 d | formula matches; differs only by the health factor |
| health | 80 % | 100 % | **documented gap**, see `docs/parity.md` |

Everything else in this document is derived from the disassembly and has fixture
coverage but no independent ground truth. That distinction matters: matched
numbers are evidence, the rest is a careful reading of the code.
