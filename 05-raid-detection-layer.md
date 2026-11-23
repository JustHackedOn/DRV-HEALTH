# 5 — The RAID / vendor detection layer

## 5.1 The central discovery: `det*.dll` are renamed console programs

**[OBS]** `evidence/raw/binary_inventory.txt` (E-07) shows that the `det*` files are PE
images whose *subsystem is command-line*, whose version resources name **other
companies**, and whose imports pull in the matching vendor API library:

| file | real identity (version resource / imports) | vendor | packing |
|---|---|---|---|
| `dethp.dll` | *HP Array Configuration Utility CLI* 9.40.12.0 (`infomgr.dll`) | Hewlett-Packard | UPX |
| `dethp2.dll` | *Smart Storage Administrator CLI* 3.30.14.0, **x64** | Microsemi | none |
| `deta.dll` | imports `storarc.dll` (Adaptec ARC 2.06.00) | Adaptec | UPX |
| `detat.dll` | 87 608 B, MSVC 9, kernel32 only | Adaptec-family | none |
| `deta1.dll` | imports `109commandlib.dll` (`ASM2109CmdPacket`) | 3ware/AMCC | UPX |
| `detmv.dll` | *Command line utility for RAID product* 4.1.0.11 + `mv_api.dll` | Marvell | none |
| `detp.dll` | imports `pri2plgnnapa.dll`, `prdecode.dll`, `prerrlog.dll` | Promise | UPX |
| `detrc.dll` | *RAIDCore bcadm* RC-411-2008175.1 (`bc_vbdll.dll`) | Ciprico/RAIDCore | UPX |
| `detjm.dll`, `detjm2.dll`, `detjmx.dll` | MinGW-built (`.eh_fram`), msvcrt | JMicron | `detjmx` UPX |
| `detw.dll`, `detw64.dll` | x86 + x64 pair, `setupapi` | generic storage CLI | none |
| `detect.dll` | **Delphi**, UPX, `advanapi/wininet` | H.D.S. (the loader) | UPX |
| `detrd64.dll` | **EldoS RawDisk driver** 3.2.37, x64, imports `ntoskrnl.exe` | EldoS | none |
| `detpex.dlz` | not a PE — encrypted/packed payload (730 510 B) | ? | encrypted |
| `storectrl.dll` | *StoreLibTest* 4.15.0.0 (LSI CLI) | LSI/Broadcom | UPX |
| `storelib.dll`, `storelibir.dll`, `storelibir-2.dll`, `storelib2.dlz` | LSI StoreLib API (1 export each: `ProcessLibCommand`, `ProcessLibCommandIR2`) | LSI | mixed |
| `afaapi.dll`, `storarc.dll` | *Adaptec RAID Code API Library* 2.06.00 (227 / 2 684 exports) | Adaptec | none |
| `mv_api.dll` | *Marvell RAID DLL* 5.0.0.1026 (125 exports, `MV_*`) | Marvell | UPX |
| `prdecode.dll`, `prerrlog.dll`, `pri2plgnnapa.dll` | *Promise I2 API* (220 / 15 / 115 exports, `i2_*`, `decod_*`) | Promise | UPX |
| `109commandlib.dll` | *ASM109CL* 1.0.0.4 (24 C++ methods `IFCmdSmartReadData`, `IFCmdGetRAIDStatus`, …) | Asmedia/AMCC | none |
| `fnp_act_installer.dll` | *Activation Licensing Service Installer* 11.4.100 (Macrovision/FlexNet `fnpActSvc*`) | Macrovision | UPX |
| `infomgr.dll` | HP `InfoMgr*` object broker for the HP CLI | HP | UPX |
| `libeay32/ssleay32` | OpenSSL (3037 / 220 exports) used by Indy | OpenSSL | none |
| `libxml2.dll` | libxml2 (909 exports), used by the Promise plug-in | — | UPX |
| `hdsevtmsg.dll` | Delphi message DLL for the Windows event log | H.D.S. | none |

**[INF]** The architecture is therefore: `detect.dll` (Delphi) loads/drives a per-vendor
*console utility* per RAID family, parses its stdout, and folds the result into the same
device model as a plain ATA disk. Naming them `.dll` is an anti-tamper / anti-deletion
convention (and lets the installer drop them as "libraries").

**[OBS]** Corroboration from the CLI argument fragments found inside the main EXE:
`--manage --smart-get --attributes --disk `, `-x "get temperature"`, `smartctl`,
`--smart-get`, `TARGET ID`, `Suitable …`. The `smartctl` string confirms that a
smartmontools-style path exists as well.

### 5.1.1 Verified invocation mechanics — [OBS] (decompiled)

The earlier pass could only infer "spawned and parsed" from `CreateProcessA` being
imported. The call chain is now recovered end to end (E-17). Three functions do all of it:

**1. Command-line construction — `FUN_0049d238(dir, cmd, &out)`**

```c
if (dir == NULL)  out = cmd;                       // bare name, PATH lookup
else {
    out = dir;
    if (out[Len(out)-1] != '\\') out = out + '\\';  // ensure separator
    out = out + cmd;                               // plain concatenation
}
```

**2. Process launch + output capture — `FUN_004ca094(cmdline, hidden, dir, ...)`**

