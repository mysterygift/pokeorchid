# Sevii: the longer sea routes

Status: **approved by the owner and built (25 December 2026).** The six maps are installed and proved in the emulator, and the branch has gone to dev-merger. The owner hasn't played them, and battle difficulty is untested. The overview and sheets below are what was built.

The owner's words, 25 December 2026:

> "go through the inter-island routes and add more small islands to break up the sea routes, some smaller forests/passes, some shallower areas where players can walk (you can pull these tiles and meta tiles from the sea routes in base pokeemerald and give them more complicated shapes to give the sense of a longer journey as the length of the existing routes does not match the distance travelled on the world map for sevii"

## What the owner decided

On the first mockups:

| They said | What it changed |
|---|---|
| "just stagger the rock boarders for these proposed new routes but looks good to me" | The sides that lead nowhere are closed by lines of rock that step in and out |
| "sea map borderes should be staggered small rocks not mountain tiles!" | Those lines are the small sea rocks (`0x175`), with a reef (`0x150`) now and then, never cliff |
| "C and D should get a second map yes" | C and D are two maps each: `SeviiSeaRouteC2` and `SeviiSeaRouteD2` |
| "2 - no add 6 per route" | Six new Trainers on each of the six maps: 36 |
| "3 wild Pokémon should be firmly kanto/johto as it's sevii." | Every new table is national dex 1 to 251 |
| "4 dive spots should have their own dive spots as well" | Each map's new water has two dark patches, with a cave of sea floor under them and an item at the end |
| "those parasols are way too big", "you can probably shirnk all those new tiles down by half" | The owner's sheet pieces go in at half size |
| "pine trees look naff ignore them and don't include the seaboats" | No pines and no sailboats |
| "i like the rocks and kelp int he water but the rest of the base emerald tiles look better for underwater" | Sea floors are Emerald's own, with sheet 2's rocks and kelp on them |

## The mockups

They're in `dev_scripts/sevii_sea_routes/mockups/` and are drawn by `compose.py`. The routes are drawn by `routes.py`, with the pieces in `land.py`.

| File | What it shows |
|---|---|
| `overview.png` | All six maps at 1x, today beside proposed. C's and D's two maps sit side by side as they join |
| `route_a.png`, `route_b.png`, `route_c.png`, `route_c2.png`, `route_d2.png`, `route_d.png` | Each map at 3x: today (for the four that exist), proposed with the player, Trainers, items and the owner's pieces, the dive spots outlined in green, the sea floor underneath at 2x, notes, joins, a walking check and the wild Pokémon |
| `supplied_pieces.png` | Every piece cut from the owner's sheets, as cut and at half size on vanilla Emerald colours |
| `underwater_sample.png` | The sea floor under A today, and with sheet 2's rocks and kelp on it |

The way across uses tiles the game already has: General's sea, shallows, sand, cliffs, trees and rocks, laid as Emerald's Routes 128 to 134 and Sevii's own land maps lay them (`land.py` explains how). The owner's pieces are the only new art.

## Lengths against the region map

On FireRed's Sevii maps, one square of the region map is 24 map squares across and 20 down. "Crossing" is the shortest swim and walk from one join to the other, measured on the map.

| Route | Between | Distance at 24 by 20 | Today: size, crossing | Proposed: maps, crossing | Share | Size limit, (w+15)(h+14) ≤ 10,240 |
|---|---|---|---|---|---|---|
| A | One Island (Kindle Road) and Two Island | 168 | 40 × 17, 39 | 144 × 30, **156** | 93% | 6,996 |
| B | Two Island and Three Isle Port | 156 | 36 × 22, 35 | 84 × 64, **125** | 80% | 7,722 |
| C | Four Island and Five Island | 432 | 40 × 24, 37 | 100 × 72 and 100 × 72, **134 + 123 = 257** | 59% | 9,890 each |
| D | Seven Island and Six Island | 284 | 40 × 54, 41 | 120 × 54 and 120 × 54, **142 + 128 = 270** | 95% | 9,180 each |

C comes out at 59%, a little under the 65% first guessed. Its second map has two long reef lines to swim round and the Twin Isles to cross, but C's leg on the region map is very long. D comes out higher than guessed.

