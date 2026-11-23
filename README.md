# Hard Disk Sentinel 5.30.8 — reverse-engineering report

**Target:** `G:\REA\Hard Disk Sentinel\HDSentinel.exe`
**Primary artefact ID**

| property | value |
|---|---|
| size | 5 535 824 bytes |
| MD5 | `ae34ee2e05f3451c723eef185797abb1` |
| SHA-1 | `50cb2f077f4acb4a09ed0423744606df3fe4edaa` |
| SHA-256 | `6cd06467cb38f9f116ba1425af8acfd4fe3bdc15009c587827915f4bbaf047aa` |
| PE | PE32, i386, GUI subsystem, image base `0x400000` |
| entry point | RVA `0x003d8b04` (section `CODE`) |
| file version | 5.30.0.0, product "Hard Disk Sentinel", company "H.D.S. Hungary" |
| shipped build string | `5.30.8` + `PRO` (`hdsversion.txt`, `log.txt`) |
| signer | `C=HU … O=Janos Mathe, CN=Janos Mathe`, COMODO Code Signing CA 2, RFC-3161 timestamp `2019-02-19 10:51:36Z` |

This report is the result of a **static, evidence-based** reverse engineering pass: PE
geometry, imports/exports, resources, Delphi form streams, the string table, the
package/unit registry, companion binaries, data formats and the shipped help file.
The target was **never executed** during the analysis.

## Contents

| file | what it covers |
|---|---|
| [01-identity-and-provenance.md](01-identity-and-provenance.md) | hashes, PE layout, sections, signature, trust chain, why the timestamp reads 1992 |
| [02-toolchain-and-code-organisation.md](02-toolchain-and-code-organisation.md) | Delphi/C++Builder VCL, 334-unit module map, third-party libraries, import model |
| [03-functional-map-and-ui.md](03-functional-map-and-ui.md) | 23 forms, tabs, toolbar, menus, configuration surface, localisation engine |
| [04-storage-and-smart-engine.md](04-storage-and-smart-engine.md) | device I/O path, ATA/SMART/NVMe/SCSI access, health & performance scoring, temperature measurement, self-tests |
| [05-raid-detection-layer.md](05-raid-detection-layer.md) | the `det*` "DLL" fleet, vendor CLIs, adapters, `detect.dat` |
| [06-networking-remote-alerts.md](06-networking-remote-alerts.md) | Indy stack, e-mail alerts, HTTP/TCP servers, ports, DDNS, update channel |
| [07-licensing-service-protection.md](07-licensing-service-protection.md) | key file, demo/evaluation logic, service mode, "ransomware protection" task |
| [08-on-disk-formats.md](08-on-disk-formats.md) | `.hdd`, `.dat`, `.hdi`, `.sta`, `.ini`, `.key`, logs, report output |
| [09-security-assessment.md](09-security-assessment.md) | hardening gaps, privileged surface, network exposure, supply chain |
| [10-method-limitations-reproduction.md](10-method-limitations-reproduction.md) | exact tooling, what was verified, what could not be, how to reproduce |

## Executive summary

1. **It is a Borland/Delphi VCL application**, not MSVC. The tell-tales are conclusive:
   section names `CODE/DATA/BSS/.idata/.tls/.rdata/.reloc/.rsrc`, linker 2.25, the
   `0x2A425E19` "Delphi" timestamp constant, `DVCLAL`/`PACKAGEINFO` resources, 23
   `TPF0` form streams and a `TPF0`-style `RCDATA` string bundle. There is **no Rich
   header and no PDB path** — normal for this toolchain.
2. **The program is a hardware interrogator.** Everything that matters happens through
   raw device handles (`\\.\PhysicalDriveN`, `\\.\SCSI*`, `\\.\SMARTVSD`, `\\.\TAPE`)
   plus `DeviceIoControl`, with ATA IDENTIFY / SMART READ DATA / SMART READ THRESHOLDS
   and NVMe pass-through as the primary data sources. This is confirmed by the resolved
   dynamic import table, the on-disk `ATA IDENTIFY` blobs in `.hdi` files and the
   ATA/SMART command strings.
