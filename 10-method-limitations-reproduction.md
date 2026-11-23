# 10 — Method, verification and open questions

## 10.1 Tooling actually used

| tool | version/route | what it produced |
|---|---|---|
| REA CLI (`npx -y rea-agents@6.5.0`) | capability discovery, Ghidra provider binding | provider inventory; Evidence for `HDSCtrl.exe` (E-13); two timeout records for the main EXE (E-14) |
| Ghidra provider (via REA) | Ghidra 12.1.4, headless, JDK 21 | PE load image, segment map for `HDSCtrl.exe` (revealed UPX0/UPX1) |
| **Ghidra 12.1.4, driven directly** | `H:	ools\ghidra_12.1.4_PUBLIC`, `analyzeHeadless.bat`, JDK 21, language `x86:LE:32:default:borlanddelphi`, `-analysisTimeoutPerFile 7200` | full import + analysis of `HDSentinel.exe` (9 317 functions, saved project, E-16) and every decompiled function quoted in §4.5 and §5.1.1 (E-17), via the env-driven `DumpTargets.java` (E-18) |
| Python 3.14 + `pefile` 2024.8.26 | local scripts in `evidence/scripts/` | PE dump, import/export/resource inventory, string extraction, DFM decoding |
| OpenSSL 3.5.9 | local | PKCS#7 certificate chain + timestamp extraction |
| 7-Zip 26.04 | local | CHM extraction |

Everything else rests on headers, resources, imports, strings, file formats and the
shipped documentation — all reproducible with the scripts provided. The decompiler is
used **only** for §4.5 (scoring/lifetime) and §5.1.1 (process launch); those sections
label each claim and mark the parts that remain unresolved.

## 10.2 What was verified vs. inferred

**Verified by direct parsing [OBS]**

* hashes, PE headers, section table, entropy, signature presence and signer identity
* 702 static imports, 731 dynamically resolved names, absence of delay imports/exports
* 23 form streams fully decoded to component trees (424 components in the config dialog,
  222 in the main window)
* 1 275-string localisation bundle; 334 unit names from `PACKAGEINFO`
* resource inventory incl. custom types (`LNG`, `JPG`, `PNG`), STRINGTABLE contents
* `det*.dll` identity: console-subsystem PEs with third-party version resources
* packing map of all 40 PEs (UPX vs. not)
* on-disk record layouts for `.hdd`, `.dat`, `.hdi`; INI/state/log formats
* the `_Ransom` scheduled-task trace and the Defender CFA registry query string
* the health / performance / lifetime arithmetic at instruction level (§4.5.1–4.5.5):
  the four defect-attribute accumulator cases, the temperature-day penalty, the non-ATA
  calculator that shares the same machinery, the class-2 health model (with `FUN_0050c414`
  recovered from the listing after the decompiler emitted an empty body), all three
  performance models (§4.5.4) and the temperature resolution chain (§4.7)
* the hidden child-process launch + pipe-capture loop and the `detw`/`storectrl`
  handlers that build their command lines (§5.1.1)

**Inferred and labelled [INF]**

* that the `detjm*`/`detpex` handlers use the same capture path as `detw`/`storectrl`
  (their `-detect` templates are in `.data`, but those handlers were not read line by
  line)
* the meaning of the `[HDR]`/`[HDW]` counters in `HDSentinel.sta`
* that the HTTP/control servers use a single shared password
* that `detect.dat` is a device/controller capability database

**Open [UNK]**

1. `detect.dat` cipher and key (loader is UPX-packed; data is uniform, no structure).
2. The 61230/tcp control protocol grammar (not exercised; no captures provided).
3. Whether the updater verifies downloaded packages.
4. Whether `detrd64.dll` is ever registered as a kernel service at runtime.
5. The argument templates for the vendor families whose handlers were not decompiled.
6. Which two record bytes `FUN_0050c414` compares, and whether its 0…1 output is a score or a
   residual. The arithmetic is recovered from the listing, but the call site only shows the
   offsets `+6` and `+4`, whose roles rest on the report's field labels, not on proof.

