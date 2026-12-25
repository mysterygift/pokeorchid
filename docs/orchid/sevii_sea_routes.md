# Sevii: the longer sea routes

Status: **mockups for the owner (25 December 2026).** Nothing is built yet. It gets built only once the owner has answered the questions at the end.

The owner's words, 25 December 2026:

> "go through the inter-island routes and add more small islands to break up the sea routes, some smaller forests/passes, some shallower areas where players can walk (you can pull these tiles and meta tiles from the sea routes in base pokeemerald and give them more complicated shapes to give the sense of a longer journey as the length of the existing routes does not match the distance travelled on the world map for sevii"

## The mockups

They're in `dev_scripts/sevii_sea_routes/mockups/` and are drawn by `compose.py`. The routes themselves are drawn by `routes.py`, which uses the pieces in `land.py`.

| File | What it shows |
|---|---|
| `overview.png` | All four routes at 1x: today on the left, proposed on the right |
| `route_a.png` to `route_d.png` | Each route at 3x: today, then proposed with the player, Trainers and items, numbered notes, the joins, a walking check and the wild Pokémon. Pieces from the owner's sheets are boxed in blue |
| `supplied_pieces.png` | Every piece cut from the owner's sheets, as cut and on vanilla Emerald colours, at 3x. Drawn by `supplied.py` |
| `underwater_sample.png` | The sea floor under A today, and the same floor with sheet 2's sand, rocks and kelp, at 3x |

**There are no new tiles.** Every square is one that the game already has:

- **Sea pieces from S7:** sandbars in their shallows, reefs, rock spires, rock islets and dive spots.
- **Walkable shallows of any shape:** General's `0x19E` with its edges, as on Emerald's Routes 128 to 134.
- **Rock standing in shallows:** `0x157`, `0x15E`, `0x166` and the rest, laid as Route 128 lays them.
- **Grass islets on cliffs, with beaches, tall grass, the big round trees, woods and the white steps:** all laid as Sevii's own land maps lay them. The cliff faces, the shadow they throw on the water and the sand running into the sea are copied square by square from Treasure Beach, Kindle Road, Outcast Island, Water Path, Green Path, Cape Brink, Memorial Pillar, the Meadow, Ruin Valley and the Water Labyrinth. `land.py` explains how.

Because nothing is new, there's no V1 or V2 pass to show.

## Pieces from the owner's sheets

The owner sent three sheets (`dev_scripts/supplied_art/sevii_tilesets_2026-12-25/`) for use around Sevii and under the sea. `supplied.py` cuts pieces from them with the pixels as they are, and treats the sheets' pure white as see-through. Each piece's colours then move one to one onto colours from vanilla Emerald's outdoor tileset palettes, or the Underwater set's for the sea-floor pieces, with no light and dark colours swapped, so the shading is untouched. The mockups show them on top of the vanilla sea-route tiles, boxed in blue. Each needs a palette slot of its own when it's installed, since no single palette the routes load holds its colours. That's still to be worked out.

| Route | Pieces | Where |
|---|---|---|
| A | `palm`, `parasol_blue`, `parasol_red` | Driftwood Key's beach, by the picnicker |
| A | `palm_sand` (twice) | On the tide flats' sandbar and Gull Isle's beach |
| A | `sailboat` | Moored off the Two Island sandbar |
| B | `tree_pair`, `tree_small` (twice) | On the shelf under Two Island's cliffs and the channel beach |
| B | `boulders` | On Kin Isle's south shore |
| C | `palm`, `palm_sand`, `tree_pair` | On Hoppip Isle: its beaches and in the tall grass |
| C | `parasol_green` | On the sand spit |
| C | `sailboat` | Moored on the reach before Five Island |
| D | `pine_dark` (twice) | On Raven Isle's north knoll |
| D | `pine` | On Raven Isle's west shore |
| D | `boulders` | On Raven Isle's east beach, facing Rookery Rocks |
| Under the sea | `seafloor`, `reef_rocks`, `kelp` | `underwater_sample.png` only: for new dive spots, if the owner wants them (question 4) |

**Not used, and why:**

- `canopy`, the wood seen from above, has 16 colours, one more than a palette holds.
- `weed_shallows` is flat teal, and sits badly on Emerald's grey-blue shallows.
- `sea_weeds` swap light and dark on every Underwater colour they could take.
- The green and red cliff mounds are drawn from above, and don't meet the FRLG cliff faces the islets use.
- The town pieces belong to towns, not to the sea routes.

