"""Shared installer for the Z2 art repairs. Each install_*.py builds its plan from the mockup script's own V2 code and hands
it here.

    plan = Plan(secondary folder, guard files {path: sha256}, layouts to render)
    plan.metas[id] = 8 entries from fit.pack_meta (bottom 4, top 4; None = empty)
    plan.attrs[id] = attribute (only for metatiles that are new; changed ones keep theirs)
    plan.cells[layout id][(x, y)] = metatile id (collision and elevation are kept)
    plan.refs[name] = PIL image: the mockup's V2 render of a whole layout (or of an untouched one, as it is now)

run(plan_fn, argv): no flag = dry run (prints the plan, saves the reference renders); --write = the same, then writes;
--check = renders the layouts from the files on disk and compares them with the saved references, pixel for pixel.
Before writing it checks every guard file still has the hash the mockup was drawn from, and a stamp file stops a second run.
"""
import hashlib, json, os, struct, sys
import numpy as np
from PIL import Image
import ts

HERE = os.path.dirname(os.path.abspath(__file__))
REFS = os.path.join(HERE, "refs")


def sha(path):
    return hashlib.sha256(open(os.path.join(ts.ROOT, path), "rb").read()).hexdigest()


def hashes(paths):
    return {p: sha(p) for p in paths}


class Plan:
    def __init__(self, name, folder, guard):
        self.name, self.folder, self.guard = name, folder, guard
        self.metas, self.attrs, self.cells, self.refs = {}, {}, {}, {}
        self.render = None          # f() -> {ref name: PIL image} rendered from the files on disk

    @property
    def stamp(self):
        return os.path.join(HERE, "installed_%s.json" % self.name)


def entry(key, flip, pal, alloc):
    t = key if isinstance(key, int) else 512 + alloc[key[1]]
    return t | (flip & 1) << 10 | (flip >> 1 & 1) << 11 | pal << 12


def allocate(plan, sec):
    """new tiles -> free slots of the secondary: below 496, not slot 0, not referenced by any metatile once the plan is in
    (old tiles only the replaced art used count as free), inside the sheet first"""
    keep = {e & 1023 for i, m in enumerate(sec.metas) if 512 + i not in plan.metas for e in m}
    keep |= {e[0][0] for ents in plan.metas.values() for e in ents if e and isinstance(e[0][0], int)}
    new = {}
    for ents in plan.metas.values():
        for e in ents:
            if e and not isinstance(e[0][0], int):
                # the library keeps each new tile as first drawn; flip f of it gives this entry's pixels, and flips undo themselves
                f, idx = e[0][1], np.asarray(e[2])
                idx = idx[:, ::-1] if f & 1 else idx
                idx = idx[::-1] if f & 2 else idx
                k = e[0][0][1]
                assert k not in new or np.array_equal(new[k], idx), "library tile %d drawn two ways" % k
                new[k] = idx
    n_sheet = len(sec.tiles)
    free = [i for i in range(1, 496) if 512 + i not in keep]
    free.sort(key=lambda i: (i >= n_sheet, i))
    if len(free) < len(new):
        raise SystemExit("not enough free tile slots: %d needed, %d free" % (len(new), len(free)))
    alloc = {k: free[j] for j, k in enumerate(sorted(new))}
    return alloc, new, len(free) - len(new)


def write_png_4bpp(path, idx, palette):
    im = Image.fromarray(idx.astype(np.uint8), "P"); im.putpalette(palette)
    im.save(path, bits=4)