**The region map:** the cursor follows each strait's list of squares by how far along the map the player is (`region_map.c`, the `MAPSEC_*_STRAIT` cases). With two maps in one strait, each map takes its share of the list by crossing: C's first map the first 52% and its second the rest; D's first map (D2, from Seven Island) the first 53% and D the rest.

## How each map is built

**S7's map is kept whole**, with its sandbars, reefs, dive spots, the lagoon you can only dive into, its Trainers and its items. It's pasted in at the end that joins the first island, so that join and the sea floor under it stay where they are.

**The sides that lead nowhere are closed by small rocks**, one every two squares along the edge, each at most one square further in or out than the last, so they step in and out with no way between them. Where an open stretch of edge is left, a rock is set on the edge itself (`routes.build`). Where two of the new maps meet, only one side has the line (C's east edge and D2's east edge), so the seam isn't doubled. Where land runs off the top of a map, the bottoms of trees stand along the edge, as FRLG closes a coast.

### A: One Island to Two Island, 40 × 17 becomes 144 × 30

- **S7's map** at 0, 0, with a gap in its southern reefs (x 22 to 33).
- **Driftwood Key:** grass on cliffs, a beach facing north with two parasols and a palm, a small wood and tall grass.
- **The tide flats:** twenty squares of shallows to wade, sand and rock standing in them, and two channels to swim.
- **Gull Isle:** in at the west beach, tall grass between two woods, and steps down to the east beach. Palms on both beaches.
- **The reef garden:** rock islets in a loose ring, with a dark patch in the calm middle.
- **Two Island's shallows:** a long sandbar, and an islet with one tree.
- **Dive spots:** the reef garden's calm (a cave east to an item), and the water north of Gull Isle.
- **Joins:** Kindle Road on the west and Two Island on the east, rows 0 to 16. Neither offset changes.

### B: Two Island to Three Isle Port, 36 × 22 becomes 84 × 64

- **S7's map** at 0, 0. Its east edge, which was the port, opens.
- **Two Island's rock runs on east,** then a grass shelf with a wood, round trees and steps down to a beach.
- **The channel under the cliffs**, with shallows and rock along the foot.
- **Kin Isle**, a big island with a rock line between it and the map's west and south edges: three woods, tall grass, two beaches on the channel, steps to the south and boulders on its shore.
- **The turn south** between rock islets and spires, with a dark patch.
- **The flats before the port:** shallows, a sandbar and a rock, with a dark patch to the west.
- **Joins:** Two Island on top, x 0 to 45, offset -2 as today. **Three Isle Port moves to the east edge, rows 44 to 63:** B's offset 2 becomes 44, and the port's -2 becomes -44.

### C: Four Island towards Five Island, first map, 40 × 24 becomes 100 × 72

- **S7's map** at 0, 0. Its east edge (which was Five Island) and a gap in its south reefs open. Its dark patch by the old east edge stays.
- **Past Four Island**, a grass shelf along the top with two woods and a beach.
- **The long sand spit:** wide shallows to walk most of the way east, with a green parasol on it.
- **Hoppip Isle**, a meadow on cliffs: palms, round trees, tall grass and two small woods.
- **The long reach:** small islets and a curve of reefs, with two dark patches joined by a cave.
- **The flats:** braided shallows, then the way on east.
- **Joins:** Four Island on top, x 0 to 37, offset -10 as today. **C's second map on the east, rows 44 to 65, offset 0.** Five Island no longer joins C.

### C2: C's second map, on to Five Island, 100 × 72 (new)

- **The wades:** braided shallows with sandbars and rock in them.
- **The Twin Isles:** two islets on cliffs a channel apart. Each has a wood, and the beaches have a palm, round trees, boulders and a parasol.
- **The kelp reach:** two dark patches with a cave between them and an item at its end.
- **Gannet Rocks** to the north-west: a ring of rock islets round a shallow with a sandbar.
- **Two long reef lines:** one up the channel between the Twin Isles, and one down from the north before Five Island. You swim round the second's foot and up under Five's cliffs.
- **Five's rocks:** islets and spires, and a sandbar in shallows by Five Island.
- **Joins:** C on the west, rows 44 to 65, offset 0. **Five Island on the east, rows 20 to 37:** C2's offset is 20 and Five's own -20, since Five's join moves from C to C2. S7's last four columns of C come with it, so Five Island meets the water it meets today.