**Things for the owner to look at:**

- The pieces have **dark navy outlines** (palms, parasols, sailboat and boulders). Gen 3 outdoor tiles don't, and the house rule is no black outlines. Navy isn't black, but next to Emerald's tiles it reads as a hard line. They're shown as they are, since the rule is to use supplied art as is.
- The sheet's **sea-floor sand is pale and cool** beside Emerald's purple sea floor (`underwater_sample.png`). The rock walls stay vanilla because the sheet has none that meet them.

## Lengths against the region map

On FireRed's Sevii maps, one square of the region map is 24 map squares across and 20 down. Kindle Road, Bond Bridge, Water Path, Tanoby Ruins and the rest all fit that. The four straits on Orchid's region map are lists of squares in `src/data/region_map/orchid_map_v2_voyages.h`.

"Crossing" below is the shortest swim and walk from one island's join to the other's, measured on the map.

| Route | Between | Region-map squares | Distance at 24 by 20 | Today: size, crossing | Proposed: size, crossing | Share of the region map | Size limit, (w+15)(h+14) ≤ 10,240 |
|---|---|---|---|---|---|---|---|
| A | One Island (Kindle Road) and Two Island | 7 across | 168 | 40 × 17, 39 | **144 × 30, 156** | 93% | 6,996 |
| B | Two Island and Three Isle Port | 4 across, 3 down | 156 | 36 × 22, 35 | **84 × 64, 125** | 80% | 7,722 |
| C | Four Island and Five Island | 6 across, 7 down, 6 across | 432 | 40 × 24, 37 | **100 × 72, 140** | 32% | 9,890 |
| D | Seven Island and Six Island | 1 up, 11 across | 284 | 40 × 54, 41 | **120 × 54, 135** | 48% | 9,180 |

