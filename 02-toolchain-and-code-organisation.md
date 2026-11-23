# 2 — Toolchain, runtime and code organisation

## 2.1 Toolchain identification (all [OBS])

| signal | value | interpretation |
|---|---|---|
| linker version | 2.25 | Borland linker (Delphi 7 / C++Builder 6-era RTL) |
| section names | `CODE DATA BSS .idata .tls .rdata .reloc .rsrc` | Borland PE writer |
| timestamp | `0x2A425E19` | Delphi placeholder stamp |
| `DVCLAL` resource (16 B) | `a28cdf98 7b3c3a79 26713f09 0f2a2517` | Delphi compiler/edition licence cookie — present in every Delphi EXE |
| `PACKAGEINFO` resource (4 512 B) | 334 unit names | design-time unit registry |
| resources `TFORM1…TFORMSEEKTEST` | `TPF0` streams | VCL forms serialised by `TStream` |
| `LNG/EN` resource (58 428 B) | identical to `en.lng` | localisation blob |
| `JPG/HDDLIGHT`, `PNG/GREEN|RED|YELLOW|HDSENTINEL` | RCDATA | custom resource types for UI art |
| RTL error strings in `.rsrc` STRINGTABLE | `Access violation at address %p in module '%s'`, `Class %s not found`, … | `SysUtils`/`Classes`/`Forms` `ResStringRec` messages |

No MSVC artefacts: no Rich header, no `.pdata`/`.gfids`, no PDB, no `_initterm` prologue
family. The imports are declared the Borland way (§2.4).

## 2.2 The unit map — how the program is actually partitioned

The `PACKAGEINFO` resource lists the linked Delphi units. 334 distinct names were
recovered (E-06). Grouped, they describe the architecture far better than the UI does:

**Core / RTL / VCL**
`SysUtils, System, SysInit, Classes, RTLConsts, Forms, Controls, Graphics, Menus,
StdCtrls, ComCtrls, ExtCtrls, Dialogs, Buttons, ComDlg, Printers/WinSpool, Registry,
IniFiles, SyncObjs, Variants, Math, DateUtils, RichEdit, Themes, MultiMon, Imm,
TlHelp32, PsAPI, WinSvc, WinInet, UrlMon, ShellAPI, ShlObj, CommCtrl, FlatSB`

**In-house foundations**
`CUnitWinUtils, SystemUtils, YStrUtils, UTypes, UnitDevices, UnitSetupApi, rLogFile,
utils, UnicodeTools, EasyWideStrings, EasyUtilities, EasyShellTypes, EasyNSETypes,
fCRC, CUnitSmartTable, MultiLang, MultiLangExt, Win7LocaleFix`

**Hardware discovery (the "FX" engine)**
`FXOS, FXCommon, FXDevices, GMMSystem, FXMobo, SFXCPU, FXMemory, IFXBIOS, FXDriver,
FCSVUnit, FXNetwork, FXSensor, KUnitHardware, VGADetails, SMBios, SpecialDetect,
Consts`

**Storage / SMART / RAID**
`Scsi, HDD, hdd2, SSD, NVMe, Masks, NASDrives, StorageHW, USBInfo, ConfigMgr,
UnitRAIDLSI, WMRaidDevice, Unit3ware, LTO, ODSPTI, HUnitDevInfo, HDDLogStat`

**Networking**
`NetworkBase, WinSock, APingUnit, Nb30, UnitPipesD, kwmi, WbemScripting_TLB,
WMIProvider, mapimail` + the whole `Id*` Indy family (§6.1)

**Reporting / actions**
`UnitRepGen, HTML, ZLib, ZLibConst, SciZipFile, ZipHelp, EventLog, HDSActions,
UnitProjectThread, UnitProjectConfigThread, UnitLaunchThread, UnitMessageThread,
UThreadStringList, PerfCounter, ZPerfCounterPDH, PDH, adCpuUsage, textStreamUnit`

**Licensing / service / protection**
`Activate, Key, UnitDemoFuncs, OunitService, lSvcMgr, ServiceDesktop,
uCiaServiceTools, uSPGetSid, UnitFormProtectConfig, UnitFormEvaluationNotice`

