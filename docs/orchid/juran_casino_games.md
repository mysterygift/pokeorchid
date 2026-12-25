# The Juran City casino: the games, the prizes and the building

Status: **built** (phase T3, 16 December 2026). The story, the casino's rooms and its reopening are phase T2, in `pinestamp_tycoon.md`. This page
covers what the player does once it's open, and the bigger Juran City around it.

## In short

- **Three games:** blackjack, liar's dice and the lucky wheel. They share one screen, built from the slot machine's cabinet so they match the
  slots and roulette.
- **Two windows at the booth:** one sells coins, the other trades coins for Pokémon.
- **An old man** who has lost everything gives the player his Coin Case, the first time they come in after the reopening.
- **A taller, red and gold casino** in a much bigger Juran City, with offices, flats and a side door down an alley.

## Rules all three games share

| | |
|---|---|
| Bets | 10 to 100 coins, in tens |
| When coins are taken | The moment the bet is placed, so switching off never undoes a loss |
| When they're paid | Straight away, in full, whatever the counters on screen are still showing |
| Full Coin Case | Stops at 9,999. The screen says CASE FULL and the rest is lost, as on the slots |
| Fewer than 10 coins | "You don't have enough COINS. Come back with at least 10!" |
| Leaving | B, whenever no bet is on the table |
| Rules page | SELECT, in blackjack and liar's dice. The wheel's odds are always on screen |

Nothing is kept in the save except the coins themselves.

## The games and their odds

Every figure is coins paid back for every 100 bet, over millions of simulated games.

### Blackjack

One player against the dealer, with six decks shuffled for every hand. The dealer stands on every 17. A blackjack pays 3 to 2, a win pays even money and a tie gives
the bet back. The player can double on the first two cards, and split a pair once. Split aces aren't blackjack.

| How the player plays | Back per 100 |
|---|---|
| By the book | 99.6 |
| Like the dealer: draws to 17 | 94.3 |
| Never risks going over | 92.0 |

A blackjack comes up in 4.5% of hands.

### Liar's dice

The player against Mei, the house and Rex, with five dice each under a cup. Each bid says how many of a number are under all the cups, and ones count as anything.
Calling LIAR lifts the cups, and whoever was wrong is out. The last one in takes the pot.

- **Mei** is careful, **the house** plays the odds and **Rex** bluffs. None of them can see under another cup: the code hands them only what a
  player at that seat would know.
- Mei and Rex stand at the two ends of the table on the casino floor. Talk to them and each gives away how they play.
- **The pot pays three and a half bets**, not four. With all four, a very good player would have made coins for ever.

| How the player plays | Back per 100 |
|---|---|
| The best found: reads who bid what | 98.9 |
| Plays like Mei | 94.7 |
| Plays like the house | 94.1 |
| Plays like Rex | 81.1 |
| An ordinary player | 77.1 |
| Bids at random | 21.5 |

The best player found wins 28% of games.

### The lucky wheel

Twenty wedges, each as likely as the next. The result is settled before the wheel moves, and it always stops where it says.

| Pays | Wedges |
|---|---|
| 6 times | 1 |
| 3 times | 1 |
| 2 times | 4 |
| The bet back | 2 |
| Nothing (a Voltorb) | 12 |

It pays back exactly 95 in every 100.

### Changing the odds

The rules are in `src/casino_rules.c`, with no drawing or saving in them. To play them millions of times on a Mac:

```bash
cc -O2 -iquote include -o /tmp/simulate dev_scripts/juran_casino/games/simulate.c && /tmp/simulate
```

The 16 tests are in `test/casino_rules.c`:

```bash
make check TESTS="Casino"
```

## The booth

**Coins** (left window), at Two Island's prices: 50 for ₽1,000, or 500 for ₽10,000. It won't sell a bag that doesn't fit the case.

**Prizes** (right window):

| Pokémon | Level | Coins |
|---|---|---|
| Mr. Mime | 25 | 1,000 |
| Klefki | 25 | 1,500 |
| Morpeko | 25 | 2,000 |
| Togepi | 10 | 3,000 |
| Munchlax | 20 | 4,000 |
| Eevee | 20 | 5,000 |
| Porygon | 25 | 6,500 |
| Dreepy | 30 | 9,999 |

