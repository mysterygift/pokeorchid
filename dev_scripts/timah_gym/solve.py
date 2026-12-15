"""Walk every reachable (place, sprinkler) state of the room: can the player ever get stuck, and how long is the answer?"""
import collections
import garden as g

DIRS = ((0, -1), (0, 1), (-1, 0), (1, 0))


def moves(s):
    x, y, st = s
    for i, j in DIRS:
        a, b = x + i, y + j
        if (a, b) in g.SPRINKLERS:
            k = g.SPRINKLERS.index((a, b))
            n = st[:k] + ("W" if st[k] == "E" else "E",) + st[k + 1:]
            assert (x, y) not in g.jet(n), "the player would be standing in the water"
            yield (x, y, n), "turn %d" % (k + 1)
        elif 1 <= a <= 13 and 2 <= b <= 22 and not g.blocked(a, b, st):
            yield (a, b, st), None


def explore():
    start = (*g.DOOR, g.START)
    prev, q, back = {start: None}, collections.deque([start]), collections.defaultdict(list)
    while q:
        s = q.popleft()
        for n, why in moves(s):
            back[n].append(s)
            if n not in prev:
                prev[n] = (s, why)
                q.append(n)
    return start, prev, back


def closure(seeds, back):
    seen, q = set(seeds), list(seeds)
    while q:
        for p in back[q.pop()]:
            if p not in seen:
                seen.add(p)
                q.append(p)
    return seen


def answer(prev, goal):
    steps, s = [], goal
    while prev[s]:
        s, why = prev[s]
        if why:
            steps.append((why, s[:2]))
    return steps[::-1]


def seen_by(t):
    """cells a trainer watches, up to the first wall"""
    x, y, d = t
    dx = 1 if d == "right" else -1
    out = []
    while True:
        x += dx
        if g.at(x, y) in "#HBS":
            return out
        out.append((x, y))


if __name__ == "__main__":
    start, prev, back = explore()
    goals = [s for s in prev if s[:2] == (g.HANA[0], g.HANA[1] + 1)]
    assert goals, "Hana can't be reached"
    stuck = set(prev) - closure(goals, back)
    noexit = set(prev) - closure([s for s in prev if s[:2] == g.DOOR], back)
    print("states", len(prev), "| can't reach Hana from", len(stuck), "| can't reach the door from", len(noexit))
    best = min(goals, key=lambda s: len(answer(prev, s)))
    print("answer:", answer(prev, best))
    for t in g.TRAINERS:                                      # can you reach Hana without crossing this trainer's view?
        view, q, seen = set(seen_by(t)), [start], {start}
        while q:
            for n, _ in moves(q.pop()):
                if n not in seen and n[:2] not in view:
                    seen.add(n)
                    q.append(n)
        print("trainer", t, "sight", len(view), "avoidable" if any(s[:2] == goals[0][:2] for s in seen) else "unavoidable")
