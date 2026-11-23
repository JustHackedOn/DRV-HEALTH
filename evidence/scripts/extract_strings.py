#!/usr/bin/env python3
"""Extract ASCII + UTF-16LE strings with offsets; also dump raw .idata hint/name table."""
import sys, re, collections

path = sys.argv[1]
out_prefix = sys.argv[2]
data = open(path, "rb").read()

def ascii_strings(buf, minlen=4):
    res = []
    cur = bytearray(); start = 0
    for i, b in enumerate(buf):
        if 32 <= b < 127 or b in (9,):
            if not cur:
                start = i
            cur.append(b)
        else:
            if len(cur) >= minlen:
                res.append((start, cur.decode("latin-1")))
            cur = bytearray()
    if len(cur) >= minlen:
        res.append((start, cur.decode("latin-1")))
    return res

def utf16_strings(buf, minlen=4):
    res = []
    i = 0; n = len(buf)
    cur = []; start = 0
    while i + 1 < n:
        lo, hi = buf[i], buf[i+1]
        if hi == 0 and (32 <= lo < 127):
            if not cur:
                start = i
            cur.append(chr(lo))
            i += 2
        else:
            if len(cur) >= minlen:
                res.append((start, "".join(cur)))
            cur = []
            i += 1
    if len(cur) >= minlen:
        res.append((start, "".join(cur)))
    return res

a = ascii_strings(data, 4)
u = utf16_strings(data, 4)
with open(out_prefix + "_ascii.txt", "w", encoding="utf-8") as f:
    for off, s in a:
        f.write(f"0x{off:07x}\t{s}\n")
with open(out_prefix + "_utf16.txt", "w", encoding="utf-8") as f:
    for off, s in u:
        f.write(f"0x{off:07x}\t{s}\n")
print(f"ascii strings: {len(a)}  utf16 strings: {len(u)}")

# classify interesting ascii strings
pats = {
    "url": re.compile(r"https?://\S+", re.I),
    "registry": re.compile(r"(HKEY_|SOFTWARE\\\\|CurrentControlSet|SYSTEM\\\\)", re.I),
    "ioctl_device": re.compile(r"(\\\\.\\|\\\\Device\\|PhysicalDrive|Scsi|SCSI|SMART|IOCTL|DeviceIoControl)", re.I),
    "email_smtp": re.compile(r"(smtp|SMTP|MAIL FROM|RCPT TO|EHLO|HELO)", re.I),
    "http_api": re.compile(r"(GET |POST |HTTP/1|User-Agent|Content-Type)", re.I),
    "file_paths": re.compile(r"([A-Za-z]:\\|%[A-Za-z]+%|\.(exe|dll|sys|dat|ini|log|xml|txt|key|hdd|hdi|sta|chm|lng)\b)", re.I),
}
for name, rx in pats.items():
    hits = [(off, s) for off, s in a if rx.search(s)]
    with open(f"{out_prefix}_class_{name}.txt", "w", encoding="utf-8") as f:
        for off, s in hits:
            f.write(f"0x{off:07x}\t{s}\n")
    print(f"{name}: {len(hits)}")

# raw idata printable names
import pefile
pe = pefile.PE(path, fast_load=True)
for s in pe.sections:
    nm = s.Name.rstrip(b"\x00").decode("latin-1")
    if nm in (".idata", "DATA", "CODE"):
        blob = s.get_data()
        ss = ascii_strings(blob, 4)
        with open(f"{out_prefix}_sec_{nm.strip('.')}.txt", "w", encoding="utf-8") as f:
            f.write(f"# section {nm} raw 0x{s.PointerToRawData:x} vaddr 0x{s.VirtualAddress:x}\n")
            for off, t in ss:
                f.write(f"0x{s.PointerToRawData + off:07x}\t{t}\n")
        print(f"section {nm}: {len(ss)} strings")
