"""Draw the Rust-DRV logo and write every raster the project ships.

The mark is a rounded tile in the cyan-to-blue accent gradient holding a
white cog (Rust) around a disk platter with its spindle (drive). The same
geometry, on a 64-unit square, is drawn by the app itself in
`crates/hds-gui/src/logo.rs`; keep the two in step.

    python assets/make-logo.py

Writes into `assets/`: logo.svg, logo-512.png, logo-256.png, logo-128.png,
rust-drv.ico (16..256 px, embedded in the Windows exe) and the two 32 px
tray bitmaps (tray-ok.rgba, tray-alert.rgba: raw RGBA, row-major).
Needs Pillow.
"""

import math
from pathlib import Path

from PIL import Image, ImageDraw

OUT = Path(__file__).resolve().parent

# Geometry on a 64-unit square (see logo.rs).
TILE_RADIUS = 14.0
CENTER = 32.0
TEETH = 10
GEAR_OUTER = 23.0
GEAR_ROOT = 18.5
GEAR_HOLE = 14.5
TOOTH_TIP = 0.13  # half-width of a tooth's tip, radians
TOOTH_BASE = 0.21  # half-width of a tooth's base, radians
PLATTER = 11.0
SPINDLE = 3.2
# Read-head arm: a pivot in the gap between platter and cog, and an arm
# cut out of the platter reaching toward the spindle.
ARM_PIVOT = (41.0, 41.5)
ARM_TIP = (33.8, 29.6)
ARM_WIDTH = 2.6
PIVOT = 2.7

OK = ((0x22, 0xD3, 0xEE), (0x3B, 0x82, 0xF6))
ALERT = ((0xF8, 0x71, 0x71), (0xE1, 0x1D, 0x48))


def gear_points():
    step = 2 * math.pi / TEETH
    pts = []
    for i in range(TEETH):
        a = i * step - math.pi / 2
        for r, da in (
            (GEAR_ROOT, -step / 2),
            (GEAR_ROOT, -TOOTH_BASE),
            (GEAR_OUTER, -TOOTH_TIP),
            (GEAR_OUTER, TOOTH_TIP),
            (GEAR_ROOT, TOOTH_BASE),
        ):
            pts.append((CENTER + r * math.cos(a + da), CENTER + r * math.sin(a + da)))
    return pts


def render(size, colors):
    """The logo at `size` px, drawn 8x larger and scaled down for clean edges."""
    big = size * 8
    k = big / 64.0
    a, b = colors

    # Diagonal gradient, top-left to bottom-right.
    grad = Image.new("RGB", (big, big))
    px = grad.load()
    for y in range(big):
        for x in range(big):
            t = (x + y) / (2 * (big - 1))
            px[x, y] = tuple(round(a[c] + (b[c] - a[c]) * t) for c in range(3))
    mask = Image.new("L", (big, big), 0)
    ImageDraw.Draw(mask).rounded_rectangle(
        (0, 0, big - 1, big - 1), radius=TILE_RADIUS * k, fill=255
    )
    img = Image.new("RGBA", (big, big), (0, 0, 0, 0))
    img.paste(grad, (0, 0), mask)

    white = Image.new("L", (big, big), 0)
    d = ImageDraw.Draw(white)
    d.polygon([(x * k, y * k) for x, y in gear_points()], fill=255)

    def disc(r, fill):
        d.ellipse(
            ((CENTER - r) * k, (CENTER - r) * k, (CENTER + r) * k, (CENTER + r) * k),
            fill=fill,
        )

    disc(GEAR_HOLE, 0)
    disc(PLATTER, 235)
    disc(SPINDLE, 0)
    (px0, py0), (px1, py1) = ARM_PIVOT, ARM_TIP
    d.line((px0 * k, py0 * k, px1 * k, py1 * k), fill=0, width=round(ARM_WIDTH * k))
    r = ARM_WIDTH / 2
    d.ellipse(((px1 - r) * k, (py1 - r) * k, (px1 + r) * k, (py1 + r) * k), fill=0)
    d.ellipse(
        ((px0 - PIVOT) * k, (py0 - PIVOT) * k, (px0 + PIVOT) * k, (py0 + PIVOT) * k),
        fill=255,
    )
    img.paste(Image.new("RGBA", (big, big), (255, 255, 255, 255)), (0, 0), white)
    return img.resize((size, size), Image.LANCZOS)


def svg():
    pts = " ".join(f"{x:.2f},{y:.2f}" for x, y in gear_points())

    def circle(r):
        return (
            f"M {CENTER - r:.2f} {CENTER} a {r} {r} 0 1 0 {2 * r} 0 "
            f"a {r} {r} 0 1 0 {-2 * r} 0 Z"
        )

    (a, b) = OK
    hexa = "#%02x%02x%02x"
    return f"""<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 64 64" width="512" height="512">
  <title>Rust-DRV</title>
  <defs>
    <linearGradient id="g" x1="0" y1="0" x2="1" y2="1">
      <stop offset="0" stop-color="{hexa % a}"/>
      <stop offset="1" stop-color="{hexa % b}"/>
    </linearGradient>
  </defs>
  <rect width="64" height="64" rx="{TILE_RADIUS}" fill="url(#g)"/>
  <path fill="#fff" fill-rule="evenodd" d="M {pts} Z {circle(GEAR_HOLE)}"/>
  <path fill="#fff" fill-opacity="0.92" fill-rule="evenodd" d="{circle(PLATTER)} {circle(SPINDLE)}"/>
  <line x1="{ARM_PIVOT[0]}" y1="{ARM_PIVOT[1]}" x2="{ARM_TIP[0]}" y2="{ARM_TIP[1]}" stroke="url(#g)" stroke-width="{ARM_WIDTH}" stroke-linecap="round"/>
  <circle cx="{ARM_PIVOT[0]}" cy="{ARM_PIVOT[1]}" r="{PIVOT}" fill="#fff"/>
</svg>
"""


def main():
    (OUT / "logo.svg").write_text(svg(), encoding="utf-8")
    master = render(512, OK)
    for size in (512, 256, 128):
        (master if size == 512 else render(size, OK)).save(OUT / f"logo-{size}.png")
    render(256, OK).save(
        OUT / "rust-drv.ico",
        sizes=[(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)],
    )
    for name, colors in (("tray-ok", OK), ("tray-alert", ALERT)):
        (OUT / f"{name}.rgba").write_bytes(render(32, colors).tobytes())
    print("wrote", sorted(p.name for p in OUT.iterdir() if p.suffix != ".py"))


if __name__ == "__main__":
    main()
