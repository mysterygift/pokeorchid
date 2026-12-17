# The Desalination Plant

**Built 17 December 2026**, and joined to the Power Plant half; see "Build status" at the end. It covers the second half of Team Torrent's double attack after the fifth Badge: the road east of Inka City, the plant, the water puzzle, the battle beside Haru against Matt and Courtney, and the explosion.
The first half (Senoko City, the Power Plant and Shelly) has a plan of its own. This half starts when that one sets `FLAG_POWER_PLANT_SAVED` and every town but Inka City has its lights back. **Everything inside Inka City belongs to this half.**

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
- **Inka City stays dark.** "All towns come back except for Inka City where the boiler is. Power comes back after the event there is complete." (17 December)
- **Frea is busy.** "Inka's gym leader will be occupied in cold storage with her pokémon keeping all of the food cold to prevent any food shortages across the region." So her Gym can't be challenged until this event is over. (17 December)
- **No holding tanks** from `gTileset_ChanguBase` (17 December). They were in the first mockups of the yard, filter hall and valve hall, and have been taken out.
- **The plant is one large building with very little forecourt.** You see only its front, never its back. The owner likes the idea of the after map, so that stays. (17 December)
- **The boiler hall is to feel more climactic.** Redesigned the same day.
- **Courtney is version B**, with the badge and the cape. (17 December)
- **The twist stays:** the player saves Boiler 1, and Boiler 2 goes up. (17 December)
- **The plant is a crater until Courtney is beaten on Kantu Peak. Then it's rebuilt on the same site,** by public support and in spite of the cost, so that the Reserve is left alone. (17 December. This replaces "a ruin for good".) See "The rebuilt plant".
- **The new plant works by reverse osmosis.** It doesn't burn fuel to heat water. (17 December)
- **The loss starts the next part of the story.** See "What it leads to". (17 December)
- **Courtney returns later in the game.** (17 December)
- **Build it.** The owner gave the go-ahead on 17 December.
- **Battles say "Team Torrent" or "Torrent Admin",** everywhere in the game. Matt counts as an Admin. (17 December)
- **The road is Route 315,** the next number after Tosa's highest. (17 December)

Everything else below is a suggestion.

## The story

### Getting there

| Step | What happens |
|---|---|
| Before Badge 5 | Inka City's top street ends in road works, beside the lorry depot. Two workmen stand at the barriers: "We're laying a new water main. Road's shut." / "Nobody told the plant, mind." |
| Badge 5 | The Senoko half: the explosion, the Power Plant, Shelly beaten. She says the plant was only half of it |
| The call | Mo's phone rings: the Desalination Plant by Inka City has stopped answering. Mo sends the player on |
| Senoko to Inka | **By train.** The script opens Inka City's station (`settrainstation`), so it works even if the player has never been there. Going overland is possible too, but it's most of the way round Tosa: the only way in on foot is Route 314 and the seawall, from the west |
| Inka City, in the dark | The only town without power. The Gym is shut. Frea is in the cold store, and points the player east (next section) |
| The east road | The workmen have gone and their barriers are knocked aside. They were Torrent's, and the road was shut so that nobody would see the plant being taken |

Marlin Co., Torrent's front, used to have its warehouse in Inka. The owner moved it all to the Industrial Park by Changu (17 December 2026), because Inka already has the Desalination Plant. So the road works have no company's name on them.

### Inka City in the dark

**When:** from the bang in Senoko (`VAR_POWER_PLANT_STORY` at 2 or more) until `FLAG_DESALINATION_PLANT_DESTROYED`. Before the bang, Inka City and its Gym are as they are today. `FLAG_POWER_PLANT_SAVED` changes nothing here: the rest of Tosa lights up, and Inka doesn't.

**Why only Inka:** its line runs through the Desalination Plant, and Torrent is using all of it to heat the boilers. Mo can send as much as he likes and none of it gets past. That also explains the dead Inka breaker in the Power Plant's basement.

**What it looks like** (`18`): the same map. At night no window lights up, and by day the glass is dull. Indoors, the houses, Mart and Pokémon Centre are dim. The station is lit, because the railway has a supply of its own, so the trains still run.

**The Gym is shut.** The Gym Guide stands outside, on the square in front of the door, so nobody can get in:

> Gym Guide: Frea's not in! She's at the cold store, with every Ice type she has.
> Gym Guide: It's the big blue roof, past the Pokémon Centre. Wrap up warm!

