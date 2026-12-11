"""Shared pieces for the Lumewt line: the concentric 'target' eye and spiral helpers.

    import common  (after putting the skill's scripts dir on sys.path)

The eye is the line's signature: a green ring, a yellow ring and a dark blue pupil, with a
dark rim. model3d's stock templates only know one iris colour, so this module registers a
'target' style and wraps model3d._stamp_eye to draw it with per-ring colours (e["rings"]).
"""
import math

import model3d

# K rim, G outer ring, Y inner ring, B pupil, W glint
TARGET = {
    4: [".GG.", "GYBG", "GBYG", ".GG."],
    5: [".GGG.", "GYYYG", "GYBYG", "GYYYG", ".GGG."],
    6: [".KKKK.", "KGGGGK", "KGYBGK", "KGBYGK", "KGGGGK", ".KKKK."],
    7: [".KKKKK.", "KGGGGGK", "KGYYYGK", "KGYBYGK", "KGYYYGK", "KGGGGGK", ".KKKKK."],
    8: ["..KKKK..", ".KGGGGK.", "KGYYYYGK", "KGYWBYGK", "KGYBBYGK", "KGYYYYGK", ".KGGGGK.",
        "..KKKK.."],
}
model3d.EYE_STYLES["target"] = TARGET
_orig = model3d._stamp_eye


def _stamp(sx, sy, e, narrow=0):
    if e["style"] != "target":
        return _orig(sx, sy, e, narrow)
    h = min(TARGET, key=lambda k: (abs(k - e["h"]), -k))
    rows = [list(r) for r in TARGET[h]]
    for _ in range(narrow):                 # far eye: squeeze out a column next to the pupil
        w = len(rows[0])
        if w <= 3:
            break
        c = max(1, w // 2 - 1)
        rows = [r[:c] + r[c + 1:] for r in rows]
    cols = dict(e["rings"])
    cols.setdefault("K", e["dark"])
    cols.setdefault("W", "white")
    w = len(rows[0])
    x0, y0 = int(round(sx - w / 2)), int(round(sy - len(rows) / 2))
    return [(x0 + i, y0 + j, cols[ch]) for j, r in enumerate(rows) for i, ch in enumerate(r)
            if ch in cols]


model3d._stamp_eye = _stamp


def target_eye(m, point, h, rings, mirror=True, dark="black"):
    """A concentric eye. rings = {"G": colour, "Y": colour, "B": colour}."""
    m.eye(point, h=h, style="target", dark=dark, mirror=mirror)
    for e in m.eyes[-(2 if mirror else 1):]:
        e["rings"] = rings


def spiral(c, r0, turns, z, start=-90.0, shrink=0.82, n=None, plane="xy", cw=True):
    """Points of a flat spiral (an Archimedean-ish coil) around centre c, starting at radius r0
    and angle `start` (degrees, 0 = +x, 90 = +y) and winding inwards by `turns`."""
    n = n or int(28 * turns)
    pts = []
    for i in range(n + 1):
        t = i / n
        a = math.radians(start + (-1 if cw else 1) * 360 * turns * t)
        r = r0 * (1 - shrink * t)
        pts.append((c[0] + r * math.cos(a), c[1] + r * math.sin(a), z))
    return pts


def on_disc(pts, c, r, side, lift=0.25):
    """Push spiral points (x, y, _) onto the near (+1) or far (-1) face of the ellipsoid c, r,
    so a band or line painted on a flat disc follows its domed surface."""
    out = []
    for x, y, _ in pts:
        k = 1 - ((x - c[0]) / r[0]) ** 2 - ((y - c[1]) / r[1]) ** 2
        out.append((x, y, c[2] + side * (r[2] * math.sqrt(max(0.0, k)) + lift)))
    return out
