#!/usr/bin/env python3
"""model3d: build a Pokémon as a small 3D model, render it with the Gen 3 cameras.

Why 3D: the front view (3/4, turned towards the camera, looking left) and the back view (from
above and behind, looking right) then always agree. Occlusion is real, so far legs hide behind
the body by themselves. Left/right parts are mirrored for free, and evolutions are edits to one
model. spritekit's Gen 3 stylizer (ramps, selective outline, overlap lines, cast shadow, palette)
finishes the pixels exactly as for 2D poses.

Creature space (units = "model px"; only proportions matter, the camera fits the size):
    +x forward (nose direction), +y up, +z the creature's LEFT side. Ground is y = 0.
    Build the creature facing +x, standing on y = 0, centred on z = 0. Use mirror=True for
    paired parts: define the left one (z > 0) and the right one is made at -z.

    m = Model()
    m.part("body", "fur");  m.part("head", "fur");  m.part("legs", "fur", light=-1)
    m.ellipsoid("body", (0, 9, 0), (9, 6, 6))
    m.ellipsoid("head", (8, 16, 0), (6, 6, 6))
    m.tube("legs", [(5, 6, 3.5), (5, 0.8, 3.8)], [2.2, 2.0], mirror=True)
    m.paint("belly", "body", "cream", (2, 5, 0), (7, 3, 4))     # marking volume
    m.eye((12.6, 16.5, 2.6), h=4, w=3, mirror=True)
    m.mouth([(13.6, 13.5, 1.2), (14, 13.2, 0), (13.6, 13.5, -1.2)])
    d.front3d(m, height=40)          # front pic about 40 px tall (pick by stage)
    d.back3d(m)                      # back pic, scaled from the front like vanilla
"""
import math
from contextlib import contextmanager

from spritekit import LIGHT, Part, Pose, W, H

SS = 3                                   # supersampling per pixel axis
# View presets per body plan, measured by eye against vanilla (references/model3d.md):
#   (front yaw, front elev, front joint turns), (back yaw, back elev, back joint turns)
# yaw 0 = facing the viewer, 90 = profile facing left. Gen 3 keeps BODIES fairly side-on, near
# eye level, and twists the HEAD round towards the viewer; a whole body turned 40 deg and seen
# from above reads as isometric (owner feedback).
PLANS = {
    "quadruped": ((60, 5, {"neck": 10, "head": 24}), (234, 15, {"neck": 0, "head": 2})),
    "biped":     ((30, 4, {"head": 8}),               (212, 13, {"head": 0})),
    "bird":      ((54, 5, {"neck": 8, "head": 20}),  (230, 15, {"head": 0})),
    "swimmer":   ((58, 6, {"head": 14}),              (232, 16, {"head": 0})),
    "serpent":   ((50, 6, {"neck": 10, "head": 22}), (228, 16, {"head": 0})),
    "floater":   ((24, 4, {}),                        (206, 12, {})),
}
# Dynamic pose presets: joint turns merged into the front pose (pose="stride" etc.). They only
# touch joints the model has (legs4 names, tail, head, body). Back poses stay neutral unless
# you pass back3d(..., pose=...).
POSES = {
    "stand": {},
    "stride": {"leg_fl": (0, 22, 0), "leg_hr": (0, 18, 0), "leg_fr": (0, -14, 0), "leg_hl": (0, -16, 0),
               "tail": (0, 12, 0)},
    "paw_up": {"leg_fl": (0, 62, 0), "head": (6, 6, -6), "tail": (0, 18, 0)},
    "pounce": {"body": (0, -8, 0), "leg_fl": (0, 28, 0), "leg_fr": (0, 24, 0), "leg_hl": (0, -22, 0),
               "leg_hr": (0, -20, 0), "head": (4, 8, 0), "tail": (0, 25, 0)},
    "rear": {"body": (0, 18, 0), "leg_fl": (0, 40, 0), "leg_fr": (0, 30, 0), "head": (0, -6, 0),
             "tail": (0, -10, 0)},
    "proud": {"head": (0, 14, 0), "tail": (0, 22, 0)},
    "tilt": {"head": (4, 0, -14)},
    "wings_up": {"wing_l": (0, 0, -70), "wing_r": (0, 0, 70), "head": (0, 10, 0)},
}
FRONT_YAW, FRONT_ELEV = 60.0, 5.0
BACK_YAW, BACK_ELEV = 234.0, 15.0
LIGHT_VIEW = (LIGHT[0], -LIGHT[1], LIGHT[2])   # spritekit LIGHT is y-down; view space is y-up


