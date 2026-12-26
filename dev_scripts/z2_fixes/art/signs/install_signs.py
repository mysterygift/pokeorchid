#!/usr/bin/env python3
"""Installs V2 of the four Z2 signs (picked by the owner) from the code that drew them: signs.version(sign, pair, 2)
returns the patched tileset, and this script writes exactly that. Nothing is redrawn here.

  ORCHARD  gTileset_ChanguAirport 0x3A7 0x3A9 0x3AB; the set is full, so 2 duplicate tiles are merged into their
           twins (flips included) to free two slots
  JACKPOT  gTileset_JuranCasino 0x207-0x20A
  CU       gTileset_OrchardAvenue: all 10 pillar metatiles sharing tiles 593-596
  CU       gTileset_MattShipCanteen 0x211 and 0x21F

Only tiles.png and metatiles.bin of those four sets change. Attributes and palettes are left as they are.

Guards, before anything is written:
  - each set's files must hash to what they were when the mockup was drawn (commit MOCKUP_COMMIT); an install that
    already ran, or art the owner has edited since, is refused
  - each tiles.png must be drawn by that one tileset only
  - new slots must be unreferenced, below 496, and outside animated tiles (the windsock is at 498-503)
  - every merged duplicate must be pixel-identical to its twin with the flips used
  - every metatile of each set, rendered before and after, may differ only in the sign's own metatiles

usage: .venv/bin/python -B dev_scripts/z2_fixes/art/signs/install_signs.py            dry run: prints the changes
       .venv/bin/python -B dev_scripts/z2_fixes/art/signs/install_signs.py --write    writes, then runs --check
       .venv/bin/python -B dev_scripts/z2_fixes/art/signs/install_signs.py --check    files on disk vs the sheet's V2
"""
import hashlib
import os
import re
import struct
import subprocess
import sys
import tempfile

import numpy
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import signs as S  # noqa: E402

ROOT = S.ROOT
MOCKUP_COMMIT = "14c44e6b6a"           # the commit with the mockup sheet; the four sets have not changed since
FILES = ["tiles.png", "metatiles.bin", "metatile_attributes.bin"] + ["palettes/%02d.pal" % i for i in range(16)]
# sha256 over FILES of each set as the mockup saw them
ORIGINAL = {
    "secondary/changu_airport": "0049491a7903dbec9592d2bb4e80c62a8017a49ab83d2547477318a3061d404e",
    "secondary/juran_casino": "396591d37dcce13b18cdd7186236436afbd16c324dc24d8ffa40ab6fbb86caeb",
    "secondary/orchard_avenue": "3b0e5040d3e463973d54e0e0b912a2c1b047df7fd6e2a67ff3beeeeed726377f",
    "secondary/matt_ship_canteen": "178d77c30445968a881c261fe327b251186d957d9872f7c68fb0c1d86b18f460",
}


def P(*p):
    return os.path.join(ROOT, *p)


def digest(read):
    h = hashlib.sha256()
    for f in FILES:
        b = read(f)
        h.update(f.encode() + b"\0" + struct.pack("<I", len(b)) + b)
    return h.hexdigest()


def disk_digest(sec):
    return digest(lambda f: open(P("data", "tilesets", sec, f), "rb").read())


def git_blob(sec, f):
    """the file as a checkout of MOCKUP_COMMIT writes it (--filters: .pal files get their CRLF endings back)"""
    return subprocess.run(["git", "-C", ROOT, "cat-file", "--filters",
                           "%s:data/tilesets/%s/%s" % (MOCKUP_COMMIT, sec, f)], check=True, capture_output=True).stdout


def original_pair(sign, tmp):
    """the set as the mockup saw it, from git, as a Pair (the primary is read from disk)"""
    d = os.path.join(tmp, sign["secondary"].replace("/", "_"))
    os.makedirs(os.path.join(d, "palettes"), exist_ok=True)
    for f in FILES:
        open(os.path.join(d, f), "wb").write(git_blob(sign["secondary"], f))
    assert digest(lambda f: open(os.path.join(d, f), "rb").read()) == ORIGINAL[sign["secondary"]], \
        "%s at %s is not the art the mockup was drawn from" % (sign["secondary"], MOCKUP_COMMIT)
    return S.Pair(sign["primary"], d)


def sharers(sec):
    """every tileset in headers.h whose tiles come from this tiles.png: [(tileset, metatiles.bin path)]"""
    gfx = open(P("src/data/tilesets/graphics.h")).read()
    mts = open(P("src/data/tilesets/metatiles.h")).read()
    hdr = open(P("src/data/tilesets/headers.h")).read()
    path = "data/tilesets/%s/tiles.png" % sec
    syms = set(re.findall(r"const u32 (\w+)\[\] = INCGFX_U32\(\"%s\"" % re.escape(path), gfx))
    meta_of = dict(re.findall(r"const u16 (\w+)\[\] = INCBIN_U16\(\"([^\"]+)\"\)", mts))
    out = []
    for name, body in re.findall(r"const struct Tileset (\w+) =\s*\{(.*?)\};", hdr, re.S):
        t = re.search(r"\.tiles = (\w+)", body)
        if t and t.group(1) in syms:
            out.append((name, meta_of.get(re.search(r"\.metatiles = (\w+)", body).group(1))))
    return out


