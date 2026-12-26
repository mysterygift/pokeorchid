# The water plant: what's built

The plan is `docs/orchid/water_plant.md`. This file says what is in the game.

## W1: the stage counter and the water limits (17 December 2026)

### What's built

**The counter.** `VAR_WATER_PLANT_STATE` holds the stage, 0 to 7. The names are in `include/constants/water_plant.h`, and the rules are in `src/water_plant.c`, which runs before every map's own scripts.

| Stage | Name in the code | Begins at the next town once |
|---|---|---|
| 0 | `WATER_PLANT_NONE` | |
| 1 | `WATER_PLANT_PETITION` | `FLAG_DESALINATION_PLANT_DESTROYED` is set |
| 2, 3, 4 | `_APPROVED`, `_DIGGING`, `_BUILDING` | one, two and three of these are set, in any order: the sixth Badge, the control tower, the seventh Badge |
| 5 | `WATER_PLANT_WARM_RIVER` | stage 4 has been seen |
| 6, the rally | `WATER_PLANT_COURTNEY_BEATEN` | `FLAG_KANTU_COURTNEY_DEFEATED` is set (W6). Beating her sets the stage there and then |
| 7, the plant by Inka City reopens | `WATER_PLANT_OPEN` | W7's flag is set. **It doesn't exist yet** |

It goes up by one at most on each visit to a town. Houses, Gyms, stations and gatehouses don't count as leaving. Any other place outdoors does. `VAR_WATER_PLANT_TOWN` remembers which town the player is in, so that a visit is only counted once.

**The water limits.** Two people in each of fourteen towns, and three in Inka City. They were all there already. No new people, props, tiles or flags.

**The debug switch.** Flags & Vars, "Water plant stage…", just under "Desal. Plant gone". Up and down pick the stage, and A sets it.

- Stages 1 to 7 also set "Power Plant won" and "Desal. Plant gone" if the plant is still standing, so Inka City keeps in step.
- Stage 0 puts the plant back. "Power Plant won" stays on, so Inka City is dark again: switch that off too for an ordinary day.
- Turning "Desal. Plant gone" off also sets the stage to 0.
- The stage can still go up by itself afterwards. Set to 4, it's 5 at the next town.

### For the later phases

- **W6 and W7** each put their flag in one of the two marked lines at the top of `src/water_plant.c`. W6's is in (`FLAG_KANTU_COURTNEY_DEFEATED`); W7's isn't yet.
- **Until then the story waits at stage 6,** so the water limits go on for ever, through the League and after it. Stage 7 can only be seen with the debug switch.
- **Scripts** read `var(VAR_WATER_PLANT_STATE)`. The new stage is already set when a town's `MAP_SCRIPT_ON_TRANSITION` runs.
- **Frea's Gym, Waterfall and the Industrial Park** are as they were.

### Old saves

- Somebody who already has the Badges and the tower gets one stage for each town visited after the explosion: 1, 2, 3, 4, 5.
- It's the same for somebody who is already Champion. **W7 has to decide what they see,** because they may have had Matt arrested in Tiksi before the ship is there to find.

### The lines

Each is one message box. "Plan" lines are the plan's own, word for word except where it says so. The rest are made up for this phase.

