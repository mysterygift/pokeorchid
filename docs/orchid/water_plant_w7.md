# W7: Marlin Co.'s warehouses and Matt's ship, as dungeons

A plan, written 25 December 2026, after four answers from the owner on the W7 mockups. It replaces the short version in `water_plant.md` ("Marlin Co. moves to the Industrial Park" and "The ship"), where the warehouse was one room and the ship four. Nothing here is built. Each puzzle gets proved by a program before its room is drawn, as the two plants' were.

**Approved, 25 December 2026.** Asked "Do the W7 dungeon plans work for you as drawn?", the owner answered "Yes, go ahead". So the questions below are settled as drawn: four warehouse maps, one per unit; Inka Gym's cranes as they are, on the ship and in Unit 1; eight parts on the ship. Matt gets his own overworld sprite and an updated battle picture ("He's had a tough few years and should look more rugged"), now on dev as `OBJ_EVENT_GFX_MATT` (palette tag 0x1177), and his battle picture is the owner's rugged option A on `TRAINER_PIC_AQUA_ADMIN_M`. The ship's Matt uses `OBJ_EVENT_GFX_MATT`, and so does every other place W7 puts him. The ship's length (question 3 under Part 2) is still open.

## What the owner asked for

- **Unit 2's way in:** "C, the shutter": the shed's own shutter raised over two squares (sheet 19).
- **The warehouses:** "Marlin Co's warehouse interior should be much bigger and the warehouses should be connected to each other in the industrial park, with players collecting different passcodes to proceed through the dungeon."
- **The ship's look:** "I prefer C for Matt's ship, but the exterior should be much bigger (we only need to see part of the big ship on screen), and when the player walks up to the ship to "enter" it transition to the deck map for the ship, which can lead to the interior maps for the ship as well." (sheets 23 and 24)
- **Inside the ship:** "I prefer B worn": the S.S. Tidal's rooms in grey steel and rust, palettes only (sheet 22).
- **More rooms:** "I'd also like the Bridge for Matt's ship, the engine room, the pump room, the canteen".
- **The ship as a dungeon:** "It should feel like the player has to navigate through all aspects of a large container ship, progressively gaining access to the rest as they go, solving complex puzzles using some new and existing components from the game leading to a confrontation on the bridge of Matt's ship."

## Rules for both

- **Never locked in.** Every locked door opens from the side the player is on, and every part has a way back to where they came in. A puzzle's moved pieces go back to where they started when the player leaves its map, as Inka Gym's machines and Strength boulders already do. Each puzzle is checked by a program for dead ends before it's built.
- **Hints, not tutorials.** One short nudge per puzzle, from somebody standing near its start, naming what the player can see. The nudges are listed below.
- **Reuse first.** The cargo room's pieces (`gTileset_ChanguCargo`) for the warehouses; the S.S. Tidal's rooms, worn, for the ship's cabins; the plants' valves, pipes and power boards; Inka Gym's cranes and belts. New pieces get a first pass, then the perspective, colour and shading pass, before the owner sees them.
- **Their own solutions.** The owner: "just make sure the puzzles have different solutions to the one's they're based on". Every puzzle that borrows a mechanic (Inka Gym's cranes, the valve hall's valves, the Power Plant's power sharing, Senoko's generator, Strength pushing, the belts) gets its own layout and its own solution, never the original's moves or order. Each puzzle's proof also plays the original's solution on the new layout and checks that it fails.
- **Dialogue** in full sentences, at most two lines per text box. Writing on walls and boxes is in the invented letters. Passcodes are digits.

## Part 1: Marlin Co.'s warehouses

**The idea.** Marlin Co. rents all four units at the Industrial Park, not just Unit 2, under four names, and has knocked them through inside. The park's other signs ("Deliveries round the back", "To let", "No entry") are its cover. Each unit has its own lock, and each unit's code is found in the one before.

**The way round.** In by Unit 2's shutter (south-west), then east to Unit 4, north to Unit 3, and west to Unit 1, where the office is. Unit 1's front door opens from the inside at the end, two squares from where the player came in. So the loop ends at the park, not back at the start.

