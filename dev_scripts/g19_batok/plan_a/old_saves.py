"""Old saves inside Batok: before G19 the five caves were placeholder boxes, open almost wall to wall, so a save made in one
can stand the player on a square that is now rock, water or a room only Surf leaves. For each square a player could
stand on before G19 (reachable from the old cave's warps), can the player walk from it in the re-laid cave to a warp
(on foot, the boulders left where they stand, the game's height, ledge and one-way rules)?

The answer is no for hundreds of squares, which is why the game moves such a save (MtBatok_RescueOldSave in
src/overworld.c: without FLAG_BATOK_RELAID_SEEN, Continue in one of these caves puts the player on its warp 0).
play.py's oldsave test loads real old saves.

    .venv/bin/python -B dev_scripts/g19_batok/plan_a/old_saves.py
"""
import os
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import play  # noqa: E402

OLD = ['MtBatok_1F', 'MtBatok_2F', 'MtBatok_3F', 'MtBatok_East_1F', 'MtBatok_East_2F']


def before_g19(rel):
    run = lambda *a: subprocess.run(['git', '-C', play.WT] + list(a), capture_output=True).stdout  # noqa: E731
    added = run('log', '--diff-filter=A', '--format=%H', '--', 'data/maps/MtBatok_East_3F/map.json').decode().split()
    return run('show', '%s~1:%s' % (added[-1], rel))


def steps(m, solid, st):
    """play.bfs's moves on foot, with the boulders standing still (so a square behind them counts only if it's free anyway)"""
    (x, y), z = st
    for (dx, dy) in play.D:
        a, b = x + dx, y + dy
        if not m.inside(a, b) or (a, b) in solid:
            continue
        beh = m.beh(a, b)
        if play.edge_blocked(m.beh(x, y), beh, (dx, dy)):
            continue
        if beh in play.JUMP:
            if play.JUMP[beh] != (dx, dy):
                continue
            a2, b2 = a + dx, b + dy
            if not m.inside(a2, b2) or m.coll(a2, b2) or (a2, b2) in solid:
                continue
            e2 = m.elev(a2, b2)
            yield (a2, b2), e2 if e2 not in (0, 15) else z
            continue
        if m.coll(a, b) or beh in play.WATER:
            continue
        e = m.elev(a, b)
        if e not in (0, 15) and z not in (0, 15) and e != z:
            continue
        yield (a, b), e if e not in (0, 15) else z


def main():
    from collections import deque
    bad_all = 0
    for name in OLD:
        m = play.Map(name)
        so, bo = m.solid_objects()
        solid = so | bo
        oc = struct.unpack('<%dH' % (m.w * m.h), before_g19('data/layouts/%s/map.bin' % name))
        warps = {(w['x'], w['y']) for w in m.j['warp_events']}
        states = [((x, y), z) for y in range(m.h) for x in range(m.w) for z in range(16)]
        back = {}
        for st in states:
            for t in steps(m, solid, st):
                back.setdefault(t, set()).add(st)
        good = {st for st in states if st[0] in warps}
        q = deque(good)
        while q:
            st = q.popleft()
            for p in back.get(st, ()):
                if p not in good:
                    good.add(p)
                    q.append(p)
        # where a player could stand before G19: reachable on foot from the old cave's warps (the old map, old objects)
        import json
        om = play.Map(name)
        om.c, om.j = oc, json.loads(before_g19('data/maps/%s/map.json' % name))
        osolid = set().union(*om.solid_objects())
        seen = set()
        for w in om.j['warp_events']:
            sq = (w['x'], w['y'])
            e = om.elev(*sq)
            seen.add((sq, e if e not in (0, 15) else 3))
        q = deque(seen)
        while q:
            st = q.popleft()
            for t in steps(om, osolid, st):
                if t not in seen:
                    seen.add(t)
                    q.append(t)
        open_old = sorted({sq for sq, _ in seen} - solid)
        inside = sum(1 for sq in open_old if m.coll(*sq))
        stuck = []
        for sq in open_old:
            e = m.elev(*sq)
            z = e if e not in (0, 15) else 3           # the game takes the player's height from the square it loads on
            if (sq, z) not in good:
                stuck.append(sq)
        bad_all += len(stuck)
        print('%s: %d squares a player could stand on before G19, %d of them rock now; %d can\'t walk to a warp%s'
              % (name, len(open_old), inside, len(stuck), (': %s' % stuck[:12]) if stuck else ''))
    print('%d squares in all: an old save on one continues at its cave\'s warp 0 (MtBatok_RescueOldSave)' % bad_all)


if __name__ == '__main__':
    main()