| Town | Who | Stages 1 and 2 | Stages 3 to 6 | Stage 7 |
|---|---|---|---|---|
| Telok Town | Boy playing hide and seek | Plan | The same | Plan |
| | Woman without her glasses | I put a bucket out for the rain, and now I can't find that, either. | I found my glasses! They were in the bucket. I'd drunk half of it. | Her usual line |
| Tosa Port | Sailor with the Vigoroth | Plan | The same | Plan |
| | Sailor on the jetty | I'm not allowed tap water for the jetty. Luckily, I've got the sea. | I scrub with sea water, and it dries white. Then I scrub off the salt. | Usual |
| Moongrove City | Fisherman | Plan, changed: I've been up to my knees in water all day, and I can't drink a drop of it. | The same | Plan |
| | Man in the fourth house | I can't wash my socks any more. The Wingull has stopped taking them. | The Wingull came back today, and it brought me a sock. I think it's pity. | Usual |
| Timah City | Orchid grower | Plan | The same | Plan |
| | Boy by the Mart | Mum says we have to share the bath with Lotad. Lotad goes first. | Mum says there's no bath until Sunday. I've never been so happy. | Usual |
| Faber Town | Worker | Plan | The same | Plan |
| | Hiker | I carry water up from the falls now. My knees aren't speaking to me. | I can carry four buckets up a cliff now. I used to have hobbies. | Usual |
| Pinestamp Town | Hiker in the south | Plan | The same | Plan |
| | Woman on the green | The pines are doing fine. It's the rest of us who need watering. | The pines smell lovely, and it's a good thing, because we don't. | Usual |
| Changu City | Businessman | Plan | The same | Plan |
| | Girl who watches Larry | Larry's set lunch comes without the soup now. He ate it just the same. | Larry's saving ten minutes a day by washing less. He spends them asleep. | Usual |
| Bura City | Hawker | Plan | The same | Plan |
| | Little girl | Maria says her cats wash without any water, so why can't we? | I tried to wash like a cat. I got as far as my elbows. | Usual |
| Juran City | Old woman by the flats | Plan | The same | Plan |
| | Little girl by the flats | The water only gets as far as the second floor. We live on the fourth! | I carry our water up four floors. I've got bigger arms than my dad! | Usual |
| Corral City | Boy on the beach | Plan | The same | Plan |
| | Man who likes ice cream | There's hardly any water, so I'm living on ice cream. It's a hard life. | I've had ice cream for every meal this week. I dream about soup. | Usual |
| Senoko City | Boy who counts turbines | Plan | The same | Plan |
| | Man in the second house | My electricity bill's the lowest in Tosa. My water bill's the highest. | I could boil a kettle for next to nothing, if I had anything to put in it. | Usual |
| Wavebreak Town | Old man | Plan | The same | Plan |
| | Old woman | We've a full rain barrel and nobody to share it with. It's quite a feeling. | A man from Changu tried to buy my rain barrel. He'd never seen one before. | Usual |
| Challenger Gate | Boy who's here for the café | Plan | The same | Plan |
| | Sandwich seller, second house | I used to give a cup of water with every sandwich. Now I give sympathy. | Nobody comes back for a second sandwich. They come back for the water. | Usual |
| Victory Village | Tourist by the raked garden | Plan | The same | Plan |
| | Tourist staying at the inn | A bath at the inn is one bucket. You have to choose which half to wash. | The inn gives you a bucket for your bath, and asks for it back afterwards. | Usual |
| Inka City | Second port worker | As built | As built | The water ships have all gone. Funny how quickly they left, too. |
| | Man in the square | As built | As built | The taps run all day now. I can finally use my pans for cooking. |
| | Old woman, second house | As built | As built | Nobody needs our well any more. I rather miss the queue. |

**Changed later the same day,** when the owner decided that the plant at Kantu Falls never opens and the one by Inka City is rebuilt:

- The first person in each of the fourteen towns has a line of their own at stage 6, about the rally and looking after the Reserve. They're in `water_plant.md`, "The water limits, town by town". The second person keeps the line from stages 3 to 6.
- Faber Town's worker and Senoko City's boy have new stage 7 lines, because theirs were about Kantu Falls.
- The names of the stages stay. The debug menu calls 6 "Rebuilding" and 7 "Reopened".
- Inka City's stage 6 lines came with the rebuilt plant (W6b).

**Why one plan line changed:** the fisherman in Moongrove City stands on a path, so "I've got water up to my knees" looked wrong.

**Two lines run ahead of what's in the game.** Wavebreak Town mentions a petition that comes with W2, and Juran City mentions Marlin Co., whose sign goes up with W2.

**Pinestamp Town:** the woman isn't on the green on market days, and either of the two can be hired to work at the ranch. If both are, nobody in town mentions the water.

### Rules made up for this phase

- Two people for each town, and a second line from stage 3. The plan has one line for stages 1 to 6, which would be the same on five visits.
- What counts as leaving a town, as above. Stepping over the edge of a town and back does count.
- Pinestamp's allotments and ranch count as being in Pinestamp.
- The Industrial Park, the Battle Resort, Tiksi and the Sevii Islands aren't towns for this.

### Tested

In the emulator, on a test build of the same code:

- **The counter.** All fifteen towns before the explosion (nothing moves) and after it (stage 1, and no further). The three flags in all six orders. All three at once, with and without being Champion. In and out of a Centre, a gatehouse and the allotments.
- **On foot.** From Route 315 into Inka City, where the lights come back and Mo rings at stage 1. Through the door of Timah City's Centre, both ways.
- **The debug switch.** Every stage from the menu, up and down, and back to 0.
- **The lines.** All 31 people, at all eight stages, against the text above. Every new line was seen on screen in its box. Before the explosion they say what they always did.

