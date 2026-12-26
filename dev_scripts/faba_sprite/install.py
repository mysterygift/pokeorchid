"""Faba's new battle picture and walking sprite, both by Beliot and bigboycrow (credit them both wherever these are used; CREDITS.md
does). The owner supplied the art on 2026-12-26:
  ref/trainer_4x.png   the battle picture, 80 x 80 drawn at 4x on pink
  ref/overworld_sheet_2x.png     the walking sheet, a screenshot at 2x: 16 frames (down, left, right, up; four steps each), HGSS size

usage: .venv/bin/python -B dev_scripts/faba_sprite/install.py [--write]
Without --write it only writes the mockups under out/. With it, it also writes
  graphics/trainers/front_pics/holon_leader_faba.png
  graphics/object_events/pics/people/faba.png + graphics/object_events/palettes/faba.pal
This replaces dev_scripts/voyages/faba/install_faba.py's art: never rerun that script.

The battle picture: the GBA's 64 x 64 frame can't hold the 74-pixel-tall figure, so the 64 x 64 window keeps the head and cuts
through the shins, as vanilla does for Maxie and Archie; nothing is resized. Its 22 colours become 15 by moving the rarest
colour into its nearest neighbour, seven times (all small details: the gold trim, a goggle shine, two skin shades).

The walking sprite: the sheet's frames are HGSS size (17 wide, 26 tall, a head of 15 rows), and Gen 3 adults are 14-16 wide and
19-22 tall with half the height in the head. So each frame is cut down to RSE proportions by taking whole rows and columns out of
the head and the body separately (SPLICE below); every pixel left is the supplied artist's, at its own size. The head ends up
13 wide and 12 tall (the spike makes Faba a row taller than Steven), the body 15 wide and keeps all its rows. The screenshot's
noise is snapped to the 13 colours in PAL. Walk frames keep the sheet's own steps; the standing frames' feet sit on row 30."""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
OUT = os.path.join(HERE, "out")
PIC = os.path.join(ROOT, "graphics/trainers/front_pics/holon_leader_faba.png")
OW_PIC = os.path.join(ROOT, "graphics/object_events/pics/people/faba.png")
OW_PAL = os.path.join(ROOT, "graphics/object_events/palettes/faba.pal")
BG = (115, 197, 164)

# ------------------------------------------------------------------ battle picture
TRAINER_PINK = (255, 115, 165)
TRAINER_CROP = (8, 5)          # top left of the 64 x 64 window in the 80 x 80 art


def redmean(a, b):
    r = (a[0] + b[0]) / 2
    d = [a[i] - b[i] for i in range(3)]
    return (2 + r / 256) * d[0] ** 2 + 4 * d[1] ** 2 + (2 + (255 - r) / 256) * d[2] ** 2


def trainer_pic():
    big = Image.open(os.path.join(HERE, "ref/trainer_4x.png")).convert("RGB")
    assert big.size == (320, 320)
    art = big.resize((80, 80), Image.NEAREST)
    x0, y0 = TRAINER_CROP
    px = [art.getpixel((x0 + x, y0 + y)) for y in range(64) for x in range(64)]
    counts = {}
    for c in px:
        if c != TRAINER_PINK:
            counts[c] = counts.get(c, 0) + 1
    to = {c: c for c in counts}
    while len(counts) > 15:
        _, a, b = min((counts[a] * redmean(a, b), a, b) for a in counts for b in counts if a != b)
        counts[b] += counts.pop(a)
        for k in to:
            if to[k] == a:
                to[k] = b
    pal = [BG] + sorted(counts, key=lambda c: -counts[c])
    idx = {c: i for i, c in enumerate(pal)}
    grid = [[0 if px[y * 64 + x] == TRAINER_PINK else idx[to[px[y * 64 + x]]] for x in range(64)] for y in range(64)]
    return grid, pal


# ------------------------------------------------------------------ walking sprite
# the 13 colours of the sheet, darkest first (k outline .. S coat white)
PAL = [BG, (4, 4, 5), (43, 44, 53), (68, 68, 57), (97, 76, 65), (110, 124, 143), (124, 141, 91), (158, 193, 78),
       (168, 184, 206), (179, 179, 142), (197, 203, 171), (227, 218, 184), (232, 232, 246), (249, 228, 213)]
PAL += [(0, 0, 0)] * (16 - len(PAL))
SHEET_X = [10, 46, 84, 121]    # left edge of each column's figure, at 1x
SHEET_Y = [3, 34, 66, 100]     # top of each row's figure
# rows/columns to take out, counted from the frame's own top left; head = rows above "neck", body = the rest
SPLICE = {"down": {"neck": 15, "hrows": [4, 6, 13], "hcols": [0, 3, 13, 16], "brows": [], "bcols": [0, 16]},
          "up":   {"neck": 14, "hrows": [4, 6], "hcols": [0, 3, 13, 16], "brows": [], "bcols": [0, 16]},
          "left": {"neck": 16, "hrows": [3, 5, 8], "hcols": [3, 9], "brows": [], "bcols": []}}
