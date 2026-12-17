"""Torrent Admin Courtney, made from the Magma grunt: battle picture and walking sprite, before and after. Writes a sheet only.
A: the colours change and nothing else. B: also the Magma badge goes, Torrent's comes on, and the Magma Admin's cape is put behind her."""
import kit
from PIL import Image

PICS = kit.ROOT + "/graphics/trainers/front_pics/"
PEOPLE = kit.ROOT + "/graphics/object_events/pics/people/"
# the blues are the Aqua Admins' own four; the hair is a lavender with the same steps between its shades as the navy it replaces
NEW = {12: (139, 172, 213), 13: (90, 131, 189), 10: (65, 90, 139), 7: (180, 156, 222), 9: (131, 106, 180)}
# walking: the same roles in the overworld picture's slots
OW = {8: (106, 139, 172), 9: (57, 74, 98), 10: (24, 32, 57), 11: (164, 139, 205), 12: (115, 90, 156), 7: (74, 57, 106)}


def cols(im):
    p = im.getpalette()
    return [tuple(p[i * 3:i * 3 + 3]) for i in range(16)]


def paint(im, c):
    out = Image.new("RGBA", im.size)
    for y in range(im.height):
        for x in range(im.width):
            v = im.getpixel((x, y))
            if v:
                out.putpixel((x, y), tuple(c[v]) + (255,))
    return out


def battle(v="A"):
    im = Image.open(PICS + "magma_grunt_f.png")
    c = cols(im)
    if v == "before":
        return paint(im, c)
    for i, k in NEW.items():
        c[i] = k
    if v == "B":
        im = im.copy()
        p = im.load()
        for y in range(BADGE[1], BADGE[3]):                           # the M goes: the tunic's own plain colour over it
            for x in range(BADGE[0], BADGE[2]):
                if p[x, y] in (15, 8, 12, 10):
                    p[x, y] = 13
        for j, r in enumerate(WAVE):
            for i, k in enumerate(r):
                if k != ".":
                    p[BADGE[0] + 1 + i, BADGE[1] + 0 + j] = {"w": 14, "g": 11, "d": 10}[k]
        cape = Image.open(PICS + "magma_admin.png").load()
        for y, (x0, x1) in CAPE.items():                               # only where there is nothing yet: it hangs behind her arm
            for x in range(x0, x1 + 1):
                q = x + 9
                if cape[x, y] and p[q, y] == 0:
                    p[q, y] = cape[x, y]
    return paint(im, c)


BADGE = (32, 22, 41, 28)
WAVE = ("..ww...", ".w..w..", ".w.www.", "ww..w.w", ".......")
CAPE = {23: (16, 20), 24: (14, 19), 25: (12, 20), 26: (10, 19), 27: (9, 19), 28: (8, 19), 29: (7, 18), 30: (7, 17), 31: (14, 18), 32: (16, 18)}   # the cape alone, row by row


def overworld(facing="down", frame=None, before=False):
    i = {"down": 0, "up": 1, "left": 2, "right": 2}[facing] if frame is None else frame
    im = Image.open(PEOPLE + "team_magma/magma_member_f.png").crop((i * 16, 0, i * 16 + 16, 32))
    c = [tuple(x) for x in kit.tsio.load_pal(PEOPLE + "../../palettes/npc_2.pal")]
    if not before:
        for k, v in OW.items():
            c[k] = v
    px = Image.new("RGBA", (16, 32))
    for y in range(32):
        for x in range(16):
            v = im.getpixel((x, y)) & 15
            if v:
                px.putpixel((x, y), c[v] + (255,))
    return px.transpose(Image.FLIP_LEFT_RIGHT) if facing == "right" else px


def walk(before):
    out = Image.new("RGBA", (16 * 9, 32), (115, 197, 164, 255))
    for i in range(9):
        out.alpha_composite(overworld(frame=i, before=before), (i * 16, 0))
    return out


def on(im):
    out = Image.new("RGBA", im.size, (115, 197, 164, 255))
    out.alpha_composite(im)
    return out


def install():
    """B, the owner's pick, into the game: the same numbers as the Magma grunt's picture with these colours"""
    def save(rgba, pal, path):
        seen = {tuple(c): i for i, c in reversed(list(enumerate(pal))) if i}
        im = Image.new("P", rgba.size, 0)
        im.putpalette([v for c in pal for v in c])
        im.putdata([seen[c[:3]] if c[3] else 0 for c in rgba.get_flattened_data()])
        im.save(path, bits=4)
    c = cols(Image.open(PICS + "magma_grunt_f.png"))
    for i, k in NEW.items():
        c[i] = k
    save(battle("B"), c, PICS + "courtney.png")
    c = [tuple(x) for x in kit.tsio.load_pal(PEOPLE + "../../palettes/npc_2.pal")]
    for i, k in OW.items():
        c[i] = k
    out = Image.new("RGBA", (144, 32))
    for i in range(9):
        out.alpha_composite(overworld(frame=i), (i * 16, 0))
    save(out, c, PEOPLE + "courtney.png")
    open(PEOPLE + "../../palettes/courtney.pal", "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(q) for q in c))


if __name__ == "__main__":
    import sys
    if "--install" in sys.argv:
        sys.exit(install())
    a = kit.sheet("15_courtney_battle.png", "Courtney, battle picture", [("Before: Magma grunt", on(battle("before"))), ("A: colours only", on(battle("A"))), ("B: badge and cape too", on(battle("B"))),
                  ("Beside Matt's picture", on(paint(Image.open(PICS + "aqua_admin_m.png"), cols(Image.open(PICS + "aqua_admin_m.png")))))], 5, 4, notes=(
        "The game has no Courtney picture. Blues are the Aqua Admins' own, five of sixteen colours change.",))
    kit.sheet("16_courtney_walking.png", "Courtney, walking sprite", [("Before", walk(True)), ("After", walk(False))], 6, 1, notes=("Colours only, in a palette of its own: no existing people palette has both the blue and the lavender.",))
