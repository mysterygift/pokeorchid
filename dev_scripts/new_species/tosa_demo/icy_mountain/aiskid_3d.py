#!/usr/bin/env python3
"""Aiskid (3D rebuild) - Ice kid-goat, basic of Aiskid -> Glacibex (Ice Stone).

Replaces the 2D drawing in aiskid.py (owner: 2D fronts read side-on / big-headed / same eyes).
Species data (d.meta) is taken unchanged from aiskid.py. Renders to ./aiskid/.

Model: woolly barrel + chest ruff (one wool part), short slate legs with dark hooves, wool tail
puff; head joint at the neck holds the slate skull + muzzle, a wool forelock, two stubby ice
horn buds curling back (signature) and floppy side ears with pink insides.
Eyes: `iris` style with an ice-blue iris (soft, friendly basic). Refs: mareep, eevee, skitty.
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


d = Design("Aiskid")
d.ramp("wool", tones=["#485070", "#a0a8c8", "#d0d8e8", "#f8f8f8"], has_outline=True)  # light tone = white (shares its index)
d.ramp("hide", "#7484bc", n=3)
d.ramp("ice", "#78c8f0", n=3)
d.ramp("pink", tones=["#e098a8"], has_outline=False)
d.ramp("hoof", tones=["#383c60"], has_outline=False)
d.shiny_ramp("wool", tones=["#685038", "#c8a878", "#e8d0a0", "#f8f0d0"])
d.shiny_ramp("hide", "#a87058")
d.shiny_ramp("ice", "#f0a0c8")
d.shiny_ramp("pink", tones=["#e0a0b0"])
d.shiny_ramp("hoof", tones=["#503828"])
d.refs = ["mareep", "ponyta", "stantler", "swinub"]
d.footprint = "hoof"
d.meta = old_meta("aiskid")

m = Model()
for p, r in (("tail", "wool"), ("legs", "hide"), ("hooves", "hoof"), ("body", "wool"),
             ("head", "hide"), ("ears", "hide"), ("forelock", "wool"), ("horns", "ice")):
    m.part(p, r)

HEAD_C, HEAD_R = (7.4, 12.8, 0), (4.3, 4.1, 4.1)

# compact basic: body length ~12 vs head diameter ~8 (0.65)
m.ellipsoid("body", (-1.0, 7.4, 0), (5.6, 4.6, 4.8))
m.ellipsoid("body", (2.6, 8.0, 0), (3.6, 4.3, 4.5))                 # chest ruff
for c, r in (((-2.6, 11.0, 0), 2.5), ((0.8, 11.4, 0), 2.3), ((-5.4, 9.2, 0), 2.4)):
    m.ellipsoid("body", c, r)                                          # wool clumps on the back
# shaggy wool outline: tufts on the back/rump and a chest ruff that hangs down
m.tufts("body", (-1.0, 7.4, 0), (5.6, 4.6, 4.8), az=(-160, 160), el=(15, 70), n=12, length=2.4, width=1.4)
m.tufts("body", (2.6, 8.0, 0), (3.6, 4.3, 4.5), az=(-60, 60), el=(-45, -5), n=6, length=2.2, width=1.3,
        sweep=(0.1, -0.9))
m.texture("body", "fur", size=2.0, density=0.8)
m.cut("body", (0, 3.8, 0), (0.15, -1.0, 0))                     # flat belly line, less balloon-round
with m.joint("tail", (-6.0, 9.6, 0)):
    m.ellipsoid("tail", (-6.9, 10.4, 0), (2.2, 2.2, 2.0))
    m.tufts("tail", (-6.9, 10.4, 0), (2.2, 2.2, 2.0), az=(140, 220), el=(0, 50), n=4, length=1.8, width=1.1)
# short but slim straight-jointed legs (Mareep/Ponyta-like, ~11% of height for a stubby basic),
# zigzag hind legs and small wedge hooves
m.legs4("legs", 2.6, -4.0, 2.6, 5.6, radii=(1.35, 0.85, 0.72), hind_hock=-0.7, hind_knee=0.6,
        foot_kind="hoof", foot_part="hooves")

with m.joint("head", (4.4, 10.0, 0), scale=0.86):   # keeps the head in the 0.30-0.36 band
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.box("head", (10.6, 11.1, 0), (2.2, 1.6, 1.9), rot=(0, -15, 0), bevel=0.75)   # short wedge muzzle
    m.cut("head", (9.0, 9.2, 0), (0.2, -1.0, 0))                     # flat chin / jaw line
    m.ellipsoid("forelock", (7.0, 16.4, 0), (2.9, 1.8, 3.0))
    m.ellipsoid("forelock", (5.4, 16.0, 0), (2.2, 1.6, 2.6))
    m.tufts("forelock", (7.0, 16.4, 0), (2.9, 1.8, 3.0), az=(-60, 60), el=(10, 40), n=5, length=1.8, width=1.1,
            sweep=(0.5, -0.5))
    # horn buds: curl up and back from the forelock, cracked like lake ice
    m.tube("horns", [(7.2, 16.2, 1.5), (6.8, 18.9, 1.9), (5.3, 20.5, 2.2), (4.0, 20.8, 2.3)],
           [1.15, 0.95, 0.6, 0.0], mirror=True, sharp=True, squash=(0.7, 1.0))   # faceted crystal buds
    m.texture("horns", "cracks", size=1.4, density=0.6)
    # floppy ears out to the sides, drooping a little
    m.ellipsoid("ears", (5.8, 13.6, 4.4), (1.3, 0.8, 2.3), rot=(15, 0, -25), mirror=True)
    m.paint("earin", "ears", "pink", (6.3, 13.7, 4.6), (0.9, 0.6, 1.7), rot=(15, 0, -25), mirror=True, shade=False)
    m.eye(m.on(HEAD_C, HEAD_R, 34, 2), h=4, style="iris", iris="ice", mirror=True)
    m.dot((12.8, 11.6, 0))
    m.mouth([(12.0, 10.0, 0.9), (12.4, 9.7, 0), (12.0, 10.0, -0.9)], "hide:0")

# curious kid: near forehoof raised, head cocked, tail up
d.front3d(m, height=40, plan="quadruped", pose="paw_up")
d.back3d(m, plan="quadruped", yaw=216, turns={"head": -30}, back_ratio=1.5)

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "aiskid")))