**Frea's scene** (`19`, `20`). The Cold Distribution Centre's door, which has never opened, does now. Frea and her six Pokémon have a bay each, and two workers carry boxes.

> Frea: Door, please. You're letting the warm in.
> Frea: Tosa got its lights back. We didn't. No power, no fridges. So we are the fridges.
> Frea: Every crate of imported food comes through here. If this lot spoils, the whole region goes short by the weekend. The Gym can wait.
> Frea: That road east had no permit. I checked. Go and see why.

- Before Shelly is beaten, "Tosa got its lights back. We didn't." becomes "The lights went, all over Tosa.", and the last line is left out.
- If the player already has her Badge, "The Gym can wait" becomes "You've got my Badge, so you know how I like things done. Carry on."
- Her Pokémon can all be talked to. Avalugg: "Avalugg is lying very still, on purpose."
- The scene isn't compulsory. Once the Power Plant is saved, the road east is open whether or not the player has seen Frea.

**What people say**

| Who | In the dark | Afterwards |
|---|---|---|
| Port worker by the cold store | In and out, quick as you can. Every time that door opens, Frea looks at her watch. | Not one crate lost! Frea had us count them twice. |
| Second port worker (moves here from the lorry depot) | Forty pallets of fish, and a Weavile telling me where to put them. | The water comes by ship now. Funny how quickly the ships were ready. |
| Man in the square | I've never seen Frea run before. She didn't drop the clipboard, though. | The taps are on for two hours a day. I've filled every pan I own. |
| Woman by the Centre | The warehouses have gone quiet. I never thought I'd miss the forklifts! | Forklifts at three in the morning again. Lovely. |
| Schoolkid | It's SO dark at night. You can see every star! | I saw the flash from my window. The whole sky went white. |
| House, Snorunt's owner | My Snorunt's been at the cold store since the lights went. It's never had so much overtime. | My Snorunt got a whole tray of ice cubes. And a certificate. |
| House, old farming family | No lorries all day. It sounds like it did when this was all fields. | The well still works. We've had half the street round with buckets. |
| House, road works job | The road works had a generator running. Who keeps one of those ready? | Nobody's called back about that job. I can't say I'm sorry. |
| House, Spheal fan | Frea came for all her Ice types, even Spheal. It looked very proud. | Spheal's back! It slept for a whole day. |
| Nurse | The healing machine runs on its own battery, so your Pokémon are in good hands. (heals as normal) | (as normal) |
| Mart clerk | The fridges are empty. Frea's people took the lot. Everything else is on the shelf. (sells as normal) | (as normal) |
| Station receptionist | The railway has its own supply. Ours is the only light in town! (trains run) | (as normal) |

### The lights come back

Power returns with `FLAG_DESALINATION_PLANT_DESTROYED`. The player sees it happen once, the first time they walk into Inka City afterwards: the windows flicker twice and stay on, and the phone rings.

> Mo: Something was eating Inka's power. It's stopped. Look up!
> Mo: I heard about the plant. ...You got everybody out. Hold on to that.

Then the Gym Guide is back inside, Frea is at the top of her fourth hall, and the cold store's door says "Staff only" again. Her line in the Gym before the battle stays as it is.

### At the plant

Haru is at the gate. He was passing and saw the staff being marched inside.

> Haru: {PLAYER}! Torrent have shut everyone in. One of them says the boiler's been running dry since this morning.
> Haru: If it goes up, it won't stop at the fence. Inka City is over that hill.
> Haru: I'll get the people out. You find out where the water's going. I'll be right behind you.

1. **The forecourt.** Three grunts, two of them either side of the door. The brick wing's own door is too hot to touch, and its furnace windows are glowing. The middle door is the only way in.
2. **The filter hall.** Three grunts. Frightened staff explain the plant: the sea comes in, goes through the filters, and the clean water goes on to the boiler. Salt water would wreck the boiler, so a trap shuts if any reaches it.
3. **The valve hall.** Three grunts, and the puzzle. Torrent has turned every valve so the sea runs straight back out of the outfall.
4. **A clue nobody has to read.** The board in the valve hall says: "BOILER 1: NO WATER. BOILER 2: OUT OF SERVICE." A scientist beside it says: "Number 2? Shut since spring. Funny, the wall's warm."
5. **The boiler hall.** Haru catches up, says that everybody is out, and heals the player's party. Boiler 1 is cooling, and Boiler 2 looks just as dead. Then one more clue, besides the embers behind Boiler 2's bars:

> Haru: Number 1's stone cold. So why are Inka's lights still off?

### The battle and the end

> Matt: So you're the one Shelly lost to.
> Matt: Thank you for draining the outfall. I was wondering how we'd get out dry.
> Courtney: They have done everything we needed. How thorough.

The player and Haru fight Matt and Courtney. After it:

> Matt: Hm. Good. I'll remember you, and I don't say that to many people.

Matt walks out through the outfall.

> Courtney: You cooled Number 1. Very good.
> Courtney: Did nobody read you the board?

The camera goes to the board, then to Boiler 2. Its fire door blazes up, and the whole room turns red. The floor starts to shake.

> Courtney: Number 2 has been lit since noon. The valve is welded. The gauge is in my pocket.
> Courtney: We're too late. All of us.

She goes after Matt. Steam bursts from the pipes, bits of the roof come down, the shaking grows, and the screen starts going white.

> Haru: {PLAYER}, hold on to me! Xatu, Teleport!

White. One long rumble. Then the forecourt fades back in, with the building gone.

> Haru: Everyone got out. We counted twice. But the plant...
> Scientist: With both boilers it would have taken the coast. The hill, Inka City, all of it. You stopped one.
> Haru: They let us win that. I'm not letting them do it again.

`FLAG_DESALINATION_PLANT_DESTROYED` is set here.

### Why it isn't a cheat

The player solves the puzzle, and it works. Three things keep it honest:

- **It changes the result.** One boiler went up instead of two. That is why there is a crater inside the fence, and not where Inka City was. People say so afterwards.
- **It bought the time.** Everybody got out while Boiler 1 was cooling.
- **The twist is in plain sight.** The board, the warm wall, the dry channel to Boiler 2, and Inka City's lights still being off can all be noticed before the battle.
- **Something good comes of it.** Inka's lights come back on, and no food is lost.

### How it fits what's already there

| Already in the game | How this fits |
|---|---|
| Matt in Tiksi: "I let you get on with it", "Whoever keeps it keeps the harbour" | Here too he lets the player do the work, and walks out through a tunnel they drained |
| Matt only wants to own the sea; Archie wanted to save it | Without the plant Tosa has to buy its water, and water comes by ship. Marlin Co., at the Industrial Park by Changu, has the ships. |
| Matt in the control tower, after Badge 6 | It comes later, and Matt's lines there remember this battle |
| Shelly turns her back on Torrent in the Juran casino | A whole plant blown up is a good reason. One line there could mention it |
| Haru, later the Champion | His first real defeat. He has an Xatu here, and not in his Champion team |

### Afterwards in Inka City

The lines are in the table above: the lights are on, but the taps only run for two hours a day, and water comes in by ship. The plant's staff are staying at the Pokémon Centre. The scientist from the forecourt thanks the player there and hands over a Mystic Water.

**The shortage is all over Tosa, not only here.** Every town is under tight water limits after the explosion, so other towns need a line or two about it as well. Those belong to the next part of the story.

### What it leads to

The owner's outline, 17 December. Its plan is `water_plant.md`, in another session:

- **Officials go round Changu and the small towns** asking people to approve digging for aquifers in the **North Tosa Reserve**. The wells and the first surveys there stay in the story.
- They propose **a new water plant near Kantu Falls**. Work starts, but **it never opens**.
- **It divides the locals,** who are living under the water limits.
- **Courtney comes back there.** The player has to fight her off in the cave at the top of **Kantu Peak**.
- **Beating her comes with a rally of public support** for rebuilding on the old site by Inka City, whatever it costs, to protect the Reserve. People all over Tosa take up conservation.
- **The wells are filled in** once Courtney is beaten and this plant is open again.

What this half leaves for it: `FLAG_DESALINATION_PLANT_DESTROYED` set, Courtney's sprites and Trainer pictures, and Courtney and Matt both free.

## The maps

