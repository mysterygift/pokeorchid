"""What the farm earns at each stage, and how many markets its upgrades take. Run it again after changing src/data/allotment.h.

Run:   python3 dev_scripts/pinestamp_allotments/simulate.py
The prices are read out of src/data/allotment.h. A sensible player is assumed: the best mix of crops, everything watered, every stall
visited and the work table kept busy. Demand and gluts cancel out, so they're left out.
"""
import os, re

SRC = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../src/data/allotment.h")).read()
num = lambda n: int(re.search(r"#define %s\s+(\d+)" % n, SRC).group(1))                 # noqa: E731
FULL, ENOUGH, STORE, BARN = num("FULL_PRICE_COUNT"), num("ENOUGH_PERCENT") / 100, num("STORE_LIMIT"), num("BARN_LIMIT")
CROPS = {m[0]: dict(hours=int(m[1]), seed=int(m[2]), dry=int(m[3]), wet=int(m[4])) for m in re.findall(r'\[ALLOTMENT_GOOD_(\w+)\]\s+= \{COMPOUND_STRING\("[^"]+"\),\s+(\d+) \* 60,\s+(\d+), (\d+), (\d+)', SRC)}
GOODS = {}
for n, price, who in re.findall(r'\[ALLOTMENT_GOOD_(\w+)\]\s+= \{COMPOUND_STRING\("[^"]+"\),\s+COMPOUND_STRING\("[^"]+"\),\s+(\d+), ([^}]+)\}', SRC):
    GOODS[n] = int(price) * (1.1 if re.search("BAKER|HONEY|KUEH", who) else 1)
TABLE, MILL, KITCHEN, RECIPES = {}, {}, {}, {}
for n, needs, rest in re.findall(r"\{ALLOTMENT_GOOD_(\w+), +\d+, \{(.*?)\}\}, ?(.*?)\},\n", SRC):
    needs = [(a, int(b)) for a, b in re.findall(r"\{ALLOTMENT_GOOD_(\w+), (\d+)", needs)]
    if needs and n != "NONE":                                                           # not Berry jam, or anything for the Bag
        (KITCHEN if "KITCHEN" in rest else MILL if "MILL" in rest else TABLE)[n] = RECIPES[n] = needs
STAKES = [int(re.search(r"\[ALLOTMENT_STAKE_%s\]\s+= (\d+)" % k, SRC).group(1)) for k in ("PARTNER", "CO_OWNER")]
CUTS = sum(int(t) for t in re.findall(r"\[ALLOTMENT_STALL_\w+\]\s+= \{ALLOTMENT_BUYER_\w+, (\d+)", SRC)) * num("CUT_PERCENT") // 100
UPGRADES = [(n, int(p)) for n, p in re.findall(r"\[ALLOTMENT_UPGRADE_(\w+)\]\s+= \{[^\n]*?(\d+), ALLOTMENT_LAND", SRC)]


def sale(good, n, better=1):
    return GOODS[good] * better * (min(n, FULL) + max(n - FULL, 0) * ENOUGH)


def market(plots, rounds, wet=True, table=True, barn=False, only=None, kitchens=False, partners=0):
    """the best takings from plots x rounds harvests, seeds paid for"""
    cap, store, cost = BARN if barn else STORE, {g: 0 for g in GOODS}, 0
    better, recipes = (num("PARTNER_PERCENT") / 100) ** (partners / 4), dict(TABLE, **(MILL if barn else {}), **(KITCHEN if kitchens else {}))
    worth = lambda s: sum(sale(g, n, better) for g, n in s.items())                     # noqa: E731
    for _ in range(plots * rounds):
        best = None
        for c, d in CROPS.items():
            n = d["wet" if wet else "dry"]
            if only and c not in only or store[c] + n > cap:
                continue
            gain = sale(c, store[c] + n) - sale(c, store[c]) - d["seed"]
            if best is None or gain > best[0]:
                best = (gain, c, n)
        if not best or best[0] <= 0:
            break
        store[best[1]] += best[2]; cost += CROPS[best[1]]["seed"]
        if best[1] == "WHEAT" and store["STRAW"] < cap:
            store["STRAW"] += 1
    if table:                                                                           # swap raw goods for made ones while that pays: four jobs of five, once a harvest
        for _ in range(20 * rounds):
            now, best = worth(store), None
            for r, needs in recipes.items():
                if store[r] < cap and all(store[g] >= n for g, n in needs):
                    s = dict(store); s[r] += 1
                    for g, n in needs:
                        s[g] -= n
                    if worth(s) > now and (best is None or worth(s) > worth(best)):
                        best = s
            if not best:
                break
            store = best
    return worth(store) - cost


if __name__ == "__main__":
    assert len(CROPS) == 9 and (len(TABLE), len(MILL), len(KITCHEN)) == (3, 1, 5) and len(STAKES) == 2 and CUTS, (CROPS, RECIPES, STAKES, CUTS)
    print("takings a market, seeds paid for")
    for name, kw in (("12 plots, only the seeds Uncle Seng sells", dict(plots=12, rounds=2, only=("PAK_CHOI", "CARROTS", "WHEAT"))),
                     ("12 plots, never watered, no work table", dict(plots=12, rounds=2, wet=False, table=False)), ("12 plots, no work table", dict(plots=12, rounds=2, table=False)),
                     ("12 plots", dict(plots=12, rounds=2)), ("24 plots", dict(plots=24, rounds=2)), ("36 plots", dict(plots=36, rounds=2)), ("48 plots", dict(plots=48, rounds=2)),
                     ("48 plots and the barn", dict(plots=48, rounds=2, barn=True)), ("48 plots, barn, three harvests", dict(plots=48, rounds=3, barn=True)),
                     ("24 plots, barn, kitchens", dict(plots=24, rounds=2, barn=True, kitchens=True)),
                     ("48 plots, barn, kitchens", dict(plots=48, rounds=2, barn=True, kitchens=True, partners=1)),
                     ("  and a partner in all four stalls", dict(plots=48, rounds=2, barn=True, kitchens=True, partners=4)),
                     ("48 plots, barn, kitchens, three harvests", dict(plots=48, rounds=3, barn=True, kitchens=True, partners=4))):
        print("  %-42s %6d" % (name, market(**kw)))
    left, money, n, plots, barn = list(UPGRADES), 0, 0, 12, False
    print("upgrades, ¥%d in all, if every yen goes into them" % sum(p for _, p in UPGRADES))
    while left and n < 60:
        n += 1; money += market(plots, 2, barn=barn); plots = min(48, 12 * (1 + n // 2))    # a new bed every other market
        while left and money >= left[0][1]:
            u, p = left.pop(0); money -= p; barn |= u == "BARN"; print("  market %2d, %d plots: %s" % (n, plots, u.lower()))
    print("co-owners' cuts: ¥%d a market from all four stalls, for ¥%d. They pay for themselves in %d markets, better prices aside" % (CUTS, sum(STAKES) * 4, -(-sum(STAKES) * 4 // CUTS)))
    wheat = 12
    miller, hand = wheat * 2 // 3, wheat
    print("%d wheat at the bakery: ¥%d as wheat, ¥%d as the miller's flour, ¥%d as the hand mill's, ¥%d as bread from the miller's, ¥%d from the hand mill's"
          % (wheat, sale("WHEAT", wheat), sale("FLOUR", miller), sale("FLOUR", hand), sale("BREAD", miller // 2), sale("BREAD", hand // 2)))
