# Battle Resort and joining up Pokétopia

A plan (started 16 December 2026). Every phase is built: the coast road, the avenue and its gateway, the Night Safari's entrance, the Battle Park as a theme park, the boardwalk, the resort as a sleepy town, the villa's four rooms to furnish, the housewarming party that brings the Ribbon Syndicate, and the contest hall. So are Pak and the guards (P2), who come last in the story. For testing, the villa's keys can still come from the debug menu ("Villa: keys, or start over"). It covers two things: how the places on Pokétopia island connect, and Battle Resort, the new town where Tycoon Pak hides and Villa de Pula stands.
The story behind it is in `pinestamp_tycoon.md`, under "For later: Tycoon Pak and Tycoon Choi".

Mockups: `dev_scripts/battle_resort/mockups/`. The resort and the boardwalk are the `r2_` files, drawn by `layouts.py` and `houses.py`. The island and the avenue are the `r3_` files, drawn by `bigisland.py`. They change nothing in the game.

## Decided already (the owner)

- The **Battle Park opens after Tiksi**. Both the park and the resort are shut until Matt is beaten on Mt. Drake (`FLAG_TEAM_TORRENT_FINISHED`). To open both for testing: debug menu, Flags & Vars, "Toggle Battle Park".
- **Battle Resort** is a small resort near the Battle Park, with **Villa de Pula** in it.
- The player gets the villa's keys by beating **Pak**, which ends the game's story. He hides in the villa itself, and the player has to **fight through his guards** to reach him.
- Moving in attracts people, who set up a **ribbon syndicate** and **Pokémon contests**.
- The **Battle Park is part of the same, much bigger island**, reached up an avenue. One standard gatehouse stands at the top of it, so the two maps' tilesets never meet.
- The **Battle Park should feel like a theme park**, and each facility is called an **"Attraction"**. The layout in `r3_3_theme_park.png`, with its buildings, is approved.
- The **Night Safari** is entered from **Pokétopia Gate**, through the Safari Zone building in the Lilycove tileset.
- The resort is an **islet of its own**, reached by a **boardwalk route** from **Corral City**, full of trainers and holidaymakers.
- **Layout B, the cove:** the villa alone on its headland, the town stepping up in terraces across the water.
- **Villa de Pula** stands on its own hill, with a **pool**, and looks modern and sleek.
- **Two house designs** (white and grey) do for the whole town. The villa has an exterior of its own, and the ribbon syndicate uses the **Battle Palace's** building.
- The resort has a **tileset of its own**. Buildings may share pieces, and existing tiles come first.

- The **Battle Market** stays in the park, and the Pokétopia Pass says so.
- The **Ferris wheel** goes beside the Spire, in coral and white.
- **Pak's guards** are as planned below: eight, in seven battles.

Everything else below is a suggestion.

## The island today

This is how it was before phase B1.

**You couldn't walk between any two places.** No map on the island connects to another, except the Night Safari's own trails.

| Place | Size | How you get in | What it's missing |
|---|---|---|---|
| **Pokétopia Gate** | 32 x 30 | Train from Juran City | Its road runs off the east edge and stops. Nothing to do but pass through |
| **Corral City** | 44 x 42 | Train from the Gate | Its road runs off the west edge and stops. The marina people talk about isn't drawn. The south third is bare grass |
| **Battle Park** | 56 x 44 | Through the lodge at the Gate | A plain paved square with doors round it. Nobody to battle or talk to apart from three people |
| **Night Safari** | 5 trails and a rest house | Lodges in Corral City and the Battle Park | Nothing. But a player can walk in from Corral City and out into the Battle Park |

The two loose ends of road look as if they were meant to meet.

### Faults found on the way

Found by reading the maps and scripts. Phase B1 fixed 2 to 5, and the resort's Exchange Corner fixed 1.

1. **Battle Points can't be spent.** The facilities hand them out, but the prize counters and the move tutors who take them are in the old Battle Frontier, which nothing leads to any more.
2. **Teleport can land you in the old Battle Frontier.** The Battle Park's Pokémon Centre still sets its return point on the old map outside. Blacking out is fine, because that puts you inside the Centre.
3. **The Night Safari is a back door.** Once the Battle Park's entrance is shut until after Tiksi, a player could still get in from Corral City through the safari lodge. Both doors need the same check.
4. **The sign at the Gate says "Five facilities".** The park has six: Factory, Spire, Dungeon, Club, Market and Garden. It becomes "Six attractions".
5. **The Pokétopia Pass says the Battle Market is in Bura City,** but the park has a door to it. One of them has to change.

