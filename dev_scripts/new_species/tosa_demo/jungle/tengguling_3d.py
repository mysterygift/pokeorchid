#!/usr/bin/env python3
"""Tengguling -> Sisikuat rebuilt with the 3D pipeline (model3d). Species data is reused from
tengguling.py unchanged; only the art is new. Renders over the old output dirs.

    .venv/bin/python dev_scripts/new_species/tosa_demo/jungle/tengguling_3d.py [tengguling|sisikuat] [OUTDIR]
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import tengguling as old  # noqa: E402  (2D version: only its d.meta is reused)



def scale_rows(m, parts, rows):
    """Shingled scale rows: each row is one big flattened ellipsoid lying over the back, rows
    alternate between parts so each row edge gets a Gen 3 overlap line. rows: (c, r, rot)."""
    for i, (c, r, rot) in enumerate(rows):
        m.ellipsoid(parts[i % len(parts)], c, r, rot=rot)


# ============================================================== Tengguling
def tengguling():
    d = Design("Tengguling")
    d.ramp("scale", "#c08848", step=38)
    d.ramp("skin", "#ecc0a0", n=3)
    d.color("nose", "#c86878")
    d.shiny_ramp("scale", "#6898a0")
    d.refs = ["sandshrew", "phanpy", "zigzagoon", "cubone"]
    d.footprint = "claw"
    d.meta = dict(old.tengguling().meta)

    m = Model()
    for p in ("tail", "legs", "body", "hoodA", "hoodB"):
        m.part(p, "scale")
    for p in ("rowA", "rowB", "tailA", "tailB"):
        m.part(p, "scale", line="tone")
    m.part("head", "skin")
    body_joint = m.joint("body", (-4.5, 1.0, 0))   # whole model, so the pose can rear it up
    body_joint.__enter__()
    # barrel: soft belly underneath, scales over the back in shingled rows (head side on top)
    m.ellipsoid("body", (0.6, 7.2, 0), (6.8, 5.0, 4.8))                      # deep chest
    m.ellipsoid("body", (-3.8, 6.8, 0), (3.6, 4.0, 3.8))                     # narrower rump
    m.paint("belly", "body", "skin", (1.5, 2.6, 0), (6.0, 2.6, 4.0))
    # shingled scale rows over the back: one big plate per row, rows alternate between two
    # parts so each row's trailing edge gets a line; plates pitch back like roof tiles
    scale_rows(m, ("rowA", "rowB"), [
        ((-5.4, 8.6, 0), (2.6, 4.0, 4.7), (0, 28, 0)),
        ((-2.4, 9.2, 0), (2.8, 4.6, 5.4), (0, 24, 0)),
        ((0.8, 9.5, 0), (2.9, 4.8, 5.6), (0, 20, 0)),
        ((3.9, 9.3, 0), (2.6, 4.5, 5.3), (0, 16, 0)),
    ])
    # serrated back: a flat scale point sticking up-and-back from the top of each row
    for (x, ytop), part in zip(((-5.4, 12.2), (-2.4, 13.4), (0.8, 13.9), (3.9, 13.4)),
                               ("rowA", "rowB", "rowA", "rowB")):
        m.cone(part, (x - 0.4, ytop - 1.2, 0), (x - 3.0, ytop + 1.6, 0), 1.9, flat=0.4)
    # legs: thin straight-jointed stumps (sandshrew/phanpy-thin, ~4 px), small clawed feet
    m.legs4("legs", 4.2, -4.2, 3.0, 5.2, radii=(1.6, 1.1, 0.9), foot_kind="claw")
    # broad flat tail, thick at the root and tapering to a thin curled tip; plated rows and a
    # scale texture. On a joint so the pose can lift it.
    with m.joint("tail", (-6.0, 7.5, 0)):
        tail = [(-6.5, 7, 0), (-10, 8.2, 0), (-12.2, 11.6, 0), (-11.8, 15.4, 0), (-9.2, 17.4, 0), (-7.4, 16.6, 0)]
        m.tube("tail", tail, [3.4, 3.1, 2.4, 1.7, 1.0, 0.5], flat=[0.8, 0.75, 0.7, 0.7, 0.8, 1.0])
        scale_rows(m, ("tailA", "tailB"), [
            ((-11.6, 15.2, 0), (1.8, 1.6, 1.6), (0, 20, 0)),
            ((-12.3, 11.8, 0), (2.4, 2.2, 2.2), (0, -10, 0)),
            ((-10.2, 8.6, 0), (2.8, 2.6, 2.8), (0, -40, 0)),
        ])
    # head on a joint at the neck: pale face, hood of two big scales, pointed snout
    HEAD_C, HEAD_R = (8.6, 10.6, 0), (4.4, 4.1, 4.4)
    with m.joint("head", (5.8, 9.0, 0)):
        m.ellipsoid("head", HEAD_C, HEAD_R)
        m.ellipsoid("head", (12.8, 9.0, 0), (3.4, 1.8, 1.9), rot=(0, -16, 0))      # snout
        m.cut("head", (0, 7.0, 0), (0, -1, 0.0))                                    # flat jaw line
        # hood: bevelled plates (angular, not balloons), each tipped back like a roof tile
        m.box("hoodB", (6.6, 13.2, 0), (3.0, 1.3, 3.8), rot=(0, 30, 0), bevel=0.75)
        m.box("hoodA", (9.2, 14.0, 0), (2.9, 1.3, 3.4), rot=(0, 20, 0), bevel=0.75)
        m.box("hoodB", (11.2, 13.4, 0), (1.8, 1.0, 2.6), rot=(0, 8, 0), bevel=0.75)
        m.cone("hoodA", (6.2, 14.4, 0), (3.2, 16.2, 0), 1.4, flat=0.45)              # crown point
        m.eye(m.on(HEAD_C, HEAD_R, 27, 9), h=4, style="bead", mirror=True)
        m.dot((16.0, 8.1, 0), "nose")
        m.dot((15.9, 7.8, 0.6), "nose")
        m.mouth([(13.8, 7.3, 1.0), (14.3, 7.1, 0), (13.8, 7.3, -1.0)], "skin:0")
        m.dot(m.on(HEAD_C, HEAD_R, 52, -18), "nose", mirror=True)                 # blush
    body_joint.__exit__(None, None, None)
    # surface detail: a scale texture over the plates and tail (pinned, so front and back agree)
    for p in ("rowA", "rowB", "tail", "tailA", "tailB", "hoodA", "hoodB"):
        m.texture(p, "scales", size=2.6)
    # dynamic pose: trotting (stride), head cocked curiously, tail lifted
    d.front3d(m, height=35, plan="quadruped", pose="stride", turns={"head": (14, 2, -5), "tail": (0, 10, 0)})
    d.back3d(m, plan="quadruped")
    return d


# ============================================================== Sisikuat
def sisikuat():
    d = Design("Sisikuat")
    sc = d.ramp("scale", "#b07838", step=36)
    sc.tones[-1] = (248, 232, 160)            # brass glint: the highlight goes almost white
    d.ramp("skin", "#e8b898", n=3)
    d.ramp("claw", "#d8d0c0", n=3, outline=False)
    d.shiny_ramp("scale", "#5890a0")
    d.refs = ["sandslash", "nidoking", "marowak", "kangaskhan"]
    d.footprint = "claw"
    d.meta = dict(old.sisikuat().meta)

    m = Model()
    for p in ("tail", "legs", "body", "arms", "hoodA", "hoodB"):
        m.part(p, "scale")
    for p in ("rowA", "rowB", "tailA", "tailB"):
        m.part(p, "scale", line="tone")
    m.part("head", "skin")
    m.part("claws", "claw")
    # tail: broad counterweight held out low behind, the tip curling up; ringed with plates
    # (broad and flat at the root, tapering to a thin hooked tip; on a joint so it can lift)
    with m.joint("tail", (-3.0, 7.0, 0)):
        tail = [(-3, 7, 0), (-8, 5, 0), (-12.5, 5.2, 0), (-15.5, 7.8, 0), (-15.5, 12, 0), (-13.5, 14, 0)]
        m.tube("tail", tail, [3.8, 3.4, 2.8, 2.0, 1.2, 0.5], flat=[0.8, 0.7, 0.7, 0.75, 0.85, 1.0])
        scale_rows(m, ("tailA", "tailB"), [
            ((-15.2, 8.0, 0), (2.0, 2.2, 2.0), (0, 40, 0)),
            ((-12.4, 5.4, 0), (2.6, 2.8, 2.6), (0, 0, 0)),
            ((-8.4, 5.4, 0), (2.8, 3.4, 3.2), (0, -20, 0)),
        ])
    # legs: planted wide, feet forward, big thighs
    # legs: straight-jointed (knee forward), solid thigh tapering to a thin ankle, clawed feet
    for name, sz in (("leg_l", 1), ("leg_r", -1)):
        m.leg("legs", name, (-0.4, 8.0, 2.8 * sz), (1.0, 0.6, 3.6 * sz), radii=(2.3, 1.3, 1.0),
              knee=1.1, foot_kind="claw")
    # torso: upright, leaning forward a touch; bare cream belly at the front
    m.ellipsoid("body", (0, 10.4, 0), (4.4, 6.6, 4.4), rot=(0, -8, 0))
    m.ellipsoid("body", (0.4, 14.6, 0), (3.8, 3.2, 5.4))                      # broad shoulders
    m.paint("belly", "body", "skin", (3.2, 10.5, 0), (2.6, 6.2, 3.6))
    # plates over the back and shoulders, alternating parts so each row edge gets a line
    # (bevelled boxes: flat-faced armour with corners, not balloons; a flat scale point juts
    # back from each one so the back contour is serrated)
    for i, (c, r, rot) in enumerate([
            ((-1.8, 6.8, 0), (3.0, 2.6, 4.8), (0, -30, 0)),
            ((-1.6, 10.6, 0), (3.2, 2.8, 5.1), (0, -20, 0)),
            ((-1.0, 14.4, 0), (3.0, 2.6, 5.0), (0, -10, 0)),
            ((0.0, 17.0, 0), (2.6, 2.0, 4.4), (0, 0, 0))]):
        part = ("rowA", "rowB")[i % 2]
        m.box(part, c, r, rot=rot, bevel=0.75)
        m.cone(part, (c[0] - 2.2, c[1] - 0.8, 0), (c[0] - 5.0, c[1] - 2.4, 0), 1.6, flat=0.4)
    # arms in an action pose: elbows out, claws raised forward
    # (each arm on its own shoulder joint so the pose can raise one: thick upper arm, thin wrist)
    for name, sz in (("arm_l", 1), ("arm_r", -1)):
        with m.joint(name, (0.8, 15.0, 4.4 * sz)):
            m.tube("arms", [(0.8, 15.0, 4.6 * sz), (2.6, 12.0, 7.2 * sz), (5.6, 13.4, 7.6 * sz)],
                   [1.8, 1.1, 1.0], sharp=True)                       # tapered, angled elbow
            for dy, dz in ((1.2, 0.6), (0.0, 0.0), (-1.2, -0.6)):
                m.cone("claws", (6.0, 13.4 + dy, (7.6 + dz) * sz), (10.6, 14.6 + dy * 1.6, (7.4 + dz) * sz), 1.0,
                       flat=0.55)
    # head on the neck joint: crest of swept-back plates, long pangolin snout
    HEAD_C, HEAD_R = (2.6, 20.6, 0), (4.3, 4.0, 4.2)
    with m.joint("head", (1.0, 16.5, 0)):
        m.ellipsoid("head", HEAD_C, HEAD_R)
        m.ellipsoid("head", (7.0, 18.6, 0), (3.6, 1.8, 1.9), rot=(0, -20, 0))       # snout
        m.cut("head", (0, 17.2, 0), (0, -1, 0))                                     # square jaw
        m.box("hoodB", (0.2, 23.6, 0), (3.4, 1.4, 4.0), rot=(0, 35, 0), bevel=0.72)
        m.box("hoodA", (2.8, 24.2, 0), (3.0, 1.3, 3.4), rot=(0, 22, 0), bevel=0.72)
        m.box("hoodB", (5.0, 23.4, 0), (2.0, 1.0, 2.6), rot=(0, 10, 0), bevel=0.72)
        m.cone("hoodA", (-0.5, 24.5, 0), (-7.0, 30.0, 0), 2.6, flat=0.4)            # crest blade
        m.cone("hoodB", (2.6, 25.0, 0), (-1.6, 29.0, 0), 1.8, flat=0.4)
        m.eye(m.on(HEAD_C, HEAD_R, 34, 8), h=3, style="fierce", iris="scale", mirror=True)
        m.dot((10.4, 17.4, 0), "black")
        m.mouth([(8.0, 16.6, 1.0), (8.7, 16.3, 0), (8.0, 16.6, -1.0)], "skin:0")
    # surface detail: scale texture on the plates, tail and crest
    for p in ("rowA", "rowB", "tail", "tailA", "tailB", "hoodA", "hoodB"):
        m.texture(p, "scales", size=2.6)
    # dynamic pose: near arm raised high for a claw swipe, far arm guarding, tail lifted,
    # head lowered and cocked into the strike
    d.front3d(m, height=54, plan="biped", turns={"head": (-14, -2, -6), "arm_l": (0, 50, 0),
                                                  "arm_r": (0, 10, 0), "tail": (-45, 10, 0)})
    d.back3d(m, plan="biped", turns={"arm_l": (0, 50, 0)})
    return d


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "tengguling"
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, which)
    print(globals()[which]().save(out))
