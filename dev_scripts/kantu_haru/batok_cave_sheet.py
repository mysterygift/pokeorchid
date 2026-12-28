"""Mt. Batok's eight cave floors, today beside proposed, with the ways through. Writes out/batok_cave_*.png (PYTHONPATH=dev_scripts/tiksi)"""
import json, os, struct, sys
import batok_caves as B
from hollow import ROOT, HERE
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'g19_batok', 'mockups'))
from common import Tiles, font, sprite, Image, ImageDraw
Y, L = (255, 214, 64), (120, 200, 255); T = Tiles('cave'); OUT = os.path.join(HERE, 'out')
WAYS = {'1F': [(0, 1)], '2F': [(0, 1)], '3F': [(0, 1)], 'East_1F': [(0, 1)], 'East_2F': [(0, 1), (1, 2)], 'East_3F': [(0, 1)], 'East_4F': [(0, 1)], 'Crevice': [(0, 1), (2, 3)]}
def pic(g):
    im = Image.new('RGB', (len(g[0]) * 16, len(g) * 16))
    for y, r in enumerate(g):
        for x, v in enumerate(r): a = T.img(v); im.paste(a, (x * 16, y * 16), a)
    return im
def way(m, a, b, block):
    seen, par = m.walk(a, block); e = next(s for s in seen if s[:2] == b); o = []
    while e: o.append(e[:2]); e = par[e]
    return o[::-1]
if __name__ == '__main__':
    lay = {l.get('id'): l for l in json.load(open(ROOT + '/data/layouts/layouts.json'))['layouts']}
    for n, f in B.MAPS.items():
        m = f(); new = pic(m.g); l = lay['LAYOUT_MT_BATOK_' + n.upper()]; d = os.popen('git -C %s show e228cea2b5:%s | xxd -p | tr -d "\\n"' % (ROOT, l['blockdata_filepath'])).read(); d = bytes.fromhex(d)
        w = {'1F': 44, '2F': 40, '3F': 36, 'East_1F': 40, 'East_2F': 40, 'East_3F': 40, 'East_4F': 30, 'Crevice': 28}[n]; v = struct.unpack('<%dH' % (len(d) // 2), d)
        old = pic([[q & 1023 for q in v[i:i + w]] for i in range(0, len(v), w)])
        for k, rel in (('t', 'people/hiker'), ('n', 'people/camper'), ('o', 'misc/ball_poke'), ('boulder', 'misc/pushable_boulder')):
            for x, y in m.marks.get(k, []): s = sprite(rel, 0, 16, 16 if k == 'boulder' else None); new.paste(s, (x * 16, y * 16 + 16 - s.height), s)
        mk = new.convert('RGBA'); ov = Image.new('RGBA', mk.size); q = ImageDraw.Draw(ov); W = m.marks['warp']; block = [p for k in 'tno' for p in m.marks.get(k, [])]
        for i, (a, b) in enumerate(WAYS[n]):
            p = way(m, W[a], W[b], block); c = Y if i == 0 or n == 'Crevice' else L
            q.line([(x * 16 + 8, y * 16 + 8) for x, y in p], fill=c + (235,), width=5, joint='curve')
            for x, y in p[:1]: q.ellipse((x * 16, y * 16, x * 16 + 16, y * 16 + 16), fill=c + (255,))
            for x, y in p[-1:]: q.polygon([(x * 16, y * 16 + 14), (x * 16 + 16, y * 16 + 14), (x * 16 + 8, y * 16)], fill=c + (255,))
        mk.alpha_composite(ov); o = Image.new('RGB', (old.width + new.width + 24, max(old.height, new.height) + 40), (28, 30, 36)); q = ImageDraw.Draw(o)
        q.text((4, 6), n.replace('_', ' ') + ', today', font=font(22, True), fill=(255, 255, 255)); q.text((old.width + 28, 6), 'Proposed, with the way through', font=font(22, True), fill=(255, 255, 255))
        o.paste(old, (0, 40)); o.paste(mk.convert('RGB'), (old.width + 24, 40)); o.save(OUT + '/batok_cave_%s.png' % n.lower())