## Joining it up

See `r3_1_big_island.png`. The Gate, the Battle Park, Corral City and the resort become one walk. The only door is the gateway at the top of the avenue.

1. **Coast road**, from the Gate to Corral City.
2. **The avenue**, north from the coast road into the Battle Park.
3. **Boardwalk**, from Corral City's beach to the resort.

### The coast road and the avenue

Built: `PoketopiaCoastRoad`, 40 x 50 tiles, installed by `dev_scripts/battle_resort/install_coast.py` and drawn in `installed_PoketopiaCoastRoad.png`. The mockup, `r3_2_avenue.png`, shows the open front it had before the gateway.

- **The coast road** steps once on the way across, because the two towns' beaches are at different heights. It has a patch of grass (Lv 33 to 37), and four trainers: a Pokéfan, a Beauty, a Tuber and a Swimmer, Lv 33 to 36.
- **The avenue** is five tiles wide and lined with trees. It climbs a flight of steps through a low cliff, so the Battle Park stands above the towns.
- **The gateway** is the same gatehouse the other routes use, inside and out. It stands at the top of the avenue and leads into the park.
- **The little house inside the park** is the other end of it, until the park is redrawn.
- **The attendant who gives out the Pokétopia Pass** stands at the gateway's counter. They can keep people out until after Tiksi.
- **The trees round the edge are only a border.** They make the island look big on the mockup, but there's no new land to explore in them.
- **The coast road is open from the start.** Corral City is already one train stop away, so walking there skips nothing. Levels should sit with Corral City's: the wild Pokémon in its water are Lv 34 to 40.
- **Corral City's marina** is still talked about and still not drawn. The boardwalk takes over its job, so it can be a small jetty or a changed line of dialogue.

- **The name that comes up** as you walk on is "Pokétopia Gate". A name of its own would need a place on the region map.

### The Battle Park as a theme park

Built, from `r3_3_theme_park.png`; `installed_PoketopiaPark.png` is the map as it stands. 64 x 76 tiles, where the old one was 56 x 44. Every piece of it is already in the game. Most come from the old Battle Frontier maps, which nothing leads to any more.

The gateway's back wall goes at the bottom, and you come in under an arch, walk up a **main street** of stalls, and reach the **hub**, a chequered plaza with the Spire standing over it like a castle.