| | Unit | Size | What's in it | The puzzle | It gives |
|---|---|---|---|---|---|
| 1 | **Unit 2, Marlin Co. Shipping** (in by the shutter) | 30 x 20 | Water drums on pallets to the roof, the dispatch desk, two grunts packing | **Pallets.** Pallets of drums pushed like Strength boulders, on a floor of yellow bay marks. They block the way to the dispatch desk. A pushed pallet stops at a wall or another pallet | **Code 1**, on the dispatch clipboard. It opens the steel door to Unit 4 |
| 2 | **Unit 4, "No entry"** | 28 x 18 | Sorting belts, a control booth, crates labelled for every town | **Belts.** The belts carry the player (the game's moving floors). A lever in the booth turns every belt round. The code is on a crate the player can only reach riding the belts one way, then the other | **Code 2**, stencilled on a crate. It opens the door to Unit 3 |
| 3 | **Unit 3, "To let"** | 26 x 18 | Dark, a generator, a mezzanine, a goods lift | **Power, as at Senoko.** The generator runs two things at once. The lights, the goods lift and the shutter to Unit 1 each need one. The code is on a whiteboard up on the mezzanine, which can only be read with the lights on, and only the lift goes up to it. A ladder comes down the mezzanine's east end, so nobody is stranded up there. With the lights off the player sees a small circle round them, as in a cave before Flash | **Code 3**, on the whiteboard. It opens the fire door to Unit 1 |
| 4 | **Unit 1, "Deliveries round the back"** | 30 x 20 | The loading dock, an overhead crane, the office upstairs | **One crane.** An overhead crane moves containers between three marked bays when the player works it from the floor (Inka Gym's crane, one of it). The containers block the stairs to the office | **The ship's papers** on the office desk, and the foreman. The front door opens from inside |

**Trainers:** eight grunts across the four units (two in each), and the foreman in Unit 1's office, at 44 to 46. The foreman is the last Trainer. He has the papers, and he's packing them when the player walks in.

**Nudges:**
- Unit 2, a grunt: "Those pallets only go where you push them. Mind you don't box yourself in."
- Unit 4, a worker: "Everything here goes round the belts. The booth turns them round."
- Unit 3, a grunt in the dark: "The generator won't run it all. Ask yourself what you need right now."
- Unit 1, a grunt: "The crane drops a box wherever there's a yellow mark."

**What's new:** a keypad by each locked door (one piece, three times), the pallet of drums as a pushable sprite, and the overhead crane's rail across Unit 1's roof. The belts, the generator, the doors and the crane's containers are the cargo room's and Inka Gym's.

**Keypads.** Reading a code sets a flag, and the keypad then says "You key in the code from Unit 2's clipboard." It never asks the player to remember or type digits. A keypad without the flag says "It wants a four-digit code."

**Questions for the owner:**
- Four maps, one a unit, or Unit 2 and Unit 4 on one map, as they share a wall?
- Should Unit 1's crane be Inka Gym's crane, which Frea's Gym introduces later? It works the same, which teaches the Gym early. The other choice is a plain hoist that lifts one container up and down.

## Part 2: Matt's ship

**The ship** is the container ship off Route 312, at the top of an outcrop of its own, the anchorage (sheet 34; first drawn on the route itself, sheets 23 and 23b). The player surfs to the landing at the foot of its ladder and climbs aboard: that warps to the deck map (sheets 24 and 24b). The deck leads below into the hold, pump room and engine room, and up through the tower: passage and cabins, canteen, bridge. **Matt is on the bridge.** The foredeck is part of the deck map, not a room of its own.

**The idea of the puzzles.** A ship full of water, at anchor, running on its own generators. Each part works the part after it: the deck's crane opens the hold, the hold leads to the pump room, the pumps cool the engine room, the engine room powers the tower's doors and lift, and the tower leads to the bridge.

### The way through

| | Part | What the player does | Opens |
|---|---|---|---|
| 1 | **The deck, amidships** (arriving by the ladder) | The tower's door, aft, is shut and dark: no power. The near walkway runs forward under the stacks, and a gate crosses it short of the bow. A grunt on watch | Nothing yet. The only way on is in among the containers |
| 2 | **The container stacks** (the deck map's middle) | **A maze in and on top of the stacks.** Bays of containers one, two and three boxes high stand across the deck, with gaps between them to walk down. Ladders climb onto some bays, and the player walks along their tops (a higher level, as on Fortree's decks). Two gantry cranes ride rails over them: each, from its cab's controls, lifts one container and sets it down at one of three or four set places (Inka Gym's crane rule), so a box can fill a gap to step across up top, or clear a gap below. The way through runs over and between the bays to the hatch forward | The forward hatch, down into the hold |
| 3 | **The hold** | Water tanks in rows, crates, empty cages. **Pushing crates** (Strength) down the aisles between the tanks, to make a way to the pump room's ladder and to a second way out back up to the deck (a short cut). One grunt has had enough, and lets the player by | The pump room. The short cut up to the aft deck |
| 4 | **The pump room** | **Valves and channels,** as in the Desalination Plant's valve hall: four pumps take water from the tanks to the bilge, the ballast tanks or the engine's cooling inlet. A channel with water in it can't be crossed and a dry one can, so each turn opens one way and shuts another | The engine room's watertight door, once cooling water reaches the inlet |
| 5 | **The engine room** | **Power, as in the Power Plant:** three generators, each started from its own panel once it has cooling water. The switchboard shares their power between the tower's door (on deck), the stairs' shutter up to the passage, the gate on the deck, and the canteen's lights. There's never enough for all of them, and sometimes one has to be turned off again to get back through a door | The tower, from inside (the stairs up), and the deck's gate |
| 6 | **The passage and cabins** (the S.S. Tidal's, worn) | Grunts throwing things into bags. Eight cabins. One has the chart with five places ringed, and the first mate's key card on the bunk | The bridge stairs, with the key card |
| 7 | **The canteen** | Somewhere to stop. The ship's cook isn't one of Torrent's and heals the player ("Eat something. You look like you've been in the bilge."). Two grunts on their break, both Trainers | Nothing: it's the rest stop before the bridge |
| 8 | **The bridge** | The wheel, the consoles, the windows onto the rain. The first mate, the last Trainer. Then **Matt**, at the windows | The end. Matt leaves over the bridge wing to the small boat, into the rain |

**Never locked in:** the ladder down to Route 312 stays reachable from the aft deck. The hold's short cut leads back to it from the middle of the ship. The tower's door, once powered, opens from either side. Every board and valve can be turned back. Crates and containers go back to where they started when the player leaves their map. The canteen's cook heals before the bridge.

**Nudges:**
- The deck, a grunt by the cranes: "The cranes only stop where the deck's painted yellow."
- The hold, the grunt who's had enough: "Push the crates down the aisles. They don't come back by themselves."
- The pump room, a crewman: "Water you can see is water you can't walk through."
- The engine room, an engineer: "Three generators, and every door on this ship wants one."
- The passage, a grunt: "The first mate never locks his cabin. He never leaves anything in it, either." (He has, this time.)

### Rooms and sizes

| Map | Size | Made from | New |
|---|---|---|---|
| The deck | 50 x 21 | The S.S. Anne's hull, rail, deck and deckhouse blocks (FireRed's `gTileset_SSAnne`), copied into a new secondary set and worn | Containers as 3/4 solids (tops seen), two gantry cranes, stack ladders, the forward hatch, the bridge tower, the gate |
| The hold | 34 x 20 | The S.S. Tidal's lower deck, worn | Water tanks, cages, the hold's ladder |
| The pump room | 24 x 16 | The Desalination Plant's valve hall: valves, handwheels, channels | Pumps (from the Power Plant's pump room) |
| The engine room | 28 x 18 | The Power Plant's generators and switchboard | The ship's engine block (V1, then V2) |
| The passage and cabins | 18 x 13, and 36 x 18 | The S.S. Tidal's, worn | The top of the cabin block, with plates and pipes |
| The canteen | 16 x 12 | The S.S. Tidal's rooms and the hawker centre's tables and counter | Little or none |
| The bridge | 20 x 10 | New | The wheel, the consoles, the wide windows (V1, then V2) |

