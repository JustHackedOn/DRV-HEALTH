# 4 — The storage and SMART engine

This is the core of the product and the part where static evidence is strongest.

## 4.1 Device access model — [OBS]

Names observed in the binary (E-02) and imports (E-01/E-03):

```
\\.\PhysicalDrive        \\.\PHYSICALDRIVE        (both casings are present)
\\.\SCSI                  \\.\Scsi
\\.\SMARTVSD              \\.\TAPE
DeviceIoControl           CreateFileA               ReadFile / WriteFile
```

**[INF]** Consequences of that set:

* Disks are opened as **raw volumes** (`\\.\PhysicalDriveN`), not through the filesystem,
  which requires administrator rights — hence the mandatory-elevation manifest on the
  Companion EXEs and the service architecture (§7.3).
* `\\.\SCSI<n>` handles are used for **SCSI pass-through** (`IOCTL_SCSI_PASS_THROUGH`),
  which is both the USB-bridge path (SAT/UASP) and the fallback when
  `IOCTL_ATA_PASS_THROUGH` is unsupported.
* `\\.\SMARTVSD` is the legacy *SMARTVSD.VXD* shim path (Windows 9x/2000 era). The
  program still contains the corresponding advice string:
  *"S.M.A.R.T. functionality is missing. You need to copy the file Smartvsd.vxd from
  Windows\System folder to Windows\System\IoSubsys folder and restart your computer."*
  (E-05) — evidence of a codebase that reaches back to the 9x era.
* `\\.\TAPE` plus the `LTO` unit means tape-library health is handled through the same
  pass-through layer.

## 4.2 ATA / SMART command set — [OBS]

Command mnemonics recovered from the binary and its adjacent artefacts:

| area | evidence |
|---|---|
| ATA IDENTIFY | `ATA ID`, `ATA ID OK`, `ATA ID FAIL`, `ATA ID_RAID`, `ATAID`, `ATAIDR`, `ATA SECTION`, `ATA START`, `ATA END`, `ATA ERR` |
| SMART read | `SMART READ ATTRIBUTE VALUES`, `SMART READ ATTRIBUTE THRE…`, `SMART DATA SECTION`, `SMART_VALUES`, `SMART_VALUES_I`, `SMART_VALUES_RETRY`, `SMART_VALUES_GIVEUP`, `SMART_THRESHOLDS` |
| SMART state | `SMARTDISABLED`, `SMARTFREN`, `SMART_L`, `SMART_M`, `SMART_V` |
| transport | `ATAPI`, `ATASMARTT`, `ATA_RAID`, `ATA_NAS_…`, `ATA_PHY E…`, `ATA CRC E…` (link CRC errors), `SATA Rev 2.6`, `Serial-ATA/150|300|600` |
| NVMe | `NVMe Standard Version`, `NVMe Features`, `NVMe MI Send` (Management Interface), `NVMe information`, `NVMe detection mode`, `NVMe_Chk …`, `NVMe PT` (pass-through), `Nvme ID`, `Nvme SMART`, `NVMe NSIDSs` |
| SCSI | `SCSI Target ID . : `, `SCSI serial: `, `SCSI    DISK` |
| RAID/array | `SMART ARRAY`, `SMART_RAID`, `SMART_RAID U…` |

**[INF]** The NVMe strings show the modern path: NVMe Management Interface
(`NVMe MI Send`) and NVMe pass-through via `IOCTL_STORAGE_PROTOCOL_COMMAND`, in
addition to plain ATA SMART. The driver-zone advice string
*"It is recommended to install the NVMe SSD driver of the manufacturer from the Driver
Zone page: https://www.hdsentinel.com/driverzone.php"* indicates that NVMe support
degrades to the Microsoft storport path unless a vendor driver is present.

## 4.3 Where the data comes from (three independent channels)

1. **Direct** — ATA/SMART/NVMe/SCSI pass-through as above (needs admin).
2. **WMI** — `kwmi`, `WMIProvider`, `WbemScripting_TLB` units and query strings:
   `SELECT * FROM Win32_DiskDrive`, `SELECT * FROM Win32_BaseBoard`,
   `SELECT * FROM MSSmBios…`, `Select * FROM NVRAID…`, `WIN32_DISKDRIVE`,
   `WIN32_BASEBOARD` (E-02). Used for controller/board attribution and for
   **NVRAID** (NVIDIA) array members.
3. **Vendor CLI** — §5, executed as child processes and scraped.

The WMI channel is what lets the product operate without raw-disk rights (the
"service + agent" split), and it explains why the installer's predecessor folder is
`C:\Program Files (x86)\Hard Disk Sentinel` while the program itself is portable.

## 4.4 Attribute semantics — [OBS]

SMART attributes are *interpreted*, not just displayed. `CUnitSmartTable` plus the
per-drive `.dat` files define, for every attribute: a localised name, a description,
a status word, and flags. Real records from
`DISKDATA_ST500LM021-1KJ152_W62D6F0R_0002YXM1.dat` show the record layout (§8.2):

