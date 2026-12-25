"""Pictures for the findings wall, cut from the game's own overworld (follower) sprites, frame 0, normal colours."""
import os
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))


def jasc(path):
    v = open(path).read().split()
    n = int(v[2])
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(n)]


def sprite(path, frame=0):
    d = os.path.join(ROOT, "graphics/pokemon", path)
    im = Image.open(os.path.join(d, "overworld.png"))
    pal = jasc(os.path.join(d, "overworld_normal.pal"))
    h = im.height
    px = im.load()
    out = Image.new("RGBA", (h, h))
    o = out.load()
    for y in range(h):
        for x in range(h):
            i = px[frame * h + x, y]
            if i:
                o[x, y] = pal[i] + (255,)
    return out.crop(out.getbbox())


FINDINGS = [  # quest, sprite, backdrop colour (all from the room's own palettes), close-up anchor (fraction across, down)
    ("Under the city", "koffing", (115, 107, 123), (0.5, 0.45)),
    ("The quiet pond", "politoed", (148, 214, 255), (0.5, 0.0)),
    ("The warning", "absol", (66, 57, 74), (0.35, 0.0)),
    ("The farm", "combee", (165, 214, 140), (0.5, 0.2)),
    ("Out at sea", "corsola", (74, 132, 206), (0.5, 0.0)),
    ("Let loose", "stunfisk/galar", (189, 173, 132), (0.5, 0.5)),
]


def picture(i, w, h, whole=False):
    """the photo for finding i in a w x h window: the whole Pokémon if it fits (or whole=True), else a close-up"""
    _, p, bg, (ax, ay) = FINDINGS[i]
    s = sprite(p)
    out = Image.new("RGBA", (w, h), bg + (255,))
    if whole or (s.width <= w and s.height <= h):
        out.alpha_composite(s, ((w - s.width) // 2, max(0, h - s.height - 1)))
        return out
    x0 = int(round((s.width - w) * ax)) if s.width > w else 0
    y0 = int(round((s.height - h) * ay)) if s.height > h else 0
    c = s.crop((x0, y0, x0 + min(w, s.width), y0 + min(h, s.height)))
    out.alpha_composite(c, ((w - c.width) // 2, h - c.height))
    return out


if __name__ == "__main__":
    sheet = Image.new("RGBA", (6 * 40, 64), (156, 189, 173, 255))
    for i, f in enumerate(FINDINGS):
        s = sprite(f[1])
        print(f[1], s.size)
        sheet.alpha_composite(s, (i * 40 + 4, 0))
        sheet.alpha_composite(picture(i, 12, 19), (i * 40 + 4, 36))
    sheet.resize((sheet.width * 4, sheet.height * 4), Image.NEAREST).save("/private/tmp/claude-501/s/278961006849/scratchpad/g7m/minis.png")
