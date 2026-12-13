"""
Build the overworld train from Lo8jd's sheet (lo8jd/sheet.png), pixels and colours unchanged, plus
our rail logo above the windows each side of the door, in the blue of the nose stripe.

The sheet is drawn at 2x; halved it is on the game's 16 px grid:
    x 48..95, y 0..33     carriage: rounded left end | door | rounded right end (16 px each)
    x 32..47, y 0..33     plain window section, repeats to make a carriage longer
    x 8..47 / 48..87, y 49..81   rear nose / front nose
    x 96..111, y 0..63    door, four frames: shut, sliding, sliding, open (16x16 each)

Train as laid out (192 px, bottom row on the track tile's bottom row):
    rear nose 40 | end, window, window, DOOR, window, window, end 112 | front nose 40
which puts the door at x 88, where src/train_travel.c expects it.

Writes graphics/train/train.png, 64x208: three 64x64 pieces (rear, middle, front), then the three
door frames after "shut" as 16x16 OBJs of four consecutive tiles, and graphics/train/train.pal.

usage: python export_lo8jd.py [--preview out.png]
"""
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
DST = os.path.join(ROOT, "graphics", "train")
KEY = (112, 192, 160)                              # transparent
DOOR_X, DOOR_Y = 88, 46                            # door tile in the 192x64 strip
CLEAR = (0, 0, 0, 0)
LOGO_BLUE = (96, 160, 215, 255)                    # already in the sheet's palette
LOGO_AT = ((56, 32), (119, 32))                    # 16 px in from each end of the carriage
# Two interlocking halves, the lower one the upper turned 180 degrees.
LOGO = """
.....#######.....
...###########...
..###.......###..
..##...########..
......#########..
.#######.........
#######...#######
.........#######.
..#########......
..########...##..
..###.......###..
...###########...
.....#######.....
"""


def native():
    im = Image.open(os.path.join(HERE, "lo8jd", "sheet.png")).convert("RGBA")
    n = im.resize((im.width // 2, im.height // 2), Image.NEAREST)
    n.paste(CLEAR, (0, 0, 32, 48))                 # the red "unused" boxes
    assert n.resize(im.size, Image.NEAREST).crop((64, 0) + im.size).tobytes() == im.crop((64, 0) + im.size).tobytes()
    return n


def strip(windows=2, frame=0, logo=True):
    """The whole train, 192x64 RGBA. windows = window sections each side of the door (2 fills the strip)."""
    n = native()
    left_end, window, door, right_end = (n.crop((x, 0, x + 16, 34)) for x in (48, 32, 64, 80))
    parts = [n.crop((8, 48, 48, 82)), left_end] + [window] * windows + [door] + [window] * windows
    parts += [right_end, n.crop((48, 48, 88, 82))]
    out = Image.new("RGBA", (192, 64), CLEAR)
    x = DOOR_X - 16 * (windows + 1) - 40
    for p in parts:
        out.paste(p, (x, 30))
        x += p.width
    for lx, ly in LOGO_AT if logo else ():
        for y, row in enumerate(LOGO.split()):
            for x, ch in enumerate(row):
                if ch == "#":
                    out.putpixel((lx + x, ly + y), LOGO_BLUE)
    if frame:
        out.paste(door_frame(frame), (DOOR_X, DOOR_Y))
    return out


def door_frame(k):
    return native().crop((96, k * 16, 112, k * 16 + 16))


def export():
    train = strip()
    assert door_frame(0).tobytes() == train.crop((DOOR_X, DOOR_Y, DOOR_X + 16, DOOR_Y + 16)).tobytes()
    sheet = Image.new("RGBA", (64, 208), CLEAR)
    for i in range(3):
        sheet.paste(train.crop((i * 64, 0, i * 64 + 64, 64)), (0, i * 64))
    for k in range(1, 4):                          # 16x16 OBJ: tiles TL, TR, BL, BR in a row
        f = door_frame(k)
        for q in range(4):
            t = (k - 1) * 4 + q
            sheet.paste(f.crop((q % 2 * 8, q // 2 * 8, q % 2 * 8 + 8, q // 2 * 8 + 8)), (t % 8 * 8, 192 + t // 8 * 8))
    cols = sorted({c[:3] for _, c in sheet.getcolors(99999) if c[3]}, key=sum)
    assert len(cols) <= 15, len(cols)
    idx = {c: i + 1 for i, c in enumerate(cols)}
    out = Image.new("P", sheet.size, 0)
    out.putdata([idx[c[:3]] if c[3] else 0 for c in (sheet.getpixel((x, y)) for y in range(208) for x in range(64))])
    pal = [KEY] + cols + [(0, 0, 0)] * (15 - len(cols))
    out.putpalette([v for c in pal for v in c])
    out.save(os.path.join(DST, "train.png"), bits=4, optimize=False)
    with open(os.path.join(DST, "train.pal"), "w", newline="\r\n") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in pal))
    print("wrote %s, %d colours" % (DST, len(cols)))


def preview(path):
    sys.path.insert(0, os.path.join(HERE, "..", "rail_tileset"))
    from tsio import Pair
    pair = Pair("primary/building", "secondary/urban_platform")
    cells = struct.unpack("<240H", open(os.path.join(ROOT, "data/layouts/TosaPort_StationPlatform/map.bin"), "rb").read())
    out = Image.new("RGB", (240, 4 * 100))
    for i in range(4):                             # the four door frames
        im = Image.new("RGB", (240, 112))
        for y in range(1, 8):
            for x in range(2, 17):
                pair.render_meta(im, cells[y * 20 + x] & 0x3FF, (x - 2) * 16, (y - 1) * 16)
        st = strip(frame=i)
        im.paste(st, (112 - DOOR_X, 0), st)
        out.paste(im.crop((0, 0, 240, 98)), (0, i * 100))
    out.resize((960, 1600), 0).save(path)


if __name__ == "__main__":
    if sys.argv[1:2] == ["--preview"]:
        preview(sys.argv[2])
    else:
        export()