Eight maps in `gMapGroup_Voyages`, which has five. The S.S. Tidal's own maps stay as they are: they're Tycoon Choi's ship.

**Trainers:** about twelve grunts across the ship, the first mate (46) and Matt (47 to 49, his team as in `water_plant.md`). With the warehouses' nine, that's about 23 Trainer slots, from the plain `// FREE` ones.

**Flags:** the three codes, the key card, the hatches and short cuts, Matt, and people to hide: about 16, from the free flags. The puzzles' moving parts live in temporary variables, as Inka Gym's do.

### Questions for the owner

1. The deck's cranes are Inka Gym's machines, before the player has seen Frea's Gym. Keep them the same (the ship teaches the yard, and the yard is the ship's water's destination), or give the ship a simpler crane?
2. Is eight rooms the right size, or should the hold and the pump room be one big room?
3. The ship's length. It's 46 squares, nearly three screens, with the S.S. Anne's own 8-square deck. Route 312 must go from 40 to 50 squares wide to hold it, the most a map 140 squares long can be ((50 + 15) x (140 + 14) = 10,010, under the game's 10,240). A 58-square ship, closer to a real container ship's shape, would need Route 312 shortened from 140 to 120 squares. Keep 46, or shorten the route? **The owner, 25 December 2026: "Matt's ship should stay 46 squares long."** Later the same day the ship moved to an anchorage of its own off the top of Route 312's west side (phase C, below), so Route 312 doesn't widen.