| Map | Size | Tileset | Mockup |
|---|---|---|---|
| `InkaCity` (changed) | 46 x 38, as now | Tosa Port, as now | `01`, `18` |
| `InkaCity_ColdStore` | 22 x 17 | Cold storage, as it is | `19` |
| `Route315` | 76 x 40 | New: plant set | `02`, `03` |
| `DesalinationPlant` | 46 x 42 | New: plant set | `04` |
| `DesalinationPlant`, ruined layout | 46 x 42 | New: ruin set | `05` |
| `DesalinationPlant`, building work | 46 x 42 | New: site set | `46` |
| `DesalinationPlant`, rebuilt | 46 x 42 | New: rebuilt set | `46` |
| `DesalinationPlant_FilterHall` | 30 x 20 | New: plant interior set | `07` |
| `DesalinationPlant_ValveHall` | 37 x 22 | New: plant interior set | `08` to `13` |
| `DesalinationPlant_BoilerHall` | 22 x 27 | New: plant interior set | `14` |
| `DesalinationPlant_MembraneHall` | 30 x 20 | New: membranes set | `47`, with the tube from `48` |

- **The biggest is 4,698 squares** counting the border, against a limit of 10,240.
- **Inka City:** 30 squares change. The top street runs on to the east edge, and one tree moves down two squares. The cold store's door, at 10,13, becomes a real one. In the dark, one port worker moves and the Gym Guide comes outside.
- **The dark needs no second map and no new tiles.** The game marks the window colours that glow at night. A small function leaves them unlit and dulls them while Inka is dark.
- **The coast road (Route 315)** joins Inka City with no offset. The plant joins on top of it, 24 squares in.
- **The ruin is a second layout of the same map**, switched by `setmaplayoutindex`, as Juran Casino and Pinestamp's festival do. The old doors are under the crater, where nobody can walk.
- **Region map:** the road at 16,14 and the plant at 17,13. No Orchid place uses either square.
- **The region's map group is full** (128 maps), so these go in a new one, `gMapGroup_DesalinationPlant`.

### The coast road

In from Inka City on a short cobbled street, down to the beach, along it past rocks and bathers, then north up the plant's own road. Two big pipes run beside it from the plant into the sea.
The strip of beach past the pipes can only be reached by Surf, which the player has by now. A good place for an item.

### The plant

One building, 38 squares wide, from one side of the fence to the other. Its roofs run off the top of the map, and the fence meets the walls on both sides, so nobody can walk round and see the back.

- **Left, the boilers:** brick, two striped stacks, and furnace windows that glow.
- **Middle, the way in:** three floors of glass, the water company's sign, and the only door.
- **Right, the intake:** a blue warehouse with loading doors. The two pipes from the sea go in through its wall.

In front there are five rows at most: a strip of concrete, lawns with trees and flowers, the gate, then the road, which is now five squares wide so the door sits in the middle of it.

The player's screen shows only about four rows above them, so at the door they see the sign and the glass but not the roofs (`21`). **I'd pan the camera up the front once, when Haru speaks at the gate.** That's what shows how big it is.

### The ruin

The crater is **30 x 19 squares** and stands exactly where the building did. The gate, the road, the pipes, the fence and the lawns are where they were, so the player knows the place. The concrete is the building's floor. The two basins were inside it, and are now open to the sky. A stump of the front wall still stands at each end, one brick and one white.
It's built from General's own mountain blocks: the grass-topped cliff for the rim, the rock cliff for two terraces, and the rock shore round the sea at the bottom. **It needs no new tiles**, only two palettes for the burnt rim.

### The boiler hall

The player comes in at the bottom and walks up a paved way between two big basins. The left one is full, because they've just filled it. The right one is dry. Steps lead up to a platform with a giant boiler on each side, and Matt and Courtney between them. The hall is narrow enough that both fire doors are on the screen during the talk.

The same map is shown three ways (`14`):

1. **Walking in:** low, cold light. Both boilers look dead. There's a line of embers behind Boiler 2's bars, for anybody who looks.
2. **After the battle:** Boiler 2 lights, and it's the only light in the room. Everything else goes red.
3. **The last seconds:** steam, rubble and shaking, then white.

The light is only a change of palettes, so it costs no tiles and no second map. The steam is Rock Climb's dust cloud in white. The steps, flags, rails, stripes and pumps are the old hideout's. Only the big boiler is new, drawn from the hideout's smaller one (`22`).

If the player loses and comes back, the room is as they first saw it.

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
| Forecourt | Three grunts | 35 to 36 |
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

**The owner picked B** (17 December).

## Tiles

| Set | Reused | New | Palettes (room for 7) |
|---|---|---|---|
| Plant and coast road | 156 | 59 | 6 |
| Ruin | 41 | 137 | 7 |
| Plant interior (three rooms) | 108 | about 270 | 7 |
| Cold store (the tileset as it is) | 114 | 0 | 6 |

