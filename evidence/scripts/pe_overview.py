#!/usr/bin/env python3
"""Deep static PE overview for HDSentinel.exe (no execution)."""
import sys, math, hashlib, json, collections
import pefile

path = sys.argv[1] if len(sys.argv) > 1 else "HDSentinel.exe"
data = open(path, "rb").read()
pe = pefile.PE(path, fast_load=False)

def entropy(b):
    if not b:
        return 0.0
    c = collections.Counter(b)
    n = len(b)
    return -sum((v/n) * math.log2(v/n) for v in c.values())

out = []
w = out.append
w("=" * 78)
w("FILE / HASHES")
w("=" * 78)
w(f"path            : {path}")
w(f"size            : {len(data)} bytes")
w(f"md5             : {hashlib.md5(data).hexdigest()}")
w(f"sha1            : {hashlib.sha1(data).hexdigest()}")
w(f"sha256          : {hashlib.sha256(data).hexdigest()}")

w("")
w("=" * 78)
w("COFF / OPTIONAL HEADER")
w("=" * 78)
m = pe.FILE_HEADER.Machine
machines = {0x14c: "i386", 0x8664: "AMD64", 0x1c0: "ARM", 0xaa64: "ARM64"}
w(f"machine         : 0x{m:x} ({machines.get(m, '?')})")
w(f"numberOfSections: {pe.FILE_HEADER.NumberOfSections}")
ts = pe.FILE_HEADER.TimeDateStamp
import datetime
try:
    w(f"TimeDateStamp   : 0x{ts:08x} = {datetime.datetime.utcfromtimestamp(ts)} UTC")
except Exception:
    w(f"TimeDateStamp   : 0x{ts:08x}")
w(f"characteristics : 0x{pe.FILE_HEADER.Characteristics:04x}")
for k, v in (("RELOCS_STRIPPED", 0x1), ("EXECUTABLE_IMAGE", 0x2), ("LINE_NUMS_STRIPPED", 0x4),
             ("LOCAL_SYMS_STRIPPED", 0x8), ("AGGRESSIVE_WS_TRIM", 0x10), ("LARGE_ADDRESS_AWARE", 0x20),
             ("32BIT_MACHINE", 0x100), ("DEBUG_STRIPPED", 0x200), ("REMOVABLE_RUN_FROM_SWAP", 0x400),
             ("NET_RUN_FROM_SWAP", 0x800), ("SYSTEM", 0x1000), ("DLL", 0x2000), ("UP_SYSTEM_ONLY", 0x4000)):
    if pe.FILE_HEADER.Characteristics & v:
        w(f"   flag         : {k}")

oh = pe.OPTIONAL_HEADER
w(f"Magic           : 0x{oh.Magic:x} ({'PE32' if oh.Magic == 0x10b else 'PE32+'})")
w(f"linker version : {oh.MajorLinkerVersion}.{oh.MinorLinkerVersion}")
w(f"AddressOfEntryPoint : 0x{oh.AddressOfEntryPoint:08x}  (RVA)")
w(f"ImageBase       : 0x{oh.ImageBase:x}")
w(f"SectionAlignment: 0x{oh.SectionAlignment:x}  FileAlignment: 0x{oh.FileAlignment:x}")
w(f"SizeOfImage     : 0x{oh.SizeOfImage:x}  SizeOfHeaders: 0x{oh.SizeOfHeaders:x}")
w(f"CheckSum        : 0x{oh.CheckSum:08x} (computed 0x{pe.generate_checksum():08x})")
w(f"Subsystem       : {oh.Subsystem} ({pefile.SUBSYSTEM_TYPE.get(oh.Subsystem, '?')})")
w(f"OS version      : {oh.MajorOperatingSystemVersion}.{oh.MinorOperatingSystemVersion}")
w(f"Subsystem ver   : {oh.MajorSubsystemVersion}.{oh.MinorSubsystemVersion}")
w(f"DllCharacteristics: 0x{oh.DllCharacteristics:04x}")
for k, v in (("HIGH_ENTROPY_VA", 0x20), ("DYNAMIC_BASE", 0x40), ("FORCE_INTEGRITY", 0x80),
             ("NX_COMPAT", 0x100), ("NO_ISOLATION", 0x200), ("NO_SEH", 0x400),
             ("NO_BIND", 0x800), ("APPCONTAINER", 0x1000), ("WDM_DRIVER", 0x2000),
             ("GUARD_CF", 0x4000), ("TERMINAL_SERVER_AWARE", 0x8000)):
    if oh.DllCharacteristics & v:
        w(f"   dllchar      : {k}")
