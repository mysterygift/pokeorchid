# Balance: stats, typing and data

Measured over the Gen 1-3 species, with the current (Gen 9) values the expansion ships. Use the
**median** row as the default. Go towards the edges only with a reason that the design shows (a
glass cannon, a wall, an early-route filler).

## Base stat total (BST) by stage: percentiles 0 / 10 / 25 / 50 / 75 / 90 / 100

| Line, stage | n | BST | catchRate (median) | expYield (median) | Usual growth |
|---|---|---|---|---|---|
| 3-stage, basic | 42 | 195 / 220 / 280 / **300** / 314 / 330 / 395 | 45 (starters, pseudos) or 190-255 | 60 | MEDIUM_SLOW (25), MEDIUM_FAST, SLOW |
| 3-stage, middle | 43 | 205 / 340 / 365 / **405** / 420 / 465 / 515 | 90 (45-120) | 142 | MEDIUM_SLOW |
| 3-stage, final | 38 | 395 / 479 / 490 / **518** / 530 / 600 / 670 | 45 | 250 | MEDIUM_SLOW; SLOW for pseudos |
| 2-stage, basic | 86 | 180 / 237 / 265 / **305** / 330 / 355 / 500 | 190 (45-255) | 61 | MEDIUM_FAST (48), FAST, SLOW |
| 2-stage, final | 84 | 385 / 405 / 440 / **467** / 495 / 510 / 555 | 75 (45-90) | 165 | MEDIUM_FAST (49) |
| Single stage | 71 | 190 / 245 / 377 / **440** / 485 / 525 / 540 | 45 (25-190) | 151 | MEDIUM_FAST, FAST, SLOW |
| Legendary | 21 | 580-680 | 3 | 290-340 | SLOW |

- **expYield** is about BST × 0.20 for a first stage, × 0.35 for a middle or single stage, and
  × 0.48 for a final. `validate.py` checks this.
- **Evolution gain** is +100 to +200 BST per stage.
- **Pseudo-legendary:** 300 → 420 → 600, SLOW growth, catch rate 45, evolves at 30 and 50+.
- **Early route fillers** (the Bidoof / Zigzagoon / Wurmple role): BST 240-290, catch rate 255,
  FAST or MEDIUM_FAST growth, evolving by Lv 15-22.

## Spreading the stats

- **Range** (max − min stat): 21 / 30 / **50** / 70 / 85. The top stat holds 20 / 21 / **23** /
  26 / 30% of the total.
  - Keep the top stat at 30% of the total or less.
  - Keep every stat between 20 and 150; legendaries may exceed 150.
- **Write a one-line role first, then shape the stats to it.**

  | Role | Shape |
  |---|---|
  | Physical sweeper | Atk and Spe high; HP and Def low |
  | Special wall | HP and SpD high; Spe low |
  | Bulky attacker | HP and Atk high; Spe low |

- **Keep the profile through the line.** Each stage roughly scales the same profile. A final may
  push its signature stat a bit further.
- Check against 2-3 vanilla species of a similar role and stage, and **quote them in the design
  notes**. For example: "Atk/Spe like Linoone, a little bulkier".

## Typing

- **Gen 1-3 type frequency** (primary + secondary):

  | Type | Count |
  |---|---|
  | Water | 78 |
  | Normal | 52 |
  | Flying | 50 |
  | Psychic | 43 |
  | Poison | 42 |
  | Grass | 41 |
  | Ground | 37 |
  | Bug | 36 |
  | Rock | 30 |
  | Fire | 28 |
  | Electric | 21 |
  | Fighting | 18 |
  | Ice | 16 |
  | Dark | 16 |
  | Dragon | 13 |
  | Steel | 13 |
  | Ghost | 10 |
  | Fairy | 7 |

  47% of species are dual-typed.
- **Tosa is tropical.** It is rich in Water, Grass and Bug, has a Rock and Fighting quarry
  mountain, a Steel/Electric city and industry, and a Poison and Dark underside. **Tiksi** (the
  post-game north) holds the Ice, Dragon and Ground desert. Prefer combinations that fill a gap in
  the current dex (`tosa_region.md` lists what already lives where).
- **Rookie routes** (Lv 2-10) need Normal, Bug, Flying, Grass and Water. Late routes can carry
  rarer types (Dragon, Steel, Ghost, Ice).

## Abilities

- Give a slot 1 ability, optionally a slot 2, and a hidden ability. Use real ability constants
  (`ABILITY_*`), choosing ones that fit the concept. For example: a desert lizard gets
  Sand Veil / Sand Rush, and a farm animal gets Thick Fat / Sap Sipper.
- The line keeps its abilities as it evolves, unless the concept changes.
- Avoid handing out Huge Power, Speed Boost, Wonder Guard, Moody, Arena Trap or Shadow Tag.

## Evolution levels in Tosa

The wild level bands come from `dev_scripts/orchid_encounters/README.md`:

| Area | Wild levels |
|---|---|
| Starting routes | 2-10 |
| Mid routes (Route 302-307, Mt. Batok) | 11-22 |
| Late (Routes 308-310, east reserves) | 20-35 |
| Victory road (Challenger's Trail) | 44-54 |
| Tiksi | 50-65 |

- A species met in the wild should evolve **above** its own band.
- A second stage should show up wild a few levels after that, if at all.
- **Usual levels:**
  - Basics evolve at 14-22.
  - Middles at 30-40.
  - Pseudos at 30 / 50+.
  - Use an item (stone) or friendship for the cute lines.

## Data fields (`Design.meta` → `species.json`)

```python
d.meta = {
  "name": "Pebblit",                 # max 12 chars
  "category": "Pebble",              # max 11 chars, the "___ Pokémon"
  "types": ["ROCK", "BUG"],
  "abilities": ["STURDY", "SHED_SKIN", "WEAK_ARMOR"],   # slot1, slot2 (or "NONE"), hidden
  "stats": {"hp": 45, "atk": 60, "def": 75, "spa": 25, "spd": 40, "spe": 35},
  "chain": 3, "stage": 0,            # 3-stage line, first stage
  "evolves": {"to": "Bouldark", "level": 20},
  "catchRate": 190, "expYield": 58, "growthRate": "MEDIUM_SLOW",
  "eggGroups": ["MINERAL", "BUG"], "genderFemale": 50,  # or -1 for genderless
  "eggCycles": 20,
  "height": 4, "weight": 210,        # decimetres, hectograms (vanilla units)
  "bodyColor": "GRAY",
  "dex": "It curls into a ball that looks just like\na quarry pebble. Miners on Mt. Batok have\ncarted off sleeping ones by mistake.\nIt is unbothered by the trip.",
  "biome": "cave", "maps": ["MtBatok_1F", "MtBatok_2F"], "levels": [12, 17],
  "role": "early defensive wall; Rock/Bug for the quarry",
  "frontAnim": "ANIM_V_SQUISH_AND_BOUNCE", "backAnim": "BACK_ANIM_V_SHAKE",
  "levelUp": [[1, "TACKLE"], [1, "DEFENSE_CURL"], [5, "ROCK_THROW"], ...],
  "eggMoves": ["..."],
  "cry": "CRY_GEODUDE",              # borrowed until a custom cry is made
}
```

**Dex text** is at most 4 lines of 42 characters each, in vanilla voice: one observable behaviour
plus one memorable fact, often tied to people or a place in Tosa.

- **Height** is in decimetres: 4 = 0.4 m.
- **Weight** is in hectograms: 210 = 21.0 kg.
