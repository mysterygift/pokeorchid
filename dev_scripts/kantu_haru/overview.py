"""Every map of this round on one picture, joined where they connect, and a sheet for each new one. Into mockups/."""
from lib import *
import kantu, route304, route303, batok_fork, faber, route307
OUT = os.path.join(HERE, 'mockups'); SH, GA, TP = 'gTileset_TosaReserveShrines', 'gTileset_Galangal', 'gTileset_TosaPort'
from overview_kit import dress

R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
def now(name, edit=None):
    d, l, g, s = load(name); m = Map(g, s)
    if edit: edit(m)
    return draw(m.g, l['secondary_tileset'])
def e302(m):                                   # the road carries on, and forks at the mountain's foot
    old = {(x, y) for y in range(30) for x in range(90) if m.g[y][x] in range(0x118, 0x12B)}
    m.patch(old | set(R(46, 11, 61, 12)) | set(R(60, 11, 61, 29)) | set(R(60, 17, 80, 18)) | set(R(79, 15, 80, 18)), 'sand')
k3 = route303.build(); fk = batok_fork.build(); fb = faber.build(); r7 = route307.build()
for n, m in (('303', k3), ('fork', fk), ('faber', fb), ('307', r7)): print(n, m.check())
P3 = [('sage', x, y, 'N') for x, y in route303.SAGES] + [('hiker', 19, 75, 'W'), ('black_belt', 27, 58, 'W'), ('camper', 7, 54, 'E'), ('bug_catcher', 24, 48, 'S'), ('picnicker', 5, 23, 'E'), ('expert_m', 11, 11, 'S')]
B3 = [(15, 75), (28, 57), (3, 52), (3, 34), (27, 32)]
PF = [('black_belt', 72, 21, 'N'), ('hiker', 50, 25, 'N'), ('hiker', 45, 13, 'W'), ('fisherman', 28, 33, 'E'), ('picnicker', 66, 32, 'N'), ('camper', 22, 19, 'W'), ('youngster', 43, 23, 'W')]; BF = [(55, 15), (12, 34), (73, 32), (73, 19)]
PB = [('black_belt', 27, 18, 'W'), ('hiker', 5, 27, 'N'), ('old_woman', 44, 41, 'S'), ('camper', 57, 38, 'W'), ('port_worker', 41, 18, 'S'), ('expert_f', 34, 27, 'W'), ('girl_1', 29, 26, 'E')]; BB = [(1, 39)]
IM = {
    'Kantu Waterfalls (built)': (0, 0, dress(draw(kantu.build().g, SH), [*kantu.PEOPLE, ('wally', *kantu.HARU, 'N')], kantu.BALLS)),
    'Route 304 (built)': (65, 26, dress(draw(route304.build().g, GA), route304.PEOPLE, route304.BALLS)),
    'Route 303 (mockup)': (2, 84, dress(draw(k3.g, SH), P3, B3)),
    'Faber Town (mockup)': (-13, 184, dress(draw(fb.g, TP), PB, BB)),
    'Route 302 (now, road carried on)': (-103, 184, now('Route302', e302)),
    'Training route (mockup)': (-53, 251, dress(draw(fk.g, SH), PF, BF)),
    'Route 307 (mockup)': (31, 245, dress(draw(r7.g, route307.TS), route307.PEOPLE, route307.BALLS)),
    'Pinestamp Town (now)': (35, 377, now('PinestampTown')),
}
X0, Y0 = -108, -5; o = Image.new('RGBA', ((146 + 108) * 16, 423 * 16), (24, 24, 28, 255)); q = ImageDraw.Draw(o); font = lambda n: kit.ImageFont.truetype('/System/Library/Fonts/Helvetica.ttc', n) if hasattr(kit, 'ImageFont') else __import__('PIL.ImageFont', fromlist=['x']).truetype('/System/Library/Fonts/Helvetica.ttc', n)
px = lambda x, y: ((x - X0) * 16, (y - Y0) * 16)
for n, (x, y, im) in IM.items():
    o.paste(im, px(x, y)); a, b = px(x, y); q.rectangle((a, b, a + im.width - 1, b + im.height - 1), outline=(255, 255, 255), width=3)
