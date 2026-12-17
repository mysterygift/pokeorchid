# The Desalination Plant

A plan (started 17 December 2026). Nothing here is in the game yet. It covers the second half of Team Torrent's double attack after the fifth Badge: the road east of Inka City, the plant, the water puzzle, the battle beside Haru against Matt and Courtney, and the explosion.
The first half (Senoko City, the Power Plant and Shelly) has a plan of its own. This half starts when that one sets `FLAG_POWER_PLANT_SAVED`.

Mockups: `dev_scripts/desalination_plant/mockups/`, numbered in story order. They are painted from the real tilesets by the scripts beside them and change nothing in the game.

## Decided already (the owner)

- The plant is by **Inka City**, reached from its **east** side along a new route that **follows the beach and then curves inland**.
- The player does a **water diversion puzzle** to get water to the boiler, which Torrent is overheating.
- **Haru** goes in with the player. Together they fight **Matt and Torrent Admin Courtney** in a multi battle.
- Courtney is a **recoloured sprite**.
- **Torrent succeeds.** Courtney says it's too late, the screen shakes and goes white, and Haru's **Xatu** Teleports both of them out.
- Afterwards the plant is **rubble and scorch marks**.
- **Existing tiles wherever possible.** Anything new gets a first pass, then a perspective, colour and shading pass.
- **The crater is very big, and made of existing tiles** (17 December).

Everything else below is a suggestion.

## The story

### Getting there

| Step | What happens |
|---|---|
| Before Badge 5 | Inka City's top street ends in road works, behind Marlin Co.'s warehouse. Two workmen stand at the barriers: "Marlin Co. is laying a new water main. Road's shut." / "Nobody told the plant, mind." |
| Badge 5 | The Senoko half: the explosion, the Power Plant, Shelly beaten. She says the plant was only half of it |
| The call | Mo's phone rings: the Desalination Plant by Inka City has stopped answering. Mo sends the player on |
| Senoko to Inka | **By train.** The script opens Inka City's station (`settrainstation`), so it works even if the player has never been there. Going overland is possible too, but it's most of the way round Tosa: the only way in on foot is Route 314 and the seawall, from the west |
| Inka City | The workmen have gone and their barriers are knocked aside. They were Torrent's, and the road was shut so that nobody would see the plant being taken |

Marlin Co. is already in the game as a front for Torrent: trucks with their lights off, and a man in a blue bandana who tells people to scram. This makes use of it.

### At the plant

Haru is at the gate. He was passing and saw the staff being marched into the control block.

> HARU: {PLAYER}! Torrent have shut everyone in. One of them says the boiler's been running dry since this morning.
> HARU: If it goes up, it won't stop at the fence. Inka City is over that hill.
> HARU: I'll get the people out. You find out where the water's going. I'll be right behind you.

1. **The yard.** Three grunts. The boiler house's front door is too hot to touch.
2. **The filter hall.** Three grunts. Frightened staff explain the plant: the sea comes in, goes through the filters, and the clean water goes on to the boiler. Salt water would wreck the boiler, so a trap shuts if any reaches it.
3. **The valve hall.** Three grunts, and the puzzle. Torrent has turned every valve so the sea runs straight back out of the outfall.
4. **A clue nobody has to read.** The board in the valve hall says: "BOILER 1: NO WATER. BOILER 2: OUT OF SERVICE." A scientist beside it says: "Number 2? Shut since spring. Funny, the wall's warm."
5. **The boiler hall.** Haru catches up, says that everybody is out, and heals the player's party. Boiler 1 is cooling.

### The battle and the end

> MATT: So you're the one Shelly lost to.
> MATT: Thank you for draining the outfall. I was wondering how we'd get out dry.
> COURTNEY: They have done everything we needed. How thorough.

The player and Haru fight Matt and Courtney. After it:

> MATT: Hm. Good. Archie will want to hear about you. I'll tell him some of it.

Matt walks out through the outfall.

> COURTNEY: You cooled Number 1. Very good.
> COURTNEY: Did nobody read you the board?

The camera goes to the board, then to Boiler 2, glowing. The floor starts to shake.

> COURTNEY: Number 2 has been lit since noon. The valve is welded. The gauge is in my pocket.
> COURTNEY: We're too late. All of us.

She goes after Matt. The shaking grows, and the screen starts going white.

> HARU: {PLAYER}, hold on to me! Xatu, Teleport!

White. One long rumble. Then the yard fades back in, with the plant gone.

> HARU: Everyone got out. We counted twice. But the plant...
> SCIENTIST: With both boilers it would have taken the coast. The hill, Inka City, all of it. You stopped one.
> HARU: They let us win that. I'm not letting them do it again.

`FLAG_DESALINATION_PLANT_DESTROYED` is set here.

### Why it isn't a cheat

The player solves the puzzle, and it works. Three things keep it honest:

