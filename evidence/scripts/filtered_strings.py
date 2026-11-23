#!/usr/bin/env python3
"""Filtered string extraction for companion binaries (drops binary noise)."""
import re, sys

SAFE = set(" ._-:/\\()[]+&=,%'\"*<>")


def good(t):
    if len(t) < 6:
        return False
    ok = sum(c.isalnum() or c in SAFE for c in t)
    if ok / len(t) <= 0.85:
        return False
    return any(c.isalpha() for c in t)


for f in sys.argv[1:]:
    d = open(f, "rb").read()
    seen = []
    for m in re.finditer(rb"[ -~]{6,}", d):
        t = m.group().decode()
        if good(t):
            seen.append(t)
    print("=====", f, len(seen))
    print(" | ".join(x[:70] for x in seen[:120]))
    print()
