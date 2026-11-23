# 9 — Security assessment

Scope: the shipped artefacts in `G:\REA\Hard Disk Sentinel\` as analysed statically.
Nothing below was validated by executing the software; items that would need a live
test are marked **[UNK]**.

## 9.1 Exploit-mitigation posture — [OBS]

`DllCharacteristics = 0x0000` on the main EXE:

| mitigation | state |
|---|---|
| ASLR (`DYNAMIC_BASE`) | **off** |
| DEP / NX (`NX_COMPAT`) | **off** |
| Control Flow Guard (`GUARD_CF`) | off (and no load config at all) |
| SEH protection (`NO_SEH` inverse) | not applicable/no SEH table |
| SafeSEH-style tables | absent |
| `/GS` stack cookies | no evidence (no load config, Borland RTL) |
| RELRO-equivalent | n/a |

The image *is* relocatable (218 KB `.reloc`), so ASLR could be enabled with a single
`/DYNAMICBASE`-equivalent flag, but it is not. A memory-corruption bug in the parsers
(SMART strings from device, WMI data, vendor CLI output, HTTP requests) would be
directly exploitable without ASLR/DEP, **in a process that necessarily runs as
administrator / LocalSystem**.

## 9.2 Privilege and trust boundary — [OBS] + [INF]

The product cannot do its job unprivileged, so the design deliberately escalates:

* raw device handles (`\\.\PhysicalDriveN`, `\\.\SCSI*`) require admin;
* the service path runs `HDSentinel.exe` as **LocalSystem** and can show its window on
  the interactive desktop (`ServiceDesktop`, `UI0Detect`);
* the companion EXEs carry `requireAdministrator` manifests (observed in
  `HDSCtrl.exe`'s embedded manifest, E-15/filtered strings);
* token/SID manipulation (`OpenProcessToken`, `AdjustTokenPrivileges`,
  `LookupPrivilegeValueA`, `uSPGetSid`) and `SetSecurityDescriptorDacl` are used to
  grant access to its own objects.

**[INF]** Consequence: any code path reachable from a lower-privileged context (HTTP
request, alert file, parsed device string, vendor CLI output) is a privilege-escalation
candidate, because the parsing process is System.

## 9.3 Remote surface — [OBS] + [INF]

| surface | detail | risk |
|---|---|---|
| HTTP status server, default **61220/tcp** | `TIdHTTPServer`, single `WebPassword`, **plaintext HTTP** (no `TIdServerIOHandlerSSL` on the server; OpenSSL is wired only to SMTP/TLS clients) | credentials and disk inventory in cleartext; admin-level process behind it |
| control server, default **61230/tcp** | `TIdTCPServer`/`IdCmdTCPServer` command protocol | unauthenticated-looking command channel if enabled ([UNK] — protocol not decoded) |
| SMTP client | AUTH over SSL/TLS, `smtp.gmail.com:465` defaults | e-mail password stored in INI (§9.4) |
| DDNS updater | DynDNS / NoIP / custom URL | outbound credentials, plaintext update protocol |
| WinINet calls | `http://…/ip.php`, `http://…/redir.php?url=`, shareit cart | **unauthenticated HTTP**: subject to interception/redirect |
| update EXE | `harddisksentinelupdate.exe` (own signed binary) | **[UNK]** whether the downloaded package is verified; not visible statically |
| LAN probing | ICMP echo + NetBIOS enumeration | the app actively scans the local network for NAS devices |

Both servers are **off by default** (`Web=0`, `Ctrl=0`), which is the only mitigation.
The feature set is nevertheless built for internet exposure (DDNS integration exists
specifically to make the machine reachable on a dynamic address).

## 9.4 Credential storage — [OBS]