**Not tested**

- The explosion itself leading into stage 1: the test set its flag instead. The trains, Fly and blacking out were stood in for by warping to the same places.
- A real old save. Its flags were set by hand.
- Play at an ordinary pace, by anybody.

## W2: the petition (17 December 2026)

### What's built

All of it, with the table the owner picked: look C, the folding table with a board beside it, and the pink-haired clerk.

- **The launch,** once, outside Changu City's station. Walking onto the square from any side starts it.
- **A clerk in five towns.** Sign for, sign against, or not yet. The cursor starts on "Not yet", so pressing A too often signs nothing. Anybody who has signed can cross it out and sign the other way until stage 2.
- **The people round each table,** with the plan's lines, and a few more for after the player signs.
- **Meru, Hana and Palm come out** to their tables at stage 1, and aren't in their Gyms or the lab meanwhile. Meru and Hana only come out once the player has their Badge, so a Gym is never without its Leader when it matters.
- **The result.** Quek gives it in Changu City, and each of the other four clerks can be asked at stage 2. Soft Sand from Quek for signing for, Miracle Seed from the Ranger in Timah City for signing against, nothing for neither. Both wait until the end of stage 4.
- **The Industrial Park.** Unit 2 is Marlin Co. Shipping, with the plan's lines and a new boy outside it.

| What | Where |
|---|---|
| The lines, the signing and the result | `data/scripts/water_petition.pory` |
| Who is out at which stage | `PlacePetition` in `src/water_plant.c` |
| What the player signed | `VAR_WATER_PETITION` (0x4077): `WATER_PETITION_NOT_SIGNED`, `_FOR`, `_AGAINST` |
| The launch seen, the result heard, the present given | `FLAG_WATER_PETITION_LAUNCHED`, `_RESULT`, `_PRESENT` (0x2B9 to 0x2BB) |
| Temporary flags that hide people | `FLAG_TEMP_1C` to `1F`, in those five towns, the two Gyms and the lab only |

### Can signing against stop the plant?

As it stands, no, and the plan now assumes that. `WATER_PETITION_CAN_STOP_PLANT` in `include/constants/water_plant.h` is the switch, and the lines for both answers are written. With it on, a player who signed against hears that the vote didn't pass.

**The switch only changes the result.** The stages still go up and the story after it would still have wells and a plant, so if the owner wants a yes after all, W3 onwards need a version without them. They should ask `WaterPetition_GetResult`.

### Changed from W1

**Stage 2 now waits until the player has seen the launch or signed at a table.** Before, somebody who already had the sixth Badge would have had the petition begin in one town and end in the next. Somebody who does neither stays at stage 1.

### Changed from the plan

- Quek says "Hello" and not "Good morning", because it can be any time of day.
- Palm says "a few wells" and not "three", because three is only settled by the vote.
- The clerk says "We're here until", not "The table's here until".
- The farmer says "It's easy for some to say no", because there's nobody to answer.
- The result isn't posted on a notice. The clerks say it.
- Palm stands by the lab's door, and the Marlin Co. rep at the square's east side. Where the mockups had them, they shut the lab and a house.
- Two people who wander where the tables go stand elsewhere during stage 1: the businessman in Changu City and the girl by Timah City's gatehouse.

### The table

| Town | Table's middle square | Board |
|---|---|---|
| Changu City | 21, 13 | 19, 13 |
| Faber Town | 24, 9 | 23, 8 |
| Pinestamp Town | 13, 30 | 11, 30 |
| Telok Town | 29, 8 | 27, 8 |
| Timah City | 16, 32 | 14, 32 |

- The table and the board are sprites, so no town's tileset changed. `dev_scripts/water_plant/install_petition.py` writes them from the same drawing as the mockups, in the people's own first palette.
- It's there at stage 1 only. A sprite blocks just its own square, so `WaterPlant_OnLoadMap` blocks the ones either side. **To move a table, change the town's `map.json` (the sprite and two signs) and `sPetitionTowns` in `src/water_plant.c`.**
- All three squares can be signed at.
- The clerk is the usual clerk's picture in another palette (`OBJ_EVENT_GFX_PETITION_CLERK`), which is what makes the hair pink. Other clerks in the game are as they were.

### The clerk

It's the same clerk in every town. Once the player has signed, they have something different to say at each table. The plan brings them back at the visitor centre's front desk.

