# Orchard Avenue — implementation plan

A shopping strip in the Changu Airport terminal that the player runs for Lee Commerce, modelled on Join Avenue
(Black 2 / White 2). The player decides which shops open, listens to what shoppers like and dislike, adjusts the shops
to suit, and takes a share of the money.

Status: **all six phases are in the game** (13 December 2026), from Lee's offer to level 60. Join Avenue's rules are from
[Serebii](https://www.serebii.net/black2white2/joinavenue.shtml).

![In the game: Lee's scene, opening night, the hall with two and eight shops, the entrance](orchard_avenue_ingame.png)

To try it: debug menu, Scripts, **Orchard Avenue: new** (gives Larry's badge and resets the avenue) or **Orchard Avenue:
full** (one of every shop), then go through the terminal door in Changu Airport. **Orchard Avenue: next day** brings
takings, fresh stock and new shoppers without waiting three hours, and **Orchard Avenue: +1 level** does what it says.

## Decided

- It opens after Larry's badge (`FLAG_BADGE07_GET`).
- The scale sits between Join Avenue's and the first draft's: 8 shop ranks, 60 avenue levels.
- The player chooses the shops. Shoppers no longer offer to open them.
- The avenue earns money.
- The sign icons are cut from existing art.

## Is there room?

Yes. The one thing that is full is the airport tileset, so the avenue gets its own.

| Resource | Used | Free | Orchard Avenue needs |
|---|---|---|---|
| ROM | 26.1 MiB of 32 | 5.9 MiB | well under 0.1 MiB |
| EWRAM | 225 KiB of 256 | 30 KiB | under 1 KiB |
| SaveBlock3 | 312 of 1,624 bytes | 1,312 bytes | 104 bytes |
| `gTileset_ChanguAirport` | 512 of 512 tiles | **none** | a separate tileset |
| `gTileset_OrchardAvenue` (new) | 374 of 512 tiles, 230 of 512 metatiles | 138 tiles, 282 metatiles | all done |
| Objects active at once | limit 16 | | 16 at the very worst, about 10 in practice |
| Dynamic sprite vars (`VAR_OBJ_GFX_ID_*`) | 16 per map | 16 | 12 (8 owners, 4 shoppers) |

- **Saves:** new fields go at the end of `struct SaveBlock3`. The save code zeroes each sector before writing it, so
  existing saves load with the avenue as "not opened yet". No migration needed.
- **Objects:** 8 owners + 4 shoppers + Lee + one spare NPC + player + follower = 16. The strip is 35 tiles wide
  and only objects near the screen spawn, so about five owners are live at a time. Don't add more than one extra NPC.

## Place

- **Entrance:** the teal flat-roofed terminal in Changu Airport, at (8, 11) to (16, 15), with its sliding door at
  (12, 15).
- **Before Larry's badge:** a Construction Worker stands on the doorstep. Afterwards he's gone, and the sign and the
  port worker's line about refurbishment change to match.
- **New map:** `ChanguAirport_OrchardAvenue`, 35 wide and 13 tall, `MAP_TYPE_INDOOR`, region map section
  `MAPSEC_CHANGU_AIRPORT`.
- **Layout:** one row of eight stalls along the back wall, so every shop front faces the player. Join Avenue's
  two-sided street would show half the shops from behind.
- **Exterior:** drawn by `dev_scripts/orchard_avenue/terminal.py` and put into the airport tileset by
  `install_terminal.py`, which `dev_scripts/airport_tileset/build.py` runs too. It replaced the Cold Storage warehouse.
  The other mockups: [colourways](orchard_terminal_colours.png), [new designs](orchard_terminal_designs.png) and
  [every combination](orchard_terminal_matrix.png).
- **Sign outside:** shows the avenue's name and greeting, whatever the player has made them.
- **Arrivals board:** stands between the tables on the left and says which flights are in.
- **If the terminal gets its own interior later**, move the warp there. Nothing else depends on it.

## Opening scene

Plays the first time the player walks in, while all eight plots are shuttered.

1. Lee Commerce walks over from the middle of the hall. He uses Scott's sprite
   (`OBJ_EVENT_GFX_SCOTT`), which is on a shared palette.
2. He introduces himself, explains he's looking for a protégé, and offers the player the shopping district.
3. **Yes:** the player picks the first two shops, and Lee pays for the fit-out. The shutters go up with a short fade.
4. **No:** he says the offer stands. The player can wander the empty hall and talk to him again at any time.

Lee's lines, as they are in the game (edit them in `data/maps/ChanguAirport_OrchardAvenue/scripts.pory`):

> Ah! You'll be the one who beat Larry. He's talked of nothing else. Well, he's talked of lunch. But then, you!
>
> Lee Commerce. Shops, mostly. If you've bought it, I've probably sold it.
>
> I built all this from one market stall, and I can't run it for ever. I need a protégé. Someone who listens.
>
> Eight empty units, and planes full of people with nothing to do but spend. How would you like to run it,
> {PLAYER}?

After that, Lee is the manager's desk, standing by the entrance. Talking to him first hands over anything he owes the
player for new levels, then gives: **Collect takings, Shops, What's the word?, Heal my Pokémon** (from level 10) and
**Name and greeting** (from level 10).

## Rules

Join Avenue relies on wireless passers-by and on real days. This game has neither: shoppers must be generated, and the
in-game clock runs a full day every 3 real hours. So the numbers are shorter than the original's.

| | Join Avenue | Orchard Avenue |
|---|---|---|
| Shoppers | players you connect with | generated, a new set on every visit |
| Who picks the shops | whoever turns up and offers | the player |
| Shop slots and types | 8 and 8 | the same |
| Shop rank | 1–10, 10 visits per rank | 1–8, needing 2, 3, 4, 5, 6, 7, then 8 visits |
| Avenue level | 1–100 | 1–60 |
| Daily limits | per item, 24 hours | per item, one in-game day |
| Income | none | daily takings |

In a simulation of the rules, a player who listens reaches level 60 in about 29 in-game days (87 hours of play), and has
all eight shops at rank 8 after about 36 (109 hours). One who never touches the prices takes 33 and 53 days. Every
number here lives in `src/data/orchard_avenue.h`.

### Shoppers

Two shoppers at first, four from level 10. They're replaced:

- **every time the player enters the map**, and
- **when the in-game day changes while the player is inside**, with a flight chime and a quick fade. This is the same
  midnight that resets Berries and daily events, not 24 hours after the last swap.

Saving and loading does not replace them, so a saved game comes back exactly as it was.

About half are **looking for something**. They describe it, and the player sends them to a shop:

| Result | Popularity | Shop |
|---|---|---|
| A shop that suits them | +100 | +1 visit |
| The wrong shop | +20 | nothing |
| No shop suits: "Tell them we haven't got one" | +20 | nothing, but it shows what's missing |

The other half have **been shopping** and say what they thought:

| They say | It means | What the player can do |
|---|---|---|
| They loved a shop | It's in demand and fairly priced: +100 popularity, +1 visit | Leave it alone, or raise prices |
| It's dear but worth it | In demand at high prices: +50 popularity | Enjoy the money, or cut prices for visits |
| What a bargain! | Low prices: +60 popularity, +1 visit | Leave it alone |
| It was nice | Nothing wrong; they mention something in demand | Think about opening that |
| It's too dear | Prices are high and the shop isn't in demand | Lower its prices |
| Nobody goes there | That type is quiet at the moment | Cut prices, or change the shop |
| There's nothing on the shelves | Low rank for the avenue's level | Send more people there |
| Two of the same? | Duplicate shops, neither in demand | Change one |

- **Every comment is true.** It's worked out from the shop's real state, never picked at random. Otherwise listening
  would be pointless.
- **Every other comment is worth +20**, so nobody is a waste of time.
- **Shoppers favour shops that can still go up a rank.** Otherwise the last few shops take for ever.
- **Only the first ten useful chats each in-game day count** towards popularity and visits. New shoppers on every entry
  would otherwise let the player farm points by walking in and out. Further shoppers still talk and still give advice.

### Trends

Every three in-game days, two shop types are in demand and one is quiet. Shoppers' comments reveal it, and so does the
arrivals board: each trend belongs to where that week's flights come from. A planeload from Kalos wants the Salon and
the Café. "What's the word?" at the desk repeats what the player has already heard.

### Running the shops

From "Shops" at Lee's desk:

| Action | Cost | Effect |
|---|---|---|
| Open a shop on an empty plot | ¥5,000 (first two free) | Any of the eight types; duplicates allowed |
| Change a shop's type | ¥10,000, asks twice | Keeps half its rank, rounded up |
| Set prices: low, normal, high | Free, once a day per shop | Changes takings and shoppers' opinions |

Prices are the everyday adjustment, and changing a shop is the big one. Keeping half the rank means following
shoppers' advice isn't punished.

### Money

Each open shop earns this at midnight, and the player collects it from Lee:

**¥500 × (rank + 1) × prices (low 0.8, normal 1, high 1.3) × demand (in demand 1.5, quiet 0.5)**

| Stage | Roughly per in-game day (3 hours) |
|---|---|
| Two new shops | ¥2,000 |
| Five shops at rank 4 | ¥12,500 |
| Eight shops at rank 8 | ¥36,000 |

- **Uncollected takings stop at three days' worth**, so there's a reason to come back.
- **Lee also pays a bonus every ten levels:** ¥20,000 at level 10, rising by ¥20,000 each time to ¥120,000 at level 60.
- **Money stops at ¥999,999.** If the purse can't hold the takings, Lee keeps the rest for next time.
- **No profit from reselling.** Items sell for a quarter of their price, so shop prices never drop below half, even when
  discounts and the Slateport news sale overlap. Mystery boxes must be worth less on average than they cost.

### Avenue levels

Going from level L to L+1 costs 200 + 10 × (L − 1) points: 28,910 in total.

| Level | Unlocks |
|---|---|
| 1 | Two plots |
| 3, 5, 8, 12, 16, 20 | One more plot each |
| 10 | Four shoppers at a time; Lee heals your party; rename the avenue and pick its greeting |
| 15 | Gym Leaders visit: one new crowd in four has one, until the player has met one that day. Worth +500 |
| 25 | Nursery becomes available (also needs `FLAG_SYS_GAME_CLEAR`) |
| 30 | 10% off everything for the player |
| 60 | Comet Shard, and Lee hands over the avenue for good |
| Every fifth level | Rare Candy |

When all eight shops reach rank 8, everything is half price for seven in-game days. Changing a shop and maxing the new
one triggers it again, as in the original.

### Shops

Each line of stock or service can be bought once per in-game day, in any amount up to its limit, and then shows SOLD OUT.
The full lists by rank are in `src/data/orchard_avenue.h`.

| Shop | Sells | Grows with rank |
|---|---|---|
| Raffle | One free draw a day | Odds of the top three prizes go from 12% to 40%. The first prize is a Master Ball **once per save**, then Rare Candies |
| Salon | Friendship (+10 to +80) and lowering one EV | 10 to 252 EVs a time; clearing them all at rank 8 |
| Dojo | Training for one stat; Exp. Candies | 8 to 52 EVs at ¥100 each; XS to XL candies |
| Market | Healing, Repels, X items | Potions to Max Elixirs, 3% cheaper than the Mart per rank |
| Florist | Berries | Oran to the EV-lowering Berries, the last at rank 8. No mulch: that's sold outside, by the airport's groundskeeper |
| Antiques | Mystery boxes | Four boxes, ¥1,000 to ¥25,000: evolution stones, fossils, relics, nuggets |
| Café | Meals: HP, +4 of one EV and friendship; kopi, kaya toast, bao, Moomoo Milk to go | Six meals, then nasi padang for everything at once |
| Nursery | Warmth for an Egg in the party | 4 to 30 Egg cycles off |

- **Nothing is charged for a service that would do nothing**, and Eggs are turned away everywhere but the Nursery.
- **Reloading doesn't change luck.** The day's raffle prize and boxes are settled for the whole day.
- **One raffle draw a day**, however many Raffles are open.
- **Exp. Candies, not levels:** learning moves and evolving are already handled when the player uses a candy.
  Raising levels from a script would mean redoing both.
- **Master Ball cap:** with 3-hour days, a daily free draw is far more generous than in the original.

## Art

`gTileset_OrchardAvenue` is built by `dev_scripts/orchard_avenue/build.py` from the installed hawker centre tileset. Run it
again after that tileset changes. `--paint-layout` also rewrites the map's blocks, including any Porymap edits.

| Piece | Source |
|---|---|
| Stalls, pillars, floor, railing, stools | Hawker centre, unchanged |
| Café and Florist signs | The kopi and berry signs, unchanged |
| Other six signs | **Done:** `dev_scripts/orchard_avenue/signs.png`, cut by `signs.py` |
| Six shops' counter goods | Each sign's icon, with bottles, tins, a tub, a chest or a nest beside it |
| Shuttered plot | The Cold Storage's roller door, recoloured, closed onto the steel counter |
| Arrivals board | The station's departure board, made longer and stood on two posts, in the hall's palette |
| Lee, owners, shoppers | Existing overworld sprites |

The six icons are sampled down from existing ones, with no redrawing. Each sign now has its own colour:

| Shop | Icon from | Sign |
|---|---|---|
| Raffle | S.S. Ticket | orange |
| Salon | Ribbon Sweet | purple (new, replaces the second green) |
| Dojo | Punching Glove | red |
| Market | Poké Ball (the one thrown in battle) | blue |
| Antiques | Relic Vase | yellow |
| Nursery | Egg | green |

The Dojo uses the glove because the Black Belt turns into a squiggle at 14×10 pixels.

**Perspective.** The counters and shutter follow the hawker centre's 3/4 view pass (`art_depth.py`), and `build.py` checks
the first two:

- Goods stand on the counter's top face and never reach its front edge.
- Everything on a counter casts a shadow to the lower right.
- Solids show their whole top face, with the side below it.
- Outlines are lighter along the top and left, and never solid black.

![Before and after the perspective pass](orchard_avenue_stalls.png)

- **Palettes are the real limit.** The stalls use all seven secondary palettes (6–12) and the airport interior uses
  the same slots, so airport pieces must be recoloured. They can't be copied across as they are.
- **Four stalls' food art goes**, which frees the colours the new icons use.
- **Shoppers' sprites** come from the four shared NPC palettes (Tourists, Beauty, Sailor, Hiker, Maniac and so on: over
  40 people). Keep those with their own palette to one at a time: a screen only has 16 sprite palettes.
- **Only use sprites that Emerald builds include.** Missing ones have crashed the Railway Tunnels and the Timah City
  platform before. A test should walk the shopper pool and check that every sprite exists.

## Code

| File | Contents |
|---|---|
| `src/orchard_avenue.c`, `include/orchard_avenue.h` | State, shoppers, opinions, trends, takings, ranks, shop effects |
| `include/constants/orchard_avenue.h` | Shop types, comments, limits (shared with scripts) |
| `src/data/orchard_avenue.h` | Every tunable table: stock, prices, levels, trends, shoppers, loot |
| `data/maps/ChanguAirport_OrchardAvenue/scripts.pory` | Lee's scene, dialogue and menus |
| `test/orchard_avenue.c` | Unit tests, in the style of `test/orchid_facilities.c` |

```c
struct OrchardShop             // 8 bytes
{
    u8 type;                   // ORCHARD_SHOP_NONE = shuttered
    u8 rank;                   // 1-8
    u8 visits;                 // towards the next rank
    u8 owner;                  // index into the people pool: sprite and name
    u16 soldOut;               // bit per stock line, cleared daily
    u8 prices;                 // low, normal, high
    u8 pricesSet;              // already changed today
};

struct OrchardAvenue           // 104 bytes, at the end of SaveBlock3
{
    u8 level;                  // 0 = Lee's offer not accepted yet
    u8 flags;                  // raffle drawn today, Master Ball won...
    u16 points;                // towards the next level
    u32 crowdSeed;             // who is here, what they want; new on every entry and every day
    u32 takings;               // waiting to be collected
    u8 spokenTo;               // bit per shopper
    u8 chatsToday;             // useful chats, up to 10
    u8 saleDays;               // half-price days left
    u8 trendDays;              // days until the trend changes
    u8 name[15];               // 14 characters fits "Orchard Avenue"
    u8 greeting;
    u8 trend;                  // index into the trend table
    u8 heard;                  // what "What's the word?" may repeat
    u8 rewarded;               // last level Lee has paid out for
    u8 unused[5];
    struct OrchardShop shops[8];
};
```

Changes to existing code, all in:

- **`src/shop.c`:** `SeviiShopPrice` can only multiply prices by whole numbers, so add a percentage there, with the
  half-price floor. `OrchidShop_GetPriceString` already prints SOLD OUT; extend its test to the avenue's sold-out
  lines, limit those to one purchase, and set the bit when one is bought.
- **`src/clock.c`:** one call in `DoDailyEvents` to add takings, clear the daily limits, count down the trend and the
  sale, and ask for new shoppers. It receives `daysSince`, so skipped days count properly.
- **`src/naming_screen.c`:** one new template, 14 characters. The existing code entry screen stops at 11.
- **`data/specials.inc`, `src/debug.c`:** the script hooks, and a debug entry (open the avenue, add points, new
  shoppers, next day, set a shop's type and rank).

Map setup: `ON_TRANSITION` rolls new shoppers, sets the sprite vars and uses temporary flags to hide empty slots. It
runs on entry but not when a save is loaded, which is the behaviour wanted. `ON_LOAD` draws each stall's 3×4 block
from a table indexed by shop type. `ON_FRAME` starts Lee's scene while `level` is 0. No permanent flags or vars are
needed.

## Phases

Each phase ends with something playable.

| # | Phase | Size | Done when |
|---|---|---|---|
| 1 ✓ | **The place and Lee:** tileset, signs, map, warp, shutters, opening scene, picking two shops | M | You can enter after Larry's badge, accept the offer, and see the two shops you picked |
| 2 ✓ | **Shoppers:** new set per visit and per day, requests, opinions, trends, points, ranks, levels | L | Comments always match the shops' real state, and adjusting a shop changes them |
| 3 ✓ | **Managing and money:** opening, changing, pricing, takings, Lee's bonuses | M | Takings arrive each in-game day and match the formula |
| 4 ✓ | **Simple shops:** Market, Florist, Raffle; discounts, sold-out lines, daily reset | M | Stock grows with rank and comes back the next in-game day |
| 5 ✓ | **Pokémon shops:** Salon, Dojo, Café, Antiques, Nursery | M | Every effect works on a real party, Eggs and full EVs included |
| 6 ✓ | **Extras and polish:** naming, known faces, half-price week, counter displays, balance pass | M | It plays from Lee's offer to level 60 without the debug menu |

Phase 1 was checked with eight unit tests and a play-through in mGBA: the worker before the badge, refusing and
accepting, choosing the same shop twice, two and eight shops, leaving and coming back, and loading a save made inside.

Phases 2 to 6 were checked with 25 unit tests (`make check TESTS="Orchard Avenue"`) covering points, ranks, opinions,
trends, takings, the resale rule, services, the raffle, daily resets and rewards, and a play-through in mGBA: Lee's menus,
shoppers, opening and changing shops, a visit to every shop, midnight while inside, the sale week and the level 60
rewards.

## Left out for now

- **Link visitors.** Generated shoppers cover it. Record mixing could carry avenues between players later.
- **The parade.** Too many objects for the 16 limit.
- **Ceiling colours, record-keeping desks, box sorting.** Little value for the work, and the PC already sorts boxes.
- **Shoppers walking all the way to the shop.** They thank you and stay put. Add the walk if it feels
  flat.