### D2: D's first map, from Seven Island, 120 × 54 (new)

- **Seven's lee:** shallows and a sandbar off Seven Island.
- **Tern Isle:** grass on cliffs, a wood along the north, tall grass, beaches west and south, a palm, a round tree and boulders.
- **The skerries:** rock in shallows south of Tern Isle, with islets and spires.
- **The sound:** three reef lines to swim round, and two dark patches with caves under them.
- **The driftwood flats:** wide shallows, a sandbar, and an islet with one tree.
- **Joins:** **Seven Island on the west, offset -6, as D has it today.** Seven's join moves from D to D2, and S7's first three columns of D come with it. D on the east, rows 10 to 43, offset 0.

### D: on to Six Island, 40 × 54 becomes 120 × 54

- **S7's map moves 80 squares east, untouched:** the trench, the lagoon, Thalassa's sandbar, Whirl Sea's gap and Six Island's join.
- **Rookery Rocks**, then **Raven Isle** (a dark wood with round trees, and boulders on its east beach), **the slack water** and **the narrows**.
- **Dive spots:** by Rookery Rocks (a cave to an item), and east of Raven Isle.
- **Joins:** D2 on the west, rows 10 to 43, offset 0. Six Island on the east, offset -22 as today. **Whirl Sea's offset on D goes from 0 to 80**, and D's on Whirl Sea from 0 to -80.

### The sea floors

Each map has a sea floor the same size: `Underwater_SeviiSeaRouteA` to `D` grow, and `Underwater_SeviiSeaRouteC2` and `D2` are new. They use Emerald's Underwater tiles, laid by S7's own `sea_maps.under`:

- S7's floor is pasted where its water went. On D that's 80 squares east, with the trench's items, the boulder at (84, 5), the cave mouth at (84, 4) and the warp back from `Underwater_SovalTrench`.
- Under every new dark patch is a cave you can swim, lit where you can come up and dark everywhere else.
- Sheet 2's rocks and kelp stand on the open floor of the new caves.

`routes.check_floor` proves on every map that each dark patch has floor under it, that you can only come up under dark water, and that no floor is cut off. All six pass.

### Trainers and items

S7's Trainers and items keep their places (moved 80 squares east on D).

**New, ringed in gold on the sheets:** six Trainers and two items on each map, and one item on each map's new sea floor.

| Map | Trainers | Items |
|---|---|---|
| A | Picnicker on Driftwood Key, Bug Catcher in Gull Isle's grass, Swimmer on the tide flats, Tuber on the Two Island sandbar, Swimmer in the reef garden, Fisherman on Gull Isle's beach | Big Pearl, Miracle Seed; on the floor, a Star Piece |
| B | Hiker and Picnicker on Kin Isle, Swimmers in the channel and at the turn, Swimmer by the islets, Fisherman on the port flats | Hard Stone, Max Revive; on the floor, a Big Pearl |
| C | Picnicker and Hiker on Hoppip Isle, Fisherman on the sand spit, Swimmers in the reach and on the flats, Tuber on the flats | Sun Stone, Leaf Stone; on the floor, a Heart Scale |
| C2 | Tuber on the wades, Picnicker and Bug Catcher on the Twin Isles, Fisherman on a beach, Swimmers in the kelp reach and by Five's rocks | King's Rock, Silver Powder; on the floor, Mystic Water |
| D2 | Swimmer and Tuber in Seven's lee, Picnicker and Hiker on Tern Isle, Swimmer in the sound, Fisherman on the driftwood flats | Sharp Beak, Nugget; on the floor, a Dragon Scale |
| D | Black Belt and Hiker on Raven Isle, Swimmers at Rookery Rocks, on the slack water and by Raven Isle, Fisherman on Raven Isle's beach | Dusk Stone, Black Glasses; on the floor, a PP Up |

B's Max Revive and D's Black Glasses each stand on a small sandbar of their own, so they can be picked up on foot.

They're Lv. 58 to 64, as S7's are, and their teams are Kanto and Johto Pokémon only. Three names were already taken by other Trainers, so the new ones are Hamish, Bonnie and Brennan. The Trainers speak in Sevii's voice: happy, welcoming and plain, with nobody saying "Outsider".