3. **Roughly 40 % of the "product" is a vendor-tool aggregator.** The `det*.dll` files
   are *not* detectors — they are third-party **console executables renamed to `.dll`**
   (HP ACU CLI, Microsemi SSA CLI, LSI StoreLib, Marvell RAID API, Adaptec ARC, Promise
   I2, Ciprico RAIDCore, 3ware/AMCC ASM109) that the main process spawns and parses.
   This is no longer an inference: the command-line builders, the hidden
   `CreateProcessA` + pipe capture loop and both handlers are decompiled (§5.1.1, E-17).
4. **Networking is not an afterthought**: the main window hosts Indy `TIdHTTPServer`,
   `TIdTCPServer`, `TIdSMTP`, `TIdSNTP`, SASL/OpenSSL clients — i.e. a built-in remote
   status web server (default port 61220), a control server (61230), SMTP alerting and
   time sync, plus WinINet for update/affiliate traffic.
5. **The scoring is fully recovered, for every transport class.** Health is a per-attribute verdict switch with
   vendor overrides aggregated through a two-segment piecewise curve and clamped to
   0–100 %; Performance is `min(50, negotiated/max transfer mode × 50) + 25 −
   min(25, pending sectors) + seek-term` on ATA (class 2 instead takes the maximum
   threshold distance, vendor/USB multiplies error-counter penalties), clamped; the
   remaining lifetime is
   `(min(1825 d, power-on / ((100 − attr9)/100)) − temperatureDays − power-on) ×
   (health/100)²`, hard-capped at "more than 1000 days". See §4.5, E-16/E-17.
6. **The binary is signed but weakly hardened**: `DllCharacteristics = 0`, so no ASLR,
   no DEP/NXCOMPAT, no CFG, no SEH protection. It runs with admin rights and talks to
   raw disks; the risk is the privileged trust boundary, not code obfuscation (the main
   EXE is *not* packed; several helper EXEs are UPX-packed).

## Scoring at a glance (per transport class)

All three numbers are computed per transport class, and each class has its own code path
(§4.5, §4.7). `DAT_007dc6b8` selects the class; `type = 0x17` is the vendor/USB
detection type inside the performance dispatcher.

| what | ATA / SATA (class 0) | class 2 | SCSI / NVMe / other | vendor / USB (type `0x17`) |
|---|---|---|---|---|
| **health** | accumulator over the four defect attributes (5, 183, 197, 198) folded into a two-segment curve, then `min()` against the attribute verdict — §4.5.3 | mean of per-attribute saturation-ratio fractions, with a multiplicative counter model as the fallback — §4.5.3 | the same accumulator under a different curve — §4.5.3 | class path; no separate health routine — §4.5.3 |
| **temperature** | normalized attribute 194, then 190, then the transport fallback, plus the Samsung decoders — §4.7 | same selector — §4.7 | same, plus the vendor-byte fallbacks — §4.7 | named counter read from the drive's own key space — §4.7 |
| **performance** | transfer-mode ratio plus pending-penalty and seek terms — §4.5.4 | worst distance of the `flags & 4` attributes from their thresholds — §4.5.4 | the same routine as class 0 — §4.5.4 | multiplicative product of counter penalties — §4.5.4 |

Shared by all classes: the same 66-byte SMART record layout (§4.5.2), the same integer
0–100 % output convention, and the two vendor-type overrides `0x5d → 0`, `0x0b → 50`.
Every cell in this table is now decompiled. Two wording-level caveats remain: the exact form
of the `(1 − v/30)` penalty factor is read from an FPU constant, and the class-2 per-attribute
term is a saturation ratio whose two operands are not identified with certainty (§4.5.3).
The arithmetic itself lives in the sections this table points at, not here.

## How each claim is grounded

Every statement in this report is tagged by evidence kind:

* **[OBS]** — directly observed in the artefact (bytes, resources, imports, strings).
* **[INF]** — inference from observed data (e.g. "spawns the vendor CLI because the CLI
  is shipped as a PE with a console subsystem and the main EXE imports `CreateProcessA`").
* **[UNK]** — could not be established within this pass (listed in file 10).

Evidence identifiers (`E-xx`) point to the raw artefacts under `evidence/`:

| id | artefact |
|---|---|
| E-01 | `evidence/raw/pe_overview.txt` — full PE dump |
| E-02 | `evidence/raw/hds_exe_ascii.txt`, `hds_exe_utf16.txt`, `hds_exe_class_*.txt` — 70 299 ASCII / 734 UTF-16 strings, classified |
| E-03 | `evidence/raw/hds_exe_sec_idata.txt` — 731 resolved dynamic import names |
| E-04 | `evidence/raw/dfm_forms.txt`, `dfm_summary.json` — all 23 form streams decoded |
| E-05 | `evidence/raw/en_lng_strings.txt` — 1 275 localised UI strings from `en.lng` |
| E-06 | unit/module registry decoded from the `PACKAGEINFO` resource (334 names) |
| E-07 | `evidence/raw/binary_inventory.txt` — every PE in the folder |
| E-08 | packed/entry-section scan of all PEs (`evidence/raw/packing_scan.txt`) |
| E-09 | `evidence/raw/authenticode.p7b`, `auth_p7.der` — signature + timestamp |
| E-10 | the shipped data files (`.hdd`, `.dat`, `.hdi`, `.sta`, `.key`, `.ini`) |
| E-11 | `log.txt`, `winsched.txt`, `DriveAddRemoveLog.txt` — runtime traces |
| E-12 | `evidence/raw/chm/` — extracted English help (en.chm) |
| E-13 | `evidence/raw/rea_ctrl.json` — REA/Ghidra Evidence for `HDSCtrl.exe` |
| E-14 | `evidence/raw/rea_analyze_ghidra*.json` — REA attempt on the main EXE (timeout record) |
| E-15 | `HDSTest/*.txt` — a real generated test report |
| E-16 | `evidence/ghidra/proj/HDS` — Ghidra project for the main EXE (9 317 functions, Borland-Delphi spec), `evidence/ghidra/import.log` |
| E-17 | `evidence/ghidra/dump*/` — decompiled functions cited in §4.5 and §5.1.1: `FUN_00508608`, `FUN_0050aad4`, `FUN_0050c4d4`, `FUN_0050878c`, `FUN_005091a0`, `FUN_00507c0c`, `FUN_00508100`, `FUN_00507e80`, `FUN_00549f78`, `FUN_007d5a3c`, `FUN_005d5a68`, `FUN_005d5ca4`, `FUN_00533644`, `FUN_004ca094`, `FUN_0049d238`, `FUN_005329d8` |
| E-18 | `evidence/ghidra/scripts/DumpTargets.java` — env-driven dump script (needles / functions / xrefs) |
| E-19 | `evidence/ghidra/dump*/dump_log.txt`, `dump*.log` — resolved names, string hits, xref results, run logs |
| E-20 | `evidence/ghidra/dump7`–`dump10` — temperature pipeline: `FUN_004fb578` (ATA pass-through), `FUN_00505070`/`FUN_00504bd4` (selector), `FUN_0051c17c` (cross-check + Samsung decoding), `FUN_00504918`/`FUN_00546140` (transport fallbacks), `FUN_005880d4` + `FUN_00513908` (per-model offset lookup, raw-byte assembly) |
| E-21 | `evidence/ghidra/scripts/DumpRange.java`, `dump_range.log`, `dump_range2.log`, `dump_range3.log` — instruction listing for `FUN_0050c414` (real 188-byte body the decompiler drops) and the `1.0` constant at `0050c4d0` |

Scripts that reproduce the analysis are in `evidence/scripts/`
(`pe_overview.py`, `extract_strings.py`, `dfm_extract.py`,
`binary_inventory.py`, `filtered_strings.py`).
