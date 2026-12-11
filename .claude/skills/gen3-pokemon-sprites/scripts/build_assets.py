#!/usr/bin/env python3
"""Asset writers used by spritekit.Design.save(): JASC palettes, the party icon, the footprint
and the review sheet (battle mock-up, 4x front/back, shiny, palette, scale references)."""
import math
import os

from PIL import Image, ImageDraw

from corpus import GFX, load_pal, pixels

W = H = 64
REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), *[".."] * 4))


def write_jasc(path, pal):
    with open(path, "w", newline="\r\n") as f:
        f.write("JASC-PAL\n0100\n16\n")
        for c in pal[:16]:
            f.write("%d %d %d\n" % tuple(c))


def rgba(idx, pal, scale=1):
    im = Image.new("RGBA", (W, H))
    im.putdata([(pal[v] + (255,)) if v else (0, 0, 0, 0) for row in idx for v in row])
    return im.resize((W * scale, H * scale), Image.NEAREST) if scale != 1 else im


def bbox(idx):
    pts = [(x, y) for y, r in enumerate(idx) for x, v in enumerate(r) if v]
    if not pts:
        return (0, 0, 0, 0)
    xs, ys = [p[0] for p in pts], [p[1] for p in pts]
    return min(xs), min(ys), max(xs), max(ys)


# ------------------------------------------------------------------ icon

def _icon_palettes():
    pals = []
    for i in range(6):
        pals.append(load_pal(os.path.join(GFX, "icon_palettes", "pal%d.pal" % i)))
    return pals


def _lab(c):
    def lin(v):
        v /= 255
        return ((v + 0.055) / 1.055) ** 2.4 if v > 0.04045 else v / 12.92
    r, g, b = (lin(v) for v in c)
    x = (0.4124 * r + 0.3576 * g + 0.1805 * b) / 0.9505
    y = 0.2126 * r + 0.7152 * g + 0.0722 * b
    z = (0.0193 * r + 0.1192 * g + 0.9505 * b) / 1.089

    def f(t):
        return t ** (1 / 3) if t > 0.008856 else 7.787 * t + 16 / 116
    return 116 * f(y) - 16, 500 * (f(x) - f(y)), 200 * (f(y) - f(z))


_LAB = {}


def _dist(a, b):
    """Perceptual (CIE76 Lab) distance squared, hue errors weighted up a little."""
    la = _LAB.setdefault(a, _lab(a))
    lb = _LAB.setdefault(b, _lab(b))
    return (la[0] - lb[0]) ** 2 + 1.5 * ((la[1] - lb[1]) ** 2 + (la[2] - lb[2]) ** 2)


def make_icon(design, path, frame_h=32):
    """Party icon (32x64 = two 32x32 frames) by shrinking the front sprite onto the shared
    icon palette that fits it best. Good enough for a placeholder; hand-tune if it reads badly."""
    front = getattr(design, "_front", None)
    if front is not None and hasattr(front, "geometry"):
        out = _icon_from_model(design, front, frame_h)
    else:
        out = _icon_by_shrinking(design, frame_h)
    return _icon_finish(design, out, path)


def _icon_from_model(design, front, frame_h=32):
    """3D designs: render the model again at icon size through the full stylizer, then give it
    the solid dark icon outline vanilla icons have."""
    from model3d import icon_pose
    p = icon_pose(design, front)
    key = design.render(p)
    owner = p.geom[0]
    frame = [[None] * 32 for _ in range(frame_h)]
    for y in range(frame_h):
        for x in range(32):
            sx, sy = x + 16, y + 30
            k = key[sy][sx] if 0 <= sy < 64 else None
            if k is None:
                continue
            frame[y][x] = (16, 16, 16) if owner[sy][sx] is None else design._colour(k)
    return frame


