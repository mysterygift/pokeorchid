#!/usr/bin/env python3
"""Z7: install the owner's street lamps, night lights and cones (picked 2026-12-26 from mockups_v1).

    install.py TREE [--write]     (TREE: a worktree / checkout root; dry run without --write)

What the owner picked: the V1 overhanging lamps on the Tosa Port jetty and in Timah City (T double left out);
Rustboro's lamp in the Safari greens at the Night Safari; Ube, Juran and Holon keep their Rustboro-style lamps but
light up at night; the supplied cone in V1 colours (General palette 1, salmon) in place of every cone.

Reads every file as it is on disk and changes only lamp and cone pieces, so it is safe after Porymap edits. It is
NOT idempotent for the map edits (lamp feet move a row): run it once, on a tree that still has the old lamps; it
stops if the old lamps are gone.
"""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock as M  # noqa: E402
import pieces as P  # noqa: E402
import ts  # noqa: E402
from tsedit import Ed, merge_duplicates, free_blocks  # noqa: E402

LAYER_NORMAL, LAYER_COVERED = 0, 1
LOG = []


def log(s):
    LOG.append(s)
    print(s)


# --------------------------------------------------------------------------------------------------------- compose

def compose(ed, prim, ground, grid, lamp_pal):
    """A new metatile: `ground` (8 entries) with `grid` (16x16 of None / SHADOW / slot index in lamp_pal) on top.

    Per quadrant: the lamp goes in the top layer. If the ground's top layer already has a tile there, it is flattened
    into the bottom tile when both share a palette, or re-indexed into the lamp palette when its colours exist there.
    Shadows darken whatever is drawn under them, in that tile's own palette.
    """
    out = list(ground)
    for q in range(4):
        qx, qy = (q % 2) * 8, (q // 2) * 8
        lam = [grid[qy + y][qx + x] for y in range(8) for x in range(8)]
        if all(v is None for v in lam):
            continue
        be, te = ground[q], ground[4 + q]
        bpx, bpal = list(ed.tile_pixels(be, prim)), be >> 12
        b_orig = list(bpx)
        tpx, tpal = (list(ed.tile_pixels(te, prim)), te >> 12) if te & 0x3FF else ([0] * 64, None)
        top_used = any(tpx)
        lamp_q_pal = lamp_pal
        # make room in the top layer
        if top_used and tpal == bpal:
            bpx = [t if t else b for b, t in zip(bpx, tpx)]
            tpx, top_used = [0] * 64, False
        elif top_used:
            lp = ed.pals[lamp_pal]
            lights = set(ed.pla.get(lamp_pal, []))
            tcols = ed_pal(ed, prim, tpal)
            cols = [tcols[i] for i in tpx]
            lit_here = any(isinstance(v, int) and v in lights for v in lam)
            if all(i == 0 or (c in lp[1:] and lp.index(c, 1) not in lights) for c, i in zip(cols, tpx)):
                tpx = [0 if i == 0 else lp.index(c, 1) for c, i in zip(cols, tpx)]      # exact: rim into lamp pal
                tpal = lamp_pal
            elif not lit_here:
                # the lamp's pixels go into the existing tile's palette instead, nearest colours (no lights)
                tl = set(ed.pla.get(tpal, [])) if tpal >= 6 else set()
                near = {}
                for v in lam:
                    if isinstance(v, int) and v not in near:
                        near[v] = min((k for k in range(1, 16) if k not in tl), key=lambda k: M.dist(tcols[k], lp[v]))
                err = max(M.dist(tcols[near[v]], lp[v]) for v in near)
                log(f"  {ed.name}: lamp pixels over top tile {te & 0x3FF:#x} drawn in its pal {tpal} (worst colour error {err:.0f})")
                lam = [near[v] if isinstance(v, int) else v for v in lam]
                lamp_q_pal = tpal
            else:
                tpx = [0 if i == 0 else min((k for k in range(1, 16) if k not in lights), key=lambda k: M.dist(lp[k], c))
                       for c, i in zip(cols, tpx)]
                log(f"  {ed.name}: top tile {te & 0x3FF:#x} re-indexed into pal {lamp_pal} by nearest colour")
                tpal = lamp_pal
        # shadows
        for k, v in enumerate(lam):
            if v != P.SHADOW:
                continue
            if tpx[k]:
                tpx[k] = shade_idx(ed_pal(ed, prim, tpal), tpx[k])
            else:
                bpx[k] = shade_idx(ed_pal(ed, prim, bpal), bpx[k])
        # lamp pixels
        for k, v in enumerate(lam):
            if isinstance(v, int):
                tpx[k] = v
        out[q] = be if bpx == b_orig else ed.tile_entry(bpx, bpal) if any(bpx) else (be & 0xF000)
        out[4 + q] = ed.tile_entry(tpx, lamp_q_pal if top_used else lamp_pal) if any(tpx) else 0
    return out


def ed_pal(ed, prim, n):
    return prim.pals[n] if n < 6 else ed.pals[n]


def shade_idx(cols, i):
    c = cols[i]
    want = tuple(c[k] * (1 - M.SHADOW_A) + M.SHADOW_RGB[k] * M.SHADOW_A for k in range(3))
    return min(range(1, 16), key=lambda j: M.dist(cols[j], want))


def grid_slots(g, mapping):
    return [[None if v is None else P.SHADOW if v == P.SHADOW else mapping[v] for v in row] for row in g]


# --------------------------------------------------------------------------------------------------------- layouts

class Layout:
    def __init__(self, tree, name):
        L = tree.layouts[name]
        self.path = os.path.join(tree.root, L["blockdata_filepath"])
        self.w, self.h = L["width"], L["height"]
        raw = open(self.path, "rb").read()
        self.cells = list(struct.unpack(f"<{self.w * self.h}H", raw[:self.w * self.h * 2]))
        self.tail = raw[self.w * self.h * 2:]

    def mid(self, x, y):
        return self.cells[y * self.w + x] & 0x3FF

    def set(self, x, y, mid=None, coll=None, elev=None):
        v = self.cells[y * self.w + x]
        m = v & 0x3FF if mid is None else mid
        c = (v >> 10) & 3 if coll is None else coll
        e = (v >> 12) & 0xF if elev is None else elev
        self.cells[y * self.w + x] = m | c << 10 | e << 12

    def write(self):
        open(self.path, "wb").write(struct.pack(f"<{len(self.cells)}H", *self.cells) + self.tail)


def unused_ids(tree, ed, avoid=()):
    """Metatile ids of this secondary that are blank, or unplaced in every layout and unlabelled; blanks first."""
    placed = set()
    for L in tree.layouts.values():
        if L.get("secondary_tileset") == ed.name:
            placed |= {v & 0x3FF for v in Layout(tree, L["name"]).cells}
    labels = open(os.path.join(tree.root, "include/constants/metatile_labels.h")).read()
    short = ed.name[len("gTileset_"):]
    import re
    labelled = {int(v, 16) for v in re.findall(rf"#define METATILE_{short}_\w+\s+(0x[0-9A-Fa-f]+)", labels)}
    pre = json.load(open(os.path.join(tree.root, "prefabs.json")))
    pre = pre if isinstance(pre, list) else pre["prefabs"]
    prefab = {m["metatile_id"] for p in pre if p.get("secondary_tileset") == ed.name for m in p["metatiles"]}
    blank = [512 + i for i, m in enumerate(ed.metas) if not any(e & 0x3FF for e in m)]
    other = [512 + i for i in range(len(ed.metas)) if 512 + i not in placed | labelled | prefab | set(blank)]
    return [i for i in blank + other if i not in placed and i not in labelled and i not in prefab and i not in avoid]


# --------------------------------------------------------------------------------------------------------- lamps

def place_lamp(tree, ed, prim, lay, kind, x0, y0, grounds, mapping, lamp_pal, ids, foot_cell):
    """Put lamp `kind` with its top-left cell at (x0, y0). grounds: {(x, y): ground metatile id}. ids: list to take
    metatile ids from. The foot is solid (collision 1, elevation 0) and COVERED; the rest NORMAL, collision kept."""
    made = {}
    for (c, r), g in P.lamp(kind).items():
        x, y = x0 + c, y0 + r
        gid = grounds[(x, y)]
        if isinstance(gid, tuple):
            gm, ga, gid = gid
        else:
            gm = ed.metas[gid - 512] if gid >= 512 else prim.metas[gid]
            ga = ed.attrs[gid - 512] if gid >= 512 else prim.attrs[gid]
        n0 = ed.new_tiles
        ent = compose(ed, prim, gm, grid_slots(g, mapping), lamp_pal)
        n_new = ed.new_tiles - n0
        is_foot = (x, y) == foot_cell
        attr = (ga & 0x0FFF) | ((LAYER_COVERED if is_foot else LAYER_NORMAL) << 12)
        key = (tuple(ent), attr)
        if key not in made:
            same = [512 + i for i, (m, a) in enumerate(zip(ed.metas, ed.attrs)) if (tuple(m), a) == key]
            if same:
                made[key] = same[0]
            else:
                mid = ids.pop(0)
                ed.metas[mid - 512], ed.attrs[mid - 512] = ent, attr
                made[key] = mid
        lay.set(x, y, made[key], coll=1 if is_foot else None, elev=0 if is_foot else None)
        log(f"  ({x},{y}) {kind} {'foot ' if is_foot else ''}-> {made[key]:#x} (ground {gid:#x}), {n_new} new tiles")


def tosa_port(tree, prim):
    ed = Ed(tree, "gTileset_TosaPort")
    lay = Layout(tree, "TosaPort_Layout")
    old = {(24, 30): 0x3C6, (25, 30): 0x3C9, (25, 31): 0x3CA, (22, 32): 0x3BE, (22, 33): 0x3BF, (23, 32): 0x3C4}
    for (x, y), m in old.items():
        if lay.mid(x, y) != m:
            raise SystemExit(f"TosaPort ({x},{y}) is {lay.mid(x, y):#x}, not the old lamp {m:#x}: already installed?")
    lp = M.LampPalette(12, ed.pals[12], ed.pla.get(12, []), free=[])
    mapping = lp.map(M.LAMP_SRC + P.GLASS_LIT, lit=P.GLASS_LIT, lit_slots=(12, 15), keep={1, 2, 7, 8, 9, 10, 11})
    for i, c in enumerate(lp.cols):
        ed.set_colour(12, i, c)
    ed.add_lights(12, [0, 12, 15])
    grounds = {(24, 30): 0x3C3, (23, 32): 0x3C3, (25, 30): 0x3CB, (25, 31): 0x3CB, (25, 32): 0x3CB,
               (22, 32): 0x3C0, (22, 33): 0x3C0, (22, 34): 0x3C0}
    old_ids = sorted(set(old.values()))
    for (x, y) in old:                                   # free the old lamp ids first (nothing else places them)
        lay.set(x, y, grounds[(x, y)])
    others = placed_elsewhere(tree, ed.name, old_ids, "TosaPort_Layout")
    if others:
        raise SystemExit(f"old jetty lamp ids placed on other maps too: {others}")
    for mid in old_ids:
        ed.metas[mid - 512] = [0] * 8
    # room for the new tiles: duplicates merged, General look-alikes repointed, and vanilla Slateport leftovers that
    # no map places cleared (each is identical to the same block of gTileset_Slateport, so it can come back from there)
    n = merge_duplicates(ed, prim, anim=[(224, 227)],
                         primary_anim=[(432, 461), (464, 473), (480, 489), (496, 501), (508, 511)])
    slate = Ed(tree, "gTileset_Slateport")
    leftovers = []
    for mid in SLATEPORT_LEFTOVERS:
        if ed.metas[mid - 512] == slate.metas[mid - 512] and not placed_elsewhere(tree, ed.name, [mid], None):
            leftovers.append(mid)
    free_blocks(ed, leftovers)
    log(f"Tosa Port: {n} duplicate tiles merged; cleared unplaced Slateport blocks {[hex(m) for m in leftovers]}")
    ids = old_ids + unused_ids(tree, ed, avoid=old_ids)
    log("Tosa Port jetty:")
    place_lamp(tree, ed, prim, lay, "overhang left", 24, 30, grounds, mapping, 12, ids, (25, 32))
    place_lamp(tree, ed, prim, lay, "overhang right", 22, 32, grounds, mapping, 12, ids, (22, 34))
    return ed, [lay]


SLATEPORT_LEFTOVERS = [0x358, 0x359]


def placed_elsewhere(tree, tsname, ids, skip):
    out = []
    for L in tree.layouts.values():
        if L.get("secondary_tileset") == tsname and L["name"] != skip:
            c = Layout(tree, L["name"]).cells
            hit = sorted({v & 0x3FF for v in c} & set(ids))
            if hit:
                out.append((L["name"], [hex(h) for h in hit]))
    return out


def timah(tree, prim):
    ed = Ed(tree, "gTileset_Lilycove")
    lay = Layout(tree, "TimahCity_Layout")
    mj = json.load(open(os.path.join(tree.root, "data/maps/TimahCity/map.json")))
    events = {(e.get("x"), e.get("y")) for k in ("object_events", "warp_events", "coord_events", "bg_events")
              for e in (mj.get(k) or [])}
    lp = M.LampPalette(6, ed.pals[6], ed.pla.get(6, []), free=list(range(10, 16)), extra_pool=M.GENERAL_GREYS)
    mapping = lp.map(M.LAMP_SRC + P.GLASS_LIT, lit=P.GLASS_LIT, lit_slots=(1, 2))
    for i, c in enumerate(lp.cols):
        ed.set_colour(6, i, c)
    ed.add_lights(6, [0, 1, 2])
    right = [(i % lay.w, i // lay.w) for i, v in enumerate(lay.cells) if v & 0x3FF == 0x3C0]
    left = [(i % lay.w, i // lay.w) for i, v in enumerate(lay.cells) if v & 0x3FF == 0x3C3]
    if len(right) + len(left) != 8:
        raise SystemExit(f"Timah: expected 8 old lamp feet, found {len(right) + len(left)}: already installed?")

    def stripped(x, y):
        """The old block minus its palette-6 lamp tiles (only the lamps use palette 6 here)."""
        mid = lay.mid(x, y)
        m = ed.metas[mid - 512] if mid >= 512 else prim.metas[mid]
        a = ed.attrs[mid - 512] if mid >= 512 else prim.attrs[mid]
        return [e if i < 4 or e >> 12 != 6 else 0 for i, e in enumerate(m)], a & 0x0FFF

    def free_ground(x, y):
        v = lay.cells[y * lay.w + x]
        mid = v & 0x3FF
        m = ed.metas[mid - 512] if mid >= 512 else prim.metas[mid]
        return (x, y) not in events and not (v >> 10) & 3 and not any(e & 0x3FF for e in m[4:])

    old_cells, jobs = {}, []
    for side, feet in (("right", right), ("left", left)):
        for bx, by in feet:
            hx = bx + 1 if side == "right" else bx - 1
            cells = [(bx, by - 1), (hx, by - 1), (bx, by)]
            for c in cells:
                old_cells[c] = stripped(*c)
            kind = "overhang right" if side == "right" else "overhang left"
            x0 = bx if side == "right" else bx - 1
            if lay.mid(bx, by + 1) == 0x001 and free_ground(bx, by + 1):
                jobs.append((kind, x0, by - 1, (bx, by + 1)))           # head stays, foot one row lower
            elif free_ground(bx, by - 2) and free_ground(hx, by - 2):
                jobs.append((kind, x0, by - 2, (bx, by)))               # foot stays, head one row higher
            else:
                raise SystemExit(f"Timah: no room for the lamp with foot {(bx, by)}")
    # ids placed only on old lamp cells (here and nowhere else) are free to reuse
    cand = {lay.mid(*c) for c in old_cells if lay.mid(*c) >= 512}
    where = {}
    for i, v in enumerate(lay.cells):
        where.setdefault(v & 0x3FF, set()).add((i % lay.w, i // lay.w))
    old_ids = sorted(m for m in cand if where[m] <= set(old_cells)
                     and not placed_elsewhere(tree, ed.name, [m], "TimahCity_Layout"))
    log(f"  Timah: old lamp blocks freed: {[hex(m) for m in old_ids]}")
    covered = set()
    for kind, x0, y0, foot in jobs:
        covered |= {(x0 + c, y0 + r) for (c, r) in P.LAMPS[kind]}
    grounds = {}
    for kind, x0, y0, foot in jobs:
        for (c, r) in P.LAMPS[kind]:
            x, y = x0 + c, y0 + r
            if (x, y) in old_cells:
                ent, a = old_cells[(x, y)]
                grounds[(x, y)] = (ent, a, lay.mid(x, y))
            else:
                grounds[(x, y)] = lay.mid(x, y)
    # old lamp cells the new lamps don't cover go back to their ground block (an existing one, else a new id)
    for mid in old_ids:
        ed.metas[mid - 512] = [0] * 8
    ids = list(old_ids) + unused_ids(tree, ed, avoid=old_ids)
    for c, (ent, a) in old_cells.items():
        if c in covered:
            continue
        found = [i for i, (m, aa) in enumerate(zip(prim.metas, prim.attrs)) if list(m) == ent and aa & 0x0FFF == a]
        found += [512 + i for i, (m, aa) in enumerate(zip(ed.metas, ed.attrs)) if list(m) == ent and aa & 0x0FFF == a]
        if found:
            mid = found[0]
        else:
            mid = ids.pop(0)
            ed.metas[mid - 512], ed.attrs[mid - 512] = list(ent), a | LAYER_COVERED << 12
        lay.set(c[0], c[1], mid, coll=0, elev=3)
        log(f"  ({c[0]},{c[1]}) old lamp cell back to ground {mid:#x}")
    for c in old_cells:
        if c in covered:
            lay.set(c[0], c[1], None, coll=0, elev=3)
    log("Timah City:")
    for kind, x0, y0, foot in jobs:
        place_lamp(tree, ed, prim, lay, kind, x0, y0, grounds, mapping, 6, ids, foot)
    return ed, [lay]


def check_events(tree, mapname, cells):
    p = os.path.join(tree.root, "data/maps", mapname, "map.json")
    if not os.path.exists(p):
        return
    m = json.load(open(p))
    for kind in ("object_events", "warp_events", "coord_events", "bg_events"):
        for ev in m.get(kind) or []:
            if (ev.get("x"), ev.get("y")) in cells:
                raise SystemExit(f"{mapname}: {kind} at {(ev['x'], ev['y'])} where a lamp foot goes")


# --------------------------------------------------------------------------------------------------------- night safari

def night_safari(tree, prim):
    """Rewrite every Safari lantern block in place: Rustboro's lamp (1:1 onto pal 12 greens, glass on lights 5/6)."""
    ed = Ed(tree, "gTileset_NightSafari")
    lamp, pal5 = M.rustboro_lamp(tree)
    mapping = {pal5[8]: 1, pal5[7]: 2, pal5[6]: 3, pal5[5]: 4, pal5[2]: 5, pal5[4]: 6}
    head_ref = tuple(ed.metas[0x203 - 512][4:])
    base_ref = tuple(ed.metas[0x204 - 512][4:])
    if any(e >> 12 != 12 for e in head_ref + base_ref):
        raise SystemExit("Night Safari: 0x203/0x204 are not the pal-12 lantern any more: already installed?")
    heads = [512 + i for i, m in enumerate(ed.metas) if tuple(m[4:]) == head_ref]
    bases = [512 + i for i, m in enumerate(ed.metas) if tuple(m[4:]) == base_ref]
    log(f"Night Safari: lantern heads {[hex(h) for h in heads]}, bases {[hex(b) for b in bases]}")
    for ids, grid in ((heads, lamp[(0, 0)]), (bases, lamp[(0, 1)])):
        for mid in ids:
            m = ed.metas[mid - 512]
            ground = m[:4] + [0] * 4
            ed.metas[mid - 512] = compose(ed, prim, ground, grid_slots(grid, mapping), 12)
    ed.add_lights(12, [0, 5, 6])
    return ed, []


# --------------------------------------------------------------------------------------------------------- Ube, Juran, Holon

# Rustboro-style lamps that should light up: (tileset, primary, head metatiles, base metatiles, palette to move to,
# slots in it the lamp may use). The lamp's colours are copied into free slots; its two glass colours become lights.
RUSTBORO_STYLE = [
    ("gTileset_UbeCity_Tiksi", "gTileset_General_Tiksi", [0x212, 0x213], [0x21A, 0x21B], 7),
    ("gTileset_JuranCity", "gTileset_General", [0x205, 0x2ED, 0x341], [0x20E, 0x302], 9),
    ("gTileset_HolonVillage", "gTileset_General_Holon", [0x235], [0x236], 12),   # 12: drawn by nothing, no lit doors
]


def light_rustboro_style(tree, tsname, primname, heads, bases, target):
    ed = Ed(tree, tsname)
    prim = tree.ts(primname)
    entries = [(mid, q) for mid in heads + bases for q in range(4, 8) if ed.metas[mid - 512][q] & 0x3FF]
    src_pals = {ed.metas[mid - 512][q] >> 12 for mid, q in entries}
    if src_pals == {target}:
        raise SystemExit(f"{tsname}: lamp already on palette {target}: already installed?")
    assert len(src_pals) == 1, (tsname, src_pals)
    src = src_pals.pop()
    cols = ed_pal(ed, prim, src)
    # glass: the head's rows 8-10, columns 5-11, minus its two darkest colours (outline and metal)
    head_px = {}
    for q in range(4, 8):
        e = ed.metas[heads[0] - 512][q]
        px = ed.tile_pixels(e, prim)
        for y in range(8):
            for x in range(8):
                head_px[(((q - 4) % 2) * 8 + x, ((q - 4) // 2) * 8 + y)] = px[y * 8 + x]
    glass_idx = {head_px[(x, y)] for y in range(8, 11) for x in range(5, 12)} - {0}
    glass_idx = sorted(glass_idx, key=lambda i: M.lum(cols[i]))[-2:]
    used_idx = set()
    tile_ids = set()
    for mid, q in entries:
        e = ed.metas[mid - 512][q]
        used_idx |= set(ed.tile_pixels(e, prim)) - {0}
        tile_ids.add(e & 0x3FF)
    # slots in the target palette no metatile of this set draws
    drawn = set()
    for m in ed.metas:
        for e in m:
            if e >> 12 == target and e & 0x3FF:
                drawn |= set(ed.tile_pixels(e, prim))
    free = [i for i in range(1, 16) if i not in drawn]
    need = sorted(used_idx, key=lambda i: M.lum(cols[i]))
    if len(free) < len(need):
        raise SystemExit(f"{tsname}: palette {target} has {len(free)} free slots, the lamp needs {len(need)}")
    remap = dict(zip(need, free))
    spare = free[len(need):]
    unlit = {}                       # glass colours used outside the glass (paths, rims): unlit copies, made as needed
    for i, slot in remap.items():
        ed.set_colour(target, slot, cols[i])
    ed.set_colour(target, 0, (248, 200, 40))
    ed.add_lights(target, [0] + [remap[i] for i in glass_idx])
    # tiles: re-index in place where only lamp blocks use them, else copy
    lamp_ids = set(heads + bases)
    others = set()
    for mi, m in enumerate(ed.metas):
        if 512 + mi in lamp_ids:
            continue
        for e in m:
            if e & 0x3FF in tile_ids:
                others.add(e & 0x3FF)
    for mid, q in entries:
        e = ed.metas[mid - 512][q]
        px = ed.tile_pixels(e, prim)
        new = []
        for k, v in enumerate(px):
            x, y = ((q - 4) % 2) * 8 + k % 8, ((q - 4) // 2) * 8 + k // 8
            in_glass = mid in heads             # the head lights as the Night Safari one does; bases never
            if not v:
                new.append(0)
            elif v in glass_idx and not in_glass:
                if v not in unlit:
                    if not spare:
                        raise SystemExit(f"{tsname}: no slot left for an unlit copy of glass colour {v}")
                    unlit[v] = spare.pop(0)
                    ed.set_colour(target, unlit[v], cols[v])
                new.append(unlit[v])
            else:
                new.append(remap[v])
        ed.metas[mid - 512][q] = ed.tile_entry(new, target)
    if unlit:
        log(f"  {tsname}: unlit copies of glass colours outside the glass: {unlit}")
    log(f"{tsname}: lamp moved from palette {src} to {target} slots {remap}, glass {glass_idx} -> lights "
        f"{[remap[i] for i in glass_idx]}; {len(others)} lamp tiles shared elsewhere (copied)")
    return ed


# --------------------------------------------------------------------------------------------------------- cones

def install_cones(tree, ed, ids, prim):
    cone = P.cell("cone")
    mapping = M.fit(P.CONE, [(i, c) for i, c in enumerate(prim.pals[1]) if i])
    grounds = {mid: ed.metas[mid - 512][:4] + [0] * 4 for mid in ids}
    for mid in ids:
        ed.metas[mid - 512] = list(grounds[mid])
    for mid in ids:
        m = ed.metas[mid - 512]
        if [e for e in m[4:] if e & 0x3FF] and all(ed.tile_pixels(e, prim) == ed.tile_pixels(new_ref, prim)
                                                   for e, new_ref in zip(m[4:], m[4:])) and getattr(ed, "_cones_done", False):
            raise SystemExit(f"{ed.name} {mid:#x}: cones already done")
        ground = m[:4] + [0] * 4
        ed.metas[mid - 512] = compose(ed, prim, ground, grid_slots(cone, mapping), 1)
    log(f"{ed.name}: cones {[hex(i) for i in ids]} replaced")


# --------------------------------------------------------------------------------------------------------- main

def main():
    root = os.path.abspath(sys.argv[1])
    write = "--write" in sys.argv
    tree = ts.Tree(root)
    M.load_player(tree)
    general = tree.ts("gTileset_General")
    eds, lays = [], []
    ed, ls = tosa_port(tree, general)
    eds.append(ed)
    lays += ls
    ed, ls = timah(tree, general)
    eds.append(ed)
    lays += ls
    ed, _ = night_safari(tree, general)
    eds.append(ed)
    for args in RUSTBORO_STYLE:
        eds.append(light_rustboro_style(tree, *args))
    by_name = {e.name: e for e in eds}
    layouts = json.load(open(os.path.join(root, "data/layouts/layouts.json")))["layouts"]
    for tsname, (ids, _) in M.CONES.items():
        prim_name = next(L["primary_tileset"] for L in layouts if L.get("secondary_tileset") == tsname) \
            if any(L.get("secondary_tileset") == tsname for L in layouts) else "gTileset_General"
        ed = by_name.get(tsname) or Ed(tree, tsname)
        install_cones(tree, ed, ids, tree.ts(prim_name))
        if tsname not in by_name:
            eds.append(ed)
            by_name[tsname] = ed
    for ed in eds:
        log(f"{ed.name}: {ed.new_tiles} new tiles, {len(ed.free_slots())} tile slots left"
            + (f", {ed.overflow} TILES SHORT" if getattr(ed, "overflow", 0) else ""))
    if write:
        for ed in eds:
            ed.write()
        for lay in lays:
            lay.write()
        log("written")
    else:
        log("dry run: nothing written (add --write)")


if __name__ == "__main__":
    main()