There is room for 512 in each. The counts are from the drawings, with mirrored tiles merged. Packing may move them a little. General's own tiles aren't counted, because every outdoor map has them.

**Where the reused ones come from**

| Piece | From |
|---|---|
| Forecourt, the brick wing and the middle of the building, fence, truck, crates, barriers | Changu Airport |
| The blue and white wing | Tosa Port's cold warehouse |
| Drums, sacks, drains, painted arrows | Changu Cargo |
| Basin rails in the ruin, interior walls and floor, boilers, consoles, machines | Facility (the old Aqua Hideout) |
| Filters | Facility: the old hideout's domed pressure vessel |
| Cold store | Cold storage |
| Crater, beach, sea, trees, scorched ground | General |

**Not to be used:** the holding tanks from the base under Changu Cargo (the owner, 17 December).

**Looked at and not used:** Wind Power Plant (kept for the Power Plant half), New Mauville's generator (orange, and it reads as electricity), Abandoned Ship, the Senoko and Inka Gyms, and Fallarbor's craters (two squares wide).

**New, in two passes:** the round valves, channels, steps and handwheels, the boiler's grille and glass pipes, the big boiler, the outdoor pipes, the striped stacks and the fallen one, the sign, the furnace windows, the two wall stumps and the rubble. V1 and V2 are side by side in `06`, `12`, `13` and `22`.

