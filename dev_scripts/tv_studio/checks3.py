"""Round 3 checks: the dishes at 6x (V1, V2, vanilla), the marquee's animation (frames and tile slots), the counts, and the
animated GIF of the marquee on the building."""
import os

from PIL import Image, ImageDraw

from kit import *
import art3 as A
import outside3 as T
from tsio import Tileset

MOSS = Source("general", "mossdeep", "Mossdeep")


# ------------------------------------------------------------------ dishes
def on_roof(art, storeys=3):
    """a dish on a 4 x 4 patch of outside A's own roof (Rustboro's plain roof on palette 5), as it would stand"""
    b = Board(4, 4)
    for y in range(4):
        for x in range(4):
            b.put(T.R, 0x229, x, y)
    T.O.recolour(b, [(x, y) for x in range(4) for y in range(4)], T.R.p.pal(11), T.PAL5)
    T.O.recolour(b, [(x, y) for x in range(4) for y in range(4)], T.R.p.pal(8), T.PAL5)
    X, Y = 32 - art.w // 2, 60 - art.h
    T.shade(b, {(X + x, Y + y) for x, y in A.cast_mask(art)})
    T.paint(b, art, X, Y, "dish")
    return b.render()


def vanilla():
    b = Board(4, 4)
    for y in range(4):
        for x in range(4):
            b.put(MOSS, 0x32F, x, y)
    for j, r in enumerate(((0x3A5, 0x3A6, 0x3A7), (0x3AD, 0x3AE, 0x3AF), (0x3B5, 0x3B6, 0x3B7))):
        for i, m in enumerate(r):
            b.put(MOSS, m, i, j + 1)
    return b.render()


def dish_sheet():
    import depth
    fwd1 = A.trim(A.dish_fwd_v1())[0]
    rows = [("facing you (south): V1 is the Space Center dish as it is, V2 the same bowl on the new mount",
             [on_roof(fwd1), on_roof(A.dish_fwd_v2()), vanilla()]),
            ("facing east: V1 drawn front on, V2 a solid (bowl, feed arm, stays, horn, yoke, column, base plate)",
             [on_roof(A.dish_east_v1()), on_roof(A.dish_east_v2()), vanilla()])]
    im = depth.sheet("The two big dishes, at 6x",
                     "General palette 5 only (whites, blue-greys, navies). Light from the top left; outline in the "
                     "ramp's own slate and navy, no black.", rows, 6, ("V1", "V2", "vanilla (Mossdeep Space Center)"))
    im.save(os.path.join(OUT, "07_dishes_v1_v2.png"))
    print("07_dishes_v1_v2.png", im.size)


# ------------------------------------------------------------------ animation
def anim_slots(V=2, height="A"):
    """every canopy quadrant whose pixels change between frames gets a slot; quadrants with the same frames (or the same
    frames mirrored) share one"""
    b0, y0 = T.base(height, V)
    frames = [T.with_frame(b0, V, f) for f in range(A.FRAMES)]
    keys = sorted({k for k in frames[0].q if 4 <= k[0] <= 8 and k[1] == 26})
    seqs, slots, static = {}, [], set()
    for k in keys:
        seq = tuple(tuple(f.q[k][-1].t) for f in frames)
        if len(set(seq)) == 1:
            static.add(k)
            continue
        flip = tuple(flips(t)[1] for t in seq)
        key = min(seq, flip)
        if key not in seqs:
            seqs[key] = len(slots)
            slots.append(seq)
    return frames, y0, slots, keys, static