### Tested

In the emulator, on a test build of the same code: the launch from all four sides; signing from all three squares of each table; nobody walking through a table, and open ground once it's gone; all three answers, changing one and keeping one; everybody's lines in the five towns and the Industrial Park; the result, the presents and what is said afterwards for all three answers; the vote failing, with the switch on; who is there at stages 1 to 5; and the vote waiting for somebody with a Badge behind them. No box has more than two lines. A check of the maps found no door or path that the petition cuts off.

**Not tested:** a full Bag when the present is given, a market day in Pinestamp Town, the Industrial Park at stage 7, walking in over a map's edge, and play at an ordinary pace.

## W3: the site at Kantu Falls, and the Reserve's wells (17 December 2026)

### What's built

Kantu Falls is look C, as the owner picked it: "Yes, use it". **Nobody asked the owner about the Reserve's wells by name.** They're in a commit of their own, so they can be left out.

**Stage 7 at the falls is look C (18 December 2026),** after its perspective pass and three rounds with the owner: a timber hall between two wings, the hall's gable over the doors, all roofed in the Day Care's own red tiles from General's palette 1, with no thatch and no roof gardens ("Yes, install it"). Drawn by `centre_depth.py` (sheet 18) and installed by `install_site.py falls`: `gTileset_KantuFallsCentre`, 433 of 496 tiles; only stage 7's files changed. The visitors stand where the sheet has them: the boy and girl on the boardwalk by the ponds, the picnicker by the centre, the Lotad and Marill in the ponds. The door opens into the room inside since W6c.

| Stage | Kantu Falls | North Tosa Reserve |
|---|---|---|
| 1 | A board, and an official beside it | Two officials by the sign |
| 2 | Pegs, tape, cones and barriers | The same at three spots, one for each pond |
| 3 | Footings, the first bed, heaps of earth, a lorry, and a track down from the stairs | Three wells being dug. The south pond is a ring smaller |
| 4 | Walls up, beds dug and dry, the intake in the pool | Three sheds with hand pumps |
| 5 | Half a roof. The pool and the river are over their banks, the beds have filled, and the pool's hopping stone is under water (W4) | The ponds are over their near edges, in puddles you can wade through |
| 6 | Nobody's building. A Ranger and a sign | As at stage 4, with the pumps tied down |
| 7 | The visitor centre from outside, with two ponds, trees and visitors | Young trees where the wells were. The south pond stays lower |

- **Each stage is a layout of the same map,** picked by the map's own `ON_TRANSITION` with `setmaplayoutindex`. Stages 0 and 1 use the map's ordinary layout, which hasn't changed.
- **The people of every stage are on the maps all the time.** `PlaceSite` in `src/water_plant.c` shows only this stage's, with `FLAG_TEMP_WATER_SITE_HIDE_1` to `_7` (`FLAG_TEMP_11` to `17`), on these two maps only. No new saved flags, variables or Trainers.
- **The seven people at the falls who had nothing to say** have a line or two each now.
- **The centre's door opens** at stage 7 and leads inside (W6c). Before that it's boarded up.

### Made up, not from the plan

Every line from the workers, officials, visitors and planting children, and the lines for the seven people above. The person who counts the pegs, then the beams, is the same one at stages 2, 4, 5 and 6.

### Where things are

| What | Where |
|---|---|
| The drawing, the same code as the mockups | `dev_scripts/water_plant/falls_site.py`, `reserve.py`, `wart_gen3.py` |
| Packing it into tilesets and layouts | `install_site.py falls` and `install_site.py reserve`. **Not again after editing these layouts in Porymap** |
| People and signs | `install_people.py`. Lines are in the two maps' `scripts.pory` |
| Tilesets | `gTileset_KantuFallsDigging` (stages 2 and 3), `KantuFallsBuilding` (4), `KantuFallsRiver` (5 and 6), `KantuFallsCentre` (7), `gTileset_TosaReserveWells` |

Every block the two maps had keeps its number and its tiles in the new sets, so the rest of each map is untouched. The squares that the maps next door show are the same at every stage.

### Route 304's road

It runs along y 40 and 41 from the border to the stairs at every stage. `install_site.py road` laid it on the map's own layout, for stages 0 and 1, and `install_site.py falls` has it in the other six. It only uses General's tiles, so Route 304 shows it correctly.

### Tested

In the emulator, on a test build of the same code, with `play_site.py` beside the installer:

