# 8 — On-disk formats, state and generated output

All layouts below were derived by parsing the files that ship in the folder (E-10).
Field names are hypotheses where marked **[INF]**; byte offsets are **[OBS]**.

## 8.1 `DISKDATA_<model>_<serial>_<firmware>.hdd` — SMART snapshot

480 bytes for HDDs, 17 280 bytes for currently-attached SATA drives; a sequence of
**16-byte attribute records** in ascending attribute-id order, terminated by an
`id == 0` record:

```
offset  size  field
00      1     attribute id (0x01, 0x03, 0x04, 0x05, 0x07, 0x09, 0x0A, 0x0C … 0xBC)
01      2     flags / status word (LE)      e.g. 0x002F, 0x0032, 0x0023
03      1     current value                 (0x77 = 119, 0x50 = 80)
04      1     worst value                   (0x63 = 99,  0x50 = 80)
05      1     threshold
06      6     raw value (LE, vendor defined)
0C      4     spare / vendor data
```

Real sample (`ST500LM021…hdd`):

```
01 2f00 77 63 06 80a42a0d0000 00000000   id=01 flags=0x2F cur=119 worst=99 thr=6
09 3200 50 50 00 f64400000000 00000000   id=09 flags=0x32 cur=80  worst=80 thr=0 raw=0x44F6 = 17654 h
0c 3200 58 58 00 e03000000000 00000000   id=0C flags=0x32 cur=88  worst=88 thr=0
b7 3200 64 64 00 000000000000 00000000   id=B7 flags=0x32 cur=100 worst=100 thr=0
```

**[OBS]** The earlier hypothesis that the raw value starts at byte 5 is wrong: byte 5 is
the **threshold**, and the raw value occupies bytes 6–11. Attribute 9 (Power-On Hours)
decoding as `0x44F6` = 17 654 h (~2 years) confirms the offset, and the `.dat` table
reports threshold 0 for attribute 9 while attribute 1 reports threshold 6.

## 8.2 `…​.dat` — interpreted attribute table (same basename as the `.hdd`)

3 234 bytes = 49 **66-byte records**, one per attribute, containing the *interpretation*
rather than the measurement:

```
offset  size  field
00      1     record marker (0x01)
01      1     attribute id
02      2     flags / status word (LE)
04      1     current value
05      1     worst value
06      1     threshold
07      6     raw value (LE)
0D      1     status code (0x02 = "OK", 0x13 = "OK (Always passing)")
0E      52    NUL-terminated status text
```

Sample:

```
01 01 2f00 68 63 06 38d662000000 02  "OK" …
01 03 2300 62 62 00 000000000000 13  "OK (Always passing)" …
01 04 3200 56 56 00 0c3800000000 13  "OK (Always passing)" …
```

The status/description text is NUL-terminated ASCII at offset 14: `OK`,
`OK (Always passing)`, and per-attribute prose. **[INF]** So the pair of files is
`<id>.hdd` = measurements, `<id>.dat` = names/descriptions/threshold class. This matches
the `CUnitSmartTable` unit.

## 8.3 `…​.hdi` — raw device identification snapshot

The file starts with an **ATA IDENTIFY DEVICE** image (512-byte sector, little-endian
words). **[OBS]** Field positions match the ATA spec:

```
0x00  0x0c5a        word 0  general configuration
0x14  "W62D6F0R"    words 10-19  serial number (20 bytes, space padded)
0x2e  "0002YXM1"    words 23-26  firmware revision (8 bytes)
0x36  "ST500LM021-1KJ152"  words 27-46  model number (40 bytes)
0x54  0x8010 …      capability words (LBA, DMA, PIO…)
```

662 bytes for SATA/SAS-attached devices (512 identify + 150 bytes of HDS metadata);
22 344 bytes for the `_scsi.hdi` variants. The `_scsi.hdi` file is **not** a raw
SCSI INQUIRY/VPD collection: it is HDS's own length-prefixed identity record,
`[len][product] 00 [len][revision]` followed by reserved bytes. **[OBS]**

**[INF]** Keeping the raw identify block lets the product show the ATA Information page
and re-derive geometry offline without touching the device again.

## 8.4 `HDSentinel.sta` — persistent status / history

CRLF text in INI syntax, **[OBS]**:

```ini
[General]
FirstMinTempSavedOn=46311
[HDR]
SK hynix SC311 SATA 256GB (244191 MB)_MD8BN12821280BI0F=2648642
ST4000VX000-2AG166 (3815445 MB)_ZGY8A4B5=466126
[HDW]
SK hynix SC311 SATA 256GB (244191 MB)_MD8BN12821280BI0F=1841403
```

* The key is `"<model> (<size> MB)_<serial>"` — the same identity used in the
  `.hdd`/`.hdi` filenames, so state follows a drive across ports.
* `46311` is a **Delphi `TDateTime`** day count (days since 1899-12-30) = 2026-10-16,
  i.e. the first min-temperature sample.