w(f"Stack reserve   : 0x{oh.SizeOfStackReserve:x}  commit 0x{oh.SizeOfStackCommit:x}")
w(f"Heap reserve    : 0x{oh.SizeOfHeapReserve:x}  commit 0x{oh.SizeOfHeapCommit:x}")
w(f"LoaderFlags     : 0x{oh.LoaderFlags:x}")
w(f"NumberOfRvaAndSizes: {oh.NumberOfRvaAndSizes}")

w("")
w("=" * 78)
w("SECTIONS")
w("=" * 78)
w(f"{'name':<10}{'vaddr':>10}{'vsize':>12}{'rawptr':>10}{'rawsize':>10}{'chars':>12}{'entropy':>9}  md5")
for s in pe.sections:
    nm = s.Name.rstrip(b"\x00").decode("latin-1")
    raw = s.get_data()
    w(f"{nm:<10}0x{s.VirtualAddress:08x}{s.Misc_VirtualSize:>12}0x{s.PointerToRawData:08x}{s.SizeOfRawData:>10}0x{s.Characteristics:08x}{entropy(raw):>9.3f}  {hashlib.md5(raw).hexdigest()[:16]}")
    flags = []
    for k, v in (("CODE", 0x20), ("INIT_DATA", 0x40), ("UNINIT_DATA", 0x80),
                 ("MEM_DISCARDABLE", 0x02000000), ("MEM_NOT_CACHED", 0x04000000),
                 ("MEM_NOT_PAGED", 0x08000000), ("MEM_SHARED", 0x10000000),
                 ("MEM_EXECUTE", 0x20000000), ("MEM_READ", 0x40000000), ("MEM_WRITE", 0x80000000)):
        if s.Characteristics & v:
            flags.append(k)
    w(f"           flags: {','.join(flags)}")

# overlay
last = max((s.PointerToRawData + s.SizeOfRawData) for s in pe.sections)
overlay = data[last:]
w("")
w(f"overlay (after last section): {len(overlay)} bytes at file offset 0x{last:x}")

# Rich header
w("")
w("=" * 78)
w("IMPORTS")
w("=" * 78)
total_imp = 0
imps = {}
if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
    for e in pe.DIRECTORY_ENTRY_IMPORT:
        dll = e.dll.decode("latin-1", "replace")
        names = []
        for imp in e.imports:
            nm = imp.name.decode("latin-1", "replace") if imp.name else f"ord_{imp.ordinal}"
            names.append((nm, imp.address))
        imps[dll] = sorted(names, key=lambda x: x[0].lower())
        total_imp += len(names)
    w(f"total imported DLLs: {len(imps)}  total imported functions: {total_imp}")
    for dll in sorted(imps, key=lambda d: d.lower()):
        w("")
        w(f"  [{dll}]  ({len(imps[dll])} functions)")
        line = "    "
        for nm, _ in imps[dll]:
            if len(line) + len(nm) > 110:
                w(line)
                line = "    "
            line += nm + " "
        if line.strip():
            w(line)

