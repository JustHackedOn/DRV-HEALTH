#!/usr/bin/env python3
"""Generate the hds window/bundle icon.

Our own mark: a dark rounded tile with a three-quarter health arc that fades
from accent blue to healthy green. No Hard Disk Sentinel assets, icons or
colours are used anywhere in this project.

Pure standard library (no Pillow): renders with 4x supersampling and writes
8-bit RGBA PNGs. Run from this directory: `python3 generate.py`.
"""

import math
import struct
import zlib

SS = 4  # supersampling factor

TILE_TOP = (0x16, 0x22, 0x2E)
TILE_BOTTOM = (0x0B, 0x11, 0x19)
RING_TRACK = (0x23, 0x30, 0x3F)
ACCENT = (0x5A, 0xA9, 0xFF)
HEALTHY = (0x3D, 0xDC, 0x97)
ARC_DEGREES = 260


def render(size: int):
    w = size * SS
    cx = cy = w / 2
    corner = 0.22 * w
    outer = 0.335 * w
    inner = 0.245 * w
    half = w / 2 - corner

    pixels = [[(0, 0, 0, 0)] * w for _ in range(w)]
    for y in range(w):
        t = y / (w - 1)
        base = tuple(int(TILE_TOP[i] * (1 - t) + TILE_BOTTOM[i] * t) for i in range(3))
        for x in range(w):
            dx = max(abs(x - cx) - half, 0.0)
            dy = max(abs(y - cy) - half, 0.0)
            if math.hypot(dx, dy) > corner:
                continue
            colour = base
            d = math.hypot(x - cx, y - cy)
            if inner <= d <= outer:
                angle = (math.degrees(math.atan2(x - cx, cy - y)) + 360.0) % 360.0
                if angle <= ARC_DEGREES:
                    k = angle / ARC_DEGREES
                    colour = tuple(
                        int(ACCENT[i] * (1 - k) + HEALTHY[i] * k) for i in range(3)
                    )
                else:
                    colour = RING_TRACK
            pixels[y][x] = (*colour, 255)

    rows = []
    step = SS * SS
    for y in range(size):
        row = bytearray()
        for x in range(size):
            r = g = b = a = 0
            for sy in range(SS):
                for sx in range(SS):
                    p = pixels[y * SS + sy][x * SS + sx]
                    r += p[0]
                    g += p[1]
                    b += p[2]
                    a += p[3]
            row += bytes((r // step, g // step, b // step, a // step))
        rows.append(bytes(row))
    return rows


def write_png(path: str, size: int) -> None:
    raw = b"".join(b"\x00" + row for row in render(size))

    def chunk(tag: bytes, data: bytes) -> bytes:
        body = struct.pack(">I", len(data)) + tag + data
        return body + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    header = struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)
    png = (
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", header)
        + chunk(b"IDAT", zlib.compress(raw, 9))
        + chunk(b"IEND", b"")
    )
    with open(path, "wb") as handle:
        handle.write(png)
    print(f"wrote {path} ({size}x{size})")


if __name__ == "__main__":
    write_png("32x32.png", 32)
    write_png("128x128.png", 128)
    write_png("icon.png", 256)
