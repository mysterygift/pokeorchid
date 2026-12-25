# Eight Island and the Abyssal Ruins (plan, nothing built)

The owner, 25 Dec 2026:

> add Eight Island, accessible after defeating the Sevii league, it's where players can explore a network of underground ruins for
> treasure, the Abyssal Ruins. In this labyrinth players have a series of chambers to navigate within a limited amount of steps. They
> can find a number of rare items and plates in this underwater dungeon. The player needs Braille hints they need to complete to
> navigate the dungeon (sometimes instructions on how to navigate the dungeon and other times it can be using a HM or bringing a
> particular pokémon etc). You can sell the ruins to Billy Billions, an item maniac fascinated with ancient items who lives on a house
> by the shore of Sevii Island 8. This island is also home to the Pokémon Fossil Lab where players can revive fossilised Pokémon.
> Mock these all up first. You can put some placeholder NPCs on the island as well.

Later, while the mockups were being drawn: "the abyssal ruins could fit on the underwater tileset if there is room", "pull some
inspiration from these tilesets" (FireRed's Tanoby chamber), "I really like the tanoby doors … in orchid", and then: "make an edited
version of the cinnabar lab tiles that better fit within the orchid region (show me two options first) and have that on the island",
"make the island run a bit further upwards", and "make sure … the player's view does not extend beyond where the border tiles show".

**Assumption:** "sell the ruins to Billy" means selling him the ruins' treasures, the seven Relic items. Billy doesn't buy the ruins.

Everything below is a draft. The dialogue is written out in full so the owner can edit it before anything is built. Line breaks get set
at build time, to Gen 3's two lines of about 36 characters per box. Each `>` line below is one text box.

## Mockups

All are in `dev_scripts/eight_island/mockups/`. The scripts beside them redraw the mockups and write nothing else.

| File | What it shows | Script |
|---|---|---|
| `island_0_the_picture.png` | The owner's picture, matched: FireRed's unused prototype map "Sevii Isle 8" (84 x 20), which Orchid deleted with the other FRLG maps in 8ee39561d7 | `island.py` |
| `island_A.png` | Layout A, 84 x 28: the islet grows where it is, with the old L of rock kept as a crag | `island.py` |
| `island_B.png` | Layout B, 84 x 38: a cove, with the ruins under the bay | `island.py` |
| `island_C.png` | Layout C, 84 x 28: two islands, as in the picture. Billy lives alone on the second one | `island.py` |
| `island_camera_check.png` | Every square the player can reach, and whether the screen would show past the island from it. All three layouts: 0 | `island.py` |
| `lab_exterior_options.png` | The Fossil Lab outside: FireRed's Cinnabar Lab, then two Orchid options, each V1 beside V2 | `lab_exterior.py` |
| `island_lab_options.png` | Both Lab options in place on layout A | `island.py` |
| `inside_billys_house.png` | Billy's house: Pewter Museum's cases and shelves | `interiors.py` |
| `inside_fossil_lab.png` | The Lab: Cinnabar Lab's front room and Experiment Room, with FireRed's fossil machine | `interiors.py` |
| `ruins_kit.png` | The ruins' pieces: FireRed's Tanoby chamber, Orchid's Tanoby doors, V1 and V2 colours, against gTileset_Underwater | `ruins.py` |
| `ruins_0_overview.png` | How the nine chambers join | `ruins.py` |
| `ruins_1_gate_hall.png` … `ruins_9_altar.png` | Each chamber at 3x, with its Braille drawn in place and read beside it | `ruins.py` |
| `ruins_seafloor.png` | The sea floor over the ruins, on Orchid's own Sevii sea floor, dressed with the owner's pieces in two colourings | `seafloor.py` |
| `supplied_pieces.png` | Every piece cut from the owner's three sheets, as cut and remapped, with where it goes | `supplied.py` |
| `region_map.png` | Eight Island on the Sevii region map: the owner's picture, then the two spots it could go | `region_map.py` |

Run them with `.venv/bin/python -B dev_scripts/eight_island/<script>.py`.

Every island square is a metatile the Sevii maps already use, from General and gTileset_SeviiIslands. Three things are new art, and
each has a V1 and a V2:
- the ruins' colours (`ruins_kit.png`);
- the Lab's two options (`lab_exterior_options.png`);
- Billy's portholes or shutters, which are part of the Lab options.

The rooms indoors are FireRed's own, as they are.

### The owner's sheets (`supplied_pieces.png`)

