"""Shared materials for the tiger line (12 tigercub -> 13 tiger): same ramps, red bolt mark and
eye style, so the two read as one evolution line. Imported by tigercub_3d.py and tiger_3d.py."""

EYE = dict(style="bead")          # both stages: dark bead with a glint, as both references


def ramps(d):
    # tones[0] is each material's outline tone, then dark -> light (from refmatch palette)
    d.ramp("fur", tones=["#8a4f26", "#d29515", "#eabc28", "#f8dc50"], has_outline=True)   # yellow
    d.ramp("white", tones=["#85755c", "#c9bf9c", "#e6e2d6", "#f8f6f0"], has_outline=True)           # muzzle / chest
    d.ramp("stripe", tones=["#2b271c", "#494330", "#615b47"], has_outline=True)          # stripes, ears
    d.ramp("red", tones=["#a02828", "#df4242"], has_outline=False)                       # bolt mark
    d.shiny_ramp("fur", tones=["#6c4c3c", "#c0a088", "#dcc4ac", "#f0e0cc"])            # shiny: pale snow tiger
    d.shiny_ramp("red", tones=["#285ca0", "#4288df"])


def bolt(m, host, c, size):
    """The red lightning mark painted on `host` at the chest point c: a zigzag of three thin
    strokes (diagonal, short jog, diagonal) across the chest (the chest faces +x, so the bolt
    lies in the y-z plane). size = overall height in model units."""
    x, y, z = c
    s = size / 6.0
    for dz, dy, ln, roll in ((1.2, 1.7, 1.9, 40), (0.2, 0.0, 1.5, 90), (-0.8, -1.7, 1.9, 40)):
        m.paint("bolt", host, "red", (x, y + dy * s, z + dz * s), (2.5 * s, ln * s, 0.85 * s),
                rot=(0, 0, roll))
