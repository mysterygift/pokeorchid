"""Debug: widest / median horizontal run of leg-part pixels (+ outline px either side) in the front."""
import sys, os, importlib, statistics
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
mod = importlib.import_module(sys.argv[1])
parts = set(sys.argv[2].split(","))
d = mod.d
d.build()
owner = d._front.geom[0]
rows = [y for y in range(64) for x in range(64) if owner[y][x] is not None]
H = max(rows) - min(rows) + 1
runs = []
for y in range(64):
    x = 0
    while x < 64:
        o = owner[y][x]
        if o is not None and (o.clip or o.name) in parts:
            s = x
            while x < 64 and owner[y][x] is not None and (owner[y][x].clip or owner[y][x].name) in parts:
                x += 1
            runs.append(x - s)
        x += 1
runs = [r for r in runs if r <= 12]
med = statistics.median(runs)
print("front h %d  leg run median %.1f px (+2 outline = %.1f, %.1f%%)  max %d" % (H, med, med + 2, 100 * (med + 2) / H, max(runs)))