**UI forms**
`Unit1..Unit7, Unit3, UnitHDS, UnitConfiguration, UnitFormSeekTest,
UnitFormDriveEvents, UnitFormDateDialog, UnitFormNAS, UnitFormProgress,
UnitFormDeviceType, UnitFormDriveSelect, UnitFormSendRawReport, UnitFormServiceStart,
UnitFormTextInfo, UnitHintWindow, UnitAlarmDisplay, UnitDiskTest, UnitDriveIcon,
UnitHDSAutorun, AlertF, DialogCheckBox, AUnitAddReg, gUnitFormCustomTemp`

**Third-party visual components**
`VirtualTrees (TVirtualDrawTree), XGrids (HDSDrawGrid), QProgBar, ProgressWheel,
XiButton, XPMenu, IconTools/IconTypes/IconLibrary, uHeartMachine, CanvasGraph,
ResListview, AlignEdit, Spin, Mask/MaskUtils`

**Charting (TeeChart)**
`Chart, TeEngine, TeeProcs, TeCanvas, Series, TeeConst, TeeFunci, TeeShape`

**Image/crypto/help**
`Rjpeg, JConsts (JPEG decoder), ZLib, OleServer/OleCtrls/SHDocVw (embedded browser),
HtmlHelp, WinHelpViewer, RHelpIntfs`

**[INF]** The `FX*`/`SFX*` prefix set is the naming convention of an OEM'd
hardware-inventory engine, and it is deliberately isolated from the in-house `Unit*`
and `HUnit*` modules. `GMMSystem`, `FXMobo`, `FXMemory`, `SFXCPU`, `IFXBIOS` provide
board/CPU/BIOS/RAM/DMI/SMBIOS enumeration; HDSentinel uses it to *attribute* a disk to
a controller, bus and physical slot (visible in the generated report:
`Disk Controller … Intel(R) USB 3.0 eXtensible Host Controller … [VEN: 8086, DEV: 8C31]`,
E-15).

## 2.3 Component architecture

```
                        ┌──────────────────────────────────────────┐
                        │ HDSentinel.exe  (VCL GUI, admin, unpacked)│
                        │                                          │
  \\.\PhysicalDriveN ────┤ UnitDevices / Scsi / ODSPTI / NVMe / SSD │
  \\.\SCSI*  \\.\TAPE ────┤ ATA IDENTIFY, SMART RD/TH, NVMe MI,      │
  \\.\SMARTVSD ──────────┤ SCSI pass-through, USB (UASP)            │
                        │                                          │
                        │ detect.dll  (UPX)  ── plugin/CLI loader   │──► det*.dll (vendor CLIs)
                        │ detect.dat  (127 986 B, encrypted)        │
                        │                                          │
                        │ kwmi/WMIProvider ── Win32_DiskDrive,      │
                        │      Win32_BaseBoard, MSSmBios, NVRAID    │
                        │                                          │
                        │ TIdHTTPServer :61220  ◄── remote web UI   │
                        │ TIdTCPServer  :61230  ◄── remote control  │
                        │ TIdSMTP / TIdSNTP / WinINet ──► internet  │
                        │                                          │
                        │ OunitService / lSvcMgr ── Windows service │
                        └──────────────────────────────────────────┘
                                  ▲                      ▲
                    HDSentinelTray.exe          HDSAction.exe / HDSCtrl.exe
                    (UPX, per-drive tray)       (UPX, project engine / control)
```

**[OBS]** All three satellites exist as separate signed EXEs in the folder and each has
its own version resource (`Hard Disk Sentinel Tray Application 1.9.0.0`,
`Hard Disk Sentinel Project Engine 5.30.0.0`, `Hard Disk Sentinel Control 5.30.0.0`);
`log.txt` shows the main EXE writing `CLOSING 5.30.8 PRO HTTP:0, TCP:0`, i.e. the
server state is owned by the main process (E-11).

## 2.4 Import model

