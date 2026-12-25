"""Dressing for W7's rooms: pieces lifted off the game's own rooms, and the budget of a finished room. Mockups only.

lift(layout, x0, y0, x1, y1, floor): squares x0..x1, y0..y1 of a rendered room, with every pixel that matches the room's plain floor
(the square at `floor`) made clear, so the piece stands on whatever floor it's put on. Its shadows stay in the source floor's shade
until it's recoloured for the game.

budget(im): unique 8 x 8 tiles (flips merged), colours, 8 x 8 tiles with more than 15 colours (clashes: no one palette holds them),
and the 16-colour palettes a greedy packing needs. A first count: a tileset is packed properly when a room is installed."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import layout_view as lv  # noqa: E402
from PIL import Image  # noqa: E402

_rooms = {}


def room(lid):
    if lid not in _rooms:
        _rooms[lid] = lv.render(lid).convert("RGBA")
    return _rooms[lid]


def lift(lid, x0, y0, x1, y1, floor=None, keep_wall=False, wall=None):
    """a piece of a room, its floor keyed out. floor: (x, y) of a plain floor square in that room. keep_wall: leave it all (wall pieces).
    wall: x of a plain column of wall in the same rows, keyed out row by row (pipes and fans lifted off a wall)"""
    im = room(lid)
    out = im.crop((x0 * 16, y0 * 16, (x1 + 1) * 16, (y1 + 1) * 16))
    if wall is not None:
        col = im.crop((wall * 16, y0 * 16, wall * 16 + 16, (y1 + 1) * 16)).load()
        px = out.load()
        for y in range(out.height):
            for x in range(out.width):
                if px[x, y][:3] == col[x % 16, y][:3]:
                    px[x, y] = (0, 0, 0, 0)
        return out
    if floor is None or keep_wall:
        return out
    fx, fy = floor
    f = im.crop((fx * 16, fy * 16, fx * 16 + 16, fy * 16 + 16)).load()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            if px[x, y][:3] == f[x % 16, y % 16][:3]:
                px[x, y] = (0, 0, 0, 0)
    return out


def tone(im, fn):
    """a lifted piece through a room's recolouring (ship_in.worn, ship_rooms.ship_tone), keeping its clear pixels clear"""
    a = im.split()[3]
    rgb = Image.new("RGBA", im.size, (0, 0, 0, 255))
    rgb.alpha_composite(im)
    out = fn(rgb).convert("RGBA")
    out.putalpha(a)
    return out


def at(dst, piece, x, y, dx=0, dy=0):
    dst.alpha_composite(piece, (int(x * 16 + dx), int(y * 16 + dy)))


def keys(im):
    """the set of an image's 8 x 8 tiles, flips merged: union these over a tileset's rooms for its tile count"""
    im = im.convert("RGB")
    out = set()
    for ty in range(0, im.height - 7, 8):
        for tx in range(0, im.width - 7, 8):
            q = im.crop((tx, ty, tx + 8, ty + 8))
            out.add(min(tuple(r.getdata()) for r in (q, q.transpose(Image.FLIP_LEFT_RIGHT), q.transpose(Image.FLIP_TOP_BOTTOM))))
    return out


def budget(im):
    im = im.convert("RGB")
    seen, sets = set(), set()
    clashes = 0
    for ty in range(0, im.height - 7, 8):
        for tx in range(0, im.width - 7, 8):
            q = im.crop((tx, ty, tx + 8, ty + 8))
            data = list(q.getdata())
            vs = [tuple(data)]
            for t in (Image.FLIP_LEFT_RIGHT, Image.FLIP_TOP_BOTTOM):
                vs.append(tuple(q.transpose(t).getdata()))
            k = min(vs)
            if k in seen:
                continue
            seen.add(k)
            c = frozenset(data)
            if len(c) > 15:
                clashes += 1
            else:
                sets.add(c)
    pals = []                                                          # greedy: biggest sets first, into the palette they add least to
    for c in sorted(sets, key=len, reverse=True):
        best = None
        for p in pals:
            n = len(p | c)
            if n <= 15 and (best is None or n < len(best[0] | c)):
                best = (p, pals.index(p))
        if best:
            pals[best[1]] = best[0] | c
        else:
            pals.append(set(c))
    cols = set(im.getdata())
    return {"tiles": len(seen), "colours": len(cols), "clashes": clashes, "palettes": len(pals)}


def line(b):
    return "%d tiles, %d colours, %d palettes, %d clashes" % (b["tiles"], b["colours"], b["palettes"], b["clashes"])
