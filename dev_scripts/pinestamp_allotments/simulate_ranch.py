"""What the ranch adds to the farm, market by market, and how long everything takes. Run it again after changing src/data/ranch*.h.

Run:   python3 dev_scripts/pinestamp_allotments/simulate_ranch.py
Like simulate.py, which works out the farm, the numbers are read out of the code and a sensible player's assumed: everybody fed and
brushed, everything collected, and the same work table and kitchens shared between the farm's crops and the ranch's wool, milk and eggs.
It's a ceiling. A normal player needs about twice as long.
"""
import itertools, math, os, re

import simulate as farm

read = lambda f: open(farm.DATA + f).read()                                             # noqa: E731
SRC = "".join(map(read, ("ranch.h", "ranch_hands.h", "ranch_town.h", "ranch_shows.h")))
num = lambda n: int(re.search(r"#define %s\s+(\d+)" % n, SRC).group(1))                 # noqa: E731
row = lambda n: [int(x) for x in re.search(r"%s\[\w+ \+ 1\] = \{([^}]+)\}" % n, SRC).group(1).split(",")]   # noqa: E731
DAYS = 3.5                                                                              # between one market and the next: Wednesdays and Saturdays
PERCENTS, PER_DAY = row("sStarPercents"), {k: int(v) / 100 for k, v in re.findall(r"\[RANCH_WORK_(\w+)\]\s+= \{COMP[^\n]*?\.perDay = (\d+)", SRC)}
# the Bag's, at what any Mart gives: a quarter. One mushroom in BIG_MUSHROOMS is a big one
BAG = dict(HONEY=900 / 4, MUSHROOMS=(500 * 2 * (1 - 1 / num("BIG_MUSHROOMS")) + 5000 * 2 / num("BIG_MUSHROOMS")) / 4)
MAKERS = ("WOOL", "MILK", "EGGS", "HONEY", "MUSHROOMS")
WAGES = [int(x) for x in re.findall(r"\[RANCH_WAGE_\w+\]\s+= \{(\d+), \d\}", SRC)]
LEVELS = [0] + [int(x) for x in re.findall(r"\[\d\] = \{(\d+),\s+COMPOUND", SRC)]
PRIZES = [(int(a), int(b)) for a, b in re.findall(r"\{(\d+), (\d+)\}", re.search(r"sPrizes[^;]+;", SRC).group(0))]
PROJECTS = sum(int(x) for x in re.findall(r"\[RANCH_PROJECT_\w+ - RANCH_PROJECT_FIRST\]\s+= \{COMPOUND_STRING\(\"[^\"]+\"\),\s+(\d+)", SRC))
assert len(LEVELS) == 6 and len(PRIZES) == 4 and len(WAGES) == 3 and PROJECTS and len(PER_DAY) == 5, (LEVELS, PRIZES, WAGES, PROJECTS, PER_DAY)


def herd(makers, stars):
    """(what goes in the farm store, what the Bag's lot sells for) in one market's time, shared evenly between the five kinds"""
    made = {g: makers / len(MAKERS) * PER_DAY[g] * PERCENTS[stars] / 100 * DAYS for g in MAKERS}
    return {g: int(round(made[g])) for g in MAKERS if g not in BAG}, sum(made[g] * BAG[g] for g in BAG)


def full_price(level):
    return num("FULL_PRICE_HARVEST") if level >= 5 else num("FULL_PRICE_BUSY") if level >= 3 else num("FULL_PRICE_COUNT")


def both(makers, stars, level=1, plots=48, rounds=2, own_feed=False, animals=None, **kw):
    """(the farm alone, with the ranch's goods as they are, with everything put through the table and the kitchens) and what feed costs"""
    goods, bag = herd(makers, stars)
    kw = dict(dict(barn=True, kitchens=True, partners=4, strips=8, after=True), **kw)
    alone = farm.market(plots, rounds, full=full_price(level), **kw)
    raw = sum(farm.sale(g, n, 1, full_price(level)) for g, n in goods.items()) + bag
    feed = 0 if own_feed else (animals or makers) * DAYS * num("FEED_PRICE")
    with_ranch = farm.market(plots, rounds, full=full_price(level), herd=goods, **kw) + bag
    return alone, raw, with_ranch, feed


def cargo(store, level):
    """what the cargo hall adds over a glut in town"""
    late = sorted((farm.PRICES[g] * 1.25 - farm.GOODS[g] * farm.ENOUGH for g, n in store.items() for _ in range(max(0, n - full_price(level)))), reverse=True)
    return sum(x for x in late[:num("CARGO_ROOM")] if x > 0)


