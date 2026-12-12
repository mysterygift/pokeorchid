#!/usr/bin/env python3
"""Panda (ref_batch1 #15): dark slate panda with a white face, a red/yellow striped coolie hat,
white pompom hands and a white tail, sitting.

Conversion of refs/15_panda.png (50x53 -> 42 px front). The model is laid out in reference
pixels via rb.Frame, so the front lines up with the drawing; the back is the same model.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import _rb_14_15_19 as rb  # noqa: E402
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

F = rb.Frame(50, 52.5)
P, S = F.P, F.S

d = Design("Panda")
d.ramp("fur", tones=["#25282e", "#343b43", "#4d5e67", "#6a7c86"])
d.ramp("wht", tones=["#747c7e", "#c4c8c8", "#f9f9f9"])
d.ramp("red", tones=["#9b3f31", "#e95641", "#f48868"])
d.ramp("yel", tones=["#e4a545", "#f5d565", "#f8eca0"])
d.shiny_ramp("fur", tones=["#3c2418", "#5a3824", "#7c5434", "#9c7450"])
d.shiny_ramp("wht", tones=["#8c7c70", "#d8ccc0", "#fcf8f0"])
d.shiny_ramp("red", tones=["#305890", "#4880d0", "#78a8e8"])
d.shiny_ramp("yel", tones=["#a8b0b8", "#e0e4e8", "#f8f8f8"])
d.refs = ["teddiursa", "ursaring", "spinda"]
d.meta = {"name": "Panda"}

m = Model()
for p, r in (("tail", "wht"), ("legs", "fur"), ("body", "fur"), ("arms", "fur"), ("paws", "wht"),
             ("ears", "fur"), ("head", "fur"), ("hat", "red")):
    m.part(p, r)

# --- body: a big sitting pear, white bib, thighs, white tail behind on the right
F.E(m, "body", 25.0, 38.0, 0.0, (13.4, 12.6, 11.0))
F.E(m, "legs", 12.4, 46.0, 4.5, (8.6, 4.2, 5.0), tilt=8)          # near thigh, kicked out left
F.E(m, "legs", 28.5, 48.6, 3.0, (6.0, 4.0, 5.0))                  # far foot under the body
m.paint("bib", "body", "wht", P(22.6, 30.6, 10.0), (3.6, 6.6, 3.0), rot=(F.rot_yaw, 0, 0))
F.E(m, "tail", 44.6, 42.0, -4.5, 5.0)

# --- arms out to the sides ending in white pompom hands
m.tube("arms", [P(16.0, 30.4, 2.0), P(10.6, 28.4, 3.0)], [3.0, 2.6])
m.tube("arms", [P(35.0, 30.4, -1.0), P(39.6, 29.0, -1.5)], [3.0, 2.6])
F.E(m, "paws", 5.6, 25.8, 3.0, 5.4)
F.E(m, "paws", 43.8, 27.4, -1.5, 5.2)

# --- head: wide ball, round ears, white face with dark eye patches
HC, HR, HD = (25.2, 14.6), (12.0, 9.6), 9.6
F.E(m, "head", HC[0], HC[1], 0.0, (HR[0], HR[1], HD))
F.E(m, "ears", 13.6, 9.0, -3.0, (3.0, 3.0, 2.2))
F.E(m, "ears", 39.0, 11.0, -4.0, (3.4, 3.4, 2.4))


def on_head(u, v, sink=0.0):
    return S(HC[0], HC[1], HR, u, v, sink=sink, rdep=HD)


m.paint("face", "head", "wht", P(23.4, 16.2, 8.0), (9.6, 8.6, 6.0), rot=(F.rot_yaw, 0, 0))
m.paint("patch", "head", "fur", on_head(19.6, 11.2), (2.0, 3.0, 2.0), rot=(F.rot_yaw, -12, 0))
m.paint("patch", "head", "fur", on_head(28.6, 11.0), (2.4, 3.2, 2.0), rot=(F.rot_yaw, 12, 0))
m.eye(on_head(19.4, 11.6, sink=0.3), h=4, style="pupil")
m.eye(on_head(29.6, 11.6, sink=0.3), h=4, style="pupil")
m.mouth([on_head(22.0, 13.2), on_head(24.6, 13.2)], "black")          # nose
m.paint("maw", "head", "fur", on_head(24.6, 18.6), (3.6, 2.0, 2.0), rot=(F.rot_yaw, 0, 0), tone=0)
m.paint("tongue", "head", "red", on_head(25.6, 19.2), (2.2, 1.1, 2.0), rot=(F.rot_yaw, 0, 0))

# --- striped coolie hat: a squat cone, yellow bands sloping down to the right
m.cone("hat", P(25.6, 7.6, -0.5), P(24.8, -0.8, -0.5), 10.2)
m.cut("hat", P(25.6, 7.4, 0.0), (0, -1, 0))                 # flat brim: no round cap under it
for v, w in ((0.8, 4.0), (3.4, 12.0), (6.4, 12.0)):
    m.paint("band", "hat", "yel", P(25.8, v, 0.0), (w, 1.0, w), rot=(F.rot_yaw, -14, 0), tone=1)

d.front3d(m, height=42, plan="biped", yaw=F.yaw)
d.back3d(m, plan="biped")

if __name__ == "__main__":
    rb.finish(d, "panda", "15_panda.png")