def _rot(yaw=0.0, pitch=0.0, roll=0.0):
    """Rotation matrix (rows) in creature space: yaw about y (turn left/right), pitch about z
    (nose up +), roll about x (bank)."""
    cy, sy = math.cos(math.radians(yaw)), math.sin(math.radians(yaw))
    cp, sp = math.cos(math.radians(pitch)), math.sin(math.radians(pitch))
    cr, sr = math.cos(math.radians(roll)), math.sin(math.radians(roll))
    Ry = [[cy, 0, sy], [0, 1, 0], [-sy, 0, cy]]
    Rz = [[cp, -sp, 0], [sp, cp, 0], [0, 0, 1]]
    Rx = [[1, 0, 0], [0, cr, -sr], [0, sr, cr]]

    def mul(A, B):
        return [[sum(A[i][k] * B[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
    return mul(Ry, mul(Rz, Rx))


def _apply(M, v):
    return tuple(M[i][0] * v[0] + M[i][1] * v[1] + M[i][2] * v[2] for i in range(3))


class Camera:
    """Orthographic Gen 3 camera. yaw turns the creature (0 = facing the viewer, 90 = facing
    left in profile); elev looks down from above."""

    def __init__(self, yaw, elev):
        g = math.radians(yaw)
        f = (-math.sin(g), 0.0, math.cos(g))           # creature forward in view space
        l = (f[2], 0.0, -f[0])                           # creature left = up x forward
        e = math.radians(elev)
        ce, se = math.cos(e), math.sin(e)

        def el(v):
            return (v[0], v[1] * ce - v[2] * se, v[1] * se + v[2] * ce)
        # columns: images of creature x, y, z axes
        cx, cyv, cz = el(f), el((0.0, 1.0, 0.0)), el(l)
        self.R = [[cx[i], cyv[i], cz[i]] for i in range(3)]

    def v(self, p):
        return _apply(self.R, p)

    def pt(self, p, joint=None):
        return _apply(self.R, p)

    def dir(self, d, joint=None):
        return _apply(self.R, d)


def _mm(A, B):
    return [[sum(A[i][k] * B[k][j] for k in range(3)) for j in range(3)] for i in range(3)]


class Rig(Camera):
    """Camera + joint turns. A joint rotates everything built inside `with m.joint(...)`
    about its pivot: turns = {"head": 24} turns the head 24 deg towards the creature's LEFT
    (the side the front camera sees), or (turn, tilt_nose_up, roll)."""

    def __init__(self, yaw, elev, joints=None, turns=None):
        super().__init__(yaw, elev)
        joints, turns = joints or {}, turns or {}
        self.xf = {}

        def build(name):
            if name in self.xf:
                return self.xf[name]
            j = joints[name]
            a = turns.get(name, 0)
            if not isinstance(a, (list, tuple)):
                a = (a, 0, 0)
            a = tuple(a) + (0,) * (3 - len(a))
            R = _rot(-a[0], a[1], a[2])
            sc = j.get("scale", 1.0)
            R = [[v * sc for v in row] for row in R]
            piv = j["pivot"]
            T = tuple(piv[i] - sum(R[i][k] * piv[k] for k in range(3)) for i in range(3))
            M = R
            if j["parent"]:
                PM, PT = build(j["parent"])
                T = tuple(sum(PM[i][k] * T[k] for k in range(3)) + PT[i] for i in range(3))
                M = _mm(PM, M)
            self.xf[name] = (M, T)
            return M, T
        for n in joints:
            build(n)

    def pt(self, p, joint=None):
        if joint:
            M, T = self.xf[joint]
            p = tuple(sum(M[i][k] * p[k] for k in range(3)) + T[i] for i in range(3))
        return _apply(self.R, p)

    def dir(self, d, joint=None):
        if joint:
            d = _apply(self.xf[joint][0], d)
        return _apply(self.R, d)

    def _RT(self, v):
        return tuple(sum(self.R[k][i] * v[k] for k in range(3)) for i in range(3))

    def unpt(self, v, joint=None):
        """View-space point -> creature space before the joint turned it."""
        p = self._RT(v)
        if joint:
            M, T = self.xf[joint]
            q = tuple(p[k] - T[k] for k in range(3))
            s2 = sum(M[k][0] ** 2 for k in range(3)) or 1        # scale^2 (M = s R)
            p = tuple(sum(M[k][i] * q[k] for k in range(3)) / s2 for i in range(3))
        return p

    def undir(self, d, joint=None):
        p = self._RT(d)
        if joint:
            M = self.xf[joint][0]
            p = tuple(sum(M[k][i] * p[k] for k in range(3)) for i in range(3))
        return p


class Ellipsoid:
    def __init__(self, part, c, r, rot, joint=None, cuts=None):
        self.part, self.c, self.r, self.rot = part, tuple(c), tuple(max(0.05, x) for x in r), rot
        self.joint = joint
        self.cuts = list(cuts or [])        # [(point, outward normal)] in creature space

    def view(self, cam):
        R = _rot(*self.rot)
        c = cam.pt(self.c, self.joint)
        axes = []
        rad = list(self.r)
        for i in range(3):
            a = (R[0][i], R[1][i], R[2][i])             # local axis i in creature space
            av = cam.dir(a, self.joint)
            L = math.sqrt(sum(x * x for x in av)) or 1   # joint scale lengthens the axis
            axes.append(tuple(x / L for x in av))
            rad[i] = self.r[i] * L
        # M rows = axis / radius   ->  inside iff |M (p - c)| <= 1
        M = [tuple(a[k] / rad[i] for k in range(3)) for i, a in enumerate(axes)]
        ext = [math.sqrt(sum((axes[i][k] * rad[i]) ** 2 for i in range(3))) for k in range(3)]
        ve = VE(self.part, c, M, ext)
        ve.joint = self.joint
        for pt, nr in self.cuts:
            n = cam.dir(nr, self.joint)
            L = math.sqrt(sum(x * x for x in n)) or 1
            n = tuple(x / L for x in n)
            q = cam.pt(pt, self.joint)
            ve.cuts.append((n, sum(n[i] * q[i] for i in range(3))))
        return ve


class VE:
    """Ellipsoid in view space."""
    __slots__ = ("part", "c", "M", "ext", "aa", "joint", "cuts")

    def __init__(self, part, c, M, ext):
        self.part, self.c, self.M, self.ext = part, c, M, ext
        self.cuts = []
        a = (M[0][2], M[1][2], M[2][2])
        self.aa = a[0] * a[0] + a[1] * a[1] + a[2] * a[2]

    def hit_z(self, X, Y):
        """Nearest (largest z) surface point on the ortho ray through (X, Y), or None."""
        dx, dy = X - self.c[0], Y - self.c[1]
        M = self.M
        b0 = M[0][0] * dx + M[0][1] * dy
        b1 = M[1][0] * dx + M[1][1] * dy
        b2 = M[2][0] * dx + M[2][1] * dy
        a0, a1, a2 = M[0][2], M[1][2], M[2][2]
        ab = a0 * b0 + a1 * b1 + a2 * b2
        bb = b0 * b0 + b1 * b1 + b2 * b2
        disc = ab * ab - self.aa * (bb - 1.0)
        if disc < 0:
            return None
        sq = math.sqrt(disc)
        near = self.c[2] + (-ab + sq) / self.aa
        if not self.cuts:
            return near
        far = self.c[2] + (-ab - sq) / self.aa
        for n, d in self.cuts:                      # keep n.p <= d (flat faces, hard edges)
            r = d - n[0] * X - n[1] * Y
            if abs(n[2]) < 1e-9:
                if r < 0:
                    return None
            elif n[2] > 0:
                near = min(near, r / n[2])
            else:
                far = max(far, r / n[2])
            if near < far:
                return None
        return near

    def inside(self, p):
        for n, d in self.cuts:
            if n[0] * p[0] + n[1] * p[1] + n[2] * p[2] > d + 1e-6:
                return False
        w = (p[0] - self.c[0], p[1] - self.c[1], p[2] - self.c[2])
        return sum((r[0] * w[0] + r[1] * w[1] + r[2] * w[2]) ** 2 for r in self.M) <= 1.0

    def normal(self, p):
        for n, d in self.cuts:                      # on a cut face: the plane's normal
            if abs(n[0] * p[0] + n[1] * p[1] + n[2] * p[2] - d) < 1e-4:
                return n
        w = (p[0] - self.c[0], p[1] - self.c[1], p[2] - self.c[2])
        mw = [r[0] * w[0] + r[1] * w[1] + r[2] * w[2] for r in self.M]
        n = [sum(self.M[i][k] * mw[i] for i in range(3)) for k in range(3)]
        L = math.sqrt(sum(x * x for x in n)) or 1
        return (n[0] / L, n[1] / L, n[2] / L)

    def ray_hits(self, p, d, tmin=0.4):
        """Does the ray p + t d (t > tmin) cross this ellipsoid?"""
        w = (p[0] - self.c[0], p[1] - self.c[1], p[2] - self.c[2])
        mw = [r[0] * w[0] + r[1] * w[1] + r[2] * w[2] for r in self.M]
        md = [r[0] * d[0] + r[1] * d[1] + r[2] * d[2] for r in self.M]
        A = sum(x * x for x in md)
        B = 2 * sum(a * b for a, b in zip(mw, md))
        C = sum(x * x for x in mw) - 1
        disc = B * B - 4 * A * C
        if disc < 0 or A == 0:
            return False
        s = math.sqrt(disc)
        return (-B + s) / (2 * A) > tmin


def _mir(p):
    return (p[0], p[1], -p[2])


class Model:
    """A creature as ellipsoids and tubes (chains of spheres/ellipsoids) grouped into parts.
    Prims of the same part merge with no line between them; where different parts overlap the
    stylizer draws Gen 3's dark overlap line. Paint volumes recolour the surface of a part
    (markings follow the form)."""

    def __init__(self):
        self.parts = {}            # name -> Part (spritekit options: line, light, shadow, ...)
        self.prims = []
        self.paints = []           # (marking part name, host part name, Ellipsoid)
        self.eyes = []
        self.lines = []            # (points, colour, joint)
        self.pixels = []           # (point, colour, joint)
        self.joints = {}           # name -> {pivot, parent}
        self.strokes = []          # (points, part, px, joint)
        self.textures = []         # dicts, see texture()
        self._jstack = []

    @contextmanager
    def joint(self, name, pivot, scale=1.0):
        """Everything built inside turns with this joint: `with m.joint("head", neck_point):`.
        Nest `head` inside `neck` for long necks. The view presets turn joints named neck and
        head towards the viewer in the front (and away in the back) like vanilla sprites.
        scale shrinks/grows the whole group about the pivot (eyes keep their pixel size): the
        quick way to bring a head into its stage band, or to grow it for an evolution."""
        parent = self._jstack[-1] if self._jstack else None
        self.joints[name] = {"pivot": tuple(pivot), "parent": parent, "scale": scale}
        self._jstack.append(name)
        try:
            yield
        finally:
            self._jstack.pop()

    def _j(self):
        return self._jstack[-1] if self._jstack else None

    def part(self, name, ramp, **opts):
        p = Part(name, None, ramp, 0, **opts)
        self.parts[name] = p
        return p

    def _need(self, name):
        if name not in self.parts:
            raise KeyError("declare m.part(%r, ramp) first" % name)

    def ellipsoid(self, part, c, r, rot=(0, 0, 0), mirror=False, cuts=None):
        """c centre, r radii along the prim's own x (forward), y (up), z (side) axes,
        rot = (yaw, pitch, roll) degrees. r may be a number for a sphere.
        cuts = [(point, outward_normal), ...] slices the ellipsoid flat: a flat face with a hard
        edge (flat-bottomed hoof, square jaw, chiselled cheek, flat-topped skull)."""
        self._need(part)
        if not isinstance(r, (list, tuple)):
            r = (r, r, r)
        self.prims.append(Ellipsoid(part, c, r, rot, self._j(), cuts))
        if mirror:
            self.prims.append(Ellipsoid(part, _mir(c), r, (-rot[0], rot[1], -rot[2]), self._j(),
                                        [(_mir(a), _mir(b)) for a, b in (cuts or [])]))

    def tube(self, part, points, radii, mirror=False, squash=(1.0, 1.0), step=0.45,
             flat=None, flat_axis="side", sharp=False, rot=(0, 0, 0)):
        """Tapered tube along a smooth curve: legs, tails, necks, horns, tentacles.
        radii: one number or one per point (0 gives a sharp point).
        flat: cross-section thickness / width, one value or one per point, so a shape can be
        round at the root and paper-thin at the tip (0.15-0.35 = feather, fin, leaf, flat tail).
        flat_axis: which way is thin - "side" (z: folded wing, ear, dorsal fin), "up"
        (y: tail fan lying flat, manta fin) or "fwd" (x: a wing spread out to the sides and
        facing the camera, a bat membrane, a frill or fan facing forward).
        sharp=True joins the points with STRAIGHT segments (angular knees, hocks, elbows,
        zigzag bolts) instead of a smooth curve. rot=(yaw, pitch, roll) turns every
        cross-section, so a flat blade can lie at any angle (a wing raised in a V). squash=(side, up) is the old uniform
        version and still works."""
        self._need(part)
        n = len(points)
        radii = _per_point(radii, n)
        flats = _per_point(1.0 if flat is None else flat, n)
        path = _polyline(points, 12) if sharp else _spline(points, 12)
        seg = [0.0]
        for a, b in zip(path, path[1:]):
            seg.append(seg[-1] + math.dist(a, b))
        total = seg[-1] or 1
        if sharp:                                    # radii per control point, by segment
            cum = [0.0]
            for a, b in zip(points, points[1:]):
                cum.append(cum[-1] + math.dist(a, b))
            cum = [c / (cum[-1] or 1) for c in cum]

            def rad_at(t):
                for i in range(len(cum) - 1):
                    if t <= cum[i + 1] or i == len(cum) - 2:
                        f = (t - cum[i]) / ((cum[i + 1] - cum[i]) or 1)
                        a, b = radii[min(i, len(radii) - 1)], radii[min(i + 1, len(radii) - 1)]
                        return a + (b - a) * max(0.0, min(1.0, f))
                return radii[-1]
            rs = [max(0.12, rad_at(s / total)) for s in seg]
        else:
            rs = [max(0.12, _interp(radii, s / total)) for s in seg]
        fs = [_interp(flats, s / total) for s in seg]
        out = []
        last = None
        for p, r, f, s_ in zip(path, rs, fs, seg):
            if last is None or s_ - last >= max(0.2, step * r * (f if f < 1 else 1)):
                out.append((p, r, f))
                last = s_
        out.append((path[-1], rs[-1], fs[-1]))
        for p, r, f in out:
            side, up, fwd = squash[0], squash[1], 1.0
            if flat_axis == "up":
                up *= f
            elif flat_axis == "fwd":
                fwd *= f
            else:
                side *= f
            rr = (r * fwd, r * up, r * side)
            self.prims.append(Ellipsoid(part, p, rr, rot, self._j()))
            if mirror:
                self.prims.append(Ellipsoid(part, _mir(p), rr, (-rot[0], rot[1], -rot[2]), self._j()))

    def box(self, part, c, r, rot=(0, 0, 0), bevel=0.8, mirror=False, cut_bottom=True):
        """A bevelled block: an ellipsoid 1/bevel times bigger, cut flat on all six faces at r.
        bevel 1.0 = plain ellipsoid, 0.8 = rounded box, 0.65 = nearly a sharp-edged box. For
        angular forms: a blocky skull or jaw, armour plates, a rock body, a boxy torso, a snout
        with a flat front."""
        if not isinstance(r, (list, tuple)):
            r = (r, r, r)
        R = _rot(*rot)
        cuts = []
        for i in range(3):
            ax = (R[0][i], R[1][i], R[2][i])
            for sgn in (1, -1):
                if i == 1 and sgn == -1 and not cut_bottom:
                    continue
                n = tuple(sgn * a for a in ax)
                cuts.append((tuple(c[k] + n[k] * r[i] for k in range(3)), n))
        self.ellipsoid(part, c, tuple(x / bevel for x in r), rot, mirror=mirror, cuts=cuts)

    def cut(self, part, point, normal, mirror=False):
        """Slice every prim of `part` built so far (in the current joint) with a plane: keep the
        side the normal points away from. A flat jaw line, a chiselled brow, the flat sole of
        a foot, a squared-off back. mirror=True also cuts with the mirrored plane."""
        planes = [(tuple(point), tuple(normal))]
        if mirror:
            planes.append((_mir(point), _mir(normal)))
        j = self._j()
        for pr in self.prims:
            if pr.part == part and pr.joint == j:
                pr.cuts.extend(planes)

    def foot(self, part, at, size, kind="paw", toward=(1, 0, 0)):
        """A small foot at ground point `at`: hoof (a flat-soled wedge with a slanted front),
        paw (a low pad, flat sole), claw (paw + 3 short cones), webbed (a flat fan).
        size ~ the shin radius x 1.1-1.4 - vanilla feet are SMALL."""
        x, y, z = at
        fx = toward[0]
        sole = ((x, y, z), (0, -1, 0))
        if kind == "hoof":
            self.ellipsoid(part, (x + 0.2 * size * fx, y + size * 0.55, z), (size * 1.05, size * 0.95, size * 0.9),
                           cuts=[sole, ((x + size * 0.75 * fx, y, z), (0.8 * fx, 0.6, 0)),
                                 ((x, y + size * 1.05, z), (0, 1, 0))])
        elif kind in ("paw", "claw"):
            self.ellipsoid(part, (x + 0.35 * size * fx, y + size * 0.35, z), (size * 1.25, size * 0.75, size * 0.95),
                           cuts=[sole])
            if kind == "claw":
                for dz in (-0.55, 0.0, 0.55):
                    b = (x + size * 1.1 * fx, y + size * 0.25, z + dz * size)
                    self.cone(part, b, (b[0] + size * 0.8 * fx, y + 0.05, b[2]), size * 0.28)
        elif kind == "webbed":
            self.blade(part, [(x, y + 0.3, z), (x + size * 1.6 * fx, y + 0.2, z)], size * 1.1, thick=0.3,
                       flat_axis="up", profile=(0.5, 1.0, 0.9, 0.6))
        else:
            raise KeyError("foot kind %r: hoof, paw, claw, webbed" % kind)

    def blade(self, part, points, width, thick=0.25, flat_axis="side", mirror=False,
              profile=(0.55, 1.0, 0.85, 0.0), rot=(0, 0, 0), sharp=False):
        """A flat, tapering leaf shape along points: a feather, fin, leaf, crest, ear, flat
        tail. width = the widest half-width; profile = half-width along its length (as
        fractions of width, root to tip; the last 0 gives a point); thick = thickness / width."""
        pts = list(points)
        if len(pts) == 2:
            a, b = pts
            pts = [tuple(a[i] + (b[i] - a[i]) * t for i in range(3)) for t in (0, 0.33, 0.7, 1)]
        prof = [_interp(list(profile), k / (len(pts) - 1)) for k in range(len(pts))]
        self.tube(part, pts, [width * w for w in prof], mirror=mirror, flat=thick,
                  flat_axis=flat_axis, step=0.35, rot=rot, sharp=sharp)

    def feathers(self, part, root, tips, width, thick=0.22, flat_axis="side", mirror=False,
                 lines=True):
        """Stepped feathers (wing primaries, a tail fan, a crest, a leafy frill): one blade from
        `root` to each point in `tips`. With lines=True, alternate blades go into a twin part
        (same ramp) so Gen 3's dark line separates them; that is how vanilla wings get their
        stepped, layered edge."""
        twin = part + "_b"
        if lines and twin not in self.parts:
            src = self.parts[part]
            self.parts[twin] = Part(twin, None, src.ramp, 0, **{k: getattr(src, k) for k in (
                "line", "outline", "light", "shadow", "lightfrac", "cover")})
        for k, tip in enumerate(tips):
            pn = twin if (lines and k % 2) else part
            mid = tuple(root[i] + (tip[i] - root[i]) * 0.5 for i in range(3))
            self.blade(pn, [root, mid, tip], width, thick=thick, flat_axis=flat_axis,
                       mirror=mirror, profile=(0.6, 1.0, 0.0))

    def cone(self, part, base, tip, r, mirror=False, flat=None, flat_axis="side"):
        """Pointed horn / spike / claw / beak: a tube from radius r down to a sharp tip."""
        self.tube(part, [base, tip], [r, 0.0], mirror=mirror, step=0.3, flat=flat,
                  flat_axis=flat_axis)

    # ------------------------------------------------------------ detail helpers

    def tufts(self, part, c, r, az=(-40, 40), el=(10, 50), n=5, length=2.5, width=1.0,
              sweep=(-0.7, -0.2), mirror=False, flat=0.6):
        """Spiky tufts sticking out of an ellipsoid's surface: cheek fur, a mane, a ruff,
        shaggy shoulders, a spiky tail tip. Spread over azimuth az and elevation el (degrees,
        as in on()), swept by `sweep` (x, y) so fur flows back and down."""
        if not isinstance(r, (list, tuple)):
            r = (r, r, r)
        for k in range(n):
            f = (k + 0.5) / n
            a = az[0] + (az[1] - az[0]) * f
            e = el[0] + (el[1] - el[0]) * ((k * 0.618) % 1.0)
            base = self.on(c, r, a, e, sink=0.6)
            out = [(base[i] - c[i]) / r[i] for i in range(3)]
            L = math.sqrt(sum(v * v for v in out)) or 1
            d = [out[0] / L + sweep[0], out[1] / L + sweep[1], out[2] / L]
            L = math.sqrt(sum(v * v for v in d)) or 1
            ln = length * (0.75 + 0.5 * ((k * 0.381) % 1.0))
            tip = tuple(base[i] + d[i] / L * ln for i in range(3))
            self.cone(part, base, tip, width, mirror=mirror, flat=flat)

    def whiskers(self, colour, base, n=2, length=4.0, spread=14, droop=-6, mirror=True):
        """True 1 px whiskers (no outline) fanning out from the muzzle into empty space.
        colour: a colour ref ("black", "fur:1") or a part name (its ramp's dark tone)."""
        if colour in self.parts:
            colour = "%s:1" % self.parts[colour].ramp
        for k in range(n):
            ang = math.radians(droop + (k - (n - 1) / 2) * spread)
            d = (0.45, math.sin(ang), 0.85)
            mid = tuple(base[i] + d[i] * length * 0.5 for i in range(3))
            mid = (mid[0], mid[1] + 0.25, mid[2])
            tip = tuple(base[i] + d[i] * length for i in range(3))
            self.line([base, mid, tip], colour, mirror=mirror)

    def line(self, points, colour="black", mirror=False):
        """A 1 px line with no outline that may run off the body into empty space: whiskers,
        antennae, feelers, a thin tail whip, a dangling thread. Hidden behind nearer surfaces.
        (m.stroke makes an outlined limb, about 3 px wide; m.mouth only draws ON a surface.)"""
        self.lines.append((list(points), colour, self._j(), True))
        if mirror:
            self.lines.append(([_mir(p) for p in points], colour, self._j(), True))

    TAILS = ("fluffy", "whip", "tuft", "curl", "leaf", "flame", "bolt", "fan", "fork", "club",
             "fluke", "fin", "ringed")

    def tail(self, part, kind, root, length=10.0, width=2.0, lift=40, side=0.0, alt=None):
        """Tail presets. kind: fluffy (fox brush), whip (thin, long), tuft (whip + fluffy end),
        curl (spiral up: squirrel, Aipom), leaf (flat leaf), flame (leaf with flickering licks),
        bolt (flat zigzag), fan (bird fan), fork (swallow), club (heavy end), fluke (whale /
        dugong, flat sideways), fin (fish, upright), ringed (fluffy with alt-ramp rings).
        lift = degrees above horizontal at the root; side = sideways sway; alt = second ramp
        name for flame/ringed/tuft tips. Wrap in `with m.joint("tail", root):` to pose it."""
        if kind not in self.TAILS:
            raise KeyError("tail kind %r: pick one of %s" % (kind, ", ".join(self.TAILS)))
        a = math.radians(lift)
        d = (-math.cos(a), math.sin(a), side)
        up = (math.sin(a), math.cos(a), 0.0)
        R = tuple(root)

        def at(t, h=0.0, z=0.0):
            return (R[0] + d[0] * length * t + up[0] * h, R[1] + d[1] * length * t + up[1] * h,
                    R[2] + d[2] * length * t + z)
        w = width
        if kind in ("fluffy", "ringed"):
            pts = [at(0), at(0.35, 0.8), at(0.7, 1.6), at(1.0, 1.4)]
            self.tube(part, pts, [w * 0.6, w * 1.25, w * 1.45, w * 0.5])
            if kind == "ringed" and alt:
                for t in (0.35, 0.7):
                    self.paint(part + "_ring", part, alt, at(t, 1.0 + t), (w * 0.5, w * 2.2, w * 2.2),
                               rot=(0, -lift, 0))
        elif kind == "whip":
            self.tube(part, [at(0), at(0.4, 0.8), at(0.8, -0.3), at(1.0, 0.4)], [w * 0.5, w * 0.35, w * 0.25, w * 0.15])
        elif kind == "tuft":
            self.tube(part, [at(0), at(0.45, 0.8), at(0.85, 0.2)], [w * 0.45, w * 0.3, w * 0.25])
            tip = at(0.95, 0.4)
            self.ellipsoid(part, tip, (w * 1.1, w * 0.9, w * 0.9))
            if alt:
                self.paint(part + "_tip", part, alt, tip, w * 1.3)
            self.tufts(part, tip, (w * 1.1, w * 0.9, w * 0.9), az=(150, 210), el=(-30, 40), n=3,
                       length=w * 0.9, width=w * 0.45, sweep=(-0.5, 0.0))
        elif kind == "curl":
            pts = [at(0)]
            cx, cy = at(0.75, 2.0)[0], at(0.75, 2.0)[1]
            rad = length * 0.28
            for k in range(1, 9):
                th = math.pi * (1.0 - k * 0.2)
                rr = rad * (1 - k * 0.07)
                pts.append((cx + rr * math.cos(th) * -d[0], cy + rr * math.sin(th) + rad * 0.3, R[2] + side * k))
            self.tube(part, pts, [w * 0.7, w * 1.0, w * 1.05, w * 1.0, w * 0.9, w * 0.8, w * 0.7, w * 0.6, w * 0.5])
        elif kind in ("leaf", "flame"):
            self.blade(part, [at(0), at(0.35, 0.8), at(0.7, 1.6), at(1.0, 2.6)], w * 1.4,
                       thick=0.3, profile=(0.4, 1.0, 0.9, 0.0))
            if kind == "flame":
                fp = alt or part
                if fp not in self.parts:
                    raise KeyError("declare m.part(%r, ...) for the flame licks" % fp)
                for k, (t, h) in enumerate(((0.55, 2.4), (0.8, 3.2), (1.0, 3.6))):
                    b = at(t * 0.9, h * 0.4)
                    self.cone(fp, b, at(t + 0.12, h + 1.6 + k * 0.5), w * 0.7, flat=0.5)
        elif kind == "bolt":
            pts = [at(0), at(0.3, 1.6), at(0.45, -0.4), at(0.75, 1.8), at(0.85, 0.2), at(1.05, 2.6)]
            self.tube(part, pts, [w * 0.5, w * 0.8, w * 0.9, w * 1.2, w * 1.3, w * 1.6], flat=0.3, step=0.25)
        elif kind == "fan":
            tips = [at(1.0, h) for h in (-2.0, -0.7, 0.6, 1.9)]
            tips = [(p[0], p[1], p[2] + z) for p, z in zip(tips, (-2.2, -0.8, 0.8, 2.2))]
            self.feathers(part, at(0), tips, w * 0.8, thick=0.25, flat_axis="up")
        elif kind == "fork":
            self.feathers(part, at(0), [at(1.0, -0.8, 1.4), at(0.95, 0.4, -1.4)], w * 0.6,
                          thick=0.25, flat_axis="up")
        elif kind == "club":
            self.tube(part, [at(0), at(0.5, 0.5), at(0.85, 0.3)], [w * 0.8, w * 0.6, w * 0.7])
            self.ellipsoid(part, at(0.95, 0.4), (w * 1.5, w * 1.3, w * 1.3))
        elif kind == "fluke":
            self.tube(part, [at(0), at(0.6, 0.3)], [w * 0.9, w * 0.55])
            for z in (1, -1):
                self.blade(part, [at(0.55, 0.3), at(0.85, 0.6, z * w * 1.4), at(1.0, 1.0, z * w * 2.6)],
                           w * 0.9, thick=0.22, flat_axis="up", profile=(0.6, 1.0, 0.2))
        elif kind == "fin":
            self.tube(part, [at(0), at(0.55)], [w * 0.8, w * 0.45])
            for h in (1, -1):
                self.blade(part, [at(0.5), at(0.8, h * w * 1.2), at(1.0, h * w * 2.4)], w * 0.9,
                           thick=0.2, profile=(0.6, 1.0, 0.2))

    CRESTS = ("spikes", "fan", "plume", "mohawk", "frill", "horns", "antlers")

    def crest(self, part, kind, base, length=4.0, width=1.0, n=3, along=(-1.0, -0.15, 0.0),
              spacing=None, sweep=35, mirror_z=1.6):
        """Crest presets on a head or back. base = where it starts (on the surface); along = the
        direction rows run (spikes, mohawk, frill run down the back). kind: spikes (row of
        cones: dinosaur back, Larvitar), fan (feathers fanning up: cockatoo), plume (1-3 long
        swept-back feathers: Pidgeot, quail), mohawk (row of flat blades), frill (a thin sail),
        horns (a mirrored curved pair), antlers (branching pair)."""
        if kind not in self.CRESTS:
            raise KeyError("crest kind %r: pick one of %s" % (kind, ", ".join(self.CRESTS)))
        sp = spacing if spacing is not None else length * 0.55
        L = math.sqrt(sum(v * v for v in along)) or 1
        al = tuple(v / L for v in along)
        sw = math.radians(sweep)
        upb = (-math.sin(sw), math.cos(sw), 0.0)             # up, swept back

        def off(p, v, k):
            return tuple(p[i] + v[i] * k for i in range(3))
        if kind in ("spikes", "mohawk"):
            for k in range(n):
                b = off(base, al, sp * k)
                ln = length * (1.0 - 0.18 * k)
                if kind == "spikes":
                    self.cone(part, b, off(b, upb, ln), width * (1 - 0.12 * k))
                else:
                    self.blade(part, [b, off(b, upb, ln)], width * (1 - 0.1 * k), thick=0.3)
        elif kind == "fan":
            tips = []
            for k in range(n):
                a = math.radians(-sweep * 0.3 + (k - (n - 1) / 2) * 22 + sweep)
                tips.append(off(base, (-math.sin(a), math.cos(a), 0.0), length * (1 - 0.1 * abs(k - (n - 1) / 2))))
            self.feathers(part, base, tips, width, thick=0.28)
        elif kind == "plume":
            for k in range(n):
                tip = off(base, upb, length * (1 - 0.2 * k))
                tip = (tip[0] - length * 0.5, tip[1] - k * 0.6, tip[2] + (k - (n - 1) / 2) * 0.8)
                mid = off(base, upb, length * 0.6)
                self.blade(part, [base, mid, tip], width * (1 - 0.15 * k), thick=0.3,
                           profile=(0.5, 1.0, 0.0))
        elif kind == "frill":
            pts = [off(base, al, sp * k) for k in range(n + 1)]
            top = [off(p, upb, length * (0.6 + 0.4 * math.sin(math.pi * k / n))) for k, p in enumerate(pts)]
            mids = [tuple((a[i] + b[i]) / 2 for i in range(3)) for a, b in zip(pts, top)]
            self.tube(part, mids, [length * 0.45] * len(mids), flat=0.15)
        elif kind in ("horns", "antlers"):
            b = (base[0], base[1], base[2] + mirror_z)
            mid = (b[0] - length * 0.25, b[1] + length * 0.6, b[2] + length * 0.25)
            tip = (b[0] - length * 0.7, b[1] + length * 0.9, b[2] + length * 0.2)
            self.tube(part, [b, mid, tip], [width, width * 0.7, 0.12], mirror=True)
            if kind == "antlers":
                for t in (0.45, 0.75):
                    p = tuple(b[i] + (tip[i] - b[i]) * t for i in range(3))
                    self.cone(part, p, (p[0] + length * 0.3, p[1] + length * 0.45, p[2] + 0.3),
                              width * 0.55, mirror=True)

    def leg(self, part, name, hip, foot, radii=(1.6, 1.0, 0.8), knee=0.0, hock=None,
            foot_kind=None, foot_part=None, paw=None, inside=None, sharp=True, foot_size=None):
        """One posable limb in its own joint `name` (pivot = hip/shoulder), built from STRAIGHT
        segments so knees and hocks make sharp angles like vanilla legs.
        radii = (thigh, shin, ankle): vanilla legs are thin - see model3d.md "Legs".
        knee: forward (+) / back (-) offset of the knee, or a full (dx, dy, dz) vector (a crab
        leg arching UP and out: knee=(0.5, 2.0, 1.5)). hock: for hind legs, the backward offset
        of a second joint near the foot (zigzag dog / deer / horse hind leg), e.g. -1.2.
        foot_kind: hoof | paw | claw | webbed (see foot()). paw=(part, r) is the older form.
        inside(m, name, hip, foot): called inside the joint - paint socks/stripes there so they
        move with the leg. Pose it per view: turns={name: (0, swing, 0)}."""
        kv = knee if isinstance(knee, (list, tuple)) else (knee, 0.0, 0.0)
        frac = 0.5 if hock is None else 0.42
        kp = tuple(hip[i] + (foot[i] - hip[i]) * frac + kv[i] for i in range(3))
        pts = [tuple(hip), kp]
        rs = [radii[0], radii[1] if len(radii) > 1 else radii[0]]
        if hock is not None:
            hp = tuple(hip[i] + (foot[i] - hip[i]) * 0.75 + (hock if i == 0 else 0.0) for i in range(3))
            pts.append(hp)
            rs.append((rs[1] + radii[-1]) / 2)
        pts.append(tuple(foot))
        rs.append(radii[-1])
        with self.joint(name, hip):
            self.tube(part, pts, rs, sharp=sharp, step=0.4)
            if foot_kind:
                self.foot(foot_part or part, (foot[0], max(0.0, foot[1] - radii[-1] * 0.6), foot[2]),
                          foot_size or max(radii[-1] * 1.25, 0.9), foot_kind)
            if paw:
                pp, pr = paw
                self.ellipsoid(pp, (foot[0] + pr * 0.4, foot[1], foot[2]), (pr * 1.2, pr * 0.7, pr),
                               cuts=[((foot[0], foot[1] - pr * 0.45, foot[2]), (0, -1, 0))])
            if inside:
                inside(self, name, hip, foot)

    def legs4(self, part, front_x, hind_x, z, top_y, radii=(1.6, 1.0, 0.8), paw=None,
              hind_knee=0.9, hind_hock=-1.1, foot_kind="paw", foot_part=None, inside=None,
              hind_radii=None):
        """Four posable legs: joints leg_fl, leg_fr (front left/right), leg_hl, leg_hr. The
        front camera sees the LEFT side (+z), so leg_fl / leg_hl are the near legs.
        Front legs are straight with a slight wrist; hind legs zigzag (stifle forward, hock
        back). Defaults are vanilla-thin: keep the thigh radius ~0.10-0.13 x body length."""
        hr = hind_radii or (radii[0] * 1.15,) + tuple(radii[1:])
        for nm, x, zz, front in (("leg_fl", front_x, z, True), ("leg_fr", front_x, -z, True),
                                 ("leg_hl", hind_x, z, False), ("leg_hr", hind_x, -z, False)):
            foot = (x + (0.4 if front else 0.2), radii[-1] * 0.6, zz * 1.04)
            if front:
                self.leg(part, nm, (x, top_y, zz), foot, radii, knee=-0.25, foot_kind=foot_kind,
                         foot_part=foot_part, paw=paw, inside=inside)
            else:
                self.leg(part, nm, (x, top_y, zz), foot, hr, knee=hind_knee, hock=hind_hock,
                         foot_kind=foot_kind, foot_part=foot_part, paw=paw, inside=inside)

    def texture(self, part, kind, size=2.5, marks=True, tone=-1, density=0.5, seed=1):
        """Surface detail drawn into the shading, fixed to the body (same in front and back).
        kind:
          scales   - overlapping scale rows (V/U lines under each scale): reptiles, fish, pangolin
          feathers - taller overlapping feather rows: bird bodies, wing coverts
          fur      - sparse short strokes flowing down-back: furry mammals (pair with tufts)
          plates   - bands across the body axis: armour, shells, arthropod segments, carapace
          stripes  - alternate bands darkened: tiger/zebra-like on one material
          spots    - scattered round spots: fawn, gecko, leopard
          cracks   - a sparse irregular crack network: rock, bark, ice, old stone
        size = cell size in model units (auto-enlarged to at least ~3 px on screen);
        tone = -1 darkens one ramp step (+1 lightens, for spots/highlights);
        marks = also texture the markings painted on this part; density for fur/spots/cracks."""
        self._need(part)
        self.textures.append(dict(part=part, kind=kind, size=size, marks=marks, tone=tone,
                                  density=density, seed=seed))

    def stroke(self, part, points, px=1, mirror=False):
        """A limb only 1-2 pixels wide whatever the scale: thin bird legs and toes, whiskers,
        antennae, stalks, a tail whip. Drawn on top of what is behind it, shaded flat-ish,
        and outlined like everything else."""
        self._need(part)
        self.strokes.append((list(points), part, px, self._j()))
        if mirror:
            self.strokes.append(([_mir(p) for p in points], part, px, self._j()))

    def paint(self, mark, host, ramp, c, r, rot=(0, 0, 0), mirror=False, **opts):
        """Marking: the surface of part `host` inside this ellipsoid uses `ramp` instead
        (belly patch, stripe, spot, mask, tail tip, ear inside)."""
        self._need(host)
        if mark not in self.parts:
            opts.setdefault("line", "none")
            self.part(mark, ramp, clip=host, **opts)
        if not isinstance(r, (list, tuple)):
            r = (r, r, r)
        self.paints.append((mark, host, Ellipsoid(mark, c, r, rot, self._j())))
        if mirror:
            self.paints.append((mark, host, Ellipsoid(mark, _mir(c), r, (-rot[0], rot[1], -rot[2]), self._j())))

    @staticmethod
    def on(c, r, az, el, rot=(0, 0, 0), sink=None):
        """Point on the surface of ellipsoid (c, r, rot) in direction azimuth az (degrees from
        forward, + towards the creature's LEFT) and elevation el (degrees up), pushed `sink`
        units inside. Use it to place eyes, noses, mouths and paint spots on a head:
        eye at m.on(head_c, head_r, 35, 8) + mirror=True."""
        if not isinstance(r, (list, tuple)):
            r = (r, r, r)
        a, e = math.radians(az), math.radians(el)
        d = (math.cos(e) * math.cos(a), math.sin(e), math.cos(e) * math.sin(a))
        R = _rot(*rot)
        # direction in the ellipsoid's local frame
        dl = tuple(sum(R[k][i] * d[k] for k in range(3)) for i in range(3))
        t = 1.0 / math.sqrt(sum((dl[i] / r[i]) ** 2 for i in range(3)))
        if sink is None:                              # small spheres: sink less
            sink = min(0.3, 0.12 * min(r))
        t = max(0.0, t - sink)
        return tuple(c[i] + d[i] * t for i in range(3))

    def eye(self, c, h=4, style="bead", iris=None, mirror=False, dark="black", brow=None,
            w=None, glint=True):
        """Eye stamped from a Gen 3 pixel template (EYE_STYLES) at the projected point.
        h = eye height in sprite pixels (not scaled by the camera, so faces stay crisp).
        The far eye is narrowed automatically as it turns away and hidden when occluded.
        style: see EYE_STYLES / references/model3d.md. Vary it between species!
        iris = a ramp name for coloured irises (iris, fierce, slit, socket, gem).
        brow = 'angry' | 'sad' adds a 1 px brow."""
        if style in ("oval",):
            style = "bead"
        if style == "round":
            style = "iris"
        if style not in EYE_STYLES:
            raise KeyError("eye style %r: pick one of %s" % (style, ", ".join(EYE_STYLES)))
        e = dict(c=c, h=h, style=style, iris=iris, dark=dark, brow=brow, side=1, joint=self._j(),
                 glint=glint)
        self.eyes.append(e)
        if mirror:
            e2 = dict(e)
            e2["c"] = _mir(c)
            e2["side"] = -1
            self.eyes.append(e2)

    def mouth(self, points, colour="black", mirror=False):
        """Mouth / brow / stripe line through 3D points on the surface (1 px, drawn if visible)."""
        self.lines.append((list(points), colour, self._j(), False))
        if mirror:
            self.lines.append(([_mir(p) for p in points], colour, self._j(), False))

    def dot(self, c, colour="black", mirror=False):
        """Single pixel on the surface: nose tip, nostril, claw tip, gem glint."""
        self.pixels.append((c, colour, self._j()))
        if mirror:
            self.pixels.append((_mir(c), colour, self._j()))


def _per_point(v, n):
    if isinstance(v, (list, tuple)):
        return list(v)
    return [v] * n


def _interp(vals, t):
    """Linear interpolation through vals at t in [0, 1]."""
    if len(vals) == 1:
        return vals[0]
    t = max(0.0, min(1.0, t)) * (len(vals) - 1)
    i = min(int(t), len(vals) - 2)
    return vals[i] + (vals[i + 1] - vals[i]) * (t - i)


def _polyline(points, steps):
    pts = [tuple(p) for p in points]
    out = []
    for a, b in zip(pts, pts[1:]):
        for k in range(steps):
            t = k / steps
            out.append(tuple(a[d] + (b[d] - a[d]) * t for d in range(3)))
    out.append(pts[-1])
    return out


def _spline(points, steps):
    pts = [tuple(p) for p in points]
    if len(pts) == 1:
        return pts
    if len(pts) == 2:
        return [tuple(pts[0][d] + (pts[1][d] - pts[0][d]) * i / steps for d in range(3)) for i in range(steps + 1)]
    p = [pts[0]] + pts + [pts[-1]]
    out = []
    for i in range(1, len(p) - 2):
        for k in range(steps):
            t = k / steps
            t2, t3 = t * t, t * t * t
            out.append(tuple(0.5 * ((2 * p[i][d]) + (-p[i - 1][d] + p[i + 1][d]) * t +
                                    (2 * p[i - 1][d] - 5 * p[i][d] + 4 * p[i + 1][d] - p[i + 2][d]) * t2 +
                                    (-p[i - 1][d] + 3 * p[i][d] - 3 * p[i + 1][d] + p[i + 2][d]) * t3)
                             for d in range(3)))
    out.append(pts[-1])
    return out


# ------------------------------------------------------------------------ rendering

def _raster(model, cam, S, ox, oy, ss=SS):
    """Splat every prim into a supersampled depth buffer. Returns per-sample (depth, VE)."""
    N = W * ss
    depth = [[-1e9] * N for _ in range(N)]
    who = [[None] * N for _ in range(N)]
    vprims = [p.view(cam) for p in model.prims]
    for ve in vprims:
        cx, cy = ve.c[0], ve.c[1]
        x0 = int(math.floor((ox + (cx - ve.ext[0]) * S) * ss)) - 1
        x1 = int(math.ceil((ox + (cx + ve.ext[0]) * S) * ss)) + 1
        y0 = int(math.floor((oy - (cy + ve.ext[1]) * S) * ss)) - 1
        y1 = int(math.ceil((oy - (cy - ve.ext[1]) * S) * ss)) + 1
        for sy in range(max(0, y0), min(N, y1 + 1)):
            Y = (oy - (sy + 0.5) / ss) / S
            row_d, row_w = depth[sy], who[sy]
            for sx in range(max(0, x0), min(N, x1 + 1)):
                X = ((sx + 0.5) / ss - ox) / S
                z = ve.hit_z(X, Y)
                if z is not None and z > row_d[sx]:
                    row_d[sx] = z
                    row_w[sx] = ve
    return depth, who, vprims


def _bbox_at(model, cam, S=1.0):
    """Projected bbox and centroid of the model at scale S (cheap: prim extents)."""
    xs0, xs1, ys0, ys1 = [], [], [], []
    for p in model.prims:
        ve = p.view(cam)
        xs0.append(ve.c[0] - ve.ext[0])
        xs1.append(ve.c[0] + ve.ext[0])
        ys0.append(ve.c[1] - ve.ext[1])
        ys1.append(ve.c[1] + ve.ext[1])
    for pts, _, _, jn in model.strokes:
        for q in pts:
            v = cam.pt(q, jn)
            xs0.append(v[0]); xs1.append(v[0]); ys0.append(v[1]); ys1.append(v[1])
    return min(xs0) * S, max(xs1) * S, min(ys0) * S, max(ys1) * S


class Pose3D(Pose):
    """A front or back pose rendered from a Model. Behaves like Pose for spritekit.Design."""

    def __init__(self, design, kind, model, yaw, elev, scale, ox, oy, turns=None):
        super().__init__(design, kind)
        self.model, self.cam = model, Rig(yaw, elev, model.joints, turns)
        self.yaw, self.elev, self.turns = yaw, elev, turns
        self.S, self.ox, self.oy = scale, ox, oy
        self.geom = None
        self.smooth = 2          # normal smoothing passes
        self.warnings = []

    # --- geometry for spritekit.Design.render
    def geometry(self):
        m, cam, S, ox, oy = self.model, self.cam, self.S, self.ox, self.oy
        depth, who, vprims = _raster(m, cam, S, ox, oy)
        vpaints = [(mk, host, e.view(cam)) for mk, host, e in m.paints]
        parts = m.parts
        owner = [[None] * W for _ in range(H)]
        normal = {}
        zbuf = [[-1e9] * W for _ in range(H)]
        point = {}
        cpt, cnr = {}, {}
        self.cpt, self.cnr = cpt, cnr
        for y in range(H):
            for x in range(W):
                votes = {}
                samples = []
                for j in range(SS):
                    for i in range(SS):
                        ve = who[y * SS + j][x * SS + i]
                        if ve is None:
                            continue
                        Xv = ((x * SS + i + 0.5) / SS - ox) / S
                        Yv = (oy - (y * SS + j + 0.5) / SS) / S
                        Zv = depth[y * SS + j][x * SS + i]
                        p = (Xv, Yv, Zv)
                        name = ve.part
                        for mk, host, pe in vpaints:      # last matching paint wins
                            if host == ve.part and pe.inside(p):
                                name = mk
                        votes[name] = votes.get(name, 0) + 1
                        samples.append((name, ve, p))
                if not samples:
                    continue
                name = max(votes, key=votes.get)
                cov = getattr(parts[name], "cover", 0.45)
                host = parts[name].clip
                if host:
                    cov = getattr(parts[host], "cover", cov)
                if len(samples) < SS * SS * cov:
                    continue
                pick = [(ve, p) for n, ve, p in samples if n == name]
                nx = ny = nz = 0.0
                zmax = -1e9
                best = None
                bve = None
                for ve, p in pick:
                    n = ve.normal(p)
                    nx, ny, nz = nx + n[0], ny + n[1], nz + n[2]
                    if p[2] > zmax:
                        zmax, best, bve = p[2], p, ve
                L = math.sqrt(nx * nx + ny * ny + nz * nz) or 1
                owner[y][x] = parts[name]
                normal[(x, y)] = (nx / L, -ny / L, nz / L)     # to spritekit's y-down frame
                zbuf[y][x] = zmax
                point[(x, y)] = best
                # creature-space point and normal (before joints), so textures stick to the
                # body identically in the front and back views
                cpt[(x, y)] = self.cam.unpt(best, bve.joint)
                cnr[(x, y)] = self.cam.undir((nx / L, ny / L, nz / L), bve.joint)
        # pixel strokes: thin limbs drawn over whatever is behind them
        for pts, pname, px, jn in m.strokes:
            path = _spline(pts, 10)
            prev = None
            for q in path:
                sx, sy, z = self.project(q, jn)
                cur = (int(sx), int(sy), z)
                if prev:
                    for x, y in _bresenham(prev[:2], cur[:2]):
                        for ddx in range(px):
                            xx = x + ddx
                            if not (0 <= xx < W and 0 <= y < H):
                                continue
                            zz = max(prev[2], cur[2])
                            if owner[y][xx] is None or zz > zbuf[y][xx]:
                                owner[y][xx] = parts[pname]
                                zbuf[y][xx] = zz
                                normal[(xx, y)] = (-0.35 if ddx == 0 else 0.35, -0.2, 0.91)
                                point[(xx, y)] = self._unproject(xx, y, zz)
                prev = cur
        # smooth normals across the prims of one part (sphere chains and stacked ellipsoids
        # would otherwise shade lumpy); markings share their host's field
        grp = lambda q: q.clip or q.name
        for _ in range(self.smooth):
            new = {}
            for (x, y), n in normal.items():
                g = grp(owner[y][x])
                sx = sy = sz = 0.0
                for dy in (-1, 0, 1):
                    for dx in (-1, 0, 1):
                        q = normal.get((x + dx, y + dy))
                        if q is not None and grp(owner[y + dy][x + dx]) == g and abs(zbuf[y + dy][x + dx] - zbuf[y][x]) < 2.5 / self.S + 0.6:
                            w = 2.0 if dx == 0 and dy == 0 else 1.0
                            sx, sy, sz = sx + q[0] * w, sy + q[1] * w, sz + q[2] * w
                L = math.sqrt(sx * sx + sy * sy + sz * sz) or 1
                new[(x, y)] = (sx / L, sy / L, sz / L)
            normal = new
        # cast shadows: does a different part block the light? (self-shading is Lambert's job)
        shadow = set()
        L = LIGHT_VIEW
        for (x, y), p in point.items():
            me = owner[y][x]
            host = me.clip or me.name
            for ve in vprims:
                if ve.part == host:
                    continue
                if ve.ray_hits(p, L, tmin=0.6):
                    shadow.add((x, y))
                    break
        self.zbuf = zbuf
        self.point = point
        self.geom = (owner, normal, zbuf, shadow)
        self.warnings = []
        self._details_from_anchors(owner, normal, zbuf)
        return self.geom

    def texture(self, design, key, owner):
        if self.kind == "icon":                    # texture is noise at 32 px
            return
        for t in self.model.textures:
            _apply_texture(self, design, key, owner, t)

    def _unproject(self, x, y, z):
        """View-space point for pixel centre (x, y) at depth z."""
        return ((x + 0.5 - self.ox) / self.S, (self.oy - y - 0.5) / self.S, z)

    def project(self, p, joint=None):
        v = self.cam.pt(p, joint)
        return self.ox + v[0] * self.S, self.oy - v[1] * self.S, v[2]

    def _visible(self, p, tol=1.2, joint=None, free=False):
        sx, sy, z = self.project(p, joint)
        x, y = int(sx), int(sy)
        if not (0 <= x < W and 0 <= y < H):
            return None
        if self.zbuf[y][x] < -1e8:
            return (x, y, sx, sy) if free else None
        if z < self.zbuf[y][x] - tol:
            return None
        return x, y, sx, sy

    def _details_from_anchors(self, owner, normal, zbuf):
        m = self.model
        self.details = [d for d in self.details if not getattr(self, "_auto", None) or d not in self._auto]
        auto = []
        for pts, col, jn, free in m.lines:
            if free and self.kind == "icon":      # whiskers/antennae smudge at icon size
                continue
            prev = None
            for p in _spline(pts, 8):
                v = self._visible(p, joint=jn, free=free)
                if v:
                    if prev:
                        for q in _bresenham(prev, (v[0], v[1])):
                            auto.append((q[0], q[1], col))
                    prev = (v[0], v[1])
                else:
                    prev = None
        for p, col, jn in m.pixels:
            v = self._visible(p, joint=jn)
            if v:
                auto.append((v[0], v[1], col))
        for e in m.eyes:
            v = self._visible(e["c"], tol=1.6, joint=e["joint"])
            if not v:
                if self.kind == "front":   # (not for icons)
                    self.warnings.append("an eye at %s is hidden in the front view (turn the head "
                                         "more, bring the eye forward, or shrink the muzzle)"
                                         % (tuple(round(c, 1) for c in e["c"]),))
                continue
            x, y, sx, sy = v
            n = normal.get((x, y), (0, 0, 1))
            face = max(0.0, n[2])
            if face < (0.05 if self.kind == "back" else 0.15):
                if self.kind == "front":
                    self.warnings.append("an eye faces away from the front camera (face %.2f)" % face)
                continue
            narrow = 0 if face >= 0.75 else (1 if face >= 0.45 else 2)
            if self.kind == "back":                   # back view: only a sliver shows
                narrow = 3
                e = dict(e, _back=True)
            if getattr(self, "eye_scale", 1) != 1:
                e = dict(e, h=max(2, round(e["h"] * self.eye_scale)), brow=None)
            auto += _stamp_eye(sx, sy, e, narrow)
        self._auto = auto
        self.details = auto + [d for d in self.details if d not in auto]


def _hash(*v):
    h = 2166136261
    for x in v:
        h = ((h ^ (int(x) & 0xffffffff)) * 16777619) & 0xffffffff
    return h / 4294967295.0


def _surface_uv(p, n):
    """Coordinates across the surface: u runs round the body horizontally, v runs up the side
    (or back along the top on upward-facing surfaces)."""
    tx, tz = -n[2], n[0]
    L = math.hypot(tx, tz)
    if L < 0.35:                         # top / bottom surfaces: rows run along the body
        return p[2], -p[0] if n[1] > 0 else p[0]
    tx, tz = tx / L, tz / L
    return p[0] * tx + p[2] * tz, p[1]


def _apply_texture(pose, design, key, owner, t):
    S = pose.S
    size = max(t["size"], 4.2 / S)
    kind, part = t["kind"], t["part"]
    cw, ch = {"scales": (1.0, 0.8), "feathers": (0.85, 1.35), "fur": (1.0, 1.0),
              "plates": (1.0, 1.0), "stripes": (1.0, 1.0), "spots": (1.0, 1.0),
              "cracks": (1.0, 1.0)}.get(kind, (1.0, 1.0))
    cw, ch = cw * size, ch * size
    pix = {}
    for (x, y), p in pose.cpt.items():
        o = owner[y][x]
        if o is None or not (o.name == part or (t["marks"] and o.clip == part)):
            continue
        pix[(x, y)] = _surface_uv(p, pose.cnr[(x, y)])

    def cell(u, v):
        if kind in ("plates", "stripes"):
            return (math.floor(u / cw),) if kind == "stripes" else (math.floor((u + v * 0.2) / cw),)
        row0 = math.floor(v / ch)
        best, bd = None, 1e9
        for row in (row0 - 1, row0, row0 + 1):
            off = 0.5 * (row % 2)
            col0 = math.floor(u / cw - off)
            for col in (col0 - 1, col0, col0 + 1):
                jx = jy = 0.0
                if kind in ("fur", "spots", "cracks"):
                    jx = (_hash(row, col, t["seed"]) - 0.5) * 0.7
                    jy = (_hash(col, row, t["seed"] + 7) - 0.5) * 0.7
                cx, cy = (col + off + 0.5 + jx) * cw, (row + 0.5 + jy) * ch
                d = ((u - cx) / cw) ** 2 + ((v - cy) / ch) ** 2
                if d < bd:
                    bd, best = d, (row, col, cx, cy)
        return best
    ids = {xy: cell(*uv) for xy, uv in pix.items()}
    mark = set()
    for (x, y), c in ids.items():
        if kind in ("scales", "feathers", "plates"):
            below = ids.get((x, y + 1))
            side = ids.get((x + 1, y)) if kind == "plates" else None
            if (below is not None and below[:2] != c[:2]) or (side is not None and side[:1] != c[:1]):
                mark.add((x, y))
        elif kind == "stripes":
            if c[0] % 2:
                mark.add((x, y))
        elif kind == "cracks":
            if _hash(c[0], c[1], t["seed"] + 3) > t["density"]:
                continue
            for nb in ((x + 1, y), (x, y + 1)):
                o = ids.get(nb)
                if o is not None and o[:2] != c[:2]:
                    mark.add((x, y))
        else:
            row, col, cx, cy = c
            if _hash(row, col, t["seed"] + 11) > t["density"]:
                continue
            u, v = pix[(x, y)]
            if kind == "spots":
                if ((u - cx) / cw) ** 2 + ((v - cy) / ch) ** 2 < 0.09 + 0.25 / (S * S * size * size):
                    mark.add((x, y))
            else:                        # fur: short tick from the cell centre, down and back
                ex, ey = cx - 0.15 * cw, cy - 0.5 * ch
                dx, dy = ex - cx, ey - cy
                L2 = dx * dx + dy * dy or 1
                k = max(0.0, min(1.0, ((u - cx) * dx + (v - cy) * dy) / L2))
                if math.hypot(u - (cx + k * dx), v - (cy + k * dy)) * S < 0.55:
                    mark.add((x, y))
    for x, y in mark:
        k = key[y][x]
        if not k or k[0] != "ramp":
            continue
        ramp = design.ramps[k[1]]
        lo = 1 if ramp.outline else 0
        i = k[2] + t["tone"]
        if lo <= i < len(ramp.tones) and i != k[2]:
            key[y][x] = ("ramp", k[1], i)


def _bresenham(a, b):
    (x0, y0), (x1, y1) = a, b
    dx, dy = abs(x1 - x0), -abs(y1 - y0)
    sx, sy = (1 if x0 < x1 else -1), (1 if y0 < y1 else -1)
    err = dx + dy
    out = []
    while True:
        out.append((x0, y0))
        if x0 == x1 and y0 == y1:
            return out
        e2 = 2 * err
        if e2 >= dy:
            err += dy
            x0 += sx
        if e2 <= dx:
            err += dx
            y0 += sy


# Gen 3 eye templates, studied from vanilla face crops. Rows top to bottom; the LEFT column
# is the front of the face (towards the nose in the front view).
# K dark/outline   P pupil (dark)   W white   I iris   i iris shadow   . leave the skin
EYE_STYLES = {
    # cute dark bead with a glint: Pikachu, Marill, Mareep, Spheal, Torchic
    "bead": {2: ["WK", "KK"], 3: ["WK", "KK", "KK"], 4: [".KK", "WKK", "KKK", ".KK"],
             5: [".KK.", "KWKK", "KWKK", "KKKK", ".KK."],
             6: [".KK.", "KWWK", "KWKK", "KKKK", "KKKK", ".KK."]},
    # tiny dot eyes on big or round bodies: Phanpy, Wailmer, Snorlax-like
    "dot": {1: ["K"], 2: ["K", "K"], 3: ["KK", "KK"]},
    # white eye, small pupil towards the front: Psyduck, Poliwag, Gastly, Spinda
    "pupil": {3: [".K.", "KPW", ".K."], 4: [".KK.", "KWWK", "KPWK", ".KK."],
              5: [".KK.", "KWWK", "KPWK", "KPWK", ".KK."],
              6: [".KKK.", "KWWWK", "KPPWK", "KPPWK", "KWWWK", ".KKK."]},
    # coloured iris under a dark upper lid, glint, open bottom: Chikorita, Totodile, Machop,
    # Larvitar, Umbreon, Zigzagoon (needs iris=)
    "iris": {3: ["KKK", "WPI", "iIi"], 4: [".KKK", "KWPK", "KIPI", ".iI."],
             5: [".KKK.", "KWPPK", "KIPPI", "KIIIi", ".ii.."],
             6: [".KKKK.", "KWWPPK", "KWIPPK", "KIIIIK", ".IIIi.", "..ii.."]},
    # narrow, slanted, a slit pupil: fierce finals and dark/dragon types: Treecko, Poochyena,
    # Mightyena, Electrike, Tyranitar, Blaziken (iris= yellow/red)
    "fierce": {2: ["..KKK", "KKIPK"], 3: ["...KK", ".KKIK", "KKIPK"],
               4: ["...KKK", "..KWIK", ".KIIPK", "KKKKK."],
               5: ["....KK", "..KKWK", ".KIIPK", "KIIIPK", ".KKKK."]},
    # cat-like: iris with a vertical slit: Meowth, Skitty, Absol
    "slit": {3: ["KIK", "IKI", "KIK"], 4: [".KKK.", "KIKIK", "KIKIK", ".KKK."], 5: [".KKK.", "KIKIK", "KIKIK", "KIKIK", ".KKK."],
             6: [".KKK.", "KWKIK", "KIKIK", "KIKIK", "KIKIK", ".KKK."]},
    # happy closed arc: Makuhita, Cyndaquil, Chansey-like
    "closed": {2: [".KK.", "K..K"], 3: [".KK.", "K..K", "...."]},
    # sleepy line with a lower lash: Slakoth, Drowzee-like
    "sleepy": {2: ["KKKK", ".KK."], 1: ["KKK"]},
    # half-closed lid, flat top: Slowpoke, Snorlax, Wobbuffet-like
    "lidded": {3: ["KKKK", "KWKK", ".KK."], 4: ["KKKK", "KWKK", "KKKK", ".KK."]},
    # bright gem eyes with no pupil: Sableye, ghosts, crystals (iris= the gem colour)
    "gem": {3: [".W.", "WIW", ".W."], 4: [".W.", "WIW", "WIW", ".W."],
            5: [".W.", "WIW", "WIW", "WIW", ".W."]},
    # coloured eye deep in a dark socket or visor: Aron, Lairon, Beldum, Golett-like
    "socket": {4: ["KKKK", "KWIK", "KIiK", "KKKK"], 5: [".KKK.", "KWIIK", "KIiIK", "KiiiK", ".KKK."]},
    # dark bead with a slanted flat top (determined, not evil): Bagon, Croconaw, Combusken
    "angry": {3: ["..K", "KWK", "KKK"], 4: ["..KK", ".KKK", "KWKK", ".KK."],
              5: ["...KK", "..KKK", ".KWKK", "KKKKK", ".KKK."]},
}


def _stamp_eye(sx, sy, e, narrow=0):
    """Pixels for one eye centred on the projected point (sx, sy)."""
    sizes = EYE_STYLES[e["style"]]
    h = min(sizes, key=lambda k: (abs(k - e["h"]), -k))
    rows = [list(r) for r in sizes[h]]
    w = len(rows[0])
    for _ in range(narrow):                       # far eye: drop the most redundant column
        if w <= 2:
            break
        cols = ["".join(r[i] for r in rows) for i in range(w)]
        cand = range(w)

        def redundancy(i):
            others = set("".join(cols[:i] + cols[i + 1:]))
            keeps = all(ch in others for ch in cols[i] if ch != ".")   # no unique colour lost
            same = max(sum(a == b for a, b in zip(cols[i], cols[j]))
                       for j in (i - 1, i + 1) if 0 <= j < w)
            return (keeps, 0 < i < w - 1, same, -abs(i - (w - 1) / 2))
        c = max(cand, key=redundancy)
        rows = [r[:c] + r[c + 1:] for r in rows]
        w -= 1
    if not e.get("glint", True):
        rows = [[("K" if ch == "W" and e["style"] in ("bead", "angry", "lidded") else ch) for ch in r]
                for r in rows]
    dark = e["dark"]
    iris = e["iris"]
    colours = {"K": dark, "P": dark, "W": "white",
               "I": ("%s:-2" % iris) if iris else "white",
               "i": ("%s:1" % iris) if iris else dark}
    x0, y0 = int(round(sx - w / 2)), int(round(sy - len(rows) / 2))
    px = []
    for j, r in enumerate(rows):
        for i, ch in enumerate(r):
            if ch in colours:
                px.append((x0 + i, y0 + j, colours[ch]))
    if e["brow"] and not e.get("_back"):
        by = y0 - 2
        for i in range(w + 1):
            down = (i <= w // 2) if e["brow"] == "angry" else (i > w // 2)
            px.append((x0 - 1 + i, by + (1 if down else 0), dark))
    return px


def icon_pose(design, front, height=25, width=29):
    """The front pose re-fitted to party-icon size (vanilla icons: ~22-27 px tall in a 32x32
    frame), same camera and joint turns. Eyes shrink to icon size (2-3 px). Rendering the model
    small keeps outlines, eyes, stripes and overlap lines crisp, unlike shrinking the sprite."""
    p = Pose3D(design, "icon", front.model, front.yaw, front.elev, front.S, front.ox, front.oy,
               front.turns)
    p.eye_scale = 0.55
    for _ in range(3):
        m = _measure(p)
        if not m:
            break
        bx0, by0, bx1, by1, mcx = m
        k = min(height / max(1, by1 - by0 + 1), width / max(1, bx1 - bx0 + 1))
        if abs(k - 1) > 0.02:
            p.S *= k
            p.ox = 32 - (32 - p.ox) * k
            p.oy = 60.5 + (p.oy - 60.5) * k
            continue
        p.ox += 32 - (bx0 + bx1) / 2
        p.oy += 59 - by1
        break
    p.geom = None
    return p


def _measure(pose):
    """Render geometry once; return bbox (x0, y0, x1, y1) and mass-centre x of the result."""
    owner = pose.geometry()[0]
    pts = [(x, y) for y in range(H) for x in range(W) if owner[y][x]]
    if not pts:
        return None
    xs, ys = [p[0] for p in pts], [p[1] for p in pts]
    return min(xs), min(ys), max(xs), max(ys), sum(xs) / len(xs)


def make_pose(design, kind, model, height=None, scale=None, yaw=None, elev=None, cx=None,
              bottom=None, back_ratio=1.22, plan="quadruped", turns=None, pose=None):
    """Fit the model into the box like vanilla sprites.
    front: height = target front height in px (see references/sprite_style.md by stage);
           centred on x = 32, standing on row 60 (the game re-aligns the bottom anyway).
    back:  scale = front scale x back_ratio (vanilla back/front area ~1.2-1.5); sits low and
           is cut by the bottom edge when big; centred on x = 30."""
    if plan not in PLANS:
        raise KeyError("plan %r: pick one of %s" % (plan, ", ".join(PLANS)))
    py, pe, pt = PLANS[plan][0 if kind == "front" else 1]
    yaw = py if yaw is None else yaw
    elev = pe if elev is None else elev
    t = {k: v for k, v in pt.items() if k in model.joints}
    for k, v in POSES.get(pose or "stand", {}).items():
        if k in model.joints:
            if k in t and not isinstance(v, (list, tuple)):
                v = (v, 0, 0)
            if k in t:                                   # add to the plan's turn
                a = t[k] if isinstance(t[k], (list, tuple)) else (t[k], 0, 0)
                v = tuple(x + y for x, y in zip(a, v))
            t[k] = v
    if pose and pose not in POSES:
        raise KeyError("pose %r: pick one of %s" % (pose, ", ".join(POSES)))
    for k, v in (turns or {}).items():              # hand turns ADD to plan + pose preset
        v = tuple(v) + (0,) * (3 - len(v)) if isinstance(v, (list, tuple)) else (v, 0, 0)
        a = t.get(k, 0)
        a = tuple(a) + (0,) * (3 - len(a)) if isinstance(a, (list, tuple)) else (a, 0, 0)
        t[k] = tuple(x + y for x, y in zip(a, v))
    turns = t
    cam = Rig(yaw, elev, model.joints, turns)
    x0, x1, y0, y1 = _bbox_at(model, cam)
    if scale is None:
        if kind == "back" and getattr(design, "_front", None) is not None and getattr(design._front, "S", None):
            scale = design._front.S * math.sqrt(back_ratio) * 1.08
        else:
            scale = (height or 44) / max(1e-6, (y1 - y0))
    want_cx = cx if cx is not None else (32 if kind == "front" else 30)
    ox = want_cx - (x0 + x1) / 2 * scale
    oy = 60.5 + y0 * scale
    pose = Pose3D(design, kind, model, yaw, elev, scale, ox, oy, turns)
    for _ in range(3):                           # refine on the real raster
        m = _measure(pose)
        if not m:
            break
        bx0, by0, bx1, by1, mcx = m
        if kind == "front" and height and scale is not None and _ == 0:
            k = max(1, height - 2) / max(1, by1 - by0 + 1)    # the outline adds 1 px each side
            k = min(k, 60.0 / max(1, bx1 - bx0 + 1))           # never wider than the box
            pose.S *= k
            pose.ox = want_cx - (want_cx - pose.ox) * k
            pose.oy = 60.5 + (pose.oy - 60.5) * k
            continue
        pose.ox += want_cx - mcx
        if kind == "front":
            pose.oy += (bottom if bottom is not None else 60) - by1
        else:
            h = by1 - by0 + 1
            tgt = bottom if bottom is not None else (57 if h <= 48 else 63 + min(12, int((h - 48) * 0.6)))
            shift = tgt - by1
            if by0 + shift < 2 and bottom is None:
                shift = 2 - by0 if 2 - by0 > shift else shift
            pose.oy += shift
    if kind == "front":
        h = height or 44
        cap = max(3, round(h * 0.115)) if h <= 44 else max(2, round(h * 0.075))
        for e in model.eyes:
            if e["style"] not in ("closed", "sleepy", "dot") and e["h"] > cap:
                pose.warnings_static = getattr(pose, "warnings_static", []) + [
                    "eye h=%d is big for a %d px front (vanilla-comparable max ~%d; quadruped "
                    "finals 2-3)" % (e["h"], h, cap)]
                break
    pose.geom = None
    return pose