w("")
w("=" * 78)
w("DELAY IMPORTS")
w("=" * 78)
if hasattr(pe, "DIRECTORY_ENTRY_DELAY_IMPORT"):
    for e in pe.DIRECTORY_ENTRY_DELAY_IMPORT:
        nm = e.dll.decode("latin-1", "replace") if isinstance(e.dll, bytes) else str(e.dll)
        names = []
        for imp in e.imports:
            names.append(imp.name.decode("latin-1", "replace") if imp.name else f"ord_{imp.ordinal}")
        w(f"  [{nm}] ({len(names)}): {' '.join(sorted(names))}")
else:
    w("  (none)")

w("")
w("=" * 78)
w("EXPORTS")
w("=" * 78)
if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
    ex = pe.DIRECTORY_ENTRY_EXPORT
    w(f"  module name: {ex.name.decode() if ex.name else '(none)'}")
    w(f"  ordinal base: {ex.struct.Base}")
    if ex.symbols:
        for s in ex.symbols:
            nm = s.name.decode("latin-1", "replace") if s.name else "(no name)"
            w(f"  {s.ordinal:>5}  0x{s.address:08x}  {nm}")
    else:
        w("  (no exported symbols)")
else:
    w("  (no export directory)")

w("")
w("=" * 78)
w("RESOURCES")
w("=" * 78)
RES = {1:"CURSOR",2:"BITMAP",3:"ICON",4:"MENU",5:"DIALOG",6:"STRING",7:"FONTDIR",8:"FONT",
       9:"ACCELERATOR",10:"RCDATA",11:"MESSAGETABLE",12:"GROUP_CURSOR",14:"GROUP_ICON",
       16:"VERSION",17:"DLGINCLUDE",19:"PLUGPLAY",20:"VXD",21:"ANICURSOR",22:"ANIICON",
       23:"HTML",24:"MANIFEST"}
def walk(entries, depth=1):
    for e in entries:
        if hasattr(e, "directory"):
            w("  " * depth + f"[{e.name if e.name else e.id}]")
            walk(e.directory.entries, depth + 1)
        else:
            d = e.data.struct
            w("  " * depth + f"type={e.id} lang=0x{e.data.lang:x} size={d.Size} RVA=0x{d.OffsetToData:x}")
if hasattr(pe, "DIRECTORY_ENTRY_RESOURCE"):
    top = pe.DIRECTORY_ENTRY_RESOURCE.entries
    counts = collections.Counter()
    for e in top:
        counts[RES.get(e.id, e.id)] += 1
    w(f"  resource types: {dict(counts)}")
    w("")
    walk(top)

# version info
w("")
w("=" * 78)
w("VERSION INFO")
w("=" * 78)
try:
    for fi in pe.FileInfo:
        for entry in fi:
            if entry.Key == b"StringFileInfo":
                for st in entry.StringTable:
                    for k, v in st.entries.items():
                        w(f"  {k.decode(errors='replace'):<24}: {v.decode(errors='replace')}")
            elif entry.Key == b"VarFileInfo":
                for var in entry.Var:
                    w(f"  VarFileInfo {var.Key}: {var.entry}")
except Exception as e:
    w(f"  (none / error {e})")

# manifest
w("")
w("=" * 78)
w("MANIFEST / HTML RESOURCES")
w("=" * 78)
def dump_manifest(entries):
    for e in entries:
        if hasattr(e, "directory"):
            dump_manifest(e.directory.entries)
        else:
            if e.id in (24, 23):
                d = e.data.struct
                blob = pe.get_data(d.OffsetToData, d.Size)
                w(f"--- resource type {e.id} size {d.Size} ---")
                w(blob.decode("utf-8", "replace")[:4000])
if hasattr(pe, "DIRECTORY_ENTRY_RESOURCE"):
    dump_manifest(pe.DIRECTORY_ENTRY_RESOURCE.entries)

