# 1 — Identity, provenance and PE anatomy

## 1.1 Identity

| item | value | src |
|---|---|---|
| FileDescription | `Hard Disk Sentinel` | E-01 |
| CompanyName / Copyright | `H.D.S. Hungary` | E-01 |
| FileVersion | `5.30.0.0` | E-01 |
| InternalName / OriginalFilename | `HDSentinel` / `HDSentinel.exe` | E-01 |
| runtime version string | `5.30.8`, edition marker `PRO` | `hdsversion.txt`, `log.txt` (E-11) |
| subsystem | 2 = Windows GUI (no console) | E-01 |
| OS / subsystem version | 4.0 / 4.0 | E-01 |
| checksum | `0x0054d057`, matches the computed value | E-01 |

**[OBS]** The version resource (5.30.0.0) and the runtime version (5.30.8) differ because
the resource is only bumped per major build; the real build number lives in
`hdsversion.txt` and is echoed in every log line (`STARTING 5.30.8`).

## 1.2 Section layout

| section | RVA | virtual size | raw size | flags | entropy |
|---|---|---|---|---|---|
| `CODE` | `0x00001000` | 4 033 500 | 4 033 536 | code, exec, read | 6.47 |
| `DATA` | `0x003da000` | 51 892 | 52 224 | init data, rw | 5.06 |
| `BSS` | `0x003e7000` | 12 059 117 | 0 | rw | 0.00 |
| `.idata` | `0x00f68000` | 16 332 | 16 384 | init data, rw | 5.07 |
| `.tls` | `0x00f6c000` | 16 | 0 | rw | — |
| `.rdata` | `0x00f6d000` | 24 | 512 | shared, read | 0.26 |
| `.reloc` | `0x00f6e000` | 218 004 | 218 112 | shared, read | 6.77 |
| `.rsrc` | `0x00fa4000` | 1 201 152 | 1 201 152 | shared, read | 5.98 |

Notes **[OBS]**:

* The 11.5 MB `BSS` is not code — it is the process's zero-initialised store: SMART
  history rings, temperature history, log buffers and the drive database. A 12 MB
  static reservation is what enables the always-on monitoring model (E-01).
* `CODE` entropy 6.47 is normal compiler output — **the main EXE is not packed or
  encrypted** (contrast §5.1 and E-08: `HDSCtrl.exe`, `HDSAction.exe`,
  `HDSentinelTray.exe`, `detect.dll` and about a dozen helpers *are* UPX-packed).
* All four segment names (`CODE/DATA/BSS`) plus the `.tls/.rdata/.reloc` ordering are the
  Borland linker signature.
* `SizeOfImage = 0x10ca000`; the last section ends at `0x10c9000`, so there is no
  overlay — the 12 880 trailing bytes are the Authenticode blob (see §1.4).

## 1.3 Why the timestamp says 1992

`TimeDateStamp = 0x2A425E19` → 1992-06-19 22:22:17 UTC. **[OBS]** That value is the
well-known Delphi/C++Builder placeholder stamp; it is present on *every* Borland-built
module in this folder (`HDSentinel.exe`, `HDSAction.exe`, `HDSCtrl.exe`,
`HDSentinelTray.exe`, `harddisksentinelupdate.exe`, `detect.dll`, `hdsevtmsg.dll`,
`unins000.exe`). It carries no build-date information. The genuine build date must be
taken from the Authenticode timestamp.

## 1.4 Code signature and trust chain

**[OBS]** `IMAGE_DIRECTORY_ENTRY_SECURITY` = 12 880 bytes at file offset `0x544600`,
i.e. exactly the tail of the file. The PKCS#7 blob (E-09) contains:

| role | subject |
|---|---|
| end entity (signing cert) | `C=HU, postalCode=8142, ST=Fejer, L=Urhida, street=34 Dozsa Gy. str., O=Janos Mathe, CN=Janos Mathe` |
| issuing CA | `C=GB, …, O=COMODO CA Limited, CN=COMODO Code Signing CA 2` |
| root | `UTN-USERFirst-Object` ← `AddTrust External CA Root` |
| timestamp authority | `COMODO SHA-1 Time Stamping Signer` (and a SHA-256 TSA cert is embedded) |

RFC-3161 signing time: **2019-02-19 10:51:36Z**, which matches the file mtime of the
whole 5.30.8 build set (`Feb 19 2019`). The certificate validity window observed in the
blob is 2014-09-12 → 2019-09-12, so the signature was produced inside the certificate's
lifetime and timestamped — it remains verifiable after expiry.

Signing is per-file: every PE in the folder carries its own Authenticode blob (E-07),
including the third-party RAID libraries under their own vendors' certificates.

## 1.5 Loader-visible directories

| directory | state | meaning |
|---|---|---|
| import | 18 modules / 702 named imports | see §2.4 |
| delay import | **absent** | all late binding is done by hand (`GetProcAddress`) |
| export | **absent** | the EXE exports nothing; the plugin ABI is out-of-process |
| TLS | present, template 16 B, **`AddressOfCallBacks = 0x136d010`** | that address is *outside* `SizeOfImage`, so no TLS callback can run; the entry is vestigial |
| load config | **absent** | no CFG table, no SEH table |
| bound imports | absent | |
| debug | **absent** | no PDB path, no repro entry |
| resource | 11 types, 23 forms | §3 |
| relocations | present (218 KB) | image can be rebased, but `DYNAMIC_BASE` is off (§9) |

## 1.6 Provenance summary

**[INF]** A single-vendor, single-developer product: signed by the company owner's
personal certificate, built with an old Borland toolchain (linker 2.25 = Delphi
7 / C++Builder-era RTL), last rebuilt February 2019, versioned 5.30.x, and shipped with
a large fleet of *other vendors'* signed utilities. The presence of a
`Software\HD Sentinel` registry root, an `HDSentinel.key` licence file and an
`HDSentinel.ini` next to the EXE shows a portable-friendly, file-based configuration
model rather than an MSI-managed one (although `unins000.*` is an Inno-Setup-style
uninstaller stub, itself Delphi-built).
