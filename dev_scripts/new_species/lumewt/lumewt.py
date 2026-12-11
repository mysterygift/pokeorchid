#!/usr/bin/env python3
"""Lumewt: the Glow Newt Pokemon (basic of 2). Drawn from the 2011 'Chameleon Pokemon' concept
sheets the owner is studying, recast as a newt.

    .venv/bin/python dev_scripts/new_species/lumewt/lumewt.py OUTDIR

Signature: a huge swept-back teal casque over a pale lower jaw, turret eyes in concentric
green / yellow / blue rings ringed by purple spots, and a curled poison-sac tail.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites",
                                "scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import common  # noqa: E402
import model3d  # noqa: E402

d = Design("Lumewt")
d.ramp("teal", "#3a9eb0")
d.ramp("jaw", "#cce0a0", n=3, outline=False)
d.ramp("spot", "#b070c8", n=3, outline=False)
d.color("ring", "#38c060")
d.color("iris", "#f0e030")
d.shiny_ramp("teal", "#3a5ab8")
d.shiny_ramp("spot", "#e07090")
d.refs = ["kecleon", "mudkip", "lotad"]
d.footprint = "claw"
d.meta = {
    "name": "Lumewt", "category": "Glow Newt", "types": ["POISON", "DARK"],
    "abilities": ["POISON_TOUCH", "ILLUMINATE", "MERCILESS"],
    "stats": {"hp": 50, "atk": 58, "def": 45, "spa": 42, "spd": 45, "spe": 65},
    "chain": 2, "stage": 0, "evolves": {"to": "Gyrewt", "level": 28},
    "catchRate": 190, "expYield": 61, "growthRate": "MEDIUM_SLOW",
    "eggGroups": ["WATER_1", "MONSTER"], "genderFemale": 50, "eggCycles": 20,
    "height": 4, "weight": 52, "bodyColor": "BLUE",
    "dex": "At night its eyes glow to lure moths in.\nWhen one comes close, its poisoned\ntongue "
           "lashes out faster than the eye\ncan follow. It moves in jerky starts.",
    "biome": "mangrove (night)", "maps": ["MoongroveMarsh", "SouthTosaReserve4"],
    "levels": [9, 14],
    "role": "night-only marsh ambusher; Poison/Dark is new to Tosa's early dex",
    "frontAnim": "ANIM_H_JUMPS", "backAnim": "BACK_ANIM_JOLT_RIGHT",
    "levelUp": [[1, "LICK"], [1, "POISON_STING"], [5, "FLASH"], [8, "QUICK_ATTACK"],
                [12, "BITE"], [16, "POISON_FANG"], [20, "CONFUSE_RAY"], [24, "SUCKER_PUNCH"],
                [28, "POISON_JAB"], [32, "TOXIC"]],
}

TEAL_DARK = "teal:0"
RINGS = {"G": "ring", "Y": "iris", "B": TEAL_DARK}


def build(open_mouth=False):
    """Lumewt sitting on its rump, feet sprawled out in front, hands resting on its belly.
    open_mouth=True is the B frame: the jaw drops and the tongue shoots out along the line of
    the face (towards the camera, so it is drawn foreshortened, club tip nearest)."""
    m = Model()
    for p, r in (("tail", "teal"), ("legs", "teal"), ("toes", "spot"), ("body", "teal"),
                 ("arms", "teal"), ("fingers", "spot"), ("gullet", "teal"), ("jaw", "jaw"),
                 ("head", "teal"), ("tongue", "spot")):
        m.part(p, r, **({"tone": 0, "shade": False} if p == "gullet" else
                         {"cover": 0.3} if p == "fingers" else {}))

    # -- tail: a coiled poison sac behind it on the ground (a disc with a dark spiral)
    TC, TR = (-5.2, 4.6, -0.6), (3.7, 3.7, 1.4)
    m.tube("tail", [(-2.6, 2.6, 0), (-3.8, 1.4, -0.3), (TC[0] + 1.0, TC[1] - 3.3, -0.6)],
           [1.6, 1.4, 1.3])
    m.ellipsoid("tail", TC, TR)
    for side in (1, -1):
        m.mouth(common.on_disc(common.spiral(TC, 3.1, 1.8, 0, start=-80, shrink=0.88), TC, TR,
                               side, lift=0.05), TEAL_DARK)

    # -- legs sprawled out in front, soles to the viewer, pointed toes up
    for z in (2.4, -2.4):
        zz = 1 if z > 0 else -1
        m.tube("legs", [(0.8, 2.4, z), (3.0, 1.5, z + zz * 1.6), (5.0, 1.1, z + zz * 2.6)],
               [1.8, 1.5, 1.3])
        m.cone("toes", (5.4, 1.3, z + zz * 2.8), (6.2, 3.1, z + zz * 3.4), 1.0)

    # -- chubby body sat on the ground, big pale belly
    m.ellipsoid("body", (-0.3, 5.0, 0), (3.9, 4.5, 3.8))
    m.paint("belly", "body", "jaw", (3.0, 5.0, 0.6), (2.6, 3.8, 3.6))

    # -- arms bent, hands resting on the belly, fingers lying across it
    for z in (3.3, -3.3):
        zz = 1 if z > 0 else -1
        m.tube("arms", [(0.6, 7.8, z), (1.6, 5.8, z + zz * 0.7), (3.7, 4.9, zz * 1.8)],
               [1.25, 1.05, 1.0])
        m.paint("hand%d" % (zz > 0), "arms", "spot", (3.9, 4.9, zz * 1.6), (0.9, 1.3, 1.1))
        m.cone("fingers", (4.0, 5.4, zz * 1.6), (4.7, 5.6, zz * 0.4), 0.7)
        m.cone("fingers", (4.0, 4.5, zz * 1.5), (4.7, 4.3, zz * 0.4), 0.65)

    # -- head: broad pale jaw under a bell-shaped casque with a flat brim, sweeping back to a
    #    point that hangs down behind
    HC, HR = (0.8, 14.8, 0), (6.6, 5.4, 5.6)
    BRIM = [((0, 10.9, 0), (0, -1, 0))]
    with m.joint("head", (0.4, 9.2, 0)):
        if open_mouth:
            m.ellipsoid("gullet", (3.2, 10.0, 0), (4.0, 1.4, 3.8))
            m.ellipsoid("jaw", (3.2, 8.4, 0), (4.4, 1.9, 4.2))
            m.tube("tongue", [(4.6, 9.9, 0), (8.0, 9.4, 0), (11.4, 8.8, 0)], [0.9, 0.8, 0.8])
            m.ellipsoid("tongue", (12.2, 8.5, 0), (1.9, 1.6, 1.9))
        else:
            m.ellipsoid("jaw", (3.0, 10.3, 0), (4.6, 2.5, 4.4))
        m.ellipsoid("head", HC, HR, cuts=BRIM)
        m.ellipsoid("head", (-3.0, 15.6, 0), (5.6, 4.8, 4.6), cuts=BRIM)
        m.tube("head", [(-5.0, 15.0, 0), (-8.8, 12.6, 0), (-11.6, 8.6, 0)], [4.0, 2.6, 0.0],
               flat=0.7, flat_axis="side")
        # purple spots: a tall oval over each eye, round spots fore and aft of it
        m.paint("brow", "head", "spot", m.on(HC, HR, 54, 22), (1.6, 2.7, 1.9), rot=(0, -15, 0),
                mirror=True)
        m.paint("dotf", "head", "spot", m.on(HC, HR, 24, -14), (1.3, 1.3, 1.5), mirror=True)
        m.paint("dotb", "head", "spot", m.on(HC, HR, 74, -20), (1.4, 1.3, 1.5), mirror=True)
        common.target_eye(m, m.on(HC, HR, 46, -12), 8, RINGS)
    return m


YAW = float(os.environ.get("YAW", 40))
TURN = {"head": (0, 0, 0)} if YAW == 90 else {"head": tuple(
    float(v) for v in os.environ.get("COCK", "-6,4,-16").split(","))}
m = build()
fp = d.front3d(m, height=40, plan="biped", yaw=YAW, turns=TURN)
d.back3d(m, plan="biped")


def save_b(outdir):
    """Render the open-mouth B frame with the A frame's exact camera, scale and offset, on the
    A frame's palette, as front_b.png (anim_frames.py stacks it under front.png)."""
    from PIL import Image
    pb = model3d.Pose3D(d, "front", build(open_mouth=True), fp.yaw, fp.elev, fp.S, fp.ox, fp.oy,
                        fp.turns)
    grid = d.render(pb)
    pal = [tuple(d.palette[i]) for i in range(len(d.palette))]
    im = Image.new("P", (64, 64))
    im.putpalette([c for p in pal for c in p] + [0] * (768 - 3 * len(pal)))
    for y in range(64):
        for x in range(64):
            k = grid[y][x]
            if k is None:
                continue
            c = tuple(d._colour(k))
            i = min(range(1, len(pal)), key=lambda j: sum((a - b) ** 2 for a, b in zip(pal[j], c)))
            im.putpixel((x, y), i)
    im.save(os.path.join(outdir, "front_b.png"))


if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "out", "lumewt")
    print(d.save(out))
    save_b(out)
