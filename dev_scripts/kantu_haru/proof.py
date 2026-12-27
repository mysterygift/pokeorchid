from lib import *
import kantu, route304
k = kantu.build(); r = route304.build(); print('tiles', k.check(), r.check())
d, l, g0, s0 = load('KantuFalls')
mine = {(x, y) for y in range(84) for x in range(65) if k.g[y][x] != g0[y][x]}
for st in ('PEGS', 'DIGGING', 'BUILDING', 'WARM_RIVER', 'STOPPED', 'CENTRE'):
    g = KR.load('LAYOUT_KANTU_FALLS_' + st)
    c = [(x, y) for x, y in mine if g[y][x] & 1023 != g0[y][x] and not (g[y][x] & 1023 in WET and g0[y][x] in WET) and k.g[y][x] not in WET]
    b = [(x, y) for x, y in mine if g[y][x] & 1023 != g0[y][x] and k.g[y][x] in WET]
    print(st, 'props/trees clash', sorted(c), 'bank cells to redo', len(b))
ev = d['object_events']; print('people standing on something of mine', [(o['x'], o['y'], o['script']) for o in ev if k.solid[o['y']][o['x']] and (o['x'], o['y']) in mine])
wet = [(x, y) for y in range(84) for x in range(65) if k.g[y][x] in WET]
start = (28, 80)
for w in wet: k.solid[w[1]][w[0]] = 1
seen, par = k.walk(start); print('road east', (64, 40) in seen, 'gap', (64, 48) in seen)
seen2, _ = k.walk(start, blocked=kantu.TRIGGERS); print('past Haru without meeting them:', (37, 57) in seen2, (64, 40) in seen2)
for p in kantu.PEOPLE: print('kantu person', p[0], (p[1], p[2]), 'free', not k.solid[p[2]][p[1]], 'reach', (p[1], p[2]) in seen)
print('balls', [(b, b in seen, k.solid[b[1]][b[0]]) for b in kantu.BALLS])
# ledges hop where they should: right bridge's side gets back only by hopping
s3, _ = k.walk((50, 64)); print('from behind the ledge to the far bank', (37, 57) in s3)
ro, rp = r.walk((0, 14)); print('304 mouth', (75, 14) in ro, 'balls', [(b, b in ro, r.solid[b[1]][b[0]]) for b in route304.BALLS])
for p in route304.PEOPLE: print('304 person', p[0], (p[1], p[2]), 'free', not r.solid[p[2]][p[1]], 'reach', (p[1], p[2]) in ro)
# nobody trapped: every square can get to both ends; ways through with the others shut
stuck = [c for c in ro if (0, 14) not in r.walk(c)[0]]; print('squares with no way back west', len(stuck), stuck[:5])
def sight(p, n=5):
    dx, dy = {'N': (0, -1), 'S': (0, 1), 'W': (-1, 0), 'E': (1, 0)}[p[3]]; o = [(p[1], p[2])]
    for i in range(1, n):
        c = (p[1] + dx * i, p[2] + dy * i)
        if r.solid[c[1]][c[0]]: break
        o.append(c)
    return o
opt = [c for p in route304.PEOPLE if p[4] == 'opt' for c in sight(p)]
print('through 304 past every optional Trainer', (75, 14) in r.walk((0, 14), blocked=opt)[0])
grass = [(x, y) for y in range(30) for x in range(76) if r.g[y][x] in (TALL, 0x1C6, 0x1C7, 0x12E)]
s, p = r.walk((0, 14), blocked=opt + grass); print('main way with no grass', (75, 14) in s, len(route(p, (75, 14))) if (75, 14) in s else '')
s, p = r.walk((0, 22), blocked=[(28 // 1, y) for y in range(12, 16)]); print('by the hollow only', (75, 14) in s)