- **Both maps at all eight stages.** The right layout loads, only that stage's people are there, and every person and sign with something to say says it. At Kantu Falls that's from Route 304 on foot to the footbridge, the stairs, the pool's edge, the yard and the far side.
- **Over the edges on foot** at stages 3, 5 and 7: Route 304 and Route 303 at the falls, and South Tosa Reserve at the wells.
- **Saving at stage 5 and loading it again.**
- **Surfing on the flooded pool.** This found a fault, now put right: you could climb out of the water onto the intake.
- **Tosa Port's sailor,** both lines, which W1 hadn't managed to check.

On paper, with `check_site.py`: everybody can be reached, and nobody shuts off a way through, at any stage. The new tiles match the approved drawing exactly.

**Not tested:** surfing on the Reserve's ponds and in the flooded river; wading in the Reserve's puddles; a wild battle or an old save on either map; and play at an ordinary pace.

## W4: the way up Kantu Peak (17 December 2026)

### What's built

- **Waterfall needs Larry's Badge, the seventh,** not the eighth (`src/field_move.c`). Larry says so when he hands it over. Nothing else opens early: before the League the only waterfalls are on Kantu Falls and Kantu Peak.
- **Meru rings** in the first town the player is in at stage 5, once (`WaterPlant_TryCall` in `src/water_plant.c`, from `ProcessPlayerFieldInput`). New flag `FLAG_KANTU_FALLS_MERU_CALLED`, 0x2B4.
- **Haru at Kantu Falls** at stage 5, on Route 304's road at (55, 41). Two triggers across the road, at x 58, bring Haru over to the player, and two by the pool, (50, 42) and (49, 43), have Haru call across for somebody who came from the south. They wait for `VAR_TEMP_E`, which `PlaceSite` sets until `FLAG_KANTU_FALLS_HARU_SEEN` (0x2B5).
- **The sage gives HM07** from stage 5 on, with the plan's lines, then a nudge: follow the water up. Somebody who has already been up gets a shorter line and the HM anyway. `FLAG_RECEIVED_HM_WATERFALL` was already in the game.
- **Kantu Peak melts at stage 5:** its own layout, `LAYOUT_KANTU_PEAK_MELTING` on `gTileset_KantuPeakMelting` (70 tiles), drawn by `peak.py` (sheet 15) and put in by `install_site.py peak`. Two of General's moving waterfalls come down the face, the meltwater is the Peak's own puddles, so it can be walked through, the big pool's bank has moved two squares out, and there's bare earth round the cave door. No snow falls that day.
- **Two Torrent grunts by the cave,** at stage 5 only: `TRAINER_GRUNT_KANTU_PEAK_1` and `_2`, slots 607 and 608 (were `TRAINER_HALEY_2` and `_3`, marked FREE), levels 42 and 43. Two of the plan's three lines are theirs.

### Changed from the plan

- **The sage comes down to the shore** at stage 5, to (49, 41), next to the scientist. They usually stand behind the bamboo, where only somebody who knows can reach them.
- **The pool's hopping stone is under water at stage 5.** With the intake in the pool, a surfer couldn't get round it to the falls. The plan already says the stones are under water that day.
- **The first grunt only sees one square.** The square in front of them is the only way to the cave door, and a Trainer who walks over to the player stays where they stopped.
- Meru's call says "Please go to Kantu Falls. There's a sage there", because Meru is in Faber when they ring.

### Tested

In the emulator, with `play_up.py`, on a test build whose debug party knows Waterfall:

- **The whole way up at stage 5,** with seven Badges and not the eighth: Haru on the road, the sage and the HM, surfing out from the shore, five falls and a footbridge up Kantu Falls, over the edge, two falls up Kantu Peak, the puddles, both grunts (one each way they can be met), into the cave and out.
- **The Peak at stages 4 and 6:** the ordinary layout, snow, and nobody there.
- **Haru by the pool,** for somebody who came round the triggers on the road.
- **Meru's call** in Faber Town: not on Route 304, once in a town, and not again.
- **W3's walk at stages 4 to 7 again,** with the save and load at stage 5.

**Not tested:** the cave past its first room, which is W5; a save on Kantu Peak; somebody who already has Waterfall before stage 5; and play at an ordinary pace.

## W5: the cave's three new rooms (17 December 2026)

### What's built