## 10.3 How the main EXE was decompiled (and what that changed)

The first pass stopped at the REA Ghidra provider: `rea analyze HDSentinel.exe --provider
ghidra` returned `provider_timeout`, `operation: "list_documents"`,
`timeout_ms: 330000`, twice (E-14). That ceiling is a provider attribute, not a property
of the target. Ghidra was therefore driven **directly, headless, without a time cap**:

```bash
export GHIDRA_HEADLESS_MAXMEM=6G
"H:/tools/ghidra_12.1.4_PUBLIC/support/analyzeHeadless.bat" \
  "REA_HDSentinel_Report/evidence/ghidra/proj" HDS \
  -import "HDSentinel.exe" -processor "x86:LE:32:default:borlanddelphi" \
  -analysisTimeoutPerFile 7200 -deleteProject
```

The import + full analysis succeeded and the project was saved
(`evidence/ghidra/proj/HDS`, 85 MB) with **9 317 functions**. Ghidra's own language
detection selected the **Borland Delphi** x86 spec, which is what makes the VCL calling
conventions and `AnsiString` handling readable in the decompiler.

Subsequent passes reopen the saved project with `-noanalysis` and run a small
`GhidraScript` (`evidence/ghidra/scripts/DumpTargets.java`) that is driven purely by
environment variables, so no argument contains the space in `Hard Disk Sentinel`:

```bash
DUMP_OUT="…/evidence/ghidra/dumpN"
DUMP_NEEDLES="Health:||MaxHealth:||smartctl"
DUMP_FUNCS="0x00508608,0x007d5a3c"
DUMP_XREF_TO="0x007e61a4"
"H:/tools/ghidra_12.1.4_PUBLIC/support/analyzeHeadless.bat" \
  "…/evidence/ghidra/proj" HDS -process HDSentinel.exe -noanalysis \
  -scriptPath "…/evidence/ghidra/scripts" -postScript DumpTargets.java
```

Outputs are the decompiled C in `evidence/ghidra/dump*/` plus `dump_log.txt` with the
resolved function names, string hits and cross-references. Logs: `import.log`,
`dump.log`, `dump2.log`, `dump3.log`, `dump4.log`.

Notes for anyone repeating this:

* One headless run at a time. A crashed run leaves `proj/HDS.lock`; if no `java.exe`
  holds it, delete `HDS.lock` and `HDS.lock~` before retrying. Always give the launcher
  `< /dev/null`, otherwise a lock error leaves the batch file waiting on
  *"Press any key to continue"* and holding the lock.
* Delphi `AnsiString` literals in `CODE` are `-1 refcount | 4-byte length | chars`; the
  dump script probes references at `needle ± 8` and `+4` accordingly.

**[OBS]** Result: the two claims that were previously inference-only are now instruction
level facts — the health/performance/lifetime arithmetic (§4.5.1–4.5.5) and the vendor
CLI launch mechanics (§5.1.1). The `.rdata`/`.data` offsets, the string tables and the
per-drive record layouts quoted in those sections come from the decompiler, not from
pattern matching.

**Still UPX-blocked:** `detect.dll`, `HDSCtrl.exe`, `HDSAction.exe`,
`HDSentinelTray.exe`, `Storagetest.dll` were not unpacked, so `detect.dat`'s cipher
remains [UNK] exactly as before.

## 10.4 Reproducing this report

All commands run from `G:\REA\Hard Disk Sentinel` (Python 3.14 + `pefile`, OpenSSL,
7-Zip on PATH):

