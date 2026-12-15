"""Depth pass on the Gym's sprinkler: rebuilt as solids seen from above (tile_depth/depth.py) instead of a side view.

Base collar on the soil, a short stake, the turning head with its red valve cap, the nozzle arm and a stub counterweight.
The arm is a level pipe at any angle, so every pose comes from one drawing: east, west, straight at the camera, and the
diagonals between. Matte metal from the water palette (garden.WATER), outline slate on the lit side, ink on the dark.
The water is untouched: the arm's tip sits where the jet already starts (row 5, the cell's edge).
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tile_depth"))
import depth  # noqa: E402

INK, SLATE, GREY, HAZE, MIST, ICE, WHITE, RED, CORAL, SOIL_DARK = 1, 2, 3, 4, 5, 6, 7, 12, 13, 14
METAL = [ICE, MIST, HAZE, GREY, SLATE]
POSES = {"E": 0, "SE": 45, "S": 90, "SW": 135, "W": 180}
CX, CY = 8, 11                                                # where the stake goes in, in plan
ARM_Z = 6                                                     # the arm's middle: screen row CY - ARM_Z = 5


class Art:
    def __init__(self, w=16, h=16):
        self.w, self.h = w, h
        self.px = [[0] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c


def outline(a):
    """thin outline round the whole solid: slate where the light hits (top, left), ink on the far side (right, bottom)"""
    body = {(x, y) for y in range(a.h) for x in range(a.w) if a.px[y][x] not in (0, SOIL_DARK)}
    for x, y in sorted(body):
        out = [(i, j) for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1)) if (x + i, y + j) not in body]
        if (1, 0) in out or (0, 1) in out:
            a.px[y][x] = INK
        elif out and a.px[y][x] not in (RED, CORAL):
            a.px[y][x] = SLATE


def shadow(a, reach=2):
    """the base's shadow falls right and down on the soil (the bed's own dark soil colour)"""
    for x, y in depth.ground_shadow(CX - 4, CY - 1, CX + 3, CY + 1, reach):
        if 0 <= y <= 14 and 0 <= x < 16 and not a.px[y][x]:
            a.px[y][x] = SOIL_DARK


def sprinkler(pose="E"):
    """16x16 rows of water-palette indices"""
    ang = POSES[pose]
    a = Art()
    st = depth.Stage(a, 0)
    depth.turned(st, CX, CY, [4.8], 0, METAL)                           # ground plate
    depth.turned(st, CX, CY, [1.3, 1.3, 1.3], 1, METAL)                 # stem
    back = ang + 180
    depth.tube(st, CX, CY, ARM_Z, back, 3.0, 1.0, METAL)                # counterweight, behind or beside
    depth.turned(st, CX, CY, [2.6, 3.2, 3.2, 2.6], 4, METAL)            # head: squat, wider than the stem
    depth.turned(st, CX, CY, [2.2], 8, [CORAL, CORAL, RED, RED])        # valve knob, a flat disc
    depth.tube(st, CX, CY, ARM_Z, ang, 6.3, 1.1, METAL)                 # nozzle arm: thin, so it reads against the head
    import math
    reach, flare = 6.3, 1.7                                             # a wider ring at its end
    tx, ty = CX + math.cos(math.radians(ang)) * reach, CY + math.sin(math.radians(ang)) * .62 * reach
    depth.tube(st, tx, ty, ARM_Z, ang, 1.2, flare, METAL, end=INK)
    outline(a)
    shadow(a)
    return a.px


def show():
    for p in POSES:
        print(p)
        for r in sprinkler(p):
            print("".join("%x" % v if v else "." for v in r))


if __name__ == "__main__":
    show()
