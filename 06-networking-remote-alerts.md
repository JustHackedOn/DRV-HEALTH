# 6 — Networking, alerting and remote monitoring

## 6.1 The stack — [OBS]

The main form (`TForm3`/`TForm1`) *instantiates the servers as components*: the DFM
streams contain

```
TIdHTTPServer  TIdTCPServer  TIdSMTP  TIdSNTP  TIdAntiFreeze
TIdSASLLogin   TIdUserPassProvider  TIdSSLIOHandlerSocketOpenSSL
```

and the unit list (§2.2) links the entire Indy family: `IdStackWindows, IdWinsock2,
IdWship6` (dual-stack), `IdSSLOpenSSL, IdServerIOHandlerStack, IdCmdTCPServer,
IdHTTPServer, IdCustomHTTPServer, IdCoderMIME, IdCoder3to4, IdCoderUUE,
IdCoderXXE/BinHex4/QuotedPrintable, IdMessage/IdMessageParts/IdAttachment,
IdSMTP/IdSMTPBase, IdReplySMTP, IdSASL*, IdSocks, IdIPAddress, IdCookie,
IdAuthentication, IdHeaderCoder* (incl. UTF and ISO-2022-JP), IdCharsets`.

**[INF]** Practical meaning: the program contains a **full HTTP server with cookie and
authentication support, MIME/attachment e-mail, SOCKS proxying, IPv6, and OpenSSL via
the shipped `libeay32.dll`/`ssleay32.dll`**. It is a network service, not a desktop
toy. `IdCmdTCPServer` (command-based TCP server) is what backs the remote-control port.

Static DLLs `wininet(13)`, `wsock32(5)`, `icmp(3)`, `netapi32(1)` add: HTTP client
(`HttpOpenRequestA/HttpSendRequestA/InternetReadFile`), Winsock helper
(`gethostbyname/gethostname/inet_ntoa`), **ICMP echo** (`IcmpSendEcho` — used to probe
LAN hosts for NAS discovery) and **NetBIOS** name resolution (`Netbios`, unit `Nb30`).

## 6.2 Listening ports — [OBS]

From `HDSentinel.ini` `[Remote]`:

```ini
Web=0            WebPassword=0        WebPort=61220
Ctrl=0           CtrlPort=61230
ConnectToServer=0   Server=
```

* **61220/tcp** — the built-in status web server (`TIdHTTPServer`). Serves the HTML
  status pages; `WebPassword` enables HTTP auth (an `IdAuthentication` realm).
* **61230/tcp** — the control server (`TIdTCPServer`/`IdCmdTCPServer`), used by
  `HDSCtrl.exe` / remote management to query and command the agent.
* Both are **disabled by default** (`Web=0`, `Ctrl=0`), and `log.txt` confirms the
  shipped state: `CLOSING 5.30.8 PRO HTTP:0, TCP:0` (E-11).

**[INF]** Because `TIdHTTPServer` is embedded in the GUI process and the GUI runs
elevated (raw-disk access), enabling the web UI exposes an admin-level HTTP surface.
The INI's single `WebPassword` key and the `TIdUserPassProvider`/`TIdSASLLogin`
components suggest one fixed credential pair rather than per-user accounts.

## 6.3 Outbound traffic — [OBS]

| purpose | evidence |
|---|---|
| public IP discovery | `http://www.hdsentinel.com/ip.php`, `http://www.harddisksentinel.com/ip.php` |
| redirector / affiliate | `http://www.hdsentinel.com/redir.php?url=…`, `…?url=` |
| purchase page | `https://secure.shareit.com/shareit/cart.html?PRODUCT[300330156]=1` (+ coupon/affiliate variant with `affiliateid=`) |
| registration | `http://www.hdsentinel.hu/register_hard_disk_sentinel`, `contact.php` |
| update channel | `harddisksentinelupdate.exe` (own EXE, WinINet, signed) |
| vendor support links | dozens of manufacturer URLs (Seagate/WD/HGST/Toshiba/Samsung/Fujitsu/Iomega/ExcelStor) used for warranty links |
| regional reseller | `https://ging.co.jp/…` (Japanese distributor) |
| docs | `hdsentinel.com/driverzone.php`, `/faq.php#trim`, `/hard_disk_case_*.php`, `/how_to_monitor_network_attached_storage_nas_status.php` |