w("")
w("=" * 78)
w("DEBUG DIRECTORY")
w("=" * 78)
if hasattr(pe, "DIRECTORY_ENTRY_DEBUG"):
    for d in pe.DIRECTORY_ENTRY_DEBUG:
        w(f"  type={d.struct.Type} size={d.struct.SizeOfData} addr=0x{d.struct.AddressOfRawData:x} ptr=0x{d.struct.PointerToRawData:x} ts=0x{d.struct.TimeDateStamp:08x} ver={d.struct.MajorVersion}.{d.struct.MinorVersion}")
else:
    w("  (none)")

w("")
w("=" * 78)
w("TLS / LOAD CONFIG / BOUND IMPORTS / SECURITY")
w("=" * 78)
if hasattr(pe, "DIRECTORY_ENTRY_TLS"):
    t = pe.DIRECTORY_ENTRY_TLS.struct
    w(f"  TLS: StartAddressOfRawData=0x{t.StartAddressOfRawData:x} EndAddressOfRawData=0x{t.EndAddressOfRawData:x} AddressOfIndex=0x{t.AddressOfIndex:x} AddressOfCallBacks=0x{t.AddressOfCallBacks:x} SizeOfZeroFill={t.SizeOfZeroFill}")
else:
    w("  TLS: (none)")
if hasattr(pe, "DIRECTORY_ENTRY_LOAD_CONFIG"):
    w("  LOAD_CONFIG: present")
else:
    w("  LOAD_CONFIG: (none)")
if hasattr(pe, "DIRECTORY_ENTRY_BOUND_IMPORT"):
    for b in pe.DIRECTORY_ENTRY_BOUND_IMPORT:
        w(f"  bound: {b.name.decode()}")
else:
    w("  BOUND_IMPORTS: (none)")
