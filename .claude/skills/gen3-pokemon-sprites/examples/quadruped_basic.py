#!/usr/bin/env python3
"""Worked example: a basic quadruped (first stage of a 2-stage line) in correct 3/4 view.

    .venv/bin/python .claude/skills/gen3-pokemon-sprites/examples/quadruped_basic.py OUTDIR

What to copy from it (see references/anatomy_and_pose.md):
  front: far legs + tail first and darker -> body covers the leg tops -> near hind leg as a
         haunch -> stubby near front leg -> chest ruff -> BIG head over the front of the body;
         muzzle and nose on the left contour, far eye narrow against the snout, near eye full,
         both low on the head.
  back:  bigger and lower, cut by the bottom edge; tail on the left; head turned right so only
         a sliver of cheek, eye corner and snout shows; ears seen from behind.
The sketch was drawn at 1.0 and shrunk with Transform to basic-stage size (front ~40 px tall).
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "scripts"))
from spritekit import Design, Transform, blob, ellipse, spiky  # noqa: E402

d = Design("Examplup")
fur = d.ramp("fur", "#d09858")                       # 4 tones + coloured outline tone
cream = d.ramp("cream", "#f8e8b8", n=3, outline=False)
dark = d.ramp("dark", "#684838", n=3, outline=False)
d.color("eye", "#282030")
d.shiny_ramp("fur", "#8890c8")                       # shiny: slate blue, accents kept
d.refs = ["eevee", "vulpix", "growlithe", "poochyena"]
d.footprint = "paw"
d.meta = {"category": "Example", "types": ["NORMAL"], "chain": 2, "stage": 0,
          "stats": {"hp": 50, "atk": 55, "def": 45, "spa": 35, "spd": 45, "spe": 65},
          "abilities": ["RUN_AWAY", "NONE", "PICKUP"], "catchRate": 190, "expYield": 59,
          "growthRate": "MEDIUM_FAST", "eggGroups": ["FIELD", "FIELD"], "height": 4, "weight": 70,
          "dex": "An example for the sprite skill.\nCopy its layering, not its looks.",
          "evolves": {"to": "Examplor", "level": 20}}

T = Transform(0.76, anchor=(30, 56))                 # sketch coords -> basic size
f = d.front()
f.tube("tail", T.pts([(42, 44), (50, 40), (53, 31), (50, 24)]), T.r([3, 5, 6, 4]), fur)
f.mark("tailtip", "tail", ellipse(*T.pt(50, 25), *T.r([6, 5])), cream)
f.tube("farhind", T.pts([(44, 49), (45, 55)]), T.r(2.8), fur, light=-1)
f.tube("farfront", T.pts([(26, 50), (25, 55)]), T.r(2.8), fur, light=-1)
f.shape("body", blob(T.pts([(24, 44), (30, 40), (40, 38), (47, 42), (48, 49), (42, 53), (32, 53), (25, 51)])), fur)
f.mark("belly", "body", ellipse(*T.pt(30, 52), *T.r([7, 4])), cream)
f.shape("haunch", blob(T.pts([(38, 45), (43, 43), (47, 47), (46, 55), (41, 56), (38, 51)])), fur)
f.tube("nearfront", T.pts([(32, 49), (32, 56)]), T.r(3.2), fur)
f.shape("ruff", spiky(*T.pt(26, 43), *T.r([8, 5]), spikes=4, depth=0.45, start=40, end=150), cream)
f.shape("head", blob(T.pts([(14, 32), (16, 24), (24, 19), (32, 21), (36, 28), (34, 36), (27, 40), (18, 39)])), fur)
f.shape("earfar", blob(T.pts([(15, 24), (11, 12), (13, 9), (21, 20)])), fur, light=-1)
f.shape("earnear", blob(T.pts([(27, 20), (33, 8), (37, 9), (36, 25)])), fur)
f.mark("earin", "earnear", blob(T.pts([(30, 19), (34, 12), (35, 22)])), dark)
f.shape("muzzle", blob(T.pts([(11, 35), (13, 31), (19, 31), (22, 36), (17, 39)])), cream, line="soft")
# face pixels are placed by hand at the final size
nx, ny = T.ipt(11, 33)
f.patch(nx, ny, ["KK"], {"K": "eye"})                        # nose on the left contour
ex, ey = T.ipt(17, 27)
f.patch(ex, ey, ["KK", "WK", "KK"], {"K": "eye", "W": "white"})        # far eye: narrow
ex, ey = T.ipt(25, 26)
f.patch(ex, ey, [".KK", "KWK", "KKK", ".K."], {"K": "eye", "W": "white"})  # near eye
mx, my = T.ipt(15, 38)
f.line([(mx, my), (mx + 2, my + 1), (mx + 3, my)], "dark:0")         # small smile

B = Transform(0.82, anchor=(32, 64))                 # back sketch -> ~1.3x the front's area
b = d.back()
b.tube("tail", B.pts([(22, 52), (11, 46), (6, 36), (10, 26)]), B.r([5, 7, 8, 6]), fur)
b.mark("tailtip", "tail", ellipse(*B.pt(10, 26), *B.r([8, 6])), cream)
b.shape("body", blob(B.pts([(18, 52), (24, 42), (36, 39), (48, 44), (54, 56), (50, 66), (20, 66)])), fur)
b.shape("haunch", blob(B.pts([(16, 58), (20, 50), (28, 52), (27, 66), (16, 66)])), fur)
b.shape("head", blob(B.pts([(30, 30), (33, 20), (42, 15), (52, 18), (57, 26), (55, 36), (46, 41), (35, 39)])), fur)
b.shape("earL", blob(B.pts([(33, 22), (28, 7), (32, 5), (40, 17)])), fur, light=-1)
b.shape("earR", blob(B.pts([(46, 16), (53, 3), (57, 4), (56, 22)])), fur)
b.shape("cheekfluff", spiky(*B.pt(48, 39), *B.r([9, 4]), spikes=4, depth=0.5, start=10, end=170), cream)
b.shape("muzzle", blob(B.pts([(54, 31), (59, 29), (62, 33), (57, 36)])), cream, line="soft")
ex, ey = B.ipt(55, 27)
b.patch(ex, ey, ["KK", "K."], {"K": "eye"})          # sliver of the near eye

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else "/tmp/examplup"
    print(d.save(out))
