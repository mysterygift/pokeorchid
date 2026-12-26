"""Kantu Peak's own snowy small trees, redrawn as the snowy narrow tree from the supplied sheet.

Kantu Peak (and its melting state) use General as the primary with snow in the secondary, so their trees
are secondary tiles in palette 6, which is General_Snow's palette 2 colour for colour; the snow colour
map (install.SNOW) applies as it is. They are all lone trees (crown over trunk), so only the tip needs a
block of its own, over whatever ground is above.

  0x208 / 0x209  crown, top half (0x209 holds 0x208 mirrored)      0x20A  crown, bottom half
  0x20B          trunk cell, top half, over snow                   615    trunk cell, bottom half (was
                                                                          General's 0x1E, the green tree's)
  616            tip, for the ground cell above
"""
import json, os, struct
import install as I

SECS = {"kantu_peak": "gTileset_KantuPeak", "kantu_peak_melting": "gTileset_KantuPeakMelting"}
P = 6
CROWNS, TRUNKS = (0x204, 0x205, 0x235), (0x206, 0x207)
T_CT, T_CT_R, T_CB, T_TT, T_TB, T_TIP = 0x208, 0x209, 0x20A, 0x20B, 615, 616
SNOW_TL, SNOW_BL = 0x200, 0x201
TIP_GROUNDS = {0x200: 0x2CA, 0x091: 0x2CB, 0x22B: 0x2CC}
E = lambda t, f=0: t | f << 10 | P << 12
CROWN_TOP = [E(T_CT), E(T_CT_R), E(T_CB), E(T_CB, 1)]
TRUNK = [E(T_TT), E(T_TT, 1), E(T_TB), E(T_TB, 1)]
TIP_TOP = [0, 0, E(T_TIP), E(T_TIP, 1)]


def crowns(meta):
    """the crown blocks this secondary really has (0x205 is something else in the melting state)."""
    return [c for c in CROWNS if meta[(c - 512) * 8 + 4:(c - 512) * 8 + 8] == CROWN_TOP]


def install(write):
    spr = I.tree("snow")
    gen_meta, gen_attrs = I.read_blocks(os.path.join(I.ROOT, "data/tilesets/primary/general"))
    for s, sym in SECS.items():
        d = os.path.join(I.ROOT, "data/tilesets/secondary", s)
        img = I.read_tiles(os.path.join(d, "tiles.png"))
        g = lambda n: I.get_tile(img, n - 512)
        t = {T_CT: I.left(spr, 5, 13), T_CB: I.left(spr, 13, 21), T_TIP: I.left(spr, 0, 5),
             T_TT: I.over(g(SNOW_TL), I.left(spr, 21, 29)), T_TB: I.over(g(SNOW_BL), I.left(spr, 29, 37))}
        t[T_CT_R] = [r[::-1] for r in t[T_CT]]
        for n in (T_TB, T_TIP):                        # new slots: blank, or ours from an earlier run
            assert not any(any(r) for r in g(n)) or g(n) == t[n], (s, n)
        out = I.put_tiles(img, {n - 512: v for n, v in t.items()})
        meta, attrs = I.read_blocks(d)
        blk = lambda n: meta[(n - 512) * 8:(n - 512) * 8 + 8] if n >= 512 else gen_meta[n * 8:n * 8 + 8]
        assert all(blk(c)[4:] == CROWN_TOP for c in crowns(meta)) and crowns(meta), s
        for c in TRUNKS:
            assert blk(c)[:2] == TRUNK[:2], (s, hex(c))
            meta[(c - 512) * 8:(c - 512) * 8 + 4] = TRUNK
        for ground, n in TIP_GROUNDS.items():
            gb = blk(ground)
            assert not any(gb[4:]), (s, hex(ground))
            j = n - 512
            while len(meta) // 8 <= j:
                meta.extend([0] * 8); attrs.append(0)
            assert not any(meta[j * 8:j * 8 + 8]) or meta[j * 8:j * 8 + 8] == gb[:4] + TIP_TOP, (s, hex(n))
            meta[j * 8:j * 8 + 8] = gb[:4] + TIP_TOP
            attrs[j] = gen_attrs[ground] if ground < 512 else attrs[ground - 512]
        print(s, "snowy tree tiles", [hex(n) for n in sorted(t)], "tip blocks", [hex(n) for n in TIP_GROUNDS.values()])
        if write:
            out.save(os.path.join(d, "tiles.png"))
            open(os.path.join(d, "metatiles.bin"), "wb").write(struct.pack("<%dH" % len(meta), *meta))
            open(os.path.join(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))


def fix_maps(write):
    layouts = json.load(open(os.path.join(I.ROOT, "data/layouts/layouts.json")))["layouts"]
    back = {v: k for k, v in TIP_GROUNDS.items()}
    n = 0
    for l in layouts:
        if l.get("secondary_tileset") not in SECS.values():
            continue
        p = os.path.join(I.ROOT, l["blockdata_filepath"]); W = l["width"]
        cells = list(struct.unpack("<%dH" % (os.path.getsize(p) // 2), open(p, "rb").read()))
        out = list(cells)
        meta, _ = I.read_blocks(os.path.join(I.ROOT, "data/tilesets/secondary",
                                             {v: k for k, v in SECS.items()}[l["secondary_tileset"]]))
        cr = set(crowns(meta))
        for i, v in enumerate(cells):
            m = v & 0x3FF
            if m not in TIP_GROUNDS and m not in back:
                continue
            below = cells[i + W] & 0x3FF if i + W < len(cells) else None
            base = back.get(m, m)
            want = TIP_GROUNDS[base] if below in cr else base
            if want != m:
                out[i] = v & ~0x3FF | want; n += 1
        if out != cells and write:
            open(p, "wb").write(struct.pack("<%dH" % len(out), *out))
    print("kantu peak: %d tip cells" % n)