**Matt's sprite:** his own overworld sprite, `OBJ_EVENT_GFX_MATT`, is on dev, and the bridge mockups use it.

## Mockups

In `dev_scripts/water_plant/mockups/`:

- **Sheet 22b** (`ship_in2.py`): the worn rooms (B, picked) with the new pieces' second pass, V1 beside V2: the chart, a water tank, a cage two squares tall with its back bars set behind and its door open, and the top of the passage's cabin block. That top is a single plain white tile in the S.S. Tidal, as in vanilla Emerald; the worn copy gets plates, pipes and vents.
- **Sheets 23 and 24** (`ship_big.py`): the first pass of the ship on Route 312 and its deck map.
- **Sheets 23b and 24b** (`ship_v2.py`), V1 beside V2, at the scale of the owner's reference (`reference/ss_anne_bow_reference.png`, the S.S. Anne's deck in FireRed, its cells recovered in `reference/ss_anne_deck_frlg.bin`). The hull, rail, deck boards and deckhouse are the S.S. Anne's own blocks, worn to grey steel and rust: its bow as drawn, a straight side, and a blunt stern from its bow mirrored. Those blocks use only the S.S. Anne set's own tiles and one palette, so an Emerald copy needs no FireRed data. New, drawn as solids: the containers with their tops showing (lit left, darker right), the gantry cranes, the ladders up the stacks, the hatch, the bridge tower with its wheelhouse windows, bridge wings and funnel, the red boot-top and rust at the waterline, and the ship's ladder. 23b shows the frame of one screen: from the landing the player sees only the hull, as the owner wanted.
- **Sheet 25** (`warehouses.py`): the park and the way round the four units; Unit 2 with its pallets and Unit 4 with its belts, from the cargo room's pieces; the pallet of drums and the keypad, V1 beside V2.
- **Sheet 26** (`ship_rooms.py`): a cut through the ship with its eight parts numbered in order and how each opens the next; the container stacks, pump room and engine room in a first look, borrowed from Inka Gym's second hall, the valve hall and the generating hall in the ship's colours.

