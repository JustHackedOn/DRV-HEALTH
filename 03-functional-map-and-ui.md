# 3 — Functional map and user-interface surface

All of §3 comes from decoding the 23 `TPF0` form streams (E-04) and the 1 275-string
localisation bundle `en.lng` / `LNG/EN` (E-05). Captions that appear as `Label12`,
`ToolButton8`, `TabSheet8` are developer placeholders that the runtime replaces from
the language table — this is visible in `en.lng`, where the text for those ids lives.

## 3.1 Window inventory

| form resource | root class | components | role |
|---|---|---|---|
| `TFORM3` | `TForm3` | **222** | **main window** ("Hard Disk Sentinel") |
| `TFORM2` | `TForm2` | **424** | **configuration dialog** (26 tabs) |
| `TFORM1` | `TForm1` | 46 | "HD Drives" drive/tray-icon selector, tray popup menu |
| `TFORMSEEKTEST` | `TFormSeekTest` | 58 | seek/response-time test + temperature/CPU/disk graphs |
| `TFORM6` | `TForm6` | 24 | information/text page |
| `TFORMDISKTEST` | `TFormDiskTest` | 21 | surface (read/write) test with progress/ETA |
| `TFORMDEVICETYPE` | `TFormDeviceType` | 20 | device-type override |
| `TFORMCUSTOMTEMP` | `TFormCustomTemp` | 18 | per-drive custom temperature thresholds |
| `TFORMNAS` | `TFormNAS` | 17 | NAS / network share monitoring |
| `TFORMSENDRAWREPORT` | `TFormSendRawReport` | 15 | send raw SMART report to the author |
| `TFORM3/TFORM5/TFORM7` | `TForm5/6/7` | 11–13 | auxiliary dialogs |
| `TFORMDRIVEEVENTS` | `TFormDriveEvents` | 13 | per-drive event/log window |
| `TFORMDRIVESELECT` | `TFormDriveSelect` | 16 | drive picker |
| `TFORMPROTECTCONFIG` | `TFormProtectConfig` | 12 | password protection settings |
| `TFORMADDREG` | `TFormAddReg` | 9 | registration/activation |
| `TFORMEVALUATIONNOTICE` | `TFormEvaluationNotice` | 16 | trial/evaluation nag screen |
| `TFORMALARMDISPLAY` | `TFormAlarmDisplay` | 6 | alert popup |
| `TFORMDATEDIALOG` | `TFormDateDialog` | 6 | date picker |
| `TFORMHINTWINDOW` | `TFormHintWindow` | 3 | custom tooltip |
| `TFORMPROGRESS` | `TFormProgress` | 4 | progress splash |
| `TFORMSERVICESTART` | `TFormServiceStart` | 2 | "service is starting" window |
| `TFORMTEXTINFO` | `TFormTextInfo` | 6 | plain text viewer |

Component totals across all forms: 234 `TLabel`, 111 `TCheckBox`, 107 `TXiButton`,
88 `TMenuItem`, 63 `TEdit`, 55 `TTabSheet`, 23 `TPageControl`, 20 `TToolButton`,
16 `TListView`, 14 `TImageList`, 14 `TGroupBox`, 13 `TSpinEdit`, 12 `TTimer`,
12 `TPopupMenu`, 9 `TBitBtn`, 9 `TQProgressBar`, 8 `TRadioButton`, 7 `TChart`
(TeeChart), 7 `TOpenDialog`, 6 `TSaveDialog`, 5 `TMemo`, 4 `TTrackBar`,
4 `TScrollBar`, 2 `TRichEdit`, 2 `THeartMachine`, 2 `THDSDrawGrid`,
1 `TVirtualDrawTree` (VirtualTreeView), 1 `TMediaPlayer`, 1 `TStatusBar`,
1 `TMainMenu`, 1 `TXPmenu`, plus the Indy network components (§6.1).

## 3.2 Main window (`TForm3`) — [OBS]

