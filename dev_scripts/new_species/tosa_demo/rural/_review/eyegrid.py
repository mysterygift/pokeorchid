"""Debug: search head turn / eye az / el so both eyes are visible and apart (bird front)."""
import os, sys, importlib
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

mod = importlib.import_module("ayamjago3d")
m, d = mod.m, mod.d
eyes = list(m.eyes)
for t in (12, 16, 20, 24):
    d.front3d(m, height=48, plan="bird", pose="proud", turns={"body": (0, 8, 0), "neck": 4, "head": (t, 10, 0)})
    p = d._front
    d.render(p)
    for az in (18, 24, 30, 36):
        for el in (14, 22, 30):
            hc, hr = mod.HEAD_C, mod.HEAD_R
            c = m.on(hc, hr, az, el)
            r = []
            for cc in (c, (c[0], c[1], -c[2])):
                v = p._visible(cc, tol=1.6, joint="head")
                r.append(v[2] if v else None)
            if None not in r:
                print(t, az, el, "sep %.1f" % abs(r[0] - r[1]))