**Only recoloured:** the brick wing (the airport's shed), the filtered water, Boiler 2 alight, the burnt trees and the crater's rim.

## What it needs

| | |
|---|---|
| Flags | About 14: the plant destroyed, Haru met, Frea met, Boiler 1 fed, the lights seen coming back, five to hide people, four items. `FLAG_UNUSED_0x2A1` onwards are free |
| Variables | One, for the six valves. 32 marked `// Unused Var` in `vars.h` aren't used anywhere, such as `VAR_ROUTE102_STATE` |
| Code | The valve board, and one small function that pulls a map's palettes towards a colour. It darkens Inka City and lights the boiler hall |
| Trainer slots | 21. I'd take the first 21 marked `// FREE`, `TRAINER_HUGH` to `TRAINER_DENISE`. None is reserved, and the Power Plant half may want the same ones |
| Partner | One new entry for Haru |
| Map group | One new |
| Sprites | Courtney's battle picture, her walking sprite and its palette |

## Phases

1. **Tilesets.** Built, 17 December: `gTileset_DesalinationPlant` and `_DesalinationRuin` outside, `_DesalinationInside` (filter and valve halls) and `_DesalinationBoiler`. Three rooms were too many tiles for one set.
2. **The way there.** Built: Inka City's street, the road works with a road barrier that runs north to south (the first pass's board on the second pass's feet), Route 315 and its Trainers, the region map.
3. **Inka City in the dark.** Built.
4. **The plant before.** Built.
5. **The valve hall.** Built: the puzzle in C, checked against the solver.
6. **The battle.** Built.
7. **The end.** Built.
8. **Joining the halves.** Done 17 December 2026: see "Phase 8 as built" in `power_plant.md`.

To play it now: Debug menu, Flags & Vars, switch on the Power Plant's toggle, then go to Inka City. "Desal. Plant gone" sets the story to its end, or back to the start.

## The rebuilt plant

**The owner picked look A2 (17 December):** "I like building A2". The sides join the middle, and the two blue roofs stay. **The owner approved the crane on 17 December** ("new crane is better"), so the building work, the new plant and the membrane hall are all in the game. The cut-open tube with its new shading (`48`) is approved as well ("yes it's better"), so every piece is picked. A2 with every pick in it is `46`, and the membrane hall is `47`. The code is `dev_scripts/desalination_plant/rebuild.py` and `rebuild_art.py`. `rebuild.py --check` tests that the door can be reached, that nobody can walk behind the front, and that every tile keeps to its palettes.

All three looks keep the same gate, road, pipes, lawns, middle block and front door. None has a chimney, a boiler or fuel. Sea water comes in through the two pipes, pumps push it through racks of membranes, and Senoko's turbines supply the power, through the transformer on the left-hand lawn.

| Look | Sheet | What it is | Tiles reused | Tiles new or from the Power Plant |
|---|---|---|---|---|
| A. The same building (picked first) | `25` | The boiler house comes back as a second blue hall, with the membranes behind glass. Two fresh-water tanks on its roof | 99 | 146 |
| A1. One building | `38` | A, with the middle's ground floor, windows, piers, white bands and parapet carried right across, and one flat grey roof | 75 | 186 |
| **A2. Blue roofs kept (the owner's pick)** | `38` | The same front as A1, with the two blue roofs left as they are in A | 86 | 165 |

B (glass from end to end, `26`) and C (a garden on the roof, `27`) weren't picked.

### The sides, joined to the middle

The owner, 17 December: "Maybe change the sides of the building though to look more like a continuous part of the central building?" The code is `joined.py`, and `joined.py --check` tests it.

- Nearly everything is the middle block's own tiles. The old plant's blue stays as a line along the parapet.
- The membranes sit in two wide bays between the middle's own piers. The loading doors are set into the ground floor on the right.
- The middle still stands one square forward, with the sign and the way in.
- **At the game's screen size A1 and A2 look almost the same** (`39`), because the roof is off the top of the screen. They only differ when the camera moves up.
- From the path, A shows two rows of tubes and A1 and A2 show one, as their windows sit one square higher.
- The building work is drawn to match each (`40`). For A2, with the picked pieces, it takes 98 tiles again and 223 new.

### The membrane tubes

The owner, 17 December: "It's because the ends of the tubes in V2 don't seem to connect to the faces". So each body is now its own round end swept backwards (`36`, `37`): one width, one outline, one set of shading. The blue band goes round the tube. There are a quarter as many, twice as wide. Only the top row shows its full length, and the row below tucks in under it. The tubes behind the glass outside are the same ones. The owner: "Membrane tube V3 is great".

**One tube is cut open on a stand for visitors** (`44`, `45`). The owner asked for a perspective pass on it, so V2 lies on its side with its cut ends turned towards us. There's the white casing, then the blue membrane rolled up inside it, then the thin pipe that carries the clean water out. The stand shows its top, and two cradles hold the tube. It's a little fatter than the tubes in the racks, because at their size the roll can't be seen. It took up 4 x 3 squares.

**V2 wasn't right.** The owner, 17 December: "the tube has lost the side on profile. It just needed better shading". So V3 (`48`) is V1's drawing again, pixel for pixel in outline, and only the shading is new: each layer is shaded as a round tube, with a thin shade where it comes out of the one before, and a shadow on the stand. It takes up 3 x 2 squares. The owner: "yes it's better".

**What the player can see.** From the door, all the looks are the same, because only the middle block fits on the screen. The membranes come into view a few steps to either side. The roof is only ever seen if the camera moves up over it, as it does at the gate today. A camera move up the new roof the first time would show it, but that's a scene, so it's the owner's call. Sheet `39` has game-size screens.

**The building work** (`29`) is a layout of its own between the two. The crater is filled with sand. The intake is nearly finished, the middle has its ground floor, and the left wing is steel. Barriers stop the player in the forecourt. For A as it was, it uses 119 tiles again and 167 that are new or from the Power Plant.

**Inside** (`30`, `47`): one room, where the filter hall was. Sea water on the left, pumps, racks, drinking water on the right. A scientist explains the membranes, somebody by the clean water pours a glass for you and heals your party, and the engineer by the pumps gives you a Big Pearl that was stuck in the intake. A schoolboy and an old man are visiting, and the tube and the consoles can be read.

The new tiles' three passes are side by side in `31` and `32`.

### The third pass: closer to vanilla Emerald

The owner, 17 December: "Do a perspective pass on all new Tiles. And make sure it aligns with the look of Gen 3 base pokeemerald tile set". The code is `art_gen3.py`, and `compare.py` draws each piece beside the nearest vanilla one (`33`).

What the second pass got wrong, measured against vanilla:

- **Outlines were too pale.** Vanilla's machines, rails and boulders have dark slate round 90 to 99% of their edge. Most of ours had between 16 and 72%.
- **Too much fine detail:** thin ladders, ragged edges, glints one pixel wide.
- **Some pieces weren't needed.** The crane's mast is now Mossdeep's rocket gantry.

### The owner's picks, piece by piece

The owner, 17 December: "I like the: New pipes, old smoke stack, new valve basin, new tank power plant; new crane (do a perspective pass on the top portion of it though), new transformer, old scaffolding, new roof trough, ew pressure vessels, I like the new rubble, old steel frame, new grille / If I'd dint comment on it don't change it".

| Piece | Version | Where it stands |
|---|---|---|
| Pipes, bends, the pipe between the filters, the pipe with a window | New | **On dev** |
| Valve basin, grille | New | **On dev** |
| Rubble and the heap of rubble | New: the boulders. The broken blocks and brick are dropped | **On dev** |
| Chimneys | Old | Unchanged |
| Fallen chimney, broken walls, hand wheels, channels, giant boiler | Not mentioned | Unchanged |
| Tank, transformer, membrane tubes | New | In the game at stages 6 and 7. The Power Plant session looks after Senoko's own |
| Crane | New, with its top redrawn (`43`), approved | In the game at stage 6 |
| Scaffolding, steel frame | Old | In the game at stage 6 |
| Roof light, pump | Not mentioned, so the old ones. The blue pump is back | The pump is in the membrane hall. A2 has no roof light |
| Roof trough | New | Not used: A2 has none |

**The crane's top.** The arm, peak, cab and weight were flat and side-on while the mast and foot weren't. Now you see the arm's top as well as its front, the cab's roof and the weight's top, and the peak has four legs.

### What went into the game

The new pieces are in `art_game.py`: the second pass, with only the picked pieces swapped in. `install.py` and `install_inside.py` use it. The new basin's edges are cut to meet the old channels.

- Before installing, both scripts were run unchanged, and they gave the game's files back exactly. So nobody had edited those tiles by hand.
- Only the four tilesets changed. Squares, collision, elevation and behaviours are the same, and so is the valve puzzle's data.
- In the emulator: Route 315, the plant, the filter hall, the valve hall with all six wheels turned, the boiler hall as you walk in, and the crater. The end of the boiler hall was played from the battle to the crater, and the boulders fall where they should.

**A sheet never changes once the owner has seen it.** A redrawn piece gets a sheet with a new number, so that a pick always points at the picture it was made from. `33` to `35` are the ones these picks came from.

**The install scripts.** On 17 December the forecourt's drums and sacks were redrawn in place to match the Changu warehouse (0b563c286a). `install.py` now draws the same ones, from the warehouse's own tiles and packed into palette 10 the same way, and gives the game's three maps back exactly. Run the scripts in this order: `install.py`, then `install_rebuilt.py`, which copies the rows that Route 315 can see. `install_inside.py` stands alone. Don't run any of them after editing a map in Porymap.

### When it happens

**Decided.** The owner, 17 December: "Timing sounds good". The water plant plan's session keeps the stages:

| Stage | The plant |
|---|---|
| 1 to 5 | The crater, as now |
| 6, Courtney beaten | The building work. People in the towns talk about the rally |
| 7, Matt beaten on the ship | The new plant is open, the water limits end, and the wells are filled in |

The plant's map has two more layouts, picked by `VAR_WATER_PLANT_STATE` as the player walks in. The membrane hall is a map of its own, and the front door leads there or to the old filter hall, whichever is right (`setdynamicwarp`, in the map's `ON_LOAD`). Agreed with the water plant's session on 17 December: it owns the variable, which only moves as the player enters a town, so the map never changes under them. This plan owns the plant, Route 315, Inka City's maps and their lines.

No scene is planned at the rebuilt plant. Ordinary people have a line each at stages 6 and 7: five at the building work with a Machoke, three on the forecourt, five in the hall, and the worker on Route 315. Inka City has stage 6 lines about the rally, in the street, two houses and the Pokémon Centre. **A proper opening scene would be a new idea, for the owner to decide.**

### What's built (phase W6b)

| | |
|---|---|
| Layouts | `LAYOUT_DESALINATION_PLANT_SITE`, `_REBUILT` and `_MEMBRANE_HALL` |
| Map | `DesalinationPlant_MembraneHall`, the only new one |
| Tilesets | `gTileset_DesalinationSite` (392 tiles of 496), `gTileset_DesalinationRebuilt` (319), `gTileset_DesalinationMembranes` (166) |
| Map preview | The old plant until it blows up, none for the crater or the building work, then a new picture from stage 7 (`MPS_DESALINATION_REBUILT`) |
| Flag | `FLAG_DESALINATION_RECEIVED_BIG_PEARL`, 0x2AF. No new variable |
| Temporary flags | `FLAG_TEMP_DESALINATION_HIDE_BUILDERS`, `FLAG_TEMP_DESALINATION_HIDE_VISITORS` |

- The plant's bottom rows are the same blocks in every layout, so Route 315 joins all four without a seam.
- At the building work the player can walk round the ends of the barrier, but the door is shut and nobody can get behind the front wall.
- Nobody's lines, and nothing on the maps, changes before stage 6.
- **Two views, each played once.** The crane and the new roof stand too far back to be seen from the forecourt. So the first time the player comes up the drive, the camera goes up to the crane at stage 6, and along the new roof to the tanks and membranes at stage 7 (`50`). Each takes about eight seconds and has no words. Somebody who misses stage 6 only sees the second.
- **They can't clash with W7.** They only start on the plant's own drive, the stage only moves as the player enters a town, and W7 happens at the Industrial Park and on the ship. `VAR_DESALINATION_STORY` remembers them, as `DESALINATION_SEEN_SITE` and `DESALINATION_SEEN_OPEN`. To see one again, set the stage to 0 in the debug menu and then back.
- Screens from the emulator are in `49`.

**Played in the emulator,** with the stage set in the debug menu: before the explosion, and stages 0, 1, 5, 6 and 7; walking in from Route 315 and out again; everybody at the building work, on the forecourt and in the hall; both signs, the barrier, the consoles and the tube; the Big Pearl; a party healed from 1 HP; saving on the forecourt, continuing, and going in; Inka City's lines in the street, the two houses and the Pokémon Centre; the old front door; and the old ending again, from the boiler hall's battle to the crater.

**Not tested:** getting to stages 6 and 7 by playing, as Courtney's and Matt's battles aren't built yet. Nor a full Bag for the pearl, or the building work at night.

### Lines in the game that would have to change

Nothing in the game says outright that the plant can never be rebuilt. These would be wrong once it is, or are about Kantu Falls opening:

| Where | Line now | When it goes wrong |
|---|---|---|
| The sign at the plant | The paint has blistered, but the sign's still standing. | Stage 6. **Changed** |
| `DesalinationPlant/scripts.pory`, line 1 | A comment: "a crater for good" | When this is built. **Changed** |
| Faber Town, the worker at stage 7 | We're the first town on the new pipe! Who'd have thought it? | It's about Kantu Falls, which never opens. **Changed** |
| Senoko City, the boy who counts turbines at stage 7 | We've got forty-one turbines, and one's just for the pumps at Kantu. | The same. **Changed** |

Inka City's three stage 7 lines, about the ships leaving, the taps and the well, still fit. So do the other towns'.

## Assumed

- The player can go to Inka City before Badge 5, so something has to shut the road.
- Nobody dies. Every worker gets out.
- The player can come back to the ruin for as long as it's there.
- Haru has an Xatu only here.
- Inka City goes dark at the bang, with everywhere else, and the Gym shuts then. Anybody who puts the story off can't get Frea's Badge until it's done.
- Torrent's boilers are what is using Inka's power, so it comes back even though the plant is gone.
- There is no real timer. "Hurry" is only in what people say.

## Questions for the owner

Both of the first ones were answered on 17 December. Nothing about the rebuilt plant is waiting for an answer. The owner agreed to the two camera views ("that's fine").

## Build status (2026-12-17)

All eight phases are on `dev`.

**What the Power Plant half sets**
- `VAR_POWER_PLANT_STORY` at 2 or more from the bang: Inka City goes dark.
- `FLAG_POWER_PLANT_SAVED` once Shelly is beaten: the way east of Inka City opens.
- `settrainstation` for Inka City, in the same scene.

**How it keeps count.** `VAR_DESALINATION_STORY` goes through the `DESALINATION_*` steps in `include/constants/desalination_plant.h`. `VAR_DESALINATION_VALVES` holds the six valves. `FLAG_DESALINATION_PLANT_DESTROYED` is set in the boiler hall, before the warp outside. Flags 0x2A1 to 0x2AA are this story's.

**Where things are.** The blackout, the valves, the boiler hall's light, Boiler 2's fire, the steam and the rubble are in `src/desalination_plant.c`. Courtney's sprites come from `courtney.py --install`. Don't rerun the install scripts after editing a map in Porymap.

**Played in the emulator:** the barrier; Inka City dark, the cold store and the lights coming back; the gate and its camera; the two grunts at the door, and the three in the filter hall; every wheel, the salt trap and the shutter; the items; Haru's arrival; the battle, won and lost, and coming back after losing; the explosion and the crater; the Mystic Water; a wild Pokémon on Route 315; the region map and the map preview. The tests lowered Pokémon's HP, so **the difficulty is untested**.

All the grunts and Route 315's Trainers on land have been fought too.

**Not played:** the two swimmers on Route 315, and surfing past the pipes.