**HM01 Cut** is sold here too, for 1,000 coins, and nowhere else (story plan phase G2). Until the player owns it, the window first asks
"A Pokémon" or "HM01 Cut"; once it's bought, the window goes straight to the Pokémon.

- They can be bought as often as the player likes. Coins are only taken once there's room in the party or a box.
- Eevee was the owner's choice, in place of Gimmighoul.
- Bought outright, Dreepy costs about ₽200,000. Prices are one line each in `data/scripts/juran_casino_games.pory`.

## The old man

The first time the player comes in after the reopening, by either street door, he walks up, says the owner's line, hands over the Coin Case and walks
out for good. `FLAG_RECEIVED_COIN_CASE` remembers it.

- If the player already has a Coin Case, he says they'll be out here next, and leaves.
- If the Key Items pocket is full, he grumbles, leaves, and tries again next time.

## Juran City

- The city is now 76 by 52 cells, with office towers, flats and a plaza in front of the casino.
- The casino is the red and gold design the owner picked. Its sign is a Gimmighoul chest between two rolling dice, with no lettering.
- The staff door is full size, down an alley between the casino and the next tower, with two guards in front until it's opened in the story.
- The casino's and flats' windows light up at night.

**The city has its own tileset**, `gTileset_JuranCity`. It starts as a copy of Tosa Port's with the same numbers for everything that can be seen across a
border, so Route 310 looks the same from both sides. `gTileset_TosaPort` isn't changed.

| | Used | Limit |
|---|---|---|
| Tiles | 478 | 496 (the last 16 are for opening doors) |
| Metatiles | 326 | 512 |
| Palettes | 7 | 7 |

The drawings and the map come from `dev_scripts/juran_city/`: `kit.py`, `casino.py` and `city.py` draw, and `install.py` writes the files.
**`install.py` overwrites the city's map**, so after editing it in Porymap, don't run it again.

## The doors

- **In the street,** both doors open as the player walks in. They're shut blocks in the map, and `JuranCasino_SetCityDoors` swaps in ones that open: the side door
  after the key card, the front after the reopening.
- **Inside,** the two sets of red doors and the vault stand open for good once they're unlocked.
- **The art** is put in by `dev_scripts/juran_casino/open_doors.py`. The casino's and the city's `install.py` write their tilesets without it, so run it again after either.
- **The towns' Centres, Marts, Gyms and houses** use General's doors in a lit palette. `GetLitDoorGraphics` in `src/field_door.c` knows them by their tiles, so a new
  town's tileset needs no entry of its own if it keeps those tiles in palette 11 or 12.

## Where things are

| | |
|---|---|
| Rules | `src/casino_rules.c`, `include/casino_rules.h` |
| The shared screen: text, counters, sprites, way in and out | `src/casino_games.c` |
| The games | `src/blackjack.c`, `src/liars_dice.c`, `src/lucky_wheel.c` |
| Tables, windows, prizes, old man | `data/scripts/juran_casino_games.pory` |
| Pictures | `graphics/casino/`, drawn by `dev_scripts/juran_casino/games/assets.py` |
| Try a game from anywhere | Debug menu, Scripts: "Casino: blackjack", "Casino: liar's dice", "Casino: lucky wheel" |

Adding a fourth game means a `struct CasinoGame` and its states: `src/lucky_wheel.c` is the shortest example.

## What was checked

In the emulator, with the casino reopened:

- **Blackjack:** 13 endings (win, loss, tie, bust, double, split, aces, both kinds of blackjack), coins right every time.
- **Liar's dice:** a full win over all three, and being knocked out.
- **Wheel:** all five results.
- **Coins:** 0, 9, 10, 37, 105 and 9,999. Random button mashing at each table lost no coins and never stuck.
- **Booth:** every price, too little money, too few coins, a full case, a full party and full boxes.
- **City:** every door, the route border both ways, and the lights at night.

Not checked: how the sounds and music balance to the ear, and the games on a real console.