**A and B now match the region map.** C and D are as big as one map can be, given how wide the sea already has to be (C is 72 tall, and D's trench is 54 tall). To get closer, each would need a second map. That's question 1.

**The region map needs no change.** The cursor already follows each strait's list of squares by how far along the map the player is (`region_map.c`, the `MAPSEC_*_STRAIT` cases). It works out that share from the map's own width and height, so a bigger map simply spreads the same squares out.

## How each route is built

**S7's map is kept whole**, with its sandbars, reefs, dive spots, the lagoon you can only dive into, its Trainers and its items. It's pasted in at the end that joins the first island, so that join and the sea floor under it stay where they are. The new water is drawn beyond it.

**The sides that lead nowhere stay closed**, with S7's lines of reefs and spires, or with cliffs where an island's coast runs on.

### A: One Island to Two Island, 40 × 17 becomes 144 × 30

- **S7's map** sits at the west end, at 0, 0. A gap is opened in its southern reefs (x 22 to 33).
- **Driftwood Key** lies under it: grass on cliffs, a beach facing north, a small wood and tall grass.
- **The tide flats** follow: shallows you can wade through for twenty squares, sand and rock standing in them, and two channels that have to be swum.
- **Gull Isle.** Land on the west beach, walk through the tall grass between two woods, and take the steps down to the east beach. Or swim round by the north.
- **The reef garden:** small rock islets in a loose ring, with spires between them.
- **Two Island's shallows:** a long sandbar to land on, and an islet with one tree.
- **Joins:**
  - Kindle Road joins the west edge at rows 0 to 16, and Two Island joins the east edge at rows 0 to 16.
  - Neither offset changes.
  - S7's last four columns are copied to the east edge, so the join with Two Island looks the same as it does today.

### B: Two Island to Three Isle Port, 36 × 22 becomes 84 × 64

- **S7's map** sits at 0, 0, under Two Island. Its east edge, which used to be the port, opens onto the new water.
- **Two Island's rock runs on east,** then a grass shelf with a wood and steps down to a beach.
- **The channel under the cliffs** has shallows along the foot of the rock, with rock standing in them.
- **Kin Isle** is the big island to the south-west: three woods with tall grass between them, two beaches facing the channel, and steps down to the south.
- **The turn south** winds between rock islets and spires.
- **The flats before the port:** a wide shallow with a sandbar and a rock in it.
- **Joins:**
  - Two Island stays on top at x 0 to 45, with its offset of -2.
  - **Three Isle Port moves to the east edge, rows 44 to 63.** B's offset goes from 2 to 44, and the port's from -2 to -44.
  - S7's last four columns, cliffs included, are copied to that edge, so the port meets the same water and rock it meets today.

### C: Four Island to Five Island, 40 × 24 becomes 100 × 72

- **S7's map** sits at 0, 0, under Four Island. Its east edge, which used to be Five Island, opens, and so does a gap in its southern reefs (x 26 to 35).
- **Past Four Island the top is a coast of its own:** a grass shelf with two woods, tall grass, one tree and a beach to land on.
- **The long sand spit** curves through wide shallows, so you can walk most of the way east.
- **Hoppip Isle** is a meadow on cliffs to the south-west: tall grass round two small woods, beaches on the north and the east, and steps down to the south.
- **The long reach south** is open water, with small islets and a curve of reefs.
- **The flats off Five Island** are braided shallows to walk, with channels between them to swim.
- **Joins:**
  - Four Island stays on top at x 0 to 37, with its offset of -10.
  - **Five Island moves to the east edge, rows 52 to 71.** C's offset goes from 6 to 52, and Five Island's from -6 to -52.
  - S7's last four columns are copied to that edge, so Five Island meets the same water it meets today.

### D: Seven Island to Six Island, 40 × 54 becomes 120 × 54

- **S7's map moves 80 squares east, untouched.**
  - It keeps the trench, the lagoon, Thalassa's sandbar, Whirl Sea's gap (now at x 98 to 103) and Six Island's join.
  - Only its west reef line opens, at rows 0 to 13, where Seven Island used to be.
- **Rookery Rocks:** dark rock islets and spires off Seven Island.
- **Raven Isle** is a dark wood on a high islet, with one way through it, tall grass in the clearing and steps down to the east beach.
- **The slack water:** shallows strung along the south, with a sandbar and rock standing in them.
- **The narrows:** two reef lines that leave one gap to swim before S7's water.
- **Joins:**
  - Seven Island stays on the west, with its offset of -6. S7's first three columns are copied there.
  - Six Island stays on the east, with its offset of -22.
  - **Whirl Sea's offset on D goes from 0 to 80,** and D's on Whirl Sea from 0 to -80.

### The sea floors

`Underwater_SeviiSeaRouteA` to `D` grow to the same size as the maps above them. They're filled with S7's plain sea-floor rock (`0x213`), with S7's floor pasted at the same place as S7's surface.

- **On D everything moves 80 squares east:**
  - the trench;
  - its items;
  - the boulder, which goes from (4, 5) to (84, 5);
  - the cave mouth into Soval Trench, from (4, 4) to (84, 4);
  - the warp back out of `Underwater_SovalTrench`.
- **No new dive spots.** Every dark patch on the new water would need sea floor under it, so the new water has none. Question 4 asks whether there should be some.

### Trainers and items

S7's Trainers and items keep their places on A, B and C, because S7's map isn't moved there. On D they move 80 squares east with it.

**New, ringed in gold on the mockups (Lv. 58 to 64, as S7's are):**

| Route | Trainers | Items |
|---|---|---|
| A | Picnicker on Driftwood Key, Bug Catcher in Gull Isle's grass, Swimmer on the tide flats, Tuber on the Two Island sandbar | Gull Isle: Big Pearl. Driftwood Key: Miracle Seed |
| B | Hiker on Kin Isle, Swimmer in the channel, Swimmer at the turn, Fisherman on the port flats | Kin Isle: Hard Stone. By the port: Max Revive |
| C | Picnicker on Hoppip Isle, Fisherman on the sand spit, Swimmer in the reach, Tuber on Five Island's flats | Hoppip Isle: Sun Stone. Four Island's shelf: Big Pearl |
| D | Black Belt on Raven Isle, Swimmer at Rookery Rocks, Swimmer on the slack water, Fisherman on Raven Isle's beach | Raven Isle: Dusk Stone. Rookery Rocks: Black Glasses |

**What that needs, counted with the checkers on 25 December 2026:**

| What | Needed | Free | Checker |
|---|---|---|---|
| Trainer slots | 16 | 241 marked `// FREE`, 188 of them below 600 (Sevii stays below 600; the water plant has 600 and up) | `python3 dev_scripts/trainer_slots/check_free.py` exits 0 |
| Item-ball flags | 8 | 120 | `python3 dev_scripts/flag_slots/check_free.py` exits 0 |
| Story or hide flags | 0 | 166 story, 88 hide | the same |
| Hidden items | 0 (S7 has none on these routes) | none marked FREE in the hidden-item range | if any are wanted, the FREE hide flags from 0x2D3 lie inside the window hidden items can use (0x1F4 to 0x2F3) |

The Trainers speak in Sevii's voice: happy, welcoming and plain, with nobody saying "Outsider". Their lines are written when the owner says yes to the Trainers.

### Wild Pokémon

The tables are on each sheet, with today's beside the proposed ones.

- **Tall grass on the new islets:** a new land table for each route, at Sevii's levels.
  - A is the holiday coast: Fearow, Persian, Tangela, Exeggcute and Pelipper.
  - B is rock and cliffs: the Nidoran families, Pidgeot, Marowak and Sandslash.
  - C is Memorial Pillar's meadows: Skiploom, Jumpluff, Gloom, Sunflora and the bugs.
  - D is the dark wood: Murkrow, Noctowl, Misdreavus, Houndour and Sneasel, with Absol and Weavile rare.
- **Surfing:** today every route is all Tentacruel, with Skiploom on C and D. The proposal is Tentacruel at 60%, plus a second Pokémon for each route at 30% and three rarer ones.
- **Fishing** stays as it is. B has no fishing table, so it gets route A's.
- **The shallows have no Pokémon of their own,** because wading never starts a battle in Gen 3. You can fish from them.

## Checked on the mockups

`compose.py` walks every route from one island's join to the other's, swimming and walking. Cliffs, trees, reefs and rocks block the way, using each square's collision as it is on Sevii's maps.

- **Every route can be crossed.**
- **The only places that can't be reached from the sea:**
  - S7's lagoons, which you dive into and leave the same way;
  - the water outside the closed sides, which S7 has as well;
  - a handful of single squares in nooks between rocks, to tidy when it's built.

**Before it's built:**

- Where an island reaches the edge of a map, the edge gets a row of trees or cliff, so you can't walk off into the border.
- The few spots where a beach meets a cliff top get tidied.

## When it's built

The build happens only after the owner says yes.

- **Map files are edited only by script.** Run `rm build/emerald/data/maps.o` before `make` after any `map.bin` edit. Nothing is closed in Porymap.
- **The headless emulator (`dev_scripts/mgba_headless/`) proves, on each route:**
  - it can be crossed both ways, swimming and walking;
  - every dive spot comes back up, D's trench and cave mouth included, after the 80-square move;
  - nobody can get stuck in the shallows, because every patch of shallows touches water you can surf;
  - the Trainers see you and battle, and the items can be picked up;
  - Whirl Sea, Three Isle Port and Five Island still join where the plan says.
- **The finished, tested commit goes to the dev-merger session to merge into dev.**

## Working round other sessions

- **Eight Island** goes east of Six Island. D keeps Six Island's join and its own east end exactly as they are, and Water Path isn't touched. A message has gone to the Eight Island session to agree this before anything is built.
- **The Sevii coordinator** needs to know what changes: four maps and their floors grow, and three offsets move (Three Isle Port, Five Island and Whirl Sea). The session that started this one passed the changes on to it (`local_457d1501-5ba5-499c-878d-49972aaff2ea`).
- **The owner's sheets:** the Eight Island session has the same sheets. The sea around Six Island (D's east end) uses none of the pieces, so the two maps can't clash there.

## The owner's questions

1. **C and D are as long as one map can be,** at 32% and 48% of the region-map distance. A and B reach 93% and 80%. Should C and D each get a second map? With one, C would reach about 65% and D about 80%. That means a new map, a new sea floor and a line in the region map's strait code for each.
2. **Is 16 new Trainers (4 per route) the right number?** Fewer would leave the new islets quieter.
3. **Do the wild Pokémon suit you?** Absol, Sharpedo, Honchkrow and Weavile aren't from Kanto or Johto, and each could be swapped.
4. **Should the new water have dive spots of its own?** That would mean one more patch of sea floor on each route, perhaps with an item. If so, should their floors use sheet 2's sand, rocks and kelp (`underwater_sample.png`) or Emerald's own?
5. **Which of the owner's sheet pieces do you want on the routes?** They're placed in the mockups, boxed in blue. Should the dark outlines stay?