**What they took, counted with the checkers on 25 December 2026:**

| What | Taken | Free before | Free after | Checker |
|---|---|---|---|---|
| Trainer slots | 36, from the middle of Sevii's list (below 600) | 237 marked `// FREE` | 201 | `dev_scripts/trainer_slots/check_free.py` |
| Item-ball flags | 18, each renamed with `// Sevii (was ...)` | 120 | 102 | `dev_scripts/flag_slots/check_free.py` |
| Story or hide flags | 0 | 165 story, 88 hide | the same | the same |

### Wild Pokémon

Every new table is Kanto and Johto only (national dex 1 to 251). The full tables, with rates, are on each sheet.

| Map | Tall grass (new) | Surfing (replaces all-Tentacruel) | Fishing | Under the sea |
|---|---|---|---|---|
| A | Fearow, Persian, Tangela, Exeggcute, Pidgeot, Dodrio; rarer Exeggutor, Farfetch'd, Chansey, Kangaskhan, Tauros, Snorlax | Tentacruel, Mantine, Dewgong, Lapras, Starmie | as today | Luvdisc, Corsola, Qwilfish, Mantyke, Mantine |
| B | the Nidoran families, Pidgeot, Marowak, Sandslash, Dodrio; rarer Rhyhorn, Primeape, Rhydon, Skarmory | Tentacruel, Golduck, Seaking, Quagsire, Lapras | A's (B has none) | Clamperl, Shellder, Lanturn, Octillery, Huntail |
| C | Skiploom, Gloom, Sunflora, Jumpluff, Butterfree, Venomoth; rarer Ledian, Ariados, Bellossom, Vileplume, Yanma, Parasect | Tentacruel, Skiploom, Golduck, Azumarill, Politoed | as today | Staryu, Seadra, Starmie, Cloyster, Gorebyss |
| C2 | Weepinbell, Ledian, Girafarig, Stantler, Venomoth, Fearow; rarer Victreebel, Ariados, Scyther, Pinsir, Heracross, Snorlax | Tentacruel, Golduck, Azumarill, Quagsire, Lapras | C's | new: Kingler, Seaking, Slowking; rarer Kabutops, Dragonair |
| D2 | Fearow, Xatu, Pidgeot, Gligar, Dodrio, Skarmory; rarer Tauros, Miltank, Kangaskhan, Ursaring, Aerodactyl, Snorlax | Tentacruel, Lanturn, Dewgong, Mantine, Lapras | D's | new: Poliwrath, Slowbro, Azumarill; rarer Gyarados, Lapras |
| D | Murkrow, Noctowl, Misdreavus, Houndour, Sneasel, Golbat; rarer Haunter, Persian, Houndoom, Hypno, Crobat, Gengar | Tentacruel, Lanturn, Mantine, Dewgong, Kingdra | as today | Tentacruel, Dewgong, Relicanth, Omastar, Kingdra |

The shallows have no Pokémon of their own: wading never starts a battle in Gen 3.

**The sea floors:** the owner told the Sevii coordinator that the existing species are fine, and asked that the old and new be mixed "to get a broader split of pokemon, just make it so that there are different underwater dive tables on different routes to encourage players to dive between different islands". The coordinator set A to D's dive tables that way (dev 7dd17be1ef), so they mix S7's species with others. C2 and D2's new floors follow the same idea: Kanto and Johto only, with no species found under any other route. The levels and the rate of 4 are unchanged.

S7's surface tables are all Kanto and Johto: Tentacruel, Skiploom, Magikarp, Seadra, Kingler, Shellder, Gyarados, Slowbro, Poliwhirl, Seaking, Golduck and Qwilfish.

## Pieces from the owner's sheets

The owner's three sheets are in `dev_scripts/supplied_art/sevii_tilesets_2026-12-25/`. `supplied.py` does three things:

- It cuts pieces from the sheets with the pixels as they are, and treats the sheets' pure white as see-through.
- It halves them, as the owner asked. Each 2 by 2 block of pixels becomes its commonest colour, and the darker colour wins a tie so outlines survive.
- It moves each piece's colours one to one onto colours from vanilla Emerald's palettes, with no light and dark colours swapped.

