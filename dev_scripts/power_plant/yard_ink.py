"""The dark outline on the yard's boards, gates and pipes, put into the installed tiles with repaint.py: the owner's pick of 17 December 2026 ("All but the
gantry"; the indoor boards have had it since). Only the edge's colour changes. Once it's in, running it again finds nothing to change.
usage: .venv/bin/python -B dev_scripts/power_plant/yard_ink.py [--write] [--look folder]"""
import json, os, re, struct, sys
import art
was = art.ink_out; art.ink_out = lambda a, *k, **kw: a                          # the yard drawn without the outline, for the pipes
import exterior as E
OLD = {go.rec[3:5]: go.rec[2] for _, go in E.things if go.rec[0] == "art" and go.rec[1][:4] == "pipe"}
art.ink_out = was; del sys.modules["exterior"]
import exterior as E
from PIL import Image
from repaint import Map, PNG, ROOT, T, png, repaint

N = "data/tilesets/secondary/power_plant_outside/anim/north.png"
run0 = int(re.search(r"so they share\n// tiles (\d+)-", open(ROOT + "/src/tileset_anims.c").read())[1])
M = Map("PowerPlant_Layout", "power_plant_outside", "power_plant_outside", (run0, png(N)[0].width // 8, N, 21)); J = json.load(open(ROOT + "/dev_scripts/power_plant/outside.json")); L = J["left"] * T
dark = {}
for x, y, v in re.findall(r"\{(\d+), (\d+), 0x([0-9A-F]+)", open(ROOT + "/src/data/power_plant.h").read().split("sWithoutPower[]")[1]): dark.setdefault((int(x), int(y)), set()).add(int(v, 16) & 1023)
for c, ms in dark.items(): M.seen[c] |= ms
off, on = (lambda c, n: n in dark.get(c, (n,))), (lambda c, n: n not in dark.get(c, ()))          # map.bin has the power on
assert all(M.base[x + y * M.w] not in ms for (x, y), ms in dark.items()), "a cell that looks the same without power"


def picture(m, lights, box):
    im = Image.new("RGB", (box[2] * T, box[3] * T))
    for y in range(box[3]):
        for x in range(box[2]):
            c = x + box[0], y + box[1]; n = next(iter(dark.get(c, ()))) if not lights and c in dark else m.base[c[0] + c[1] * m.w]; e = m.meta[n]
            for k in range(8):
                t = m.tile(e[k] & 1023, c[1])
                for i in range(64):
                    v = t[i] if t else 0
                    if v or (k < 4 and not t): im.putpixel((x * T + k % 2 * 8 + (7 - i % 8 if e[k] >> 10 & 1 else i % 8), y * T + k // 2 % 2 * 8 + (7 - i // 8 if e[k] >> 11 & 1 else i // 8)), m.pal[e[k] >> 12][v])
    return im


if __name__ == "__main__":
    places = []
    for _, go in E.things:
        r = go.rec
        if r[0] != "art": continue
        name, new, x, y = r[1], r[2], r[3] + L, r[4]
        if name == "panel": places += [(art.panel_v2(s), art.panel_v2(s, True), x, y, f) for s, f in ((0, off), (1, on))]
        elif name in ("gate across", "gate along"): a = name == "gate across"; places += [(art.gate_v2(a, s), art.gate_v2(a, s, True), x, y, f) for s, f in ((False, off), (True, on))]
        elif name[:4] == "pipe":
            places.append((OLD[x - L, y], new, x, y))
    look = sys.argv[sys.argv.index("--look") + 1] if "--look" in sys.argv else None
    boxes = [(l, b) for l in (True, False) for b in ((8, 8, 24, 16), (38, 16, 14, 9), (10, 30, 18, 8), (53, 12, 22, 14), (31, 30, 28, 9))]
    before = [picture(M, *b) for b in boxes] if look else []
    print("yard: %d pieces," % len(places), *repaint(M, places))
    if look:
        for k, (b, im) in enumerate(zip(boxes, before)): im.save(look + "/yard%d_a.png" % k); picture(M, *b).save(look + "/yard%d_b.png" % k)
    if "--write" in sys.argv:
        for p, (im, hit) in PNG.items():
            if hit: im.save(os.path.join(ROOT, p), bits=4); print("wrote", p)
        if getattr(M, "touched", 0):
            for h, d in enumerate(M.dirs):
                p = os.path.join(ROOT, d, "metatiles.bin"); n = os.path.getsize(p) // 16
                open(p, "wb").write(b"".join(struct.pack("<8H", *M.meta[h * 512 + i]) for i in range(n))); print("wrote", d + "/metatiles.bin")