def _icon_by_shrinking(design, frame_h=32):
    idx, pal = design.front_idx, design.palette
    x0, y0, x1, y1 = bbox(idx)
    w, h = x1 - x0 + 1, y1 - y0 + 1
    s = min(27.0 / w, 25.0 / h, 0.75)
    tw, th = max(1, round(w * s)), max(1, round(h * s))
    small = [[0] * tw for _ in range(th)]
    for ty in range(th):
        for tx in range(tw):
            sx0, sx1 = x0 + int(tx / s), x0 + max(int(tx / s) + 1, int((tx + 1) / s))
            sy0, sy1 = y0 + int(ty / s), y0 + max(int(ty / s) + 1, int((ty + 1) / s))
            cnt = {}
            tot = 0
            for yy in range(sy0, min(sy1, 64)):
                for xx in range(sx0, min(sx1, 64)):
                    tot += 1
                    v = idx[yy][xx]
                    if v:
                        c = pal[v]
                        if sum(c) < 120:          # outline pixels: re-drawn afterwards
                            continue
                        cnt[v] = cnt.get(v, 0) + 1
            filled = sum(cnt.values()) + sum(1 for yy in range(sy0, min(sy1, 64))
                                             for xx in range(sx0, min(sx1, 64))
                                             if idx[yy][xx] and sum(pal[idx[yy][xx]]) < 120)
            if tot and filled / tot >= 0.4:
                small[ty][tx] = max(cnt, key=cnt.get) if cnt else -1   # -1 = dark
    # place: centred, feet near the bottom of the 32x32 frame
    frame = [[None] * 32 for _ in range(frame_h)]
    ox, oy = (32 - tw) // 2, max(1, 30 - th)
    for ty in range(th):
        for tx in range(tw):
            v = small[ty][tx]
            if v:
                frame[oy + ty][ox + tx] = (16, 16, 16) if v == -1 else pal[v]
    # outline
    out = [row[:] for row in frame]
    for y in range(frame_h):
        for x in range(32):
            if frame[y][x] is None and any(0 <= x + dx < 32 and 0 <= y + dy < frame_h and frame[y + dy][x + dx]
                                           for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                out[y][x] = (16, 16, 16)
    return out


def _icon_finish(design, out, path, frame_h=32):
    pals = _icon_palettes()
    best, besterr = 0, None
    for i, p in enumerate(pals):
        if getattr(design, "icon_pal", None) is not None and i != design.icon_pal:
            continue                       # design forces a palette (auto-pick read wrong)
        err = sum(min(_dist(c, q) for q in p[1:]) for row in out for c in row if c)
        if besterr is None or err < besterr:
            best, besterr = i, err
    p = pals[best]
    def q(c):
        return min(range(1, 16), key=lambda i: _dist(c, p[i]))
    f1 = [[q(c) if c else 0 for c in row] for row in out]
    f2 = [[0] * 32] + f1[:-1]            # second frame: one pixel lower (the idle bob)
    im = Image.new("P", (32, 64))
    flat = []
    for c in p:
        flat += list(c)
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.putdata([v for row in f1 + f2 for v in row])
    im.save(path)
    design.icon_pal_index = best
    return best


FOOTPRINTS = {
    "paw": ["................", "................", "....##....##....", "...####..####...",
            "...####..####...", "....##....##....", "................", "..##..######..##.",
            ".############...", ".###########....", "..##########....", "...########.....",
            "....######......", "................", "................", "................"],
    "hoof": ["................", "................", ".....##..##.....", "....###..###....",
             "...####..####...", "...####..####...", "...####..####...", "...####..####...",
             "....###..###....", "....###..###....", ".....##..##.....", "................",
             "................", "................", "................", "................"],
    "claw": ["................", "..#....#....#...", "..#....#....#...", "..##...#...##...",
             "...##..#..##....", "....##.#.##.....", ".....#####......", ".....#####......",
             "......###.......", "......###.......", "......###.......", ".......#........",
             "................", "................", "................", "................"],
    "webbed": ["................", "................", "..#....#....#...", "..##...#...##...",
               "..###.###.###...", "..###########...", "...#########....", "...#########....",
               "....#######.....", ".....#####......", "......###.......", "................",
               "................", "................", "................", "................"],
    "none": ["." * 16] * 16,
}


def make_footprint(design, path):
    rows = FOOTPRINTS.get(getattr(design, "footprint", "none"), FOOTPRINTS["none"])
    # Indexed like vanilla (0 = white background, 1 = print). gbagfx inverts greyscale PNGs,
    # so a mode-"1" image comes out as a negative in game.
    im = Image.new("P", (16, 16), 0)
    im.putpalette([255, 255, 255, 98, 98, 98])
    for y, r in enumerate(rows):
        for x, ch in enumerate(r[:16]):
            if ch == "#":
                im.putpixel((x, y), 1)
    im.save(path, bits=1)


# ------------------------------------------------------------------ preview sheet

def _battle(front, back, pal, elevation=0):
    """240x160 GBA battle screen mock-up: enemy front top right, own back bottom left."""
    im = Image.new("RGB", (240, 160), (200, 228, 176))
    d = ImageDraw.Draw(im)
    for y in range(0, 112):
        t = y / 112
        d.line([(0, y), (240, y)], fill=(int(176 + 40 * t), int(216 + 20 * t), int(232 - 60 * t)))
    d.ellipse([128, 58, 224, 82], fill=(150, 196, 120), outline=(110, 150, 88))
    d.ellipse([8, 100, 136, 128], fill=(150, 196, 120), outline=(110, 150, 88))
    fx0, fy0, fx1, fy1 = bbox(front)
    bx0, by0, bx1, by1 = bbox(back)
    f = rgba(front, pal)
    b = rgba(back, pal)
    # the game shifts each pic down by (63 - bottom row) so feet land on the same line
    im.paste(f, (176 - 32, 8 + (63 - fy1) - elevation), f)
    im.paste(b, (72 - 32, 48 + (63 - by1)), b)
    d.rectangle([0, 112, 239, 159], fill=(40, 80, 104))
    d.rectangle([4, 116, 235, 155], outline=(200, 168, 72))
    return im


def _ref_pairs(names):
    out = []
    for n in names:
        d = os.path.join(GFX, n)
        if not os.path.exists(os.path.join(d, "normal_gba.pal")):
            print("ref %s skipped: only Gen 1-3 species have GBA sprites to compare with" % n)
            continue
        pal = load_pal(os.path.join(d, "normal_gba.pal"))
        fp = os.path.join(d, "anim_front_gba.png")
        if not os.path.exists(fp):
            fp = os.path.join(d, "front_gba.png")
        fr = Image.open(fp)
        data = pixels(fr)[:64 * 64]
        fidx = [data[y * 64:(y + 1) * 64] for y in range(64)]
        bd = pixels(Image.open(os.path.join(d, "back_gba.png")))
        bidx = [bd[y * 64:(y + 1) * 64] for y in range(64)]
        out.append((n, fidx, bidx, pal))
    return out


def preview(design, path, refs=None):
    refs = refs if refs is not None else getattr(design, "refs", [])
    pal, spal = design.palette, design.shiny_palette
    f, b = design.front_idx, design.back_idx
    cell = 64 * 4
    width = 3 * 240 + 16 + 2 * cell + 24
    rp = _ref_pairs(refs)
    height = max(3 * 160 + 8, 2 * cell + 8) + 8 + 140 + (140 if rp else 0)
    im = Image.new("RGB", (width, height), (236, 236, 228))
    d = ImageDraw.Draw(im)
    bat = _battle(f, b, pal, getattr(design, "elevation", 0)).resize((720, 480), Image.NEAREST)
    im.paste(bat, (8, 8))
    x = 8 + 720 + 8
    for k, (g, p) in enumerate(((f, pal), (b, pal))):
        d.rectangle([x + k * (cell + 8), 8, x + k * (cell + 8) + cell - 1, 8 + cell - 1], fill=(248, 248, 240))
        for gx in range(0, 64, 8):          # 8 px tile grid, faint
            d.line([(x + k * (cell + 8) + gx * 4, 8), (x + k * (cell + 8) + gx * 4, 8 + cell - 1)], fill=(232, 232, 224))
            d.line([(x + k * (cell + 8), 8 + gx * 4), (x + k * (cell + 8) + cell - 1, 8 + gx * 4)], fill=(232, 232, 224))
        s = rgba(g, p, 4)
        im.paste(s, (x + k * (cell + 8), 8), s)
    y = 8 + max(480, cell) + 8
    # shiny pair 2x + palette strips + icon
    for k, g in enumerate((f, b)):
        s = rgba(g, spal, 2)
        im.paste(s, (8 + k * 136, y), s)
    d.text((8, y + 128), "shiny", fill=(80, 80, 80))
    px = 290
    for row, (label, p) in enumerate((("normal", pal), ("shiny", spal))):
        d.text((px, y + row * 40), label, fill=(80, 80, 80))
        for i, c in enumerate(p):
            d.rectangle([px + 50 + i * 22, y + row * 40, px + 50 + i * 22 + 19, y + row * 40 + 19], fill=tuple(c),
                        outline=(120, 120, 120) if i == 0 else None)
    ip = os.path.join(os.path.dirname(path), "icon.png")
    if os.path.exists(ip):
        ic = Image.open(ip).convert("RGBA")
        icp = Image.open(ip)
        key = tuple(icp.getpalette()[:3])
        px_ = ic.load()
        for yy in range(ic.size[1]):
            for xx in range(ic.size[0]):
                if icp.getpixel((xx, yy)) == 0:
                    px_[xx, yy] = (0, 0, 0, 0)
        ic = ic.resize((96, 192), Image.NEAREST)
        im.paste(ic.crop((0, 0, 96, 96)), (px + 420, y), ic.crop((0, 0, 96, 96)))
    d.text((px, y + 84), "%s   colours %d/15" % (design.name, sum(1 for c in pal[1:] if c != (0, 0, 0)) or 0),
           fill=(40, 40, 40))
    if rp:
        y += 148
        d.text((8, y - 6), "vanilla references (2x, same scale as the design)", fill=(80, 80, 80))
        cx = 8
        s = rgba(f, pal, 2)
        im.paste(s, (cx, y + 8), s)
        cx += 136
        for n, fi, bi, p in rp:
            s = rgba(fi, p, 2)
            im.paste(s, (cx, y + 8), s)
            d.text((cx, y + 128), n, fill=(80, 80, 80))
            cx += 136
            if cx > width - 136:
                break
    im.save(path)