| Attraction | Building | Where |
|---|---|---|
| **Battle Spire** | The tower, as now | At the end of the main street |
| **Battle Club** | The old Battle Dome, as a concert hall | Top left |
| **Battle Dungeon** | A cave in a rocky knoll deep in the woods, under a stone arch with a torch either side (it was a giant Seviper's mouth till 2026-12-25) | Top right, up a trail through the trees |
| **Battle Factory** | The old golden Battle Factory | Left |
| **Battle Garden** | The Japanese hall, with hedges and flowers round it | Right |
| **Battle Market** | A big top with food stalls and parasol tables | Bottom right |

- **Main street:** game booths, sweet stalls, flowerbeds, flags, a balloon seller, and Pokémon to have your photo taken with.
- **The Pokémon Centre** is the park's first aid post.
- **The pyramid isn't used.** The palace isn't used either, so the ribbon syndicate has it to itself.
- **What people say:** "facility" becomes "attraction" on the Gate's sign, and for the attendant, the park's guide and the signs outside. "Pick a door" becomes "pick a ride".
- **The Ferris wheel** stands beside the Spire, coral and white, and turns all the time. An attendant and a small boy stand in front of it. You can't ride it.
  - Art: `wheel_depth.py`, after the owner's perspective pass. Mockups: `r4_*` (the three designs), `r5_*` (the one built).
  - `install_wheel.py` put it in. It takes the squares at columns 40-47, rows 8-17, where a hedge, some flowers and three trees stood. Only the platform is solid; you can walk behind the wheel.
  - It turns 4 degrees every 8 frames. 18 pictures bring it round to the same colours. They're in `data/tilesets/secondary/battle_park/anim/wheel`, and `TilesetAnim_BattlePark` copies 197 tiles at a time.
  - Those 197 tiles have to sit together, so they took the end of the park's secondary tileset, and the tiles that were there moved to the primary. 29 tiles and 17 blocks are left.
- **The Battle Dungeon** (2026-12-25, V2 picked by the owner) matches its map preview: a cave in a grey-stone knoll, a stone arch with a keystone over the door and a torch on a post either side.
  - It's in the north-east corner, door at (55, 7). From the plaza a trail goes in at (56, 21), north to a ride, west along it, up a lane beside the Ferris wheel into a glade, and east to the cave: about 30 steps. Column 47 is left to the wheel.
  - Art: `dungeon.py` (the knoll drawn as solids, the arch, torches, trail and woods). Mockups in `mockups/dungeon/`: `v1_pieces.png` (two colourings), `v2_map.png` (the one built). `install_dungeon.py` put it in.
  - 140 tiles (15 of them in the primary) in the Seviper's old slots and the free ones, 43 blocks in the Seviper's. Palette 6 is the stone's; the flames are in `06.pla`, so they stay lit at night. 17 tiles and 31 blocks are left.
  - The door is still warp 2, so the Pyramid lobby's exit still lands there. Don't rerun `install_park.py` now: it would bring the Seviper back.
- **The Dungeon's inside** (2026-12-25, look A V2 picked by the owner) is a cave too: the cave's rock walls (gTileset_Cave's Lost Cave pieces) with the Pyramid's grey flagstones, stairs and fire grates, and the Pyramid's sandstone kept where it was (look A).
  - The lobby: rock walls, six wall sconces in the fire grates' colours, the outside's arch over the way down. Every event cell and scripted walk is where it was; the edge columns and the bottom row are wall now, but for the way out.
  - The floors: still the 16 squares and the floor code's fixed tiles (0x28D floor, 0x28E way down), repainted in place. The walls are low rock ridges and the way down a hole with a ladder. The ridges are two layers: flagstones and shadow in palette 6, which each floor tier swaps, and the rock above in a palette of its own.
  - Floor 30 is a chamber over Lavaridge's lava: a flagstone dais for the Master under the arch, a causeway lined with fire grates, sconces on all three walls, the lava lighting the walls' feet. The lava animates (Lavaridge's frames, slots 1-4, palette 9, queued in `TilesetAnim_BattlePyramid`). Its attendant is elevation 4 now, like every cell it walks.
  - Art: `dungeon_inside.py`; mockups in `mockups/dungeon_inside/` (`v1_*` both looks, `v2_*` the one built, `ingame.png`). `install_dungeon_inside.py` put it in (run once: it asserts the old lobby). gTileset_BattlePyramid: 200 new tiles (147 slots left), palettes 9-11 (12 free), 293 metatiles.

### The Night Safari

Built. The Safari Zone building stands in Pokétopia Gate where the Battle Park's lodge is now, on the same path.

- **It's the only way in.** The lodges in Corral City and the Battle Park are gone. Corral City's house is now somebody's home, `CorralCity_House4`.
- **The inside and the trails don't change,** except that the way out always leads to the Gate.

### The boardwalk

Built: `ResortBoardwalk`, 58 x 58 tiles, over open sea. `installed_ResortBoardwalk.png` is the map as it stands; `r2_4_boardwalk.png` was the mockup.

- **Two ways round.** From the snack stalls you can take the short way north, or the long way round a lagoon. They meet at the big deck.
- **18 trainers, Lv 64 to 67,** because it opens after Tiksi (trainers there reach 69, and Matt 72). Four are swimming and two are in rowing boats. Another 14 people only talk.
- **Two stallholders** sell cold drinks and sweets that heal.
- **Off to the side:** a sandbar (a Star Piece), moorings to the north (a PP Max), and a fishing pier.
- **Surfing and fishing:** Lv 60 to 66 with Surf or the Super Rod, with Lapras, Palafin and Milotic.
- **Corral City's wood carries on** down the route's west side, so the town doesn't end at a straight edge of water. The beach runs on for 8 tiles, then the decking starts.
- **Corral City's sailor** now tells people about the boardwalk instead of a marina that isn't drawn.
- **When it opens:** with the resort and the Battle Park, after Tiksi. Until then it's shut at the east end of Corral City's beach:
  - **An attendant** there says the resort opens on the same day as the Battle Park. A column of triggers, down the beach and across the water, turns back anybody walking or surfing east. It's the only way in.
  - **Heading west is always allowed,** so a save that's already out there can walk or surf home. The villa's furniture isn't touched.
  - **Nobody can fly to the resort** until it opens, even on a save that has been there (`CanFlyToLocation` in `src/region_map.c`).

## Battle Resort

Built as the sleepy town: `BattleResort`, 66 x 64 tiles. `installed_BattleResort.png` is the map as it stands. `r2_2_layout_b.png` was the mockup, and `r2_3_quiet_to_full.png` shows the day the player gets the keys beside the finished town. The boardwalk arrives at the bottom.

| Level | Building | Before Pak is beaten | Afterwards |
|---|---|---|---|
| **Beach** | Café | Open. One battle a day with a guest | The same |
| **First terrace** | Exchange Corner | Open. Battle Points buy prizes and moves, which fixes fault 1 | Grander furniture for Battle Points |
| | House | Shut up | Furniture dealer |
| | Holiday house | Somebody to talk to | The same |
| **Second terrace** | Inn | Open. Bills and gossip that lead to Pak | Guests who come to see the villa |
| | Holiday house | Somebody to talk to | The same |
| | The old palace | Shut up | Ribbon syndicate |
| **Top terrace** | House | Shut up | Contest hall |
| **The headland** | Villa de Pula and its pool | Guarded: "The owner isn't receiving visitors" | The player's |

What's in the game:

- **Café Kopi Kosong** (`BattleResort_Cafe`): one battle a day. The guest depends on the weekday: Madam Ong (Mon, Fri), Lester (Tue, Sun), Rukmini (Wed, Sat) or Amir (Thu), Lv 68 to 70, four Pokémon each. Same room as the Changu café.
- **The Cove Inn** (`BattleResort_Inn`): a free rest for the team. Blacking out still goes to the last Pokémon Centre, because the resort has none. Fly lands at its door.
- **Exchange Corner:** the old Battle Frontier's room and its four counters, moved here, with the two move tutors who also take Battle Points.
- **Two holiday houses** (`BattleResort_House1`, `_House2`), with people who want a chair to sit on and a Contest to watch.
- **Four shut buildings:** the furniture dealer's, the palace, the contest hall and the villa. The first three have a line each when you try the door.
- **Two guards:** one on the little bridge and one at the villa's steps. They say the owner isn't receiving visitors. You can surf round the bridge, so the one at the steps is the one that counts. A hedge by the spring stops anyone climbing the waterfall and walking on to the villa's lawn.
- **The north shore is a belt of trees,** and the waterfall is fed by a spring. The mockup had grass cut off at the sea and a fall from nowhere.
- **Region map:** Battle Resort is the square two above Corral City, with the boardwalk between them.

Files: `resort.py` draws the two maps, `pack.py` turns a drawing into a tileset and a map, `install_resort.py` writes them. Don't run the last one again once the maps have been edited in Porymap.

- **The villa is in sight from the start.** You reach it last, over a small bridge and up its own steps, past a raked gravel garden.
- **When it opens:** with the Battle Park, after Tiksi.
- **Pak's trail:** the Battle Park's bills are sent to the villa. The last battle, the keys and the villa are all in one place. See "Getting to Pak".
- **The lodge to the Battle Park is dropped.** It doesn't make sense on an islet.

### Getting to Pak

The guards are the owner's idea. The details are suggestions. **The full plan is in `tycoon_pak_last_battle.md`,** which has the last word where the two differ.

| Where | Guards | |
|---|---|---|
| The little bridge | 1 | Turns everyone away until the bills lead the player here. Then it's the first battle |
| The villa's steps | 1 | Can't be avoided |
| The gravel garden | 1 | Walks up and down. Can be slipped past |
| The poolside | 1 | Off duty on a lounger. Only fights if you talk to them |
| The hall | 2 | A double battle in front of the inner doors |
| The lounge | 1 | Stands among the dust sheets, and looks like one until you pass |
| The bedroom | 1 | Beat them and the bed heals your team |
| The trophy room | Pak | The last battle |

- **Eight guards in seven battles,** five of which you have to fight.
- **Beaten guards stay beaten,** so the player can walk back to town to heal and pick up where they left off.
- **Who they are:** hired muscle, so Black Belts, Battle Girls and Ace Trainers. Those have sprites already.
- **No new rooms.** It uses the villa's own four, so the player fights through the house they're about to own.
- **Afterwards** the guards are out of work. One could stay on as the villa's doorkeeper, and others turn up round the town.

### How it grows

Each step waits for the player to leave and come back, so the change is seen on arrival.

| Step | What brings it on | What changes |
|---|---|---|
| 1 | The keys | The villa opens. Dust sheets in every room |
| 2 | One room furnished | First visitors, and the furniture dealer |
| 3 | Two rooms, and a housewarming party | The ribbon syndicate. More people on the terraces |
| 4 | Every room | The contest hall, yachts in the cove, a full beach |

"Furnished" means at least eight pieces in a room, out of the sixteen it can hold.

**The villa has four rooms:** a hall, a lounge, a bedroom, and a trophy room for ribbons and Battle Park symbols. Who comes to the party depends on who the player has helped: Pinestamp's farmers, the League, Shelly.

**All four steps are built** (`src/villa.c`).

- **Step 1** is the keys (`FLAG_VILLA_KEYS`). The villa's door opens, both guards go, and the Lass asks what it's like inside.
- **Step 2** (`FLAG_VILLA_HAS_VISITORS`) starts when one room has eight pieces and the player comes back from outside the town. Stepping out of a door doesn't count.
  - Four visitors arrive: two on the villa's step, who name your best room, one by the gravel garden and one with a camera.
  - The furniture dealer opens (`BattleResort_FurnitureDealer`), and two townspeople notice the change.
- **Step 3** starts with the party. With two rooms furnished, the visitor on the villa's step offers to invite everybody.
  - Guests stand round the lawn and the pool, with music, until the player leaves the town (`FLAG_VILLA_PARTY`).
  - **Who comes:** Madam Goh, the inn's chef, a reporter and a dancing Ludicolo always. Uncle Seng and Deng if their numbers are in the Rotom Phone, Haru once he's been beaten, and Shelly if the player beat her in the Juran casino.
  - When the player comes back, the Ribbon Syndicate has the old palace (`FLAG_RESORT_HAS_SYNDICATE`), and four more people and Pokémon stand about the terraces.
- **Step 4** (`FLAG_RESORT_HAS_CONTESTS`) starts when all four rooms have eight pieces and the player comes back from outside the town. It doesn't need the party to have happened.
  - The contest hall opens, with a reporter, an usher and a contestant outside it.
  - Four more yachts are moored in the cove. They're the one at the jetty again, put down by `Villa_OpenDoors`, so they aren't in Porymap.
  - Eight people and Pokémon come to the two beaches and the jetty, and three townspeople notice.
- **Steps never go back.** Packing the room away again doesn't send anybody home.

### The villa's rooms

Built: `BattleResort_VillaHall`, `_VillaLounge`, `_VillaBedroom` and `_VillaTrophyRoom`. `installed_villa.png` shows them as they stand. The mockups are `v1_1_rooms_pass1.png` (plain drawing), `v1_2_rooms_pass2.png` (perspective, shading and colour) and `v1_3_rooms_dust_sheets.png`. They went in without the owner's pick, so that the work could carry on.

| Room | Squares | What's fixed | Under its dust sheets |
|---|---|---|---|
| Hall | 15 x 11 | Front step, a door to each of the other rooms | 2 Comfort Chairs |
| Lounge | 16 x 12 | Sliding glass on to the pool and the sea, a bookcase | A Comfort Desk, 2 Pretty Chairs, a Round TV |
| Bedroom | 12 x 10 | The bed, which heals the team | A Cute TV |
| Trophy room | 13 x 11 | A case for ribbons, two shelves for Battle Park symbols, a red carpet for Pak's battle | 2 Heavy Chairs |

**Furnishing works like the farm cottage,** with the same code (`src/cottage.c`) and the same furniture. Each room holds 16 pieces and has a catalogue on a stand. A piece that's out in one room can't be put out in another until it's packed away, and nothing can be put where it would shut the player in or block a door.

Assumptions, made without asking the owner:

- **The colours are the outside's:** white plaster, cedar slats and dark metal. No room in the game looked like that, so the walls, glass, doors and floor are new.
- **The inner doors lead to the trophy room.** The lounge is on the left of the hall and the bedroom on the right.
- **Dust sheets come off a room at a time,** when the player says so. What was under them goes into the catalogue. If that's full, the rest is lost, and the game says so.
- **The dealer sells what Pinestamp doesn't:** five kinds of chair and desk, three TVs, mats, cushions and a poster, at the usual prices. The showroom is drawn out of the same furniture.
- **The catalogue is in every room,** not only the lounge, so nobody has to walk back to it.
- **The ribbon case** counts every different ribbon on the player's Pokémon, in the team and in the PC, once the Syndicate has come. The cups only have a line.

**In the save:** each room has one of the 20 secret base slots, the last four (16 to 19). The cottage keeps the first. Mixing records now fills 15 other people's bases instead of 19, and a friend's base that an old save kept in one of those four is cleared the first time the player walks into that room.

**The tileset:** `gTileset_VillaDePula`, one for all four rooms and the dealer's shop. The furniture needs blocks 0x200 to 0x343 and palettes 6 and 11, so the rooms had 188 blocks, 413 tiles and five palettes to themselves. They use 154 blocks and 311 tiles. `villa_install.py` wrote it and the nine layouts. Don't run it again once the rooms have been edited in Porymap.

**Flags:** 0x293 to 0x299. Tests are in `test/villa.c`.

### The Ribbon Syndicate

Built: `BattleResort_Syndicate` (the hall) and `BattleResort_SyndicateSpa` (the water garden). Both are the old Battle Palace's rooms, copied, with the score machines and the battle doors taken out, so there's no new art. The code is `src/ribbon_syndicate.c`.

| Who | What they do |
|---|---|
| **Doorkeeper** | Makes the player a member for showing one ribbon, then steps aside from the garden's door |
| **Seller** | The Gorgeous Ribbon for ¥10,000, the Royal for ¥100,000 and the Gorgeous Royal for ¥999,999, as in Platinum. Members only |
| **Registrar** | Reads out every ribbon a Pokémon has. Nothing else in the game shows them |
| **Old woman in the corner** | The Effort Ribbon, for the Pokémon at the front when its training is maxed out. Nobody else gives it |
| **Spa attendant** | One treatment a day for ¥8,000: 40 more friendship |
| **Footprint reader** | The Footprint Ribbon, for a Pokémon that couldn't be fonder of the player |
| **Madam Goh** | The Syndicate Ribbon, for a Pokémon with ten |

Assumptions, made without asking the owner:

- **One ribbon is enough to join.** The Champion Ribbon does it, so nobody who has finished the League is turned away. Platinum asks for ten, but before the contests are open there are only six to be had.
- **Ten for the Syndicate Ribbon** needs at least four from the contests: without them a Pokémon can have the Champion, Effort and Footprint Ribbons and the three for sale. The Battle Tower's two belong to its old lobby, which nothing leads to.
- **The ribbons use slots the game never gave out:** Marine, Land, Sky, Country and World. National and Earth are still spare, and one would suit Pak. The save is the same size.
- **They have no pictures.** Nothing in the game draws ribbons any more.
- **Madam Goh** is a new name.

**Flags:** 0x29A to 0x29C, and the daily 0x935.

### The contest hall

Built: `BattleResort_ContestHall`. It's the lobby that contests used to have, put back with the doorway, machine and blender for linked contests taken out. Contests themselves never left the game: only the way in had gone. There's no new art.

| What | |
|---|---|
| **Reception** | Five contests, four ranks, and the Pokéblock Case for free. The old flow, in `data/scripts/contest_hall.inc` |
| **Berry Blenders** | Three, for one, two or three partners. The farm's Berries finally have a second use |
| **The judge** | Reads out a Pokémon's condition, how many more Pokéblocks it will eat, and which contest each of its moves suits (`src/contest_lobby.c`). The summary screen hides all of that (`C_HIDE_CONTEST_DATA`) |
| **Frames on the left** | The last four winners, whoever they were |
| **Frames on the right** | The player's own portraits, one for each contest. The artist offers one after a Master Rank win with 800 points or more, and gives the Artist Ribbon with the first |
| **Leaflet** | How to start: blend, feed, show the judge, enter |

Assumptions, made without asking the owner:

- **Contest data stays hidden in the summary screen.** The Orchid summary has no contest page, so the judge does the job.
- **Portraits hang in the hall,** as there's no museum for them.
- **Opponents and prizes are Emerald's,** with Hoenn Pokémon and Trainers. Rewriting them is a job of its own.
- **No linked contests.** The counter for them isn't there.
- **Text in capitals** (POKéMON, CONTEST, BERRY) was put in ordinary case in the contest and blender scripts, the rank and contest names, and everywhere a Pokéblock's named in an item or its case. The old one-piece "POKéBLOCK" was hard to read in the new font. The contest and blender screens themselves still have some.

**Flags:** 0x29D.

## What it needs

| | |
|---|---|
| **Maps** | Coast road with the avenue, boardwalk, resort, and inside: inn, café, Exchange Corner, two holiday houses, furniture dealer, syndicate, contest hall and the villa's four rooms. About 15, in a map group of their own |
| **Tileset** | A new one for the resort, `gTileset_BattleResort`. The count is below |
| **At the edges** | Each map draws its neighbour with its own tiles, so only sea, sand and decking go near a join, and the decking keeps Tosa Port's tile numbers |
| **Save** | Done for the villa: four of the 20 secret base slots, and seven flags. The save got no bigger |
| **Region map** | Done: the two squares above Corral City |
| **New art still to draw** | None for the villa. V2 and V3's rooms should come from pieces already in the game |

### The Battle Park's tileset

- The park has a pair of its own: `gTileset_BattlePark` and `gTileset_BattleParkPrimary`. The second is `gTileset_General` with the pieces the park doesn't use taken out. It works because the park only meets other maps through doors.
- That makes room for everything on the mockup, so **all seven stall designs stay**. General's pieces keep their numbers and their moving flowers.
- **Room left after the Ferris wheel and the Dungeon:** 17 tile slots and 31 blocks. Palette 6 is the Dungeon's stone.
- Every piece keeps the tiles and colours of the map it came from. Only eight small tiles on the arches, and two by the Garden, are matched to near colours.
- If `gTileset_General` is redrawn one day, the park's copy won't follow by itself.

### The Gate's tileset

- The Safari Zone building needs 34 tiles and a palette of its own. Tosa Port's tileset has no palette free.
- So the Gate and the coast road have `gTileset_PoketopiaCoast`: a copy of Tosa Port's, with the harbour pieces they don't use swapped for this building and the beach parasols. Pieces that show at a join keep their numbers, so Corral City still matches. It uses 167 of 496 tiles, and palettes 8 and 10 were the free ones.

### The resort's tileset

`gTileset_BattleResort` uses 485 of 496 tiles, 354 of 512 blocks and all 7 palettes. (The last 16 of a town's 512 tiles are kept for opening doors.)

| Palette | What uses it |
|---|---|
| 6 | Parasols, café tables, the yacht |
| 7 | White houses, the villa, and the cobbles |
| 8 | Lanterns |
| 9 | Grey houses |
| 10 | The pool |
| 11 | The palace, and the red trees |
| 12 | Raked gravel, rocks, stepping stones |

- **It fits, with 11 tiles spare and no palette spare.** Nothing with new colours can be added later. If V2 or V3 need room, the yacht is 11 tiles and the café table 16.
- The plan had forgotten that the cobbles need a palette. They share the white houses'.
- The palace's flowers are General's own, so they're laid on the ground beside it rather than packed again.
- The windows of both house designs light up at night.

`gTileset_ResortBoardwalk` has the decking, lanterns and gravel, plus the snack stalls, yachts and parasols. It uses 166 tiles. The decking has the same numbers as Tosa Port's in both, so the two maps match where they meet.

## Phases

| | What | Waits for |
|---|---|---|
| **B1** | Coast road, the avenue and its gateway, the Safari Zone building at the Gate, the Teleport fault, the signs, the Pass | Built 16 December 2026 |
| **B1b** | The Battle Park as a theme park | Built 17 December 2026 |
| **B2** | The resort's tileset, the boardwalk and the sleepy town: café, inn, Exchange Corner | Built 17 December 2026 |
| **P2** | The guards and Pak's last battle, in the villa's four rooms. Built 17 December 2026. See `tycoon_pak_last_battle.md` | B2, V1, Choi's and Pak's earlier parts, Tiksi |
| **V1** | Villa de Pula and steps 1 and 2 | Built 17 December 2026, before P2. Pak hands over the keys, and the debug menu still can |
| **V2** | Ribbon syndicate, step 3 | Built 17 December 2026 |
| **V3** | Contests, step 4 | Built 17 December 2026 |

The Battle Park's entrance gets its "not open yet" check with the Mt. Drake scene.

## To decide

Nothing is waiting. The assumptions under "The villa's rooms", "The Ribbon Syndicate" and "The contest hall" are worth a look.
