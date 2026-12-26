"""Town Map preview mockups: the real Town Map screen (bases/, captured headless from the Bag) with the
place's installed map preview picture (rendered from its own tiles, tilemap and palette, cropped, never redrawn)
and its description, in the ROM's fonts.

python3 mockup.py [OUT_DIR]   -> OUT_DIR/*.png at 240x160 scaled 3x (default: mockups/)
"""
import os, re, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "orchid_ui"))
import gamefont  # noqa: E402
sys.path.insert(0, HERE)

# the Town Map frame's own colours (sampled from the real screen)
INK = (40, 40, 64)
WHITE = (248, 248, 248)
PANEL = (232, 232, 224)
SHADE = (192, 192, 184)
GREEN = (72, 160, 88)
GREEN_DARK = (40, 104, 64)
GREEN_LIGHT = (144, 208, 136)
SCALE = 3


def samples():
    """the descriptions file if it's there, else the first round's samples"""
    import descs
    if os.path.exists(descs.FILE):
        return {sec: text for _, _, sec, text in descs.load()}
    out, key = {}, None
    for line in open(os.path.join(HERE, "samples.txt"), encoding="utf-8"):
        line = line.rstrip("\n")
        if line.startswith("#") or not line.strip():
            key = None if not line.strip() else key
            continue
        if line.startswith("MAPSEC_"):
            key = line.strip()
            out[key] = ""
        elif key:
            out[key] = (out[key] + " " + line.strip()).strip()
    return out