- **Sheet 27** (`warehouses2.py`): Unit 3 lit and dark, with the Power Plant's turbine as the generator, its panel and lift door, and Inka Gym's raised floor as the mezzanine; Unit 1 with Inka Gym's crane on a rail over three bays, and the deck's containers (sheet 24b's) in two of them, one in front of the office stairs. All borrowed except the ladder.
- **Sheet 28** (`ship_bridge.py`): the bridge V1 beside V2, the canteen, and the hold with its ladder. New pieces, V1 beside V2: the windows onto the rain (with a clear-view screen), a console, the wheel on its pedestal, the radar, and the ladder, which is used three times (the hold's short cut, the pump room, Unit 3). The rooms are the S.S. Tidal's own cells, worn; the canteen's serving counter is its long table, and the cook is the game's cook.

- **Sheets 29, 30 and 31** (`fill.py`, `dress.py`, `newbits.py`): every room filled out, after the owner's "you need to fill these rooms out much more". Each puzzle is where it was, and the dressing keeps to the walls, the corners and the floor no puzzle uses, so no way through is blocked. It's borrowed first, lifted off the game's own rooms:
  - from the airport tower: its consoles, radar, cabinets, cooler and sofas;
  - from the punks' den: its drums, sofa and workbench;
  - from the casino stores: their racking and cages;
  - from the hawker centre: its stalls, as the galley;
  - from the cold store: its ducts, fans and freezers;
  - from elsewhere: the Changu café's coffee counter, the boiler hall's pipes and gauges, the switching station's switchboard, the station's drinks machine, the S.S. Tidal's lifebuoys, and the forklift.

  On the ship they're worn to grey steel and rust. The new pieces, V1 beside V2 on sheet 31, are the shrink-wrapped stock, a grating, a tool rack, lockers, the captain's chair, a chart rack and trays.

**Budget of the filled rooms**, counted without the people (first counts, from `fill.py`):

- Unit 2, 30 x 20: 214 tiles (bare 77), 146 colours, 31 palettes by a greedy count (bare 10), 0 clashes
- Unit 4, 28 x 18: 174 tiles (bare 69), 105 colours, 17 palettes by a greedy count (bare 7), 0 clashes
- Unit 3, 26 x 18: 305 tiles (bare 171), 152 colours, 32 palettes by a greedy count (bare 18), 0 clashes
- Unit 1, 30 x 20: 322 tiles (bare 150), 172 colours, 32 palettes by a greedy count (bare 11), 0 clashes
- The hold: 259 tiles (bare 145), 61 colours, 17 palettes by a greedy count (bare 5), 0 clashes
- The pump room: 363 tiles (bare 222), 55 colours, 18 palettes by a greedy count (bare 4), 0 clashes
- The engine room: 252 tiles (bare 83), 47 colours, 13 palettes by a greedy count (bare 3), 0 clashes
- The passage: 111 tiles (bare 82), 42 colours, 7 palettes by a greedy count (bare 4), 0 clashes
- A cabin: 77 tiles (bare 60), 44 colours, 8 palettes by a greedy count (bare 6), 0 clashes
- The bridge: 316 tiles (bare 196), 73 colours, 21 palettes by a greedy count (bare 9), 0 clashes
- The canteen: 149 tiles (bare 31), 83 colours, 18 palettes by a greedy count (bare 2), 0 clashes

No 8 x 8 tile has more than 15 colours, so there are no clashes, and every room is well under a secondary set's 512 tiles. Each map can have its own set, as the plants' rooms do.

**Palettes are the risk.** The palette figures come from a quick greedy count, which is pessimistic: the bare rooms already count 2 to 18 that way, though they fit the game's 13. Even so, the dressing roughly doubles or triples every room. When a room is installed, every borrowed piece gets remapped onto the room's own colour ramps (the owner's rule for supplied art), and the real packer counts again. If a room still won't fit, its least useful pieces come out. The warehouses are furthest over, because their pieces come from the most places.

Every room in the plan now has a mockup. **Approved 25 December 2026:** "rest of the layouts are approved" (sheets 23b, 24b, 29, 30, 31), with two notes: the ship stays 46 squares, and the lockers are the hidden base's own ("also reuse the lockers from the base beneath changu cargo terminal"; `dev_scripts/airport_ops_tileset/kit.json`, "base lockers", and the cargo set's "lockers"), not sheet 31's new ones. The park's shutter: C2, from sheet 33. Next, as approved: prove each puzzle by program (checking that the original's solution fails on the new layout), then build.

## Built: phase A, the warehouses (25 December 2026)

All four units and Unit 1's office are in the game, in their own map group (`gMapGroup_MarlinCo`), each on its own secondary tileset made from the approved drawings (`dev_scripts/water_plant/w7_units.py`, packed by `w7_install.py`, maps by `w7_maps.py`). Each puzzle is proved on the dressed squares (`w7_proofs.py unit2|unit4|unit3|unit1`) and played through in the emulator (`play_unit2.py` to `play_unit1.py`).

| Unit | Proof | Where it differs from sheet 29 |
|---|---|---|
| 2, the pallets | 11 pushes, 1,030 states, none trapped; 5 of the 6 pallets move | The bay has more fixed drums than drawn: the proved layout needed walls |
| 4, the belts | 2 lever pulls, 12 rides, 90 steps, none trapped. Inka Gym's belts only carry containers, so the check against the original is that no fewer pulls will do | None |
| 3, the power | 9 moves, 37 states: the way through has to switch something off. Senoko Gym's way (switch things on, never off) gets nowhere | Switching the lights off reloads the room where the player stands (a quick fade), because the dark can't be drawn back in over a lit room |
| 1, the crane | 2 presses at two controls, 46 steps, none trapped. Inka Gym's way (one crane worked from its one control) gets nowhere: it takes both controls and the walk between | The crane's three bays are round the office stairs, not across the hall: the corridor in front of the stairs, the stairs' landing, and the passage from Unit 3's door. The containers are 2 x 2 and one high, and the crane is shown by its rail; Inka's tall jib piece doesn't fit bays this close together |

**Unit 1's office** is new: it had no drawing of its own. It's made from the control tower's office pieces (desk, filing, cabinet, cooler, plant, the window screen) and the keypad. The foreman (a grunt's sprite, as his battle picture is) stands behind the desk; the papers on it send the player to the ship (`FLAG_MARLIN_SHIP_PAPERS`), and a switch by the window raises Unit 1's front shutter (`FLAG_MARLIN_FRONT_OPEN`).

**Never locked in.** Every door the player came in by can be walked back through. Unit 1's crane remembers nothing once the player leaves, so once the office has been reached (`FLAG_MARLIN_OFFICE_REACHED`) the room loads with the container clear of the stairs.

**The park's shutter** is look C2 (sheet 33), as the owner picked it on 25 December 2026 ("actually C2 is better than C3"): the new water plant's shutter, two squares wide and two high, in both Unit 2's and Unit 1's openings. Raised, it goes up one square and its yellow and black striped bottom row stays in the opening's upper row (solid), with the dark doorway below. `dev_scripts/water_plant/w7_park.py --c2` installs it from the code that drew the sheet and checks the installed map against the sheet (0 pixels differ). Look A's block is no longer used.

## Built: phase B, below decks and the tower (25 December 2026)

The hold, the pump room and the engine room are in the game, in `gMapGroup_MarlinCo` with the warehouses (`MattShip_Hold`, `MattShip_PumpRoom`, `MattShip_EngineRoom`), each on its own secondary tileset cut from the source room and dressed as sheet 30 (`dev_scripts/water_plant/w7_ship.py`, packed by `w7_install.py Hold PumpRoom EngineRoom`, maps by `w7_maps.py`). Until the deck is built (phase C), the ways up to it go to Wavebreak Town. The proofs are `w7_proofs.py hold|pump|engine`; the emulator test is `play_ship_below.py`.

| Room | Made from | Proof | Where it differs from sheet 30 |
|---|---|---|---|
| The hold | The S.S. Tidal's lower deck (General + InsideShip), 17 x 13 | 3 pushes, 37 states, none trapped. A fourth drum is wedged against the tanks and never moves: it shuts the long way round, which needs no pushing at all | The bay is two aisles of six; the hold's crates were designed by hand, since a search over layouts took too long |
| The pump room | The Desalination Plant's valve hall (General + DesalinationInside), 37 x 22, its tiles and blocks as they are with the ship's palettes | 3 turns from where Torrent left the valves (water going to the outfall): valves 5, 1, then 5 back again. The valve hall's own answer sends the water through the filters and leaves the watertight door shut | Two cargo racks moved a square, off the step landings. The two tool racks and the bench taken out (no colours left for them). The cargo lockers and the cartons are steel instead of blue. 4,867 pixels moved to the nearest colour in their palette, the furthest by 51. Water that has been through the ballast tanks keeps General's own blue on four step squares, which can't be recoloured |
| The engine room | The Power Plant's turbine hall (Building + PowerPlantInside), 22 x 15 | 7 steps, 91 states, none shut in: all three generators on, the tower's door and the canteen's lights on, round by the deck. The stairs' shutter takes all three generators, so with it on the canteen stays dark and the bridge stairs can't be found | None |

**The rules, in the game.** The pump room's 64 settings are in `src/data/matt_ship_pumproom.h`, made from the valve hall's, and `src/marlin_co.c` paints them (`MattShip_PumpPaint`, `MattShip_PumpTurn`). Its valves are `FLAG_MATT_SHIP_VALVE_0` to `_5`. The engine room's generators (`FLAG_MATT_SHIP_GEN_1` to `_3`) only start once the inlet has tank water. The switchboard's four switches (`FLAG_MATT_SHIP_POWER_SHUTTER`, `_DOOR`, `_GATE`, `_LIGHTS`) cost 3, 1, 1 and 2 (`MATT_SHIP_COST_*`); a switch that doesn't fit stays off, and a generator can't be stopped while the switches draw on it. The lights cost 2, as they run the galley's cookers too, so that the stairs' shutter and the lights can't both be on.

**The tower** is in too: `MattShip_Passage`, `MattShip_Cabins`, `MattShip_Canteen` and `MattShip_Bridge`, each on its own secondary tileset from sheet 30's drawings (`w7_install.py Passage Cabins Canteen Bridge`). `w7_proofs.py tower` checks that every door, sign and person can be reached, and that nobody reaches Matt without passing the first mate; `play_ship_tower.py` plays it.

| Room | Made from | How it works | Where it differs from sheet 30 |
|---|---|---|---|
| The passage | The S.S. Tidal's corridor, worn, with the cabin block's top | Up from the engine room by the Tidal's stairs, open while the stairs' shutter has power; out by the stairs to the tower's door, open while the door has power. Three cabin doors and the canteen's | Four doors on the cabin block, as drawn, so three cabins and the canteen, not eight cabins. The north side's doors aren't used |
| The cabins | The S.S. Tidal's three lower cabins, worn | The middle one is the first mate's: the chart with five places ringed in red, and his key card on the bunk (`FLAG_MATT_SHIP_KEY_CARD`) | The two other cabins weren't drawn: they're the Tidal's, worn |
| The canteen | Sheet 30's, on the Tidal's blocks | Lit only while the canteen's switch is on (otherwise as dark as a cave before Flash). The cook heals only then. The dark doorway behind the galley goes up to the bridge, with the key card and the lights on | The cook is talked to over the counter |
| The bridge | Sheet 30's, on the Tidal's blocks | The first mate sees the player at the top of the stairs. Matt is at the windows; once beaten he leaves by the wing door (a fade), and `FLAG_MATT_SHIP_DEFEATED` moves the story on to stage 7 (`src/water_plant.c`) | Matt doesn't walk all the way to the wing door: the drawing has a water cooler and the radar in the way, so he goes a step towards it and the screen fades. Only three of the consoles have floor in front of them to read from |

**Trainers:** three grunts below decks (`TRAINER_GRUNT_MATT_SHIP_1` to `_3`), two in the passage and two on their break in the canteen (`_4` to `_7`), all Lv 46 to 47; the first mate (`TRAINER_MATT_SHIP_FIRST_MATE`, 46 to 47), and Matt (`TRAINER_MATT_SHIP`: Pelipper 47, Crobat 47, Alolan Muk 48, Ferrothorn 48, Basculegion 48, Swampert 49), from the plain `// FREE` slots 682 to 691 and 812.

**Since phase C** the hatch, the hold's short cut and the tower's door lead to the deck (below).

## Built: phase C, the deck and the anchorage (25 December 2026)

**The deck** (`MattShip_Deck`, 50 x 21, its own secondary `gTileset_MattShipDeck`: 491 tiles of 496, 306 blocks, 7 palettes, no colour merged) is drawn and proved in `dev_scripts/water_plant/w7_deck.py` and packed by `w7_install.py Deck`, which checks every state against its drawing. The containers are the cold storage's (`gTileset_ColdStorage`, the owner: "the cargo containers on the ship can be the same ones found in the cold storage map"), in five bays one to three high. Two gantry cranes work on Inka Gym's rule. Each steps its box round three yellow marks, one step a press at a control on its near legs (`VAR_TEMP_1` and `VAR_TEMP_2`), and its boxes' tops are walked on at height 5. Its states are in `src/data/marlin_co_deck.h`, painted by `MarlinCo_PaintState`, which now paints a square's height too.

| | |
|---|---|
| The way through | Arrive amidships by the ship's ladder. Only crane 2's control can be reached. Crane 2, then crane 1, opens a way over the stacks to the forward hatch and down into the hold: 2 presses, 50 steps, 1,176 states, none shut in. Either crane alone gets nowhere |
| Power | The gate across the near walkway (`FLAG_MATT_SHIP_POWER_GATE`) and the tower's door (`FLAG_MATT_SHIP_POWER_DOOR`), both from the engine room's switchboard. With the gate powered, the player gets back aft from the hatch with one press. Without it they stay on the bow, with the hatch and the hold's short cut as the way back |
| Warps | 0 the ship's ladder, down to the anchorage; 1 the tower's door, to the passage; 2 the forward hatch, to the hold; 3 the hatch at the stern, the hold's short cut |
| People | The watch grunt by the ship's ladder (`TRAINER_GRUNT_MATT_SHIP_8`, slot 813), a grunt up on the stacks (`_9`, slot 814), both Lv 46 to 47, and a crane hand: "The cranes only stop where the deck's painted yellow." |
| Weather | Rain, a route-type map (the doc's "windows onto the rain") |

**The anchorage** (`Route312_Anchorage`, 61 x 33, the deck's own tileset, no new tiles) replaces widening Route 312. The owner asked that the player "should not be able to surf around the boat", with "ocean/rocks around the top (like the small rocks used to border ocean routes)". So Route 312 stays 40 wide on Tosa Port, and joins at the top of its west side (its rows 0 to 4, by Wavebreak Town's shore) to an outcrop of open ocean with the ship at its top (`dev_scripts/water_plant/w7_cove.py`, sheet 34). Round the ship is a single line of Emerald's sea rocks, with only water behind (the owner: "stagger that rock border to make it more of an arc, and more varied/naturalistic", "a single layer thick of rocks on the border with just water behind"). The line is reefs and now and then a brown rock, each touching the last. It wanders, swells over the cranes and the tower, and comes down onto the hull at bow and stern, then runs along both banks of the channel to Route 312. Only the channel along the south face can be reached, and from it the landing at the foot of the ship's ladder, which runs straight up the hull (the owner: "the ladder on the ship should run straight upwards not at an angle"). The stern is ten squares from the join, so the ship is never drawn with Route 312's tiles. The proof is `w7_proofs.py anchorage`.

**Tests:** `w7_proofs.py deck anchorage`. The emulator test is `play_ship_deck.py`. It goes up the ship's ladder from the anchorage and down again, every deck square against the proof's, the tower's door unpowered, the watch grunt's battle, both cranes pressed where the proof presses them, over the stacks, down the hatch, and back up with the gate and door powered, aft with one press and into the passage.