- **Three maps in `gMapGroup_KantuPeak`:** `KantuCave_Galleries` (27 x 33), `KantuCave_MeltHall` (35 x 33) and `KantuCave_Spring` (23 x 26), one after the other. Each room's way out at the bottom is a south arrow mat and its way on is an icicle door at the top.
- **Put in from the drawings of sheets 5, 6 and 9** (`cave.py`, `melt_hall.py`) by `install_cave.py`. Every room is drawn with every heater on and off (20 drawings), and all of it fits in one new tileset, `gTileset_KantuCaveIce`: 413 of 496 tiles, 129 blocks, with the heaters in a palette of their own (12) for W6's red light. Frozen pools are the cave's own sliding ice.
- **The heaters.** `VAR_KANTU_CAVE_HEATERS` (0x4052, was `VAR_DEWFORD_TOWN_STATE`) has a bit for each, 1 when it's off: 0 to 3 in the Melt Hall, 4 in the Galleries, 5 in the Spring. Every heater is on to begin with. You work one from the square in front of it, with a yes or no. `src/kantu_cave.c` redraws the squares it changes, from the tables `install_cave.py` writes to `src/data/kantu_cave.h`, and sets them again whenever a room is loaded, so the rooms stay as the player left them. The Melt Hall's warm stream only freezes once all four are off.
- **Four Torrent grunts,** two to a room, each seeing one square, so that they stay where the proof counts them as walls: `TRAINER_GRUNT_KANTU_CAVE_1` to `_4`, slots 609, 610, 622 and 623 (were `TRAINER_HALEY_4`, `_5`, `TRAINER_JAMES_2` and `_3`, marked FREE), levels 43 to 45. One of the Melt Hall's says that Courtney told them Shelly would be proud of her.
- **Three items:** a Never-Melt Ice and a Max Repel in the Galleries, a Full Restore in the Melt Hall. Flags 0x2B6 to 0x2B8.
- **The way in (18 December 2026), sheet 4 V2 as the owner picked it.** From stage 5 (`WATER_PLANT_WARM_RIVER`) the first room's `ON_TRANSITION` swaps in `KantuCave_Opened`: an ordinary opening in the back wall (vanilla's own hole in a cave wall, in the ice's colours) and Team Torrent's machines from their hideout, each one whole: a bank of three cabinets, a water tank, two drums and crates stacked on two pallets, all solid. Every other square keeps the old map's walls and heights. The opening at (9, 1) is warp 1, to the Galleries' mat, and the mat leads back to it. Before stage 5 that square is wall and the room is as it always was.
- **Its own tileset,** `gTileset_KantuCaveOpened`: 183 of 496 tiles, 55 blocks, palettes 6 to 9 and 11. The machines and their shadows need 102 tiles, and the three rooms' set had 83 left, so it stays as it was.

### Not built yet

- **The Spring's heater** only has a line to read. What happens there, Courtney and the red light, is W6.

### Checks

- `install_cave.py` reads its squares back: every square the player can or can't walk on agrees with the puzzle's own model in all 18 heater settings of the Galleries and the Melt Hall, no heater changes the ground under a square somebody stands on, and every setting can be rebuilt from the header's table.

### Tested

In the emulator, with `play_cave.py`, which plays the rooms by the proof's own shortest way:

- **The Galleries** in 22 moves, and **the Melt Hall** in 166, with eight heater switches (3, 0, 3, 2, 0, 3, 1, 0). Every walk and slide ended on the square the proof says, and after each switch the whole map matched that setting's table.
- The grunt who sees that way was fought. Through both doors, into the Spring and back down to the Melt Hall, and the heaters as the save has them when a room is entered again.

With `play_opened.py`: at stage 4 the first room is its old map square for square; at stage 5 it is `KantuCave_Opened` square for square; walking up the middle over the ice and into the opening reaches the Galleries' mat, and stepping off the mat comes back out of the opening at (9, 2), in the opened room.

**Not tested:** the grunts the shortest way doesn't pass; play at an ordinary pace; a save in the cave.

## W6: Courtney in the Spring, and afterwards (18 December 2026)

### What's built

