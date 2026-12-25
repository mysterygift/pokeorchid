"""Shared helpers for the G3 / G4 / G9 mockups (City Hall, Bura library, Ube Silph office).

Reads the repo as the game does: a layout's tileset labels are resolved through src/data/tilesets/headers.h, so
tilesets that borrow another set's tiles or palettes (gTileset_SilphCoTiksi uses the Lab's) render correctly.

    Tilesets(primary_label, secondary_label)  metatile images, tile/palette counting
    Layout(layout_name)                       blockdata as a grid of cells, render(), crop
    Room                                      a mockup room built from (metatile) cells, rendered at 3x
    sprite(name)                              an object-event sprite frame, for scale and NPCs
    check(images)                             unique 8x8 tiles (flips merged), palettes, clashes
"""
import json
import os
import re
import struct

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SCALE = 3

_HEADERS = open(os.path.join(ROOT, "src/data/tilesets/headers.h")).read()
_GRAPHICS = open(os.path.join(ROOT, "src/data/tilesets/graphics.h")).read()
_METAS = open(os.path.join(ROOT, "src/data/tilesets/metatiles.h")).read()


def _header(label):
    m = re.search(r"const struct Tileset %s =\s*\{(.*?)\};" % re.escape(label), _HEADERS, re.S)
    assert m, label
    body = m.group(1)
    f = {k: re.search(r"\.%s = (\w+)" % k, body).group(1) for k in ("tiles", "palettes", "metatiles", "metatileAttributes")}
    f["secondary"] = "TRUE" in re.search(r"\.isSecondary = (\w+)", body).group(1)
    return f


def _tiles_path(sym):
    m = re.search(r"%s\[\] = INC\w+\(\"([^\"]+)\"" % re.escape(sym), _GRAPHICS)
    p = m.group(1)
    p = re.sub(r"\.4bpp(\.lz|\.smol|\.fastSmol)?$", ".png", p)
    if not p.endswith(".png"):
        p = os.path.splitext(p)[0] + ".png"
    return os.path.join(ROOT, p)


def _pal_dir(sym):
    m = re.search(r"%s\[\]\[16\] =\s*\{(.*?)\};" % re.escape(sym), _GRAPHICS, re.S)
    first = re.search(r"\"([^\"]+)\"", m.group(1)).group(1)
    return os.path.join(ROOT, os.path.dirname(first))


def _meta_path(sym):
    m = re.search(r"%s\[\] = INC\w+\(\"([^\"]+)\"" % re.escape(sym), _METAS)
    return os.path.join(ROOT, m.group(1))


def load_pal(path):
    if not os.path.exists(path):
        return [(0, 0, 0)] * 16
    v = open(path).read().split()
    n = int(v[2])
    vals = list(map(int, v[3:3 + n * 3]))
    return [tuple(vals[i * 3:i * 3 + 3]) for i in range(n)] + [(0, 0, 0)] * (16 - n)


class _One:
    def __init__(self, label):
        h = _header(label)
        self.label = label
        self.secondary = h["secondary"]
        im = Image.open(_tiles_path(h["tiles"]))
        self.tiles_png = _tiles_path(h["tiles"])
        px = im.load()
        w, hh = im.size
        self.tiles = []
        for ty in range(hh // 8):
            for tx in range(w // 8):
                self.tiles.append(tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8)))
        pd = _pal_dir(h["palettes"])
        self.pal_dir = pd
        self.pals = [load_pal(os.path.join(pd, "%02d.pal" % i)) for i in range(16)]
        raw = open(_meta_path(h["metatiles"]), "rb").read()
        self.metas = [struct.unpack_from("<8H", raw, i) for i in range(0, len(raw), 16)]