Layout: `PanelHDSelector` (left: `PanelPhysHD` physical / `PanelLogHD` logical lists)
+ `PanelDetails` (right, paged) + `Panel2` toolbar + status bar.

Detail pages (`TPageControl1`):

| page | content observed |
|---|---|
| **Overview** | Health % and Performance % with text verdicts, power-on time, estimated remaining lifetime, `XiButtonRetestPowerOnTime` ("&Retest"), promo labels (`LabelPlusDevInfo` → "9999999999", "100000000 TB") |
| **Temperature** | current / maximum / minimum ever, timestamps of extremes, per-drive maximum, custom thresholds, and a nested page control `PageControlTempHis` → *Current*, *Daily Average*, *Daily Maximum*, *Daily Minimum* with `TChart`s |
| **SMART** | attribute grid + `Label23` "Flags", "Threshold exceed date:", "Show:" combo (`ComboBoxShowSMARTword` → "Raw attribute values"), `CheckBoxLabels` |
| **Information** | ATA/device identification, partition table, hardware attribution |
| **Log** | `LabelLogEntries` count, "&Clear Log" |
| **Performance** | `HeartMachine1/2` (usage % + transfer rate "oscilloscope" controls), `TChart` |
| **Alerts** | alert log, "&Clear Log" |
| **Partitions** (`PageControlLogical`) | logical-drive view |

Toolbar buttons (`TToolBar1`, icons from `TImageList`s): `ToolButtonAcoustic`,
`ToolButtonSeekTest`, `ToolButtonSurfaceTest`, `ToolButtonSelfTest`,
`ToolButtonOnlineCheck`, `ToolButtonTestRep`, `ToolButtonCfg`, `ToolButtonHelp`
plus generic navigation buttons. **[INF]** = acoustic management, seek test,
surface test, SMART self-test, online health check, test-report generation,
configuration, help.

Dockable extras: `TToolBar` with `DragKind`, `TPageControl` tabs marked
`ShowHint`; `TStatusBar` with panels; an `ActionList` (`StdActns/ListActns/ExtActns`
units) wires menu commands to actions.

`TPopupMenuTray` (on `TForm1`) items, verbatim:

```
Details          &Show Window        &Hide Window        Disks
&Configuration   Temperature Graph   -                   Help
&About           -                   Enable sound        Disable sound
Update hard disk info  -             E&xit
```

## 3.3 Configuration dialog (`TForm2`) — [OBS]

26 `TTabSheet`s, 424 components. Recovered page/group captions and settings include:

* **HD Drives** — "Select the hard disk(s) you want to view in the main window.
  Double click to select system tray icon."; "Display only the highest temperature on
  tray"; "Display total performance on tray"
* **Preferences** — *Language:*, *Temperature Unit:*, *Transferred Data Unit:*
  (MB…), *Hard Disk Size Unit:*, *Partition Size Unit:*, *Load with Windows*,
  pre-start delay (`LabelPreStartDelay`)
* **Status window** — *Transparency:*, *Font:*, *X:*, *Y:*, *Color Option*,
  *Background* (image picker), *Align to screen edges*, *Full transp*, *AlwaysOnTop*
* **Desktop** — draw the status panel directly on the wallpaper ("Draw to desktop"
  in the INI)
* **Tray** — *Above / Between … / below* thresholds, *Flash tray icon condition*,
  *use classic tray icons*, *Display temperature on tray icon*, *Modify Tray Icon Font*,
  three colour triplets (Above/Between/Below background+foreground, stored as
  `AboveBack=8421631` etc.)
* **Alerts** — the columns "sound / email / shutd / panic" against trigger rows, plus
  `CheckBoxPanicFail`, "Set free space threshold", "Select sound file"
* **E-mail configuration** — sender/recipient/CC/BCC, server, port, SSL/TLS, user,
  password (obfuscated in the INI as `Password=0000`), daily status mail + time,
  MAPI/NETSEND/event-log/execute-app targets, "Display" and "Custom message file"
