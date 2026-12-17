"""The ending as the player sees it: nine Game Boy Advance screens (240 x 160), from the rooms as drawn. usage: storyboard.py [--check]"""
import os
import struct
import sys

import courtney as co
import exterior as ex
import interior as it
import kit
from PIL import Image

sys.path.insert(0, os.path.join(kit.ROOT, "dev_scripts", "orchid_ui"))
import gamefont as gf  # noqa: E402

SLOT = Image.open(kit.ROOT + "/graphics/text_window/message_box.png")
CO = co.cols(SLOT)


class Canvas:
    def __init__(self, im):
        self.im = im

    def set(self, x, y, c):
        self.im.putpixel((x, y), tuple(CO[c]) + (255,))


def box(im, text):
    """the game's own message box and letters; two lines, or it wouldn't fit in the game either"""
    lines = text.split("\n")
    assert len(lines) <= 2 and all(gf.text_width(t) <= 208 for t in lines), [(t, gf.text_width(t)) for t in lines]

    def slot(n, x, y):
        t = SLOT.crop((n % (SLOT.width // 8) * 8, n // (SLOT.width // 8) * 8, n % (SLOT.width // 8) * 8 + 8, n // (SLOT.width // 8) * 8 + 8))
        for j in range(8):
            for i in range(8):
                v = t.getpixel((i, j))
                if v:
                    im.putpixel((x * 8 + i, y * 8 + j), tuple(CO[v]) + (255,))
    for y, (l2, l1, mid, r1, r) in {14: (1, 3, 4, 5, 6), 15: (7, 9, None, 8, 10), 16: (7, 9, None, 8, 10), 17: (7, 9, None, 8, 10), 18: (7, 9, None, 8, 10), 19: (11, 12, 13, 2, 0)}.items():
        slot(l2, 0, y), slot(l1, 1, y), slot(r1, 28, y), slot(r, 29, y)
        for x in range(2, 28):
            if mid is None:
                im.paste(tuple(CO[1]) + (255,), (x * 8, y * 8, x * 8 + 8, y * 8 + 8))
            else:
                slot(mid, x, y)
    for i, t in enumerate(lines):
        gf.draw_text(Canvas(im), 16, 121 + i * 16, t, 2, 3)
    return im


def screen(m, cx, cy, text=None, people=True, shake=0, white=0):
    """the 15 x 10 squares round (cx, cy), the player's square being the 8th across and the 6th down"""
    full = m.render(people) if hasattr(m, "render") else m
    x, y = (cx - 7) * 16, (cy - 5) * 16 + 8 + shake
    out = Image.new("RGBA", (240, 160), (0, 0, 0, 255))
    out.paste(full.crop((x, y, x + 240, y + 160)), (0, 0))
    if white:
        out = Image.blend(out, Image.new("RGBA", out.size, (255, 255, 255, 255)), white)
    return box(out, text) if text else out


def battle():
    d = kit.ROOT + "/graphics/battle_environment/building/"
    t = Image.open(d + "tiles.png")
    p = [tuple(map(int, l.split())) for l in open(d + "palette.pal").read().split("\n")[3:51]]
    v = struct.unpack("<2048H", open(d + "map.bin", "rb").read())
    im = Image.new("RGBA", (240, 160), (0, 0, 0, 255))
    for y in range(20):
        for x in range(30):
            e = v[y * 32 + x]
            n = e & 1023
            for j in range(8):
                for i in range(8):
                    c = t.getpixel((n % 16 * 8 + (7 - i if e & 0x400 else i), n // 16 * 8 + (7 - j if e & 0x800 else j))) & 15
                    im.putpixel((x * 8 + i, y * 8 + j), p[max(0, (e >> 12) - 2) * 16 + c] + (255,))
    matt = Image.open(co.PICS + "aqua_admin_m.png")
    im.alpha_composite(co.battle("A"), (118, 22)), im.alpha_composite(co.paint(matt, co.cols(matt)), (172, 22))
    return box(im, "You are challenged by Torrent Admin\\nMatt and Torrent Admin Courtney!".replace("\\\\n", "\\n").replace("\\n", "\n"))


P = lambda n, f="down": kit.person(n, f)
HARU, YOU, MATT = "wally", "brendan/walking", "team_aqua/aqua_member_m"


def frames():
    hall = lambda *c: it.boiler_hall(cast=c)
    four = ((P(MATT), 11, 6), (co.overworld(), 12, 6), (P(YOU, "up"), 11, 9), (P(HARU, "up"), 12, 9))
    late = ((co.overworld("right"), 12, 5), (P(YOU, "up"), 11, 9), (P(HARU, "up"), 12, 9))
    xatu = ((P(YOU, "right"), 11, 9), (P(HARU, "left"), 12, 9), (kit.pokemon("xatu", 0), 12, 11))
    ruin = ex.ruin(people=False)
    ruin.who(P(YOU, "up"), 22, 30), ruin.who(P(HARU, "up"), 23, 30), ruin.who(kit.pokemon("xatu", 0), 25, 30)
    for n, x, y, f in (("worker_m", 19, 32, "right"), ("worker_f", 18, 32, "right"), ("scientist_1", 27, 32, "left")):
        ruin.who(P(n, f), x, y)
    return [
        ("1. Boiler 1 is cooling. Matt and Courtney are waiting", screen(hall(*four), 11, 9, "Matt: Thank you for draining the\noutfall. Now we can walk out dry.")),
        ("2. Double battle, with Haru as your partner", battle()),
        ("3. Beaten. Matt has left by the outfall already", screen(hall(*late), 11, 9, "Courtney: You cooled Number 1.\nDid nobody read you the board?")),
        ("4. The camera goes to the board, then Boiler 2", screen(hall(*late), 16, 6, "BOILER 2: OUT OF SERVICE")),
        ("5. The floor shakes. She goes after Matt", screen(hall(*late), 11, 9, "Courtney: It's been lit since noon.\nWe're too late. All of us.", shake=3)),
        ("6. Shaking, and the screen going white", screen(hall(*xatu), 11, 9, "Haru: {PLAYER}, hold on to me!\nXatu, Teleport!".replace("{PLAYER}", "ORCHID"), shake=-3, white=.45)),
        ("7. White. One long rumble, then nothing", Image.new("RGBA", (240, 160), (255, 255, 255, 255))),
        ("8. Back from white, in the yard", screen(ruin, 22, 30, "Haru: Everyone got out. We counted\ntwice. But the plant...")),
        ("9. The camera goes up to what is left", screen(ruin, 22, 10)),
    ]


if __name__ == "__main__":
    f = frames()
    kit.sheet("17_ending_storyboard.png", "The ending, screen by screen", f, 2, 3)
