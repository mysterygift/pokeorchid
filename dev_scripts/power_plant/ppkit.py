"""Maps as grids of real metatiles, drawn the way the game draws them. Nothing here writes to data/."""
import os, sys, struct, json
sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "rail_tileset"))
from tsio import Pair, Tileset, ROOT
from PIL import Image, ImageDraw

LAY = {l["id"]: l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l.get("id")}


def snake(n):
    import re
    n = n.replace("gTileset_", "")
    n = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", n)
    return n.lower()


def pair(primary, secondary):
    return Pair("primary/" + snake(primary), "secondary/" + snake(secondary))


def load(lid, blob=None):
    l = LAY[lid] if isinstance(lid, str) else lid
    raw = blob or open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()
    w, h = l["width"], l["height"]
    c = struct.unpack("<%dH" % (w * h), raw[:w * h * 2])
    return [list(c[y * w:(y + 1) * w]) for y in range(h)], pair(l["primary_tileset"], l["secondary_tileset"])


def draw(cells, pr, layers=(0, 1)):
    h, w = len(cells), len(cells[0])
    im = Image.new("RGB", (w * 16, h * 16))
    cache = {}
    for y in range(h):
        for x in range(w):
            m = cells[y][x] & 1023
            if m not in cache:
                t = Image.new("RGB", (16, 16))
                try:
                    pr.render_meta(t, m, 0, 0, layers)
                except IndexError:
                    t.paste((255, 0, 255), (0, 0, 16, 16))
                cache[m] = t
            im.paste(cache[m], (x * 16, y * 16))
    return im


def grid(im, step=1, scale=2):
    im = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
    d = ImageDraw.Draw(im)
    for x in range(0, im.width // (16 * scale)):
        d.line([(x * 16 * scale, 0), (x * 16 * scale, im.height)], fill=(0, 0, 0))
        if x % step == 0: d.text((x * 16 * scale + 2, 0), str(x), fill=(255, 0, 0))
    for y in range(0, im.height // (16 * scale)):
        d.line([(0, y * 16 * scale), (im.width, y * 16 * scale)], fill=(0, 0, 0))
        if y % step == 0: d.text((1, y * 16 * scale + 2), str(y), fill=(255, 0, 0))
    return im


def metasheet(pr, ids, cols=16, scale=2, label=True):
    ids = list(ids)
    rows = (len(ids) + cols - 1) // cols
    pad = 10 if label else 0
    im = Image.new("RGB", (cols * (16 * scale + 2), rows * (16 * scale + 2 + pad)), (60, 60, 60))
    d = ImageDraw.Draw(im)
    for i, n in enumerate(ids):
        t = Image.new("RGB", (16, 16), (255, 0, 255))
        try: pr.render_meta(t, n, 0, 0)
        except IndexError: continue
        x, y = i % cols * (16 * scale + 2), i // cols * (16 * scale + 2 + pad)
        im.paste(t.resize((16 * scale, 16 * scale), Image.NEAREST), (x, y + pad))
        if label: d.text((x, y - 1), str(n), fill=(255, 255, 0))
    return im


PREFABS = json.load(open(os.path.join(ROOT, "prefabs.json")))
_pairs = {}


def P(sec, prim="gTileset_General"):
    k = prim, sec
    if k not in _pairs:
        _pairs[k] = pair(prim, sec)
    return _pairs[k]


def prefab(sec, name, n=0):
    """[(dx, dy, metatile, collision, elevation)], tileset"""
    q = [p for p in PREFABS if p["secondary_tileset"] == "gTileset_" + sec and p["name"] == name][n]
    return [(c["x"], c["y"], c["metatile_id"], c["collision"], c["elevation"]) for c in q["metatiles"]], (q["primary_tileset"] or "gTileset_General")


def tile_img(sec, m, prim="gTileset_General", layers=(0, 1)):
    k = prim, sec, m, layers
    if k not in _cache:
        im = Image.new("RGB", (16, 16))
        P("gTileset_" + sec if not sec.startswith("gT") else sec, prim).render_meta(im, m, 0, 0, layers)
        _cache[k] = im
    return _cache[k]


_cache = {}

# which palette the game gives each person (checked against object_event_graphics_info.h)
PEOPLE_PAL = {"maniac": "npc_4", "team_aqua/aqua_member_m": "npc_4", "team_aqua/aqua_member_f": "npc_4", "scientist_2": "npc_1", "worker_f": "npc_green", "nurse": "npc_1", "may/walking": "may", "team_aqua/archie": "npc_1"}