- **The red light.** While the Spring's heater (bit 5) is on, every colour in the room goes by its brightness to a ramp from plum through crimson to orange, the same ramp sheet 9 was drawn with (`cave.py`'s `red()`). People take a little under half of it, as on the sheet, and the heater's own palette (12) stays as it is. It's in `src/kantu_cave.c`: the Spring counts as a map with natural light while the heater's on, and the game's time-of-day mixing (`TimeMixPalettes` in `palette.c`) hands its palettes to `KantuCave_MixLight` instead of tinting them, as the Desalination Plant's boiler hall does. Once the heater's off, the room is its own blue.
- **Courtney** stands with her back to the player at (11, 10). Three triggers across the passage at y 13 start the scene: her lines as the plan has them, with the line about Shelly chosen by the Juran casino (`JURAN_CASINO_SHELLY` or later: she's left the team). If any of the five heaters before her is still on, she says "You have been turning my heaters off" instead of "five".
- **The battle:** `TRAINER_COURTNEY_KANTU`, slot 624 (was `TRAINER_JAMES_4`, marked FREE): Torkoal (Drought) 45, Weezing (Levitate) 45, Houndoom (Flash Fire) 46, Coalossal (Steam Engine) 46, Camerupt (Solid Rock, Sitrus Berry) 47. Single, Aqua Admin, Torrent's music.
- **Afterwards,** in one scene: Meru walks in behind the player, and the column lines. The player walks to the heater and turns it off, and the red light goes out. Courtney's lines about the gauge. Two Rangers come up either side of her; Meru's line, hers about zero, then where Matt is (Unit 2, at the Industrial Park, which W7 builds). The screen fades, and everybody has gone.
- **It sets** `FLAG_KANTU_COURTNEY_DEFEATED` (0x2D9, was `FLAG_UNUSED_0x2D9`) and moves the story straight to stage 6 (`WATER_PLANT_COURTNEY_BEATEN`), so the Peak and the falls are cold again on the way down. `src/water_plant.c` counts the flag for stage 6 too.
- **The heater** says it's cold from then on, and can't be lit. The Melt Hall's and the Galleries' heaters still work as before.
- **Wild Pokémon** on Kantu Peak and in all four cave rooms, day and night, Lv. 42 to 46, only from stage 6 (`WaterPlant_NoWildMonsYet`, called by `GetCurrentMapWildMonHeaderId`). Peak: Swinub, Snover, Sneasel, Golbat, Snorunt, Delibird (Noctowl at night), Piloswine, Abomasnow, Glalie, Bergmite, Absol, Avalugg (Weavile at night). Cave: Golbat, Snorunt, Swinub, Spheal, Sneasel, Bergmite (Sableye at night), Piloswine, Sealeo, Glalie, Cryogonal, Avalugg and Walrein (Froslass and Weavile at night).
- **Kantu Falls at stage 6:** the boy is furious ("Who turned the river back off?"), and the Water Board's sign says "Works stopped permanently. - Tosa Water Board" (the owner's words, 18 December 2026) The sage gives a **Never-Melt Ice** once Courtney has gone (`FLAG_KANTU_SAGE_NEVER_MELT_ICE`, 0x468, was `FLAG_UNUSED_0x468`), after Waterfall if the player hasn't had it yet.

### Not built yet

- **Shelly's lines about Courtney** in the Juran casino (the plan's "Shelly's side of it"). They belong to the casino's scenes, so they're left for whoever looks after them.
- **Courtney's goodbye** at the visitor centre, and the room itself: built in W6c, below.
- **Unit 2** isn't open yet, though Courtney names it: W7.

### Tested

In the emulator, with `play_courtney.py`, at stage 5 with the five heaters before her off:

- **The red light:** BG palettes 2 to 11 lit, the heater's palette 12 as loaded. 60 steps in the room and no wild Pokémon.
- **The scene,** from the trigger to the fade: every line in order, the battle won, the heater turned off and the room back to its own colours, the Rangers in place either side of her.
- **Afterwards:** her flag and her Trainer's flag set, stage 6, all six heaters off, nobody left in the room, the heater "cold", and a wild Pokémon (a Sneasel, Lv. 42) within the next steps. Into the room again: nobody, no red, no scene. Kantu Peak's layout is the frozen one.
- `play_site.py falls 67`: at stage 6 the sage gives HM07 and then the Never-Melt Ice, and the sign reads as it then did ("Work here has stopped. See you by the sea."; since changed); stage 7 as before. `play_cave.py` still solves both rooms.

**Not tested:** the line for when Shelly has left Torrent; losing to her and coming back; the boy's stage 6 line; play at an ordinary pace.

## W6c: the visitor centre's room, and Courtney's goodbye (18 December 2026)

### What's built

