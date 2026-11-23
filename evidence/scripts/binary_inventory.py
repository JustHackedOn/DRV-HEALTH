#!/usr/bin/env python3
"""Compact inventory of every PE in the install folder: identity, exports, key imports."""
import glob, os, sys
import pefile

files = sorted(glob.glob("*.exe") + glob.glob("*.dll") + glob.glob("*.dlz") + glob.glob("*.ocx"))
out = []
for f in files:
    try:
        pe = pefile.PE(f, fast_load=True)
        pe.parse_data_directories(directories=[
            pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"],
            pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"],
            pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_RESOURCE"],
        ])
    except Exception as e:
        out.append(f"{f}: NOT A PE ({e})")
        continue
    machine = pe.FILE_HEADER.Machine
    arch = {0x14c: "x86", 0x8664: "x64", 0x1c0: "ARM"}.get(machine, hex(machine))
    kind = "DLL" if pe.FILE_HEADER.Characteristics & 0x2000 else "EXE"
    subsys = {1: "native", 2: "GUI", 3: "CUI"}.get(pe.OPTIONAL_HEADER.Subsystem, "?")
    ver = ""
    try:
        for fi in pe.FileInfo:
            for entry in fi:
                if entry.Key == b"StringFileInfo":
                    for st in entry.StringTable:
                        d = {k.decode(): v.decode(errors="replace") for k, v in st.entries.items()}
                        ver = f"{d.get('FileDescription','')} | {d.get('FileVersion','')} | {d.get('CompanyName','')}"
    except Exception:
        pass
    imps = 0
    dlls = []
    if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
        for e in pe.DIRECTORY_ENTRY_IMPORT:
            dlls.append(e.dll.decode().lower())
            imps += len(e.imports)
    exps = []
    if hasattr(pe, "DIRECTORY_ENTRY_EXPORT") and pe.DIRECTORY_ENTRY_EXPORT.symbols:
        exps = [s.name.decode() if s.name else f"ord{s.ordinal}" for s in pe.DIRECTORY_ENTRY_EXPORT.symbols]
    ts = pe.FILE_HEADER.TimeDateStamp
    sec = pe.OPTIONAL_HEADER.DATA_DIRECTORY[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_SECURITY"]]
    lines = [f"{f}  [{kind} {arch} {subsys}] {os.path.getsize(f)} bytes",
             f"   timestamp 0x{ts:08x}  linker {pe.OPTIONAL_HEADER.MajorLinkerVersion}.{pe.OPTIONAL_HEADER.MinorLinkerVersion}"
             f"  sections {pe.FILE_HEADER.NumberOfSections}  auth {'YES' if sec.Size else 'no'}"]
    if ver:
        lines.append(f"   version: {ver}")
    lines.append(f"   imports: {imps} functions from {len(dlls)} dlls: {', '.join(sorted(set(dlls)))}")
    if exps:
        lines.append(f"   exports ({len(exps)}): {', '.join(exps[:60])}{' ...' if len(exps) > 60 else ''}")
    out.append("\n".join(lines))
    pe.close()

txt = "\n\n".join(out)
open(sys.argv[1] if len(sys.argv) > 1 else "binary_inventory.txt", "w", encoding="utf-8").write(txt)
print(txt[:12000])