def tag(x, y, t, col=(20, 20, 24), size=44):
    a, b = px(x, y); w = q.textlength(t, font=font(size)); q.rounded_rectangle((a, b, a + w + 32, b + size + 22), 12, fill=col); q.text((a + 16, b + 8), t, font=font(size), fill=(255, 255, 255))
tag(1, 1, 'Kantu Waterfalls (built)'); tag(76, 21.5, 'Route 304 (built)'); tag(34, 100, 'Route 303 (mockup)'); tag(48.5, 190, 'Faber Town (mockup)')
tag(-102, 179.5, 'Route 302 (now, with its road carried on to the fork)'); tag(-52, 292.5, 'Training route at Mt. Batok\'s west foot, shut at the east end (mockup)'); tag(77, 300, 'Route 307 (mockup)'); tag(79, 392, 'Pinestamp Town (now)'); tag(112, 57, 'to Galangal Forest', (40, 90, 60))
LINK = [((-23, 199), (-10, 207), 'A'), ((43, 209), (53, 251), 'B')]                    # through the mountain
def dash(p, r, col, n=26):
    (a, b), (c, d) = px(p[0] + .5, p[1] + .5), px(r[0] + .5, r[1] + .5); L = max(abs(c - a), abs(d - b)); k = int(L // n)
    for i in range(0, k, 2): q.line((a + (c - a) * i / k, b + (d - b) * i / k, a + (c - a) * (i + 1) / k, b + (d - b) * (i + 1) / k), fill=col, width=10)
for a, b, n in LINK:
    dash(a, b, (255, 120, 60))
    for c in (a, b):
        u, v = px(c[0] + .5, c[1] + .5); q.ellipse((u - 28, v - 28, u + 28, v + 28), fill=(200, 70, 20), outline=(255, 255, 255), width=4); q.text((u, v), n, font=font(38), fill=(255, 255, 255), anchor='mm')
dash((-42.5, 214), (-42.5, 250), (90, 170, 255)); tag(-100, 232, 'Blue: one join. Route 302\'s south edge meets', (30, 80, 170), 36); tag(-100, 236, 'the top of the new route.', (30, 80, 170), 36)
tag(-102, 220, 'A, B: Mt. Batok\'s tunnels, west and east (as in the game now)', (170, 60, 20), 36)
o = o.convert('RGB'); o.save(OUT + '/10_overview_full.png'); s = o.resize((o.width // 2, o.height // 2), Image.LANCZOS); s.save(OUT + '/10_overview.png'); print(s.size)
def save(im, n): im.convert('RGB').save(os.path.join(OUT, n)); print(n, im.size)
i3 = IM['Route 303 (mockup)'][2]; t = Image.new('RGBA', (480 * 2 + 16, 800), (24, 24, 28, 255)); t.paste(i3.crop((0, 0, 480, 800)), (0, 0)); t.paste(i3.crop((0, 800, 480, 1600)), (496, 0)); t = t.resize((t.width * 3 // 2, t.height * 3 // 2), 0)
save(kit.label(t, 'Route 303: north half (left), south half (right)', 'From Faber Town, bottom right: down two hooks of rock by the stone stairs, over the stream, to the sages at the gateway.'), '7_route303.png')
save(kit.label(IM['Training route (mockup)'][2], 'Training route at Mt. Batok\'s west foot', 'Top left: from Route 302. The east end is shut by woods, with the Bulk Up TM in the last clearing.'), '8_batok_fork.png')
save(kit.label(IM['Faber Town (mockup)'][2], 'Faber Town, in a dip ringed by rock', 'The road from Route 303 runs down the middle, under both long bridges. Mt. Batok\'s caves: far left and far right.'), '9_faber.png')
i7 = IM['Route 307 (mockup)'][2]; t = Image.new('RGBA', (704 * 2 + 16, 1056), (24, 24, 28, 255)); t.paste(i7.crop((0, 0, 704, 1056)), (0, 0)); t.paste(i7.crop((0, 1056, 704, 2112)), (720, 0))
save(kit.label(t, 'Route 307: north half (left), south half (right)', 'Wild and roadless below Mt. Batok, then a first cottage and plot, two gentle hills down past ranches and crops, and fenced flower gardens you wind through to Pinestamp Town.'), '11_route307.png')