**[INF]** The affiliate/`shareit` cart links live in the *evaluation* path (the
`TFormEvaluationNotice` "Attention: your data may not be fully protected" screen has
`LabelDiscount`, `LabelURL`, `LabelWait`), i.e. the trial UI doubles as the sales funnel.

## 6.4 E-mail alerting — [OBS]

`HDSentinel.ini [Email]` is the full schema: `SenderName, Sender, Recipient, CC, BCC,
Server, Port, User, Password, UseSSL, UseTLS, Alertsend, Overtempsend,
Criticalvaluesend, LowSpace, LowCond, CondThreshold, Daily, DailyTime, YelCond, YelTemp,
NETSEND, NETSENDTo, Display, EventLog, ExecuteApp, ExecuteAppName, ExecuteAppHidden,
DialBeforeSend, CloseAfterSend, DisplayCustom, CustomFile, ReportType, DisableBubble,
ReportDetail`.

Component-level: `TIdSMTP` + `TIdSASLLogin` + `TIdSSLIOHandlerSocketOpenSSL`
⇒ EHLO/AUTH LOGIN/PLAIN over SSL or STARTTLS. The binary contains convenience defaults
`smtp.gmail.com:465` and `smtp.gmail.com`, plus the SMTP verbs
`EHLO `, `HELO `, `MAIL FROM: <`, `RCPT TO:<`. Attachments are supported
(`IdAttachment/IdMessageParts`), and `mapimail` allows handing the message to the
local MAPI client instead.

**[INF]** "DialBeforeSend" + `InternetAutodial/InternetAutodialHangup` (wininet) means
the product predates always-on connectivity: it can dial a RAS connection before
sending.

## 6.5 Other alert sinks — [OBS]

* **Sound** — MCI (`mciSendCommandA`) playing `HDnotify.wav` or `HDsirena.mp3`; a
  PC-speaker fallback (`Beep`) is exposed as `PCSpeaker=No`.
* **NET SEND** — legacy messenger popup (`NETSEND=No`, `NETSENDTo`).
* **Windows event log** — `RegisterEventSourceA/ReportEventA` with
  `hdsevtmsg.dll` message table; `MonitorWindowsEventLog=No` enables *reading*
  `OpenEventLogA/ReadEventLogA` (disk errors from the system log feed the "log entries").
* **Execute program** — `CreateProcessA` with `ExecuteAppName`/`ExecuteAppHidden`
  (arbitrary command execution as an alert action — see §9).
* **Balloon / custom window** — `Display`, `DisplayCustom`, `CustomFile`
  (`HDSentinel_message.txt`), `DisableBubble`; `TFormAlarmDisplay`.
* **Shutdown / panic** — `[Shutdown]` and `[Panic]` sections plus `ExitWindowsEx`;
  "panic" additionally pauses the machine by suspending threads
  (`SuspendThread/ResumeThread` + `UnitProjectThread`).
* **XML / WMI output** — `EnableXML=Yes` writes `HDSentinel.xml`; `EnableWMI` exposes
  a WMI provider (`WMIProvider`, `WbemScripting_TLB`) so monitoring systems can poll
  disk status.

## 6.6 DDNS and remote-access helpers — [OBS]

`[DDNS]` implements three providers with independent credentials:

```ini
DynDNS=0  DynDNSUser=  DynDNSPassE=0000  DynDNSHost=
NoIP=0    NoIPUser=    NoIPPassE=0000    NoIPHost=
Custom=0  CustomURL=
```

**[INF]** The DDNS updater exists so that a machine behind a dynamic IP can be reached
through the web/control ports — i.e. the remote-monitoring feature is designed for
internet exposure, not just LAN use. Passwords are stored with the same trivial
obfuscation as elsewhere (`0000` = empty; §9.4).

## 6.7 Local IPC — [OBS]

`UnitPipesD` plus `CreateNamedPipeA/ConnectNamedPipeA/WaitNamedPipeA/CallNamedPipeA`
and `CreateMutexA/CreateEventA` implement the local channel between the GUI, the tray
applet, `HDSCtrl.exe` and `HDSAction.exe`. The "Hard Disk Sentinel Is Already Running."
string is the single-instance mutex guard.
