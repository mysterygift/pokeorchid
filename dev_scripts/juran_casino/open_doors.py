"""The doors' open states: the casino's red doors and vault indoors, its two street doors, and the lit doors of the towns' Centres and Marts.

    python3 dev_scripts/juran_casino/open_doors.py            # writes mockups/open_doors.png and nothing else
    python3 dev_scripts/juran_casino/open_doors.py install    # tiles, blocks and graphics/door_anims

It edits the tilesets as they're installed, and never a map. It's been run: the street's arch was drawn open and now has its doors, so to run
it again, first restore juran_city's tiles.png, metatiles.bin and metatile_attributes.bin from before. install.py here, and juran_city's, write
those tilesets afresh without any of this, so run it after either of them.
The numbers it prints are in include/constants/metatile_labels.h. The doors themselves are in src/field_door.c and src/juran_casino.c."""
import math
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
SETS = os.path.join(ROOT, "data", "tilesets", "secondary")
ANIMS = os.path.join(ROOT, "graphics", "door_anims")
DOOR, ANIMATED, COVERED = 0x60, 0x69, 0x1000                       # MB_NON_ANIMATED_DOOR, MB_ANIMATED_DOOR


class Tiles:
    """a secondary tileset whose pieces here are all on the bottom layer, in one palette"""

    def __init__(self, name, first_free):
        self.dir = os.path.join(SETS, name)
        im = Image.open(os.path.join(self.dir, "tiles.png"))
        self.palette, self.info = im.getpalette(), im.size
        self.tiles = [tuple(im.crop((i % 16 * 8, i // 16 * 8, i % 16 * 8 + 8, i // 16 * 8 + 8)).tobytes()) for i in range(im.width * im.height // 64)]
        self.blocks = bytearray(open(os.path.join(self.dir, "metatiles.bin"), "rb").read())
        self.attrs = bytearray(open(os.path.join(self.dir, "metatile_attributes.bin"), "rb").read())
        self.limit = 496
        self.first_free = first_free                               # None: at the end of the file

    def pal(self, n):
        rows = open(os.path.join(self.dir, "palettes", f"{n:02d}.pal")).read().split("\n")[3:19]
        return [tuple(map(int, r.split())) for r in rows]

    def entry(self, block, k):
        return struct.unpack_from("<H", self.blocks, (block - 512) * 16 + 2 * k)[0]

    def read(self, rows):
        """palette numbers of a piece, from its block numbers"""
        px = [[0] * (16 * len(rows[0])) for _ in range(16 * len(rows))]
        for j, row in enumerate(rows):
            for i, b in enumerate(row):
                for k in range(4):
                    e = self.entry(b, k)
                    t = self.tiles[(e & 1023) - 512]
                    for y in range(8):
                        for x in range(8):
                            px[j * 16 + k // 2 * 8 + y][i * 16 + k % 2 * 8 + x] = t[(7 - y if e & 0x800 else y) * 8 + (7 - x if e & 0x400 else x)]
        return px

    def tile(self, t):
        flips = {0: t, 0x400: tuple(t[y * 8 + 7 - x] for y in range(8) for x in range(8))}
        flips[0x800] = tuple(t[(7 - y) * 8 + x] for y in range(8) for x in range(8))
        flips[0xC00] = tuple(flips[0x800][y * 8 + 7 - x] for y in range(8) for x in range(8))
        for f, q in flips.items():
            if q in self.tiles[1:]:
                return self.tiles.index(q, 1) + 512 | f
        used = {struct.unpack_from("<H", self.blocks, i)[0] & 1023 for i in range(0, len(self.blocks), 2)}
        i = self.first_free if self.first_free is not None else len(self.tiles)
        while i < len(self.tiles) and (i + 512 in used or i in self.taken):
            i += 1
        if i == len(self.tiles):
            self.tiles.append(None)
        assert i < self.limit, "out of tiles"
        self.tiles[i] = t
        self.taken.add(i)
        return i + 512

    taken = set()

    def block(self, px, i, j, pal, attr, at=None):
        """the block for cell i, j of a piece: a new one, one like it, or number `at`"""
        e = [self.tile(tuple(px[j * 16 + k // 2 * 8 + y][i * 16 + k % 2 * 8 + x] for y in range(8) for x in range(8))) | pal << 12 for k in range(4)]
        raw, a = struct.pack("<8H", *e, 0, 0, 0, 0), struct.pack("<H", attr)
        n = len(self.blocks) // 16
        if at is None:
            for b in range(n):
                if self.blocks[b * 16:b * 16 + 16] == raw and self.attrs[b * 2:b * 2 + 2] == a:
                    return b + 512
            empty = [b for b in range(1, n) if not any(self.blocks[b * 16:b * 16 + 16]) and not any(self.attrs[b * 2:b * 2 + 2])]
            at = (empty[0] if empty else n) + 512
            if not empty:
                self.blocks += bytes(16)
                self.attrs += bytes(2)
        self.blocks[(at - 512) * 16:(at - 512) * 16 + 16] = raw
        self.attrs[(at - 512) * 2:(at - 512) * 2 + 2] = a
        return at

    def save(self):
        n = len(self.tiles)
        im = Image.new("P", (128, max(self.info[1], (n + 15) // 16 * 8)))
        im.putpalette(self.palette)
        for i, t in enumerate(self.tiles):
            im.paste(Image.frombytes("P", (8, 8), bytes(t)), (i % 16 * 8, i // 16 * 8))
        im.save(os.path.join(self.dir, "tiles.png"), bits=4)
        open(os.path.join(self.dir, "metatiles.bin"), "wb").write(self.blocks)
        open(os.path.join(self.dir, "metatile_attributes.bin"), "wb").write(self.attrs)


def near(pal, c):
    i = min(range(1, 16), key=lambda i: sum(abs(a - b) for a, b in zip(pal[i], c)))
    assert sum(abs(a - b) for a, b in zip(pal[i], c)) < 24, (c, pal)
    return i


def names(pal, table):
    return {k: near(pal, c) for k, c in table.items()}


# ---------------------------------------------------------------- indoors
def red_doors(px, c):
    """the two leaves stand open into the passage. They're swung away from us, so their far edges are higher up"""
    px = [r[:] for r in px]
    for y in range(4, 31):
        for x in range(3, 29):
            px[y][x] = c["u"] if y > 27 else c["K"] if y == 27 else c["n"]
    for side in (0, 1):
        for x in range(6):
            foot = 30 - x * 4 // 5
            for y in range(4, foot + 1):
                q = "u" if x == 5 or y == foot or y < 6 else ("V" if x in (1, 2) else "v") if not side else ("v" if x in (1, 2) else "u")
                if (x, (y - 4) % 6) in ((1, 3), (3, 0)) and 6 < y < foot - 1:
                    q = "Y" if not side else "G"                   # its studs
                if x == 4 and 15 <= y <= 21:
                    q = "Y" if y < 19 and not side else "G" if y < 21 else "g"
                px[y][28 - x if side else 3 + x] = c[q]
    return px


def vault(px, c):
    """the door's swung round on its hinges, towards us and flat against the wall"""
    px = [r[:] for r in px]

    def oval(cx, cy, rx, ry, q, when=lambda x, y: True):
        for y in range(48):
            for x in range(48):
                if math.hypot((x - cx) / rx, (y - cy) / ry) <= 1 and when(x, y):
                    px[y][x] = c[q]
    oval(23.5, 26, 18.4, 18.4, "K"), oval(23.5, 26, 17.4, 17.4, "m"), oval(23.5, 26, 14.6, 14.6, "K")      # the rim, with the bolts' holes
    for k in range(8):
        t = (k + .5) * math.pi / 4
        x, y = int(23.5 + 15.6 * math.cos(t)), int(26 + 15.6 * math.sin(t))
        for i in (0, 1):
            for j in (0, 1):
                px[y + j][x + i] = c["d"]
    oval(23.5, 26, 13.6, 13.6, "d"), oval(23.5, 24, 13.6, 13.6, "n", lambda x, y: math.hypot(x - 23.5, y - 26) <= 13.6)   # as thick as the wall
    oval(23.5, 26, 13.6, 13.6, "K", lambda x, y: y == 34 and px[y][x] == c["n"]), oval(23.5, 26, 13.6, 13.6, "d", lambda x, y: y > 34)
    oval(8.5, 27.5, 5, 18.4, "K")                                  # its shadow, its edge, then its face
    oval(5.5, 26, 5, 18.4, "K"), oval(5.5, 26, 4.2, 17.4, "m"), oval(7, 26, 3.6, 17.4, "K"), oval(7.4, 26, 3, 16.6, "l")
    for y in range(17, 36):                                        # the plate its wheel's on
        px[y][6] = c["d"]
    for y, x, q in ((24, 9, "Y"), (25, 9, "Y"), (26, 9, "G"), (27, 9, "G"), (24, 10, "G"), (25, 10, "Y"), (26, 10, "G")):
        px[y][x] = c[q]
    for x in (39, 40):                                             # the red lamp goes out
        for y in (10, 11):
            px[y][x] = c["K"]
    return px


# ---------------------------------------------------------------- in the street
FRONT_LEAF = """
kkkkkkkk
krrrrrrk
krCCCCrk
krCCCCrk
krCCCCrk
krCCCCrk
krrrrrrk
krrrrrYk
krrrrrYk
krrrrrYk
krrrrrrk
krddddrk
krddddrk
krddddrk
krddddrk
krrrrrrk
kkkkkkkk"""


def front(px, c):
    """two leaves in the arch, which is drawn open. Shut, then sliding apart; the last frame is the arch as it was"""
    hole = [(x, y) for y in range(32) for x in range(16) if px[y][x] == c["D"]]
    top = min(y for _, y in hole)
    foot = max(y for _, y in hole)
    leaf = FRONT_LEAF.split()
    out = []
    for gone in (0, 3, 6, 8):
        q = [r[:] for r in px]
        for x, y in hole:
            i = x + gone if x < 8 else 15 - x + gone
            if i < 8:
                j = y - top if y - top < 8 else max(8, len(leaf) - 1 - (foot - y))
                q[y][x] = c[leaf[min(j, len(leaf) - 1)][i]]
        out.append(q)
    return out[0], out[1:]


def side(px, c):
    """the steel door, hinged on the left like its handle says, opening inwards"""
    general = Image.open(os.path.join(ANIMS, "general.png"))
    inside = {5: "g", 6: "s", 7: "n"}
    out = []
    for w in (8, 4, 0):
        q = [r[:] for r in px]
        for y in range(11, 32):
            for x in range(2, 14):
                q[y][x] = c[inside.get(general.getpixel((x, 64 + y)), "n")]
            for i in range(w):
                rise = round(i * (5 if w == 8 else 4) / w)
                if y <= 31 - rise:
                    q[y][2 + i] = c["n"] if i == w - 1 or y == 31 - rise else px[min(31, y + rise)][2 + i * 12 // w]
        out.append(q)
    return out


def lit(name):
    """General's door with its lower half in the towns' lit palette, whose other colours aren't the same ones"""
    im = Image.open(os.path.join(ANIMS, name + ".png")).copy()
    swap = {"poke_center": {8: 7}, "poke_mart": {12: 10, 13: 9}}[name]
    for f in range(3):
        for y in range(16, 32):
            for x in range(16):
                p = im.getpixel((x, f * 32 + y))
                im.putpixel((x, f * 32 + y), swap.get(p, p))
    return im


def sheet(frames, pal):
    im = Image.new("P", (16, 96))
    im.putpalette([v for c in pal for v in c])
    for f, px in enumerate(frames):
        for y in range(32):
            for x in range(16):
                im.putpixel((x, f * 32 + y), px[y][x])
    return im


def main():
    sys.path.insert(0, HERE)
    import art
    write, shots, labels = "install" in sys.argv, [], {}

    def shot(title, px, pal):
        im = Image.new("RGB", (len(px[0]), len(px)))
        for y, r in enumerate(px):
            for x, p in enumerate(r):
                im.putpixel((x, y), pal[p])
        shots.append((title, im))

    back, floor, city = Tiles("juran_casino_back", None), Tiles("juran_casino", None), Tiles("juran_city", 475)
    for t in (back, floor, city):
        t.taken = set()
    for st, rows, prefix in ((floor, [[0x2a0, 0x2a1], [0x2a5, 0x2a7]], "JuranCasino_MachinesDoor"), (back, [[0x202, 0x203], [0x20e, 0x210]], "JuranCasinoBack_StoresDoor")):
        pal = st.pal(11)
        shut = st.read(rows)
        px = red_doors(shut, names(pal, art.VELVET))
        shot(prefix + " shut", shut, pal), shot("open", px, pal)
        foot = {"JuranCasino_MachinesDoor": (0x2a6, 0x2a8), "JuranCasinoBack_StoresDoor": (0x20f, 0x211)}[prefix]
        for i, s in enumerate(("Left", "Right")):
            labels[f"{prefix}_Top{s}"] = st.block(px, i, 0, 11, COVERED)
            labels[f"{prefix}_{s}"] = st.block(px, i, 1, 11, COVERED | DOOR, foot[i])
    rows = [[0x237, 0x238, 0x239], [0x241, 0x242, 0x243], [0x248, 0x249, 0x24b]]
    pal, shut = back.pal(12), back.read(rows)
    px = vault(shut, names(pal, {k: v for k, v in art.VAULT.items()}))
    shot("Vault shut", shut, pal), shot("open", px, pal)
    first = None
    for j in range(3):
        for i in range(3):
            middle = (i, j) == (1, 2)
            n = back.block(px, i, j, 12, COVERED | DOOR if middle else COVERED, 0x24a if middle else None)
            labels["JuranCasinoBack_VaultDoor" + ("" if middle else f"_{'Top Mid Bottom'.split()[j]}{'Left Mid Right'.split()[i]}")] = n
            first = first or n

    pal = city.pal(8)
    print("city palette 8:", pal)
    c = dict(D=near(pal, (65, 49, 65)), n=near(pal, (65, 74, 106)), s=near(pal, (98, 98, 123)), g=near(pal, (131, 131, 139)), C=near(pal, (148, 222, 255)), Y=near(pal, (246, 197, 98)))
    c.update(r=near(pal, (222, 90, 90)), d=near(pal, (164, 41, 65)), k=near(pal, (115, 49, 65)))
    arch = city.read([[0x2f6], [0x30d]])
    if not any(p == c["D"] for r in arch for p in r):
        raise SystemExit("the arch has its doors already: restore juran_city's tiles and blocks from git to draw them again")
    shut, frames = front(arch, c)
    shot("Front shut", shut, pal)
    for f in frames:
        shot("", f, pal)
    anims = {"juran_casino_front": sheet(frames, pal)}
    city.block(shut, 0, 0, 8, COVERED, 0x2f6)
    city.block(shut, 0, 1, 8, COVERED | DOOR, 0x30d)
    labels["JuranCity_Door_CasinoFront"] = city.block(shut, 0, 1, 8, COVERED | ANIMATED)
    steel = city.read([[0x285], [0x29d]])
    frames = side(steel, c)
    shot("Side shut", steel, pal)
    for f in frames:
        shot("", f, pal)
    anims["juran_casino_side"] = sheet(frames, pal)
    labels["JuranCity_Door_CasinoSide"] = city.block(steel, 0, 1, 8, COVERED | ANIMATED)
    for n in ("poke_center", "poke_mart"):
        anims[n + "_lit"] = lit(n)

    z = 5
    out = Image.new("RGB", (1150, 420), (30, 30, 40))
    x = y = 0
    for title, im in shots:
        if x + im.width * z > out.width or title == "Front shut":
            x, y = 0, y + 250
        out.paste(im.resize((im.width * z, im.height * z), 0), (x, y))
        x += im.width * z + 8
    out.save(os.path.join(HERE, "mockups", "open_doors.png"))
    for k, v in labels.items():
        print(f"#define METATILE_{k:46} {v:#x}")
    print({t.dir.split(os.sep)[-1]: len(t.tiles) for t in (back, floor, city)}, "new city tiles", sorted(city.taken))
    if write:
        for t in (back, floor, city):
            t.save()
        for n, im in anims.items():
            im.save(os.path.join(ANIMS, n + ".png"), bits=4)
        print("installed")


if __name__ == "__main__":
    main()
