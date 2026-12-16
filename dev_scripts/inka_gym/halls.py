"""Finished halls: takes a layout from search.cpp, stands the people in it and checks it again with the solver.

    halls.py <layout.txt> <out.txt> <number of trainers> [leader]

Trainers go where the way out passes in front of them, never where a machine moves, and only if the hall can still be finished
from everywhere with the same number of presses."""
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
BIN = os.environ.get("YARD", os.path.join(HERE, "yard"))


def solve(path, cap=3000000):
    return json.loads(subprocess.run([BIN, "json", path, str(cap)], capture_output=True, text=True).stdout)


def route(r):
    """[[(x, y, h)]] walked before each action, and to the way out"""
    return [[tuple(map(int, c.split(","))) for c in s["how"].split("|")[1].split()] for s in r["steps"][1:]] + \
        [[tuple(map(int, c.split(","))) for c in r["end"].split("|")[1].split()]]


def freeze(src, dst, most):
    """turns plain floor bays into sliding ice, one at a time, as long as the hall stays at least as hard and never traps you"""
    L = open(src).read().split("\n")
    w, d = map(int, L[0].split()[1:])

    def test(rows):
        open(dst, "w").write("\n".join([L[0]] + rows + L[1 + d:]))
        return solve(dst)
    rows = L[1:1 + d]
    best, done = test(rows), 0
    cons = [tuple(map(int, a.split()[1:])) for a in L if a.startswith("con")]
    spots = [(x, y, bw, bh) for bw, bh in ((7, 7), (7, 3), (3, 7), (3, 3)) for y in range(1, d - bh) for x in range(1, w - bw) if x % 4 == 1 and y % 4 == 1]
    for x, y, bw, bh in spots:
        if done >= most or any(rows[j][x:x + bw] != "." * bw for j in range(y, y + bh)) or any(x <= c[0] < x + bw and y <= c[1] + 1 < y + bh for c in cons):
            continue
        t = [r[:x] + "~" * bw + r[x + bw:] if y <= j < y + bh else r for j, r in enumerate(rows)]
        r = test(t)
        if r["ops"] >= best["ops"] and not r["stuck"] and r["states"] >= best["states"] * 0.7:
            rows, best, done = t, r, done + 1
    test(rows)
    print("iced", done, {k: best[k] for k in ("presses", "walks", "walk", "used", "rides", "states", "stuck")})


def main(src, dst, n, leader):
    import paint
    txt = open(src).read().rstrip("\n").split("\n")
    w = paint.World(src)
    people = []
    if leader:                                            # the Leader stands by the back wall, you stop in front
        gx, gy, gh = w.goal
        txt = [a for a in txt if not a.startswith("goal")] + [f"npc {gx} {gy} {gh}", f"goal {gx} {gy + 1} {gh}"]
        people.append((gx, gy, gh, "S"))

    def write(extra=()):
        open(dst, "w").write("\n".join(txt + [f"npc {x} {y} {h}" for x, y, h, *_ in extra]) + "\n")
        return solve(dst)
    base = write()
    print("without trainers:", {k: base[k] for k in ("presses", "walks", "walk", "used", "rides", "states", "stuck")})
    way = set()
    for c in w.cr:
        for x, y, _, o in c["p"]:
            way |= {(x + (0 if o else k), y + (k if o else 0)) for k in (-1, 0, 1)}
    steps = route(base)
    walked = {c for s in steps for c in s}
    ok = []
    for x, y, h in map(tuple, base["cells"]):
        near = any((x, y) == (c[0], c[1] + 1) for c in w.con) or abs(x - w.start[0]) + abs(y - w.start[1]) < 4 or abs(x - w.goal[0]) + abs(y - w.goal[1]) < 6
        if (x, y) in way or (x, y, h) in walked or near or w.t[y][x] not in ".123" or any(x == a and y - b in (0, -1, 1) for a, b, _ in w.lad):
            continue
        for d, (dx, dy) in dict(S=(0, 1), W=(-1, 0), E=(1, 0), N=(0, -1)).items():
            see, k = 0, 1
            while k <= 4 and w.t[y + dy * k][x + dx * k] == w.t[y][x] and (x + dx * k, y + dy * k) not in way and not any((c[0], c[1]) == (x + dx * k, y + dy * k) for c in w.con):
                see = see or ((x + dx * k, y + dy * k, h) in walked and 5 - abs(k - 2))
                k += 1
            if see:
                first = next(i for i, s in enumerate(steps) if any((x + dx * j, y + dy * j, h) in s for j in range(1, k)))
                ok.append((see + (d == "S") * 2 + h * 2 + (first > 0), x, y, h, d, first))
    got = []
    for i in range(n):                                     # spread along the way through
        want = (i + 1) * len(steps) / (n + 1)
        for _, x, y, h, d, _ in sorted(ok, key=lambda q: (abs(q[5] - want) // 2, -q[0])):
            if any(abs(x - q[0]) + abs(y - q[1]) < 6 for q in got):
                continue
            r = write(got + [(x, y, h)])
            if r["presses"] == base["presses"] and r["ops"] == base["ops"] and not r["stuck"]:
                got.append((x, y, h, d))
                break
    r = write(got)
    open(dst, "a").write("".join(f"face {i} {'NESW'.index(q[3])}\n" for i, q in enumerate(people + got)))
    print("people", people + got, {k: r[k] for k in ("presses", "walks", "walk", "used", "rides", "states", "stuck")})


if __name__ == "__main__":
    if sys.argv[1] == "freeze":                            # halls.py freeze <in> <out> <most bays>
        sys.exit(freeze(sys.argv[2], sys.argv[3], int(sys.argv[4])))
    main(sys.argv[1], sys.argv[2], int(sys.argv[3]), len(sys.argv) > 4)
