"""What the farm earns at each stage, and how many markets its upgrades take. Run it again after changing src/data/allotment.h.

Run:   python3 dev_scripts/pinestamp_allotments/simulate.py
The prices are read out of src/data/allotment.h. A sensible player is assumed: the best mix of crops, everything watered, every stall
visited and the work table kept busy. Demand and gluts cancel out, so they're left out.
Phase 7 added rice, the hotel's kitchen and the player's own pitch.
The last part is phase T1: what Grand Table does to a player who signs and one who refuses, market by market, and where his grip goes.
"""
import itertools, os, re

DATA = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../src/data/")
SRC = "".join(open(DATA + f).read() for f in ("allotment.h", "ranch_town.h"))              # phase 11 moved what the town changes to the second
num = lambda n: int(re.search(r"#define %s\s+(\d+)" % n, SRC).group(1))                 # noqa: E731
FULL, ENOUGH, STORE, BARN = num("FULL_PRICE_COUNT"), num("ENOUGH_PERCENT") / 100, num("STORE_LIMIT"), num("BARN_LIMIT")
CROPS = {m[0]: dict(hours=int(m[1]), seed=int(m[2]), dry=int(m[3]), wet=int(m[4])) for m in re.findall(r'\[ALLOTMENT_GOOD_(\w+)\]\s+= \{COMPOUND_STRING\("[^"]+"\),\s+(\d+) \* 60,\s+(\d+), (\d+), (\d+)', SRC)}
GOODS, PRICES = {}, {}
for n, price, who in re.findall(r'\[ALLOTMENT_GOOD_(\w+)\]\s+= \{COMPOUND_STRING\("[^"]+"\),\s+COMPOUND_STRING\("[^"]+"\),\s+(\d+), ([^}]+)\}', SRC):
    PRICES[n] = int(price); GOODS[n] = int(price) * (1.1 if re.search("BAKER|HONEY|KUEH", who) else 1)
TABLE, MILL, KITCHEN, RECIPES = {}, {}, {}, {}
for n, needs, rest in re.findall(r"\{ALLOTMENT_GOOD_(\w+), +\d+, \{([^\n]*?)\}\}(?:, ?([^\n]*?))?\},(?: *//[^\n]*)?\n", SRC):
    needs = [(a, int(b)) for a, b in re.findall(r"\{ALLOTMENT_GOOD_(\w+), (\d+)", needs)]
    if needs and n not in ("NONE", "FEED"):                                                      # not Blukberry jam, or anything for the Bag or the animals
        (KITCHEN if "KITCHEN" in rest else MILL if "MILL" in rest else TABLE)[n] = RECIPES[n] = needs
STAKES = [int(re.search(r"\[ALLOTMENT_STAKE_%s\]\s+= (\d+)" % k, SRC).group(1)) for k in ("PARTNER", "CO_OWNER")]
CUTS = sum(int(t) for t in re.findall(r"\[ALLOTMENT_STALL_\w+\]\s+= \{ALLOTMENT_BUYER_\w+, (\d+)", SRC)) * num("CUT_PERCENT") // 100
UPGRADES = [(n, int(p)) for n, p in re.findall(r"\[ALLOTMENT_UPGRADE_(\w+)\]\s+= \{[^\n]*?(\d+), ALLOTMENT_LAND", SRC)]


ORDERS = {m[0]: int(m[1]) for m in re.findall(r'\[ALLOTMENT_GOOD_(\w+)\]\s+= \{COMPOUND_STRING\("[^"]+"\),\s+COMPOUND_STRING\("[^"]+"\),\s+\d+, [^,}]+, (\d+)', SRC)}
HOTEL = int(re.search(r"\[ALLOTMENT_BUYER_KITCHEN\]\s+= (\d+)", SRC).group(1)) / 100, num("KITCHEN_BUYS")
PITCH = [(int(a) / 100, int(b) / 100) for a, b in re.findall(r"\[ALLOTMENT_PRICE_\w+\]\s+= \{(\d+), (\d+)\}", SRC)]
NOT_FOOD = ("STRAW", "BASKET")
TYCOON_PAYS = int(re.search(r"\[ALLOTMENT_BUYER_TYCOON\]\s+= (\d+)", SRC).group(1)) / 100, num("TYCOON_LOW_PERCENT") / 100
BANDS = [int(re.search(r"\[ALLOTMENT_GRIP_%s\]\s+= (\d+)" % k, SRC).group(1)) for k in ("FEWER", "SHUT", "DIRE")]