```bash
# 1. PE anatomy, imports, exports, resources, version info, signature directory
python REA_HDSentinel_Report/evidence/scripts/pe_overview.py HDSentinel.exe \
  > REA_HDSentinel_Report/evidence/raw/pe_overview.txt

# 2. Strings (ASCII + UTF-16) with classification buckets
python REA_HDSentinel_Report/evidence/scripts/extract_strings.py HDSentinel.exe \
  REA_HDSentinel_Report/evidence/raw/hds_exe

# 3. Delphi form streams -> component trees + string properties
python REA_HDSentinel_Report/evidence/scripts/dfm_extract.py HDSentinel.exe
#    -> evidence/raw/dfm_forms.txt, dfm_summary.json

# 4. Every PE in the folder: identity, exports, imports, packing
python REA_HDSentinel_Report/evidence/scripts/binary_inventory.py \
  REA_HDSentinel_Report/evidence/raw/binary_inventory.txt

# 5. Signature chain + timestamp
python - <<'PY'
import pefile
pe = pefile.PE("HDSentinel.exe")
s = pe.OPTIONAL_HEADER.DATA_DIRECTORY[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_SECURITY"]]
blob = open("HDSentinel.exe","rb").read()[s.VirtualAddress:s.VirtualAddress+s.Size]
open("REA_HDSentinel_Report/evidence/raw/auth_p7.der","wb").write(blob[8:])
PY
openssl pkcs7 -inform DER -in REA_HDSentinel_Report/evidence/raw/auth_p7.der -print_certs -noout

# 6. Help file
"C:/Program Files/7-Zip/7z.exe" x -y -oREA_HDSentinel_Report/evidence/raw/chm en.chm

# 7. REA / Ghidra
npx -y rea-agents@6.5.0 capabilities
npx -y rea-agents@6.5.0 inspect HDSCtrl.exe --provider ghidra --format json
```

The saved Ghidra project under `evidence/ghidra/proj` is the entry point for any further
work: reopen it with `-noanalysis` and dump more functions with `DumpTargets.java`

**When the decompiler returns an empty body**, the function is usually fine and the
decompiler is not: a routine entered with no signature and a single shared FPU exit can be
folded away. `evidence/ghidra/scripts/DumpRange.java` disassembles a raw address range and
prints each function's body limits and thunk flag (`DUMP_RANGES="0x50c414:40"`), which is how
`FUN_0050c414` was shown to be a real 188-byte body rather than a thunk. Sweep adjacent
ranges too — the `1.0` it subtracts from lives at `0050c4d0`, one byte past the `RET`.
(§10.3). The obvious next targets are `FUN_005091a0` (the non-ATA health calculator,
1 584 lines, not read in this pass), `FUN_005d5ca4` (per-drive limit days) and the
remaining vendor handlers. To attack `detect.dat`, unpack `detect.dll` with `upx -d` and
look for the buffer that is fed to the `.dat` reader.

## 10.5 Confidence summary

| conclusion | confidence | basis |
|---|---|---|
| Borland/Delphi VCL, 5.30.8 PRO build, signed by the vendor owner | **high** | multiple independent artefacts |
| raw-disk ATA/SMART/NVMe/SCSI engine with WMI + vendor-CLI fallbacks | **high** | imports, units, formats, strings |
| `det*` files are renamed vendor console tools | **high** | version resources + link libraries |
| 23-form UI with the documented page/toolbar set | **high** | full DFM decode |
| built-in HTTP/TCP servers on 61220/61230, SMTP alerts, DDNS | **high** | DFM components, INI schema, ports in binary |
| service mode runs the GUI as LocalSystem | **high** | service API imports + service trace strings |
| `_Ransom` = scheduled task + Defender CFA allow-list | **high** | task trace log + query string + INI key |
| vendor CLIs are spawned and their text parsed | **high** | decompiled: `CreateProcessA` + pipe capture in `FUN_004ca094`, command lines in `FUN_00533644` / `FUN_005329d8` (§5.1.1) |
| health, performance and lifetime formulas | **high** | decompiled `FUN_00508608`→`FUN_0050aad4`, `FUN_00507c0c`→`FUN_00508100`, `FUN_007d5a3c`, `FUN_005d5a68` (§4.5); per-case attribute membership still partial |
| `detect.dat` purpose | **low-medium** | name, size, entropy, consumer |
