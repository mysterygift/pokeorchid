"""Render the battle background mockups.

    .venv/bin/python -B dev_scripts/battle_backgrounds/build.py [OUT_DIR] [--module scenes_x] [scene ...]

Scenes live in scenes_*.py; each has PLACES = [(key, name, fn)], WHERE = {key: [MAPSEC_... or MAP_...]}
and optionally SAT and STAND_INS. --module builds one file's places only (default: scenes_v1); its sheets are
named sheet_<module>_day.png and so on (scenes_v1 keeps sheet_day.png).

For each place writes, into OUT_DIR (default mockups/v1):
  <key>.png         the 240x112 picture as it shows behind the battle
  <key>_wide.png    the whole 272x112 canvas (16 px either side for the shakes); install.py converts this
  <key>_night.png   the same canvas with the night palette (same tiles, other colours)
  <key>_battle.png / <key>_battle_night.png   in the battle screen with the tray, healthboxes and stand-ins
and sheet_day.png, sheet_night.png (2x) when every scene is drawn.
"""
import os
import subprocess
import sys

import importlib

import bbkit as B

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
PY = sys.executable
SAT = dict(route403=.24)
STAND_INS = dict()                                                # key -> (player, enemy); default Grovyle v Zigzagoon


def frame(src, dst, key):
    p, e = STAND_INS.get(key, ("grovyle", "zigzagoon"))
    subprocess.run([PY, "-B", os.path.join(HERE, "frame.py"), src, dst, p, e], check=True)


def sheet(out, files, names, fn):
    ims = [Image.open(os.path.join(out, f)) for f in files]
    w, h = ims[0].size
    sh = Image.new("RGB", (2 * (2 * w) + 36, (len(ims) + 1) // 2 * (2 * h + 26) + 12), (52, 56, 66))
    d = ImageDraw.Draw(sh)
    for i, (im, n) in enumerate(zip(ims, names)):
        x, y = 12 + i % 2 * (2 * w + 12), 12 + i // 2 * (2 * h + 26)
        d.text((x, y), n, fill=(230, 230, 236))
        sh.paste(im.resize((2 * w, 2 * h), Image.NEAREST), (x, y + 14))
    sh.save(os.path.join(out, fn))


def modules():
    """Every scene file, scenes_v1 first."""
    names = sorted(f[:-3] for f in os.listdir(HERE) if f.startswith("scenes_") and f.endswith(".py"))
    return ["scenes_v1"] + [n for n in names if n != "scenes_v1"]


if __name__ == "__main__":
    args = sys.argv[1:]
    mod = "scenes_v1"
    if "--module" in args:
        i = args.index("--module")
        mod = args[i + 1]
        del args[i:i + 2]
    M = importlib.import_module(mod)
    SAT.update(getattr(M, "SAT", {}))
    STAND_INS.update(getattr(M, "STAND_INS", {}))
    keys_ = set(k for k, _, _ in M.PLACES)
    out = args[0] if args and args[0] not in keys_ else os.path.join(HERE, "mockups", "v1")
    want = [v for v in args if v != out]
    os.makedirs(out, exist_ok=True)
    done = []
    for key, name, fn in M.PLACES:
        if want and key not in want:
            continue
        a = fn()
        B.finish(a, SAT.get(key, .24))
        n_col, n_pal, n_tiles, dith = B.stats(a)
        gap = B.pad_clearance(a)
        print("%-18s colours %2d, palettes %s, tiles %3d/%d, checker %.1f%%, floor above pads: enemy %d px, player %d px"
              % (key, n_col, n_pal, n_tiles, B.MAX_TILES, dith, gap["enemy"], gap["player"]))
        a.visible().save(os.path.join(out, key + ".png"))
        a.image().save(os.path.join(out, key + "_wide.png"))
        night = a.image() if getattr(a, "no_night", False) else B.night_image(a)   # underground: no night
        night.save(os.path.join(out, key + "_night.png"))
        night.crop((B.MARGIN, 0, B.MARGIN + B.VIS_W, B.VIS_H)).save(os.path.join(out, key + "_night_vis.png"))
        frame(os.path.join(out, key + ".png"), os.path.join(out, key + "_battle.png"), key)
        frame(os.path.join(out, key + "_night_vis.png"), os.path.join(out, key + "_battle_night.png"), key)
        os.remove(os.path.join(out, key + "_night_vis.png"))
        done.append((key, name))
    if len(done) == len(M.PLACES):
        keys, names = [k for k, _ in done], [n for _, n in done]
        pre = "sheet_" if mod == "scenes_v1" else "sheet_%s_" % mod[7:]
        sheet(out, [k + "_battle.png" for k in keys], names, pre + "day.png")
        sheet(out, [k + "_battle_night.png" for k in keys], [n + " (night)" for n in names], pre + "night.png")
        sheet(out, [k + ".png" for k in keys], names, pre + "bare.png")
