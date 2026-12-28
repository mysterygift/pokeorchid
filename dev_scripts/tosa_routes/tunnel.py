"""The tunnel between Faber Town's cave mouth and Route 307's: the road east once Meru is beaten. Mt. Batok's east side opens off it through two
doorways in the north wall, and the rock Pokemon sleep in front of those (they used to lie in East 1F's and 2F's own doorways). Read only; see install_tunnel.py."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'kantu_haru'))
from hollow import *


def door(m, x, y):
    """a doorway at the foot of a wall: y is the floor square in front of it"""
    while m.land(x, y): y -= 1
    if [m.g[y][x + i] for i in (-1, 0, 1)] != [0x219] * 3: m.err.append(('door off a straight wall', x, y, [hex(m.g[y][x + i]) for i in (-1, 0, 1)]))
    m.put(x, y, 0x20C, 0); m.elev[x, y] = 0; m.marks.setdefault('warp', []).append((x, y)); f = [(x - 1, y + 1), (x, y + 2), (x + 1, y + 1)]
    for a, b in f + [(x, y + 1)]:
        if not m.land(a, b) or m.solid[b][a]: m.err.append(('no room before the door', a, b))
    m.marks.setdefault('rock', []).extend(f)


def tunnel():
    m = Hollow(58, 36, [
        ('road', 0, [(5, 21), (10, 18), (17, 19), (22, 21), (28, 20), (33, 19), (39, 17), (46, 18), (52, 21), (53, 26), (48, 29), (41, 28), (35, 30), (27, 32), (20, 30), (14, 29), (6, 28)]),
        ('west', 1, [(7, 10), (12, 6), (20, 8), (24, 11), (23, 16), (18, 19), (10, 18), (6, 14)]),
        ('east', 1, [(33, 9), (39, 7), (47, 7), (52, 10), (52, 16), (46, 18), (38, 18), (33, 14)]),
    ])
    m.water([(28, 24), (31, 22), (38, 22), (39, 26), (34, 27), (28, 27)])
    m.grit(11); m.lay()
    m.stair(13, 21); m.stair(43, 20)
    m.out(10); m.out(48); door(m, 13, 10); door(m, 43, 10)
    m.place(dict(Hiker=(18, 24, 'n'), Benedict=(24, 25, 'L'), Laila=(46, 24, 'L')))
    m.scatter(8, 10)
    return m


if __name__ == '__main__':
    m = tunnel(); print('err', m.err); print('odd', m.odd()); print(m.marks)
    from lib import *
    t = KR.TS('gTileset_Cave'); o = Image.new('RGB', (m.W * 16, m.H * 16)); d = ImageDraw.Draw(o)
    for y, r in enumerate(m.g):
        for x, v in enumerate(r): o.paste(t.img(v).convert('RGB'), (x * 16, y * 16))
    for k, c in m.marks.items():
        for q in c: d.rectangle([q[0] * 16 + 3, q[1] * 16 + 3, q[0] * 16 + 12, q[1] * 16 + 12], outline={'warp': 'yellow', 'rock': 'red'}.get(k, 'cyan'))
    o.save(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mockups/tunnel.png'))
    s, _ = m.walk((m.marks['warp'][0]), block=m.marks['rock']); s = {c[:2] for c in s}; print('Faber to 307', m.marks['warp'][1] in s, 'doors with the rocks', [w in s for w in m.marks['warp'][2:]]); s = {c[:2] for c in m.walk(m.marks['warp'][0])[0]}; print('without', [w in s for w in m.marks['warp']])