Secrets live in `HDSentinel.ini` under `[Email] Password`, `[Protection] Password/
Password2`, `[Remote] WebPassword`, `[DDNS] DynDNSPassE/NoIPPassE`. Empty values are
written as `0000`, i.e. a placeholder/obfuscation convention rather than a cipher. No
KDF or public-key unit exists in the module list (`fCRC` = CRC, not crypto; OpenSSL is
present only as Indy's TLS provider).

**[INF]** Anyone who can read the INI (any local user, in `C:\Program Files (x86)\…`
which is world-readable) can recover the SMTP password and the web password. The
configuration password is likewise a UI lock only.

## 9.5 Component- and supply-chain risks — [OBS]

1. **About a dozen third-party executables are shipped with `.dll` extensions and
   without their original names** (HP/Microsemi/LSI/Marvell/Adaptec/Promise/Ciprico
   CLIs). This normalises "a `.dll` in the program folder is code I trust", makes
   allow-listing by name impossible, and blinds users to what is actually executed.
2. **A kernel-mode driver is shipped as `detrd64.dll`** (EldoS RawDisk 3.2.37, signed,
   `ntoskrnl`-only imports). If registered, it grants unrestricted raw sector write and
   file-mapping-to-disk access. Presence of a `.dll`-named driver is exactly the pattern
   EDR allow-lists fail to model.
3. **UPX packing on the helpers** — `HDSAction.exe`, `HDSCtrl.exe`,
   `HDSentinelTray.exe`, `Storagetest.dll`, `detect.dll`, `det*.dll`, `libxml2.dll`,
   `prdecode.dll`, `storelibir*.dll`, `mv_api.dll`, `bc_vbdll.dll`,
   `fnp_act_installer.dll`, `harddisksentinelupdate.exe` (E-08). Packing provides no
   confidentiality benefit here (UPX is trivially undone) but does break signature-based
   scanning and static allow-listing.
4. **An encrypted detection database** (`detect.dat`, `.dlz` payloads) is decrypted by a
   packed DLL — unattributable content shipped inside a signed product.
5. **Macrovision/FlexNet activation installer** (`fnp_act_installer.dll`) can install a
   licensing *service* on demand — an unadvertised service with SYSTEM rights.
6. All binaries are Authenticode-signed (COMODO → "Janos Mathe"), which is a genuine
   positive: the main EXE and every helper carry the same vendor chain, so tampering is
   detectable — provided the signature is actually checked.

## 9.6 Deliberate system modifications — [OBS]

* creates/removes a scheduled task named **`_Ransom`** (§7.4) and logs it to
  `winsched.txt`;
* queries and (per the `Load_Ransom` path) adds itself to **Windows Defender Controlled
  Folder Access → AllowedApplications**, i.e. it asks to be exempted from anti-ransomware
  write protection;
* adds Explorer drive icons (`Explorer\DriveIcons\…`) when `DriveIconModify=Yes`;
* writes a `Run` value for auto-start (`Load with Windows`);
* can **set the system clock** (`SetLocalTime` — "atomic clock" via SNTP);
* can create a Windows **service** (`CreateServiceA`) and start/stop it;
* can **execute an arbitrary program** on an alert (`ExecuteApp`,
  `ExecuteAppName`, `ExecuteAppHidden`) — as System when running in service mode;
* can **shut down or "panic"** (suspend) the machine (`ExitWindowsEx`,
  `SuspendThread`);
* writes to the Windows **event log** through `hdsevtmsg.dll`.

None of these is malicious in context, but together they are the exact capability set a
persistence-and-tamper component would want. Any assessment of this software should
treat `HDSentinel.exe` running as LocalSystem as equivalent to the storage stack itself.

## 9.7 What was *not* found

**[OBS]** No packed/obfuscated main executable, no anti-debug API
(`IsDebuggerPresent` is not in the import set), no code-execution-from-heap patterns,
no hard-coded credentials visible in strings, no keylogger/hook beyond
`SetWindowsHookExA` (used by the tray/hotkey features), no covert exfiltration endpoint
beyond the vendor URLs in §6.3, no evidence of a rootkit in the HDS binaries. The only
kernel driver present is the third-party signed EldoS one.

**[UNK]** Whether the update package is signature-checked, whether the HTTP/control
servers implement any authentication beyond the single password, and whether the vendor
CLIs are invoked with fixed arguments or attacker-influenced ones.
