# Pinestamp Allotments and Ranch — implementation plan

A smallholding west of Pinestamp Town. The player grows crops and berries, sells them at the town's market, gets to know
the locals, buys into their stalls, improves the farm and furnishes a cottage. Once the farm is earning, it grows into a
ranch, with real Pokémon to raise and breed, hired hands, books to balance and a town that grows with it.

Status: **Part 1 is built** (16 December 2026). Phases 1 to 7, 5b, T1 to T3 and mulch are all on `dev`. **Phase 8, the first of the ranch, is built** and on `dev`. **Phase 9, breeding, is built** and on `dev` (17 December 2026); 10 to 13 are still plans. Names, prices and times are first drafts to tune.
The tilesets are installed, and the town has been rebuilt as layout B, the village green. Mockups of every state are in
`dev_scripts/pinestamp_allotments/mockups/`, drawn by `mock_screens.py` from the installed tiles.

**Part 1** is the allotments, phases 1 to 7. **Part 2** is the ranch, phases 8 to 12.

## The short version

- **It fits, ranch included.** The two parts need about 610 bytes of the 1,208 free in SaveBlock3, and the herd goes in
  spare room in the PC storage sectors. ROM and RAM are nowhere near full.
- **Four systems already exist** and should be reused: berry trees, Orchard Avenue's daily economy, the in-game clock, and
  secret bases for the cottage.
- **Three things shape the design:** there are only 2 spare item IDs, the clock only moves while the game is being
  played, and only 16 characters can be active at once.
- **Build it in seventeen phases** (1 to 13, T1 to T3 for the tycoon, and 5b for the terraces). After phase 2 it is already a complete small game: grow, sleep, sell. The ranch starts at
  phase 8.

## Decided

1. **Markets are on Wednesday and Saturday**, 6 am to 8 pm. An in-game week is 21 hours of play, so a Saturday-only
   market would come round about twice in a 50-hour playthrough.
2. **The cottage bed skips to morning**, once the player has been awake for 4 in-game hours (30 minutes of play). Markets can
   then be as little as 1 hour 45 of play apart, instead of 10.5.
3. **The allotments open on first reaching Pinestamp**, at about Lv 20. Orchard Avenue takes over as the big earner after
   badge 7.
4. **Crops live in the farm's own store**, not the Bag. See "Produce isn't in the Bag".
5. **Uncle Seng's cousin Deng runs the ranch** with the player (the owner, 16 December 2026; the plan had Uncle Seng). Deng helps out, gives tips,
   teaches the ranch's lessons and reports on the herd by phone. Uncle Seng stays on the farm, with his reports on the crops.
6. **Quests teach the ranch**, one job at a time.
7. **Crafting starts on day one**, at a work table in the cottage. See "Making things".
8. **Most of the farm starts overgrown.** Rarer Pokémon, and finally the whole town, clear it. See "Clearing the land".
9. **Rice grows on terraces on a second map**, unlocked last. See "The rice terraces". The owner picked the art on 16 December 2026.
10. **HM01 Cut is the reward for the last farm tutorial quest.** Until quests exist, the debug menu gives it.
11. **The berry patch is two rows of five**, on General's berry soil.
12. **The scarecrow is the owner's own art**, swapped into the tileset. Don't repack the old one over it.
13. **The farm and ranch layouts are approved** (16 December 2026), as drawn by `farm()` and `ranch()` in
    `dev_scripts/pinestamp_allotments/world.py`. Build the maps from those.
14. **Mulch isn't sold in Pinestamp or at Orchard Avenue**, but by the groundskeeper at Changu Airport. See "Mulch".
15. **Phases from 5 on are built in their own sessions**, one at a time in the same folder, checked against this plan before the next one starts.

16. **The conflict is a tycoon from Juran City**, who undercuts the market and courts the player, then is chased out of his casino's back rooms. It's
    built as T1 and T2, after phase 6, which the owner moved up to follow phase 5 (16 December 2026). The story and numbers are in `pinestamp_tycoon.md`.

## Is there room?

Measured on the current build.

| Resource | Free | Allotments need (the ranch is in Part 2) |
|---|---|---|
| ROM | 5.5 MiB | under 0.2 MiB |
| EWRAM | 30 KiB | under 1 KiB |
| SaveBlock3 | 1,208 of 1,624 bytes | about 410 bytes, terraces included |
| SaveBlock1 / SaveBlock2 | 280 / 60 bytes | **none: leave these alone** |
| Item IDs | **2** | 2 at most |
| Berry tree slots | 32 of 128 | 10 |
| Active characters | 16 at once | about 14 at the worst, on market day |
| Farm tileset | 80 of 495 tiles | none: everything in Part 1 is installed |
| Town tileset | 64 of 495 tiles | none: every market stall and the surplus mat are installed |

- **Old saves keep working.** New fields go at the end of `struct SaveBlock3`, after `orchard`, where old saves read zeros.
- **Why only 2 item IDs:** `itemFlags` sits early in SaveBlock3 and holds one bit per item. It has room for 880 items and
  there are 878. A third new item would grow it and shift everything after it, breaking existing saves. Both are used (Farm Loaf and Farm Jam), so the Eggant Berry took
  the id of an unused TM, 681.
- **Quests can use the 27 placeholder slots** already in `src/data/quests.h`. Going past `QUEST_30` would move later
  quest data in SaveBlock2.

# Part 1: the allotments

## Place

**`PinestampAllotments`**, 48 × 42, joined to the town's west edge. The town's lower sand road (rows 26–27) is
extended west through the tree line, which `town_layouts.py` already does with `farm=True`. The farm's road is on rows 15–16,
so the connection's offset is 11. It keeps `MAPSEC_PINESTAMP_TOWN`, so the region map doesn't change.

```
                              path north to the terraces (5)
 [ BARN ]            trees  |  |   berry patch, 2 x 5      trees
  stepped  [shed]           |  |   pond                  [cottage]
  yard (2)    fence, bank   |  |   bank        notice board   |
 ======================= sand road ============================ -> Pinestamp
 +- bed 3 (3) -+ | | +- bed 2 (1) -+   +- bed 1, open -+
 +-------------+ | | +-------------+   +---------------+
 ============ lower lane =======================
     +- bed 4 (4) -+ | [greenhouse] (4)  +- neighbour's plot -+
```

The number is the piece of land each part belongs to, under "Clearing the land".

- **Depth comes from the layout.** Buildings stand at different distances round stepped yards, with trees close behind their
  roofs, a low bank and rail fence in front, and trees between the beds nearer the camera. The ranch is laid out the same way.
- **Four beds of 12 plots, 48 in all.** Each is two rows of six with a walkable furrow between, so every plot can be
  reached, and tall crops only ever overlap bare soil.
- **Buildings appear as they're bought.** Until then the spot is grass, or a "For sale" marker.
- **Other maps:** `PinestampTown_Cottage`, and `PinestampTown_Bakery` (shop and kitchen). Other kitchens are menus at the
  stall, not rooms.

### The seam between town and farm

Connected maps are drawn with the tileset of the map the player is standing in. The farm and the town have different
secondary tilesets, so anything visible across the seam could turn into garbage.

- **Keep 8 columns either side of the seam** to General's tiles, or to blocks that sit in the same slots in both tilesets.
- **Checked on 16 December:** nothing in the new town's first 8 columns looks different in the farm tileset. The log houses have
  the same slots in both.
- **On the farm's side** that rules out beds and fences in the last 8 columns, so the cottage and trees go there. `world.py` checks
  this every time it draws the farm.

## Clearing the land

Only the east side is open at first. Walk up to the edge of a piece and press A.

| # | Covered by | Needs | Opens |
|---|---|---|---|
| 1 | Light brush | Any Pokémon that knows **Cut** | Bed 2 |
| 2 | Tall, thick brush and small trees | A **Scyther** (a Scizor will do) | The upper yard: tool shed, compost bay, barn |
| 3 | Brush and rocks | A **Scizor** | Bed 3, and the road west to the ranch |
| 4 | Big old trees | A **Scizor at level 50** or higher | Bed 4 and the greenhouse plot |
| 5 | A rockfall on the north path | **Four hearts with all eight people**, both suppliers included, and piece 1 cleared | The rice terraces |

- **The farm tutorial comes first and needs only bed 1.** Five quests: sow, water, harvest, make something at the work table, sell it on
  market day. The last one gives **HM01 Cut**. With the ranch's eight, that uses 13 of the 27 spare quest slots.
- **Clearing doesn't need a Gym Badge.** The script checks for the move only, though using Cut elsewhere still needs the first badge.
- **Scyther is easy to find:** it's wild on Route 308, beside the town, at Lv 21–26.
- **Scizor needs help.** Scyther evolves by using a Metal Coat, and none can be found in Tosa. Uncle Seng finds one in the old tool shed once
  piece 2 is clear.
- **Being told what's missing:** each edge has its own line, and Uncle Seng gives a hint. A Scizor that's too low shows its level against 50. The
  notice on the north path lists everyone's hearts.
- **The right Pokémon is asked by name**, steps out of the party and does the work. The screen fades for a moment while the land changes.
- **It's all map blocks**, put together on load from 5 saved bits. Every block is already in General, so it costs no tiles and no characters.
- **Clearing replaces paying for beds 2 to 4**, which takes ¥21,000 off the total cost of the farm.

## The rice terraces

**`PinestampTerraces`**, 50 × 36, on the hillside north of the farm. Its path meets the farm's at columns 24–25, so the offset is 0. Built in phase 5b: "What phase 5b settled" has the details.

- **Four terraces, rebuilt from the bottom up** (¥4,000 each, the first one free). Until then they're overgrown steps.
- **Each terrace is two strips**, one either side of the stair: 8 in all. The player wades along the middle, with rice on both sides.
- **A strip is planted and cut in one go.** Rice takes 16 in-game hours (2 hours of play), gives 16 and never needs watering.
- **Rice (¥40)** is mostly for cooking. The hand mill turns it into rice flour.

| Recipe | Needs | Place | Sells for | Taught by |
|---|---|---|---|---|
| Rice flour | Rice | Mill | ¥70 | Known |
| Rice dumplings | 2 rice, pak choi | Kitchen | ¥200 | Greengrocer |
| Pumpkin kueh | Pumpkin, rice flour | Kitchen | ¥560 | Kueh seller |
| Nasi lemak | 2 rice, egg, Sambal Eggant | Kitchen | ¥900 | Uncle Seng, once the ranch has eggs |

- **Rice is worth more than ¥40 to Carmine.** She's a traveller from Kitakami who turns up after the first rice is cut, then sells mochi above the Mart on market days. Four rice make one mochi, which trains
  a Pokémon's stats, and she makes 3 a market for each terrace rebuilt. She isn't a ninth neighbour: no hearts, gifts or orders. See `kitakami_mochi.md`.
- **Save space:** 20 bytes at the end of the farm's part of the save. The store already has room for 48 goods.
- **It has its own tileset,** `gTileset_PinestampTerraces`: 201 of 496 tiles and 124 of 512 blocks.
- **The seam is clean:** what shows across it, in both directions, is General's grass, trees and path, and the tool shed's roof.

## Growing

Crops are drawn as map blocks, not characters. The berry system makes every tree a character, and 48 of those can't exist
in a game limited to 16.

1. Face an empty plot and press A, then choose seeds.
2. The crop goes through three stages: seedling, young, ripe.
3. Water it once per stage. Wet soil is dark, and dries when the crop moves on.
4. Harvest when ripe. Crops never die or rot, as with this game's berries.

Watering every stage doubles the harvest or better. Nothing punishes the player for being away.