class Tilesets:
    def __init__(self, primary, secondary):
        self.p, self.s = _One(primary), _One(secondary)
        self.pals = self.p.pals[:6] + self.s.pals[6:13] + self.p.pals[13:]
        self._cache = {}

    def tile(self, t):
        if t < 512:
            return self.p.tiles[t] if t < len(self.p.tiles) else None
        t -= 512
        return self.s.tiles[t] if t < len(self.s.tiles) else None

    def meta(self, mid):
        if mid < 512:
            return self.p.metas[mid] if mid < len(self.p.metas) else None
        return self.s.metas[mid - 512] if mid - 512 < len(self.s.metas) else None

    def metatile(self, mid, layers=(0, 1)):
        key = (mid, layers)
        if key in self._cache:
            return self._cache[key]
        im = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
        m = self.meta(mid)
        if m:
            px = im.load()
            for li, layer in enumerate(layers):
                for q in range(4):
                    e = m[layer * 4 + q]
                    tile = self.tile(e & 0x3FF)
                    if tile is None:
                        continue
                    hf, vf, pal = e >> 10 & 1, e >> 11 & 1, e >> 12
                    ox, oy = (q & 1) * 8, (q >> 1) * 8
                    for y in range(8):
                        for x in range(8):
                            c = tile[7 - y if vf else y][7 - x if hf else x]
                            if c == 0 and (li > 0 or len(layers) == 1 and layer == 1):
                                continue
                            px[ox + x, oy + y] = self.pals[pal][c] + (255,)
        self._cache[key] = im
        return im

    def sheet(self, ids, cols=8, scale=2, label=True):
        ids = list(ids)
        rows = (len(ids) + cols - 1) // cols
        cw = 16 * scale + (34 if label else 2)
        im = Image.new("RGB", (cols * cw, rows * (16 * scale + 2)), (40, 40, 40))
        dr = ImageDraw.Draw(im)
        for n, mid in enumerate(ids):
            x, y = (n % cols) * cw, (n // cols) * (16 * scale + 2)
            im.paste(self.metatile(mid).resize((16 * scale, 16 * scale), Image.NEAREST), (x, y))
            if label:
                dr.text((x + 16 * scale + 2, y + 4), "%03X" % mid, fill=(255, 255, 255))
        return im


_LAYOUTS = None


def layouts():
    global _LAYOUTS
    if _LAYOUTS is None:
        _LAYOUTS = {l["name"]: l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
                    if "name" in l}
    return _LAYOUTS


class Layout:
    def __init__(self, name):
        l = layouts()[name if name.endswith("_Layout") else name + "_Layout"]
        self.l = l
        self.w, self.h = l["width"], l["height"]
        self.ts = Tilesets(l["primary_tileset"], l["secondary_tileset"])
        raw = open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()
        b = struct.unpack("<%dH" % (self.w * self.h), raw)
        self.cells = [list(b[y * self.w:(y + 1) * self.w]) for y in range(self.h)]

    def mid(self, x, y):
        return self.cells[y][x] & 0x3FF

    def render(self, x0=0, y0=0, x1=None, y1=None, grid=False):
        x1 = self.w if x1 is None else x1
        y1 = self.h if y1 is None else y1
        im = Image.new("RGBA", ((x1 - x0) * 16, (y1 - y0) * 16), (0, 0, 0, 255))
        for y in range(y0, y1):
            for x in range(x0, x1):
                im.alpha_composite(self.ts.metatile(self.mid(x, y)), ((x - x0) * 16, (y - y0) * 16))
        return im


# ----------------------------------------------------------------------------------------------- sprites
def sprite(path, frame=0, w=16, h=32, pal=None):
    """A frame of an overworld sprite PNG (indexed; index 0 transparent)."""
    p = path if os.path.isabs(path) else os.path.join(ROOT, path)
    im = Image.open(p)
    if pal:
        im.putpalette(sum((list(c) for c in pal), []))
    fr = im.crop((frame * w, 0, frame * w + w, h))
    rgba = fr.convert("RGBA")
    a = rgba.load()
    src = fr.load()
    for y in range(h):
        for x in range(w):
            if src[x, y] == 0:
                a[x, y] = (0, 0, 0, 0)
    return rgba


def player(frame=0):
    """Brendan (walking set), frame 0 = facing south, 1 = north, 2 = west."""
    return sprite("graphics/object_events/pics/people/brendan/walking.png", frame)


def npc(name, frame=0, w=16, h=32):
    return sprite("graphics/object_events/pics/people/%s.png" % name, frame, w, h)


# ----------------------------------------------------------------------------------------------- checking
def _tile_key(t):
    rows = [tuple(r) for r in t]
    cand = [tuple(rows), tuple(r[::-1] for r in rows), tuple(rows[::-1]), tuple(r[::-1] for r in rows[::-1])]
    return min(cand)


def count_tiles(ts, mids):
    """Unique non-blank 8x8 tiles and palettes across a set of metatile ids (existing art)."""
    tiles, pals = set(), set()
    for mid in mids:
        m = ts.meta(mid)
        if not m:
            continue
        for e in m:
            t = ts.tile(e & 0x3FF)
            if t and any(any(r) for r in t):
                tiles.add((e & 0x3FF))
                pals.add(e >> 12)
    return tiles, pals


def check_rgba(im, palettes):
    """Quantise a new drawing (RGBA, 1x) into 8x8 tiles against a list of 16-colour palettes.

    Returns (unique tiles, palettes used, clashes, colours outside every palette). A clash is an 8x8 tile whose opaque
    colours fit no single palette.
    """
    px = im.load()
    W, H = im.size
    uniq, used, clashes, stray = set(), set(), 0, set()
    pal_sets = [set(p[1:]) for p in palettes]
    for ty in range(0, H, 8):
        for tx in range(0, W, 8):
            cols = set()
            for y in range(ty, min(ty + 8, H)):
                for x in range(tx, min(tx + 8, W)):
                    r, g, b, a = px[x, y]
                    if a:
                        cols.add((r, g, b))
            if not cols:
                continue
            fit = [i for i, s in enumerate(pal_sets) if cols <= s]
            if not fit:
                clashes += 1
                allc = set().union(*pal_sets)
                stray |= cols - allc
                continue
            pi = fit[0]
            used.add(pi)
            pal = palettes[pi]
            t = []
            for y in range(ty, ty + 8):
                row = []
                for x in range(tx, tx + 8):
                    if x < W and y < H and px[x, y][3]:
                        row.append(pal.index(px[x, y][:3], 1) if px[x, y][:3] in pal[1:] else 0)
                    else:
                        row.append(0)
                t.append(row)
            uniq.add((pi, _tile_key(t)))
    return uniq, used, clashes, stray


def free_tiles(ts_one, mids_used=None):
    """Tiles in a secondary set that are blank (a rough upper bound on room; callers say how they counted)."""
    blank = sum(1 for t in ts_one.tiles if not any(any(r) for r in t))
    return len(ts_one.tiles), blank


# ----------------------------------------------------------------------------------------------- sheets
def font(size=12):
    for f in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(f):
            return ImageFont.truetype(f, size)
    return ImageFont.load_default()


def up(im, s=SCALE):
    return im.resize((im.width * s, im.height * s), Image.NEAREST)


def compose(panels, title, notes, out, cols=None, bg=(32, 34, 40)):
    """panels: list of (caption, image). Lays them out in a row (wrapping at cols) with a title and notes."""
    f1, f2, f3 = font(22), font(15), font(14)
    cols = cols or len(panels)
    rows = [panels[i:i + cols] for i in range(0, len(panels), cols)]
    pad = 20
    widths = [sum(p[1].width for p in r) + pad * (len(r) + 1) for r in rows]
    heights = [max(p[1].height for p in r) + 30 for r in rows]
    W = max(max(widths), 900)
    dr0 = ImageDraw.Draw(Image.new("RGB", (1, 1)))
    wrapped = []
    for n in notes:
        line = ""
        for word in n.split(" "):
            t = line + " " + word if line else word
            if dr0.textlength(t, font=f3) > W - 2 * pad and line:
                wrapped.append(line)
                line = "    " + word
            else:
                line = t
        wrapped.append(line)
    notes = wrapped
    note_h = 20 * len(notes) + 10
    H = 50 + sum(heights) + pad * len(rows) + note_h + 10
    sheet = Image.new("RGB", (W, H), bg)
    dr = ImageDraw.Draw(sheet)
    dr.text((pad, 14), title, fill=(255, 255, 255), font=f1)
    y = 50
    for r, h in zip(rows, heights):
        x = pad
        for cap, im in r:
            dr.text((x, y), cap, fill=(240, 220, 160), font=f2)
            sheet.paste(im.convert("RGB"), (x, y + 24))
            x += im.width + pad
        y += h + pad
    for n in notes:
        dr.text((pad, y), n, fill=(215, 215, 215), font=f3)
        y += 20
    sheet.save(out)
    return sheet


def secondary_room(sec_label, primary_label="gTileset_General"):
    """How much room a secondary has: tiles its metatiles use, tiles free (not used, not 496-511, which outdoor
    secondaries keep for opening doors), metatile ids free (all eight entries zero), and palettes 6-12 that are blank."""
    ts = Tilesets(primary_label, sec_label)
    used = set()
    for m in ts.s.metas:
        for e in m:
            t = e & 0x3FF
            if t >= 512:
                used.add(t - 512)
    n_tiles = len(ts.s.tiles)
    free = [t for t in range(1, 496) if t not in used]
    free_meta = sum(1 for m in ts.s.metas if not any(m)) + (512 - len(ts.s.metas))
    blank_pals = [i for i in range(6, 13) if all(c == (0, 0, 0) for c in ts.s.pals[i][1:]) or len(set(ts.s.pals[i][1:])) <= 1]
    return dict(tiles_in_png=n_tiles, used=len(used), free=len(free), free_meta=free_meta, blank_pals=blank_pals)


class OldLayout(Layout):
    """A vanilla layout Orchid deleted, read from git history (its tilesets are still in the project)."""

    def __init__(self, path, w, h, primary, secondary, commit="1d1d50b3a2^"):
        import subprocess
        raw = subprocess.run(["git", "-C", ROOT, "show", "%s:%s" % (commit, path)], capture_output=True, check=True).stdout
        self.w, self.h = w, h
        self.ts = Tilesets(primary, secondary)
        self.l = dict(name=path, primary_tileset=primary, secondary_tileset=secondary)
        b = struct.unpack("<%dH" % (w * h), raw[:w * h * 2])
        self.cells = [list(b[y * w:(y + 1) * w]) for y in range(h)]


# ----------------------------------------------------------------------------------------------- budgets
def _tiles_of(im):
    """8x8 RGB tiles of an RGBA image (fully transparent tiles skipped): {(tx, ty): tuple of rows}."""
    px = im.load()
    out = {}
    for ty in range(0, im.height, 8):
        for tx in range(0, im.width, 8):
            rows = tuple(tuple(px[x, y][:3] if px[x, y][3] else None for x in range(tx, tx + 8)) for y in range(ty, ty + 8))
            if any(c is not None for r in rows for c in r):
                out[(tx // 8, ty // 8)] = rows
    return out


def _flipkey(rows):
    c = [rows, tuple(r[::-1] for r in rows), rows[::-1], tuple(r[::-1] for r in rows[::-1])]
    return min(c, key=repr)


def known_tiles(ts):
    """Every tile the pair can already draw, as RGB pixels in each palette it is used with (so a copied piece that
    matches an existing tile costs nothing)."""
    known = set()
    metas = list(ts.p.metas) + list(ts.s.metas)
    for m in metas:
        for e in m:
            t = ts.tile(e & 0x3FF)
            if t is None:
                continue
            pal = ts.pals[e >> 12]
            rows = tuple(tuple(pal[c] if c else None for c in r) for r in t)
            known.add(_flipkey(rows))
    return known


def budget(im, ts=None, free_slots=(), extra_known=None):
    """Cost of a drawing (RGBA, 1x, aligned to the 8 px grid) in a target pair.

    New tiles: 8x8 tiles not already drawable by `ts` (flips merged). Each new tile must fit one palette: an existing
    one of `ts` (0-12), or a palette built in one of `free_slots` (colour sets packed greedily, 15 colours each).
    Returns dict(new_tiles, fit_existing, new_palettes, clashes, colours)."""
    known = known_tiles(ts) if ts is not None else set()
    if extra_known:
        known |= extra_known
    pals = [set(p[1:]) for p in ts.pals[:13]] if ts is not None else []
    new = {}
    for pos, rows in _tiles_of(im).items():
        k = _flipkey(rows)
        if k in known:
            continue
        new[k] = rows
    fit_existing, needs = 0, []
    for k, rows in new.items():
        cols = {c for r in rows for c in r if c is not None}
        if any(cols <= p for p in pals if p):
            fit_existing += 1
        else:
            needs.append(cols)
    # pack the rest into free slots: biggest colour sets first
    packs = []
    clashes = 0
    for cols in sorted(needs, key=len, reverse=True):
        if len(cols) > 15:
            clashes += 1
            continue
        for p in packs:
            if len(p | cols) <= 15:
                p |= cols
                break
        else:
            packs.append(set(cols))
    if len(packs) > len(free_slots):
        clashes += sum(1 for cols in needs if not any(cols <= p for p in packs[:len(free_slots)]))
    return dict(new_tiles=len(new), fit_existing=fit_existing, new_palettes=len(packs), clashes=clashes,
                packs=packs)


def room_budget(im, primary_ts=None, slots=7):
    """A room drawn for a new secondary: every tile counts, colours packed into `slots` palettes (6-12), or the
    primary's 0-5 when a tile fits one of them."""
    tiles = {}
    for pos, rows in _tiles_of(im).items():
        tiles.setdefault(_flipkey(rows), rows)
    prim = [set(p[1:]) for p in primary_ts.pals[:6]] if primary_ts else []
    needs = []
    for rows in tiles.values():
        cols = {c for r in rows for c in r if c is not None}
        if not any(cols <= p for p in prim):
            needs.append(cols)
    packs, clashes = [], 0
    for cols in sorted(needs, key=len, reverse=True):
        if len(cols) > 15:
            clashes += 1
            continue
        best = None
        for p in packs:
            if len(p | cols) <= 15 and (best is None or len(p | cols) - len(p) < len(best | cols) - len(best)):
                best = p
        if best is not None:
            best |= cols
        else:
            packs.append(set(cols))
    over = max(0, len(packs) - slots)
    return dict(tiles=len(tiles), palettes=len(packs), over=over, clashes=clashes)


# ----------------------------------------------------------------------------------------------- scenes
class Scene:
    """A map region at 1x (RGBA) with sprites placed on cells, then scaled up."""

    def __init__(self, im):
        self.im = im.copy()

    def put(self, spr, cx, cy, dy=0):
        """Stand a 16x32 sprite on cell (cx, cy): its feet on the cell, its head on the cell above."""
        self.im.alpha_composite(spr, (int(cx * 16), int(cy * 16 - (spr.height - 16)) + dy))
        return self

    def label(self, text, cx, cy, s=SCALE, col=(255, 255, 160)):
        self.labels = getattr(self, "labels", []) + [(text, cx, cy, col)]
        return self

    def out(self, s=SCALE):
        im = up(self.im, s)
        d = ImageDraw.Draw(im)
        f = font(13)
        for text, cx, cy, col in getattr(self, "labels", []):
            x, y = int(cx * 16 * s), int(cy * 16 * s)
            w = d.textlength(text, font=f)
            d.rectangle([x - 2, y - 1, x + w + 3, y + 16], fill=(20, 20, 30))
            d.text((x, y), text, fill=col, font=f)
        return im


def paste_cells(dst, src, sx0, sy0, sx1, sy1, dx, dy):
    """Copy a rectangle of cells (metatile values) from one layout grid to another, in place."""
    for y in range(sy0, sy1):
        for x in range(sx0, sx1):
            dst[dy + y - sy0][dx + x - sx0] = src[y][x]


# ----------------------------------------------------------------------------------------------- rooms
_SETS = {}


def tset(secondary, primary="gTileset_Building"):
    k = (primary, secondary)
    if k not in _SETS:
        _SETS[k] = Tilesets(primary, secondary)
    return _SETS[k]


def facing(name, d):
    """An NPC frame: d in 'S', 'N', 'W', 'E' (east is the west frame flipped)."""
    f = {"S": 0, "N": 1, "W": 2, "E": 2}[d]
    s = npc(name, f) if name != "player" else player(f)
    return s.transpose(Image.FLIP_LEFT_RIGHT) if d == "E" else s


class Room:
    """A mockup room for a new secondary built from pieces of several tilesets.

    floor(src, mid, box)         fill a box with one metatile
    put(src, mid, x, y, key)     a piece; with key (a metatile id of the same set, or a list per cell), the pixels it
                                 shares with that floor or wall are dropped so the piece stands on this room's floor
    block(src, layout_cells, x, y, key)  a rectangle of ids (rows)
    art(im, x, y)                new art (RGBA) at a cell
    """

    def __init__(self, w, h):
        self.w, self.h = w, h
        self.base = Image.new("RGBA", (w * 16, h * 16), (0, 0, 0, 255))
        self.layer = Image.new("RGBA", (w * 16, h * 16), (0, 0, 0, 0))
        self.vanilla = set()
        self.sprites = []
        self.labels = []
        self.blocked = set()

    def _cell(self, src, mid):
        return tset(*src).metatile(mid) if isinstance(src, tuple) else tset(src).metatile(mid)

    def floor(self, src, mid, box):
        x0, y0, x1, y1 = box
        for y in range(y0, y1):
            for x in range(x0, x1):
                self.im.paste(self._cell(src, mid), (x * 16, y * 16))
        return self

    snap_pool = None      # colours every piece from another set is remapped onto (None: keep its own)
    home = None           # the set whose colours are the room's own

    def put(self, src, mid, x, y, key=None, by_colour=False):
        cell = self._cell(src, mid).copy()
        if key is not None:
            keys = key if isinstance(key, (list, tuple)) else [key]
            a = cell.load()
            if by_colour:
                drop = set()
                for k in keys:
                    drop |= {c for c in self._cell(src, k).getdata() if c[3]}
                for yy in range(16):
                    for xx in range(16):
                        if a[xx, yy] in drop:
                            a[xx, yy] = (0, 0, 0, 0)
            else:
                b = self._cell(src, keys[0]).load()
                for yy in range(16):
                    for xx in range(16):
                        if a[xx, yy] == b[xx, yy]:
                            a[xx, yy] = (0, 0, 0, 0)
        if self.snap_pool and src != self.home:
            cell = snap(cell, self.snap_pool)
        self._place(cell, x, y, piece=(src != self.home or key is not None), src=src, mid=mid)
        return self

    @property
    def im(self):
        out = self.base.copy()
        out.alpha_composite(self.layer)
        return out

    def _place(self, cell, x, y, piece, src=None, mid=None):
        pos = (int(x * 16), int(y * 16))
        if piece:
            self.layer.alpha_composite(cell, pos)
        else:
            self.vanilla.add((src, mid))
            self.base.paste(cell, pos)
            # a whole vanilla cell replaces any piece drawn there before
            self.layer.paste(Image.new("RGBA", (16, 16), (0, 0, 0, 0)), pos)

    def block(self, src, rows, x, y, key=None):
        for j, row in enumerate(rows):
            for i, mid in enumerate(row):
                if mid is None:
                    continue
                k = key[j][i] if isinstance(key, list) else key
                self.put(src, mid, x + i, y + j, k)
        return self

    def art(self, im, x, y, under=None):
        """New art at a cell. `under`: what it was drawn on (the wall), left out of the piece layer that is counted."""
        piece = im.copy()
        if under is not None:
            a, b = piece.load(), under.load()
            for yy in range(min(piece.height, under.height)):
                for xx in range(min(piece.width, under.width)):
                    if a[xx, yy] == b[xx, yy]:
                        a[xx, yy] = (0, 0, 0, 0)
        pos = (int(x * 16), int(y * 16))
        if under is None:
            self.base.alpha_composite(im, pos)  # drawn whole: counted with the pieces below
        self.layer.alpha_composite(piece, pos)
        return self

    def floor(self, src, mid, box):  # noqa: F811
        x0, y0, x1, y1 = box
        for y in range(y0, y1):
            for x in range(x0, x1):
                self._place(self._cell(src, mid), x, y, piece=False, src=src, mid=mid)
        return self

    def obj(self, im, x, y):
        """An object event's picture (an item, a card): drawn over everything, never counted as tiles."""
        self.sprites.append((im, x, y + 1))
        return self

    def npc(self, name, x, y, d="S"):
        self.sprites.append((facing(name, d), x, y))
        return self

    def label(self, text, x, y):
        self.labels.append((text, x, y))
        return self

    def tiles_image(self):
        return self.im

    def render(self, s=SCALE, labels=True):
        im = self.im.copy()
        for spr, x, y in sorted(self.sprites, key=lambda t: t[2]):
            im.alpha_composite(spr, (int(x * 16), int(y * 16 - 16)))
        im = up(im, s)
        if labels:
            d = ImageDraw.Draw(im)
            f = font(13)
            for text, x, y in self.labels:
                px, py = int(x * 16 * s), int(y * 16 * s)
                w = d.textlength(text, font=f)
                d.rectangle([px - 2, py - 1, px + w + 3, py + 16], fill=(20, 20, 30))
                d.text((px, py), text, fill=(255, 240, 150), font=f)
        return im


def pack_palettes(colour_sets, limit=15):
    """Group colour sets into as few palettes of `limit` colours as it can: drop sets inside others, then keep merging
    the two groups whose union is smallest (ties: most shared colours) while it fits."""
    sets = sorted({frozenset(c) for c in colour_sets}, key=len, reverse=True)
    groups = []
    for s in sets:
        if any(s <= g for g in groups):
            continue
        groups.append(set(s))
    clashes = sum(1 for g in groups if len(g) > limit)
    groups = [g for g in groups if len(g) <= limit]
    while True:
        best = None
        for i in range(len(groups)):
            for j in range(i + 1, len(groups)):
                u = len(groups[i] | groups[j])
                if u <= limit:
                    key = (u - max(len(groups[i]), len(groups[j])), -len(groups[i] & groups[j]))
                    if best is None or key < best[0]:
                        best = (key, i, j)
        if best is None:
            break
        _, i, j = best
        groups[i] |= groups[j]
        del groups[j]
    return groups, clashes


def room_budget(im, primary_ts=None, slots=7):  # noqa: F811  (the better packer replaces the greedy one above)
    tiles = {}
    for pos, rows in _tiles_of(im).items():
        tiles.setdefault(_flipkey(rows), rows)
    prim = [set(p[1:]) for p in primary_ts.pals[:6]] if primary_ts else []
    needs = []
    for rows in tiles.values():
        cols = {c for r in rows for c in r if c is not None}
        if not any(cols <= p for p in prim):
            needs.append(cols)
    groups, clashes = pack_palettes(needs)
    return dict(tiles=len(tiles), palettes=len(groups), over=max(0, len(groups) - slots), clashes=clashes,
                colours=len(set().union(*needs)) if needs else 0)


def snap(im, pool):
    """Remap every colour of a piece 1:1 onto the nearest colour of a pool (another set's vanilla palettes), so the
    piece's shading stays and it adds no colours."""
    out = im.copy()
    px = out.load()
    cache = {}
    for y in range(out.height):
        for x in range(out.width):
            c = px[x, y]
            if not c[3]:
                continue
            if c[:3] not in cache:
                cache[c[:3]] = min(pool, key=lambda p: (p[0] - c[0]) ** 2 * 3 + (p[1] - c[1]) ** 2 * 4 + (p[2] - c[2]) ** 2 * 2)
            px[x, y] = cache[c[:3]] + (255,)
    return out


def pool_of(secondary, pals, primary="gTileset_Building"):
    ts = tset(secondary, primary)
    out = []
    for p in pals:
        for c in ts.pals[p][1:]:
            if c not in out and c != (0, 0, 0):
                out.append(c)
    return out


SIGN_FONT = {}


def sign_letters():
    """The invented alphabet, 5x7 (dev_scripts/gateways/sign_font.txt)."""
    if not SIGN_FONT:
        cur = None
        for line in open(os.path.join(ROOT, "dev_scripts/gateways/sign_font.txt")):
            line = line.rstrip("\n")
            if line.startswith("//") or not line:
                continue
            if line.startswith(":"):
                cur = line[1:]
                SIGN_FONT[cur] = []
            elif cur:
                SIGN_FONT[cur].append(line)
    return SIGN_FONT


def room_budget(im, primary_ts=None, slots=7, base=None):  # noqa: F811
    """A new secondary's cost for a drawing. `base`: palettes the set keeps as they are (lists of colours, e.g. the
    Lilycove Museum's 6-9); a tile that fits one of them, or a primary palette, needs nothing more. The other tiles'
    colours are packed into the slots left (7 - len(base))."""
    tiles = {}
    for pos, rows in _tiles_of(im).items():
        tiles.setdefault(_flipkey(rows), rows)
    keep = [set(p) for p in (base or [])]
    prim = [set(p[1:]) for p in primary_ts.pals[:6]] if primary_ts else []
    needs = []
    for rows in tiles.values():
        cols = {c for r in rows for c in r if c is not None}
        if not any(cols <= p for p in prim + keep):
            needs.append(cols)
    groups, clashes = pack_palettes(needs)
    # a leftover group may still be merged into a kept palette that has room
    for g in list(groups):
        for k in keep:
            if len(k | g) <= 15:
                k |= g
                groups.remove(g)
                break
    used = len(keep) + len(groups)
    return dict(tiles=len(tiles), palettes=used, over=max(0, used - slots), clashes=clashes + max(0, used - slots),
                fit_kept=len(tiles) - len(needs))


def fit_tiles(im, palettes, keep_prim=None):
    """Make every 8x8 tile use one palette: a tile whose colours fit a palette (or a primary palette in keep_prim)
    stays; any other is remapped onto the palette that changes it least. Returns (image, number of tiles remapped)."""
    out = im.copy()
    px = out.load()
    pals = [list(p) for p in palettes]
    prim = [set(p[1:]) for p in (keep_prim or [])]
    moved = 0
    for ty in range(0, out.height, 8):
        for tx in range(0, out.width, 8):
            cols = {px[x, y][:3] for y in range(ty, ty + 8) for x in range(tx, tx + 8) if px[x, y][3]}
            if not cols or any(cols <= set(p) for p in pals) or any(cols <= p for p in prim):
                continue

            def cost(p):
                return sum(min(sum((a - b) ** 2 for a, b in zip(c, q)) for q in p) for c in cols)
            best = min(pals, key=cost)
            m = {c: min(best, key=lambda q: sum((a - b) ** 2 for a, b in zip(c, q))) for c in cols}
            for y in range(ty, ty + 8):
                for x in range(tx, tx + 8):
                    if px[x, y][3]:
                        px[x, y] = m[px[x, y][:3]] + (255,)
            moved += any(m[c] != c for c in cols)
    return out, moved


def vanilla_tiles(pairs_mids):
    """The 8x8 tiles (by source tileset and tile number) that a set of whole vanilla cells use."""
    out = set()
    for src, mid in pairs_mids:
        ts = tset(*src) if isinstance(src, tuple) else tset(src)
        m = ts.meta(mid)
        for e in m or ():
            t = e & 0x3FF
            tile = ts.tile(t)
            if tile and any(any(r) for r in tile):
                out.add((src if t >= 512 else "primary", t))
    return out


def set_budget(rooms, home, keep, primary_ts, slots=7, fit=True):
    """The cost of a new secondary holding `rooms`: the vanilla cells' own tiles, plus every borrowed or new piece in
    the top layer over them. Pieces are first made to use one kept palette per tile (fit_tiles); what still doesn't fit
    goes into the slots left. Returns dict(tiles, vanilla, pieces, palettes, clashes, remapped)."""
    base = [[c for c in tset(home).pals[p][1:] if c != (0, 0, 0)] for p in keep]
    van = set()
    piece_tiles = {}
    needs = []
    remapped = 0
    for r in rooms:
        van |= {t for t in vanilla_tiles(r.vanilla) if t[0] != "primary"}
        if fit:
            r.layer, n = fit_tiles(r.layer, base, keep_prim=primary_ts.pals[:6])
            remapped += n
        # redraw the shown room from the fitted layer so the sheet shows exactly what would be installed
        for pos, rows in _tiles_of(r.layer).items():
            k = _flipkey(rows)
            if k not in piece_tiles:
                piece_tiles[k] = rows
    prim = [set(p[1:]) for p in primary_ts.pals[:6]]
    kept = [set(b) for b in base]
    for rows in piece_tiles.values():
        cols = {c for row in rows for c in row if c is not None}
        if not any(cols <= p for p in kept + prim):
            needs.append(cols)
    groups, clashes = pack_palettes(needs)
    used = len(keep) + len(groups)
    return dict(tiles=len(van) + len(piece_tiles), vanilla=len(van), pieces=len(piece_tiles), palettes=used,
                clashes=clashes + max(0, used - slots), remapped=remapped)


def redraw_from_layer(r):
    """After fit_tiles changed the piece layer, put it back over the room's vanilla cells."""
    pass