- **It changes the result.** One boiler went up instead of two. That is why there is a crater inside the fence, and not where Inka City was. People say so afterwards.
- **It bought the time.** Everybody got out while Boiler 1 was cooling.
- **The twist is in plain sight.** The board, the warm wall, and the dry channel to Boiler 2 can all be seen before the battle.

### How it fits what's already there

| Already in the game | How this fits |
|---|---|
| Matt in Tiksi: "I let you get on with it", "Whoever keeps it keeps the harbour" | Here too he lets the player do the work, and walks out through a tunnel they drained |
| Matt only wants to own the sea; Archie wanted to save it | Without the plant Tosa has to buy its water, and water comes by ship. Marlin Co. has the ships. Matt will tell Archie "some of it" |
| Archie in the control tower, after Badge 6 | He comes later, and nothing here needs him |
| Shelly turns her back on Torrent in the Juran casino | A whole plant blown up behind Archie's back is a good reason. One line there could mention it |
| Haru, later the Champion | His first real defeat. He has an Xatu here, and not in his Champion team |

### Afterwards in Inka City

A few lines change: the taps are on for two hours a day, water comes in on Marlin Co.'s ships and costs more each week, and the plant's staff are staying at the Pokémon Centre. The same scientist from the yard thanks the player and hands over a Mystic Water.

## The maps

| Map | Size | Tileset | Mockup |
|---|---|---|---|
| `InkaCity` (changed) | 46 x 38, as now | Tosa Port, as now | `01` |
| `InkaCoastRoad` | 72 x 40 | New: plant set | `02`, `03` |
| `DesalinationPlant` | 46 x 42 | New: plant set | `04` |
| `DesalinationPlant`, ruined layout | 46 x 42 | New: ruin set | `05` |
| `DesalinationPlant_FilterHall` | 30 x 20 | New: plant interior set | `07` |
| `DesalinationPlant_ValveHall` | 37 x 22 | New: plant interior set | `08` to `13` |
| `DesalinationPlant_BoilerHall` | 24 x 18 | New: plant interior set | `14` |

- **The biggest is 4,698 squares** counting the border, against a limit of 10,240.
- **Inka City:** 30 squares change. The top street runs on to the east edge, and one tree moves down two squares. No door or person moves.
- **The coast road** joins Inka City with no offset. The plant joins on top of it, 24 squares in.
- **The ruin is a second layout of the same map**, switched by `setmaplayoutindex`, as Juran Casino and Pinestamp's festival do. The old doors are under the crater, where nobody can walk.
- **Region map:** the road at 16,14 and the plant at 17,13. No Orchid place uses either square.
- **The region's map group is full** (128 maps), so these go in a new one, `gMapGroup_DesalinationPlant`.

### The coast road

In from Inka City on a short cobbled street, down to the beach, along it past rocks and bathers, then north up the plant's own road. Two big pipes run beside it from the plant into the sea.
The strip of beach past the pipes can only be reached by Surf, which the player has by now. A good place for an item.

### The ruin

The crater is **30 x 19 squares** and takes all three buildings and the two upper basins. The gate, the road, the pipes, the fence and the lower basins are where they were, so the player knows the place.
It's built from General's own mountain blocks: the grass-topped cliff for the rim, the rock cliff for two terraces, and the rock shore round the sea at the bottom. **It needs no new tiles**, only two palettes for the burnt rim.

## The puzzle

Six round valves joined by channels. Each valve has a blade that turns a quarter, so the water bends one way or the other. Each is turned by a red handwheel beside it.

- **Start:** the sea comes in at the bottom right and goes straight out of the outfall.
- **Goal:** sea to the filters on the right, then the clean water back out of the filters to Boiler 1's grille on the top wall.
- **You can see the water.** It runs in the channels, dark for sea water and pale once it has been filtered.
- **The water is also the obstacle.** Channels with water in them can't be crossed. Dry ones can, at the steps marked in yellow and black. So each turn opens one way and shuts another.
- **The door to the boiler hall opens** when clean water reaches the grille. Sea water there only trips the salt trap, and the door stays shut.

### Checked by script

`valves.cpp` searches every state, and `valves.py --check` walks the drawn room square by square. They agree.

| | |
|---|---|
| Fewest turns | 8 |
| States the player can reach | 562 (valves and the walkway you stand on); 79 once joined walkways count as one |
| States with no way to finish | 0 |
| States cut off from the exit | 0 |
| Solved states where the door can't be reached | 0 |

One way through is drawn turn by turn in `11_valve_hall_steps.png`.

**For the code:** `src/senoko_gym.c` already redraws a board over a map and pans the camera to what changed. This needs the same, with six bits of state.

## Trainers

| Where | Who | Levels |
|---|---|---|
| Coast road | Fisherman, two Tubers, two Swimmers, Sailor, Hiker, Camper | 32 to 35 |
| Coast road, plant end | Two Torrent grunts | 34 to 35 |
| Yard | Three grunts | 35 to 36 |
| Filter hall | Three grunts | 35 to 36 |
| Valve hall | Three grunts | 36 to 37 |
| Boiler hall | **Matt:** Golbat 37, Muk (Alolan) 38, Swampert 39 | |
| Boiler hall | **Courtney:** Houndoom 37, Weezing 37, Camerupt 38 | |
| Partner | **Haru:** Xatu 37, Torpesquid 37, Fraxure 38 | |