def split(good, n, full, pays):
    """how many of n to sell to the stalls at full price, to the tycoon, and to the stalls at what they pay once they've had enough"""
    if not pays or good not in CROPS:
        return min(n, full), 0, max(n - full, 0)
    if PRICES[good] * pays > GOODS[good]:
        his = min(n, num("TYCOON_BUYS")); own = min(n - his, full)
    else:
        own = min(n, full); his = min(n - own, num("TYCOON_BUYS"))
    return own, his, n - own - his


def sale(good, n, better=1, full=FULL, pays=0):
    own, his, late = split(good, n, full, pays)
    return GOODS[good] * better * (own + late * ENOUGH) + PRICES[good] * pays * his


def pitch(store, better, full, shoppers=None):
    """(what a day at the pitch adds over taking everything to the stalls, the three goods, which price), at the best of them all"""
    best, shoppers = (0, (), 0), shoppers or num("SHOPPERS")
    stock = sorted((g for g, n in store.items() if n and GOODS[g]), key=lambda g: -GOODS[g])[:12]
    for goods in itertools.combinations(stock, min(3, len(stock))):
        for at, (percent, chance) in enumerate(PITCH):
            haggled = (1 - chance) * num("HAGGLE_CHANCE") / 100 if at else 0
            gain = 0
            for g in goods:                                                             # the shoppers split evenly, and each wants one, up to half an order
                each = shoppers / len(goods) * (1 + max(ORDERS.get(g, 0) // 2, 1)) / 2
                sold = min(each * (chance + haggled), store[g])
                paid = GOODS[g] * better * (chance * percent + haggled * PITCH[at - 1][0]) / (chance + haggled)
                gain += sold * paid - (sale(g, store[g], better, full) - sale(g, store[g] - sold, better, full))
            best = max(best, (gain, goods, at))
    return best


def hotel(store, better, full):
    """what its six goods add, and what's left"""
    gain, store = 0, dict(store)
    for _ in range(HOTEL[1]):
        worth = {g: PRICES[g] * HOTEL[0] - (sale(g, n, better, full) - sale(g, n - 1, better, full)) for g, n in store.items() if n and g not in NOT_FOOD}
        g = max(worth, key=worth.get, default=None)
        if g is None or worth[g] <= 0:
            break
        gain += worth[g]; store[g] -= 1
    return gain, store


def market(plots, rounds, wet=True, table=True, barn=False, only=None, kitchens=False, partners=0, full=FULL, pays=0, thanks=1, stores=False, strips=0, after=False, herd=None):
    """the best takings from plots x rounds harvests, seeds paid for. `pays` is what the tycoon does, of the full price.
    `strips`: paddies, each cut once a harvest. `after` he's gone, so there's the hotel and the pitch. `herd`: the ranch's wool, milk and eggs (simulate_ranch.py)"""
    cap, store, cost = BARN if barn else STORE, {g: 0 for g in GOODS}, 0
    better, recipes = thanks * (num("PARTNER_PERCENT") / 100) ** (partners / 4), dict(TABLE, **(MILL if barn else {}), **(KITCHEN if kitchens else {}))
    worth = lambda s: sum(sale(g, n, better, full, pays) for g, n in s.items())                     # noqa: E731
    store["RICE"] = min(strips * num("RICE_YIELD") * rounds, cap)
    for g, n in (herd or {}).items():
        store[g] = min(n, cap)
    for _ in range(plots * rounds):
        best = None
        for c, d in CROPS.items():
            n = d["wet" if wet else "dry"]
            if only and c not in only or store[c] + n > cap:
                continue
            gain = sale(c, store[c] + n, better, full, pays) - sale(c, store[c], better, full, pays) - d["seed"]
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
    total = worth(store) - cost
    if after:
        more, rest = hotel(store, better, full)
        total += more + pitch(rest, better, full)[0]
    return (total, store) if stores else total


def route(contract, markets, orders=0, **kw):
    """(takings, his grip on the day, and after it) for each market from the first one he trades at. `contract`: None for no tycoon
    at all. `orders`: filled between one market and the next. What they pay is left out"""
    grip, out, per, cap = 0, [], num("GOODS_PER_GRIP"), num("GRIP_SOLD_OFF_A_DAY")
    for m in range(1, markets + 1):
        grip = came = min(grip + num("GRIP_PER_MARKET"), 100) if contract else 0
        full = num("TIGHT_PRICE_COUNT") if grip >= BANDS[0] else FULL
        pays = TYCOON_PAYS[m > num("SIGNED_MARKETS")] if contract == "signed" else 0
        takings, store = market(full=full, pays=pays, thanks=num("GRATITUDE_PERCENT") / 100 if contract == "refused" else 1, stores=True, **kw)
        parts = [split(g, n, full, pays) for g, n in store.items()]
        fall = sum(a + c for a, _, c in parts) // per
        if contract:
            grip = min(max(grip + sum(b for _, b, _ in parts) // per - min(fall, cap), 0), 100)
            grip = max(grip - orders * num("GRIP_PER_ORDER"), 0)
        out.append((takings, came, grip))
    return out


if __name__ == "__main__":
    assert len(CROPS) == 9 and (len(TABLE), len(MILL), len(KITCHEN)) == (4, 2, 9) and len(STAKES) == 2 and CUTS, (CROPS, RECIPES, STAKES, CUTS)
    print("takings a market, seeds paid for")
    for name, kw in (("12 plots, only the seeds Uncle Seng sells", dict(plots=12, rounds=2, only=("PAK_CHOI", "CARROTS", "WHEAT"))),
                     ("12 plots, never watered, no work table", dict(plots=12, rounds=2, wet=False, table=False)), ("12 plots, no work table", dict(plots=12, rounds=2, table=False)),
                     ("12 plots", dict(plots=12, rounds=2)), ("24 plots", dict(plots=24, rounds=2)), ("36 plots", dict(plots=36, rounds=2)), ("48 plots", dict(plots=48, rounds=2)),
                     ("48 plots and the barn", dict(plots=48, rounds=2, barn=True)), ("48 plots, barn, three harvests", dict(plots=48, rounds=3, barn=True)),
                     ("24 plots, barn, kitchens", dict(plots=24, rounds=2, barn=True, kitchens=True)),
                     ("48 plots, barn, kitchens", dict(plots=48, rounds=2, barn=True, kitchens=True, partners=1)),
                     ("  and a partner in all four stalls", dict(plots=48, rounds=2, barn=True, kitchens=True, partners=4)),
                     ("48 plots, barn, kitchens, three harvests", dict(plots=48, rounds=3, barn=True, kitchens=True, partners=4)),
                     ("  and the terraces, in all three", dict(plots=48, rounds=3, barn=True, kitchens=True, partners=4, strips=8)),
                     ("Afterwards, with the hotel and the pitch:", None),
                     ("  24 plots, barn, kitchens, two strips", dict(plots=24, rounds=2, barn=True, kitchens=True, partners=2, strips=2, after=True)),
                     ("  48 plots and everything, two harvests", dict(plots=48, rounds=2, barn=True, kitchens=True, partners=4, strips=8, after=True)),
                     ("  48 plots and everything, three harvests", dict(plots=48, rounds=3, barn=True, kitchens=True, partners=4, strips=8, after=True))):
        if not kw:
            print("  " + name); continue
        print("  %-42s %6d" % (name, market(**kw)))
    takings, store = market(48, 3, barn=True, kitchens=True, partners=4, strips=8, stores=True)
    better = num("PARTNER_PERCENT") / 100
    more, rest = hotel(store, better, FULL)
    print("of that last one: the hotel adds ¥%d, and the pitch ¥%d on a market day or ¥%d at the festival, with %s at the %s price" % (
        (more, pitch(rest, better, FULL)[0], pitch(rest, better, FULL, num("FESTIVAL_SHOPPERS"))[0]) + (
            ", ".join(g.lower().replace("_", " ") for g in pitch(rest, better, FULL)[1]), ("low", "fair", "high")[pitch(rest, better, FULL)[2]])))
    print("  what's in the store for it: " + ", ".join("%d %s" % (n, g.lower().replace("_", " ")) for g, n in sorted(store.items(), key=lambda x: -x[1]) if n))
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
    print("Grand Table: takings a market, and his grip during it, from the first one he trades at. No favours or new stakes")
    print("  the Co-op day is at market %d at the soonest for a player who refuses, and %d for one who signs" % (num("UNDERCUT_MARKETS") + 2, num("SIGNED_MARKETS") + 2))
    for name, kw in (("12 plots, no work table", dict(plots=12, rounds=2, table=False)), ("24 plots", dict(plots=24, rounds=2, partners=2)),
                     ("48 plots, barn, kitchens", dict(plots=48, rounds=2, barn=True, kitchens=True, partners=2))):
        print("  " + name)
        for who, contract, orders in (("if he'd never come", None, 0), ("refused", "refused", 0), ("refused, and an order a market", "refused", 1),
                                      ("signed", "signed", 0), ("signed, and an order a market", "signed", 1)):
            got = route(contract, 8, orders, **kw)
            band = next((m for m, (_, g, _) in enumerate(got, 1) if g >= BANDS[0]), None)
            print("    %-31s %s   total %6d%s" % (who, " ".join("%5d/%-3s" % (t, g if contract else "-") for t, g, _ in got), sum(t for t, _, _ in got),
                                                  "" if not contract else ", first band at market %d" % band if band else ", never in a band"))
