"""Head share of the front height: rows covered by the given head parts / total rows."""
import importlib, os, sys
HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, HERE)
mod = importlib.import_module(sys.argv[1])
heads = set(sys.argv[2].split(","))
owner = mod.d._front.geometry()[0]
rows = [y for y in range(64) if any(owner[y][x] for x in range(64))]
hrows = [y for y in range(64) if any(owner[y][x] and getattr(owner[y][x], "name", owner[y][x]) in heads for x in range(64))]
print(sys.argv[1], "total", len(rows), "head", len(hrows), "ratio %.2f" % (len(hrows) / len(rows)))
