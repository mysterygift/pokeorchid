"""Before and after of the two built maps, from git's last commit before them and from what is installed. usage: python -B sheets.py [commit]"""
from lib import *
import struct, subprocess, kantu, route304, overview_kit as ov
REV = sys.argv[1] if len(sys.argv) > 1 else 'bf57ddded9'
def old(path, w):
    b = subprocess.run(['git', 'show', '%s:%s' % (REV, path)], capture_output=True, cwd=ROOT, check=True).stdout; v = [q & 1023 for q in struct.unpack('<%dH' % (len(b) // 2), b)]
    return [v[i:i + w] for i in range(0, len(v), w)]
SH, GA = 'gTileset_TosaReserveShrines', 'gTileset_Galangal'; OUT = os.path.join(HERE, 'mockups')
k = load('KantuFalls')[2]; r = load('Route304')[2]
ki = ov.dress(draw(k, SH), [*kantu.PEOPLE, ('wally', *kantu.HARU, 'N')], kantu.BALLS); ri = ov.dress(draw(r, GA), route304.PEOPLE, route304.BALLS)
def save(im, n): im.convert('RGB').save(os.path.join(OUT, n)); print(n, im.size)
box = (22 * 16, 40 * 16, 65 * 16, 84 * 16)
a = kit.label(draw(old('data/layouts/KantuFalls/map.bin', 65), SH).crop(box), 'BEFORE'); b = kit.label(ki.crop(box), 'NOW')
o = Image.new('RGBA', (a.width + b.width + 12, a.height), (24, 24, 28, 255)); o.paste(a, (0, 0)); o.paste(b, (a.width + 12, 0)); save(o, '1_kantu_before_after.png')
a = kit.label(draw(old('data/layouts/Route304/map.bin', 50), 'gTileset_TosaPort'), 'BEFORE: Route 304'); b = kit.label(ri, 'NOW: Route 304')
o = Image.new('RGBA', (b.width, a.height + b.height + 12), (24, 24, 28, 255)); o.paste(a, (0, 0)); o.paste(b, (0, a.height + 12)); save(o, '2_route304_before_after.png')
c = ri.crop((58 * 16, 6 * 16, 76 * 16, 22 * 16)); save(kit.label(c.resize((c.width * 3, c.height * 3), 0), 'Route 304, the forest end (3x)', 'The shade now runs on behind the trees on both sides.'), '6_woods.png')
