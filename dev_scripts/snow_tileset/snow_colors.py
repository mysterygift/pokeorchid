# Orchid snow: the shared snow colour ramp and the General -> General_Snow palette remaps.
# Every colour is a multiple of 8 so it survives BGR555 unchanged.

SNOW_WHITE = (248, 248, 248)
SNOW_LIGHT = (232, 240, 248)
SNOW_BASE = (216, 224, 240)
SNOW_DRIFT = (192, 200, 232)
SNOW_SHADE = (160, 168, 216)
SNOW_DEEP = (120, 128, 184)

FROST_TEAL = (144, 200, 184)
LEAF_TEAL = (96, 168, 144)
PINE_TEAL = (64, 136, 120)
DARK_TEAL = (32, 80, 80)
DARKER_TEAL = (24, 56, 64)


def snap(c):
    return tuple(v & 0xF8 for v in c)


def _m(d):
    return {snap(k): v for k, v in d.items()}


# General grass ramp (slots 12-15 of palette 02, slot 15 of the others) -> snow
GRASS = _m({
    (164, 213, 197): SNOW_LIGHT,
    (115, 197, 164): SNOW_BASE,
    (65, 180, 131): SNOW_DRIFT,
    (24, 164, 106): SNOW_SHADE,
})
# Palette 02 leaves (trees, bushes): a cold teal ramp; the snow on them is drawn with the ground's snow slots
FOLIAGE = _m({
    (180, 255, 131): FROST_TEAL,
    (131, 197, 98): LEAF_TEAL,
    (57, 139, 49): PINE_TEAL,
    (57, 82, 0): DARK_TEAL,
})
# Palette 05 sand (paths, beaches) -> trodden snow, a little greyer than the fresh snow round it
SAND = _m({
    (238, 230, 164): (232, 232, 240),
    (222, 205, 131): (208, 208, 224),
    (213, 180, 106): (184, 184, 208),
    (205, 156, 82): (152, 152, 184),
})
# Palette 03 rock: the pale tops (cliff tops, the lit face of boulders) lie under snow; its greys go cold
ROCK = _m({
    (238, 213, 205): SNOW_WHITE,
    (222, 180, 164): (208, 208, 232),
    (213, 213, 213): SNOW_LIGHT,
    (189, 189, 189): SNOW_DRIFT,
})

# Field-effect OBJ palettes (tall grass rustle, long grass, footprints...), so they match the snowy ground
FLDEFF_1 = dict(GRASS)
FLDEFF_1.update(_m({
    (180, 255, 131): SNOW_WHITE,
    (131, 197, 98): FROST_TEAL,
    (57, 139, 49): PINE_TEAL,
    (74, 90, 8): DARK_TEAL,
    (49, 65, 0): DARKER_TEAL,
    (24, 164, 106): PINE_TEAL,  # the grass sprites' frond bodies: teal like the frosted tall grass tiles
}))
FLDEFF_0 = dict(SAND)


def remap_general(pals):
    """General's 16 palettes -> General_Snow's."""
    out = []
    for i, pal in enumerate(pals):
        m = {}
        if i < 6:
            m.update(GRASS)
        if i == 2:
            m.update(FOLIAGE)
        if i == 3:
            m.update(ROCK)
        if i == 5:
            m.update(SAND)
        out.append([m.get(snap(c), c) for c in pal])
    return out


def remap(pal, m):
    return [m.get(snap(c), c) for c in pal]