def render_all(pair):
    """every secondary metatile of the set, as bytes"""
    out = []
    for i in range(len(pair.s.metatiles)):
        out.append(S.render(pair, 512 + i).tobytes())
    return out


def diff_pixels(a, b):
    a, b = a.convert("RGB"), b.convert("RGB")
    assert a.size == b.size, (a.size, b.size)
    return int((numpy.asarray(a) != numpy.asarray(b)).any(axis=2).sum())


def sign_ids(sign):
    return {m for g in sign["grids"] for row in g for m in row}


# ------------------------------------------------------------------ planning
def make_plan(sign, orig):
    """what V2 changes in this set: (patched pair, report lines, problems)"""
    S.expand(sign, orig)
    cvs, want, pals, new, merged, out = S.version(sign, orig, 2)
    ids = sign_ids(sign)
    refs_before = S.tile_refs(orig)
    refs_after = S.tile_refs(out)
    lines, problems = [], []

    # metatile entries that changed
    repoints = []                                   # outside the sign: merges
    sign_entries = []
    for i, (a, b) in enumerate(zip(orig.s.metatiles, out.s.metatiles)):
        for k, (ea, eb) in enumerate(zip(a, b)):
            if ea != eb:
                (sign_entries if 512 + i in ids else repoints).append((512 + i, k, ea, eb))
    if len(out.s.metatiles) != len(orig.s.metatiles):
        problems.append("metatile count changed")

    # every repoint outside the sign must show the very same pixels: a duplicate moved to its twin
    merged_from = {}
    for mid, k, ea, eb in repoints:
        if (ea & 0xF000) != (eb & 0xF000):
            problems.append("%s entry %d changes palette" % (hex(mid), k))
        before = S.orient(orig.tile(ea & 0x3FF), ea >> 10 & 1, ea >> 11 & 1)
        after = S.orient(out.tile(eb & 0x3FF), eb >> 10 & 1, eb >> 11 & 1)
        if before != after:
            problems.append("%s entry %d: tile %d -> %d is not identical" % (hex(mid), k, ea & 0x3FF, eb & 0x3FF))
        merged_from.setdefault((ea & 0x3FF, eb & 0x3FF, (ea ^ eb) >> 10 & 3), []).append("%s[%d]" % (hex(mid), k))
    for (dup, twin, f), users in sorted(merged_from.items()):
        if refs_after.get(dup, []) and any(m not in ids for m, _ in refs_after[dup]):
            problems.append("duplicate %d still used outside the sign" % dup)
        lines.append("  merged duplicate tile %d into %d (flip h%d v%d): repointed %s" % (
            dup, twin, f & 1, f >> 1, ", ".join(users)))

    # changed tile slots
    n = max(len(orig.s.tiles), len(out.s.tiles))
    changed = [512 + i for i in range(n)
               if (orig.s.tiles[i] if i < len(orig.s.tiles) else None) != out.s.tiles[i]]
    freed = {dup for dup, _, _ in merged_from}
    for tid in changed:
        users = refs_after.get(tid, [])
        outside = [(m, k) for m, k in users if m not in ids]
        if tid - 512 >= 496:
            problems.append("tile %d is in the reserved 496-511 slots" % tid)
        if outside:
            problems.append("tile %d changes but %s still draw it" % (tid, outside))
        if tid in freed:
            kind = "slot freed by the merge"
        elif tid not in refs_before:
            kind = "new, was free"
        else:
            old_users = refs_before[tid]
            kind = "redrawn in place" if all(m in ids for m, _ in old_users) else "SHARED (problem)"
            if kind.startswith("SHARED"):
                problems.append("tile %d was shared" % tid)
        lines.append("  tile %d: %s, drawn by %s" % (tid, kind, ", ".join("%s[%d]" % (hex(m), k) for m, k in users)))
    for mid, k, ea, eb in sign_entries:
        lines.append("  %s entry %d: tile %d%s -> %d%s" % (
            hex(mid), k, ea & 0x3FF, "".join("hv"[j] for j in range(2) if ea >> 10 + j & 1),
            eb & 0x3FF, "".join("hv"[j] for j in range(2) if eb >> 10 + j & 1)))

    # the whole set, before and after: only the sign's metatiles may change
    ra, rb = render_all(orig), render_all(out)
    moved = sorted(512 + i for i, (a, b) in enumerate(zip(ra, rb)) if a != b)
    stray = [hex(m) for m in moved if m not in ids]
    if stray:
        problems.append("metatiles outside the sign render differently: %s" % stray)
    lines.append("  whole set: %d metatiles rendered, %d change (%s), %d outside the sign" % (
        len(ra), len(moved), " ".join(hex(m) for m in moved), len(stray)))
    lines.append("  %d new tile(s), %d slot(s) got by merging, palettes %s untouched" % (new, merged, sorted(pals)))
    return out, lines, problems


