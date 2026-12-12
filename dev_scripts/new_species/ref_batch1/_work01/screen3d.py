"""Author a model3d model in REFERENCE-PIXEL screen coordinates of the front camera.

S = Screen(yaw, elev, ref_h, ref_cx)
S.P(rx, ry, d)   -> creature-space point that the front camera projects to ref pixel (rx, ry);
                    d = depth in ref px, + towards the viewer (the creature's near side).
S.rot(ang)       -> (yaw, pitch, roll) for an ellipsoid whose own x/y axes lie along screen
                    right/up, turned `ang` degrees counter-clockwise in the screen plane;
                    its own z axis points away from the viewer.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from model3d import Camera  # noqa: E402


class Screen:
    def __init__(self, yaw, elev, ref_h, ref_cx):
        self.R = Camera(yaw, elev).R
        self.h, self.cx = ref_h, ref_cx

    def P(self, rx, ry, d=0.0):
        v = (rx - self.cx, self.h - ry, d)
        R = self.R
        return tuple(sum(R[k][i] * v[k] for k in range(3)) for i in range(3))

    def rot(self, ang=0.0):
        a = math.radians(ang)
        # the camera matrix is a reflection (det -1), so the prim's z axis points AWAY from the viewer
        Rz = [[math.cos(a), -math.sin(a), 0], [math.sin(a), math.cos(a), 0], [0, 0, -1]]
        R = self.R
        M = [[sum(R[k][i] * Rz[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
        b = math.asin(max(-1, min(1, M[1][0])))
        c = math.atan2(-M[1][2], M[1][1])
        y = math.atan2(-M[2][0], M[0][0])
        return (math.degrees(y), math.degrees(b), math.degrees(c))