**[OBS]** The static import directory names **702 functions from 18 modules**; `kernel32`
carries exactly one entry (`MulDiv`). That is the giveaway of the Borland RTL: the
compiler emits a private import block and resolves `kernel32` by name at start-up.

E-03 decodes that private block: **731 symbol names**, including the ones that matter
for this product:

* device/file: `CreateFileA, ReadFile, WriteFile, SetFilePointer, DeviceIoControl,
  QueryDosDeviceA, GetDriveTypeA, GetVolumeInformationA, GetDiskFreeSpaceA,
  FindFirstFileW/A, MoveFileA, CopyFileA, SetFileAttributesA`
* process: `CreateProcessA, OpenProcess, TerminateProcess,
  CreateNamedPipeA/ConnectNamedPipeA/WaitNamedPipeA/CallNamedPipeA,
  CreateMutexA, CreateEventA, CreateThread, SuspendThread/ResumeThread,
  SetPriorityClass, QueryPerformanceCounter`
* system: `GlobalMemoryStatus, GetSystemInfo, GetVersionExA, GetLogicalDriveStringsA,
  ExpandEnvironmentStringsA, GetComputerNameA, GetUserNameA, Beep,
  SetLocalTime` (used by the "atomic clock" SNTP feature), `OutputDebugStringA`
* security: `OpenProcessToken, LookupPrivilegeValueA, AdjustTokenPrivileges,
  InitializeSecurityDescriptor, SetSecurityDescriptorDacl, GetTokenInformation,
  LookupAccountSidA, OpenThreadToken` — privilege elevation and service/registry ACLs
* event log: `OpenEventLogA, ReadEventLogA, ReportEventA, RegisterEventSourceA,
  NotifyChangeEventLog`
* registry: the full `Reg*` family incl. `RegConnectRegistryA` (remote registry)

Statically imported GUI/network libraries: `advapi32(12)`, `comctl32(25)`,
`comdlg32(4)`, `gdi32(113)`, `icmp(3)`, `mpr(4)`, `netapi32(1: Netbios)`,
`ole32(25)`, `oleaut32(5)`, `shell32(6)`, `user32(212)`, `version(3)`,
`wininet(13)`, `winmm(5)`, `winspool.drv(4)`, `wsock32(5)`
(E-01).

**[INF]** Mapping that set onto behaviour: `icmp.dll` = the LAN "ping/scan" device
discovery (`APingUnit`); `netapi32!Netbios` = NetBIOS name enumeration (`Nb30`);
`mpr.dll` = `WNetAddConnection2A` for NAS/SMB shares (`NASDrives`, `UnitFormNAS`);
`wininet` = update checks, IP discovery (`hdsentinel.com/ip.php`) and the affiliate
redirect; `winmm` = MCI playback of `HDsirena.mp3`/`HDnotify.wav`;
`winspool` = printing the generated report.

## 2.5 The Delphi resource layer

**[OBS]** 23 forms are stored as `TPF0` binary streams in `RCDATA` (type 10), named
`TFORM1, TFORM2, TFORM3, TFORM5, TFORM6, TFORM7, TFORMADDREG, TFORMALARMDISPLAY,
TFORMCUSTOMTEMP, TFORMDATEDIALOG, TFORMDEVICETYPE, TFORMDISKTEST, TFORMDRIVEEVENTS,
TFORMDRIVESELECT, TFORMEVALUATIONNOTICE, TFORMHINTWINDOW, TFORMNAS, TFORMPROGRESS,
TFORMPROTECTCONFIG, TFORMSEEKTEST, TFORMSENDRRAWREPORT, TFORMSERVICESTART,
TFORMTEXTINFO`. A custom resource type `LNG/EN` holds the English string bundle, and
`JPG`/`PNG` custom types hold the status-light art.

The form streams are fully decodable (§3) and they contain the *event-handler names*,
which is how method-level behaviour can be attributed without a disassembler — e.g.
`FormSeekTest` binds `FormCreate/FormCloseQuery/FormClose/OnDestroy`, and every
`TTimer` carries its period, which exposes the polling design.