The three sheets in `dev_scripts/supplied_art/sevii_tilesets_2026-12-25/` (Dawn Bronze's Public Gen 3 Tileset) are all saved at 2x:
every pixel is a 2 x 2 block, with no exceptions, so `supplied.py` halves them, which gives the art back exactly on the 16 px grid.
Sheet1 is used as it came, with no clean-up. Each piece is cut on the grid as it is and never redrawn:
- the sheet's opaque white ground is cleared where it joins the piece's edge, so a parasol's white panels stay;
- the colours are remapped one to one onto colours from vanilla Emerald tileset palettes, with the shading untouched;
- `check()` counts touching pixels whose light/dark order flipped. Every piece has none.

| Piece | Sheet, box (1x) | Goes on | Colours |
|---|---|---|---|
| Palm | sheet1 48,112 (2 x 2) | Eight Island: by the Center (layout C) | the town palettes (Dewford, Pacifidlog, Slateport, ...) |
| Palm on sand | sheet1 80,112 (2 x 2) | Eight Island: Billy's beach, all three layouts | as above |
| Blue parasol | sheet1 80,544 (2 x 3) | Eight Island: Billy's beach, all three layouts | as above |
| Green parasol | sheet1 80,640 (2 x 3) | Eight Island: Billy's beach (A and B) | as above |
| Sailing boat | sheet1 0,560 (3 x 3) | Eight Island: pulled up on Billy's beach (A) | as above |
| Bench | sheet1 48,96 (2 x 1) | Eight Island: outside the Fossil Lab, all three layouts | as above |
| Big rock | sheet2 0,0 (3 x 3) | Underwater_EightIsland | gTileset_Underwater's blue-grey |
| Pale patch | sheet2 0,48 (3 x 3) | Underwater_EightIsland: a pale patch of sea floor you swim over | gTileset_Underwater's lilac |
| Boulder row | sheet2 48,48 (4 x 1) | Underwater_EightIsland | blue-grey |
| Kelp | sheet2 48,96 (1 x 2) | Underwater_EightIsland, and the weed in the chambers | gTileset_Underwater's purple |
| Trench | sheet2 64,96 (4 x 2) | Underwater_EightIsland | blue-grey |
| Hatch | sheet3 48,352 (3 x 3) | Underwater_EightIsland: the way into the ruins, its opening the ruins' dark | blue-grey |
| Carved stone (the teal ruin block with a glyph) | sheet3 0,352 (3 x 4) | The ruins: either side of the Deep Door and at the Altar | the Tanoby stone, like the rest of the ruins |
| Fossil in the wall | sheet3 96,480 (2 x 2) | The Rubble Hall, where the Helix Fossil lies | the Tanoby stone |

Not used: the houses, plaza, fountain, Centre and Mart (Eight keeps the Sevii buildings and the Cinnabar Lab), the cliffs and stone
floors (General's and Tanoby's already fit), the tuft (it comes with its own square of ground), the cacti and the desert. The
sea-routes session uses no sheet pieces round Six Island either, so nothing has to match yet.

**The sea floor takes a different remap from the island** (`ruins_seafloor.png`). Emerald's sea floor is purple and blue-grey, and no
vanilla palette has the sheet's teal. So under water each piece goes onto one of gTileset_Underwater's own ramps, one to one, every
colour keeping its rank from light to dark (A). Kept in the sheet's own teal (B), the pieces clash with the purple. My pick is A.

**The carved stone stays in the Tanoby colours.** Remapped to the nearest vanilla colours, its teal comes out as grey stone, which is
what the Tanoby chambers are made of, so it sits with the ruins as it is.

## 1. How you get there

**The gate is `FLAG_SEVII_CUP_WON`**: the Navel Cup won (the owner's answer, question 1). The Cup is Lance's, at the Nine Island Gym.

The old sailor's ferry gets an eighth stop. His harbour list is built in `data/scripts/sevii.inc` by `dev_scripts/voyages/sevii/build_sevii.py`,
so the change goes in the generator:
- a new `SeviiFerry_EventScript_CheckEight`, a copy of `CheckNine`;
- a new flag, `FLAG_SEVII_EIGHT_FERRY`;
- "EIGHT ISLAND" in each harbour's `dynmultichoice`, after SEVEN ISLAND, which warps to `MAP_EIGHT_ISLAND_HARBOR, 8, 4`.

He tells you once: the first time you talk to him after winning the Navel Cup, he says the lines below and sets the flag. His Nine Island
offer ends "And before you ask, there's no Eight. I've looked." Those words stay, so this is the payoff:

> Well, look at you! The Navel Cup, no less. They'll be talking about that on every pier from here to One Island.
>
> Listen, I owe you an apology. Remember when I told you there's no Eight? Turns out I was wrong.
>
> A fisherman on Seven Island showed me an old chart. There's an island out past the others so small that the printers put the big
> "8" right on top of it.
>
> I've been sailing past it for years and never once looked under the number! Ha!
>
> It's on my list now. Eight Island, whenever you're ready.

### On the region map (`region_map.png`)

The owner's picture of the region map is FireRed's **Sevii 4-5 map** (`map_sevii_45.png`), not the 6-7 map Six Island is on:
- Five Island's cluster is at the bottom right, and the red box at the top left is FireRed's name window;
- the green island in the middle is FireRed's own art that no map section uses: cell (10, 8), one square east of the Four-Five Strait
  (Sevii Sea Route C).

So the words ("to the right of 6 island") and the picture point to two places. Both are drawn:

| | Spot A: east of Six Island | Spot B: the island in the picture |
|---|---|---|
| Map | `REGION_MAP_SEVII67` | `REGION_MAP_SEVII45` |
| Eight Island | cell (21, 5), east of Water Path | cell (10, 8) |
| Abyssal Ruins (landmark) | cell (20, 5) | cell (11, 8) |
| Art | the 4-5 map's island (four 8 px tiles) copied into `map_sevii_67.png` and its `.bin` | already drawn |
| Nearest sea | Six Island's Water Path, which has no east edge | Sea Route C |

Either way, **you get there by ferry only**. Neither Water Path nor Route C gets a connection to Eight, so you can't Surf past
the Navel Cup gate. The sea-routes session (lengthening Route D west of Six) needs no edge for Eight.

The other picture (images/2) is not a sea map in Orchid. It is FireRed's unused prototype layout `LAYOUT_PROTOTYPE_SEVII_ISLE_8`
(84 x 20), and it becomes Eight Island's own map (section 2).

What changes, following Nine Island:
- `src/data/region_map/region_map_sections.json`: `MAPSEC_EIGHT_ISLAND` ("EIGHT ISLAND") and `MAPSEC_ABYSSAL_RUINS`
  ("ABYSSAL RUINS"), after `MAPSEC_NINE_ISLAND`;
- the grid cells in `dev_scripts/voyages/export_region_maps.py`, which writes `region_map_layout_sevii45.h` and `_sevii67.h`;
- the two nodes in `src/data/region_map/orchid_map_v2_voyages.h`, Eight as a town and the ruins as a landmark;
- `src/region_map.c`: the fly destination (`[MAPSEC_EIGHT_ISLAND] = {MAP_GROUP(MAP_EIGHT_ISLAND), MAP_NUM(MAP_EIGHT_ISLAND),
  HEAL_LOCATION_EIGHT_ISLAND}`), the `FLAG_VISITED_EIGHT_ISLAND` check for flying, and the `.mapsec`/`.flag` entry, all beside Nine's;
- `src/regions.c`, `src/map_preview_screen.c` and the weather list in `src/sevii_gyms.c`, beside Nine's;
- one more FREE flag, renamed `FLAG_VISITED_EIGHT_ISLAND`.

At the Eight Island harbour, before the menu, the first time only:

> Here we are. Small, isn't it? It's got a Pokémon Center, a Lab full of old bones, and a fellow called Billy who'll talk your ear off.

## 2. The island

The owner's picture is FireRed's prototype "Sevii Isle 8": a long strip of sea with reefs round its edges, a small L of rock with some
sand, and a rock in the bottom right corner. All three layouts keep that strip and its reef frame. As the owner asked, each runs
**eight rows further north** than the picture: the island's back is a band of trees, and the old L becomes a tall crag.

| | Layout A | Layout B | Layout C |
|---|---|---|---|
| Size | 84 x 28 | 84 x 38 | 84 x 28 |
| Idea | The islet grows where it is | A cove: the island wraps round a bay | Two islands, as in the picture |
| Billy | House at the head of the village, path down to his beach | On the cliff top over the bay | Alone on the corner rock, grown into an islet, over a plank walk |
| Dive spot | Off Billy's beach, to the west | Inside the bay | Between the two islands |
| Ferry | South side, through a gap in the reef | Long pier off the east arm | South side |
| Fits the limit | (84+15)(28+14) = 4158 | 5148 | 4158 |

The limit is (w+15)(h+14) ≤ 10240.

**My pick is A:** Billy's house is "by the shore", and his beach and the dive spot are next to each other.

### The view never runs past the island

A map with no connections shows its 2 x 2 border tile beyond its edge, and the border here is open sea. That's right beside the sea,
but where land runs into the edge, the screen would show the island cut off in a straight line with water past it. So:
- **the back of the island is six rows of trees**, deeper than the camera reaches (4 rows up, plus one while scrolling), so from the
  nearest square you can stand on, the top edge never comes into view;
- **where the island's shoulders meet the top edge**, the water is packed with reefs, so a Surfer stays out of view of that corner;
- **the corner rock** from the picture is now a whole islet a few squares in from the edge, not a rock cut off by it. Billy's islet in C
  is the same.

`island.py` checks this itself. From every square you can reach on foot or by Surf, it looks 5 squares up, 6 down and 8 to each side,
which is the screen plus a square of scroll. It flags any square from which the border's sea would show beside land.
`island_camera_check.png` paints those squares red. **All three layouts have none.** Every way off the map is blocked by the reef frame,
the trees or cliffs, so you can't leave the map either.

### What stands on it

The owner's pieces dress the beach: palms, two parasols, the sailing boat and a bench by the Lab. They are solid, and the camera
check counts them: it still finds no square that sees past the island, and none of them closes a path (layout C's one lost square
is a pocket behind the Lab's bench).


1. **Pokémon Center** (`MAP_EIGHT_ISLAND_POKEMON_CENTER_1F`), the same as every island's, with a new heal location and a fly spot.
2. **Billy Billions' house** (`MAP_EIGHT_ISLAND_BILLYS_HOUSE`), a traditional Sevii house outside (the `hut` piece), nearest the beach.
3. **The Pokémon Fossil Lab** (`MAP_EIGHT_ISLAND_FOSSIL_LAB`): FireRed's Cinnabar Lab, re-coloured. See below.
4. **A house** (`MAP_EIGHT_ISLAND_HOUSE1`), a `dark` traditional house, for placeholder islanders.
5. **The harbour** (`MAP_EIGHT_ISLAND_HARBOR`), the same ferry terminal as every island's.
6. **The dive spot**: dark water over the ruins, which goes down to `MAP_UNDERWATER_EIGHT_ISLAND`.
7. **A sign** by the stairs, in the invented script (`dev_scripts/gateways/sign_font.txt`). It reads "Eight Island" in their letters.

No Mart. Billy is the only buyer, and the Center's counter sells nothing new.

### The Fossil Lab outside (two options: `lab_exterior_options.png`)

This is FireRed's Cinnabar Lab:
- 7 x 4 metatiles, door 1 wide in the middle, plus its 2 x 1 sign;
- metatiles 0x2A0-0x2BD of gTileset_CinnabarIsland_Frlg, which is still in the repo.

Its shape, glass door and sign stay. The orange and red stripe goes, because the Sevii rules keep red and orange off new buildings.

- **Option 1, Sea-glass**: white walls, a band of teal glazed tiles, two round portholes in place of the slot windows. A station by the sea.
- **Option 2, Straits jade**: warm sandstone walls, jade glazed tiles like the temple roofs on the mainland, green louvred shutters.

V2 adds the shading pass to each:
- a shadow on the grass along the foot and up the right side, inside the Lab's own cells, as under Emerald's town buildings;
- the wall a step darker under each rail and down the right of each pillar;
- the far end of the capsule a step darker.

The island sheets show Option 1. `island_lab_options.png` puts both on layout A.

**Install:** copy the Lab's tiles and metatiles into gTileset_SeviiIslands, or a small Eight Island secondary, and recolour them onto
one free palette. They need about 30 tiles. Pick an option first.

**The owner picked Option 1, Sea-glass** (question 10).

### The two houses inside

- **Billy's house** (`inside_billys_house.png`), 17 x 11: the west half of Pewter Museum 1F (BuildingFrlg + Museum_Frlg). It has:
  - two glass display cases, which fill as you sell him relics (a metatile swap per case);
  - shelves and a stand;
  - no upstairs: the museum's stairs are taken out and the floor runs through (the owner, question 9).
- **The Fossil Lab** (`inside_fossil_lab.png`), 24 x 11: the left of Cinnabar Lab's entrance hall (BuildingFrlg + Lab_Frlg) with a
  doorway into the Experiment Room. FireRed's fossil machine is in the corner, and the restorer's bench is in the middle.

Both tileset pairs are FireRed's. Seven Island's houses already load BuildingFrlg on Sevii, so the pairing isn't new.

## 3. The Abyssal Ruins

### What exists

- **Braille: all of it.**
  - The `.braille` directive (A-Z, space, `, . ? ! :`) and the `braillemsgbox` and `braillemessage` macros.
  - `FONT_BRAILLE` and `graphics/fonts/braille.png`.
  - `data/text/braille.inc`, which has Emerald's texts.
  - `src/braille_puzzles.c`: the Sealed Chamber dig, the Relicanth/Wailord check, the Regirock and Registeel HM spots, and Regice's
    wait-for-two-minutes check. The new puzzles copy these.
  - FireRed's Braille is in use on Sevii already (Mt. Ember's Ruby Path, Dotted Hole).
  - **Gen 3 Braille has no number sign**: a digit is written as the letters A-J. The mockup draws "3" as C. At build, spell numbers
    out ("UP THREE").
- **Underwater maps**: six already (Corral City Gym, Sevii Sea Routes A to D, Soval Trench). The ruins are swum through, not walked.
  Field moves work underwater: `fldeff_rocksmash.c` already skips the pose when `mapType == MAP_TYPE_UNDERWATER`.
- **Room on gTileset_Underwater**, as the owner hoped:
  - **Metatiles**: 236 of 512 are used, so 276 are free.
  - **Palettes**: 0, 1, 3 and 6-11 are used, so **palette 12 is free** for the ruins.
  - **Tiles**: only 12 are free today, but Orchid's six underwater maps use only 88 of its 500 tiles. Repacking out the Hoenn-only art
    (the Sealed Chamber, Seafloor Cavern entrances and the rest) frees about 400.
  - If the repack is too risky, the ruins get their own copy tileset (question 5).
- **The art** (`ruins_kit.png`):
  - the stonework is FireRed's Tanoby chamber, the owner's reference: teal slabs whose dotted fronts read as Braille, with a pillared
    back wall;
  - the doors are Orchid's Tanoby door (`gTileset_TanobyChamber`, the one in TanobyDelta_HeartChamber), shut and open;
  - Emerald's own Braille plaque is metatile 0x270 of gTileset_Underwater;
  - it is recoloured onto the Underwater palette. V1 is a straight swap; V2 makes the stone colder and greyer, the floor the sea floor's
    blue, and the shadows deeper.

### Air: the step limit

- **The count is 300 steps of air** from the hatch, to be tuned. It works like the Safari Zone's step count: a hook beside
  `SafariZoneTakeStep` in `field_control_avatar.c` counts down `VAR_SEVII_AIR`, only on ruin maps (mapsec `MAPSEC_ABYSSAL_RUINS`).
  **Standing still and turning cost nothing**, which matters for the Still Room.
- **Warnings** at 100 and at 30:
  > Your Pokémon tugs at you. It wants to go up.
- **At 0**, the screen fades and your Pokémon carries you up. You come to on Billy's beach, outside the ruins, with nothing lost: every
  item stays in the Bag, every solved puzzle stays solved, and every door stays open. So you're sent out safely, never locked in, and
  never lose items, and each dive gets you further.
- **You can leave any time**: swim back up through the hatch and press B over the dive spot. On the sea floor your Pokémon can breathe,
  so the count refills to 300 when you go back in.
- **The count stays hidden** (the owner, question 2): only the two warnings tell you how you're doing. Nothing in the Start menu.

The first time you run out, Billy is waiting on the beach:

> Goodness! Your Pokémon brought you all the way up. Are you all right?
>
> That happens to everyone who goes down there. You'll get further next time.

### How the chambers join (`ruins_0_overview.png`)

```
                    Sea floor under Eight Island (dive here)
                                 | the hatch
   2. Rubble Hall --west-- 1. Gate Hall --east-- 3. Still Room
                                 |                     | north
                           the Deep Door          4. Dark Gallery
                          (three lamps lit)
                                 |
                            5. The Walk
                                 |
     7. Echo Halls ------ 6. Guardians' Hall
           |
     8. The Oldest Door ---- 9. Altar and Treasury --(one-way current)--> 1. Gate Hall
```

The layout is original. B2W2's Abyssal Ruins is one square building of floors and rooms; this is a run of chambers with a hub, two
side wings, and one deep line that ends in a current home. The B2W2 page couldn't be fetched (Bulbapedia returned 403), so I haven't
checked anything about it; nothing here copies it.

The three lamps are the first half: one in each side wing. When all three are lit, the Deep Door in the Gate Hall opens, and the
second half is a single line down to the Altar. Once the Altar is done, a current by the treasury carries you back up to the Gate Hall
in one go, so the climb back costs no air.

### Each chamber, its Braille, and what it needs

Each inscription is short, and some are plain instructions, as the owner asked. That fits "hints, not tutorials": the inscription is
the puzzle, and nobody explains it. The diver on the beach gives the only nudge (section 5).

| # | Chamber | Braille (as carved) | English | What it needs | Items |
|---|---|---|---|---|---|
| 1 | **Gate Hall** (21 x 15) | A: THE SEA LENDS / YOU BREATH. / IT WILL ASK / FOR IT BACK. | The sea lends you breath. It will ask for it back. | Nothing: the warning about air | Comet Shard (hidden), Relic Copper |
| | | B: THREE LAMPS / WAKE THE / DEEP DOOR. | Three lamps wake the Deep Door. | Light the lamps in 2, 3 and 4 | |
| | | C: WEST: STONE. / EAST: STILL. / BEYOND: DARK. | West: stone. East: still. Beyond: dark. | Nothing: where the lamps are | |
| 2 | **Rubble Hall** (19 x 13) | BREAK THE / THIRD STONE / FROM THE / DOOR. | Break the third stone from the door. | **Rock Smash.** Six cracked stones in a row; the third from the door hides the lamp. The others break to nothing and come back when you re-enter, so a wrong one costs only air | Fist Plate, Helix Fossil, Relic Copper |
| 3 | **Still Room** (19 x 13) | BE STILL. / THE ROOM / IS LISTENING. | Be still. The room is listening. | **Wait.** Stand on the ring in the middle without moving for one minute, like Regice's room. Standing still uses no air | Spooky Plate, Pearl |
| 4 | **Dark Gallery** (23 x 15) | NO SUN / REACHES HERE. / BRING A LIGHT / THAT SWIMS. | No sun reaches here. Bring a light that swims. | **Chinchou or Lanturn in the party.** Without one, the room has the engine's cave darkness and you can barely see. Flash is never given in Orchid, so this is its stand-in. Chinchou is in the Gate Hall's weed | Toxic Plate, Relic Statue, Relic Silver |
| 5 | **The Walk** (19 x 15) | UP THREE. LEFT TWO. / UP FOUR. RIGHT FIVE. / UP TWO. LEFT THREE. / UP ONE. | The same. | **Follow it.** Step off the way and a current carries you back to the plaque (a same-map warp with `fadescreenswapbuffers`). It costs air, nothing else | Relic Vase, Star Piece |
| 6 | **Guardians' Hall** (21 x 15) | THE GUARDIANS / SIT ON THEIR / STONES. THEN / WE OPEN. | The guardians sit on their stones. Then we open. | **Strength.** Two statues pushed onto two marked stones open the door. They reset when you leave unless both are on | Relic Band, Dome Fossil, Big Pearl |
| 7 | **Echo Halls** (17 x 13, one map) | LEFT. AHEAD. / RIGHT. AHEAD. | Left. Ahead. Right. Ahead. | **Follow it.** Four halls look the same. Facing in from the entrance, the way through is west, north, east, north. A wrong turn leads back to the first hall. One map; `VAR_SEVII_ECHO` counts the right turns | Relic Gold, Old Amber, Relic Silver |
| 8 | **The Oldest Door** (17 x 13) | ONLY ONE / OLDER THAN / THE CITY / MAY PASS. | Only one older than the city may pass. | **A Pokémon woken from a fossil in the party**: Omanyte, Omastar, Kabuto, Kabutops or Aerodactyl. The Helix Fossil is in the Rubble Hall, and the Lab is a swim away | Big Nugget, Ability Capsule |
| 9 | **Altar and Treasury** (23 x 17) | A: GIVE THE SEA / A PEARL. / THE SEA GIVES / BACK. | Give the sea a Pearl. The sea gives back. | **A Pearl**, which is used up. Billy gives you one when you meet him, and there's one in the Still Room. The treasury door opens | Pixie Plate, Relic Crown, Gold Bottle Cap, Rare Bone |
| | | B: WE GAVE OUR / CITY TO THE / SEA, SO THE / SEA WOULD / KEEP IT. | We gave our city to the sea, so the sea would keep it. | Nothing: the builders' last words | |

The diver sprite is drawn in each sheet for scale.

**Wild Pokémon are Kanto and Johto only** (the owner's rule for Sevii: national dex 1-251). The weed patches are the only wild grass:
- Lv 60-66 Chinchou, Lanturn, Shellder, Horsea, Seadra and Qwilfish;
- Corsola and Octillery at 5% in the Gate Hall and the Rubble Hall.

Round the island and over the ruins:

| Where | Lv | Pokémon |
|---|---|---|
| Surfing round the island | 55-65 | Tentacool, Tentacruel, Mantine, Lapras (5%) |
| Old Rod | 10-20 | Magikarp, Krabby |
| Good Rod | 40-50 | Magikarp, Krabby, Horsea, Shellder, Remoraid |
| Super Rod | 60-66 | Kingler, Seadra, Octillery, Gyarados, Staryu, Kingdra (1%) |
| Underwater_EightIsland (the seaweed) | 60-66 | Chinchou, Lanturn, Shellder, Corsola, Qwilfish |

There are no wild fossil Pokémon: they come from the Lab.

### Things lying about (the owner's answer to question 6)

There's no silt to dig. Instead, **items lie about the chambers at random**, and each has its own rarity: the expensive relics are very
rare, and fossils are rare. How I've read "once a day":
- **A fresh scatter each day.** The first time you go down on a given day, the game rolls that day's scatter: which item lies in each
  spot, and where in its chamber it lies.
- **Re-entering the same day changes nothing.** What you've picked up stays picked up, and what you left is still where it was. So you
  can't leave and come back to roll again. Tomorrow there's a new scatter.
- **Twelve spots** across the nine chambers: two each in the Gate Hall, Guardians' Hall and Altar, one in each of the others. Each spot
  has three squares it might be on.
- **The fixed items stay**, one of each, picked up once: the Plates, the three Kanto fossils that open the Oldest Door, and one of every
  relic, so Billy's set can always be finished. The scatter is where the repeats come from.

Each spot draws from this table (out of 1,000):

| Rarity | Item | Weight |
|---|---|---|
| Common | Relic Copper | 300 |
| | Pearl | 150 |
| | Stardust | 100 |
| | Heart Scale | 100 |
| Uncommon | Relic Silver | 120 |
| | Big Pearl | 60 |
| | Star Piece | 40 |
| | Rare Bone | 30 |
| Rare | a fossil (Helix, Dome or Old Amber; and the Galar halves, if kept: question 12) | 60 |
| | Relic Vase | 20 |
| Very rare | Relic Band | 10 |
| | Relic Gold | 6 |
| | Relic Statue | 3 |
| | Relic Crown | 1 |

So on an average day the twelve spots hold about four Relic Coppers, and a Relic Crown turns up about once in eighty days.

How it works: one Sevii var holds the day's seed, rolled when the day changes. Each spot is an item-ball object, moved to one of
its three squares with `setobjectxyperm` when the chamber loads, its item picked from the seed and the spot's number. Picking it up
sets one of twelve daily flags, which clear at midnight with the other Sevii daily flags.

Interacting with a plaque:

> There's writing on the stone, in raised dots.

Then the `braillemsgbox`.

Re-reading a solved one gives the same.

What happens when you meet each need (no hints, just what you see):
- Lamp lit (2, 3 and 4):
  > The old lamp flickers, then burns blue.
- Deep Door, the moment the third lamp is lit:
  > Somewhere far off, stone grinds on stone.

  In the Gate Hall, the door is open.
- Still Room, after the minute:
  > The ring under your feet hums. A lamp in the wall wakes.
- Dark Gallery, with Chinchou or Lanturn on arrival:
  > Chinchou's light fills the gallery.

  This uses the Pokémon's own name.
- Guardians' Hall, both on:
  > The guardians are home. The door opens.
- Oldest Door, with a Pokémon woken from a fossil:
  > Omanyte swims up to the door. The door knows it, and opens.

  This uses the Pokémon's own name, the first such one in the party.

  Without one:
  > The door doesn't move.
- Altar:
  > Give the sea a Pearl?

  YES:
  > You placed the Pearl on the altar. The water stirs. The treasury door opens.

  With no Pearl:
  > You don't have anything to give.

## 4. Billy Billions

Billy is an item maniac in the `gentleman` sprite: rich, kind, and dizzy about anything old. He talks normally and loves visitors.

**First meeting** (`FLAG_EIGHT_BILLY_MET`):

> Oh! A visitor! Come in, come in. Mind the cases, they're older than both of us put together.
>
> I'm Billy Billions. Yes, really. My parents had high hopes.
>
> I collect relics. Coins, vases, crowns, anything the people of the old sea city left behind.
>
> Their city's right under us, you know. Under the water off my beach. The Abyssal Ruins!
>
> I'm far too old to dive, but you look like you could. Bring me anything you find and I'll pay you handsomely.
>
> Here, for luck. The old people loved Pearls. You never know.

(He gives a PEARL.)

> Oh, and the walls down there are covered in dots. That's Braille. There's a chart on my bookshelf, if you need it.

**Selling** (talk to him again). With no relics:

> Nothing for me today? The ruins aren't going anywhere. Well. They're not going up, anyway.

With relics: a list of the relics in the Bag, then his line for that kind, his price, YES/NO.

| Relic | His line | Billy pays | Anyone else |
|---|---|---|---|
| Relic Copper | A copper coin! They paid for their fish with these. | ¥2,000 | nothing |
| Relic Silver | A silver coin! The fish must have been better. | ¥10,000 | nothing |
| Relic Gold | A gold coin! Nobody else on the islands would even make you an offer. I'll give you forty thousand, for the history. | ¥40,000 | nothing |
| Relic Vase | Not a chip on it. They kept water in these, of all things. Water! Under the sea! | ¥60,000 | nothing |
| Relic Band | A bracelet. Someone wore this every day for years. | ¥100,000 | nothing |
| Relic Statue | A little Pokémon in stone. A Kabuto, I'd say. They knew it even then. | ¥150,000 | nothing |
| Relic Crown | Oh my. Oh my, oh my. Their king's own crown. I need to sit down. | ¥300,000 | nothing |

These prices are mine. I couldn't check B2W2's, so I haven't copied them. Copper to Crown come to ¥662,000 for a set.

**Who else buys relics** (the owner, question 7): only Billy, and "the guy in Orchard Avenue near Changu". No shop buys them:
- Relic Gold is the only relic with a price today (¥60,000 in `src/data/items.h`, Gen 6 pricing), so it is the only one a Mart
  will take. Its price goes to 0. Every relic then has price 0, and a Mart won't buy an item with no price.
- **Orchard Avenue has no relic buyer yet.** I looked: its Antiques shop (`ORCHARD_SHOP_ANTIQUES`, `src/orchard_avenue.c`) sells
  mystery boxes, some with relics inside, and buys nothing. I've read the owner's "guy" as that shopkeeper, and given the Antiques
  shop a new service, "Sell relics", once it's built. He pays half of Billy's prices: Billy pays more, "for the history". This is
  a guess, so it's in the list at the end.

> I'll give you ¥60,000 for it. Deal?

YES:

> Wonderful! Into the case it goes.

NO:

> Fair enough. It's yours.

Asked for a Plate:

> A Plate! No, no, keep it. Those belong with a Trainer, not in a case.

**A full set** (one of each sold, `VAR_SEVII_BILLY` bit 7):

> One of everything! My cases are full. You've given me the whole city back.
>
> I insist you take this. I've no use for it, and you've a long way to go.

(He gives three GOLD BOTTLE CAPS: the owner, question 8. Billy is the only place in Orchid to get them.)

Each set after that, since the daily scatter brings relics back:

> Another whole set! You'll make a museum of me yet. Here, for your trouble.

(He gives one GOLD BOTTLE CAP.) Bits 0-6 of `VAR_SEVII_BILLY` count the relics sold since the last set and clear when he pays out;
`FLAG_EIGHT_BILLY_SET` keeps his cases full after the first. Afterwards:

> Come and see the cases whenever you like. I polish them every morning.

**Around the house:**
- Bookshelf:
  > A well-read book: "Reading the Dots". Billy has underlined a lot of it and understood very little.

  There's no Braille chart in the game (the owner, question 3): players read the plaques themselves, as in Emerald.
- Second shelf:
  > A book: "The City That Went Under". It says the people of the old city chose to give it to the sea.
- Third shelf:
  > A book of sea charts. Someone has written "8" in pencil next to a very small dot.
- Glass case, empty:
  > An empty case, polished and waiting.
- Glass case, with relics:
  > A Relic Vase, with a label in Billy's handwriting.

  It names whichever relics are in it.
- **Housekeeper** (placeholder, `woman_5`):
  > Mr. Billions bought a vase last spring and kept it on the table for a week before he'd let me dust it.
  >
  > He's a dear. He just can't say no to anything old.

## 5. The Pokémon Fossil Lab

**Eight's Lab is now the only place that wakes fossils** (the owner, question 11: Lv 60, and Silph in Tiksi stops).
- Today Ube City's Silph Co. wakes them: its sample clerk, after `FLAG_TEAM_TORRENT_FINISHED`, calls
  `UbeCity_SilphCo_1F_EventScript_Fossils` (Lv 60, the first fossil in the Bag).
- **That script moves to Eight**, as the Lab's own `EightIsland_FossilLab_EventScript_Revive`, still Lv 60. It now asks which fossil
  when you carry more than one; Silph took the first.
- **The Silph clerk gets new words** after Team Torrent, in Ube City's own Tiksi voice (Tiksi people still say "Outsider"):
  > The fossil machine? Gone, Outsider. Shipped off to some Lab on an island past Sevii that nobody had heard of.
  >
  > If you've got old stones in your Bag, that's where they'll wake. Not here.
- Fossils from Tiksi's old tunnels and Orchard Avenue's antique boxes now wake only at Eight, after the Navel Cup.

These are gifts, not wild Pokémon, so the Kanto and Johto rule doesn't decide them: the owner does (question 12). Only the first
three are from Kanto or Johto.

| Fossil | Revives into | From |
|---|---|---|
| Helix Fossil | Omanyte | Kanto (Gen 1) |
| Dome Fossil | Kabuto | Kanto (Gen 1) |
| Old Amber | Aerodactyl | Kanto (Gen 1) |
| Root Fossil | Lileep | outside: Hoenn (Gen 3) |
| Claw Fossil | Anorith | outside: Hoenn (Gen 3) |
| Skull Fossil | Cranidos | outside: Sinnoh (Gen 4) |
| Armor Fossil | Shieldon | outside: Sinnoh (Gen 4) |
| Cover Fossil | Tirtouga | outside: Unova (Gen 5) |
| Plume Fossil | Archen | outside: Unova (Gen 5) |
| Jaw Fossil | Tyrunt | outside: Kalos (Gen 6) |
| Sail Fossil | Amaura | outside: Kalos (Gen 6) |

With Silph stopping, **Eight's Lab wakes all eleven**: otherwise the eight from outside Kanto and Johto, which Tiksi's tunnels and
Orchard Avenue's boxes already give out, could never be woken. That's my reading; question 12 is still the owner's to change.

**New, only here, if the owner wants them: the Galar halves** (all four outside Kanto and Johto, Gen 8). The restorer joins a top
half and a bottom half, one of each, both used up, Lv 60. Without them the restorer goes, and so does the Director's gift.
The four items exist and nothing uses them yet: `ITEM_FOSSILIZED_BIRD`, `_FISH`, `_DRAKE` and `_DINO` (176-179).

| Top | Bottom | Pokémon |
|---|---|---|
| Fossilized Bird | Fossilized Drake | Dracozolt |
| Fossilized Bird | Fossilized Dino | Arctozolt |
| Fossilized Fish | Fossilized Drake | Dracovish |
| Fossilized Fish | Fossilized Dino | Arctovish |

Where the halves come from:
- Bird: from the Director, the first time you visit;
- Fish, Drake and Dino: the daily scatter, as rare finds. The chambers' fixed fossils are the three Kanto ones instead (Rubble Hall,
  Guardians' Hall and Echo Halls), so the Oldest Door can always be opened.

**The Director** (`scientist`, by the machine). First visit (`FLAG_EIGHT_LAB_GIFT`):

> Welcome to the Pokémon Fossil Lab! We wake up Pokémon that have been asleep in stone for a very, very long time.
>
> Silph Co. in Ube City sent us their machine. It works better by the sea. Bring me any fossil and I'll do the rest.
>
> And since you came all this way, take this. It washed up on the beach.
>
> It's only the top half of something. We can't wake half a Pokémon, but maybe you'll find the rest.

(He gives a FOSSILIZED BIRD.)

With a fossil:

> Have you brought a fossil?

Then the list.

> A Dome Fossil! Leave it with me.
>
> ...There! Take good care of it. It hasn't seen the sun in a long time.

With none:

> No fossils today? I hear the ruins under the sea are full of old things.

**The restorer** (`scientist_1`, at the bench). First time:

> I put fossils back together. Some come in halves, a top and a bottom, and they don't always match.
>
> Bring me a top and a bottom and I'll join them. What comes out is a surprise every time.

With both kinds, a list of tops, then a list of bottoms:

> Bird on top, Drake on the bottom. Here goes!
>
> ...It's alive! It's a bit odd, but it's alive!

With only one kind:

> I need a top half and a bottom half. You've only got one kind.

With none:

> No halves today? The sea floor here is full of them, if you dig.

**The aide** (`scientist_2`, front desk):

> Welcome! The Lab's open to everyone. The Director's in the back.

After you've been to the ruins:

> You've been down to the ruins? The Director says the people there kept Pokémon we only know from fossils.

**A visitor** (placeholder, `woman_2`):

> I came all the way from Four Island to see a Kabutops in person. It looked at me! I think it liked me.

**Machines:**

> A big machine. A fossil turns slowly on its screen.

## 6. Islanders and Trainers (placeholders)

Islanders:
- **Woman by the Center** (`woman_2`):
  > Welcome to Eight Island! We're small, but we're friendly. Are you here for the ruins or the Lab?
- **Little girl** (`little_girl`):
  > My big brother dives off Billy's beach every day. He says the ruins are spooky, but he goes anyway.
- **Lab scientist outside** (`scientist`):
  > Some days the sea washes fossils up on the beach. Most days it's just seaweed.
- **The diver on Billy's beach** (`swimmer_m`, not a Trainer). This is the only nudge about the ruins:
  > Down there, read the walls before you swim on.

  After the Altar is done:
  > You found the bottom? Wow. I've only ever seen the Gate Hall.
- **In the house**, an old woman (`old_woman`):
  > When I was a girl, we saw lights under the water on calm nights. My mother said it was the old city, still awake.
- **In the house**, a boy (`boy_1`):
  > Do you think there's treasure down there? Billy thinks there is.
- **In the Center** (`gentleman`):
  > I always heal up before I dive. You never know what's in the weed down there.

**Trainers**, in slots from the middle of the free list, below 600 and so in Sevii's range. Their teams are placeholders at around
Lv 70-72, level with Lance's 70-71.

| Slot (today) | New name | Class, sprite | Where | Team |
|---|---|---|---|---|
| 379 TRAINER_ISAIAH_2 | TRAINER_EIGHT_SWIMMER_M | Swimmer M, `swimmer_m` | West of the island | Lapras 70, Lanturn 71 |
| 380 TRAINER_ISAIAH_3 | TRAINER_EIGHT_SWIMMER_F | Swimmer F, `swimmer_f` | East of the island | Starmie 70, Mantine 71 |
| 381 TRAINER_ISAIAH_4 | TRAINER_EIGHT_RUIN_MANIAC | Ruin Maniac, `hiker` | By the crag | Omastar 71, Kabutops 71, Aerodactyl 72 |
| 382 TRAINER_ISAIAH_5 | TRAINER_EIGHT_FISHERMAN | Fisherman, `fisherman` | Billy's beach | Gyarados 70, Kingdra 70, Octillery 71 |

Their names are placeholders: Duncan, Coral, Hollis and Ned. Their teams keep to Kanto and Johto as well, to match the wild ones.

- **Swimmer Duncan**
  - Before:
    > The water's lovely! Fancy a battle while we're both wet?
  - Defeated:
    > Glub!
  - After:
    > I swim out to the dark water and back every morning. I never go down, though.
- **Swimmer Coral**
  - Before:
    > I'm training for a race to Seven Island! You can be my warm-up.
  - Defeated:
    > I'll never make it at this rate!
  - After:
    > The ferry man says I'm mad. He's probably right.
- **Ruin Maniac Hollis**
  - Before:
    > Ruins! Under the sea! And I can't swim! Battle me so I feel better!
  - Defeated:
    > I don't feel better!
  - After:
    > If you find anything down there, show Billy. Then tell me all about it.
- **Fisherman Ned**
  - Before:
    > Something big's been nibbling my line all morning. Was it you?
  - Defeated:
    > Not you, then.
  - After:
    > Billy says there's a king's crown down there. I'd settle for a decent fish.

Rematches: none, because only Leaders and the League get them.

## 7. Flags, vars, trainer slots and items

I counted these from `// FREE` on **origin/dev** (fetched 25 Dec), not this branch, which is behind: origin/dev has 150 FREE story
flags, 96 hide and 127 item-ball. Both checkers were run:
- `dev_scripts/flag_slots/check_free.py`: 166 story, 88 hide, 120 item-ball on this branch;
- `dev_scripts/trainer_slots/check_free.py`: 241 slots, and 379-382 are FREE on origin/dev too.

Recheck both on dev and the live branches when building, then claim by renaming and deleting `// FREE`.

**Story flags: 14**, taken in a run from the middle of dev's free list.

| Now (FREE) | Becomes |
|---|---|
| 0xFA FLAG_RECEIVED_WATMEL_BERRY | FLAG_SEVII_EIGHT_FERRY |
| 0xFB FLAG_RECEIVED_DURIN_BERRY | FLAG_EIGHT_BILLY_MET |
| 0xFC FLAG_RECEIVED_BELUE_BERRY | FLAG_EIGHT_BILLY_SET (first full set: three Gold Bottle Caps given, cases full) |
| 0xFE FLAG_RECEIVED_CHARCOAL | FLAG_RUINS_LAMP_RUBBLE |
| 0x100 FLAG_RECEIVED_REPEAT_BALL | FLAG_RUINS_LAMP_STILL |
| 0x101 FLAG_RECEIVED_OLD_ROD | FLAG_RUINS_LAMP_DARK |
| 0x103 FLAG_RETURNED_RED_OR_BLUE_ORB | FLAG_RUINS_GUARDIANS |
| 0x104 FLAG_RECEIVED_TM_SNATCH | FLAG_RUINS_ECHO |
| 0x105 FLAG_RECEIVED_TM_DIG | FLAG_RUINS_OLDEST_DOOR |
| 0x106 FLAG_RECEIVED_TM_BULLET_SEED | FLAG_RUINS_ALTAR |
| 0x108 FLAG_RECEIVED_TM_HIDDEN_POWER | FLAG_RUINS_OUT_OF_AIR_ONCE (Billy's line on the beach) |
| 0x109 FLAG_RECEIVED_TM_TORMENT | FLAG_RUINS_ENTERED (the aide's second line) |
| 0x10A FLAG_RECEIVED_LAVARIDGE_EGG | FLAG_EIGHT_RESTORER_MET |
| 0x10B FLAG_RECEIVED_REVIVED_FOSSIL_MON | FLAG_EIGHT_LAB_GIFT (Emerald's own fossil flag, fittingly) |

The Deep Door needs no flag: it's open when all three lamp flags are set.

**Hide flags: none.** Billy's cases and the doors are metatile swaps on map load.

**Item-ball flags: 29**, from dev's run 0x458 to 0x478 (FLAG_ITEM_SHOAL_CAVE_ICE_ROOM_TM_HAIL to FLAG_ITEM_ROUTE_115_HEAL_POWDER,
skipping the ones in use). They work for hidden items too: a hidden item stores its flag as an offset from `FLAG_HIDDEN_ITEMS_START`
(0x1F4) in 13 bits, so any flag above 0x1F4 will do. The hidden-item range itself has no FREE flags left on dev.

| Where | Items |
|---|---|
| Island (3) | Big Pearl (hidden, Billy's beach), Pearl (beach), Star Piece (hidden, by the crag) |
| Underwater_EightIsland (2) | Pearl, Stardust |
| Gate Hall (2) | Comet Shard (hidden), Relic Copper |
| Rubble Hall (3) | Fist Plate, Helix Fossil, Relic Copper |
| Still Room (2) | Spooky Plate, Pearl |
| Dark Gallery (3) | Toxic Plate, Relic Statue, Relic Silver |
| The Walk (2) | Relic Vase, Star Piece |
| Guardians' Hall (3) | Relic Band, Dome Fossil, Big Pearl |
| Echo Halls (3) | Relic Gold, Old Amber, Relic Silver |
| Oldest Door (2) | Big Nugget, Ability Capsule |
| Treasury (4) | Pixie Plate, Relic Crown, PP Max, Rare Bone |

**The four Plates are the last four placed nowhere else in Orchid**: Fist, Toxic, Spooky and Pixie. The other thirteen are already on
Tiksi and Sevii maps.

**Items: no item id is replaced.** Every item here already exists:
- relics 157-163;
- the Helix Fossil, Dome Fossil and Old Amber, and the Galar halves 176-179;
- Plates;
- Pearl, Big Pearl, Star Piece, Stardust, Comet Shard, Big Nugget, Ability Capsule, PP Max, Heart Scale, Gold Bottle Cap, Rare Bone.

**Gold Bottle Caps from Billy only** (the owner, question 8). Orchid gives them in four other places today. Each needs something else
(my picks, to check):

| Where | Today | Instead |
|---|---|---|
| Nine Island Gym, the first Navel Cup win (`data/maps/NineIsland_Gym/scripts.pory`) | a Gold Bottle Cap "from all eight of us" | an Ability Patch, from all eight Leaders |
| Tanoby Delta, Oriel's 20-knot reward (`data/maps/TanobyDelta/scripts.pory`) | a Gold Bottle Cap | three Bottle Caps |
| Two Island's stall (`SeviiStall_Items` in `data/scripts/sevii.inc`, made by `build_sevii.py`) | sells Gold Bottle Caps | taken off the list |
| Pinestamp allotment stamp card, third prize (`sStampPrizes` in `src/data/allotment.h`) | a Gold Bottle Cap | a Bottle Cap |

The Treasury's Gold Bottle Cap in this plan becomes a PP Max.

If the owner later wants a key item (say, a Braille chart to carry), these vanilla key items have no uses and could be renamed:
Devon Scope, Basement Key, Scanner, Go-Goggles, Meteorite, Room 1 Key, Storage Key, Magma Emblem, Old Sea Map, Letter, Soot Sack,
Dowsing Machine, Itemfinder.

**Sevii vars: 4 of the 11 free** (0x0D-0x0F and 0x18-0x1F).

| Var | Holds |
|---|---|
| 0x0D `VAR_SEVII_AIR` | Air left (0-300) |
| 0x0E `VAR_SEVII_ECHO` | Right turns in the Echo Halls (0-4) |
| 0x0F `VAR_SEVII_BILLY` | Bits 0-6: which relics he's bought since his last set |
| 0x18 `VAR_SEVII_RUINS_SEED` | The day's scatter, rolled when the day changes |

**Sevii daily flags: 12** of the 23 free in the DAILY block. `FLAG_SEVII_DAILY_RUINS_1` to `_12` (the scatter's spots) are
`SEVII_FLAGS_DAILY + 0x09` to `+ 0x14`.

**Trainers: 4 slots**, 379-382, as in section 6.

**Maps: 16**, all in `gMapGroup_SeviiLeague`, which has 83 on dev, so 99 of 128 afterwards:
- EightIsland, EightIsland_Harbor, EightIsland_PokemonCenter_1F, EightIsland_BillysHouse, EightIsland_FossilLab, EightIsland_House1;
- Underwater_EightIsland;
- AbyssalRuins_GateHall, _RubbleHall, _StillRoom, _DarkGallery, _Walk, _GuardiansHall, _EchoHalls, _OldestDoor, _Altar.

**Also needed:**
- two new mapsecs, `MAPSEC_EIGHT_ISLAND` and `MAPSEC_ABYSSAL_RUINS`;
- a region map spot (section 1, question 13), and `FLAG_VISITED_EIGHT_ISLAND`;
- a heal location;
- map previews for both;
- the island's story weather (it isn't in `sSunnyMapsecs` or `sRainyMapsecs` in `src/sevii_gyms.c`, so it would have none until added).

## 8. Build phases

Each phase ends on dev, tested headless.

1. **E1, the island.**
   - Maps: the chosen layout, the harbour, Center, the house, Billy's house shell, and the Lab shell.
   - The Lab's tiles (the chosen option, V2).
   - The ferry stop and the sailor's lines (`build_sevii.py`).
   - Mapsec, heal location, region map, map preview.
   - Islanders and the four Trainers.
   - Rerun the camera check on the real map.
2. **E2, Billy.** Selling (the relic list, prices, lines), the cases' metatile swaps, the bookshelves, the housekeeper, the
   Gold Bottle Caps. Relic Gold's price to 0. Take out the other Gold Bottle Caps (section 7).
3. **E3, the Lab.** Move Silph's fossil script to the Lab (with a choice when you carry more than one), give Silph's clerk the new
   words, then the Director, the restorer's Galar halves (if kept), the aide and the visitor.
4. **E4, the ruins' tiles.**
   - Repack gTileset_Underwater (the owner, question 5).
   - Add the Tanoby-chamber kit and doors, recoloured onto palette 12 (V2).
   - Check Orchid's six underwater maps still look the same.
5. **E5, air.** The step hook, `VAR_SEVII_AIR`, the two warnings, the faint-and-wake on Billy's beach, and the hatch.
6. **E6, the first half.**
   - The daily scatter (seed, spots, table).
   - Gate Hall, Rubble Hall, Still Room and Dark Gallery, with their Braille, lamps, items and weed.
   - Check that Strength, Rock Smash and darkness work underwater; Rock Smash already does.
7. **E7, the second half.** The Walk, Guardians' Hall, Echo Halls, Oldest Door, and Altar and Treasury, plus the current home.
8. **E8, the playtest.** Check that 300 steps of air (the owner's figure) lets a well-planned dive reach the Altar with a little to
   spare, tune the prices and the scatter, and check everything is reachable from a fresh save with the Navel Cup won.

## 9. Questions for the owner

### Answered (the owner, 25 Dec)

| # | Question | Answer, and what changed here |
|---|---|---|
| 1 | Which flag opens the island? | The Navel Cup won: `FLAG_SEVII_CUP_WON`. The sailor's lines name the Cup |
| 2 | Air | 300 steps, hidden, with only the two warnings |
| 3 | The Braille chart | None. Billy's bookshelf just has a book |
| 4 | Layout | B, with a staggered border: the reefs step in and out on every side, and so does the forest's edge (`island_B.png`) |
| 5 | The ruins' tiles | Repack gTileset_Underwater |
| 6 | Silt | No silt: items lie about at random, a fresh scatter each day, each item with its own rarity (section 3) |
| 7 | Prices | Billy, and the man in Orchard Avenue, are the only buyers. Relic Gold's price goes to 0 (section 4) |
| 8 | The set reward | Gold Bottle Caps, from Billy only. The four other places that give them change (section 7) |
| 9 | Billy's upstairs | None: the stairs are gone (`inside_billys_house.png`) |
| 10 | The Lab outside | Option 1, Sea-glass |
| 11 | Revived fossils | Lv 60. Silph in Tiksi stops waking fossils; the Lab does them all (section 5) |

### Still open

12. **Fossils from outside Kanto and Johto.** With Silph stopping, the Lab wakes all eleven (my reading). Keep that, or only the three
    Kanto fossils here? And the Galar halves (Dracozolt, Arctozolt, Dracovish, Arctovish): keep them with the restorer, or drop them?
13. **Where on the region map?** Spot A, east of Six Island as the owner said (my pick, with FireRed's island art copied over), or
    spot B, the unused island in the owner's picture, beside the Four-Five Strait?
14. **The sea floor's colours.** The owner's pieces on gTileset_Underwater's purple (A, my pick), or in the sheet's own teal (B)?

### What I've guessed (to check with the owner)

- **The Orchard Avenue buyer.** There's no relic buyer there today. I've made it the Antiques shopkeeper, with a new "Sell relics"
  service at half Billy's prices.
- **"Once a day" for the scatter.** A fresh scatter the first time you go down each day; the same day, what's left stays put, so you
  can't reroll by leaving.
- **The scatter's numbers**: twelve spots, the rarity table in section 3, and the fixed one-of-each items kept.
- **How many Gold Bottle Caps**: three for the first full set, one for each set after.
- **What replaces the other Gold Bottle Caps**: the Navel Cup gives an Ability Patch, Oriel three Bottle Caps, the stamp card a
  Bottle Cap, and Two Island's stall stops selling them.
- **All eleven fossils at Eight**, since Silph stops.
- **Silph's clerk's new lines.**
