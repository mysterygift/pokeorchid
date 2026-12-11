"""Debug: strip of front renders at several turns: frontvar.py module plan pose height out.png 'json' ..."""
import sys, os, json, importlib
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from PIL import Image
mod = importlib.import_module(sys.argv[1])
plan, pose, h, outp = sys.argv[2], sys.argv[3], int(sys.argv[4]), sys.argv[5]
specs = sys.argv[6:]
out = Image.new("RGB", (256 * len(specs), 256), (248, 248, 240))
for k, t in enumerate(specs):
    turns = {a: tuple(v) if isinstance(v, list) else v for a, v in json.loads(t).items()}
    mod.d.front3d(mod.m, height=h, plan=plan, pose=pose, turns=turns)
    mod.d.build()
    im = mod.d._img(mod.d.front_idx, mod.d.palette).convert("RGB").resize((256, 256), Image.NEAREST)
    out.paste(im, (k * 256, 0))
out.save(outp)
