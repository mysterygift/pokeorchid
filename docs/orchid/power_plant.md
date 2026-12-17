# Senoko Power Plant: plan and mockups

Status: **all eight phases are built and on `dev`, 17 December 2026.** Each was tested in the emulator as it was finished, but nobody has played it for difficulty. The Desalination Plant by Inka City is the other half of the story, with its own plan in `desalination_plant.md`. The two now join up.

Pictures are in `dev_scripts/power_plant/mockups/`. Every map picture is drawn from the game's real tiles by the scripts beside it, so the layouts can be turned into maps as they stand.

## In short

You beat Mo, step out of the Gym, and the Power Plant blows a transformer. Mo runs past you. You follow him south through a new gatehouse into a wind power station on the sea, nearly eight times the size of today's map (76x64, from 28x22). You get it running again one
turbine at a time, cross narrow beams over water, and work through a small building and then a big one. Down in the basement, Shelly is feeding the whole grid's power back into one generator. You stop her by reconnecting Tosa's
towns, one breaker at a time. Everywhere gets its lights back except Inka City. Then Mo's phone rings: it's the Desalination Plant.

## How it plays out

| Step | Where | What happens | `VAR_POWER_PLANT_STORY` |
|---|---|---|---|
| 1 | Senoko Gym | Mo is beaten. Nothing looks different inside | 1 |
| 2 | Outside the Gym | **The bang.** White flash, the screen shakes left and right, two explosion sounds. Mo runs out, pushes you aside and dashes off west and south | 2 |
| 3 | Senoko City | Everybody is worried, in the houses, Centre, Mart and station too | 2 |
| 4 | Gatehouse | The attendant lets you through. Until step 2, only visitors with a pass get in, and nobody has one | 2 |
| 5 | Outside the plant | Mo is at the burnt transformer. He gives you a nudge, then goes ahead | 3 |
| 6 | Switching Station | The small building: one idea per room | 3 |
| 7 | Generating Hall, 1F and 2F | The big one. Torrent grunts hold the gallery and the lift | 4 |
| 8 | Generating Hall, B1F | Twelve areas and the breakers, then **Shelly**, then the last two breakers | 5 |
| 9 | B1F | Every town is back but Inka. Mo's phone rings. `FLAG_POWER_PLANT_SAVED` is set, and the Desalination Plant opens | 6 |

**Nothing can be missed or got stuck.** The Station starts again each time you walk in, so you can always get through. Everywhere else you find the plant as you left it, and that's proved below.

### What Torrent is doing

They've cut every line out of the plant. The turbines at sea are still turning, so the power has nowhere to go but round and round the basement's generator until it blows. Without the plant, Tosa has no lights, no trains and no
pumps, and people would have to leave. Shelly calls it "clearing the coast".

### The bang, step by step

1. The Gym door shuts behind you. Half a second of quiet.
2. Screen to white in two frames, with `SE_M_EXPLOSION`. The shake is sideways only: 6 pixels, fading to 3, for 1.5 seconds.
3. The white clears while it's still shaking. A second, lower bang (`SE_THUNDER2`). The music has stopped.
4. You turn round. Mo comes out of the door, walks into you, and you slide one step right.
5. "**Mo: What was THAT?!** That came from the plant! Stay h... no. You beat me. Come on!"
6. He runs off. The town's music comes back at half volume.

### What the town says

These hold from step 2 until the plant is saved. The last column is a few days later, for the ones worth changing.