* `[HDR]`/`[HDW]` hold one integer per drive. **[INF]** Given the report fields
  "Total Data Read / Total Data Written" and their magnitude scaling with drive size,
  these are cumulative *read* and *write* counters (MB), used to survive restarts for the
  transfer-rate statistics.

## 8.5 `HDSentinel.ini` — settings (the authoritative feature schema)

Sections and keys **[OBS]**: `[Width]` (column widths for SMART/log grids, window
geometry), `[HDS]` (`Splash, Display, Load_Ransom, AutoStartSeconds, Tray, Transparency,
WinX, WinY, UpdFreq, EnableNotRespondWarning, DriveIconModify, StatusBgTransp,
DrawToDesktop, StatusWinTransp, DesktopX/Y, Lang, Unit, TransferUnit, DiskSizeUnit,
PartSizeUnit, RedThreshold`), `[HDD]` (`ButtonDetail, LogButtonDetail, DrivesHidden,
LogDrivesHidden, Sensors` — a 200-entry `Y|N…ICOND` string, `NoTrayIcon, ForceTrayIcon,
StatusWin, OnlyMax, PerfTotal, PerfTrayIcon`), `[Layout]` (`HDDDisplayOptions=11111000`,
`SidebarOptions, ColorSelected, ColorR/G/B, BGSelected, BGImage, Align, FontName,
FontSize, FontStyle, FontColor, AlertOrder, AlertColumn`), `[TrayIcon]`, `[Email]`,
`[Shutdown]`, `[Sound]`, `[LowSpace]` (`Thresholds=GLOBAL=1,DEFAULT=10`),
`[Panic]`, `[Update]`, `[Adv]` (`DisableScandisk, AtomicClock…, Condition, EnableXML,
XMLFile, EnableWMI, DetectByUsage, SaveTestResults, TestResultFolder,
MonitorWindowsEventLog, NetworkDrive(Icon), RemovableDrive(Icon), ExcludeDetect,
ExcludeIcon, IconSet, WaitBeforeScandisk, DisableUSBSCSI, PreventSpinDown`),
`[HotKey]` (6 bindings, `Mod1=5 Key1=113` → Ctrl+F2 style), `[Protection]`, `[Remote]`,
`[DDNS]`.

**[INF]** `[HDD] Sensors` with 200 `…ICOND` slots is the per-drive icon state cache;
`IconSet=1` selects the `Status*.icd` vs `Vista_Status*.icd` icon family (the `.icd`
files are the coloured drive icons for normal/green/yellow/red/blue states).

## 8.6 Logs and evidence of runtime behaviour

**`log.txt`** (E-11) — one line per lifecycle event, tab/space padded:

```
16/10/2026  12:01:21.525  STARTING 5.30.8
16/10/2026  12:05:59.041  CLOSING 5.30.8 PRO HTTP:0, TCP:0
17/10/2026  00:00:00.992  Uptime: 2590, RAM: 12034048, Threads: 5
```

**[INF]** `Uptime` = seconds since start, `RAM` = working set, `Threads` = thread count;
written once per day at midnight — a lightweight long-run stability log.

**`DriveAddRemoveLog.txt`** — device arrival/removal audit:

```
+ #0: SK hynix SC311 SATA 256GB / MD8BN12821280BI0F (244191 MB) (S)
- #3: SCSI    DISK / 1.00 (30216 MB) (S)
+ #3: Kingston DataTraveler 3.0 / ? (59114 MB)
```

**[INF]** `(S)` marks SSD; `#n` is the physical drive index; the `?` serial appears for
USB bridges that do not forward the serial.

**`HDSTest/<date>_CHANGE<id>_<model>_<serial>_<fw>.txt`** (E-15) — the generated report:
fixed-width "key . . . : value" layout, sections *Hard Disk Summary*, *ATA Information*,
temperature extremes with timestamps, Health/Performance bars (`####---- 80 %`), a
diagnosis paragraph and a support URL. Two files differing only in `CHANGE197/CHANGE198`
show the report-version counter in the filename.

**Other shipped artefacts** — `HDnotify.wav` (2006), `HDsirena.mp3` (2012) alert sounds;
`Status*.icd`/`Vista_Status*.icd` icon sets (2016); `hdsevtmsg.dll` event messages;
`hdsentinel.vsh`/`.vsx` Visual-Studio help-collection descriptors; `hds_eula_*.txt`
licence texts; `removehds7.vbs` a legacy VBscript cleanup; `unins000.*` the Delphi-built
uninstaller; `*.chm` help in en/fi/hu/it/pl/ru.

## 8.7 `detect.dat` / `.dlz`

`detect.dat` (127 986 B) and `detpex.dlz` (730 510 B), `storelib2.dlz` (912 463 B) are
**encrypted containers** — uniform byte distribution, no magic, no strings. The `.dlz`
extension is the product's marker for "encrypted DLL"; `detect.dll` (UPX) is the only
consumer. See §5.3 for what could not be recovered.