if __name__ == "__main__":
    upkeep = num("RUNNING_COSTS")
    print("the ranch on its own, sold as it is")
    for name, animals, makers, stars, wages, own in (("2 Wooloo, Deng only", 2, 2, 1, 0, False), ("6, Deng only", 6, 5, 2, 0, False), ("12 at three stars, 2 hands", 12, 10, 3, 2 * WAGES[1], False),
                                                     ("18 at five stars, 3 hands, own feed", 18, 16, 5, 3 * WAGES[1], True)):
        goods, bag = ({"WOOL": int(makers * DAYS * PERCENTS[stars] / 100)}, 0) if makers == 2 else herd(makers, stars)
        raw = sum(farm.sale(g, n) for g, n in goods.items()) + bag
        feed = 0 if own else animals * DAYS * num("FEED_PRICE")
        print("  %-38s sales %6d  feed %5d  wages %5d  upkeep %4d  profit %6d" % (name, raw, feed, wages, upkeep, raw - feed - wages - upkeep))
    print("with the farm, at a market. `table`: wool, milk and eggs go through the work table and the kitchens, which the crops share")
    for name, level, kw in (("24 plots, 6 animals at two stars", 1, dict(makers=5, stars=2, animals=6, plots=24, strips=0, partners=2)),
                            ("48 plots, 12 animals at three stars", 2, dict(makers=10, stars=3, animals=12)),
                            ("48 plots, 18 animals at five stars", 1, dict(makers=16, stars=5, animals=18)),
                            ("  the same, in a busy town", 3, dict(makers=16, stars=5, animals=18)), ("  the same, in Harvest Town", 5, dict(makers=16, stars=5, animals=18)),
                            ("  three harvests, in a quiet town", 1, dict(makers=16, stars=5, animals=18, rounds=3)),
                            ("  three harvests, in Harvest Town", 5, dict(makers=16, stars=5, animals=18, rounds=3))):
        alone, raw, table, feed = both(level=level, **kw)
        print("  %-38s farm %6d   ranch as it is %6d, with the table %6d   together %6d after feed and upkeep" % (name, alone, raw, table - alone, max(alone + raw, table) - feed - upkeep))
    print("a show every other week: ¥%d a market at best, ¥%d for coming third" % (PRIZES[0][0] * DAYS / num("SHOW_DAYS"), PRIZES[2][0] * DAYS / num("SHOW_DAYS")))

    # how long it all takes, from the day the ranch opens. Everything that's earned goes into the next thing on the list, half of it if the player has other things to do
    prices = {n: num(n + "_PRICE") for n in ("PADDOCK", "HATCHERY", "BUNKHOUSE", "PADDOCK2", "MILKING_SHED", "BIG_BARN", "SHOW_RING")}
    print("all seven buildings: ¥%d, or ¥%d with Deng's present. The town's projects: ¥%d" % (sum(prices.values()), sum(prices.values()) - num("PADDOCK2_REWARD"), PROJECTS))
    for effort in (1, 0.5):
        money, points, m, todo, level, when, done = 0, 0, 0, [(k, v - (num("PADDOCK2_REWARD") if k == "PADDOCK2" else 0)) for k, v in prices.items()], 1, {}, []
        todo += [("the town's projects", PROJECTS)]
        while (todo or level < 5) and m < 120:
            m += 1
            built = [d for d in done]
            size = 18 if "BIG_BARN" in built else 12 if "PADDOCK2" in built else 6 if "PADDOCK" in built else 0
            size = min(size, 2 + m)                                                     # they have to be found or bred, one a market at first
            stars = min(2 + m // 8, 5)                                                  # and bred for a while before they're any good
            takings = 0
            if size:
                alone, raw, table, feed = both(max(size - 1, 1), stars, level, plots=min(24 + 3 * m, 48), animals=size, partners=min(m // 6, 4), strips=min(m // 4, 8))
                takings = max(alone + raw, table) - feed - upkeep
            else:
                takings = both(0, 1, level, plots=24, strips=0, partners=0)[0]
            takings *= effort
            points += takings / num("YEN_PER_POINT") + (PRIZES[1][1] / 4 if "SHOW_RING" in built else 0)
            money += takings + (PRIZES[1][0] / 4 if "SHOW_RING" in built else 0)
            while todo and money >= todo[0][1]:
                n, p = todo.pop(0); money -= p; done.append(n); when[n.lower().replace("_", " ")] = m
                points += p / num("YEN_PER_POINT") * num("PROJECT_WORTH") / 100 if n.startswith("the") else 0
            level = max(level, max(i for i in range(1, 6) if points >= LEVELS[i]))
            when.setdefault("town level %d" % level, m)
        print("%s: " % ("everything goes into it" if effort == 1 else "half of it does") + ", ".join("%s at market %d" % x for x in when.items()))
        print("  that's %.0f in-game weeks" % (m / 2))