```
id=0x01  name="Raw Read Error Rate"     status="OK (Always passing)"
id=0x03  name="Spin Up Time"            status="OK (Always passing)"
id=0x04  name="Start/Stop Count"        status="OK (Always passing)"
id=0x05  name="Reallocated Sectors Count"
id=0x07  name="Seek Error Rate"
id=0x09  name="Power-On Hours"
id=0x0A  name="Spin Retry Count"
id=0x0C  name="Power Cycle Count"
id=0xB7 0xB8 0xBB 0xBC ...              (SSD/Seagate vendor-specific ids)
```

**[INF]** The status vocabulary ("OK (Always passing)") is the SMART
"no-threshold / vendor-specific" class: those attributes never fail, so their raw value
is only trend data. This is the mechanism behind the product's advice strings
("3161 errors occurred during data transfer … in case of sudden crash verify data and
power cables", E-15) — it correlates *raw* values across attributes rather than relying
on the single SMART threshold bit.

## 4.5 Health and performance scoring — [OBS] (decompiled)

§4.5 was the weakest part of the earlier pass because it was inferred from output
format only. The main EXE has now been imported and decompiled (Ghidra 12.1.4 headless,
`x86:LE:32:default:borlanddelphi`, 9 317 functions; E-16), and both scores and the
lifetime estimate are resolved to concrete arithmetic. All function addresses below are
file-relative virtual addresses in `HDSentinel.exe`.

### 4.5.1 Entry points — what the GUI calls "Health" and "Performance"

**[OBS]** The text-report generator `FUN_00752418` prints the two numbers by calling,
in order:

```c
local_fe30 = FUN_00507c0c(ctx, model, drive);   // -> "    Disk Performance  . . : "
local_fe34 = FUN_00508608(ctx, model, drive);   // -> "    Disk Fitness  . . . . : "
```

So the GUI label **Health** is the report label **Disk Fitness**, both produced by
`FUN_00508608`; **Performance** is `FUN_00507c0c`. Both are thin dispatchers:

```c
// FUN_00508608 (health)                // FUN_00507c0c (performance)
if (FUN_00507798(drive) < 0) {          if (FUN_00507798(drive) < 0) {
    if (DAT_007dc6b8 == 0)                  if (DAT_007dc6b8 == 2)
        v = FUN_0050aad4(...)                   v = FUN_00507e80(...)
    else if (DAT_007dc6b8 == 2)             else
        v = FUN_0050c9f0(...)                   v = FUN_00508100(...)
    else                                } else v = 100;   // cached/not applicable
        v = FUN_005091a0(...)
}
```

**[OBS]** `FUN_00507798` returns a cached value where `< 0` means "not computed yet", and
`DAT_007dc6b8` selects the transport class (0 = ATA/SATA, 2 = the second class, anything
else = the SCSI/NVMe/USB class). `FUN_0050aad4` (1 623 lines) is therefore the **ATA
health calculator** and `FUN_00508100` (223 lines) the **ATA performance calculator**;
`FUN_005091a0` (1 584 lines) and `FUN_0050c9f0` are the equivalents for the other two
classes.

### 4.5.2 The SMART record the calculators read — [OBS]

Both ATA functions iterate the cached SMART table with a **66-byte (0x42) stride** and use
this field layout:

| offset | meaning |
|---|---|
| `+1` | attribute id |
| `+2` | flags word; bit 0 = "advisory/pre-failure" |
| `+4` | current **normalized** value (1 byte) |
| `+7,+8` | raw value word #1 (little-endian 16 bit) |
| `+9,+10` | raw value word #2 |
| `+0xb,+0xc` | raw value word #3 |

(Vendor attribute blocks are addressed as `table[i*0x42 - 2 + n]`, i.e. the record starts
two bytes before the id byte.)

### 4.5.3 Health (`FUN_0050aad4` / class-2 `FUN_0050c4d4` / non-ATA `FUN_005091a0`) — [OBS]

The body is a `switch (attribute_id)`; selected cases, decompiled verbatim in meaning:

* **0xAD (173, SSD Wear Leveling Count)**
  ```c
  iVar6 = FUN_0051dc50(ctx, 0xad, model);        // raw counter
  if (0 < iVar6) {
      if (iVar6 < 3000) uVar21 = 100 - (int)((iVar6 / 3000.0) * 100.0);
      else              uVar21 = 0;
  }
  ```
  i.e. the raw count is mapped linearly against a **3000**-unit design limit.

* **0xB1 (177, Wear Leveling Count)** — health = the attribute's normalized value, but
  only inside the band `0x59 < v < 100` (89…99), and with a model override:
  ```c
  if ((0x59 < v) && (v < 100) && (Pos("_840_", model) > 0)) {
      if (FUN_0051dc50(ctx, 9, model) < 0x2d0) uVar21 = 100;   // POH < 720 h
  }
  ```
  The `_840_` string test is the Samsung 840 firmware bug workaround — under 720
  power-on hours that family was reporting a wrongly dropping wear counter.

* **0xCA (202, Percent Lifetime Remaining)** — `uVar21 = 100 - raw` (raw ≤ 100), plus a
  hard vendor exception: if the model string contains `CRUCIAL` **and** `CT128`, the
  health is forced to **0**.

* **0xFF** — vendor slot handled only when the detection record says type `0x1a`.

* **0xBB (187, Reported Uncorrectable)** — model test `MTRON`, then the generic path.

Each case ends by setting `uVar21` (a candidate percentage) and `uStack_40 |= 0x1000000`
("a verdict was produced"). After the loop:

```c
if (local_14 - 11 < 0x59)                 // accumulator 11…99
    score = ((local_14 - 10) / 90.0) * 100.0 / 2.0;
else if (local_14 - 100 < 0xc9)           // accumulator 100…300
    score = local_14 / 2.0;
if ((local_14 > 300) && (score > 9.0)) score = 9.0;
if (score <   0.0) score =   0.0;
if (score > 100.0) score = 100.0;
if (uVar21 < score) score = uVar21;       // a per-attribute verdict wins if lower
FUN_004fa3f8(drive, &score);              // persist as the drive's health
```

**[OBS]** Exactly four branches add to the accumulator `local_14`, and all four are the
*defect* attributes. Transcribed verbatim (line numbers are in
`evidence/ghidra/dump4/000_func_0x0050aad4_FUN_0050aad4.c`):

| attribute | branch guard | contribution |
|---|---|---|
| **5** (0x05) Reallocated Sector Count | model does not contain `SAMSUNG_SSD`, and `FUN_004debac(drive, model) == 0` | `local_14 += v5` (L450) |
| **183** (0xB7) Runtime Bad Block | `FUN_0051c7b0(drive, id, model) != 0` | `local_14 += v183 >> 1` (L831 — **half** weight) |
| **197** (0xC5) Current Pending Sector | `v197 > 99` **and** `v196 > 99` **and** attributes 5 and 198 both absent or zero | `local_14 += v197 + v196` (L1021) |
| **198** (0xC6) Offline Uncorrectable | `FUN_00529644(drive, model) != 0` | `local_14 += v198` (L1082) |

```c
// attr 5
if (FUN_0051dafc(&v, 5, model), Pos("SAMSUNG_SSD", model) < 1 && !FUN_004debac(drive, model))
    local_14 += v;
// attr 183
case 0xb7: if (FUN_0051c7b0(drive, 0xb7, model)) local_14 += v >> 1;
// attr 197  (only when BOTH pending counters are saturated)
if ((99 < v197) && (99 < v196) && (FUN_005139bc(ctx,5,0) == 0) && (FUN_005139bc(ctx,0xc6,0) == 0))
    local_14 += v197 + v196;
// attr 198
case 0xc6: if (FUN_00529644(drive, model)) local_14 += v;
```

The values are produced by the accessors (`FUN_0051dafc` for the attribute-5
conversion, `FUN_005139bc(ctx, id, 0)` for the table lookup), not the raw field bytes
directly; the `99 <` guards on the pending/uncorrectable pair mean that path only fires
for saturated counters.

The accumulator is then mapped by the piecewise function below, with the boundaries
matching those contributions:

| `local_14` | resulting score |
|---|---|
| 11 … 99 | `((v − 10) / 90) × 100 / 2` → 0.5 … 49 % |
| 100 … 300 | `v / 2` → 50 … 150 %, then clamped to 100 % |
| > 300 | forced to **9 %** (when the two segments would give more than 9) |

**[INF]** The segments read as a sum of per-attribute **normalized** values (0–100):
a single defect counter that has degraded into the 11–99 band yields 0.5–49 %, two
nominal attributes (≈200) yield 100 %, and a sum above 300 — an implausible number of
defect counters present at once — is collapsed to 9 %, i.e. near-failure. The mapping
itself is observed; this interpretation of *why* the 300 cut-off exists is inference.

**[OBS]** Nothing else touches health: the four sites above plus the per-attribute
candidates (`uVar21`, above) and the final `min()` are the complete computation — the
search is exhaustive over the function (`local_14` has no other assignment).

**[OBS] The non-ATA path is the same algorithm with a different calibration.**
`FUN_005091a0` (1 584 lines, taken when the transport class is neither 0 nor 2) was read
end to end and contains the *same* machinery:

* the same four accumulator sites — attr 5 with the `SAMSUNG_SSD` exemption and the
  `FUN_004debac` guard (L429–449), attr 183 as `+= v >> 1` (L822, `case 0xb7`), attr 197
  as `+= v197 + v196` under the same `99 <` guards (L1003, `case 0xc5`), attr 198 as
  `+= v` (L1062, `case 0xc6`);
* the same candidate override — `0x59 < v < 100`, model contains `_840_`, power-on hours
  `< 0x2d0` → 100 (L712), and the same 99 → 100 reset when POH < 720;
* the same `min(candidate, aggregate)`, the same 0 … 100 clamps, the same
  `FUN_004fa3f8(drive, &score)` store and the same integer truncation.

Only the piecewise constants differ, which is the interesting part:

| | ATA `FUN_0050aad4` | non-ATA `FUN_005091a0` |
|---|---|---|
| low band | `local_14 − 11 < 89` → `((v−10)/90)×100/2` = 0.5 … 49 % | `local_14 − 71 < 29` → `((v−70)/30)×100/10` = 0.3 … 9.7 % |
| middle band | `local_14 − 100 < 201` → `v/2` = 50 … 100 % | `local_14 − 100 < 1101` → `v/10` = 10 … 100 % |
| cut-off | `local_14 > 300` → forced to 9 % | `local_14 > 1200` → forced to 9 % |

**[INF]** This corroborates the reading of `local_14` as a sum of per-attribute
**normalized** values: the ATA curve reaches 100 % at ≈200 (two contributing counters at
nominal 100), the non-ATA curve at ≈1000 (ten). Because the inputs, guards, candidate
override, clamp order and store are identical, everything in §4.5.3 above applies to both
transports — only the divisor between the accumulator and the percentage changes.

**[OBS] Class-2 health is a different family, not the accumulator.** `FUN_0050c9f0` is a
one-line wrapper over `FUN_0050c4d4` (248 lines), which never touches `local_14` and never
applies the piecewise curve. Three layers:

1. **No attribute table** — score starts at 100, with the usual `0x5d → 0` / `0x0b → 50`
   overrides, then `min()` against `FUN_0050878c` (below). Detection type `0x17` leaves the
   path entirely: `FUN_00549e14` → `FUN_0054a390`.
2. **With an attribute table** — the score is the **arithmetic mean** of the qualifying
   attributes: each entry contributes `FUN_0050c414(entry, cur) × 100` to a sum, the sum is
   divided by the number of contributors, 100 when none qualified, clamped 0 … 100.
   `FUN_0050c414` is **not** the empty function the decompiler shows (see below): it returns
   a 0…1 fraction from a saturation ratio.
   Special cases: model contains `MTRON` → attribute `0xBB`'s normalized value is returned
   directly; attribute 1 is skipped unless `FUN_0051c7b0` says it is counted; an entry whose
   parallel validity byte is set forces the result to 0.
3. **`FUN_0050878c` (347 lines)** — a **multiplicative counter penalty**:
   ```c
   score = 100.0;
   for (key in {"03_0006", "02_0006", "05_0006"}) {
       v = FUN_005086d0(drive, key);
       if (key present in profile) { total += v; score *= (1 - min(v, 200)/30); }
   }
   if (score < 7.0) score = 7.0;                       // floor
   store(drive, score);  return clamp(round(score), 0, 100);
   // then a second cap:
   v = key("11_0001"); if (99 < v < 256) v = 100;
   if (0 < v < 101) score = min(score, 100 - v);
   // or, for drives with permission flags: score = min(score, 45) if flags & 4,
   //                                        score = min(score, 5)  if flags & 2
   ```
   Two alternate key families take a **minimum** instead of a product:
   `FF_1203/FF_1204/FF_1205/FF_1200` (with `FF_1200` present the result is capped at 50) and
   `FF_220A/FF_220B/FF_220C` (floor 11 %).

**[OBS] `FUN_0050c414` is real code, not a thunk and not a no-op.** Ghidra prints an empty
body (`void FUN_0050c414(void) { return; }`) because the function was never given a
signature and its only exit is a shared `FLD/FSTP` tail; the listing shows a
**188-byte body** at `0050c414 … 0050c4cf` (no jump, no tail-call, `thunk=false`) ending in
`RET` and returning a float in `ST(0)`. Disassembled logic (`evidence/ghidra/dump_range*.log`,
E-21):

```asm
0050c414  PUSH EBP / MOV EBP,ESP / ADD ESP,-0x1C
0050c41a  MOV [EBP-2],DL          ; arg2
0050c41d  MOV [EBP-1],AL          ; arg1
0050c420  XOR EAX,EAX / MOV [EBP-0x10],EAX ...   ; result = 0.0
0050c42c  MOV AL,[EBP-2] / CMP AL,[EBP-1] / JC ret   ; if (arg2 < arg1) return 0.0
0050c438  MOV AL,[EBP-1] / SUB AL,0x3F / JZ  sat=253
          ...                    ; sat = 100 for arg1 <= 100, 200 for 101…200, 253 for >=201
0050c45f  CMP arg1,0x9D / 0xBB / 0xB4  -> sat = 253      ; 157, 187, 180
0050c478  CMP AL,arg1 / JNC ret                          ; if (arg1 >= sat) return 0.0
0050c47d  CMP AL,arg2 / JBE calc / else result = 1.0     ; if (arg2 > sat) return 1.0
0050c499  FILD (sat-arg2) / FILD (sat-arg1) / FDIVP
0050c4bf  FSUBR dword [0050c4d0]      ; constant = 1.0 (verified: 00 00 80 3F)
0050c4c9  FLD result / RET
```

so `f(a,b) = 1 − (sat − b)/(sat − a)` with `sat` chosen from `a` as above, and 0.0 / 1.0 at
the two ends.

**Qualified:** the arithmetic is exact, but *which* two record bytes are the operands is not
proven — the call site passes the bytes at `+6` and `+4`, and this report elsewhere labels
those "worst" and "normalized" from convention only. So the class-2 mean should be read as
"mean of a saturation-ratio fraction", not as a specific physical formula, and the direction
(whether the fraction is a score or a residual) follows the caller's averaging, which was
not cross-checked against a live reading.

**[INF]** The `(1 − min(v,200)/30)` factor is the same idiom as the vendor/USB performance
and health routines (§4.5.4, §5.1.1) — constant 30, counter cap 200, floor 7 — which is why
class-2 "health" behaves like a penalty score rather than the ATA percentage. The factor's
exact form is read from the FPU constant `0x1e`, not from a clear expression.

### 4.5.4 Performance (`FUN_00508100`, class-2 `FUN_00507e80`, vendor `FUN_00549f78`) — fully recovered — [OBS]

```c
cur = PTR_DAT_007e6504[drive*0x60 + 0x24];        // current transfer-mode field
max = PTR_DAT_007e6504[drive*0x60 + 0x21];        // max transfer-mode field
perf = (cur / max) * 50.0;                        // base score, ceiling 50
if (cur == 0) { if (max == 0) perf = 50.0;
                else if (field[+0x22] == field[+0x25]) perf = 50.0; }
if (perf > 50.0) perf = 50.0;
if (*(int*)(PTR_DAT_007e6504 + drive*0x60 + 8) == 0x100) perf = 50.0;  // SATA-6G cap
perf = perf + 25.0 - min(25, badCount);           // pending/unstable sector penalty
perf = perf + seekScore(table);                   // sum over attributes with id 8
perf = clamp(perf, 0, 100);
if (FUN_005b31f8(drive, model) && ssdFlag)        // SSD with a known controller
    if (name matches table && perf > 80) perf = 80;
return (int)perf;
```

**[OBS]** Components, in order: (1) **transfer-mode ratio** current/max × 50 — the mode
fields are the ATA IDENTIFY words for the negotiated vs. highest supported transfer mode,
so a drive that has downshifted loses score; (2) a **fixed +25** baseline; (3) a
**penalty of up to 25** equal to the number of pending/unstable sectors found in the
attribute-199 history list; (4) a **seek-time component** accumulated from attribute 8
records via `FUN_0050c414`; (5) clamps to 0…100 and an 80 % cap for a specific SSD model
list. A healthy drive at full mode with no pending sectors and clean seek times therefore
lands at 100 %.

**[OBS]** The `== 0x100` special case is the "SATA 6 Gb/s negotiated" sentinel in that
record: the ratio test is meaningless when the field holds a generation code, so the base
is pinned to 50.

**[OBS] The other two transport classes do *not* reuse this formula.** Both were
decompiled end to end; each is a different metric that shares only the output convention
(an integer 0–100 %, 100 = healthy) and the two vendor-type overrides `0x5d → 0` and
`0x0b → 50`.

**(a) Class 2 — `FUN_00507e80` (123 lines).** A *maximum threshold distance* over the
attributes flagged `flags & 4`, not a mode ratio:

```c
score = 0; considered = 0;
for (i = 1; i < 31; i++) {
    if (!attr_present(i)) continue;
    if (!FUN_0050fc28(ctx, id, &flag) || (flags & 4) != 4) continue;
    considered++;
    cur = attr[i].cur;  thr = attr[i].worst;
    if (cur < thr) { score = 0; break; }                 // under its own floor -> 0 %
    v = (cur >= 0x65) ? 100.0
      : (thr == 0x64 ? 0.0 : (cur - thr) / (100.0 - thr) * 100.0);
    if (score < v) score = round(v);                     // MAXIMUM, not a weighted sum
}
if (considered == 0) score = 100;                        // nothing to judge -> healthy
```

**(b) Vendor / USB class 0x17 — `FUN_00549dc4` → `FUN_00549f78` (180 lines).**
`FUN_00549dc4` is a one-line wrapper (`return FUN_00549f78(drive, &tmp);`). The branch is
taken inside `FUN_00507c0c` before the class switch, when the detection record's type byte
`PTR_DAT_007e60b8[drive*0x11 + 4]` is `0x17`; the work is multiplicative:

```c
if (detectionType != 0x17) return;                       // gate: this class only
score = 100.0;
score *= factor("DRQ Time Outs",   "FF_0015", 0);        // counter capped at 200
score *= factor("Other Time Outs", "FF_0016", 0);        // counter capped at 200
score *= factor("Bus Faults",      "FF_001A", 100);      // counts only above baseline 100
if (score < 7.0) score = 7.0;                            // floor of 7 %
return clamp((int)score, 0, 100);
```

The three counters are fetched by name with a `FF_xxxx` fallback key
(`FUN_00549e64(drive, "DRQ Time Outs", "FF_0015", …)`), each is clamped to 200, and the
multiplier is formed from the counter and the constant `0x1e` (30) — **[INF]** in the
obvious reading `1 − count/30`, applied to the running score; the exact per-counter
scaling is reconstructed from the FPU constant rather than read off a clear expression.

| transport | model | inputs | empty case |
|---|---|---|---|
| ATA/SATA `FUN_00508100` | `min(50, curMode/maxMode×50) + 25 − min(25, pending) + seek`, clamp 0…100 | IDENTIFY transfer-mode fields, attrs 199/8 | 100 |
| class 2 `FUN_00507e80` | `max` over flag-4 attributes of `(cur−thr)/(100−thr)×100` | per-attribute normalized current vs worst | 100 when no attribute qualifies |
| vendor 0x17 `FUN_00549f78` | `100 × Π(1 − counter/30)`, floor 7 | DRQ timeouts, other timeouts, bus faults | 100 with no counters |

**[OBS]** The product therefore has three performance formulas, selected by transport
class. Only the ATA one involves the negotiated transfer mode; the other two are pure
SMART/error-counter metrics.

### 4.5.5 Estimated remaining lifetime (`FUN_007d5a3c` + `FUN_005d5a68`) — [OBS]

The number behind *"Remaining lifetime . . : "*, *"Days d. by temperatute:"* and
*"Power on time"* is computed in `FUN_007d5a3c` (482 lines). The wear model is a
**linear extrapolation of the normalized Power-On-Hours attribute**:

```c
attr9 = FUN_0050ee48(ctx, 9, 0);                        // SMART attr 9, normalized
totalLife = 0;
if ((0 <= attr9) && (attr9 < 100)) {
    wearPct   = 100 - attr9;                            // consumed life, %
    totalLife = powerOnSeconds / (wearPct / 100.0);     // extrapolated total life
}

budget = 0x9660180;                                      // 157 680 000 s = 1825 d (5 y)
if (configuredDays > 0) budget = configuredDays * 86400; // 0x15180 = s/day
if (!FUN_005b31f8(drive, model) && totalLife < budget)   // FUN_005b31f8: SSD/family predicate
    budget = totalLife;                                  // wear estimate can shorten it
budget    = budget - FUN_005d5ca4(drive) * 86400;        // temperature days charged
remaining = budget - powerOnSeconds;                     // life left from the budget
remaining = (health/100.0) * (health/100.0) * remaining; // (h/100)² weighting
```

so **remaining = (min(budget, powerOn / ((100−attr9)/100)) − temperatureDays·86400 −
powerOn) × (health/100)²**, where the budget defaults to 5 years (1825 days) and can be
overridden per drive. Two independent wear signals therefore meet here: the linear
extrapolation of attribute 9 can only *shorten* the nominal budget, and the temperature
history can only shorten it further; the result is then scaled quadratically by health.
The constant `0x1e1337f` (31 535 999 s ≈ 365 days) is the one-year term used in the
branch that floors the result. When the attribute is absent (`attr9 == -1`) or still at
normalized 100, the `0 <= attr9 < 100` guard fails, `totalLife` stays 0 and the nominal
budget is used unchanged — a new drive is never given an inflated estimate.

A second, independent estimator per attribute is `FUN_005d5a68(drive, model, id)`:

```c
cur   = current value;      first = first-ever recorded value (history list)
hours = power-on hours (FUN_00402d70);  thr = threshold from the attribute table
if (cur < thr)  days = -2;                              // already below threshold
else if ((cur < first) && (first < cur) && (hours > hoursFirst) && (thr < cur)) {
    days = (cur - thr) / ((first - cur) / (hours - hoursFirst)) + hours;   // hours
}
```

i.e. **hours until this attribute reaches its threshold** at the observed decline rate,
seeded from the first recorded sample. `FUN_007d5a3c` takes the **minimum** of that value
over attributes 1…30 when the transport class is 2, which is the temperature/aging cap
shown as *"Days d. by temperatute"*.

Finally the string is chosen (verified branch structure):

```c
if (remaining < 0x5265c01) {          // < 86 400 001 s ≈ 1000 days
    if (days < 95) text = "";         // below 95 days: suppressed
    else text = resource(0x143);
    remaining = max(remaining, days * 86400);
    text = format(resource(0x13f), days, hours);
} else {
    text = resource(0x143) + " 1000 " + resource(0x13f);   // "more than 1000 days"
}
```

**[OBS]** So "more than 1000 days" is a real hard-coded ceiling, not a rounding of a huge
number: anything ≥ 1 000 days is rendered as `"… 1000 …"`.

**[OBS]** `FUN_005d5ca4(drive)` is not a warranty term — it is the **temperature-stress
penalty in days**, cached per drive at `&DAT_012200dc + drive*4` (`< 0` = not yet
computed, which is exactly the guard the lifetime routine tests). It reads the drive's
own history section `"Dates"` (section name built from `FUN_005882d8` +
`PTR_DAT_007e67b8[drive]` + `FUN_00588558`, via the `TIniFile`-style reader
`FUN_0044580c`) and splits each record — `date,int,float` — on `,`:

```c
s = ini.ReadString("Dates", "");
for each record with 3 fields:            // StrToInt(field 2), StrToFloat(field 3)
    t = StrToFloat(fields[2]);
    if      (t >= 56.0) pts += 30;
    else if (t >= 52.0) pts += 15;
    else if (t >= 48.0) pts +=  5;
    else if (t >= 44.0) pts +=  1;
    n = StrToInt(fields[1]);
    if      (n >= 70)   pts += 30;
    else if (n >= 65)   pts += 15;
    else if (n >= 60)   pts +=  3;
    else if (n >  54)   pts +=  1;
return pts;                               // days
```

| recorded temperature | days charged | recorded integer | days charged |
|---|---|---|---|
| ≥ 56 °C | +30 | ≥ 70 | +30 |
| 52 … 55 | +15 | 65 … 69 | +15 |
| 48 … 51 | +5 | 60 … 64 | +3 |
| 44 … 47 | +1 | 55 … 59 | +1 |
| < 44 | 0 | ≤ 54 | 0 |

So every hot sample in the drive's history permanently costs the estimate up to 60 days
(30 + 30), which is why the routine multiplies the result by `86400` and **subtracts** it
from the expected life, and why the report label is literally
`"    Days d. by temperatute: "` (sic). This closes the last unknown in the lifetime
chain: `total = powerOn / ((100−attr9)/100) − (budget − powerOn) − temperatureDays·86400`,
then `× (health/100)²`.

### 4.5.6 What the earlier inference got right and wrong

| earlier claim | verdict |
|---|---|
| "Health = weighted function of critical attributes vs. thresholds" | **right in shape, wrong in mechanism** — it is a per-attribute verdict switch with a handful of vendor overrides, and the aggregate is a two-segment piecewise curve over a summed counter, then `min()` with the attribute verdict |
| "Performance = function of seek error rate, spin-up time, throughput" | **partly right, and only for ATA** — that path is the transfer-mode ratio plus pending-sector/seek adjustments; class 2 and vendor/USB use unrelated formulas (max threshold distance; multiplicative error-counter penalties) |
| "Remaining lifetime = extrapolation of the degradation slope vs. power-on hours" | **right** — linear on attribute 9, then multiplied by (health/100)², capped at 1000 days |
| "Transfer-rate statistics come from PDH performance counters" | **not part of these two scores**; the PDH units feed the throughput graphs, not the percentages |
| "`RedThreshold=50` is the health percentage below which the state turns red" | unchanged — it is a UI threshold on the value computed above |

## 4.6 Monitoring loop — [OBS]

`log.txt` writes a daily line `Uptime: <s>, RAM: <bytes>, Threads: 5` — the steady-state
process is **5 threads**, which matches the unit set (`UnitProjectThread`,
`UnitProjectConfigThread`, `UnitLaunchThread`, `UnitMessageThread`,
`UThreadStringList`) plus `TThread`/`TIdAntiFreeze`. The INI default
`UpdFreq=6` (seconds) is the refresh period; `AutoStartSeconds=5` the splash delay;
`EnableNotRespondWarning=No` guards against wedging when a disk hangs on I/O.

`Divide by zero`, `Range check error`, `Access violation at address %p in module '%s'`
etc. in the STRINGTABLE are the RTL's exception texts — meaning the binary keeps the
standard Delphi exception dialog, so a failed `DeviceIoControl` on a dying disk surfaces
as a normal VCL error rather than a silent retry (except where the SMART retry ladder
`SMART_VALUES_RETRY`/`_GIVEUP` applies).

## 4.7 How temperature is measured — [OBS]

Temperature is not one read; it is a **four-stage resolution process** with per-model
decoding and a sanity gate. Every function below was decompiled (E-20).

### 4.7.1 Acquisition — raw ATA pass-through

`FUN_004fb578` (3 923 lines) is the attribute-refresh routine. Per drive it builds an ATA
PASS-THROUGH request and issues two `DeviceIoControl` calls through the drive handle:

| IOCTL | ATA taskfile | purpose | trace strings in the binary |
|---|---|---|---|
| `0x7C084` | cmd `0xD0`, feature `0x4F` | SMART READ ATTRIBUTES, 512-byte reply | `"   SM EN start"`, `"   SM EN OK"`, `"   SM EN Error: "`, `"   SM EN Already"` |
| `0x7C088` | cmd `0xD1` | SMART READ THRESHOLDS | `"   SM TH start"` |

The buffers are the 512-byte SMART data/threshold pages; everything downstream (health,
performance, temperature, lifetime) reads the parsed copies, never the raw page again.

### 4.7.2 Primary value — `FUN_00505070` → `FUN_00504bd4`

`FUN_00505070(ctx, drive, 1)` is a thin wrapper over `FUN_00504bd4`, which returns one
integer and sets a "known" flag. Selection order:

1. **Cached field** — `*(int *)(perDrive + drive*0x5748 + 0x130)`, if present, is used
   as-is (no re-analysis).
2. **Attribute 0xC2 (194, "Controlled Temperature")** — takes the raw word
   (`+7/+8`); two corrections apply:
   * if the drive exposes **fewer than 10 attributes** and the normalized byte is in
     `0x13 … 0x3C` and the "worst" byte is 0, the value is **not** the raw byte but
     `raw − offset`:

     ```c
     raw48  = FUN_00513908(entry + 7);        // assemble the six SMART raw bytes
     offset = FUN_005880d4(profile, id, &found);
     t      = raw48 - offset;                 // offset = 0 when the id is not listed
     ```

     `FUN_005880d4` is a **per-model offset table**, not a degrees conversion curve. It
     takes the drive's model profile string (obtained by `FUN_00588d20(model, &profile)`),
     splits it on `,`, looks for the field whose key equals the decimal attribute id
     (`"194=32,190=0,…"`), deletes the key from the field and runs `StrToIntDef` on what
     remains after `=`. It returns that integer and sets `found`; when the id is absent it
     returns **0** and `found = false`, which is why the subtraction then leaves the raw
     value unchanged. `FUN_00513908` merely packs the six raw bytes into one integer
     (`b0 + b1<<8 + b2<<16 + …`). So "fewer than 10 attributes" drives are expected to
     report `raw − modelOffset` in degrees;
   * if the raw value is **> 0x400 (1024)**, the normalized byte is used instead (raw is
     clearly encoded, not a temperature).
3. **Attribute 0xE7 (231)** — used as an alternate source when the value so far is
   invalid.
4. **Value 0x3A (58)** is rejected outright when the model contains `VERTEX2`
   (a known OCZ bogus reading).
5. **Attribute 0xBE (190, airflow temperature)** — fallback if still unknown.
6. **`FUN_00504918()`** — transport-specific last resort:
   * detection type `0x12`: scans SMART slots `0x28 … 0x30` and takes the `+4` byte of the
     first entry whose marker byte is still the `0xFF` sentinel (vendor layout);
   * detection type `0x16`: reads the vendor data block (>500 bytes) and takes the byte at
     `+0xCA` after checking the `0xC1`/`0xC2` markers.
7. **Sanity gate** — with the strict flag set, any value outside **2 … 98 °C** becomes
   "unknown" (−1). One whitelist exception: a model string containing `SMS200S3120G`
   disables the upper bound for values in `0x62 … 0x96`.

### 4.7.3 Cross-check and vendor decoding — `FUN_0051c17c`

After the primary value, this function reconciles sources and applies the two encodings
that are not "raw = °C":

```
t = FUN_00505070(...)                       // primary
t = max(t, FUN_0051be78(0xC2))              // attr 194 via the threshold/raw model
t = max(t, FUN_0051be78(0xBE))              // attr 190
if (attr 194 and attr 190 both absent) {
    entry = lookup(ctx, 0xC2);
    if (model contains "SAMSUNG") {
        if (raw*(-3) + 0xEE == normalized) t = max(t, (0xEE - rawbyte) / 3);   // 238 - 3T
        if (raw*(-3) + 0xFD == normalized) t = max(t, (0xFD - rawbyte) / 3);   // 253 - 3T
    }
    if (0x8B < normalized + raw < 0xA1)     // 140 … 160
        t = max(t, (normalized + raw) - rawbyte);        // = 3T for the "sum" encoding
}
```

So for Samsung SSDs the temperature is recovered from the **linear relation between the
normalized value and the raw word**, not from the raw byte. For the vendor/USB class
(detection type `0x17`) the whole chain is replaced by a named counter read:
`FUN_00546140(drive, "Maximum Temperature", "FF_0003", …)`.

### 4.7.4 Storage and display

The resolved value lands in the per-drive record `PTR_DAT_007e5ea0 + drive*0x48`:

| offset | content |
|---|---|
| `+0x00` | current temperature (°C, integer) |
| `+0x10` | second temperature slot (same fallback rules) |
| `+0x20` | **max temperature ever seen** — printed as `"    Max. Temp. by drive . : "` |
| `+0x24`, `+0x28` | thresholds used for the tray colouring and the graph axis |
| `+0x38`, `+0x40` | floating-point copies used by the graph/tray renderer (`FUN_007178d8`) |

The text report prints `"    Temperature . . . . . : N"`, or the literal
`"    Temperature . . . . . : ?"` when `FUN_004fb578` reported the value unknown. The UI
thresholds are the INI keys already noted (`[TrayIcon] AboveCond=50`, `BelowTemp=43`,
per-drive overrides), i.e. a *presentation* threshold on top of the measured integer.

### 4.7.5 What that means in practice

* Temperature is **attribute-driven**: 194 first, 190 second, with transport-specific
  fallbacks — the same sources any SMART tool sees, plus vendor decoders for Samsung.
* The **normalized** SMART value is not the temperature; it is only used when the raw
  value is implausible (>1024), and in the Samsung relation above.
* Physically impossible readings are discarded rather than shown (2 … 98 °C window, the
  VERTEX2 58 °C case), so a drive whose firmware reports garbage shows `?` and no
  temperature-based lifetime penalty.
* The temperature history that costs lifetime days (§4.5.5) is built from these resolved
  integers, so a mis-decoded sensor would also distort the remaining-lifetime estimate.
