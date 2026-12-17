"""B1F, coming back: whoever blacks out or flies off finds the lines as they left them, at the lift. Walks every mix of lines from there.
Eight of them would be stuck, all with Pinestamp and Changu both on. So src/power_plant.c trips Changu's breaker on the way in (trip), and
once all five have been on, which is how you lose to Shelly, the scientist has wedged the blast doors open (wedged).
usage: .venv/bin/python dev_scripts/power_plant/basement_reentry.py"""
from collections import deque
import basement_board as BB
names = list(BB.LINES); near = {}
for a, b in BB.WAYS: near.setdefault(a, []).append((b, (a, b))); near.setdefault(b, []).append((a, (a, b)))


def nxt(s, wedged=False):
    r, on = s; spare = BB.TOTAL - sum(BB.LINES[n] for i, n in enumerate(names) if on >> i & 1)
    for b, w in near[r]:
        k = BB.GATES.get(w)
        if k is None or wedged and k[0] == "blast" or (spare < k[1] if k[0] == "arc" else spare >= k[1]): yield b, on
    for n, room in BB.BREAKERS.items():
        if room == r: yield r, on ^ 1 << names.index(n)


def reach(s, wedged=False):
    seen, q = {s}, deque([s])
    while q:
        for o in nxt(q.popleft(), wedged):
            if o not in seen: seen.add(o); q.append(o)
    return seen


def trip(on):
    a, b = 1 << names.index("Pinestamp"), 1 << names.index("Changu and Bura"); return on & ~b if on & a and on & b else on


if __name__ == "__main__":
    through = lambda on, w: any(r == "Generator chamber" for r, _ in reach(("Lobby", on), w))
    print("stuck if nothing is done:", sum(not through(on, False) for on in range(32)), "of 32")
    print("stuck after the trip:", sum(not through(trip(on), False) for on in range(32)), " stuck with the doors wedged:", sum(not through(on, True) for on in range(32)))
    # and no room is a trap with the doors wedged
    print("rooms you can't get out of, wedged:", sum(not any(r == "Generator chamber" for r, _ in reach(s, True)) for on in range(32) for s in reach(("Lobby", on), True)))
