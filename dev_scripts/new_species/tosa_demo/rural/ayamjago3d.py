#!/usr/bin/env python3
"""Ayamjago (3D rebuild) - kampung rooster, single stage (Normal/Fighting).

Same species data as ayamjago.py (imported unchanged); only the art is rebuilt as a
model3d.Model with the bird camera. Signature: a towering fountain of glossy green-black
sickle tail feathers, a big red comb, golden hackle cape. Cocky -> `angry` eyes.

    .venv/bin/python dev_scripts/new_species/tosa_demo/rural/ayamjago3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import ayamjago as old  # noqa: E402  (2D version: only its d.meta is reused)


d = Design("Ayamjago")
d.ramp("gold", "#e09830", n=4)                       # hackle cape, beak, legs
d.ramp("red", "#d03828", n=3)                        # comb, wattles, face, wing shoulder
d.ramp("gloss", tones=["#183c34", "#245848", "#357060", "#58987a"], has_outline=True)
d.shiny_ramp("gold", "#e8e0d0")                      # shiny: white hackles ...
d.shiny_ramp("gloss", tones=["#2c2048", "#3c3068", "#544488", "#7c6cb0"])   # ... violet tail
d.refs = ["combusken", "farfetchd", "doduo", "torchic", "spearow"]
d.footprint = "claw"
d.meta = dict(old.d.meta)

m = Model()
for p, r in (("tail", "gloss"), ("tail2", "gloss"), ("tail3", "gloss"), ("fan", "gloss"),
             ("legs", "gold"), ("body", "gloss"), ("thigh", "gloss"), ("wing", "red"),
             ("prim", "gloss"), ("hackle", "gold"), ("head", "gold"), ("comb", "red"),
             ("wattle", "red")):
    m.part(p, r)
m.part("beak", "gold", light=1, line="black")         # paler than the gold head, so it reads

HEAD_C, HEAD_R = (4.4, 20.6, 0), (3.0, 2.9, 2.8)

with m.joint("body", (0.0, 7.0, 0)):                 # whole bird: the pose puffs the chest out
    # body: one tapering tube - deep chest, slim towards the tail root
    m.tube("body", [(3.0, 12.6, 0), (0.6, 10.0, 0), (-2.6, 10.0, 0), (-5.0, 11.6, 0)],
           [3.6, 4.4, 3.4, 1.8])
    m.texture("body", "feathers", size=2.2)
    m.ellipsoid("thigh", (0.2, 7.4, 1.9), (1.8, 2.2, 1.3), mirror=True)
    # tail: a short fan of coverts, then the signature fountain of sickles - curved flat
    # blades, each in its own part so Gen 3 lines split them
    with m.joint("tail", (-4.6, 11.8, 0)):
        m.tail("fan", "fan", (-4.6, 11.8, 0), length=6.0, width=1.4, lift=40)
        for part, z, top, back, w in (("tail", 0.8, 25.5, -9.0, 1.25), ("tail2", -0.4, 23.0, -11.2, 1.1),
                                      ("tail3", 0.3, 20.0, -12.8, 1.0)):
            m.blade(part, [(-4.2, 12.4, z * 0.4), (-5.4, top - 4.5, z), (-7.4, top, z),
                           (back, top - 1.2, z), (back - 1.6, top - 6, z), (back - 1.2, top - 10.5, z)],
                    w, thick=0.3, profile=(0.8, 1.0, 1.0, 0.9, 0.6, 0.0))
    # folded wing: thin red-brown coverts blade + stepped glossy primaries
    m.blade("wing", [(2.0, 12.4, 3.5), (-1.0, 11.6, 3.8), (-3.8, 10.4, 3.6)], 2.4, thick=0.3,
            profile=(0.8, 1.0, 0.5), mirror=True)
    m.feathers("prim", (-1.8, 10.4, 3.5), [(-7.0, 9.8, 3.3), (-6.6, 8.6, 3.4), (-5.8, 7.6, 3.4)],
               1.0, mirror=True)
    with m.joint("neck", (2.2, 13.4, 0)):
        # golden hackle cape: long pointed feathers spilling over the shoulders and chest
        m.ellipsoid("hackle", (2.6, 16.4, 0), (2.4, 3.4, 2.4), rot=(0, 15, 0))
        m.feathers("hackle", (2.0, 17.0, 0), [(0.4, 12.0, 2.6), (-1.0, 12.4, 1.6), (-1.4, 12.8, 0.0),
                                              (-1.0, 12.4, -1.6), (0.4, 12.0, -2.6), (3.0, 12.2, 2.0),
                                              (3.0, 12.2, -2.0), (4.4, 12.8, 0.0)], 1.2, lines=False)
        with m.joint("head", (3.2, 18.0, 0)):
            m.ellipsoid("head", HEAD_C, HEAD_R)
            m.paint("face", "head", "red", (6.8, 20.0, 0), (2.6, 2.0, 3.6))
            # big red single comb: a mohawk crest of flat blades along the crown
            m.crest("comb", "mohawk", (6.2, 22.4, 0), length=4.0, width=1.6, n=4,
                    along=(-1.0, 0.1, 0.0), spacing=1.7, sweep=15)
            m.ellipsoid("comb", (3.8, 23.2, 0), (3.2, 1.3, 0.6))                    # comb base
            m.tube("beak", [(6.8, 20.2, 0), (9.2, 19.9, 0), (11.4, 18.3, 0)], [1.4, 0.9, 0.0],
                   sharp=True)                                   # hooked, angular beak
            m.ellipsoid("wattle", (7.2, 17.2, 0.45), (0.8, 1.4, 0.5), mirror=True)
            m.eye(m.on(HEAD_C, HEAD_R, 36, 30), h=3, style="angry", mirror=True)
    # thin yellow legs (1-2 px whatever the scale): toes forward, a spur behind
    for z in (2.1,):
        m.stroke("legs", [(0.4, 6.6, z), (0.7, 3.0, z), (0.9, 0.6, z)], px=2, mirror=True)
        m.stroke("legs", [(0.9, 0.4, z), (3.4, 0.3, z + 0.5)], px=1, mirror=True)
        m.stroke("legs", [(0.9, 0.4, z), (3.0, 0.3, z - 0.7)], px=1, mirror=True)
        m.stroke("legs", [(0.8, 2.4, z), (-0.8, 1.8, z)], px=1, mirror=True)

# proud crowing pose: chest out (body tipped back), head up and turned to us, tail raised
d.front3d(m, height=48, plan="bird", pose="proud",
          turns={"body": (0, 8, 0), "neck": -6, "head": (-14, -8, 0)})   # adds to plan + proud; single stage: median 53
d.back3d(m, plan="bird")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "ayamjago")))
