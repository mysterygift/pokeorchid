"""Debug: front height and head share (rows owned by the 'head' part or its paints) / total."""
import sys, os, importlib
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
mod = importlib.import_module(sys.argv[1])
headparts = set(sys.argv[2].split(",")) if len(sys.argv) > 2 else {"head"}
d = mod.d
d.build()
owner = d._front.geom[0]
rows = [y for y in range(64) for x in range(64) if owner[y][x] is not None]
hrows = [y for y in range(64) for x in range(64) if owner[y][x] is not None and (owner[y][x].clip or owner[y][x].name) in headparts]
H = max(rows) - min(rows) + 1
h = max(hrows) - min(hrows) + 1
print("front h %d  head h %d  ratio %.2f" % (H, h, h / H))