| Who | During | After |
|---|---|---|
| Port worker | That was a transformer. I've heard one go before. Not that loud. | They say you walked right down to the basement. |
| Scientist | The lights went brown, then white, then off. That isn't a fault. Somebody did that. | Fifty hertz, steady as anything. Lovely. |
| Woman | The ground jumped! Was that thunder? Please tell me that was thunder. | |
| Boy | I was counting the turbines again and they all STOPPED. I didn't do it! | Forty-one! I got to forty-one! |
| Old man | Thirty years of wind, and never a sound like that. I don't like it. | |
| Captain Hassan | I saw the flash over the water. Go with Mo, if he'll have you. I'll keep people off the quay. | |
| Turbine climber (house) | My crew's up on the farm today. Nobody's answering the radio. | All down safe. One of them had a Magnemite on her hat. |
| Man with the cheap bill (house) | The meter's going round backwards. Can it do that? | |
| Birthday girl (house) | Is Mo's Pikachu all right? It doesn't like loud bangs. | Pikachu came round! It only blew one fuse. |
| Nurse | The lights keep dipping. The healing machine has its own battery, so let's be quick. (heals as normal) | |
| Old man in the Centre's café | I've spilt it all down myself. Was that a ship? | |
| Mart clerk | The till's died twice. Cash only, please! (sells as normal) | |
| Station attendant | Trains are running on the spare line. Expect a wait, and hold on to something. (trains still run) | |
| Gatehouse attendant | Mo ran straight past me! He said to let you in and nobody else. | |
| Gym guide | Did the whole Gym just go dark, or was that me? | |

## The maps

| Map | Size | Map memory | Notes |
|---|---|---|---|
| Gatehouse | 9x11 | | Already in the game and unused: `SenokoCity_PowerPlant_Gateway`. It only needs warps and a line |
| Power Plant, outside | 90x64 (the 76x64 drawing plus 14 columns of trees and sea at the sides) | 8,190 of 10,240 | Was joined to Senoko. The gatehouse now sits between, so it's a warp at both ends |
| Switching Station | 39x23 | 1,998 | New Mauville's tiles |
| Generating Hall 1F | 48x35 | 3,087 | New Mauville's tiles, the museum's stairs, Changu Tower's lift |
| Generating Hall 2F | 48x35 | 3,087 | 1F seen from above in a dark palette, with steel gantries over it |
| Generating Hall B1F | 61x58 | 5,472 | The base under the cargo terminal. Twelve areas, with New Mauville's generator on a new housing in the middle, red hot |

