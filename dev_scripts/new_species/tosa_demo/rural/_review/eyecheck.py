"""Debug: which eyes survive in the front render, for a design module's model."""
import sys, os, importlib
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
mod = importlib.import_module(sys.argv[1])
p = mod.d._front
d = p.d if hasattr(p, "d") else mod.d
key = d.render(p)
for e in mod.m.eyes:
    v = p._visible(e["c"], tol=1.6, joint=e["joint"])
    print("side", e["side"], "proj", [round(c, 1) for c in p.project(e["c"], e["joint"])], "visible", v)
