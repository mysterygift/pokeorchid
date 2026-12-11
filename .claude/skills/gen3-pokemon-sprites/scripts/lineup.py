#!/usr/bin/env python3
"""One review sheet for a batch of designs: per species front and back (2x), shiny and party
icon (1x, labelled), name,
types, line position, BST and stat bars, grouped under a heading per folder.

    .venv/bin/python .claude/skills/gen3-pokemon-sprites/scripts/lineup.py OUT.png DIR [DIR ...]

Each DIR is either a design dir (has species.json) or a folder of design dirs (one group).
Pass --vanilla a,b,c to add a reference row of vanilla sprites at the same scale.
"""
import argparse
import json
import os

from PIL import Image, ImageDraw

from corpus import GFX, load_pal, pixels

CARD_W, CARD_H = 404, 196
BG, CARD = (232, 232, 222), (250, 250, 244)
TYPE_COL = {
    "NORMAL": (168, 168, 120), "FIRE": (240, 128, 48), "WATER": (104, 144, 240), "GRASS": (120, 200, 80),
    "ELECTRIC": (248, 208, 48), "ICE": (152, 216, 216), "FIGHTING": (192, 48, 40), "POISON": (160, 64, 160),
    "GROUND": (224, 192, 104), "FLYING": (168, 144, 240), "PSYCHIC": (248, 88, 136), "BUG": (168, 184, 32),
    "ROCK": (184, 160, 56), "GHOST": (112, 88, 152), "DRAGON": (112, 56, 248), "DARK": (112, 88, 72),
    "STEEL": (184, 184, 208), "FAIRY": (238, 153, 172),
}
STATS = ("hp", "atk", "def", "spa", "spd", "spe")


def sprite(path, pal, scale=2):
    im = Image.open(path)
    data = pixels(im)[:64 * 64]
    out = Image.new("RGBA", (64, 64))
    out.putdata([(pal[v] + (255,)) if v else (0, 0, 0, 0) for v in data])
    return out.resize((64 * scale, 64 * scale), Image.NEAREST)


def card(d):
    m = json.load(open(os.path.join(d, "species.json")))
    pal = load_pal(os.path.join(d, "normal.pal"))
    spal = load_pal(os.path.join(d, "shiny.pal"))
    im = Image.new("RGB", (CARD_W, CARD_H), CARD)
    dr = ImageDraw.Draw(im)
    f = sprite(os.path.join(d, "front.png"), pal)
    b = sprite(os.path.join(d, "back.png"), pal)
    s = sprite(os.path.join(d, "front.png"), spal, 1)
    im.paste(f, (4, 22), f)
    im.paste(b, (136, 22), b)
    im.paste(s, (CARD_W - 68, 30), s)
    dr.text((CARD_W - 66, 20), "shiny", fill=(120, 120, 120))
    ip = os.path.join(d, "icon.png")
    if os.path.exists(ip):                     # party icon, first frame, at 1x on its palette
        raw = Image.open(ip).crop((0, 0, 32, 32))
        ic = raw.convert("RGBA")
        ic.putdata([(c if v else (0, 0, 0, 0)) for c, v in zip(pixels(ic), pixels(raw))])
        im.paste(ic, (CARD_W - 52, 104), ic)
        dr.text((CARD_W - 60, 94), "icon", fill=(120, 120, 120))
    dr.text((6, 4), m.get("name", "?"), fill=(20, 20, 20))
    x = 110
    for t in m.get("types", []):
        dr.rectangle([x, 3, x + 58, 15], fill=TYPE_COL.get(t, (150, 150, 150)))
        dr.text((x + 4, 4), t[:8], fill=(255, 255, 255))
        x += 62
    chain, stage = m.get("chain", 1), m.get("stage", 0)
    line = "single" if chain == 1 else "stage %d/%d" % (stage + 1, chain)
    evo = m.get("evolves")
    if evo:
        line += " -> %s%s" % (evo.get("to"), (" Lv%s" % evo["level"]) if evo.get("level") else "")
    dr.text((240, 4), line[:30], fill=(80, 80, 80))
    st = m.get("stats") or {}
    bst = sum(st.get(k, 0) for k in STATS)
    y = 156
    dr.text((6, y), "BST %d" % bst, fill=(40, 40, 40))
    for i, k in enumerate(STATS):
        v = st.get(k, 0)
        x0 = 60 + i * 56
        dr.text((x0, y), "%s %d" % (k, v), fill=(60, 60, 60))
        dr.rectangle([x0, y + 13, x0 + min(52, int(v / 160 * 52)), y + 16],
                     fill=(96, 176, 96) if v < 90 else (232, 160, 48))
    where = m.get("maps") or []
    lv = m.get("levels")
    txt = ", ".join(where)[:52] + ("  Lv %s-%s" % tuple(lv[:2]) if isinstance(lv, list) and len(lv) >= 2 else "")
    dr.text((6, 180), txt, fill=(90, 90, 90))
    return im


def groups(dirs):
    out = []
    for d in dirs:
        if os.path.exists(os.path.join(d, "species.json")):
            g = os.path.basename(os.path.dirname(d.rstrip("/")))
            if out and out[-1][0] == g:          # consecutive dirs in one folder share a row
                out[-1][1].append(d)
            else:
                out.append((g, [d]))
        else:
            kids = sorted(os.path.join(d, k) for k in os.listdir(d)
                          if os.path.exists(os.path.join(d, k, "species.json")))

            def order(k):
                m = json.load(open(os.path.join(k, "species.json")))
                return (m.get("chain", 1) == 1, m.get("stage", 0), m.get("name", ""))
            out.append((os.path.basename(d.rstrip("/")), sorted(kids, key=order)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("dirs", nargs="+")
    ap.add_argument("--cols", type=int, default=3)
    a = ap.parse_args()
    gs = [(g, ds) for g, ds in groups(a.dirs) if ds]
    rows = sum((len(ds) + a.cols - 1) // a.cols for _, ds in gs)
    W = a.cols * (CARD_W + 8) + 8
    H = rows * (CARD_H + 8) + len(gs) * 26 + 8
    sheet = Image.new("RGB", (W, H), BG)
    dr = ImageDraw.Draw(sheet)
    y = 8
    for g, ds in gs:
        dr.text((10, y + 6), g.replace("_", " ").upper(), fill=(30, 30, 30))
        y += 26
        for i, d in enumerate(ds):
            sheet.paste(card(d), (8 + (i % a.cols) * (CARD_W + 8), y + (i // a.cols) * (CARD_H + 8)))
        y += ((len(ds) + a.cols - 1) // a.cols) * (CARD_H + 8)
    sheet.save(a.out)
    print(a.out)


if __name__ == "__main__":
    main()