```c
CreatePipe(&readEnd, &writeEnd, &sa, 0);           // sa.bInheritHandle = TRUE
si.cb = 0x44; si.dwFlags = 0x101;                  // USESTDHANDLES|USESHOWWINDOW
si.wShowWindow = 0;                                // SW_HIDE
si.hStdInput  = GetStdHandle(STD_INPUT_HANDLE);
si.hStdOutput = writeEnd;  si.hStdError = writeEnd;
CreateProcessA(NULL, cmdline, NULL, NULL, TRUE, 0, NULL, cwd, &si, &pi);
CloseHandle(writeEnd);
while (ReadFile(readEnd, buf, 0xFF, &n, NULL) && n) append(buf, n);
WaitForSingleObject(pi.hProcess, INFINITE);        // synchronous
CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
```

That is a **hidden, synchronous child process whose stdout and stderr are captured
through a pipe** — the tool never shows a console window, and it blocks until the child
exits. This is the mechanism behind both the text-file scraping and the stdout scraping.

**3. Per-family drive paths**

* `FUN_00533644` — the `detw` handler (verified branch by branch):
  ```c
  name = (is64bit) ? &PTR_s_detw_dll_007dd444 /* "detw64.dll" */ : "detw.dll";
  FUN_004a2b28(1, &dir);                      // own program directory
  FUN_00405594(&cmd, name, " -detect");       // name + " -detect"
  FUN_0049d238(dir, cmd, &full);
  FUN_004ca094(full, 0, 0);                   // run it
  // then open "l3winfo.txt" from the same directory and parse it line by line
  ```
* `FUN_005329d8` — the LSI/StoreLib path:
  ```c
  FUN_004a2b28(1, &dir);
  FUN_00405594(&cmd, &PTR_s_storectrl_dll_007dd440 /* "storectrl.dll" */,
               " -scan 0 63 -detect");
  FUN_0049d238(dir, cmd, &full);
  FUN_004ca094(full, 0, 0);
  ```
  followed by reading `lsiinfoA.txt` / `lsiinfo.txt` with a `TStringList`
  (`vtable+0x68` LoadFromFile, `+0x1c` count, `+0x74`/`+0x14`/`+0xc`/`+0x3c` line access).
* `FUN_004f4c84` — the `smartctl`-output parser: it searches for `"smartctl"`,
  `"smartmontools."`, `"SMART READ ATTRIBUTE THRESHOLDS] DATA END"`, `"// Type=SCSI"`,
  `"<!-- D"` and `"//-->"`, so the same capture path is used for a smartmontools run.

**[OBS]** The plugin names are stored as a literal table in `.data` at `0x12a0e4`:
`detw.dll`, `deta.dll`, `detp.dll`, `pex\detpex.dll`, `detrc.dll`, `detmv.dll`,
`detat.dll`; `detw64.dll` and the strings `detjmx.dll -detect ` and
` -scan 0 63 -detect` appear separately. Argument templates therefore live in the EXE,
not in the `.dll`s.

**[OBS]** There is no shell involved: `CreateProcessA` is called with
`lpApplicationName = NULL` and the command line as the only input, and `ShellExecuteA`
appears only in the URI/help paths. Nothing is escaped, so a model string that reached
that command line unquoted would be injectable — the arguments are fixed literals, but
the *executable path* is the install directory, which is why the folder must not be
world-writable.

## 5.2 Consequence: `detrd64.dll` is a kernel driver in the install folder

**[OBS]** `detrd64.dll` has version info *"RawDisk Driver. Allows write access to files
and raw disk sectors for user mode applications in Windows 2000 and later"*,
`EldoS Corporation 3.2.37.145`, imports only `ntoskrnl.exe`, has `.pdata/PAGE/INIT`
sections (driver layout) and is Authenticode-signed. It is a **kernel-mode driver
renamed to `.dll`**, shipped next to the EXE.

**[INF]** It exists so that the surface test / SMART write paths can obtain sector-level
write access even where the storage stack refuses it. Risk-wise this is the most
privileged component in the folder: if it is ever registered as a service it runs in
ring 0. Nothing in the observed configuration files registers it by default
(`HDSentinel.ini` has no driver/service entry for it), so it appears to be an *optional*
path — but its presence, under a `.dll` name, defeats "no drivers installed" claims.

## 5.3 `detect.dat` — encrypted detection database

**[OBS]** 127 986 bytes, entropy ≈ 8.0 (uniform), no readable strings, no recognisable
header; the only adjacent loader is the UPX-packed `detect.dll`. `detpex.dlz` and
`storelib2.dlz` use the same `.dlz` extension for encrypted/packed payloads.

**[UNK]** The cipher and key could not be recovered statically: `detect.dll` is UPX
packed, so the decryption routine is not visible without unpacking, and the data has no
discriminating structure (no length table, no magic). Candidate model **[INF]**: the
file is a model-pattern database (controller/USB-bridge IDs → assumptions about
pass-through capability), keyed to the build, which is why it is encrypted rather than
plain text like the older `.dat` files.

## 5.4 Other privileged helpers

* `fnp_act_installer.dll` — Macrovision/FlexNet **activation service installer**
  (`fnpActSvcInstallWin`, `fnpActSvcFullUninstallWin`, `CdaSysGetTrackedErrors`).
  It installs a licensing *service* on demand; combined with `Activate`/`Key` units it
  is the online-activation backend.
* `bc_vbdll.dll` + `fnp_act_installer.dll` are linked: the RAIDCore UI is
  FlexNet-licensed, which is why the FlexNet installer ships here.
* `hdsevtmsg.dll` supplies the event-log message table used by
  `RegisterEventSourceA`/`ReportEventA` — the "Monitor Windows event log" and
  "write to event log" alert sinks (§6.5).