- **Where the levels come from:** Mo has Lv 33 to 35 and Corral City's Marina 38 to 40.
- **Matt's three** are younger versions of Pokémon he has in Tiksi.
- **The battle** uses the method from `ColdStorageTest`: the player picks three Pokémon, then `multi_2_vs_2` with Haru as the partner. He needs a new partner entry, because `PARTNER_HARU` is Lv 27 to 28.
- **Losing** sends the player to the last Pokémon Centre. The valves stay solved, so they walk straight back to the battle.

## Courtney

The game has no Courtney picture, so she starts as the Magma grunt, who has the same hood.

- **A, colours only:** five of the sixteen colours change, to the Aqua Admins' own blues, with lavender hair. The Magma badge is still there, in blue.
- **B, colours and a little more:** the badge becomes a wave, and the Magma Admin's cape hangs behind her.
- **Walking sprite:** colours only. It needs a palette of its own, because no existing one has both the blue and the lavender.

I'd take **B**. It reads as an Admin, and the M is gone.

## Tiles

| Set | Reused | New | Palettes (room for 7) |
|---|---|---|---|
| Plant and coast road | 141 | 57 | 7 |
| Ruin | 41 | 113 | 7 |
| Plant interior (three rooms) | 149 | about 142 | 7 |

There is room for 512 in each. The counts are from the drawings, with mirrored tiles merged. Packing may move them a little. General's own tiles aren't counted, because every outdoor map has them.

**Where the reused ones come from**

| Piece | From |
|---|---|
| Yard, sheds, control block, fence, truck, crates, barriers | Changu Airport |
| Basin rails, interior walls and floor, boilers, consoles, machines | Facility (the old Aqua Hideout) |
| Filter tanks | The base under Changu Cargo |
| Crater, beach, sea, trees, scorched ground | General |

**Looked at and not used:** Wind Power Plant (kept for the Power Plant half), New Mauville's generator (orange, and it reads as electricity), Abandoned Ship, the Senoko and Inka Gyms, and Fallarbor's craters (two squares wide).

**New, in two passes:** the round valves, channels, steps and handwheels, the boiler's grille and glass pipes, the outdoor pipes, the striped stacks and the fallen one, and the rubble. V1 and V2 are side by side in `06`, `12` and `13`.

**Only recoloured:** the brick boiler house (the airport's shed), the filtered water, the glowing boiler, the burnt trees and the crater's rim.

## What it needs

| | |
|---|---|
| Flags | About 16: the plant destroyed, Haru met, Boiler 1 fed, six for the valves, three to hide people, four items. `FLAG_UNUSED_0x2A1` onwards are free |
| Variables | None. Every one in `vars.h` is taken, which is why the valves use flags |
| Trainer slots | 21. I'd take the first 21 marked `// FREE`, `TRAINER_HUGH` to `TRAINER_DENISE`. None is reserved, and the Power Plant half may want the same ones |
| Partner | One new entry for Haru |
| Map group | One new |
| Sprites | Courtney's battle picture, her walking sprite and its palette |

## Phases

1. **Tilesets.** Pack the three sets, and render them back to check them against the mockups.
2. **The way there.** Inka City's street, the road works, the coast road and its Trainers, the region map.
3. **The plant before.** Yard, filter hall, grunts and staff.
4. **The valve hall.** The puzzle in C, checked against the solver.
5. **The battle.** Courtney, Haru's new team, Matt, losing and coming back.
6. **The end.** The shake, the white, Teleport, the ruined layout, and what people say afterwards.
7. **Joining the halves.** Mo's call, the train, and a play-through from Badge 5.

Phases 2 to 6 can be tested with a debug switch, before the Power Plant half is ready.

## Assumed

- The player can go to Inka City before Badge 5, so something has to shut the road.
- Nobody dies. Every worker gets out.
- The ruin stays a ruin, and the player can come back to it.
- Haru has an Xatu only here.
- There is no real timer. "Hurry" is only in what people say.

## Questions for the owner

1. **Courtney:** A (colours only) or B (with the cape and the wave)?
2. **The twist:** is it all right that the player saves Boiler 1 and a second boiler goes up?
3. **Matt and Courtney** both get away through the outfall. Should Courtney turn up again later, or is this her only scene?
4. **The plant afterwards:** a ruin for good, or rebuilt after Tiksi?
5. **Names:** battles still say "Team Aqua" and "Aqua Admin", which are the class names in `src/battle_main.c`. Should they become "Team Torrent" and "Torrent Admin" everywhere? The storyboard shows the new name.
6. **The route:** is "Inka Coast Road" right, or should it have a number?