* **Registration / activation**, **Update**, **Advanced**, **Hotkeys** (6 configurable
  global hotkeys, `Mod1..Mod6/Key1..Key6`), **Protection** (main/config passwords,
  auto log-out timer)

Every one of these maps 1:1 to an INI key in `HDSentinel.ini` (§8.5), which is the
authoritative list of persisted settings.

## 3.4 Test and utility dialogs

**`TFormSeekTest` (58 components)** — three `TChart`s + group boxes `GroupBoxSeek`,
`GroupBoxTemp`, `GroupBoxCPU`, `GroupBox1`, `GroupBoxInfo`. **[OBS]** This is the
*response-time / seek* benchmark: it plots the measured random-access latency against
temperature and CPU load and shows min/avg/max in `LabelSeekMind`. **[INF]** Keeping
temperature and CPU in the same plot is how the product argues that slow performance is
thermal/controller-related rather than disk failure.

**`TFormDiskTest`** — "Disk Test" with *Current Test*, *Status*, *Response*,
*Estimated Time Remaining*, *Hard disk*, "&Cancel", "&Background". **[OBS]** This is
the surface test (read/verify/write/refresh). The "&Background" button plus the
`UnitDiskTest` unit and `TThread` descendants show it runs on a worker thread so the GUI
stays live.

**`TFormAlarmDisplay` / `TFormHintWindow` / `TFormDateDialog` / `TFORMPROGRESS`** —
alert popup, styled tooltip, date input, progress splash.

## 3.5 Localisation engine

**[OBS]** 40 language pairs ship: `ar be bg cn cz da de du fi fr gr hu id it jp ko mk
nl no pl ptbr ro ru sk sp sw tr tw uk` each with a `<lang>.lng` (≈50–70 KB) and a
`<lang>pro.lng` (≈8 KB, the "pro" additions), plus CHM help for `en fi hu it pl ru`.
`en.lng` is **not** a resource-string table — it is a flat CRLF-delimited list of
1 275 strings (`MultiLang`/`MultiLangExt` units), addressed by index. The English list
is also embedded inside the EXE as the `LNG/EN` resource (58 428 bytes, byte-identical
to `en.lng`), so the program can run without any external language file.

Because the list is a flat, index-addressed array, the language files must be rebuilt
for each release; a stale `.lng` produces the classic "shifted captions" failure mode.

## 3.6 Feature list recovered from strings and UI

**[OBS]** + **[INF]** consolidated capability list:

* per-drive and per-logical-drive monitoring, tray icons with temperature, desktop panel
* SMART attribute table with *value / worst / threshold / raw*, flags, and
  per-attribute change tracking ("threshold exceed date")
* health % and performance % with verdict text and lifetime estimate
* temperature history: current / daily min / daily max / daily average, per-drive
  min/max ever with timestamps
* disk performance: transfer rate, read/write rate, activity %, "heart machine" gauge
* ATA information page (cylinders/heads/sectors, ATA revision, transport version,
  buffer size, NCQ, TRIM, SATA generation), partition information
* acoustic management (AAM) read/write, spin-up/spin-down, APM control
* seek/response-time benchmark; surface test; short/extended SMART self-tests
* alerting: sound (WAV/MP3 via MCI), e-mail, NET SEND, Windows event log, run
  program, MAPI, balloon, custom message, shutdown/pause-the-machine ("panic")
* daily status e-mails, weekly/daily report generation, HTML and text reports,
  test-report submission to `reports@hdsentinel.hu`
* remote monitoring: built-in web server, remote control port, DDNS updater
* NAS / network-attached storage monitoring, network drive and removable-drive icons
* WMI provider output and XML export (`HDSentinel.xml`)
* hotkeys, password protection of config/main window, auto-logout
* multi-language UI, Windows help (CHM), command-line switches and service mode
