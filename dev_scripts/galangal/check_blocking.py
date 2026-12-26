"""Can a Trainer, or anyone else standing still, cut a way off? For every map of the forest and the Trail: with everyone at home, and
then with each Trainer moved to every square where their walk up to the player can end, every two warps joined on the empty
map must still be joined (the cliff is in two parts, with 2F between them).
Item balls count as people (they block until picked up); a Trainer who sees the player only ever stops next to them, on their line.

usage: .venv/bin/python -B dev_scripts/galangal/check_blocking.py"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from play import Map

MAPS = ['GalangalForest', 'ChallengersTrail_1F', 'ChallengersTrail_Cliffs', 'ChallengersTrail_2F', 'ChallengersTrail_3F', 'ChallengerGate']
FACE = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}


def stand(w):
    """a warp's square, or the one in front of it when the warp sits in a wall (a door the player steps out of)"""
    return w['x'], w['y']


def check(folder):
    m = Map(folder); obs = m.j['object_events']; home = {(o['x'], o['y']) for o in obs}
    warps = [stand(w) for w in m.j['warp_events']]
    if folder == 'ChallengerGate': warps = [w for w in warps if w != (0, 0)]
    bad = []; pairs = [(a, b) for a in warps for b in warps if a < b and m.path(a, b) is not None]

    def joined(people, why):
        for a, b in pairs:
            if m.path(a, b, people - {a, b}) is None: bad.append('%s: %s cuts %s off from %s' % (folder, why, a, b)); return

    joined(home, 'everyone at home')
    for o in obs:
        if o.get('trainer_type', 'TRAINER_TYPE_NONE') == 'TRAINER_TYPE_NONE': continue
        mv = o['movement_type']; d = next((v for k, v in FACE.items() if k in mv), None)
        rng = int(o['trainer_sight_or_berry_tree_id']); x, y = o['x'], o['y']
        dirs = [d] if d else list(FACE.values())                      # look-around Trainers turn every way
        for dx, dy in dirs:
            for i in range(1, rng):                                    # walked i squares; the player is one further on
                c = (x + dx * i, y + dy * i)
                if m.cell(*c)[0]: break
                joined(home - {(x, y)} | {c}, '%s, walked to %s,' % (o['graphics_id'][14:], c))
    return bad


if __name__ == '__main__':
    out = [b for f in MAPS for b in check(f)]
    print('\n'.join(out) or 'no one blocks a way on any of the %d maps' % len(MAPS))
    sys.exit(1 if out else 0)