def apply(plan, write):
    d = os.path.join(ts.TS, "secondary", plan.folder)
    sec = ts.Set("secondary", plan.folder)
    alloc, newtiles, left = allocate(plan, sec)
    im = Image.open(os.path.join(d, "tiles.png")); pal = im.getpalette()[:48]
    a = np.array(im) & 15
    need = max([s for s in alloc.values()] + [len(sec.tiles) - 1]) + 1
    rows = -(-need // (a.shape[1] // 8))
    if rows * 8 > a.shape[0]:
        a = np.vstack([a, np.zeros((rows * 8 - a.shape[0], a.shape[1]), a.dtype)])
    cols = a.shape[1] // 8
    for k, slot in alloc.items():
        y, x = slot // cols * 8, slot % cols * 8
        a[y:y + 8, x:x + 8] = newtiles[k]
    metas = [list(m) for m in sec.metas]
    attrs = list(sec.attrs)
    for n, ents in sorted(plan.metas.items()):
        i = n - 512
        while i >= len(metas):
            metas.append([0] * 8); attrs.append(0)
        metas[i] = [entry(e[0][0], e[0][1], e[1], alloc) if e else 0 for e in ents]
        if n in plan.attrs:
            attrs[i] = plan.attrs[n]
    print("%s: %d new 8x8 tiles in slots %s; %d free slots left" % (
        plan.folder, len(alloc), ", ".join("%d" % s for s in sorted(alloc.values())), left))
    print("  metatiles %s" % " ".join("0x%03X" % n for n in sorted(plan.metas)))
    for n in sorted(plan.attrs):
        print("  new 0x%03X attr 0x%04X" % (n, plan.attrs[n]))
    maps = {}
    for lid, cells in plan.cells.items():
        _, l = ts.layout(lid)
        p = os.path.join(ts.ROOT, l["blockdata_filepath"])
        raw = list(struct.unpack("<%dH" % (os.path.getsize(p) // 2), open(p, "rb").read()))
        for (x, y), n in sorted(cells.items()):
            k = y * l["width"] + x
            old = raw[k]; raw[k] = (old & 0xFC00) | n
            print("  %s (%d,%d): 0x%03X -> 0x%03X (collision/elevation 0x%X kept)" % (lid, x, y, old & 0x3FF, n, old >> 10))
        maps[p] = raw
    if not write:
        return
    write_png_4bpp(os.path.join(d, "tiles.png"), a, pal)
    open(os.path.join(d, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in metas))
    open(os.path.join(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))
    for p, raw in maps.items():
        open(p, "wb").write(struct.pack("<%dH" % len(raw), *raw))


def check(plan):
    bad = 0
    for name, im in plan.render().items():
        ref = os.path.join(REFS, "%s_%s.png" % (plan.name, name))
        r = np.array(Image.open(ref).convert("RGB")).astype(int); a = np.array(im.convert("RGB")).astype(int)
        n = int(np.any(r != a, axis=2).sum()) if r.shape == a.shape else -1
        print("  check %-34s %s" % (name, "0 differing pixels" if n == 0 else "%d differing pixels" % n))
        bad += n != 0
    return bad == 0


def run(plan_fn, argv):
    """plan_fn(check_only) -> list of Plans (one per tileset). All are guarded before any is written."""
    write, chk = "--write" in argv, "--check" in argv
    plans = plan_fn(check_only=chk)
    if chk:
        ok = all([check(p) for p in plans])
        print("CHECK", "PASSED" if ok else "FAILED")
        sys.exit(0 if ok else 1)
    for p in plans:
        if os.path.exists(p.stamp):
            raise SystemExit("refusing: already installed (%s). Run --check." % os.path.basename(p.stamp))
        changed = [f for f, h in p.guard.items() if sha(f) != h]
        if changed:
            raise SystemExit("refusing: these files no longer hold the art the mockup was drawn from:\n  " + "\n  ".join(changed))
    os.makedirs(REFS, exist_ok=True)
    for p in plans:
        for name, im in p.refs.items():
            im.save(os.path.join(REFS, "%s_%s.png" % (p.name, name)))
        apply(p, write)
    if write:
        for p in plans:
            json.dump({"after": hashes(p.guard)}, open(p.stamp, "w"), indent=1)
        print("written; now run --check")
    else:
        print("dry run: nothing written (use --write)")