# ------------------------------------------------------------------ writing
def write_set(sec, orig, out):
    d = P("data", "tilesets", sec)
    im = Image.open(os.path.join(d, "tiles.png"))
    im.load()
    assert im.mode == "P" and im.width == 128
    rows = (len(out.s.tiles) + 15) // 16
    if rows * 8 > im.height:
        grown = Image.new("P", (128, rows * 8), 0)
        grown.putpalette(im.getpalette())
        grown.paste(im, (0, 0))
        im = grown
    px = im.load()
    for i, t in enumerate(out.s.tiles):
        if i < len(orig.s.tiles) and orig.s.tiles[i] == t:
            continue
        for y in range(8):
            for x in range(8):
                px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
    im.save(os.path.join(d, "tiles.png"), bits=4)
    raw = b"".join(struct.pack("<8H", *m) for m in out.s.metatiles)
    assert len(raw) == os.path.getsize(os.path.join(d, "metatiles.bin"))
    open(os.path.join(d, "metatiles.bin"), "wb").write(raw)


# ------------------------------------------------------------------ checking
def check(tmp, quiet=False):
    sheet = Image.open(os.path.join(HERE, "sheet.png")).convert("RGB")
    where = S.boxes()
    bad = 0
    for sign in S.SIGNS:
        orig = original_pair(sign, tmp)
        S.expand(sign, orig)
        _, _, _, _, _, out = S.version(sign, orig, 2)
        disk = S.Pair(sign["primary"], sign["secondary"])
        x, y, w, h = where[sign["key"], 2]
        crop = S.big(S.crop(disk, sign), S.SCALE)
        n_crop = diff_pixels(crop, sheet.crop((x, y, x + w, y + h)))
        rd, ro, r0 = render_all(disk), render_all(out), render_all(orig)
        n_set = sum(diff_pixels(Image.frombytes("RGB", (16, 16), a), Image.frombytes("RGB", (16, 16), b))
                    for a, b in zip(rd, ro)) + 256 * abs(len(rd) - len(ro))
        ids = sign_ids(sign)
        stray = [hex(512 + i) for i, (a, b) in enumerate(zip(rd, r0)) if a != b and 512 + i not in ids]
        attrs = open(P("data/tilesets", sign["secondary"], "metatile_attributes.bin"), "rb").read() == \
            git_blob(sign["secondary"], "metatile_attributes.bin")
        pals = all(open(P("data/tilesets", sign["secondary"], "palettes/%02d.pal" % i), "rb").read() ==
                   git_blob(sign["secondary"], "palettes/%02d.pal" % i) for i in range(16))
        ok = n_crop == 0 and n_set == 0 and not stray and attrs and pals
        bad += not ok
        if not quiet:
            print("%-8s map crop vs sheet V2: %d px differ; whole set vs V2 plan: %d px differ; metatiles changed "
                  "outside the sign: %d; attributes %s; palettes %s" % (
                      sign["key"], n_crop, n_set, len(stray), "same" if attrs else "CHANGED",
                      "same" if pals else "CHANGED"))
    return bad == 0


def main():
    args = set(sys.argv[1:])
    tmp = tempfile.mkdtemp(prefix="z2_signs_")
    if "--check" in args:
        ok = check(tmp)
        print("check passed" if ok else "CHECK FAILED")
        sys.exit(0 if ok else 1)

    # guards first, for all four sets, before anything is written
    for sign in S.SIGNS:
        sec = sign["secondary"]
        if disk_digest(sec) != ORIGINAL[sec]:
            if check(tmp, quiet=True):
                sys.exit("refusing: the signs are already installed (run --check to see)")
            sys.exit("refusing: data/tilesets/%s has changed since the mockup was drawn (%s); redraw the mockup "
                     "from the art as it is now" % (sec, MOCKUP_COMMIT))
        sh = sharers(sec)
        if len(sh) != 1:
            sys.exit("refusing: %s/tiles.png is drawn by %s; this installer handles one tileset per tiles.png"
                     % (sec, [n for n, _ in sh]))
        if sh[0][1] != "data/tilesets/%s/metatiles.bin" % sec:
            sys.exit("refusing: %s draws from %s" % (sh[0][0], sh[0][1]))

    plans, failed = [], False
    for sign in S.SIGNS:
        orig = original_pair(sign, tmp)
        out, lines, problems = make_plan(sign, orig)
        print("%s (%s, %s)" % (sign["key"], sharers(sign["secondary"])[0][0], sign["secondary"]))
        print("\n".join(lines))
        for p in problems:
            print("  PROBLEM:", p)
        failed |= bool(problems)
        plans.append((sign, orig, out))
    if failed:
        sys.exit("refusing: problems above")
    if "--write" not in args:
        print("dry run: nothing written (add --write)")
        return
    for sign, orig, out in plans:
        write_set(sign["secondary"], orig, out)
        print("wrote data/tilesets/%s/tiles.png and metatiles.bin" % sign["secondary"])
    ok = check(tmp)
    print("check passed" if ok else "CHECK FAILED")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
