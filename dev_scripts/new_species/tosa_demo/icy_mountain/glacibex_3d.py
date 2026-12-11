#!/usr/bin/env python3
"""Glacibex (3D rebuild) - Ice/Fighting glacier ibex, final of Aiskid -> Glacibex (Ice Stone).

Replaces the 2D drawing in glacibex.py. Species data (d.meta) is taken unchanged from
glacibex.py. Renders to ./glacibex/.

Model: slate barrel + deep chest on medium-long legs (near foreleg raised in a prance), a woolly
shoulder mane and belly kept from Aiskid, short wool tail; head joint at the neck holds a
narrow skull + pale muzzle, goat beard, side ears and the signature: two huge ridged scimitar
horns of glacier ice sweeping back over the body (ridges = thin dark paint bands).
Eyes: `iris` (ice iris) with brow="angry" - a confident final. Refs: stantler, houndoom, absol, tauros.
"""
import importlib.util
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = "/Users/arandavies/Documents/pokedev"
sys.path.insert(0, os.path.join(ROOT, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402


def old_meta(name):
    spec = importlib.util.spec_from_file_location(name + "_2d", os.path.join(HERE, name + ".py"))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return dict(mod.d.meta)


d = Design("Glacibex")
d.ramp("wool", tones=["#485070", "#a0a8c8", "#d0d8e8", "#f8f8f8"], has_outline=True)  # light tone = white (shares its index)
d.ramp("hide", "#7484bc", n=3)
d.ramp("ice", "#78c8f0", n=3)
d.ramp("hoof", tones=["#383c60"], has_outline=False)
d.shiny_ramp("wool", tones=["#685038", "#c8a878", "#e8d0a0", "#f8f0d0"])
d.shiny_ramp("hide", "#a87058")
d.shiny_ramp("ice", "#f0a0c8")
d.shiny_ramp("hoof", tones=["#503828"])
d.refs = ["stantler", "rapidash", "tauros", "absol", "girafarig"]
d.footprint = "hoof"
d.meta = old_meta("glacibex")

m = Model()
for p, r in (("tail", "wool"), ("legs", "hide"), ("hooves", "hoof"), ("body", "hide"), ("mane", "wool"),
             ("head", "hide"), ("beard", "wool"), ("ears", "hide"), ("horns", "ice")):
    m.part(p, r)

HEAD_C, HEAD_R = (11.6, 21.0, 0), (3.9, 3.5, 3.4)

# body tapers: deep chest, slimmer loins
m.tube("body", [(-7.5, 13.4, 0), (-2.0, 13.0, 0), (3.5, 13.6, 0), (6.0, 14.2, 0)], [4.0, 4.6, 5.2, 4.8])
m.paint("belly", "body", "wool", (0.5, 8.6, 0), (7.5, 2.4, 4.0))
m.texture("body", "fur", size=2.6, density=0.35)
with m.joint("tail", (-8.6, 15.0, 0)):
    m.tail("tail", "tuft", (-8.6, 15.0, 0), length=3.2, width=1.5, lift=55)
# thin, straight-jointed legs (Stantler/Ponyta: 3-5 px): thigh ~0.12 x body length, slim
# cannons, zigzag hind legs (stifle forward, hock back) and small wedge hooves
LR, HR = (1.7, 0.85, 0.7), (1.95, 0.85, 0.7)
m.leg("legs", "leg_fr", (5.4, 11.5, -2.6), (5.8, 0.42, -2.7), LR, knee=-0.25, foot_kind="hoof", foot_part="hooves")
for nm, z in (("leg_hl", 2.6), ("leg_hr", -2.6)):
    m.leg("legs", nm, (-5.8, 11.5, z), (-5.6, 0.42, z * 1.04), HR, knee=0.9, hock=-1.3, foot_kind="hoof",
          foot_part="hooves")
# near foreleg built mid-prance: knee lifted forward, cannon hanging, hoof tucked
m.leg("legs", "leg_fl", (5.4, 11.5, 2.6), (11.4, 5.4, 2.9), LR, knee=(2.4, 1.6, 0.2), foot_kind="hoof",
      foot_part="hooves")
# woolly shoulder mane (kept from Aiskid), shaggy edge hanging down
m.ellipsoid("mane", (5.8, 16.0, 0), (4.2, 4.8, 5.9))
m.ellipsoid("mane", (3.2, 17.4, 0), (2.8, 2.6, 4.2))
m.ellipsoid("mane", (7.2, 13.2, 0), (2.4, 2.8, 3.6))
m.tufts("mane", (5.8, 16.0, 0), (4.2, 4.8, 5.9), az=(-175, 175), el=(-55, 35), n=16, length=3.0, width=1.5,
        sweep=(-0.3, -0.9))
m.texture("mane", "fur", size=1.8, density=0.7)

with m.joint("head", (7.6, 17.5, 0)):
    m.tube("body", [(6.8, 16.5, 0), (9.6, 19.6, 0)], [2.6, 2.3])        # neck (merges with body)
    m.ellipsoid("head", HEAD_C, HEAD_R, rot=(0, -12, 0))
    m.box("head", (15.0, 19.0, 0), (2.9, 1.7, 1.8), rot=(0, -22, 0), bevel=0.72)   # wedge muzzle
    m.cut("head", (11.6, 23.9, 0), (0.25, 1.0, 0))                  # flat brow / skull top
    m.cut("head", (13.0, 17.6, 0), (0.15, -1.0, 0))                 # straight jaw line
    m.paint("muzzlep", "head", "wool", (16.8, 18.6, 0), (2.0, 1.9, 2.4))
    m.tube("beard", [(14.8, 17.6, 0), (14.9, 15.6, 0), (14.4, 13.4, 0)], [1.4, 1.1, 0.0])
    m.tufts("beard", (14.8, 16.0, 0), (1.2, 2.0, 1.2), az=(-40, 40), el=(-70, -30), n=3, length=1.2, width=0.6)
    m.cone("ears", (9.8, 21.8, 2.6), (8.6, 22.6, 5.6), 1.1, flat=0.45, mirror=True)   # pointed flat ears
    horn = [(11.0, 23.2, 1.3), (9.8, 26.0, 1.7), (6.5, 28.3, 2.2), (2.0, 28.8, 2.6),
            (-2.6, 27.2, 2.9), (-5.8, 23.8, 3.0)]
    m.tube("horns", horn, [1.75, 1.6, 1.3, 0.95, 0.55, 0.0], mirror=True, sharp=True, squash=(0.75, 1.0))  # faceted blade
    m.texture("horns", "cracks", size=1.6, density=0.5)
    for c in ((10.4, 25.2, 1.6), (8.6, 27.4, 1.9), (6.0, 28.6, 2.2), (3.2, 29.0, 2.5), (0.2, 28.6, 2.7), (-2.6, 27.4, 2.9)):
        m.paint("ridge", "horns", "hoof", c, (0.35, 1.8, 1.8), rot=(0, 0, 0), mirror=True, shade=False)
    m.eye(m.on(HEAD_C, HEAD_R, 32, 8, rot=(0, -12, 0)), h=3, style="iris", iris="ice", brow="angry", mirror=True)
    m.dot((17.5, 19.3, 0))
    m.mouth([(16.4, 17.6, 0.9), (16.9, 17.4, 0), (16.4, 17.6, -0.9)], "hide:0")

# proud prance: head and tail up, near foreleg lifted high
d.front3d(m, height=54, plan="quadruped", pose="proud", turns={"head": -4, "leg_hl": (0, -10, 0), "leg_fr": (0, -6, 0)})
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "glacibex")))
