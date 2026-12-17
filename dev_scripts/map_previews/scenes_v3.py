"""V3: the V2 rock scenes with lighter darks, after the owner's note that the originals never go that dark.

Measured on the vanilla previews: the cave mouth sits near brightness 73 and the darkest rock at 107-137.
So the darkest rock, leaf and pine tone is about 115-125 here, and only a cave mouth goes below 100.
"""
import scenes_v2 as V2

TONES = dict(
    kantu_falls=dict(r0="8b6e62", r1="a48b7b", r2="c5a48b", r3="e0c8a4", r4="f0e6cd", g0="4a9468", g1="6aac6a", w0="5a83c5"),
    mt_batok=dict(c0="414a5a", r0="7b7b83", r1="9c9894", r2="bab2a6", r3="d5cdbd", r4="f0ead9", g0="4a9468", g1="6ab46a", w0="5a9ca4"),
    mt_drake=dict(c0="4a4152", r0="946a5a", r1="b48062", r2="d59c73", r3="ecc594", m0="9c84ac", m1="bda0bd", g="9c8b4a"),
    frigo_cave=dict(c0="414a7b", i0="5a7bb4", i1="7b9ccd", r="9cb4de", i2="b4d5ee", i3="d5f2ff", tr="73739c", tr2="a49cbd"),
)


def gba(h):
    """Nearest colour the GBA can show (5 bits a channel)."""
    v = [min(31, round(int(h[i:i + 2], 16) * 31 / 255)) for i in (0, 2, 4)]
    return "".join("%02x" % (c << 3 | c >> 2) for c in v)


def scene(key):
    def draw():
        art = V2.Art
        V2.Art = lambda pal: art({**pal, **{k: gba(h) for k, h in TONES[key].items()}})
        V2.SOFT = True
        try:
            return getattr(V2, key)()
        finally:
            V2.Art, V2.SOFT = art, False
    return draw


for _k in TONES:
    globals()[_k] = scene(_k)