- **The room,** 21 x 16, is sheet 14 as the owner passed it, with one change: only the left window, so **the right half of the back wall is bare for Professor Palm's findings** (the story plan keeps that wall for them). Installed by `install_centre.py` as `gTileset_KantuFallsVisitorCentre` (417 of 496 tiles, 125 blocks) and `LAYOUT_KANTU_FALLS_VISITOR_CENTRE`, on General; the map is `MAP_KANTU_FALLS_VISITOR_CENTRE` in Kantu Peak's group, with the Lilycove Museum's music.
- **Its colours.** The drawing has about 150 colours, most of them on the eleven little Pokémon, and a tileset has seven palettes. So palette 6 has what the models stand on (tables, floor), 7 the rest of the room, and 8 to 12 one model each. 64 colours are merged into the nearest one in the same place (one of them to keep a black for outside the room, as the game's own rooms have; General has none), the least noticed first, and the ones that still fit are put back. What changed, side by side: `mockups/14b_centre_colours.png`. The differences that show: Marill's red ear tips have gone, the names board's red lines are maroon (still clearly apart from the green), and the pink flowers are peach.
- **The door at Kantu Falls opens** at stage 7: look C's green doors swing in, frames drawn from the shut door (`graphics/door_anims/kantu_falls_centre.png`, in `field_door.c`), and the square is walkable. Warp 0 at (44, 50) is the falls' first warp. The mat inside goes back out. `install_centre.py` makes the door's changes to stage 7's files, so run it again after `install_site.py falls`.
- **The crowd: 13 people,** not the plan's 18. The game shows 16 people at once, the player and a following Pokémon included, and the whole room is on screen: so five Rangers (one at each model: the grassland's is new, the sheet had four), the clerk, two Trainers, three children and two parents. Courtney makes 14.
- **Their lines** are the plan's. The Rangers each say their model's line, and the falls' Ranger adds "You don't have to keep away". New: a small boy at the marsh (Wooper's pond against his bath on Sundays), a mother ("now none of them want to go home"), and the second Trainer, reading the names.
- **The wall of names:** a line about the petition, framed, then the player's own line by how they signed (`VAR_WATER_PETITION`), as the plan has them.
- **Courtney,** in plain clothes (`OBJ_EVENT_GFX_COURTNEY_PLAIN`: woman 5's frames in the colours of `centre.py`, palette tag 0x1175), in front of the falls model. Talking to her: her ten lines, turning to the boy at the Lotad line. She leaves the gauge on the rail and walks out down the rug. `FLAG_KANTU_COURTNEY_GOODBYE` (0x2D8, was `FLAG_HIDE_PETALBURG_CITY_WALLYS_MOM`).
- **The gauge** is a second version of the rail's square (block 0x27E, `CENTRE_GAUGE` in the map's script, which `install_centre.py` checks), put down while she's there and on every visit after. The rail says "A gauge from the sea plant lies on the rail. Its needle is on zero."

### Not built yet

- **Professor Palm's findings** on the bare half of the wall: the research thread's to place.
- Stage 7 needs Matt beaten (W7), so in an ordinary game nobody can reach the room yet.

**The owner approved W6c as built, 25 December 2026:** "Yes, keep it". That keeps the 13 people, the 64 merged colours and the new lines (the small boy, the mother, the second Trainer and the gauge).

### Also in this phase

- **The Water Board's sign at stage 6,** in the owner's words: "Works stopped permanently." then "- Tosa Water Board".
- **Text boxes over two lines,** found by a better check over the compiled scripts: the falls' old woman, two grunts in the Galleries and two lines in the Reserve (all from W3 and W5) are now split into two boxes. The placeholder signs at Kantu Falls and the Reserve were there before the water plant and are left as they are.

### Tested

In the emulator, on the build with dev merged in:

- `play_centre.py`: at stage 7, out of the centre's door at Kantu Falls to (44, 51); in through it, the door's frames opening, onto the mat at (10, 15). The room is the installed one square for square, black outside, and the people loaded are where the map puts them, Courtney among them. The clerk; the names board for each of the three ways of signing; the marsh's Ranger. Courtney's goodbye from beside her: every line, the gauge put on the rail, and she walks out down the rug. Her flag is set and the rail says the gauge's line. Out through the mat to Kantu Falls and in again: no Courtney, the gauge still there.
- `play_site.py falls 67`: stages 6 and 7 as before, with the new sign.

**Not tested:** talking to Courtney from below her (she walks round the player then), and the other people's lines beyond those above, which are plain text.