| Crop | In-game | Real play | Seed | Harvest dry / watered | Full price each |
|---|---|---|---|---|---|
| Pak choi | 2 h | 15 min | ¥15 | 2 / 4 | ¥30 |
| Carrots | 3 h | 23 min | ¥20 | 2 / 4 | ¥40 |
| Strawberries | 4 h | 30 min | ¥40 | 2 / 4 | ¥65 |
| Tomatoes | 5 h | 38 min | ¥40 | 2 / 4 | ¥70 |
| Cabbages | 6 h | 45 min | ¥40 | 1 / 3 | ¥110 |
| **Wheat** | 6 h | 45 min | ¥20 | 3 / 6 | ¥35 (made to be milled) |
| Eggant Berries | 8 h | 60 min | ¥60 | 2 / 4 | ¥110 |
| Sweetcorn | 8 h | 60 min | ¥60 | 2 / 4 | ¥110 |
| Pumpkins | 12 h | 90 min | ¥90 | 1 / 3 | ¥240 |

For comparison, the quickest berries take 12 in-game hours (90 minutes of play) and the slowest 72 (9 hours).

**Berries** use the existing system unchanged: ten real berry trees in two rows of five, on tree IDs 96 to 105.
The soil is General's own: `0x14B`–`0x14D` for each row and `0x113`–`0x115` for the rim below, which is also where the player walks. They grow at
normal speed, go in the Berries pocket and can be sold at the market.

**Watering can:** the Wailmer Pail. Nothing in the game gives one out at the moment, so Uncle Seng should. That also makes
every other berry tree waterable.

### Mulch

One bag covers a row of six patches: every one that has none yet and isn't ripe, bare soil included. It stays on for whatever is sown next and is used
up when that's picked. Use it from the Bag facing a patch, or talk to a damp patch. It's **only sold by the
groundskeeper at Changu Airport**, just south of Changu City, once the player has a farm. A woman looking after the flowers below House 1 in Pinestamp
turns up once the farm has started, and passes on the rumour.

| Mulch | Price | Sold from | What it does |
|---|---|---|---|
| Growth | ¥200 | The start | A third off the growing time. Stacks with compost |
| Damp | ¥200 | The start | One watering lasts until the crop is ripe |
| Stable | ¥200 | The start | Nothing nibbles, and every patch gives a seed back |
| Rich | ¥300 | Badge 4 | One more from every patch |
| Surprise | ¥300 | Badge 4 | Half the patches also turn up two of another crop, or two of its seeds |
| Gooey | ¥400 | Badge 6 | The crop comes up a second time by itself, from the young stage |
| Boost | ¥400 | Badge 6 | One more for every watering, so up to two |
| Amaze | ¥800 | Badge 8 | Rich, Boost and Surprise together |

The numbers are in `sMulches` in `src/data/allotment.h`. All eight used to cost ¥200. Mulched soil looks the same as bare soil; talking to the patch says
what's on it. Berry trees still can't be mulched (`OW_BERRY_MULCH_USAGE` is off). How this changes the farm's income hasn't been simulated.

### Produce isn't in the Bag

Crops, flour, bread and jam live in the farm's own store as simple counts. The market, kitchens and locals all draw from it.

- There were only 2 spare item IDs (both used in phase 5), and about 25 kinds of produce.
- The Bag's Items pocket has 30 slots, so a good harvest would fill it.
- A count costs 1 byte each.

Goods that matter elsewhere come out as real items: berries, **Honey** and **Kaya Toast** already exist. The 2 spare IDs go
to a loaf of bread and a jar of jam that work in battle or on friendship.

## Market days

Wednesday and Saturday, 6 am to 8 pm. The town's stalls are set up on load, and show the "packed up" art on other days.

**The market's set-up is already built** in `data/maps/PinestampTown/scripts.pory` (16 December, uncommitted, by the tileset session).
`CheckMarket` sets `FLAG_TEMP_PINESTAMP_MARKET_OPEN` on arrival, and `SetUpMarket` swaps in the stalls. Eight sellers and three shoppers have a line
each. **Phase 2 made five of the sellers trade with the player and placed the surplus mat**, as below.