SHEET_ROW = {"down": 0, "left": 1, "up": 3}
# the game's nine frames: down, up, left standing, then two steps of each; the sheet's columns are stand, step, stand, step
ORDER = [("down", 0), ("up", 0), ("left", 0), ("down", 1), ("down", 3), ("up", 1), ("up", 3), ("left", 1), ("left", 3)]


def sheet():
    """the screenshot at 1x: each 2 x 2 block averaged, the white outside the outline cleared, the rest snapped to PAL"""
    im = Image.open(os.path.join(HERE, "ref/overworld_sheet_2x.png")).convert("RGB")
    W, H = (316 - 20) // 2, (278 - 20) // 2
    avg = [[tuple(round(sum(im.getpixel((20 + 2 * x + i, 20 + 2 * y + j))[k] for i in (0, 1) for j in (0, 1)) / 4) for k in range(3))
            for x in range(W)] for y in range(H)]
    bg, todo = set(), [(x, y) for x in range(W) for y in (0, H - 1)] + [(x, y) for y in range(H) for x in (0, W - 1)]
    while todo:
        x, y = todo.pop()
        if (x, y) in bg or not (0 <= x < W and 0 <= y < H) or min(avg[y][x]) <= 215:
            continue
        bg.add((x, y))
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return [[0 if (x, y) in bg else min(range(1, 14), key=lambda i: sum((a - b) ** 2 for a, b in zip(PAL[i], avg[y][x])))
             for x in range(W)] for y in range(H)]


def frame(sh, face, col):
    x0, y0 = SHEET_X[col] - 4, SHEET_Y[SHEET_ROW[face]] - 3
    g = [row[x0:x0 + 26] for row in sh[y0:y0 + 31]]
    ys = [y for y, r in enumerate(g) if any(r)]
    xs = [x for x in range(26) if any(r[x] for r in g)]
    return [r[xs[0]:xs[-1] + 1] for r in g[ys[0]:ys[-1] + 1]]


def cut(g, face):
    s = SPLICE[face]
    n = s["neck"]
    head = [[v for x, v in enumerate(r) if x not in s["hcols"]] for y, r in enumerate(g[:n]) if y not in s["hrows"]]
    body = [[v for x, v in enumerate(r) if x not in s["bcols"]] for y, r in enumerate(g[n:]) if y + n not in s["brows"]]
    return head, body


def strip():
    sh = sheet()
    out = [[0] * 144 for _ in range(32)]
    for i, (face, col) in enumerate(ORDER):
        head, body = cut(frame(sh, face, col), face)
        sh_head, sh_body = cut(frame(sh, face, 0), face)
        top = 31 - len(sh_head) - len(sh_body)
        for part, y0 in ((body, top + len(head)), (head, top)):
            x0 = i * 16 + (16 - len(part[0])) // 2
            for y, r in enumerate(part):
                for x, v in enumerate(r):
                    if v:
                        assert y0 + y < 32 and i * 16 <= x0 + x < i * 16 + 16
                        out[y0 + y][x0 + x] = v
    return out


# ------------------------------------------------------------------ files
def indexed(g, pal):
    im = Image.new("P", (len(g[0]), len(g)), 0)
    im.putpalette([v for c in pal for v in c])
    im.putdata([v for r in g for v in r])
    return im


def mockups(tg, tpal, ow):
    os.makedirs(OUT, exist_ok=True)
    t = indexed(tg, tpal).convert("RGB")
    t.resize((256, 256), Image.NEAREST).save(os.path.join(OUT, "trainer_pic_x4.png"))
    o = indexed(ow, PAL).convert("RGB")
    o.resize((144 * 6, 32 * 6), Image.NEAREST).save(os.path.join(OUT, "overworld_x6.png"))
    frames = [o.crop((f * 16, 0, f * 16 + 16, 32)).resize((96, 192), Image.NEAREST) for f in (0, 3, 0, 4, 1, 5, 1, 6, 2, 7, 2, 8)]
    frames[0].save(os.path.join(OUT, "overworld_walk.gif"), save_all=True, append_images=frames[1:], duration=150, loop=0)


def write_pal(path, pal):
    open(path, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in pal))


def main():
    tg, tpal = trainer_pic()
    ow = strip()
    assert len(tpal) == 16 and len(ow) == 32 and len(ow[0]) == 144
    mockups(tg, tpal, ow)
    if "--write" in sys.argv:
        indexed(tg, tpal).save(PIC, bits=4)
        indexed(ow, PAL).save(OW_PIC, bits=4)
        write_pal(OW_PAL, PAL)
        on = Image.open(PIC)
        assert list(on.getdata()) == [v for r in tg for v in r], "battle picture differs"
        on = Image.open(OW_PIC)
        assert list(on.getdata()) == [v for r in ow for v in r], "walking sprite differs"
        print("installed", PIC, OW_PIC, OW_PAL)
    else:
        print("mockups in", OUT, "(pass --write to install)")


if __name__ == "__main__":
    sys.exit(main())
