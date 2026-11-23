# 7 — Licensing, service mode and system protection

## 7.1 Edition and licence artefacts — [OBS]

| artefact | content |
|---|---|
| `hdsversion.txt` | `5.30.8` + line `PRO` |
| `HDSentinel.key` | 512 bytes, **UTF-16LE hex strings** in a small binary record |
| `log.txt` | `CLOSING 5.30.8 PRO HTTP:0, TCP:0` |
| `HDSentinel.ini` | no licence data; all functional settings only |
| registry | `SOFTWARE\HD Sentinel`, `SOFTWARE\HD Sentinel\SMART\` |

`HDSentinel.key` decoded (E-10):

```
00 10 30 00  30 00 32 00 37 00 30 00 46 00 38 00 44 00 41 00 41 ff 32 00 ...  (UTF-16)
→  "0270F8DAA\xff2AE81 92\0" ... "0224 9F95 9485 CEAF426E" ... "00208A"
```

**[INF]** The file holds several UTF-16 hex fields (a 9-hex-char code, a longer 20-char
code, and a 6-char code) with 1-byte separators/flags between them — a segmented
licence key rather than a signed blob. `fCRC` (unit) plus the `Key` unit verify it; the
loader checks that the file sits beside the EXE. Because the fields are hex text and the
file is only 512 bytes with zero padding after ~0x80, the structure is a fixed-layout
record, not a certificate.

Related units: `Activate`, `Key`, `UnitDemoFuncs`, `UnitFormAddReg` (`TFormAddReg`),
`UnitFormEvaluationNotice` (`TFormEvaluationNotice`), plus the shipped
`fnp_act_installer.dll` (Macrovision/FlexNet activation-service installer) and
`fnpActSvc*` entry points.

## 7.2 Trial / evaluation behaviour — [OBS] + [INF]

`en.lng` states the commercial boundary explicitly:

> "Note: the registered version can send alert e-mails and turn off the computer when a
> new hard disk problem is found and logged."

and the activation page describes both paths:

> "Please enter your registration name … and registration key you received. If your
> computer has an active internet connection, please select on-line activation: this
> case the registration and activation is automatic … Otherwise, please select the
> e-mail activation method and send the displayed file to the author. You'll receive
> your activated keyfile, please put it into the folder of the application."

**[INF]** Therefore: unlicensed mode = full monitoring/SMART display, but e-mail alerts,
shutdown and report submission are gated; activation = either (a) online call validated
against the vendor, or (b) manual e-mail exchange where a request file is generated and
a response keyfile is dropped into the program folder. The `fnp_act_installer.dll`
indicates the online path may install a FlexNet licensing service.

The evaluation UI (`TFormEvaluationNotice`, caption internally "Acoustic Management",
tabs, `LabelHeader` "Attention: your data may not be fully protected.",
`LabelDiscount`, `LabelURL`, `LabelPlus`, `XiButtonClose` "&Cancel", `XiButtonEnterKey`
"&Set") is a timed nag that also carries the discount link (§6.3).

## 7.3 Service / session-0 architecture — [OBS]

Units: `OunitService`, `lSvcMgr`, `ServiceDesktop`, `uCiaServiceTools`, `uSPGetSid`,
plus `advapi32` service API imports
(`OpenSCManagerA, CreateServiceA, StartServiceA, QueryServiceStatus, ControlService,
DeleteService, RegisterServiceCtrlHandlerA, StartServiceCtrlDispatcherA`) and the
registry path `\SYSTEM\CurrentControlSet\Services\HardDiskSentinelService`.

The binary contains a verbose service trace vocabulary (E-02):

```
HardDiskSentinelService: -- Init Service:
HardDiskSentinelService: -- Main EXE:
HardDiskSentinelService: -- Checking UI0Detect
HardDiskSentinelService: -- Ignoring UI0Detect
HardDiskSentinelService: --   Showing main form
HardDiskSentinelService: --   Pausing service / Resume completed / Service stopped
HardDiskSentinelService:  NumOfDrives:
HardDiskSentinelService: -- F1 … F1.15 … F2 OK          (staged init steps)
HardDiskSentinelService: --   Rem.catcher OK
```

**[INF]** The service **is the same HDSentinel.exe** run as `LocalSystem`: it performs
the staged init (`F1.x`, `F2`), checks whether the legacy `UI0Detect` service is present
in order to show its window on the interactive desktop, and exposes pause/resume/stop
control. Running as LocalSystem is what gives it raw-disk access even when no user is
logged on. `uSPGetSid`/`uCiaServiceTools` handle the SID privileges needed for that.

## 7.4 "Ransomware protection" — [OBS]

Three independent pieces of evidence:

1. `HDSentinel.ini` contains `Load_Ransom=Yes` in `[HDS]`.
2. `winsched.txt` is a **scheduled-task management trace**:
   ```
   16/10/2026 12:01:24  Remove : : Already REMOVED
   16/10/2026 12:01:24  Check :_Ransom : NOT installed
   16/10/2026 12:01:25  Install Ransom:_Ransom : INSTALLED
   16/10/2026 12:05:58  Remove : : REMOVED
   16/10/2026 12:05:59  Check :_Ransom : Already installed
   ```
3. The binary contains the command
   ```
   reg query "HKLM\SOFTWARE\Microsoft\Windows Defender\Windows Defender Exploit Guard\
   Controlled Folder Access\AllowedApplications" /s
   ```
   (`SOFTWARE\Microsoft\Windows Defender\Windows Defender Exploit Guard\Controlled
   Folder Access` string present).

**[INF]** Hard Disk Sentinel's "ransomware protection" is a Windows **scheduled task
named `_Ransom`** that it creates/removes at startup, plus registration of its own
executables in the **Defender Controlled Folder Access allow-list** (so that its
writes are not blocked). It is task-scheduler based, not a filter driver — consistent
with the absence of any HDS-owned kernel driver (the only driver present is the
third-party EldoS one, §5.2). `winsched.txt` is the audit log of those
create/delete operations, and it shows the feature being toggled on and off with the
`Load_Ransom` setting.

## 7.5 Configuration protection — [OBS]

`[Protection]` in the INI: `PassMain, PassConf, AutoLogOut, LogOutTime, Password,
Password2`. Both passwords use the same placeholder scheme as e-mail/DDNS credentials
(`Password=0000` when empty). Units `UnitFormProtectConfig` and `Activate` implement the
lock; `AutoLogOut` returns to the locked state after N minutes.

**[INF]** The scheme is a UI lock, not encryption: there is no key-derivation unit in the
module list (`fCRC` is a CRC helper; OpenSSL is present only for Indy TLS), so the
four-digit-style obfuscation is reversible by anyone with file access.
