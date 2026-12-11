"""Debug: render the back of a design module at several head turns into one strip."""
import sys, os, importlib
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from PIL import Image
mod = importlib.import_module(sys.argv[1])
plan = sys.argv[2]
out = Image.new("RGB", (64 * 4 * (len(sys.argv) - 4), 256), (248, 248, 240))
for k, t in enumerate(sys.argv[4:]):
    mod.d.back3d(mod.m, plan=plan, turns={"head": float(t)})
    mod.d.build()
    im = mod.d._img(mod.d.back_idx, mod.d.palette).convert("RGBA").resize((256, 256), Image.NEAREST)
    out.paste(im, (k * 256, 0), im.split()[-1] if False else None)
out.save(sys.argv[3])