dd = pe.OPTIONAL_HEADER.DATA_DIRECTORY
sec = dd[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_SECURITY"]]
w(f"  Authenticode: {'present' if sec.Size else 'ABSENT'} (size={sec.Size}, offset=0x{sec.VirtualAddress:x})")
w(f"  IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR: size={dd[pefile.DIRECTORY_ENTRY['IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR']].Size}")

w("")
w("=" * 78)
w("RICH HEADER")
w("=" * 78)
try:
    rich = pe.parse_rich_header()
    if rich:
        vals = rich.get("values", [])
        w(f"  checksum/key: 0x{rich.get('checksum', 0):08x}")
        for i in range(0, len(vals), 2):
            w(f"  prodid 0x{vals[i]:04x}  build {vals[i+1]}")
        # decode product ids
        RICH_PRODUCTS = {
            0x0001: "Import0", 0x0002: "Linker510", 0x0003: "Cvtomf510", 0x0004: "Linker600",
            0x0005: "Cvtomf600", 0x0006: "Cvtres500", 0x0007: "Utc11_Basic", 0x0008: "Utc11_C",
            0x0009: "Utc12_Basic", 0x000a: "Utc12_C", 0x000b: "Utc12_CPP", 0x000c: "AliasObj60",
            0x000d: "VisualBasic60", 0x000e: "Masm613", 0x000f: "Masm710",
            0x0010: "Linker511", 0x0011: "Cvtomf511", 0x0012: "Masm614", 0x0013: "Linker512",
            0x0014: "Cvtomf512", 0x0015: "Utc12_C_Std", 0x0016: "Utc12_CPP_Std",
            0x0017: "Utc12_C_Book", 0x0018: "Utc12_CPP_Book", 0x0019: "Implib700",
            0x001c: "Cvtomf700", 0x001d: "Utc13_Basic", 0x001e: "Utc13_C",
            0x001f: "Utc13_CPP", 0x0020: "Linker610", 0x0021: "Cvtomf610", 0x0022: "Linker601",
            0x0023: "Cvtomf601", 0x0024: "Utc12_1_Basic", 0x0025: "Utc12_1_C",
            0x0026: "Utc12_1_CPP", 0x0027: "Linker620", 0x0028: "Cvtomf620",
            0x002b: "Linker621", 0x002c: "Utc13_LTCG_C", 0x002d: "Utc13_LTCG_CPP",
            0x002e: "Masm701", 0x002f: "Utc12_2_Basic", 0x0030: "Utc12_2_C",
            0x0031: "Utc12_2_CPP", 0x0032: "Utc12_2_C_Std", 0x0033: "Utc12_2_CPP_Std",
            0x0034: "Utc12_2_C_Book", 0x0035: "Utc12_2_CPP_Book", 0x0037: "Utc13_C_Std",
            0x0038: "Utc13_CPP_Std", 0x0039: "Utc13_C_Book", 0x003a: "Utc13_CPP_Book",
            0x003c: "Linker622", 0x003d: "Cvtomf622", 0x003e: "Linker700",
            0x0042: "Masm800", 0x0043: "Utc13_2_Basic", 0x0044: "Utc13_2_C",
            0x0045: "Utc13_2_CPP", 0x0046: "Utc13_2_C_Std", 0x0047: "Utc13_2_CPP_Std",
            0x0048: "Utc13_2_C_Book", 0x0049: "Utc13_2_CPP_Book", 0x004d: "Masm900",
            0x004e: "Utc14_CPP", 0x004f: "Utc14_C", 0x0050: "Masm900",
            0x0051: "Utc14_C_Std", 0x0052: "Utc14_CPP_Std", 0x0053: "Utc14_C_Book",
            0x0054: "Utc14_CPP_Book", 0x0055: "Masm1000", 0x0056: "Utc14_C_Std",
            0x0057: "Utc14_CPP_Std", 0x005d: "Utc15_CPP", 0x005e: "Utc15_C",
            0x005f: "Masm1010", 0x0060: "Utc15_C_Std", 0x0061: "Utc15_CPP_Std",
            0x0062: "Linker1000", 0x0063: "Masm1000", 0x0064: "Utc1500_C",
            0x0065: "Utc1500_CPP", 0x0066: "Utc1500_C_Std", 0x0067: "Utc1500_CPP_Std",
            0x0068: "Utc1500_C_Book", 0x0069: "Utc1500_CPP_Book", 0x006b: "Masm1010",
            0x006c: "Linker1010", 0x0078: "Utc1600_C", 0x0079: "Utc1600_CPP",
            0x007a: "Utc1600_C_Std", 0x007b: "Utc1600_CPP_Std",
            0x007c: "Utc1600_C_Book", 0x007d: "Utc1600_CPP_Book", 0x007e: "Masm1400",
            0x0083: "Linker1400", 0x0084: "Linker1420", 0x0085: "Utc1700_C",
            0x0086: "Utc1700_CPP", 0x0087: "Utc1700_C_Std", 0x0088: "Utc1700_CPP_Std",
            0x0089: "Masm1410", 0x008a: "Utc1600_C_Std", 0x008b: "Utc1600_CPP_Std",
            0x008c: "Utc1500_C", 0x0092: "Prodex1500_CPP", 0x0093: "Prodex1500_CPP_Std",
        }
        w("  decoded:")
        for i in range(0, len(vals), 2):
            w(f"    0x{vals[i]:04x} -> {RICH_PRODUCTS.get(vals[i], 'unknown')}  (build {vals[i+1]})")
    else:
        w("  (no rich header - non-MSVC toolchain or stripped)")
except Exception as e:
    w(f"  (parse error: {e})")

w("")
w("=" * 78)
w("OBJECTS: entry point disassembly context (raw bytes)")
w("=" * 78)
try:
    ep_off = pe.get_offset_from_rva(oh.AddressOfEntryPoint)
    blob = data[ep_off:ep_off + 64]
    w(f"  file offset 0x{ep_off:x}: {blob.hex()}")
except Exception as e:
    w(f"  (error {e})")

print("\n".join(out))