def slot_sheet(slots):
    """the slots' frames as they'd be written to anim/marquee/N.png: one row of exactly the slots, a row a frame"""
    pal = T.PAL5
    n = len(slots)
    im = Image.new("RGB", (n * 8, A.FRAMES * 8))
    px = im.load()
    for f in range(A.FRAMES):
        for s, seq in enumerate(slots):
            for i, v in enumerate(seq[f]):
                px[s * 8 + i % 8, f * 8 + i // 8] = tuple(pal[v]) if v else (255, 0, 255)
    return im


def gif(frames, y0, path="07_marquee.gif", box=(1, 19, 12, 30)):
    x0, yy0, x1, yy1 = box
    ims = []
    for f in frames:
        im = f.render().crop((x0 * 16, yy0 * 16, x1 * 16, yy1 * 16))
        ims.append(im.resize((im.width * 3, im.height * 3), Image.NEAREST).convert("P", palette=Image.ADAPTIVE))
    ims[0].save(os.path.join(OUT, path), save_all=True, append_images=ims[1:], duration=100, loop=0, optimize=False)
    print(path, len(ims), "frames")


# ------------------------------------------------------------------ counts
def have():
    h = set()
    for d in ("primary/general", "secondary/tosa_port"):
        for t in Tileset(d).tiles:
            h.add(canon(tuple(v for r in t for v in r)))
    return h


def pal_names(pals):
    out = []
    for p in pals:
        for i in range(13):
            if tuple(T.BURA.p.pal(i)) == p:
                out.append(("General %d" % i) if i < 6 else ("Tosa Port %d" % i))
                break
        else:
            out.append("?")
    return sorted(set(out))


def counts(H):
    lines = []
    for V in (1, 2):
        for h in ("A",):
            b, y0 = T.build(h, V)
            s = T.site(b, y0)
            c = s.count()
            need = set()
            for st in s.q.values():
                for l in st:
                    if l.t != CLEAR and canon(l.t) not in H:
                        need.add(canon(l.t))
            pals = {tuple(l.pal) for st in s.q.values() for l in st}
            by = {}
            for (how, src), n in c["by"].items():
                k = "Rustboro, recoloured" if src == "rustboro" else "vanilla General" if src == "general" else \
                    "roof/wall shadow" if "shaded" in src else src
                by[k] = by.get(k, 0) + n
            lines.append(dict(V=V, h=h, y0=y0, tiles=c["tiles"], need=len(need), pals=pal_names(pals), clashes=c["clashes"],
                              by=by))
    return lines


def checks_sheet(lines, slots, static, keys):
    W, pad = 1500, 24
    o = Image.new("RGB", (W, 1120), (245, 243, 238))
    d = ImageDraw.Draw(o)
    d.text((pad, 16), "Round 3 counts: 8 x 8 tiles, flips merged, frame 0 of the marquee", font=font(28), fill=(40, 40, 48))
    y = 70
    hdr = ["pass", "storeys", "cells", "unique tiles", "not in General or Tosa Port", "palettes", "clashes"]
    xs = [pad, 90, 160, 420, 560, 840, 1240]
    for x, t in zip(xs, hdr):
        d.text((x, y), t, font=font(18), fill=(90, 90, 100))
    y += 30
    for L in lines:
        row = ["V%d" % L["V"], str(T.HEIGHTS[L["h"]]), "x2-10, y%d-27 + row y%d" % (L["y0"], L["y0"] - 1), str(L["tiles"]), str(L["need"]),
               ", ".join(L["pals"]) + " (no new palette)", str(L["clashes"])]
        for x, t in zip(xs, row):
            d.text((x, y), t, font=font(18), fill=(40, 40, 48))
        y += 26
        d.text((xs[3], y), "  ".join("%s %d" % kv for kv in sorted(L["by"].items(), key=lambda kv: -kv[1])),
               font=font(14), fill=(110, 110, 120))
        y += 30
    y += 10
    d.text((pad, y), "Marquee (V2): %d frames, %d px a step, message period %d px" % (A.FRAMES, A.STEP, A.PERIOD),
           font=font(20), fill=(40, 40, 48))
    y += 30
    d.text((pad, y), "%d canopy quadrants over cells x4-8, y26: %d static, %d animated, sharing %d tile slots "
                     "(the front's 8 tiles repeat every 4; each 45-degree return takes 2)." %
           (len(keys), len(static), len(keys) - len(static), len(slots)), font=font(18), fill=(40, 40, 48))
    y += 26
    d.text((pad, y), "anim/marquee/N.png = one row of exactly %d tiles, %d files; %d tile images in all, %d slots in VRAM." %
           (len(slots), A.FRAMES, len(slots) * A.FRAMES, len(slots)), font=font(18), fill=(40, 40, 48))
    y += 36
    im = slot_sheet(slots)
    im = im.resize((im.width * 5, im.height * 5), Image.NEAREST)
    d.text((pad, y), "the slots (across) by frame (down), 5x; magenta = clear (wall shows)", font=font(16), fill=(90, 90, 100))
    o.paste(im, (pad, y + 24))
    os.makedirs(OUT, exist_ok=True)
    o = o.crop((0, 0, W, y + 24 + im.height + pad))
    o.save(os.path.join(OUT, "07_checks.png"))
    print("07_checks.png", o.size)


if __name__ == "__main__":
    dish_sheet()
    frames, y0, slots, keys, static = anim_slots()
    print("canopy quadrants", len(keys), "static", len(static), "slots", len(slots))
    gif(frames, y0)
    H = have()
    lines = counts(H)
    for L in lines:
        print(L)
    checks_sheet(lines, slots, static, keys)