| Map | Pieces (half size) |
|---|---|
| A | `parasol_blue`, `parasol_red` and `palm` on Driftwood Key; `palm_sand` on the tide flats and Gull Isle |
| B | `tree_pair` and `tree_small` on the shelf and the channel beach; `boulders` on Kin Isle |
| C | `palm`, `palm_sand` and `tree_pair` on Hoppip Isle; `parasol_green` on the beach past Four Island |
| C2 | `palm_sand`, `tree_pair`, `boulders` and `parasol_red` on the Twin Isles |
| D2 | `tree_small`, `boulders` and `palm_sand` on Tern Isle |
| D | `boulders` on Raven Isle's east beach |
| Under the sea | `kelp` and `reef_rocks` on the new caves' floors |

**Not used:**

- the pines and sailboats, by the owner's choice;
- sheet 2's sea-floor sand, because the owner prefers Emerald's;
- `canopy`, which has one colour too many for a palette;
- `weed_shallows`, whose flat teal sits badly against Emerald's shallows;
- `sea_weeds`, whose light and dark colours swap on every Underwater colour they could take;
- the cliff mounds, which are drawn from above;
- the town pieces.

**Installing them:** the sea routes use no Sevii Islands secondary tiles of their own, only General's. So the pieces go into a small secondary tileset of their own, `gTileset_SeviiSea`, which the six maps switch to. It has four palettes in slots 6 to 9 (palms, parasols, round trees and boulders), and each piece's cells are drawn over the plain grass or sand it stands on (`install.lay_pieces`; a ground with two layers is merged into one first).

**The islands' edges:** the game draws the strip of a joined map you can see across a join with the *current* map's tilesets. Two, Four and Seven Island have 17 Sevii Islands squares within 8 squares of their joins to the routes, so those squares go into `gTileset_SeviiSea` at the same numbers, with their tiles and Sevii Islands' palette 10, and the pieces are numbered round them (`install.keep_island_edges`). That makes the set 506 metatiles long (most of them blank) with 91 tiles. Without it, the islands' edges would show the pieces' art seen from the route.

**The sea floor's kelp and rocks** go in the Underwater set's blank, unused slots: 5 metatiles and 20 tiles, with palette 12. The slots 496 to 499 are never used, because the seaweed animation writes there. `data/tilesets/secondary/underwater/sevii_sea_routes.json` records the set's old length and the slots taken, so a rerun undoes them first.

Nothing that other sessions use changes.

## Checks (done 25 December 2026)

- **Map files are edited only by script.** Run `rm build/emerald/data/maps.o` before `make` after any `map.bin` edit. Nothing is closed in Porymap.
- **The headless emulator (`dev_scripts/mgba_headless/`) proves, on each map:**
  - it can be crossed both ways;
  - every dive spot comes back up, D's trench and cave mouth included;
  - nobody can get stuck in the shallows;
  - the joins line up: Five Island, Seven Island, Three Isle Port and Whirl Sea, plus C to C2 and D2 to D.
- **Then both checkers and a clean build.** The tested commit goes to the dev-merger session.

**Results:** all of the above passed.
- The emulator run used a scratch test build that allows Surf and Dive without a party move, with no Trainer sight and no wild battles.
- It crossed every route through every join, out and back, in both directions, and dived and surfaced at every dive area.
- S7's sealed lagoons on A, B, C and D were reached from below and left again.
- D's cave mouth leads into Soval Trench, and Down on the trench's arrow warp comes back. The story boulder shuts the mouth until `FLAG_SEVII_TRENCH_OPEN` is set.
- `no_traps.py` shows every state reached from a join can get back to one.
- Both `check_free.py` exit 0, and a clean build passes.

## Working round other sessions

- **Eight Island** goes east of Six Island. D keeps Six Island's join and its own east end exactly as they are, and Water Path isn't touched. The sea around Six Island uses none of the owner's pieces.
- **The Sevii coordinator** (`local_457d1501-5ba5-499c-878d-49972aaff2ea`) has the offset list, and is told when the joins are written. What moves:
  - Three Isle Port: B's offset goes from 2 to 44.
  - Five Island: its join moves from C to C2, at offset 20.
  - Seven Island: its join moves from D to D2, at offset -6.
  - Whirl Sea: D's offset goes from 0 to 80.
  - Two new joins, C to C2 and D2 to D, both at offset 0.