("Sea Mauville" is an Omega Ruby place and isn't in this game. New Mauville is where its power tiles come from.)

**Outside, going round:** the forecourt with the burnt transformer; a tank farm and its cooling basin to the west, with the first narrow beams; a grassy headland with a beach and the first big turbine; a container quay with a long
mole out to a turbine in the sea; the Switching Station; a switchyard and a second headland in the east; and the Generating Hall at the top. The small turbines out at sea never stop turning. The Hall's windows are dark until the end.

## The puzzle

It's Mo's Gym again, so nothing has to be explained twice: **a thing works while it has power, and you can't switch on more than you've got.** A switch in one place often feeds something in another.

What's different here is that you make the supply. Turning on a medium turbine adds 1 MW, a big one 2 MW, and they stay on.

### Outside

| Uses power | MW | | Makes power | MW |
|---|---|---|---|---|
| South gate, to the quay | 1 | | Forecourt turbine | 1 |
| Headland gate | 1 | | Turbine behind the basin (over the beams) | 1 |
| Switching Station door | 2 | | West headland, big | 2 |
| Yard gate, to the Hall | 2 | | Sea turbine (along a beam from the mole) | 1 |
| Hall road, a short cut back | 2 | | East headland, big | 2 |
| Generating Hall door | 4 | | | |

A shortest way through: both small turbines, then both gates. Big turbine on the headland. Through the South gate to the quay and out along the beam to the sea turbine. Cut the South gate behind you and the Station door opens. Through the Station to the second
big turbine, then the Yard gate. Cut that too, and the Hall door has its 4 MW.

**Proved by program** (`power.py`, which reads the walls from the drawing itself): 1,510 positions, none of them a dead end, 17 actions at best, and at least three turbines needed. The Station can't be skipped.

### Switching Station: one idea per room

It has 2 MW, and the fans are using 1 of them.

1. **Entry.** A green barrier, 1 MW. There's just enough, so it opens. You learn the board.
2. **The pit.** A beam over a drop with a soft landing. Fall and you land in the cellar below, with stairs back up to the near side. (The cellar is one small room.)
3. **The far side.** The blue barrier needs both megawatts. Cut the green one *behind* you and you're still one short: something else is running.
4. **The fan room,** back where you started. Cut the fans. Something here feeds something there, which is the trick the big building is built on.

24 positions, none a dead end, 4 switches.

### Generating Hall

Supply 5 MW, and two standby sets worth 1 MW each once you reach them.

| On 1F | MW | On 2F | MW |
|---|---|---|---|
| Store barrier | 1 | Gantry platform (a short cut) | 2 |
| Cooling room barrier | 2 | North platform, to the gallery | 2 |
| Workshop barrier | 2 | **Lift to B1F** | 3 |
| Control room barrier | 1 | | |

The stairs go up from the Workshop and the Control room to two gantries. Narrow beams lead from those to two islands over the hall. **You can fall off on purpose:** it's the only quick way down to the hall floor, and the route uses it once.

1,261 positions, none a dead end, 10 switches and one deliberate fall. Every drawn room was checked against the puzzle: each opens where it should and nowhere else. `doors.py` then checks the same thing in the installed maps and tables, which is what the game reads: it paints every mix of power and makes sure that whatever is drawn shut can't be walked through. (Until 2026-12-17 six barriers in the Station and the Hall could be.) Run it after any `install_*.py`.

### B1F: the rule turned round

Now there's *too much* power: 15 MW with nowhere to go. "Spare" is what hasn't been sent to a town yet, and every breaker you throw sends some away.

| Line | MW | Breaker |
|---|---|---|
| Timah and Faber | 3 | Control room |
| Tosa Port and Moongrove | 3 | Crew room |
| Pinestamp | 3 | Battery room |
| Telok, Juran and Corral | 3 | Stores |
| Changu and Bura | 2 | Switchgear room |
| Senoko | 1 | Generator chamber, after Shelly |
| **Inka** | dead | Generator chamber, after Shelly |

Two things stand in the way, and each has its number on it:

- **An arc** jumps between two posts while there's that much spare or more. Send power away and it dies.
- **A blast door** stays up only while there's that much spare or more. Send too much away and it drops.

So each breaker opens some ways and shuts others, and you sometimes have to cut a town off again to get back through a door.

| From | To | Passable while spare is |
|---|---|---|
| Cable gallery | Transformer hall | under 13 (arc) |
| Cable gallery | Switchgear room | 12 or more (blast door) |
| Transformer hall | Battery room | 9 or more (blast door) |
| Battery room | Stores | under 8 (arc) |
| Switchgear room | Pump room | under 13 (arc) |
| Pump room | Torrent's stash | 7 or more (blast door) |
| Stores, and the stash | Cable tunnel | under 14 (arcs) |
| Cable tunnel | Generator chamber | under 2 (arc), so all five towns must be on |

**Proved by program** (`basement_board.py`): 287 positions, none a dead end, 9 breakers thrown at best, 2 of them cutting a town off again. `check.py` walks the drawn map with all 32 mixes of towns and gets the same answer as the puzzle every time.

**The rooms:** lift lobby, control room, crew room (a captive scientist, who heals you), cable gallery, transformer hall, switchgear room, battery room, pump room, stores, Torrent's stash, cable tunnel, and the generator chamber. You come into the
chamber from the bottom and walk up between seven cables, one for each line. They glow red while the power is backing up, and turn blue when their town is reconnected, so the map keeps the score. The one in the middle, Inka's, has been cut through. Shelly stands in front of it.

**After Shelly** every gate drops. You throw Senoko's breaker, the generator goes cold, and Mo arrives. Inka's breaker clicks, and nothing happens.

### What happens to Inka

- **Every town comes back except Inka City,** where the boiler is. It stays dark until the Desalination Plant's story is finished.
- **Frea is in the cold store with her Ice types,** keeping the region's food cold so nobody goes short. Inka Gym can't be challenged until she's free.
- Both belong to the Desalination Plant's half. This half only leaves Inka dark.

## The narrow beams

- **On a beam you can't run or cycle.** You walk slowly with your arms out.
- **Stand still for a second and you start to lean,** one way and then the other, further each time. Take a step, or press the other way, and you're steady again.
- **Lean for about two seconds more and you fall.** No damage, no lost money.
  - **Upstairs, you land downstairs,** on the same square one floor below, with a thump and a small shake.
  - **Over water, you're washed away.** A splash, the screen fades to black, and you're back on the shore in front of the beam, at the end you stepped on from.
- **Gusts,** only on the sea turbine's beam: streaks of wind blow down the screen, you hear it, and half a second later it pushes you towards the camera. Press Up until it passes.
- **Nobody battles you on a beam,** and wild Pokémon don't appear there.
- A follower Pokémon goes back in its Ball at the start of a beam.

**The sprites** are 32x32, like the surfing ones, because arms out don't fit in 16. Each protagonist has 16 frames: still, two steps and two leans facing down, up and sideways, and one for falling. They're cut from the player's own surfing and walking frames, in the same 16 colours. Going sideways, the arms go across the beam: the near one is short and comes towards the camera, the far one is hidden behind the head, and the hands are the size of the walking sprite's (the owner's notes).

## Trainers

Mo's are 33 and 34 and Marina, the next Gym, is 38 to 40, so this sits between. "Electrician" is a new class name on the worker's sprite. Teams are a first go.

| Where | Who | Team |
|---|---|---|
| Forecourt | Electrician Raju | Voltorb 31, Electrike 32 |
| Tank farm | Scientist Mervyn | Koffing 31, Magnemite 32 |
| Tank farm | Electrician Bala | Machoke 32 |
| West headland | Guitarist Zack | Loudred 31, Electrike 32 |
| West headland | Pokémon Collector Aloysius (optional) | Castform 31, Pachirisu 32, Helioptile 32 |
| Quay | Electrician Sabri | Magnemite 32, Voltorb 32 |
| Quay | Scientist Goh | Porygon 33 |
| Switchyard | Electrician Murali | Electabuzz 33 |
| East headland | Guitarist Hakim | Toxel 31, Manectric 33 |
| East headland | Pokémon Collector Cuthbert (optional) | Plusle 33, Minun 33 |
| Station, fan room | Scientist Prakash | Klink 32, Magnemite 33 |
| Station, pit | Electrician Johari | Machoke 33, Voltorb 33 |
| Station, way out | Guitarist Dex | Exploud 34 |
| Hall, floor | Scientist Osman | Magneton 34 |
| Hall, floor | Electrician Lim | Electrike 33, Electabuzz 34 |
| Hall, store | Pokémon Collector Percy | Rotom 34, Porygon 34 |
| Hall, control room | Scientist Chua | Klang 35 |
| Hall, cooling room | Guitarist Jax | Manectric 34, Loudred 34 |
| Hall, gantries | Scientist Nadir, Electrician Tan, a Torrent grunt | Magneton 34; Luxio 34, Voltorb 34; Wailmer 33, Golbat 34 |
| Hall, gallery | Two Torrent grunts, as a pair | Carvanha 34; Golbat 34 |
| B1F | Ten Torrent grunts, about one a room (three more just run) | One or two each of Wailmer, Carvanha, Golbat, Mightyena and Tentacool, 34 to 35 |
| **B1F** | **Shelly** | **Mightyena 36, Golbat 36, Lanturn 37, Sharpedo 38** |

**Why the staff battle you:** Torrent got in dressed as contractors, so nobody trusts a stranger. Once beaten, some of them give you a hint. **Hints are a nudge towards where to start, and no more** (the owner's note after playing, 2026-12-17): no megawatts, no step by step, and nothing the board itself tells you. One scientist is being held in B1F's crew room, right by the lift, and heals your team as often as you like.

32 battles, from 138 free trainer slots. The two Collectors on the headlands can be walked round.

## Shelly

> **Shelly:** You again. Feel that hum? That's every light in Tosa, with no exit.
>
> People don't leave a place because you ask them. They leave when the taps stop and the lights go out.

> **Shelly, beaten:** Fine. You've got good hands. It was already ringing when you walked in.
>
> Did you think this was all of it? This was the half with the *lights*.

She goes out by the lift with the grunts. She has met the player at the Night Safari if `FLAG_NIGHT_SAFARI_BUST_DONE` is set, and has a first line for each case. Matt's line in the control tower, "the one Shelly keeps talking about", follows on from this, for a player who hasn't met Matt yet.

> **Mo:** Everyone's back. Everyone but Inka. They've cut the cable, so I've put Inka on the spare, and the power just vanishes. Something at their end is eating it.
>
> *(phone)* Hello? Slow down. Say that again? It's the Desalination Plant. Nobody's answering there, and the steam's been going up all morning. Frea's shut herself in the cold store with every Ice type she's got, to keep the region's food from spoiling. I can't leave this half wired. **You'll have to go.** I'll call Haru.

## Tiles

**Reused as they are:** quay, sea, shore, trees, fences and the gatehouse (Tosa Port); tarmac, sheds, cones and lorries (Changu Airport); containers, crates and drums (the cargo terminal); all the turbines (Mo's Gym); New Mauville's rooms, barriers and generators; Torrent's base; the museum's stairs; Changu Tower's lift.

**Reused and recoloured:** the Battle Factory, in steel and blue, is the Generating Hall.

**New, each in two passes** (`two_passes.png`): storage tank, transformer (whole and burnt), pipes, gate, power board, narrow beam, steel gantry, the Hall's roof fans. For B1F (`two_passes_basement.png`): the generator's housing, cable trunks, arc gates. The first pass is the flat shape. The second is built from its footprint, with a full top, light from the top left, a ground shadow and only
Emerald palettes.

The tank and the transformer had a third pass on 17 December, matched to vanilla's machines: a slate outline all the way round, the owner's pick, so that both plants draw them the same. It's in the game, put there by `repaint.py`. In B1F the outline is a step darker, because slate is its floor's own colour. The owner then picked the same outline for the boards, gates, pipes, arc posts, cables and generator housing, but not the gantry (`indoor_vanilla.png`, drawn by `third.py`). The Station and the Hall have it on their boards, the only one of these pieces in there. The yard has it on its boards, gates and pipes (`yard_outlines.png`), put there by `yard_ink.py`, with 13 tiles left. B1F has it on its boards, pipes, arc posts, cables and generator housing (`basement_outlines.png`), put there by `base_ink.py`, which also puts the tanks' upper left edge back to navy. To make room, five of its palettes lost one of two slates that were all but the same, and palette 7 one of two browns; 16 tiles are still free. That's the last of the outlines.

**The detailing pass outside** (17 December 2026, `yard_art.py`, `two_passes_yard.png`):

- **Joins:** pipes run into the tanks or drop into the ground, beams land on bolted plates, fences meet, and no tree is cut in half. The cooling basin has a concrete rim all round. The Switching Station's second door had no path to the switchyard and now does.
- **Ground:** numbered bays, lane lines, arrows and drains from the Changu sets, with cracks and oil stains. Soot spreads from under the burst transformer.
- **Headlands:** sandy tracks to the two big turbines, a beach with a proper shoreline, paler grass, an anemometer and a wind vane on each (no windsocks: those are for airports), and boulders in the sea. A third anemometer stands on the mole, by the windy beam.
- **New pieces finished further:** plate seams, bolts and an outlet on the tanks. Lid bolts, lifting lugs and a gauge on the transformers, with wires strung between them. A bolt sign over the Hall's door.

The power puzzle is unchanged: `power.py` still finds 1,510 states and no dead ends.

**It fits.** Because the gatehouse is a warp at both ends, the outside map no longer has to match Senoko City, so it can have both tile sheets to itself:

| | Tiles |
|---|---|
| Ground, quay, sheds, containers | 309 |
| New pieces | 286 |
| The Hall, dark and lit | 70 |
| Turbines: medium, big, and the small ones at sea | 338 |
| **Total** | **1,003 of 1,008** |

That's nearly full, so anything else added outside has to replace something (`count_outside.py` counts it). The soot and the oil are the first to go. Palettes are tight too: about 13 of 13. If one more is needed, the containers lose a colour.

B1F needs about 850 of 1,008 tiles in a set of its own: 234 from the base, 373 new, up to 182 for the glow on the floor, and the generator. The glow is the first thing to simplify if it runs short. The "Pokémon in a tank" pieces aren't used.

A stopped and a turning turbine of the same size share tiles, so they can't be on screen together. `power.py` checks that they never are.

## Building it

1. **Outside and the gatehouse. Built 17 December 2026**, see "Phase 1 as built".
2. **The beams. Built 17 December 2026**, see "Phase 2 as built".
3. **Power outside. Built 17 December 2026**, see "Phase 3 as built".
4. **Switching Station. Built 17 December 2026**, see "Phases 4 and 5 as built".
5. **Generating Hall, 1F and 2F. Built 17 December 2026.**
6. **B1F:** twelve areas, arcs, blast doors and breakers, grunts, Shelly. **Built 17 December 2026**, see "Phase 6 as built".
7. **The bang and the town,** before and after. **Built 17 December 2026**, see "Phase 7 as built".
8. **Joining up** with the Desalination Plant, then a play-through. **Done 17 December 2026**, see "Phase 8 as built".

Needs one variable for the story and one for the boards (14 free), about 12 flags (299 free), one new movement behaviour and one new player state.

## Assumptions

- **It starts after Mo, always.** You can walk away from it and do Marina first, but the town stays worried. Changu's control tower doesn't wait for it: Matt has other lines there for somebody who hasn't met him yet.
- **Wild Pokémon:** the old map had none, so phase 1 gave the headlands a list of their own.
- **Captain Hassan** still gives Surf first. The beach on the west headland is the only place to surf from, so it can't skip a gate.
- **Mo doesn't battle beside you here,** because Haru does in the Desalination Plant.

## Decided by the owner, 17 December 2026

- Every town comes back except Inka City. Its power returns when the Desalination Plant's story is over.
- Falling costs nothing but the walk back. Upstairs you land downstairs. In water you're washed away, and wake on the shore in front of the beam.
- The recoloured Battle Factory is fine for now as the Generating Hall.
- No Pokémon-in-a-tank pieces in the basement.

## Phase 1 as built

`install_outside.py --write` packs `exterior.py` into the game: tiles, palettes, map and animation code. It stops if a pixel comes back different. Close Porymap first.

- **What's there:** the plant as it is before the bang. Lights on, turbines turning, gates open, boards blue. The Switching Station and Generating Hall are locked, with signs.
- **Tiles:** real layers needed more than the 1,003 estimated. It fits, with 11 slots to spare, because 194 slots hold the Hall, tanks and transformers in the north and the big and small turbines' blades in the south. They change over at row 28, where neither is on screen. In Porymap the big and small turbines therefore look scrambled; in the game they don't.
- **Palettes:** all 13 are used. Colours a step or two apart were folded together to get there.
- **Surf** only starts and ends on the west headland's beach. A check of every shore cell found no other way on or off. You can't fish from the quay for the same reason.
- **Wild Pokémon:** Voltorb, Magnemite, Electrike, Plusle, Minun and sea birds at Lv. 29 to 34, as in the reserve next door. Surfing and fishing too, and a night list.
- **People:** the two who were there, plus a quay worker, a switchyard worker and a fisherman. The `WORKER_M` and `WORKER_F` sprites were FireRed-only and crashed the map; they're switched on now, so later phases can use them as electricians.
- **For phase 3:** `outside.json` lists every cell that changes between calm, bang and saved, and where the gates, boards, turbines and beams are. All three states are already in the tileset. Stopped turbines need `TilesetAnim_PowerPlantTurbines` to hold a size still.

Tested: both ways in from Senoko, every yard and headland, behind the turbines, the changeover row, a menu and a battle in the south, all the people, night, and full speed. Not tested: real surfing and fishing, cycling, opening it in Porymap.

## Phase 2 as built

`src/beams.c`, with `in_game_beams.gif` recorded from the game. It works on any square with one of three new behaviours, so later maps only need to use them: `MB_BEAM_ACROSS`, `MB_BEAM_ACROSS_WINDY` (gusts) and `MB_BEAM_UP_DOWN`.

- **Timing,** in frames (60 a second), all at the top of the file: steady for 60, then leaning for about 120 until you fall. A gust gives 30 of warning, then pushes for 60. Its sound (`SE_M_GUST`, which loops) plays through both and then fades, by `PlayGustSE` in `src/sound.c`; a turbine you start gets the same, for about a second and a half. The first one always comes before you're across; later ones come every 3 to 4.5 seconds.
- **On a beam across the screen** you lean away and towards the camera, so you press Up or Down. The last lean is always towards the camera, where the fall can be seen.
- **Falling** fades with the hardware fade, so night stays as bright as it was. In the dark the player is moved back along the beam: the map isn't reloaded, so whatever phase 3 keeps in temporary variables survives.
- **Height:** the walkway is drawn low in its square, under the player's feet, and hangs 3 px into the square below (the owner's pick, B in `beam_height.png`). So keep the square below a beam free of props. The sea turbine's beam ends on a small landing at its ladder.
- **The Bike** stops at the start of a beam. The follower comes back out one step after the end.
- **The sea turbine's last square** is beam too, so phase 3's switch there is pressed while you balance. Talking stops the clock.
- **For phase 5:** falling to the floor below isn't written yet. `Task_FallOffBeam` is the place.

Tested: all four beams from every end, both protagonists, pressing with and against the lean, gusts, B, the bag and Save screen opened on a beam, a follower, the Bike, night. Not tested: loading a game saved on a beam (the harness can't save), real surfing near one.

## Phase 3 as built

The puzzle is in `src/power_plant.c`. Its tables are `src/data/power_plant.h`, written by `dev_scripts/power_plant/install_power.py --write` from `outside.json` and `power.py`, so the game and the proof can't disagree.

- **Variables:** `VAR_POWER_PLANT_STORY` (the names are in `constants/power_plant.h`) and `VAR_POWER_PLANT_BOARD`: five turbines and six gates, a bit each. The plant stays as you left it when you leave or save.
- **Coming back in:** with every megawatt switched on beyond the South gate, somebody who blacked out or flew off couldn't have opened it again. Walking in from the gatehouse like that makes the Station door let go of its 2 MW. `power.py` proves there's no dead end even if you leave at any moment: 1,744 states.
- **Blades:** the medium and big turbines stand still until you start them, then gather speed over two seconds. The small ones at sea never stop.
- **Mo** meets you at the burnt transformer, gives you a nudge and goes over the fence.
- **Trainers:** ten. Names changed where the only sprite is male or the name was taken: Mervyn, Sabri, Murali, Hakim and Cuthbert. "Electrician" is a trainer class of its own, with the FireRed Engineer's picture.
- **Board tops and gate posts** can't be walked behind any more, because they hid the player. The one exception is the Headland gate's west post: it's the only way to its board from the north.
- **Debug:** "Toggle Plant dark", at the end of the flags list. Leave the map and come back.

Tested: the shortest way through from start to finish, all five turbines, every board used on it, being short of power, Mo's scene, being seen and battled by Raju, every trainer's line, the ordinary day and the day after, and coming back in stuck. Not tested: battle balance.

## Phases 4 and 5 as built

Four maps in a group of their own: `PowerPlant_SwitchingStation`, `PowerPlant_StationCellar`, `PowerPlant_Hall_1F` and `PowerPlant_Hall_2F`. `install_inside.py --write` packs them from `interior.py`. Don't run it again after editing these maps in Porymap.

- **Tiles:** two small sets on the Building primary. `PowerPlantInside` (192 tiles of 495) is the Station, the cellar and 1F. `PowerPlantGantry` (268) is 2F, because the floor seen from above needs dark palettes of its own. New Mauville's lamps and fans still move.
- **Power:** the same boards, script and code as outdoors (`src/power_plant.c`). `VAR_POWER_PLANT_INSIDE` has a bit for each load and each standby set.
- **The Station** starts again by the door you come in by: fans on from the west, blue barrier open from the east. `board.py`'s rules say it can be crossed both ways from there.
- **The Hall** stays as you left it. Waking up in a Pokémon Centre and walking back in was checked from all 213 states of the boards: none is a dead end.
- **Falling:** off the gantries you land on the same square downstairs, and off the Station's beam in the cellar.
- **People:** Mo waits in the Hall's lobby. Once the plant is saved the doors stay open, the trainers have gone home and a worker is sweeping up.
- **Added to the plan:** a grunt on the north gantry, a Thunder Stone in the cellar and a Magnet upstairs by the Control room.
- **The lift** works, but goes nowhere until the basement is built.

Tested in the emulator: both buildings from door to door by the shortest way, every board on it, both standby sets, a fall in each, a trainer spotting you, the pair of grunts battled to the end, and the plant before, during and after.

## Phase 6 as built

`PowerPlant_Basement`, packed from `interior.py` by `install_basement.py --write`. Don't run it again after editing the map in Porymap.

- **Tiles:** two sheets of its own, 1,001 of 1,006 tiles and all 13 palettes. No pixel differs from the drawing. The arcs flicker between two frames.
- **Power:** `VAR_POWER_PLANT_LINES` has a bit for each line. `src/power_plant.c` works out which arcs are jumping and which doors are down. Posts and doors tell you their number and what's spare.
- **Coming back after a blackout:** the proof in `basement_board.py` started from nothing connected, and missed this. Eight of the 32 mixes of lines would have shut you out at the lift, all with Pinestamp and Changu both on (`basement_reentry.py`). So:
  - with those two on, Changu's breaker has tripped when you come back in;
  - once all five have been on, which is how you lose to Shelly, the scientist has been round and wedged every blast door open with an office chair, and you can walk straight back to her.
- **People:** the scientist in the crew room heals you. Ten grunts battle, three only talk.
- **Added to the plan:** an Electirizer in Torrent's stash and a Max Revive in the stores.
- **After Senoko's breaker** Mo takes you up, so you come out in front of the Hall with the lights on.
- **The cut cable stays cut** afterwards, whatever happens to Inka.

Tested in the emulator: the lift, all 11 throws of the shortest way through, every gate they open and shut, the scientist, Shelly battled and beaten, the last breaker, Mo's scene, and the plant afterwards.

## Phase 7 as built

- **The bang** plays as you step out of the Gym with the Lamp Badge: quiet, flash, sideways shake, a second bang, and Mo through the door and into you.
- **Other ways of hearing it:** a save that already had the Badge, or somebody who left the Gym another way, gets the flash, the shake and one line the next time they walk into Senoko. Mo isn't in that one.
- **Worried lines** are in for everybody in the table, including the Nurse, the café, the Mart, the station and the gatehouse. They heal, sell and answer as usual afterwards. The station attendant is the one at the ticket window.
- **Mo isn't in his Gym** while the plant is dark. Afterwards he says: "You put the lights back on, you know. I only run the place."
- **The music** stops for the bang and comes back when Mo has gone, at its usual volume.

Tested in the emulator: both versions of the bang and every worried line.

## Phase 8 as built

- **Senoko's last breaker** sets `FLAG_POWER_PLANT_SAVED`, opens Inka City's station, and Mo says where to go. The road east of Inka is open from then on, and Haru is at the Desalination Plant's gate.
- **Why Inka stays dark:** Mo puts it on the spare cable and the power still vanishes, because the Desalination Plant is eating it. That agrees with what he says on the phone when its lights come back.
- **Changu's control tower** doesn't wait for this. It only asks for Marina's Badge, and Matt has lines for both orders.
- **Debug menu:** "Power Plant won", "Plant dark" and the water plant's stages all keep the story's variable in step now.

**Played in one go, by a program pressing the buttons:** out of the Gym, the bang, the gatehouse, Mo at the transformer, every turbine, gate and board of the shortest way through outside, the Station, both floors of the Hall, the basement, Shelly, the last breaker, and back to Senoko. Then, as separate runs, the train to Inka, the road east, and Haru at the gate.

The basement runs at full speed with its arcs going: walking covers the squares it should in the gallery and in the chamber.

## Not tested

- **Difficulty.** The tests used a strong party and skipped most of the Trainers, so nobody knows yet how hard the battles are.
- **Walking feel and how long it takes.** A person hasn't walked it.
- **Link play, and saving halfway through a scene.**

## Files

`dev_scripts/power_plant/`: `exterior.py` and `interior.py` draw the maps, `art.py` the new pieces, `teeter.py` the sprites, `gust_art.py` the streaks of wind, `scenes.py` every picture here. `base_art.py` draws B1F's new pieces. `power.py`, `board.py`, `basement_board.py` and `check.py` are the proofs.