| Stall | Buys from the player | Sells | Still to come |
|---|---|---|---|
| Greengrocer (harvest vegetables) | Raw crops but wheat, veg boxes, Sambal Eggant, rice, rice dumplings | All nine seeds | |
| Bakery | Wheat, pumpkins, flour, bread, pumpkin tarts | Kaya Toast, Farmhouse Loaf | |
| Honey and jam | Strawberries, pickles, both jams | Honey, Pinestamp Jam | |
| Florist | Straw, straw baskets | — | |
| Kueh cart | Sweetcorn, pumpkins, flour, pumpkin tarts, corn kueh, rice, rice flour, rice dumplings, pumpkin kueh | — | |
| **Your pitch** (where the tycoon's stall stood) | — | — | Anything, from the best of the stalls' prices up (phase 7) |

The bakery, honey stall and kueh cart pay 10% more than the greengrocer.

- **Prices move.** Each market has one good in demand (+50%) and one glut (−40%). The notice board says which the day
  before, so planning pays off.
- **Full price for the first 15 of each good, then 60%.** This rewards a mixed farm over 48 pumpkins.
- **Your pitch** pays a little more, for a little more work: pick up to three goods and a price, and shoppers come to you.
  This reuses Orchard Avenue's shopper code.
- **Between markets**, the seed merchant buys anything at half price, so a full store never blocks planting.

### Buying and selling use the Mart's screen

The owner asked for this on 17 December 2026: in the pop-up lists, a second press of A bought whatever the cursor was on.
They picked **look B**, the Mart's screen dressed as a farm stall, with a green awning, produce on the shelf and a green-trimmed counter.
The carver and the florist have pots and small furniture on the shelf instead (our own addition, not a pick of the owner's).
The mockups are `stall_1` to `stall_4` in `dev_scripts/pinestamp_allotments/mockups/`.

- **Four presses to spend anything:** the item, how many, UP to YES, and A. YES/NO starts on **NO**, so tapping A never buys or sells.
  Afterwards the cursor is on the same item, or on the next one down if that was the last of it.
- **The tag always shows what will be paid**, with every price rule in it. The card says what's wanted, what there's a glut of, how many more go at full price,
  and how many more the kitchen or Grand Table will take.
- **Seeds come in packets of 6**, feed by the day, and furniture one piece at a time. The list says FULL once there's no room for more.
- **"Everything"** is on the list when there's more than one kind to sell, with its total. The hotel's kitchen doesn't offer it, as it only takes six things.
- **The screen closes by itself** when there's nothing left to sell.
- **The person at the counter is whoever the player talked to.**
- The kitchens, the work table and the farm store keep their own screens. Real items (Honey, loaves, jam) are sold as in any Mart.
- **Big purchases stay in conversation**, but each one names its price and starts on NO: stakes, upgrades, terraces, the paddock, the loan, the hatchery,
  the second Metal Coat and Goldeen scooping. Handing over goods for an order, a favour, a swap or a haggler starts on NO too. (Assumed, as those use goods up.) Phase 10's own questions, for hiring, the
  bunkhouse and the second paddock, start on No already, and paying into the account starts at ¥0.
  So do phases 11 and 12's: contracts, the town's projects, the milking shed, the big barn and the show ring. The day care's bill does now too.
  Entering the Pinestamp Show is free, but there's only one entry in two weeks, so it starts on No as well (assumption).
- **Changu Airport's cargo hall** buys on the same screen. It says how many more crates there's room for, and has no "Everything", like the kitchen.

In the code, `OpenGoodsShop` in `src/shop.c` takes a `struct ShopGoods` (`include/shop.h`): what's on the list, names, prices, the most that can be traded, icons, words, and
what a trade does. `src/farm_shop.c` has the four for Pinestamp, and the rules stay in `src/allotment.c` and `src/ranch.c`. In a script, `MSGBOX_NO_FIRST` is
`MSGBOX_YESNO` starting on NO; use it for anything that costs money. The art is made by `export_stall_mart.py`.

Carmine's rice for mochi isn't on this screen yet. It would need a `ShopGoods` of its own with her daily limit as `getMost`, and one new hook for the currency,
since the price tag, the coin and the money left are all in money.

## Making and investing

**The flour chain**, which teaches everything else:

1. Grow wheat.
2. The miller grinds it and keeps a third. With the barn's own hand mill, the player keeps it all.
3. Sell the flour to the bakery, or buy into the bakery and bake it.

Each business can be bought into twice:

| Stake | Cost | Gives |
|---|---|---|
| Partner | ¥2,000 | **Use of the kitchen**, and 10% better prices there |
| Co-owner | ¥8,000 | A cut of the stall's takings every market, and its best recipe |

| Business | Recipes | Uses |
|---|---|---|
| Bakery | Bread, Kaya Toast, pumpkin tart | Flour, pumpkins |
| Honey and jam | Strawberry jam, Blukberry jam, Honey | Strawberries, berries |
| Kueh cart | Corn kueh, pumpkin kueh | Sweetcorn, pumpkins, flour |
| Greengrocer | Sambal Eggant | Eggant Berries, tomatoes |

The stalls' kitchens are one of three places to make things.

## Making things

A simple crafting system, open from the first day. Goods come out of the farm store and go back into it.

| Place | Opens | Makes |
|---|---|---|
| **Work table** | Free, in the cottage | Boxed, pickled and woven goods |
| **Hand mill** | With the barn | Flour, with no miller's share |
| **Kitchen** | Buying into a stall, or the cottage kitchen | Anything cooked |

1. Choose a recipe. The table shows what it needs, what's in the store and how many can be made.
2. Choose how many, up to 5. That is one job, and up to four jobs run at once.
3. Come back when it's ready. Jobs run on the farm's clock, so they carry on while the player is away.

| Recipe | Needs | Place | Time each | Sells for | How it's learnt |
|---|---|---|---|---|---|
| Veg box | 2 carrots, cabbage, tomato | Table | 1 h | ¥470 | Known |
| Pickles | 2 carrots, cabbage | Table | 30 min | ¥340 | Known |
| Straw basket | 4 straw | Table | 1 h | ¥150 | Known |
| Flour | Wheat | Mill | 15 min | ¥60 | Known |
| Bread | 2 flour | Kitchen | 30 min | ¥215 | Baker, or by mixing |
| Pumpkin tart | Pumpkin, flour | Kitchen | 1 h | ¥540 | Baker, or by mixing |
| Strawberry jam | 3 strawberries | Kitchen | 1 h | ¥350 | Beekeeper, or by mixing |
| Corn kueh | 2 sweetcorn, flour | Kitchen | 1 h | ¥500 | Kueh seller, or by mixing |
| Sambal Eggant | 2 Eggant Berries, tomato | Kitchen | 1 h | ¥520 | Greengrocer, or by mixing |
| Blukberry jam | 5 Berries of one kind | Kitchen | 1 h | ¥180 | Beekeeper |
| Kaya Toast | Bread | Kitchen | 20 min | Goes in the Bag | Baker |

- **Mixing:** put two or three different goods on the table and try them. A match teaches the recipe for good, wherever it's
  then made. A miss says "those don't go together" and gives everything back, so nothing is ever wasted.
- **Made goods sell for about 1.8 times their ingredients**, and best of all at the player's own pitch.
- **Straw** comes free with each wheat harvest, so wheat pays twice: flour and weaving.
- **Made goods are also gifts and orders**, worth more friendship than raw crops.
- **The ranch adds recipes:** wool cushions, cheese, and Kaya Toast from eggs.
- **Cost:** 4 bytes for the recipes known, from the spare 16 in `struct Allotment`. Goods come to about 32 of the store's 40.
- **Retuned in phase 3,** see "Money and pace".

## People

Eight residents, each with friendship from 0 to 100, shown as five hearts. Four live in the town already and have good
hooks in their current dialogue.

| Who | Where | Favourite | Perks, by hearts |
|---|---|---|---|
| **Uncle Seng**, the old farmer | Allotments, then the ranch | Pumpkins | 1: his phone number, for a report on the crops |
| The stamp collector | House 1 | Strawberries | 1: orders earn stamps, and a full book wins a PP Up, then an Ability Capsule, then a Gold Bottle Cap. 3: two stamps an order |
| The old neighbour, of the five-generations family | House 2 | Veg box | 2: heirloom seeds, one more pak choi, carrots and cabbages from each patch. 4: the same for every crop |
| The pine carver | House 3 | Sweetcorn | 2: a better work table, twice as fast. Sells furniture from the start, and more at 1, 2 and 3 |
| The baker | In the bakery; a stall on market days | Basket | 1: Kaya Toast once a day |
| The beekeeper | On the green; a stall on market days | Pickles | 2: a Combee in the berry patch, with Honey once a day |
| **The miller** (supplier) | Farm gate | Eggant Berries | Swaps from the start. 2: gives half as much again. Grinds wheat from the start, and keeps a third. 3: only keeps a sixth |
| **The seed merchant** (supplier) | Farm gate | Tomatoes | 1: three more kinds of seed. 2: the last three, and better swaps. 3: a fifth off |

- **Raising friendship:** a chat (+1 a day), a gift of produce (+3, +5 for made goods, +10 for a favourite, once a day), an order (+8).
- **Orders:** up to three on the notice board, such as "6 carrots by Saturday". They pay 1.5 times the price.
- **Trading:** suppliers swap as well as sell, such as 10 wheat for 4 pumpkin seeds, or 5 berries for 4 compost.
- **Uncle Seng runs the allotments, and his cousin Deng the ranch** (it was going to be Seng for both), so the player knows him well by the time the
  ranch starts. The name is a placeholder.
- Show everyone with existing sprites on the four shared NPC palettes.

## Farm upgrades

All of these are already drawn in the Pinestamp mockups.

| Upgrade | Cost | Effect |
|---|---|---|
| Beds 2, 3 and 4 | Cleared, not bought | 12 more plots each |
| Scarecrow | ¥1,000 | Stops wild Pokémon nibbling a crop now and then |
| Tool shed | ¥2,000 | Water a whole row at once |
| Compost bay | ¥2,000 | Turns surplus into compost: crops grow a quarter faster |
| Hand pump and sprinklers | ¥8,000 | Beds water themselves |
| Greenhouse | ¥8,000 | Seeds start as young plants |
| Barn | ¥8,000 | Holds 99 of each good instead of 30; includes the hand mill |
| Tractor | ¥15,000 | Plant or harvest a whole bed at once |

The order matters: the tools that save button presses arrive as the farm gets big enough to need them.

## The cottage

**Make it the player's secret base.** No map in the game has a secret base spot any more, so the whole system is spare: the
furnishing menus, about 120 decorations, placing and tidying away, and the saved positions. It costs no new save space.

- Use slot 0 of `secretBases`, on a new map. `CurMapIsSecretBase()` must accept the cottage too.
- **Base its tileset on the secret base one**, keeping blocks `0x200` to `0x340` in place, because decorations are drawn
  from them. Add log walls, a bed, a stove and windows after that.
- **The decoration PC** becomes a furniture catalogue on a shelf.
- **Getting decorations:** the pine carver, market stalls, order rewards and friendship gifts. Only the
  Battle Frontier and Two Island give any out today.

| Upgrade | Cost | Gives |
|---|---|---|
| Start | free | One room, a bed, room for 16 decorations |
| Kitchen | ¥6,000 | Cook the player's known recipes at home |
| Extension | ¥15,000 | A second, larger room plan |

Extending the cottage packs the furniture away first, as moving secret base did.

### Sleeping

The bed fades out, moves the clock to 6 am and heals the party. The clock functions it needs already exist.

**Slept nights shouldn't pay Orchard Avenue's takings.** At full size the avenue earns ¥36,000 a day, so a bed would
otherwise be a money machine. Everything else daily (berries, stock, crops) carries on as normal.

## Money and pace

From a simulation of these tables, with two watered harvests between markets:

| Stage | Earned per market |
|---|---|
| First markets, 12 plots | about ¥2,800 (¥1,500 if never watered) |
| 24 plots, six crops | about ¥7,000 |
| 48 plots, all nine crops | about ¥20,000 |
| Full farm, three harvests, kitchens busy | at most ¥44,000 |

- **Everything costs ¥105,000**, now that beds are cleared rather than bought. The simulation used ¥126,000 and found about 12 markets.
  Run it again with the clearing steps, the work table and rice.
- **Phase 3 ran it again** (`dev_scripts/pinestamp_allotments/simulate.py`, which reads the prices out of the code). It assumes a player who always sows the
  best mix, so it's a ceiling: ¥2,300 a market with only Uncle Seng's seeds, ¥10,300 with 12 plots and every seed, ¥16,600 with 24, ¥21,200 with 48, and
  ¥29,900 with the barn. A bed at a time, the seven upgrades (¥44,000) take at least four or five markets. A normal player needs about twice that.
  **The owner chose to keep the prices as first planned** (16 December 2026). They are in `src/data/allotment.h`.
- **Phase 5 ran it again** with the kitchens, as the same kind of ceiling: ¥40,400 a market with 48 plots, the barn and the kitchens, ¥43,900 with a partner's
  prices at all four stalls, and ¥56,900 with three harvests, over the ¥44,000 first planned. The four cuts add ¥3,400 a market, so the ¥40,000 for all
  eight stakes comes back in about 12. Twelve wheat fetch ¥462 as they are, ¥528 as the miller's flour, ¥792 as the hand mill's, and ¥1,419 as bread.
  **The owner chose to keep these prices too** (16 December 2026), until the balance pass in phase 7.
- **Phase 7's balance pass** added rice, the hotel's kitchen and the pitch. With 48 plots and everything built, the ceiling is ¥50,200 a market with two harvests and ¥63,400 with three;
  24 plots with the barn, a kitchen and two strips of rice make ¥33,500. The hotel adds about ¥1,000 to ¥1,500 of that. **The pitch added only ¥800 to ¥1,100, so the owner raised its prices** (16 December 2026):
  low, fair and high are now 100%, 125% and 150% of the best stall's price, not 85%, 100% and 125%. That makes it ¥1,600 to ¥1,900. Every other price stays as first planned.
  Paying less after the first 15 of a good would bring the ceiling down, but it costs a player who refused Tycoon Lee more than one who signed, so it was left alone.
- **In play time,** that is about 21 hours at the fastest, sleeping whenever possible, or 126 without ever
  sleeping. Money from battles shortens both.
- **It doesn't overtake Orchard Avenue**, which earns up to ¥252,000 in an in-game week against the farm's ¥127,000 (two markets at the ceiling).

## Art still needed

The installed tilesets cover the whole farm and market. Missing:

| Piece | Notes |
|---|---|
| Produce icons | About 37 at 16 × 16. Crops can use their tileset art; made goods have placeholders in `mock_screens.py` |

The crop blocks themselves are cheap: about 40 of the tileset's 512.

## Code

| File | Contents |
|---|---|
| `src/allotment.c`, `include/allotment.h` | Plots, growth, store, market, orders, friendship, stakes |
| `include/constants/allotment.h` | IDs and limits, shared with scripts |
| `src/farm_shop.c` | What Pinestamp's shops and buyers put on the Mart's screen |
| `src/data/allotment.h` | **Every number worth tuning:** crops, recipes, prices, upgrades, people |
| `data/maps/PinestampAllotments/scripts.pory` and the town's | Dialogue, menus, market setup |
| `test/allotment.c` | Unit tests, in the style of Orchard Avenue's |

```c
struct AllotmentPlot            // 4 bytes
{
    u16 crop:5;                 // ALLOTMENT_CROP_*, NONE = bare soil
    u16 stage:3;
    u16 watered:3;              // bit per stage
    u16 compost:1;
    u16 unused:4;
    u16 minutesLeft:12;         // until the next stage
    u16 mulch:4;
};

// The finished thing. include/global.h has the order so far (392 bytes after phase T1, which added 8): later phases add the rest after that, and it stays last.
// There is no marketSeed: what's in demand follows from the date and the trainer ID
struct Allotment                // about 410 bytes, at the end of SaveBlock3
{
    u8 state;                   // 0 = Uncle Seng hasn't offered yet
    u8 marketsHeld;
    u16 upgrades;               // bit per upgrade, the cottage's included
    u32 earned;
    u32 marketSeed;             // demand, glut and orders
    u16 awakeMinutes;           // since the last sleep
    u8 talkedToday, giftedToday;        // bit per resident
    struct AllotmentPlot plots[48];
    u8 goods[48];               // the store
    u8 soldToday[48];           // for the price drop
    u8 seeds[16];
    u8 friendship[8];
    u8 stakes[4];
    struct AllotmentOrder orders[3];    // 4 bytes each
    struct AllotmentJob jobs[4];        // 4 bytes each: milling and cooking
    u32 recipesKnown;           // bit per recipe
    u8 landCleared;             // bit per piece
    u8 terraces;                // rebuilt so far, 0 to 4
    struct AllotmentPlot paddies[8];
    u8 unused[10];
};
```

Changes to existing code:

- **`src/clock.c`:** `UpdatePerMinute` calls `Allotment_TimeUpdate(minutes)` next to the berry update, and
  `DoDailyEvents` calls `Allotment_NewDay(days)`. Both already handle time that passed while the player was elsewhere.
- **`src/field_control_avatar.c`:** asks `Allotment_GetInteractedScript` about the cell in front of the player. The plot number
  comes from the coordinates, so 48 plots need one script, no map events and no new metatile behaviour.
- **`src/secret_base.c`, `src/decoration.c`:** accept the cottage map. The room's own rules are in `src/cottage.c`.
- **`src/debug.c`:** new farm, grow everything, next market, +1 friendship, all upgrades, clear the next land,
  HM01 Cut. The debug start's Tropius already knows Cut. Without these, testing a
  market takes hours.

Two details to get right:

- **Redrawing:** the field only checks the clock about every two minutes, so talking to a plot or to Uncle Seng checks it too. Otherwise a ripe
  crop can look unripe.
- **Menus:** conversations use the scrolling list menu. Anything bought or sold uses the Mart's screen. See "Buying and selling use the Mart's screen".

## Phases for Part 1

Each one ends with something playable. **Phases 1 to 6 and T1 are built.** What phase 1 settled:

- **The map** is written by `dev_scripts/pinestamp_allotments/install_map.py` from `farm("new")`. It checks that everything can be walked to. That moved one
  tree, took out another and shifted the bed's marker, because the approved layout blocked the lane, the bed's gate and the seed sacks.
- **Overgrown land** can't be walked on, and Cut can't mow it: its cells are at another elevation. 
- **Seeds come from Uncle Seng and the greengrocer** (see phase 2), in packs of six. If the player has no seeds and nothing growing, he gives
  them four pak choi, so nobody gets stuck.
- **The store holds 30 of each good.** The neighbour's plot is scenery.
- **The clock now starts by itself** (`DoTimeBasedEvents`). Nothing in Orchid had been setting it outside the debug menu, so berries, daily events and
  Orchard Avenue's takings stood still in a normal game.
- **In-game time only passes while the game is being played,** so crops grow in other towns but not while the game is switched off.

What phase 2 settled, and what it leaves for later:

- **What's wanted isn't saved.** It follows from the date and the trainer ID, so the notice board and the stalls always agree. The board shows the next
  market at any time, not just the day before. Only crops go in or out of demand, never made goods.
- **Uncle Seng only sells the easy seeds** (pak choi, carrots, wheat); the greengrocer has all nine on market days. He buys anything, any day, at half price. (The
  seed merchant does both since phase 4.)
- **Straw sells for ¥20.** The plan had no price for it.
- **The cottage** is `PinestampCottage`, one plain room from Hoenn's own house tiles, first written by `dev_scripts/pinestamp_allotments/cottage.py`. Edit it
  in Porymap from now on. (Phase 6 replaced the room, so don't run that script again.) It's open from the start, but the bed and the work table only work once the player has taken on the bed outside. The log walls and
  furnishing are phase 6.
- **Sleeping** runs to the next 6 am, heals the party and moves on everything in the world, daily events and berries too, except Orchard Avenue's takings.
- **The market is set up on arrival,** so a player who stays in town past 8 pm can still sell until they leave.
- **Balance is worked out per good, not simulated.** The work table's goods fetch 80 to 100% more than their ingredients, in line with the 1.8 times below.
  Phase 3 simulated it (below).
- **Map number 127 clashed with `MAP_DYNAMIC`.** The farm is map 127 of its group, and the engine took any 127 for a dynamic warp, so leaving the cottage led
  to Tosa Port. `SetupWarp` now checks the group too. **That group is full:** map numbers are signed bytes, so new maps must go in another group.
- **Debug menu:** "fill store", "next market" (6 am on the day; come into town afterwards) and "can sleep".

What phase 3 settled:

- **The farm is three layouts.** `PinestampAllotments` is the overgrown one the player walks on. `PinestampAllotments_Cleared` has pieces 1 to 4 clear, and
  `PinestampAllotments_Built` has all seven upgrades. `Allotment_DrawFarm` copies each cleared piece and each upgrade out of them, then gives cut-off roads
  and trees their edges back. All three can be edited in Porymap: whatever is drawn inside a piece's rectangle is what turns up in the game.
  `stages.py` wrote the last two, and checks that every combination can be walked. The rectangles are in both `stages.py` and `src/allotment.c`.
- **Moved to keep things reachable:** the markers for beds 2 and 3 stood in their gates, bed 4 has only one sprinkler head because its gate is at the back, and
  the yard's lane comes straight down to the road so that piece 2 can be cleared before piece 3.
- **Lessons count in any order,** from the moment they're done. Uncle Seng pays them out one by one: cabbage and carrot seeds for watering (for pickles), a
  Miracle Seed for making something, HM01 Cut for selling at the market. Selling to him doesn't count. They're `QUEST_FARM_SOW` to `QUEST_FARM_SELL`,
  quests 4 to 8. A farm started before phase 3 is offered them too.
- **The scarecrow:** without one, a crop in six loses one to wild Pokémon, never during the lessons and never its last.
- **Compost:** two of a crop make enough for one plot. It's offered when sowing.
- **The tractor needs the barn** and is an object, parked in the yard. With it, sowing and harvesting ask whether to do the whole bed.
- **The barn opens the farm store,** and since phase 5 its hand mill.
- **The west road** ends in rocks until phase 8.
- **Debug menu:** "clear land" (the next piece), "all upgrades" (leave and come back for the tractor) and "lessons done". The menu only had room for 20 entries
  and was overflowing; it now has 40.

What phase 4 settled:

- **Uncle Seng no longer trades.** The seed merchant sells the easy seeds from the start and buys goods at half price, any day.
- **The notice board** has three pages: what's wanted at the market, the orders, and everyone's hearts. New orders go up with the new day.
- **Some perks are stand-ins until their phase:** the carver's faster table (furniture in 6), the baker's daily toast (recipes in 5) and the miller's swaps
  (milling in 5).
- **Uncle Seng answers calls, but never rings the player.** That comes with the ranch, in phase 8. On the farm the phone says he's just over there.
- **The farm's cottage has its own shape:** the town's log house with the door one cell along and a gabled wing, using only the town houses' own colours. It's
  "Farm cottage" in the kit and prefabs, drawn by `dev_scripts/pinestamp_tileset/cottage.py`, and stands west of column 40, because the town draws the last 8
  columns with its own tileset.
- **Music:** Nuvema Town (`MUS_BW_NUVEMA`) in the town, its three houses, the farm and the cottage.
- **Debug menu:** "one more heart", "new orders" and "mulch" (five bags of each).

What phase 5 settled:

- **One table, one list of jobs.** The work table, the hand mill and every kitchen run the same script (`PinestampAllotments_EventScript_MakeThings`). They share
  the four jobs, and anything finished can be collected at any of them. Anything cooked can be made in any kitchen once the player has a stake in one stall.
- **The miller grinds on the spot,** three wheat or more at a time. The hand mill is a job, 15 minutes each.
- **Mixing can use the same thing twice,** since bread is two flour and strawberry jam is three strawberries. The table never takes anything, even for a match.
  The right things in the wrong amounts get a hint. Blukberry jam and Kaya Toast can only be taught.
- **Who teaches what:** a partner learns bread and Kaya Toast (bakery), Blukberry jam (honey), corn kueh (kueh cart) or Sambal Eggant (greengrocer). A co-owner
  learns pumpkin tart (bakery), strawberry jam (honey), pumpkin kueh (kueh cart) or rice dumplings (greengrocer). The last two came with phase 5b, and anybody who was a
  co-owner before then is taught them on their next visit.
- **A co-owner's cut** is a tenth of the stall's takings, give or take a fifth: about ¥1,000 a market at the bakery, ¥900 at the greengrocer, ¥800 for honey and
  ¥700 for kueh. Each stall holds on to four markets' worth. Markets slept through count:
  the owner confirmed this on 16 December 2026.
- **A partner in the greengrocer's** also pays a tenth less for seeds there.
- **Prices, full-price limits and cuts each come from one function:** `Allotment_GetStallPrice`, `Allotment_GetFullPriceCount` and `Allotment_GetCut`. The
  tycoon (T1) should change those and nothing else.
- **Neighbours only order cooking** once the player knows the recipe and has somewhere to make it.
- **Bread and jam go from the farm store into the Bag** as a Farmhouse Loaf (80 HP) and Pinestamp Jam (friendship, +15). They don't go back. That was the last two
  spare item IDs.
- **The bakery** is `PinestampTown_Bakery`, map 1 of `gMapGroup_PinestampFarm`, made of the hawker centre's own tiles. The first version came from
  `dev_scripts/pinestamp_allotments/bakery.py`; edit it in Porymap from now on. It sells bread every day. On market days the baker is at the stall, and the ovens
  still work for partners.
- **Menus are still lists.** The owner confirmed on 16 December 2026 that the store, work table, mixing and jobs screens (`craft_1` to `craft_6` in the mockups)
  wait for phase 7, which has since built them. The rules don't depend on the menus.
- **Debug menu:** "next stake" (partner in all four, co-owner, then none), "all recipes" and "finish jobs".

What phase 6 settled:

- **The extension is a bedroom wing** (plan B, the owner's pick on 16 December 2026): a log wall with a way through, and the bed moves into the wing.
- **One map, two layouts.** `PinestampCottage` is the room with everything built and `PinestampCottage_Start` is it before any of it. `Cottage_SetUpRoom` copies
  back the parts that haven't been bought (`sParts` in `src/cottage.c`). Both can be edited in Porymap, as long as the bed, shelf, work table and kitchen keep their own blocks:
  the game finds them by block (`METATILE_PinestampCottage_*`), so they need no events.
- **The tileset is new,** `gTileset_PinestampCottage`. Blocks `0x200` to `0x343` are the secret base's own, and the cottage's start at `0x344`. It was written by
  `cottage_install.py` from the art in `cottage_art.py`. The installer stops if the blocks or palettes have been edited since, unless it's given `--force`.
- **The furniture is in `secretBases[0]`,** whose `secretBaseId` stays 0, so to record mixing and everything else the player still has no secret base. A real base left there
  by an old save is cleared on the first visit. What the player owns is stored elsewhere and isn't touched. **No new save space.**
- **Nobody can be shut in.** Furniture that would cut the door off from the player, bed, shelf, work table or kitchen is refused ("Nobody could get past it there."). The same
  check runs on the way in, and anything that no longer fits goes back in the catalogue.
- **Moving** is putting something away and placing it again, as in a secret base. "Pack it all away" is new.
- **Furniture** is in `sFurniture` and `sFurnitureGifts` in `src/data/allotment.h`, a first draft to tune. The carver sells chairs, desks and fences (¥300 to ¥5,000), and the florist sells six
  plants on market days (¥1,500 to ¥4,000). Each neighbour gives a poster with their first order, and a doll or a Round TV at three hearts (the seed merchant's Snorlax Doll at four). A gift
  waits if there's no room for it. Cushions and wool rugs are left for the ranch.
- **The kitchen and extension** are in Uncle Seng's "Improve the farm" list from the start, since they need no land. The kitchen cooks without a stake in any stall, but the recipes
  still have to be learnt.
- **Decoration names and menus** are in ordinary case now, not capitals, for the whole game.
- **Saves made inside the old cottage** can put the player outside the new room's walls. Warp out with the debug menu.
- **Debug menu:** "Cottage: next size" (kitchen, extension, then neither; go in afterwards) and "Cottage: furniture".

What phase 5b settled:

- **The look** (the owner's picks on 16 December 2026): clay banks with stakes, following a winding hillside, and paddies that run off both sides of the screen. The water comes from an
  aquifer, a dark band in a rock face along the whole top of the map, made from General's cliff. The player is stopped before the map's edge can be seen.
- **The art is drawn by `terraces3.py` and installed by `install_terraces.py`.** Running it with `--install` overwrites the tileset and all five layouts, so don't once they've been edited.
- **Five layouts.** `PinestampTerraces` is it all overgrown, and `PinestampTerraces_Rebuilt1` to `_Rebuilt4` have that many terraces put right. `Allotment_DrawTerraces` copies the one that's
  needed, then puts each strip's rice on its water by swapping the paddy blocks. To change the map, change all five. The map is number 7 in `gMapGroup_PinestampFarm`.
- **The seam.** The game draws about seven rows of the next map before it changes tileset. So any block of the farm's own in its top seven rows, columns 16 to 34, has to sit under the same id in
  the terraces' tileset. That's the shed's roof, `0x266` and `0x267`. The installer works them out from the farm's layouts: **if the top of the farm changes, check the crossing again.**
- **The rockfall also needs the light brush (piece 1) gone,** because the town stands there to clear it. The other pieces don't matter.
- **The scene:** once all eight are at four hearts, the notice on the path asks whether to call everybody together. They gather, heave, and the path opens. Until then it lists their hearts.
- **Uncle Seng waits on the terraces** until all four are rebuilt, and takes the money there. He's also still on the farm, as each map has its own.
- **Two farmers** turn up on the grass at the foot of the hill once the first terrace is rebuilt: Samad (Farfetch'd and Tauros) and Bee Lian (Masquerain, Lombre and Quagsire), Lv 30 to 32.
  They're the first of the Farmer trainer class. They only challenge a player who walks over to them, never on the path. `FLAG_TEMP_12` hides them until then.
- **Rice is a crop, but not one of the nine.** It has no seeds, and stays out of the market's whims, the glut and Tycoon Lee's contract, which are all counted over `ALLOTMENT_CROP_COUNT`.
  It's good number 21, after everything that was already saved. It does count as fresh produce for gifts and compost.
- **Who buys what:** rice and dumplings go to the greengrocer and the kueh cart, and rice flour and pumpkin kueh to the kueh cart only. The seed merchant takes any of it at half price, and the
  hotel's kitchen counts all of it as food.
- **Orders:** up to 8 rice, 3 rice dumplings or 2 pumpkin kueh, and none of them before the first terrace is rebuilt. Nobody orders rice flour.
- **Rice flour shows at the mill once there's a terrace,** not before. Dumplings and pumpkin kueh are taught to co-owners whether or not there's rice yet.
- **A strip is cut whole or not at all.** If the store can't hold 16 more, it stays in the paddy and keeps. A store without the barn holds 30, so that's one strip at a time; with the barn it's six.
- **Nasi lemak isn't in the game yet.** It needs the ranch's eggs, so phase 8 adds both, on the end of the goods and recipes. Old saves stay valid, since the store has room for 48 goods.
- **The save:** `terraces` and `paddies[8]` are on the end of `struct Allotment`, 20 bytes, and read as nothing built in an older save. `ALLOTMENT_GOOD_CAPACITY` didn't change. A save from before
  5b was loaded in the emulator, and everything on the farm was as it had been.
- **Debug menu:** "open path" (clears the brush too), "next terrace" (back to none after the fourth) and "ripen rice" (strips that have been planted).

What phases T1 and T2 settled is in `pinestamp_tycoon.md`. For the farm, T2 adds one buyer, `ALLOTMENT_BUYER_KITCHEN`: the hotel's kitchen in the Juran casino, from the day it reopens. It takes
six goods in all between one market and the next, anything that can be eaten, at 25% over the full price. What it buys doesn't add to the market's glut.

What phase 7 settled:

- **The pitch** is the player's from `JURAN_CASINO_GONE`. They stand behind their own stall (stall A: plank roof, green curtain with the farm's sprout) at (14, 15), with the camera left at (14, 17) so
  that the text box doesn't cover the queue. Up to three goods, each at a low, fair or high price: 100, 125 or 150% of the best stall's price, which 95, 80 and 50% of shoppers will pay. Half of
  those who won't offer the next price down. Ten shoppers a market, fifteen at the festival. Holding START packs up early. The green's three ordinary shoppers are hidden meanwhile.
  What's sold there isn't part of the market's glut.
- **Its code** is `src/allotment_town.c` (what there is to see) and `src/allotment.c` (the rules). Of Orchard Avenue's code only the idea was reused: its shoppers wander, and these queue.
- **The screens** are `src/allotment_screens.c`, opened by `Allotment_OpenScreen` with `ALLOTMENT_SCREEN_STORE`, `_MAKE` (work table, mill and kitchens), `_PITCH` or `_SHOW`. Lists scroll, so new goods only
  need an icon in `dev_scripts/pinestamp_allotments/export_screens.py`. It draws everything in `graphics/pinestamp_farm/`.
- **The icons** (the owner's picks): picked produce, not the crop in its bed. All jars are the Bag's Jam icon, recoloured and never redrawn. Pickles show vegetables in brine, with the green circle
  kept on the lid. Berry jam is now **Blukberry jam**.
- **Aubergines are Eggant Berries.** They're a real item, `ITEM_EGGANT_BERRY`, which can go from the store into the Bag. Held, it cures infatuation once, and can't be stolen or swapped.
- **The harvest festival** is planned as soon as the tycoon's gone and the player owns a share of every stall, for the next market day after that one. If the player misses the first, it waits for them. Then there's one every
  14 days, 6 AM to midnight. The notice board counts down to it, or says how many shares are still to go, and Uncle Seng mentions it on the phone.
- **What happens at it** (the owner's picks): the town thanks the player at the gate, the first time only, with a Gold Shield for the cottage. The judge keeps it if there's no room. The Harvest Show
  takes one entry, in a different class each time (grown, cooked, jars), for ¥3,000, ¥1,500 or ¥500. Goldeen scooping is ¥300 a go, for a drink, a Net Ball or a Lv. 20 Goldeen. The stalls and the pitch trade as usual.
  **There's no ring toss**, so its stall isn't on the map.
- **The town's second layout,** `LAYOUT_PINESTAMP_TOWN_FESTIVAL`, is made from the town's own by `dev_scripts/pinestamp_tileset/festival_layout.py --install`. **Run it again after editing the town in Porymap.**
  `install_phase7.py` and `eggant.py` have done their job and mustn't be rerun.
- **Lanterns glow after dark** (palette 12's `.pla` in both town sets), on ordinary market days too. The stalls don't.
- **The save:** phase 7 only used spare bits in `struct Allotment`, so nothing grew. SaveBlock3 is 828 of 1,624 bytes, which leaves 796 for the ranch. The owner is starting a new save, so an old one
  wasn't loaded this time.
- **Debug menu:** "own the pitch" and "next festival".
- **Played in the emulator:** Uncle Seng's offer, sowing, watering and picking, Tycoon Lee's flight, buying the last share, the wait for the festival, the thank-you scene, the show, the scooping, two days at the
  pitch, all four screens, and saving and reloading at the festival. **Set up, not played:** the money and the first seven shares, Tycoon Lee's stall and the Co-op (T1), and the casino (T2).

| # | Phase | Size | Done when |
|---|---|---|---|
| 1 | **The place and growing:** farm tileset, map, seam, Uncle Seng's scene, one bed, nine crops, watering, harvest, berry patch, debug menu | L | Crops grow on time while away, after saving, and across midnight, and the seam is clean from both sides |
| 2 | **Market and sleep:** stalls by day, selling, price drops, demand and glut, seeds, a plain cottage with a bed, **and the work table** with its three known recipes | L | A player can grow, sleep, sell and buy seeds in a loop, and slept nights don't pay the avenue |
| 3 | **Land and upgrades:** the five farm quests with HM01 Cut, pieces 1 to 4, and the seven buildings and tools | L | Every piece and upgrade shows on the map and survives a reload, and the tutorial can be finished on bed 1 alone |
| 4 | **People:** friendship, gifts, orders, the two suppliers, trades, **Uncle Seng on the phone** (crops only) | M | Each resident's perks arrive at the right hearts |
| 5 | **Making and stakes:** milling, kitchens, mixing, the other recipes, buying in, the bakery | L | Wheat becomes flour becomes bread, sold at a profit that matches the tables |
| T1 | **Grand Table** (built): the tycoon's offer, the contract, his grip on the market, the evidence, and the co-op showdown | L | Signing and refusing both lead to the showdown, nothing is lost for good, and the market recovers once he's beaten |
| T2 | **The casino back rooms** (built) in Juran City, from badge 6: Team Torrent and their banker, the key card, rigged slot machine puzzle, about ten battles, and the casino reopening | L | He's gone from Tosa, beaten goons stay beaten, and the hotel buys from Pinestamp at a fair price |
| 5b | **The terraces** (built): piece 5, the second map, paddies, rice recipes | L | The north path opens when the eighth person reaches four hearts, and rice becomes a dish |
| 6 | **The cottage:** furnishing, catalogue, carver's furniture, kitchen, extension | M | Decorations can be placed, kept, moved and packed away |
| 7 | **Your pitch, festival and polish** (built): shoppers at the pitch the tycoon leaves behind, store screen, harvest festival as the finale, balance pass | L | It plays from Uncle Seng's offer to the festival without the debug menu |

**Harvest festival:** once the tycoon is gone and every business is co-owned, Pinestamp holds its festival, using the gate, lanterns
and remaining stalls already in the mockups. It's the ending, and can return every few markets afterwards.

# Part 2: the ranch

The ranch is the farm's second chapter. It opens when Uncle Seng trusts the player (two hearts) and the third
piece of land is clear, which opens the road west. He introduces his cousin **Deng**, who runs the ranch from then on.

**It shouldn't open earlier.** In the simulation, the first two Wooloo clear about ¥550 a market, less than a loan
repayment. On its own the ranch never gets going. With ¥8,000 a market from the farm, it's fully built in about seven.

## Is there room for it?

| Resource | Free | The ranch needs |
|---|---|---|
| PC storage sectors | 1,568 bytes | **1,440: a herd of 18 real Pokémon** |
| SaveBlock3, after the allotments | 796 bytes | 216, spare bytes included (built) |
| EWRAM | 30 KiB | under 2 KiB |
| Characters on one screen | 16 | 14 at the worst |
| Sprite memory | 32 KiB | 3 KiB for **each species** in view |
| Tiles | its own tileset, `gTileset_PinestampRanch` (built) | — |
| Quest slots | 27 | 8 |

- **At most six animals of four species are out at once.** Each species in view needs its own palette and 3 KiB of sprite
  memory. The rest of the herd is "in the barn", and who's outside changes daily.
- **Old saves keep working.** The herd goes at the very end of `struct PokemonStorage`, where old saves read empty slots.

## The land

**`PinestampRanch`**, 48 × 42, west of the allotments. **It has its own tileset, so the seam does need care:** see "What phase 8 settled". It has
two paddocks, a stable, a milking and shearing shed, a hatchery, a bunkhouse and a show ring, which appear as they're built.

New art is a trough, a hay rack, field gates, worn grass and doors or signs that turn the barn and shed art into the other
buildings.

| Building | Cost | Opens |
|---|---|---|
| First paddock | ¥20,000, or on a loan | 6 animals |
| Milking and shearing shed | ¥8,000 | Products collected in one go |
| Bunkhouse | ¥8,000 | Up to 3 hired hands |
| Second paddock | ¥12,000 | 12 animals |
| Hatchery | ¥12,000 | Breeding two pairs at once |
| Big barn | ¥15,000 | 18 animals |
| Show ring | ¥15,000 | Shows, and bigger breeding orders |

## Deng, Uncle Seng's cousin

Deng is on the ranch from the first day, unpaid, and doesn't count towards the three hired hands.

- **Deng helps:** feeds up to six animals alone, out of the bin, so a small ranch runs without any hiring.
- **Deng gives tips** about what's actually happening, never at random. Orchard Avenue's shoppers follow the same rule.
- **Deng answers the phone,** as a contact of their own in the CALL app. Uncle Seng keeps his, for the crops.

### Calling Deng

Up to four short pages, most useful first:

1. Anything urgent: no feed, a full store, wages the account can't cover.
2. What's ready: wool, milk, eggs and the rest. (Crops are Uncle Seng's.)
3. The hatchery: an egg laid, an egg about to hatch.
4. The next market and what's in demand, or a tip if there's nothing else.

- **Deng rings the player too**, for the first egg, a full store or an empty feed bin. Once an in-game day at most.
- **It's cheap to build.** Contacts can already write their message on the spot: Cynthia's does. Reports read the saved
  farm, so they work from anywhere.
- **Deng looks like the Farmer** the owner's terraces already have: `OBJ_EVENT_GFX_FARMER_M` and `TRAINER_PIC_FARMER_M`.

## Learning the ropes

Eight quests, in the phone's QUESTS app. Each one teaches one job and unlocks the next thing to do.

| # | Quest | Teaches | Reward |
|---|---|---|---|
| 1 | A Field of One's Own | Buying the paddock, or taking the loan | Deng's help |
| 2 | Two of a Kind | Feeding and brushing | **A pair of Wooloo**, which aren't found in the wild |
| 3 | Phone a Farmer | Calling for a report from another town | A week of feed |
| 4 | The First Fleece | Collecting and selling wool | Wool rug for the cottage |
| 5 | Make Hay | Turning wheat into feed | Better hay recipe |
| 6 | Good Breeding | Pairing two animals and hatching the egg | Everstone |
| 7 | Many Hands | Hiring a worker, choosing a job and paying them | ¥3,000 |
| 8 | Balancing the Books | Ending a market period in profit | The second paddock at half price |

**Running costs are waived until quest 8**, so nobody can fail while still learning.

## Ranch Pokémon

**The herd is made of real Pokémon.** The player catches them, leaves them at the ranch, and can take them back at any time
with their moves, levels and shininess intact. All of these already have overworld sprites.

| Line | Makes | Where to find them |
|---|---|---|
| Wooloo | Wool | Deng's gift |
| Mareep | Wool, and power for the shed | South Tosa Reserve, Lv 2–6 |
| Miltank | Moomoo Milk | Route 309, Lv 22–26 |
| Skiddo | Milk for cheese | Route 303, Lv 18–22 |
| Combee | Honey | North Tosa Reserve, Lv 25–28 |
| Lechonk | Mushrooms it digs up | Route 308, Lv 20–25 |
| Chansey | Eggs for the bakery | Route 310, Lv 35–39 |
| Ponyta, Mudbray | Haulage: carry goods to distant buyers | Routes 302, 303 and 307; Moongrove Marsh |
| Lillipup, Growlithe | Herding: one collects from a whole paddock | Routes 302 and 308 |
| Tauros | Shows and breeding orders | Route 308 |
| Ditto | Nothing: it's a partner for breeding | Wherever the player finds one |

- **Moomoo Milk, Honey and mushrooms are existing items**, so they can go in the Bag. Wool, cheese and eggs are store goods.
- **They link back to the farm:** eggs go in nasi lemak, wool becomes rugs and cushions for the cottage, and wheat and
  carrots become feed.
- **Every animal has 1 to 5 stars**, worked out from its real IVs and friendship. Milk and wool use HP and Defence;
  haulage uses Speed. Five stars earns 1.8 times what two does.
- **A hungry animal stops producing and loses friendship.** Nothing ever runs away, falls ill or dies, and no animal is raised
  for meat.

## Breeding

There's no day care in Tosa today, only on Four Island, so this fills a real gap.

1. Choose a pair from the herd. The game's own rules decide whether they get on.
2. Each morning there's a chance of an egg: 20%, 50% or 70%, as at a day care.
3. The egg hatches at the ranch after one in-game day, or the player takes it and walks it.
4. The young animal starts work after two more days.

- **It uses the game's real breeding code**, so inherited IVs, Destiny Knot, Everstone, egg moves and Ditto all work. Raising a
  five-star line is the same skill as breeding for battle.
- **Breeding orders** appear on the notice board, such as "A four-star Ponyta for a family in Juran". They pay ¥3,000 to
  ¥15,000. The game asks twice, and never accepts a shiny without saying so.
- **Shows:** once the ring is built, every fourth market has one. Judges score stars and friendship.

It can't share Four Island's day care, which has one pair of slots. The ranch keeps its pairs as herd positions and copies
them into a temporary day care when an egg is made.

## Hired hands

Six locals are for hire and up to three can work at once. Each has a favourite job, a skill level and a wage.

| Job | What happens while the player is away |
|---|---|
| Field hand | Waters, harvests and replants chosen beds |
| Stock hand | Feeds, brushes and collects from the herd |
| Stall keeper | Sells from the store on market days, for 90% of the price |
| Driver (phase 11) | Takes orders to distant buyers (needs a Ponyta or Mudbray) |

- **Wages are paid each market day:** low ¥800, fair ¥1,200 or generous ¥1,600. Better pay raises skill faster.
- **Skill runs from 1 to 5.** A new hand does about half the work, an expert all of it.
- **If the account can't pay, they stay home** until it can. Nobody storms off for good.
- **They work in the numbers, not on screen.** Jobs are settled each in-game day, so the ranch runs while the player is in
  another region. On the map they simply stand near their work.
- **Hands save time, not money.** Doing everything in person always earns slightly more.

## The books

The ranch has **its own account**, separate from the player's purse. Pay in or take out at the bookshelf in the cottage, or with Deng.

```
 PINESTAMP RANCH            THIS MARKET    LAST
 Crops and goods              ¥ 9,400   ¥ 7,200
 Wool, milk and eggs          ¥11,000   ¥ 8,650
 Orders and contracts         ¥ 3,500   ¥     0
 Wages                       -¥ 2,400  -¥ 2,400
 Feed and upkeep             -¥ 1,550  -¥ 1,900
 Loan                        -¥ 1,100  -¥ 1,100
 PROFIT                       ¥18,850   ¥10,450
```

The choices that matter:

- **Feed:** grow it, or buy it and keep the plots for crops.
- **Pay:** cheap hands now, or skilled hands later.
- **Where to sell:** see the next section.
- **The loan:** ¥20,000 from the Pinestamp co-op, repaid at ¥1,100 over 20 markets. If a payment is missed it's simply
  added on at the end. Nothing is ever taken away.

| Ranch | Sales | Feed | Wages | Upkeep | Profit per market |
|---|---|---|---|---|---|
| 2 Wooloo, Deng only | ¥1,400 | ¥350 | — | ¥500 | about ¥550 |
| 6 animals, Deng only | ¥4,600 | ¥550 | — | ¥500 | about ¥3,500 |
| 12 at three stars, 2 hands | ¥11,000 | ¥1,050 | ¥2,400 | ¥500 | about ¥7,000 |
| 18 at five stars, 3 hands, own feed | ¥27,000 | — | ¥3,600 | ¥500 | about ¥23,000 |

All the buildings cost ¥90,000. Farm and ranch together reach about ¥134,000 in an in-game week, or ¥148,000 selling
everything far away. A fully grown town adds up to ¥10,000 more. Orchard Avenue still leads at ¥252,000.

## Growing the local economy

Pinestamp has a **prosperity** level from 1 to 5, and the town visibly changes as it rises.

**The main choice is who gets the goods:**

| Sell to | Price | Prosperity |
|---|---|---|
| Pinestamp's market | Normal | **Rises** |
| Local contracts (a stall or the school, every market for a while) | Normal, guaranteed | **Rises fastest** |
| Distant buyers, through Changu Airport's cargo hall | 25% more | No change |
| The Grand Juran Hotel's kitchen, once the tycoon is gone (T2, built) | 25% more, for six goods a market | Rises |

Prosperity also rises from buying into stalls, hiring locals, filling orders and paying for town projects.

| Level | What changes in town |
|---|---|
| 1 | The eight stalls and carts of the built market |
| 2 | Flowers round the green, and another bench |
| 3 | Vegetables grow on the green, and shops buy 20 of each good at full price, up from 15 |
| 4 | Day trippers come: more shoppers and new orders (the coconut and shaved ice stalls are already open) |
| 5 | Shops buy 30 at full price, and Pinestamp becomes "Harvest Town", with a sign to match |

**Town projects** are one-off gifts, each with a thank-you:

| Project | Cost | Result |
|---|---|---|
| Street lamps | ¥10,000 | The market stays open until midnight |
| School garden | ¥15,000 | A child brings a free crop every day |
| Public day care | ¥25,000 | Leave Pokémon with Deng's niece, as on Four Island |

**A link to Orchard Avenue**, if wanted later: a supply contract that stocks its Café, Florist or Market and counts as shop
visits there.

## The old seafarer

The owner's idea (16 December 2026): finishing the ranch leads to the Sevii Islands. It's phase 13, after everything else.

1. **He turns up** once all eight ranch quests are done and the player is Champion (`FLAG_SYS_GAME_CLEAR`), whichever comes last. He's an old man of the sea, a long way inland, and he wants a battle.
2. **The battle.** His sprites are the existing Sailor's, battle and overworld, aged up: white hair and beard, a weathered face, the same uniform gone
   soft. New files, with mockups first. The Sailor himself isn't changed.
3. **When he's beaten** he says, in the owner's words:

   > I used to sail with an old fella... last I saw him he said he was heading out to Wavebreak Town in the West.
   >
   > If you ever see him, tell him this:

4. **Then one large window covers the whole screen** and prints the text inside it. Nothing fancier is needed: a standard frame, the ordinary text printer, and A to
   close it. First draft:

   > You've unlocked bonus content:
   >
   > **The Sevii Arc**
   >
   > Find the old sailor in Wavebreak Town and give him this password:
   >
   > **SEAGALLOP**

**What's already there.** The Sailor on Wavebreak Town's dock (`Voyage_EventScript_Sailor`) takes passwords, and `SEAGALLOP` opens the Sevii Islands by setting
`FLAG_VOYAGE_SEVII`. So nothing has to change at his end. The window should read the password out of `sVoyageDestinations` in `src/voyages.c`, not repeat it, so the two
can't disagree.

- **The Wavebreak sailor stays at home until then** (the owner's request, 17 December 2026). He waits in the Sailors' Hut, and still takes any password there, until
  this old seafarer has been beaten (or `SEAGALLOP` typed in anyway). Then he and his little boat are down on the dock. Before that, Captain Stern's ship is the only
  boat at the dock. The condition is one line, in `WavebreakTown_EventScript_IsSailorAtDock` (`data/maps/WavebreakTown/scripts.pory`).

- **Why he waits for the Champion** (the owner's decision, 16 December 2026): the Wavebreak Sailor only takes passwords from the Champion, and the ranch can be finished
  before that. This way nobody is sent to Wavebreak Town only to be turned away.
- **Talking to him again shows the window again,** so the password can't be lost.
- **No new save space.** His trainer flag is enough, from the `// FREE` slots in `opponents.h`.
- **Chosen while the owner was away:** where he stands, his name and his team ("What phase 13 settled", below).

## Code for Part 2

| File | Contents |
|---|---|
| `src/ranch.c`, `include/ranch.h`, `include/constants/ranch.h` | Herd, products, breeding, hands, books, prosperity |
| `src/ranch_hands.c`, `src/ranch_books.c`, `src/ranch_town.c` | Hired hands and the account, their screens, and the town |
| `src/data/ranch.h`, `ranch_hands.h`, `ranch_town.h` | **Every number worth tuning** |
| `data/maps/PinestampRanch/scripts.pory` | Dialogue, quests, menus |
| `test/ranch.c` | Unit tests |

The save is fixed now: `struct Ranch` in `include/global.h`, 216 bytes, and `herd[18]` at the end of `struct PokemonStorage`, 1,440 bytes. Both already have
the fields that phases 9 to 12 need, each marked with its phase, and spare bytes (15 left after phase 11).

Changes to existing code:

- **`src/daycare.c`:** a version of `_GiveEggFromDaycare` that returns the egg instead of putting it in the party. The rest
  already takes a `struct DayCare *`.
- **`src/egg_hatch.c`:** hatching straight into the herd.
- *(built)* **`src/rotom_phone_call.c`, `src/pokenav_match_call_data.c`:** Deng's contact, added at the end of the list, and his
  message builder beside Cynthia's.
- **`src/data/quests.h`:** eight placeholders become ranch quests.
- **`src/clock.c`:** `Ranch_NewDay(days)` after the allotments' call.
- **Anything that searches the whole PC** (the Pokédex, quests that ask to see a Pokémon) won't see the herd unless it's
  told to. Decide case by case.

## Phases for Part 2

| # | Phase | Size | Done when |
|---|---|---|---|
| 8 | **The ranch opens** (built): map, first paddock, herd storage, Wooloo, feeding, products, quests 1 to 5, ranch news on the phone | L | Pokémon go in and come out unchanged after saving, old saves load, and every phone report matches the farm |
| 9 | **Breeding** (built): pairs, hatchery, stars, quest 6, breeding orders | L | Offspring inherit exactly as they do on Four Island |
| 10 | **Hands and books** (built): hiring, jobs, wages, account, loan, quests 7 and 8 | L | The books always add up to the account, including after ten days away |
| 11 | **The town grows** (built): prosperity, contracts, cargo sales, projects, new stalls | L | Each level shows on the map, and local and distant selling are both worth doing |
| 12 | **Shows and balance** (built): ring, judging, final tuning | M | It plays from quest 1 to Harvest Town without the debug menu |
| 13 | **The old seafarer** (built): his battle, aged-up Sailor sprites, and the full-screen window that gives the Sevii password | S | Beating him shows the password, and that password opens the Sevii Islands at Wavebreak Town |

### What phase 8 settled

- **Deng runs the ranch,** and the game never says he or she. Uncle Seng opens the road, introduces Deng and goes back to his crops.
- **The map** is `PinestampRanch`, layout B, the farmyard, which the owner picked from three. It's two layouts, as on the farm: the game copies the paddock, the barn and the rest out of
  `LAYOUT_PINESTAMP_RANCH_PADDOCK` once they're bought. The ground for phases 9 to 12 is clear, and `sPlaces` in `src/data/ranch.h` says where things are.
- **The seam with the farm.** Two tilesets meet there, and the ranch's has a copy of the blocks in the farm's last eight columns (`SEAM` in `ranch_map.py`), so
  **check the crossing again after changing the farm's west edge.** The whole view is drawn again on the step across. Stepping east used to leave a strip of the old map down the left
  of the screen; `DrawMapViewInStep` in `src/field_camera.c` cures it, at this seam only.
- **The road** opens at two hearts with Uncle Seng and with the third piece of land clear. Until then the brambles and the rocks each say what's missing.
- **The herd is real Pokémon in `gPokemonStoragePtr->herd`.** Only the lines in the table above can stay (and their evolutions and other forms). Refused, with a reason: eggs, anything holding mail,
  and the last one that can battle. Everything else about a Pokémon is kept as it is, its held item included.
- **Saving.** Some saves leave out the PC, where the herd is, and would have doubled or lost a Pokémon that had just moved. If the herd has changed since the last whole save, those now save
  everything (`Ranch_IsUnsaved`, `src/save.c`).
- **What counts the herd:** nothing that searches the PC does (free room, the lottery, ribbons, Contest condition), and nobody who asks to be shown a Pokémon, as they look in the party. The
  Pokédex remembers them all the same. Clearing the PC clears the herd.
- **Outside and in the barn:** six at most, of four species, chosen each day. Four species, Deng, the player and a follower were fine together on screen.
- **Nothing is lost.** A hungry animal stops making things and loses friendship, but never below 70. Each carries up to six days' worth until it's collected. Lillipup and Growlithe collect from everybody.
- **The store's new goods:** wool ¥200, milk ¥220, eggs ¥110, feed ¥25, cheese ¥790, wool cushions ¥1,080 and nasi lemak ¥900. The plan only gave nasi lemak's, so **the other six are new**, set against its
  table of what a ranch earns. That makes 31 of 48 goods.
- **The new recipes:** feed (1 wheat makes 2), better hay (1 wheat and 1 carrot make 5), cheese (2 milk), a wool cushion (3 wool) and nasi lemak (2 rice, an egg, Sambal Eggant). Cheese comes from Deng once there's
  milk, nasi lemak from Uncle Seng once there are eggs. Kaya Toast is unchanged: the plan had eggs going into it, but that would have changed a Part 1 recipe.
- **The wool rug** is a real decoration, `DECOR_WOOL_RUG`, for the cottage. Its picture is in the cottage's tileset, which `src/decoration.c` now reads for it.
- **The loan** comes out of the player's purse each market day, ¥1,100 twenty times. A payment that can't be met waits. The rest can be paid off at any time. *Phase 10 moved it to the ranch's account.*
- **Running costs** weren't charged in this phase. Phase 10 starts them after quest 8.
- **Quests** are `QUEST_9` to `QUEST_13`, with 14 to 16 kept for the last three. Deng's number is flag 0x27A.
- **The save:** SaveBlock3 is 1,044 of 1,624 bytes, which leaves 580. The PC's sectors have 128 left.
- **Screens and icons:** `src/ranch_screens.c`, and the owner's picks of icons (V2). `install_ranch.py --install` and `install_rug.py` have done their job and mustn't be rerun.
- **Debug menu:** a new ranch, open the ranch, fill the paddock, one day on, next quest, and let Deng ring.
- **Tests:** 30 in `test/ranch.c`.
- **Played in the emulator:** the road and its hints, both ways of paying, a payment on market day and paying it all off, quests 1 to 5, leaving and taking back a Pokémon (the same byte for byte, after saving and
  resetting too), feeding, brushing, collecting, selling wool, making feed and filling the bin, calling Deng from Tosa Port, Deng ringing about an empty bin and the first egg, the rug in the cottage,
  learning cheese and nasi lemak, and the seam both ways. A save made by the game as it was before the ranch loads with its party, boxes and farm intact and an empty ranch.
- **Only set up with the debug menu:** the hearts and cleared land, most of the herd and its produce, passing days, and the goods for some recipes. Deng ringing about a full store is tested, not played.

### What phase 9 settled

- **The owner's picks** (17 December 2026): the hatchery has a path of its own (B), both pairs are on one page (B), and a breeding order shows a picture of who's wanted (A). The mockups are
  `dev_scripts/pinestamp_allotments/mockups/phase9_*.png`.
- **Pairs open with quest 6.** There's room for one pair from then on, and the hatchery makes it two. Deng builds it for ¥12,000, west of the barn. Pairs are a third page of the herd's screen, at the
  barn, with Deng, or at the hatchery's door.
- **It is Four Island's breeding.** `CreateEggFromDaycare` in `src/daycare.c` makes the egg for both. The ranch copies a pair into a day care of its own, which only exists while it's needed. The Oval
  Charm counts, and a Mirror Herb works when two are paired up.
- **Where an egg is from.** It counts as laid in Pinestamp, wherever the player is when the day changes, so a regional form never depends on where they were.
- **An egg is a real one** in a place of the herd's, so it's saved, moved and taken like any Pokémon. It eats nothing and isn't counted, brushed or shown outside, but it does take up a place. A full ranch
  lays no eggs.
- **When a pair lays:** in the morning, if both ate the day before, there's no egg in their nest yet and there's room.
- **A ready egg waits.** It takes a day, then stays until the player comes to watch, with the usual hatching scene and the chance to name it. *The owner can still change this to eggs hatching by
  themselves.*
- **Or take the egg** into the party, ready or not, and walk it. It can't be put back, and it still counts for quest 6.
- **A parent can leave at any time.** The pair is over, and the egg stays.
- **The young one** has a day off the day it hatches and starts work two days later. It can't be in a pair until then.
- **Ditto can live at the ranch.** It makes nothing and gets on with nearly anybody.
- **Stars** were there since phase 8: the Pokémon's own IVs, and its friendship.
- **Quest 6, Good Breeding,** is `QUEST_14`. Saves that were already up to it start it the next time they talk to Deng. If the Bag is full, the Everstone waits.
- **Breeding orders** start after quest 6. If there isn't one, there's a 35% chance of one each morning, only for a kind that two of the herd could have, and it stays up for 14 days.

| Stars asked for | How often | Pays |
|---|---|---|
| 2 | 30% | ¥3,000 |
| 3 | 35% | ¥6,000 |
| 4 | 25% | ¥9,000 |
| 5 | 10% | ¥15,000 |

- **Who can be sent:** one that hatched from an egg, with enough stars, that isn't in a pair, isn't holding anything and has nothing left to collect. Deng asks twice, and once more first for a shiny. The
  answer starts on No.
- **Deng on the phone** says when there's an egg and when it's ready, and rings once about the first a pair has. Chansey's eggs are goods, and have their own call.
- **The map** is `LAYOUT_PINESTAMP_RANCH_HATCHERY`, of which only the hatchery's corner is used. `install_hatchery.py --install` made it and the two new nest blocks, and mustn't be rerun after the map or
  the tileset has been edited. The ranch's east edge is as it was.
- **The save** is the same size: everything went in space that phase 8 kept.
- **Debug menu:** two pairs with an egg each, and a breeding order. The script list had grown past the 40 entries it had room for, so the ranch's couldn't be reached and it wrote past its memory. It holds
  64 now, and the build stops if it's ever over.
- **Tests:** 16 new in `test/ranch.c`, 46 in all. Eleven pairs of parents, each with the same random numbers at Four Island and at the ranch, have the same egg byte for byte, but for where it was laid. Six
  random runs of 700 steps each, with days away, full herds, eggs, orders and Pokémon coming and going, never lost or doubled one.
- **Played in the emulator:** quest 6 from Deng's lesson to the Everstone, buying the hatchery, pairing, splitting up, an egg laid and then ready, hatching with and without a name, taking an egg, the board,
  sending one to an order (and saying no to a shiny), calling Deng and Deng ringing. The herd, its eggs and the party are the same byte for byte after saving and resetting. A save made by the game as it was
  before this phase loads with its farm, herd, party and boxes as they were saved: only the clock's seconds had moved on.
- **Only set up from outside the game:** quests 1 to 5, most parents, passing days and the order came from the debug menu. The money, the working phone and the shiny were put in by hand. Walking a taken egg
  until it hatches, a full Bag at the reward and an order running out are tested, not played.
- **Not tried:** the numbers haven't been balanced by playing.

### What phase 10 settled

The owner was away and had asked for sensible assumptions instead of questions, so **everything marked *assumed* is open to change**. The mockups are
`dev_scripts/pinestamp_allotments/mockups/phase10_*.png`.

**The account and the books**

- **What you sell yourself stays in your purse** (*assumed*), and so does what you buy. The books cover what hands, breeding orders and the ranch itself do. Breeding orders used to pay into the purse and
  now pay into the account.
- **They always add up:** account = what was in it before this market + what's been paid in since, less what's been taken out + this page. `RanchBooks_AddUp` checks it. Each market's settlement starts a
  new page.
- **Where:** the bookshelf in the cottage offers the catalogue or the books, as a new desk could have landed on somebody's furniture in an old save. Deng has them too.
- **Paying in and taking out** is one amount that starts at ¥0: left and right for ¥1,000, up and down for ¥10,000. It stops at what there is.
- **At a market, in this order:** sales, wages, running costs, the loan. Running costs and the loan are paid in full or not at all. A missed loan payment waits, with nothing added. Paying the whole loan
  off with Deng still comes from the purse.

**Hiring** (*assumed*, except for the wages)

| Who | From | Favourite job |
|---|---|---|
| Hana | the green | Field hand |
| Ikhwan | the camper by the trees | Stock hand |
| Boon | the hiker by the road | Stall keeper |
| Wei Jie | a market shopper | Stock hand |
| Su Ling | the gardener | Field hand |
| Mr Tan | a market shopper | Stall keeper, and starts a star ahead |

- **One can be hired without the bunkhouse,** so quest 7 doesn't cost ¥8,000 first. The bunkhouse makes it three.
- **The first ¥800 is paid on the spot,** then wages every market day. Deng asks first, and the answer starts on No. Anybody can be let go at any time, and remembers what they've learnt.
- **Skill:** six points make a star, and low, fair or generous pay gives one, two or three a market. A favourite job counts as a star more. From one star to five they get through 50, 60, 70, 85 or 100% of the
  most a hand can do: 48 plots, 18 animals or 120 goods.
- **Nobody runs up a debt.** Who can't be paid stays in town, and is back as soon as the account can pay, at a market or when the player pays in.

**The jobs**

- **Field hand:** picks, waters and sows the same again if there's seed, on the beds that are ticked. They leave a crop that the store hasn't room for, never buy seed, and don't go to the rice terraces. One
  in ten of what they pick is lost.
- **Stock hand:** feeds, brushes and collects. Feed only comes from the bin. Their brushing is worth two friendship and the player's is worth three.
- **Stall keeper:** sells crops, made goods or ranch goods, for 90%, and can keep ten of each. They stop when the price would drop, and never sell feed or what there's too much of that day. It doesn't count towards the
  farm's earnings or the tycoon's hold on the market.
- **Driver:** left for phase 11, as there's nowhere to drive to yet (*assumed*). Job numbers from 4 on are free.
- **On the map** they stand near their work, all on the ranch: the farm is too close to its limit of 16 people. Their usual selves in town are gone while they work.

**The rest**

- **Buildings:** the bunkhouse (¥8,000) and the second paddock (¥12,000, or ¥6,000 after quest 8) are both Deng's to build, from the purse, from quest 7 on. Whoever has already paid in full for the paddock
  gets ¥6,000 back at quest 8. The milking shed, the big barn and the show ring aren't built, and nothing depends on them yet.
- **Quest 7** is done once somebody's hired. **Quest 8** is done by a market that ends with a profit after paying wages. They're `QUEST_15` and `QUEST_16`.
- **The map** is `LAYOUT_PINESTAMP_RANCH_HANDS`. Only its bunkhouse and second paddock are used, so every mix of buildings works. `install_hands.py --install` has done its job and mustn't be rerun. The
  east edge is as it was.
- **More than 60 days away** counts as 60, for the hands, the wages and the loan.
- **The save is the same size.** 14 of the 32 spare bytes in `struct Ranch` are used, which **leaves 18 for phases 11 and 12**. `townLevel`, `prosperity` and `contracts` are still waiting for phase 11.
- **Debug menu:** three hands with everything built, and a market on the spot.
- **Tests:** 14 new in `test/ranch_hands.c`, 60 for the ranch in all. One of them has 24 random ranches, each with its own hands, jobs, wages, account, store, bin and loan, and gets the same result from up to 60 days
  at once, one at a time and six hours at a time, with the books adding up and no animal or crop lost. Another checks that doing a job in person always earns more than a hand does.
- **Played in the emulator:** paying in, hiring with and without the bunkhouse, saying no, letting one go, changing jobs, pay and ticks, both buildings, the lessons and rewards of quests 7 and 8, Deng ringing about two hands who
  couldn't be paid, paying in to bring them back, the town with and without them, the bookshelf, and talking to a hand. Ten days away settle the same twice from the same save, and nothing is paid or sold again
  after saving and resetting. A save from before this phase loads with its ranch, herd, pairs, eggs, loan, party, boxes and money the same byte for byte.
- **Only set up from outside the game:** quests 1 to 6, the herd, the goods in the store and the starting money. Days were passed by moving the clock.
- **Not tried:** the numbers haven't been balanced by playing.

# Both parts

### What phase 11 settled

Built while the owner was away, so **all of this is assumed** unless the plan above already said it. The mockups are `dev_scripts/pinestamp_allotments/mockups/phase11_*.png`.

**How the town does**

- **Points:** ¥100 sold in Pinestamp is one point, whether the player or a stall keeper sells it. The hotel's kitchen counts for half. Wages, contracts and projects count for double, and any order is 25.
  The seed merchant, the tycoon and the cargo hall count for nothing.
- **Levels** come at 500, 1,500, 3,000 and 5,500 points (3,500 and 7,000 until phase 12's balance pass): a tidy town, a busy town, a day out, Harvest Town. It never goes down.
- **It's counted from when the ranch opens.** A save that's already sold a lot starts at level 2 and no higher, so there's still something to see.
- **Deng says so** when it goes up, by phone or in person, once the eight lessons are over. Deng's "The town" page has the level, the contracts and the projects.
- **No new tiles.** Every piece is in both of the town's tilesets, so the festival looks right too. The neighbouring maps draw what can be seen of it from there. To change where things are, edit and rerun
  `mock_phase11.py --export`. It needs no layout changes, so it can't undo anything the owner does in Porymap.
- **Day trippers** come on market days from level 4: three in town, 14 shoppers at the pitch instead of 10, twice as many orders, and half as big again.

**Contracts:** two at a time, for four markets, from a stall or the school. The goods are always something the player could make. Deng takes them out of the store when the market shuts, before any stall
keeper sells, and the money goes in the account. If there aren't enough, nobody's paid and nothing else happens. One can't be called off.

**Projects** are paid for out of the purse, and the question starts on No. With the street lamps the market's open until midnight. The child at the school garden gives four of one crop a day. Deng's niece uses
the game's own day care, which no other map does, so it holds two, and any egg waits with her.

**The cargo hall** is the desk at Changu Airport's cargo terminal. It pays a quarter more than the best stall, for 40 goods from one market to the next, anything but feed and straw. **A driver** is a hand's
fourth job: the same ticks as a stall keeper, nine tenths of the cargo price, and it takes a grown Ponyta or Mudbray at the ranch. The 40 are shared with what the player brings.

**Still free** for later phases: 15 bytes of `struct Ranch`, bits 11 to 15 of its `buildings`, and jobs 5 to 7.

### What phase 12 settled

Built while the owner was away, so **all of this is assumed** unless the plan above already said it. The mockups are `dev_scripts/pinestamp_allotments/mockups/phase12_*.png`.

**The three buildings**

- **The milking shed** (¥8,000) collects everything in one go, with or without a Lillipup or Growlithe. It lists what's ready and asks first. A Mareep at the ranch keeps its lights on, which is only for show.
- **The big barn** (¥15,000) makes room for 18. **The show ring** costs ¥15,000. Deng offers the shed and the barn from quest 7, and the ring once the lessons are over. The barn and the ring need the second paddock, as they're
  off its road.
- **No new tiles.** They're made of what `gTileset_PinestampRanch` already has, in their own layout, `LAYOUT_PINESTAMP_RANCH_SHOWS`. `install_shows.py` checks every combination of buildings. **Don't run it with `--install`
  after editing that layout in Porymap.** The seam with the farm hasn't changed.

**The Pinestamp Show**

- **Every fourth market day,** 6 AM to 8 PM, and always a week away from the harvest festival. The sign by the ring and the farm's notice board say when. Deng mentions it on the day and the day before, in person and by phone.
- **One entry each time,** and anybody can be entered but an egg, a young one, a hungry one or one of Deng's own. The list says why not.
- **Marks out of 100:** 14 a star, up to 20 for friendship, 5 for a brush that day and 5 for being a Tauros, which does nothing else for its keep. Nobody's told the numbers: the judge talks about each of them instead.
- **Three others** come from towns around Tosa. They get better with each of the player's first five wins. Three stars can win the first few, and it takes five to win them all. A tie goes to the player. Who's there depends on the day, so
  loading and trying again changes nothing.
- **Prizes** are ¥8,000, ¥4,000, ¥2,000 or ¥500 into the purse, with 200, 100, 50 or 25 points for the town, and whoever was in the ring likes the player a bit more. **The first win is a Silver Shield** for the cottage. The judge looks
  after it if there's no room.
- **With the ring, breeding orders pay a quarter more.**

**The balance pass**

- **No price changed.** `simulate_ranch.py` adds the ranch to the farm, sharing one work table and kitchen. At most they make ¥78,000 a market together with two harvests and ¥99,000 with three in Harvest Town. Orchard Avenue still leads, at ¥126,000.
  On its own, sold as it is, a ranch of 18 at five stars clears ¥17,500, or ¥26,000 if it's made into cheese, cushions and nasi lemak. The first two Wooloo make less than a loan payment, as planned.
- **The town's last two levels come sooner.** All seven buildings were up by the eighth market with ¥8,000 a market from the farm, and then there was nothing to spend on for 20 more. Now Harvest Town takes 22 markets for that player, and about
  10 at best.
- **A show is worth ¥2,000 a market** at best, so the ring is for the town and the orders as much as the prizes.
- **Carmine's mochi cost rice, not money,** so they don't change any of it. They'd use up to ¥1,920 of rice a market.
- **A test plays all of it** in order, from the loan to Harvest Town and a win, with nothing but an ordinary farm's takings (`test/ranch_shows.c`). `simulate.py` works again too: phase 11 had moved some of what it reads.

**Fading out and back on the same map** has to be `fadescreenswapbuffers`. With `fadescreen` the colours got darker each time in the morning or at night. The ranch is fixed. The farm, the town, the terraces and the cottage still use the old one in places.

**Debug menu:** the next show, and "three hands" builds all seven buildings.

**Still free** for later phases: 14 bytes and 5 bits of `struct Ranch`, bits 11 to 15 of its `buildings`, and jobs 5 to 7.

**Left out:** the tractor and wagon from the old mockup, as there was nowhere to put them that wasn't in somebody's way.

### What phase 13 settled

Built on 17 December 2026 while the owner was away, so everything here is an assumption the owner can change.

- **Where he is:** just inside the ranch gate, across from the sign (44, 14). He comes as soon as the player next walks in with both things done, and stays for good. `Ranch_PlaceObjects` decides,
  with `FLAG_TEMP_1B`, so nothing about him is saved except his trainer flag.
- **His name is Awang,** an old Malay sailor's name. His slot is 398 (`TRAINER_OLD_SAILOR`, was Perry), his class is Sailor, and his picture is his own.
- **His team** is a little over the Champion's (56 to 59), as he comes after: Pelipper 62 (Drizzle), Tentacruel 62, Dhelmise 63 (he jokes about anchors), Walrein 63, Kingdra 64 (Swift Swim)
  and Wailord 65, with two Full Restores. He pays 2,080. He asks first and takes no for an answer. Losing to him is an ordinary loss, and he'll battle again until he's beaten.
- **The window is `Voyage_ShowPassword`** in `src/voyages.c`. It takes a destination in `VAR_0x8006` and reads the password out of `sVoyageDestinations`, so any of the four can be given out
  with it. `.arc` is what it calls the bonus content; without one it uses the destination's name.
- **Deng mentions him** when there's nothing on the ranch that needs doing, until he's beaten.
- **His sprites** are the Sailor's, redrawn by `dev_scripts/trainer_classes/old_sailor/old_sailor.py` into new files. Both passes are in `mockups/phase13_1_sailor.png`, and the window is in
  `phase13_2_window.png`.
- **The debug menu has "Ranch: the old sailor",** which finishes the quests, makes the player Champion and lets him be battled again. Use it on a spare save.

## Risks

- **Save layout.** Once phase 1 is released, the order of crops, goods, seeds and residents is fixed. Add new ones at the
  end only.
- **Market day is crowded.** The built market has eight sellers and three shoppers on the green. The player and follower make 13 of 16, and the
  hiker by the road can make 14. That leaves about two for orders, gifts and the player's own customers, so hide the three shoppers while the pitch is in use.
- **The text box covers the customers** at the player's pitch, which faces down. The camera has to slide down two squares.
- **Sprite palettes.** Only 16 fit on screen, so market people should share palettes.
- **The herd holds players' own Pokémon**, so anything that touches it needs the most testing. Losing one to a bug would be far worse than losing a
  crop. Refuse Pokémon holding mail, and never let the player leave without one that can battle.
- **PC storage is full after this.** The herd leaves 128 bytes, so later features can't use that space.
- **Scizor gates a lot.** Pieces 3 and 4, the ranch and the terraces all wait on it, so the Metal Coat can't be missable: Uncle Seng keeps it until
  the player takes it, and sends off for another for ¥3,000 if it's been used on something else.
- **The ranch makes the project about twice the size.** Finish and tune Part 1 before starting Part 2. Phase 8 depends on
  its store, market and people.
- **The town map is shared work.** The village green's west road is open now, and `town_layouts.py --install` keeps it open.

## Left out

- **Seasons.** An in-game month is 90 hours of play.
- **Crops dying.** It would punish players for going off to play the rest of the game.
- **Walk-in barn and greenhouse.** They work from outside and save two tilesets.