def preview(name):
    """the 240x160 preview exactly as the ROM draws it (palettes 13-15 from the png's 48 colours)"""
    d = os.path.join(ROOT, "graphics", "map_preview", name)
    tiles = Image.open(os.path.join(d, "tiles.png"))
    pal = tiles.getpalette()
    tw = tiles.width // 8
    tpx = tiles.load()
    tm = open(os.path.join(d, "tilemap.bin"), "rb").read()
    im = Image.new("RGB", (240, 160))
    px = im.load()
    for ty in range(20):
        for tx in range(30):
            e = struct.unpack("<H", tm[(ty * 32 + tx) * 2:(ty * 32 + tx) * 2 + 2])[0]
            t, hf, vf, p = e & 0x3FF, e >> 10 & 1, e >> 11 & 1, e >> 12
            sx, sy = (t % tw) * 8, (t // tw) * 8
            for y in range(8):
                for x in range(8):
                    if sy + y >= tiles.height:
                        v = 0
                    else:
                        v = tpx[sx + (7 - x if hf else x), sy + (7 - y if vf else y)]
                    if v == 0:
                        c = (0, 0, 0)
                    else:
                        i = ((p - 13) * 16 + v) if p >= 13 else v
                        c = tuple(pal[i * 3:i * 3 + 3])
                    px[tx * 8 + x, ty * 8 + y] = c
    return im


def text(im, x, y, s, fg=INK, shadow=SHADE, font="normal"):
    glyphs, widths = gamefont._font(font)
    cm = gamefont._charmap()
    px = im.load()
    cx = x
    for ch in s:
        code = cm.get(ch, 0)
        ox, oy = (code % 16) * 16, (code // 16) * 16
        w = widths[code]
        for gy in range(16):
            for gx in range(min(w, 16)):
                v = glyphs[ox + gx, oy + gy]
                X, Y = cx + gx, y + gy
                if 0 <= X < im.width and 0 <= Y < im.height:
                    if v == 1:
                        px[X, Y] = fg
                    elif v == 2 and shadow is not None:
                        px[X, Y] = shadow
        cx += w
    return cx


def wrap(s, width, font):
    lines, cur = [], ""
    for w in s.split():
        t = (cur + " " + w).strip()
        if gamefont.text_width(t, font) <= width:
            cur = t
        else:
            lines.append(cur)
            cur = w
    if cur:
        lines.append(cur)
    return lines


def rect(im, x0, y0, x1, y1, c):
    px = im.load()
    for y in range(max(0, y0), min(im.height, y1)):
        for x in range(max(0, x0), min(im.width, x1)):
            px[x, y] = c


def panel(im, x0, y0, x1, y1):
    """a box in the frame's style: ink rim, white bevel on top/left, shade at the bottom"""
    rect(im, x0, y0, x1, y1, INK)
    rect(im, x0 + 1, y0 + 1, x1 - 1, y1 - 1, PANEL)
    rect(im, x0 + 1, y0 + 1, x1 - 1, y0 + 2, WHITE)
    rect(im, x0 + 1, y1 - 2, x1 - 1, y1 - 1, SHADE)


SCENE_TOP, SCENE_BOTTOM = 24, 136   # every preview is letterboxed: a name tab and black bars outside these rows


def frame_pic(im, pic, x0, y0, w, h, crop):
    cx, cy = crop
    cy = max(SCENE_TOP, min(cy, SCENE_BOTTOM - h))
    im.paste(pic.crop((cx, cy, cx + w, cy + h)), (x0, y0))


def tray_hint(im, s):
    """the tray's right half, where the Fly prompt and rail chip sit"""
    text(im, 236 - gamefont.text_width(s, "small"), 146, s, INK, SHADE, "small")


# ---------- the two layouts ----------

def layout_card(base, pic, desc, cursor_x, crop=None, font="small"):
    """A: a card on the half of the map away from the cursor, shown as soon as the cursor rests on a place.
    Picture 104x48 (13x6 tiles), then the description in the small font, up to 5 lines of 108 px."""
    im = base.copy()
    left = cursor_x >= 120
    x0 = 0 if left else 120
    y0 = 16
    lh = 12 if font == "small" else 13
    lines = wrap(desc, 108, font)
    y1 = y0 + (57 if pic is not None else 6) + lh * len(lines) + 2
    panel(im, x0 + 2, y0 + 2, x0 + 118, y1)
    ty = y0 + 6
    if pic is not None:
        rect(im, x0 + 7, y0 + 5, x0 + 113, y0 + 55, INK)
        frame_pic(im, pic, x0 + 8, y0 + 6, 104, 48, crop or (68, 56))
        ty = y0 + 57
    for i, line in enumerate(lines[:7]):
        text(im, x0 + 7, ty + lh * i - (2 if font == "small" else 1), line, INK, SHADE, font)
    return im


def layout_panel(base, pic, desc, crop=None, cursor_y=80):
    """B: FRLG's way, a panel over the whole map once the cursor has rested on a place for half a second;
    any move puts the map back. Picture 240x72 (30x9 tiles), description below in up to 3 lines.
    With no picture only the box shows, on the side of the map away from the cursor."""
    im = base.copy()
    lines = wrap(desc, 226, "normal")
    font, lh = "normal", 14
    if len(lines) > 3:
        lines, font, lh = wrap(desc, 226, "narrow"), "narrow", 13
    h = 8 + lh * len(lines)
    if pic is not None:
        frame_pic(im, pic, 0, 16, 240, 72, crop or (0, 44))
        top, bot = 88, 136
        rect(im, 0, top, 240, top + 1, INK)
        top += 1
    elif cursor_y > 76:
        top, bot = 16, 16 + h
        rect(im, 0, bot, 240, bot + 1, INK)
    else:
        top, bot = 136 - h, 136
        rect(im, 0, top - 1, 240, top, INK)
    rect(im, 0, top, 240, bot, PANEL)
    rect(im, 0, top, 240, top + 1, WHITE)
    for i, line in enumerate(lines[:3]):
        text(im, 7, top + 2 + lh * i, line, INK, SHADE, font)
    return im


def label(im, s):
    """a caption strip under a 3x mockup"""
    big = im.resize((im.width * SCALE, im.height * SCALE), Image.NEAREST)
    out = Image.new("RGB", (big.width, big.height + 30), (24, 24, 32))
    out.paste(big, (0, 0))
    cap = Image.new("RGB", (240, 10), (24, 24, 32))
    text(cap, 2, -3, s, WHITE, None, "small")
    out.paste(cap.resize((720, 30), Image.NEAREST), (0, big.height))
    return out


def sheet(images, cols, path):
    w, h = images[0].size
    rows = (len(images) + cols - 1) // cols
    s = Image.new("RGB", (cols * w + (cols - 1) * 12, rows * h + (rows - 1) * 12), (12, 12, 16))
    for i, im in enumerate(images):
        s.paste(im, ((i % cols) * (w + 12), (i // cols) * (h + 12)))
    s.save(path)


CASES = [
    # base screen, map section, picture (or None), cursor (x, y) on screen, card crop, panel crop, caption
    ("02_moongrove_marsh", "MAPSEC_MOONGROVE_MARSH", "moongrove_marsh", (84, 116), (60, 40), (0, 36), "Moongrove Marsh: landmark with a picture"),
    ("11_kantu_falls", "MAPSEC_KANTU_FALLS", "kantu_falls", (132, 36), (66, 30), (0, 24), "Kantu Falls: landmark with a picture"),
    ("10_mt_batok", "MAPSEC_MT_BATOK", "mt_batok", (116, 52), (64, 40), (0, 30), "Mt. Batok: landmark with a picture"),
    ("12_power_plant", "MAPSEC_TOSA_POWER_PLANT", "power_plant", (228, 76), (66, 40), (0, 40), "Power Plant: landmark with a picture"),
    ("06_changu_city", "MAPSEC_CHANGU_CITY", None, (132, 84), None, None, "Changu City: visited city, no picture"),
    ("01_tosa_port", "MAPSEC_TOSA_PORT", None, (68, 116), None, None, "Tosa Port: visited city, no picture"),
    ("05_telok_town", "MAPSEC_OLDALE_TOWN", None, (68, 84), None, None, "Telok Town: visited town, no picture"),
    ("04_south_tosa_reserve", "MAPSEC_SOUTH_TOSA_RESERVE_1", None, (68, 100), None, None, "South Tosa Reserve: route"),
    ("07_route_308", "MAPSEC_ROUTE_308", None, (140, 84), None, None, "Route 308: route"),
]


def main(out):
    os.makedirs(out, exist_ok=True)
    d = samples()
    bases = {n: Image.open(os.path.join(HERE, "bases", n + ".png")).convert("RGB") for n, *_ in CASES + [("13_juran_city",)]}
    a, b = [], []
    for base, sec, picname, (cx, cy), ccrop, pcrop, cap in CASES:
        pic = preview(picname) if picname else None
        a.append(label(layout_card(bases[base], pic, d[sec], cx, ccrop), "A  " + cap))
        b.append(label(layout_panel(bases[base], pic, d[sec], pcrop, cy), "B  " + cap))
    juran = bases["13_juran_city"]
    unvisited = label(juran, "Juran City, not visited: name only (A and B)")
    a.append(unvisited)
    b.append(unvisited)
    for i, im in enumerate(a):
        im.save(os.path.join(out, "A%02d.png" % (i + 1)))
    for i, im in enumerate(b):
        im.save(os.path.join(out, "B%02d.png" % (i + 1)))
    sheet(a, 2, os.path.join(out, "sheet_A_side_card.png"))
    sheet(b, 2, os.path.join(out, "sheet_B_full_panel.png"))
    # the pick at a glance: same three places both ways
    pick = [a[0], b[0], a[4], b[4], a[7], b[7], a[-1], b[-1]]
    sheet(pick, 2, os.path.join(out, "sheet_compare_A_vs_B.png"))
    # every preview picture with its full frame, to see what the crops leave out
    print("wrote", out)


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "mockups"))
