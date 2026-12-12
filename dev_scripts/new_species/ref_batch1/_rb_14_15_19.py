"""Shared helpers for micdoll / panda / yeti (ref_batch1 #14, #15, #19)."""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
SK = os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts")
sys.path.insert(0, SK)
SCRATCH = os.environ.get("RB_SCRATCH", "/private/tmp/claude-501/s/205438372216/scratchpad/rb")


def finish(d, slug, ref):
    out = os.path.join(HERE, slug)
    d.save(out)
    os.makedirs(SCRATCH, exist_ok=True)
    cmp_png = os.path.join(SCRATCH, slug + "_cmp.png")
    r = subprocess.run([sys.executable, os.path.join(SK, "refmatch.py"), "compare",
                        os.path.join(HERE, "refs", ref), out, cmp_png], capture_output=True, text=True)
    print(r.stdout.strip(), r.stderr.strip()[-500:])
    from PIL import Image
    a = Image.open(os.path.join(out, "front.png")).convert("RGBA").resize((384, 384), Image.NEAREST)
    b = Image.open(os.path.join(out, "back.png")).convert("RGBA").resize((384, 384), Image.NEAREST)
    c = Image.new("RGBA", (776, 384), "white")
    c.paste(a, (0, 0))
    c.paste(b, (392, 0))
    c.save(os.path.join(SCRATCH, slug + "_fb.png"))


class Frame:
    """Lay a model out in REFERENCE PIXELS: P(u, v, depth) -> model point, where u, v is a pixel
    of the reference and depth points at the front camera (plan yaw). E() places an ellipsoid
    whose radii are (screen-across, screen-up, depth), tilted by `tilt` degrees in the screen
    plane (+ = counter-clockwise on screen)."""

    def __init__(self, width, ground, yaw=30.0):
        import math
        self.yaw = yaw
        s, c = math.sin(math.radians(yaw)), math.cos(math.radians(yaw))
        self.right, self.toward = (-s, 0.0, c), (c, 0.0, s)
        self.w, self.ground = width, ground
        self.rot_yaw = yaw + 30.0           # prim x lies along the screen (probed: 60 at yaw 30)

    def P(self, u, v, dep=0.0):
        sx, sy = u - self.w / 2, self.ground - v
        return (sx * self.right[0] + dep * self.toward[0], sy, sx * self.right[2] + dep * self.toward[2])

    def S(self, cu, cv, r, u, v, sink=0.0, cdep=0.0, rdep=None):
        """Point on the camera-facing surface of an ellipsoid centred at (cu, cv, cdep) with radii
        r = (across, up) and depth radius rdep, under reference pixel (u, v)."""
        import math
        ra, ru = (r, r) if not isinstance(r, (list, tuple)) else r
        rd = rdep if rdep is not None else ra
        k = 1 - ((u - cu) / ra) ** 2 - ((v - cv) / ru) ** 2
        return self.P(u, v, cdep + rd * math.sqrt(max(0.0, k)) - sink)

    def E(self, m, part, u, v, dep, r, tilt=0.0, **kw):
        if not isinstance(r, (list, tuple)):
            r = (r, r, r)
        m.ellipsoid(part, self.P(u, v, dep), r, rot=(self.rot_yaw, -tilt, 0), **kw)
