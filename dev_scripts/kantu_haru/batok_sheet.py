"""The three outside maps of Mt. Batok, today above and proposed below, with the ways up marked. Writes out/batok_outside_*.png"""
import lower_face, upper_face, summit
from lib import *
import subprocess
OUT = os.path.join(HERE, 'out'); os.makedirs(OUT, exist_ok=True); from tk import font
Y, B, O = (255, 214, 64), (120, 200, 255), (255, 140, 60)
ROUTES = {
    'LowerFace': (lower_face, [(Y, [(6, 45), (30, 45), (30, 39), (36, 30), (36, 23), (22, 20), (22, 14), (23, 8)]), (B, [(25, 32), (13, 32), (4, 32), (4, 25), (14, 21), (22, 21)])]),
    'UpperFace': (upper_face, [(Y, [(6, 48), (19, 50), (19, 44), (10, 39)]), (Y, [(10, 25), (16, 29), (26, 29), (40, 25)]), (Y, [(26, 13), (20, 13), (20, 6), (22, 0)]), (B, [(20, 43), (26, 37), (26, 30)]), (O, [(28, 15), (39, 15)])]),
    'Summit': (summit, [(Y, [(22, 33), (21, 20), (21, 12)])]),
}
for n, (mod, rs) in ROUTES.items():
    m = mod.build(); mod.dress(m); e = m.check(); print(n, len(e), e[:6]); new = draw(m.g, 'gTileset_TosaReserveShrines').convert('RGB')
    d = subprocess.run(['git', '-C', ROOT, 'show', 'a8f91f8443:data/layouts/MtBatok_%s/map.bin' % n], capture_output=True, check=True).stdout; ow = {'LowerFace': 36, 'UpperFace': 32, 'Summit': 28}[n]; v = [k & 1023 for k in struct.unpack('<%dH' % (len(d) // 2), d)]
    g = [v[i:i + ow] for i in range(0, len(v), ow)]; old = draw(g, 'gTileset_Cave').convert('RGB'); mk = new.copy().convert('RGBA'); ov = Image.new('RGBA', mk.size); q = ImageDraw.Draw(ov); seen = m.walk
    for c, pts in rs:
        way = []
        for a, b in zip(pts, pts[1:]):
            s, par = m.walk(a)
            if b not in par: print('  no way', a, b); continue
            way += route(par, b)
        q.line([(x * 16 + 8, y * 16 + 8) for x, y in way], fill=c + (235,), width=5, joint='curve')
        x, y = way[0]; q.ellipse((x * 16, y * 16, x * 16 + 16, y * 16 + 16), fill=c + (255,)); x, y = way[-1]; q.polygon([(x * 16, y * 16 + 14), (x * 16 + 16, y * 16 + 14), (x * 16 + 8, y * 16)], fill=c + (255,))
    mk.alpha_composite(ov); w = old.width + new.width * 2 + 48; o = Image.new('RGB', (w, max(old.height, new.height) + 44), (28, 30, 36)); q = ImageDraw.Draw(o); x = 0
    for t, i in (('Today', old), ('Proposed', new), ('The ways up', mk.convert('RGB'))): q.text((x + 4, 6), t, font=font(24, True), fill=(255, 255, 255)); o.paste(i, (x, 44)); x += i.width + 24
    o.save(os.path.join(OUT, 'batok_outside_%s.png' % n.lower())); print(o.size)
