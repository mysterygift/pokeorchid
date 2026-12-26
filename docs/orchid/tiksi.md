# Tiksi: routes, dungeons and the Sinnoh look

Tiksi is the post-game region to the west of Tosa. The owner wants much more depth in its routes and dungeons, and a heavy Sinnoh influence. This is
the audit of what's there and the plan for the rest.

Status: **all ten phases are built, tested in the emulator and on `dev`** (16 and 17 December 2026). From phase 5 on, the owner asked for each phase to be built without waiting for picks: every guess is listed under that phase as an assumption, to change later. The owner hasn't played it yet. Tycoon Choi's part two has a plan of its own, `tycoon_choi_part_two.md`. The owner's choices are under "Choices for the owner", and smaller
questions are at the end.

The mockups are in `dev_scripts/tiksi/mockups/`, drawn from tiles already in the game:

| File | What it shows |
|---|---|
| `region_today.png` | Every map as it is now, with the broken joins marked |
| `region_plan.png` | Where the new pieces would go |
| `mt_drake_top.png`, `tiksi_temple.png` | The top of Mt. Drake as built in phase 9, and both passes of the Tiksi Temple |
| `tanoby_chambers.png`, `drake_vents.png` | The chambers under Tanoby and the vents under Mt. Drake, both passes of each. Built in phase 10 |
| `lakes.png`, `tunnels.png` | The three lakes and the old tunnels, as built in phase 10 |
| `route_402_looks.png` | Route 402 in three looks. **A was picked** |
| `route402.png`, `south_face.png` | The two maps phase 2 built, drawn from the installed tilesets |
| `route407_plan.png` | Route 407, labelled, with a graph of the road's height. **Picked as drawn** and built |
| `route401_plan.png` | Route 401, the same way. **Picked** and built |
| `ube_city.png`, `silph_co.png` | Ube City filled in, and the two floors of the Silph Co. office. **Picked** and built |
| `gavani_crystals.png`, `gavani_touch.png` | Gavani Path's crystals in three styles and two rock colours, and what one touch does. **B (clusters) and today's rock were picked**, and built |
| `gavani_room1.png` to `gavani_room3.png` | The three rooms before Regieleki's, with the shortest way through marked. Built |
| `north_rugged.png` | Route 402 as picked, beside an example of the harsher ground in the north |
| `mt_drake_looks.png` | The same cave inside Mt. Drake in three looks. **1 was picked** |

## The short version

- **Tiksi is a sketch.** Four towns and five Regi rooms are properly drawn. The ten routes and all of Mt. Drake are placeholders made by a script.
- **It's dry and brutal.** Only Route 409 and Frigo Cave are frozen, and they're meant to feel wrong.
- **You can walk round all of it now.** Until phase 1, Ube City and Tanoby Delta were cut off, and Route 403 was a one-way trap.
- **Sinnoh fits better than it looks.** Mt. Drake is Mt. Coronet, the Guardians are Hisui's wardens, Tanoby Delta is the Solaceon Ruins and Furong is Canalave. Ten Diamond and
  Pearl songs are already in the game, and only the airport has one as its music.
- **Mostly no new art.** The snow, desert, carved stones and five cave colours exist. The looks in the mockups are colour changes.
- **Build it in ten phases.** The first only repairs the joins, and makes the whole region walkable.

## Choices for the owner

Picked on 16 December 2026:

- **All the new dungeons:** deeper ones for the five Regis, the Tiksi Temple on Mt. Drake, Tanoby's chambers, Rimba Wood, the three lakes and the old tunnels.
- **Mt. Drake's caves use the purple look,** number 1, Mt. Coronet.
- **Outdoors uses look A.** Tiksi is "a dry and brutal region. The cold path and cave is an outlier."
- **The land is rugged and harsh:** "lots of inclines and declines, lots of jagged edges and cliff paths, and lots of sand". Route 402 keeps the mockup that was picked, and **the further north, the harsher**. See "Rugged ground".
- **Routes wind,** "and shift in altitude and direction much more (but still keep the general sense of direction)", inside the size they are now. Water is crossed on Kantu Falls' plank bridges.
- **The shrines are ancient, with nothing man-made in them.** See "The shrines".
- **The way there is an old Team Torrent smuggling ship from Wavebreak Town.** After the League, Captain Stern calls and asks the player to meet there.
- **Everyone in Tiksi calls the player "Outsider".** It isn't rude, it's just the culture. See "How people talk".
- **The long routes stay long.** None is shortened.
- **It should be harder than what came before,** because it's post-game. See "Difficulty".

Nothing big is left to choose. The smaller questions are at the end.

## Already decided

By the owner, in `TODO.md`, the region map tagger or on 16 December 2026:

- The player arrives at Furong Village on one of Team Torrent's old smuggling ships. Stern calls after the League, and it leaves from Wavebreak Town.
- Tiksi is a rural, harsh land with rugged people. Ube City is its only city, with the Silph Co. sales office.
- The five Regis are in Regolis Shrine (Regirock), Frigo Cave (Regice), Ferrum Shrine (Registeel), Gavani Path (Regieleki) and at the peak of Mt. Drake (Regidrago).
- A Guardian stands at each door, and won't let the player in until beaten.
- With the five caught, the player beats Matt and Team Torrent on top of Mt. Drake. Haru and the authorities arrest Matt.
- Tanoby Delta has puzzles, Unown and the Unown report, then Dialga, Palkia, Giratina and Arceus after the B-sides and the Battle Frontier.
- **Tiksi isn't the end of the story.** After Matt, Tycoon Choi's part two opens in Tiksi and leads to Newmoon and Fullmoon Islands. The last battle of all is Tycoon Pak's, back in Tosa on Pokétopia,
  after Holon and after Choi.
- Pak, the Battle Park, Villa de Pula and Battle Resort are all in Tosa, so none of them is in this plan. The ribbon syndicate and contests go to Battle Resort, so Tiksi gets neither.
- The Battle Park opens after Tiksi.
- Regigigas sleeps under the Tiksi Temple, and is met in its hall after Matt, with all five giants in the party (the owner's go-ahead, 26 December 2026; this used to say Snowpoint Temple, in Sinnoh).
- The designs of the four towns and the five Regi rooms were approved earlier. This plan keeps them and builds round them.
- The new dungeons, Mt. Drake's purple caves, the dry look and "Outsider" (see "Choices for the owner").

**Everything else below is a suggestion:** every new name, the puzzles, the order, the numbers, and where Matt stands. `TODO.md` has Matt at "the top of the Tiksi Temple" in one place and "on top of Mount Drake"
in another. Putting the temple on the summit makes both true.

## Audit

Checked by rendering all the maps, and by walking every cell from Furong Village in a script, on foot and with Surf (collision, height, ledges, water, joins and doors).

### What stopped the player

As found before phase 1. It fixed 1 to 7.

| | Problem | Why |
|---|---|---|
| 1 | Nobody can reach Tiksi | Nothing in Tosa leads to Furong Village. Only the debug menu does |
| 2 | **Ube City is cut off** | No map connections. The paths of Route 405 (south end) and Route 407 (west side) both stop at its edge |
| 3 | **Tanoby Delta is cut off** | No connections and no warps. Route 410's path stops at its south edge |
| 4 | **Route 403 is a trap** | The ledge on the West Face is one-way. Route 403 is connected to Route 404, but trees fill both sides of the join. Only Regolis Shrine is open from there, so only Fly or Teleport gets out |
| 5 | Tanglyn Town's two houses don't open | Their warps are at (25, 15) and (9, 21), one tile above the doors at (25, 16) and (9, 22) |
| 6 | Furong has a door straight into Gavani Path, and Tanglyn one into Frigo Cave | Left over from before the routes existed. They skip Routes 401, 408 and 409. Both Guardians also stand there |
| 7 | Gavani Path's room is joined directly to Route 401 as a map edge | It's a cave room, so it would look better through a door |
| 8 | Five gatehouse rooms for Tiksi exist, but nothing leads into them | Furong and 401, Base Camp and 404, Base Camp and the North Face, Tanglyn and 406, Tanglyn and 408 |

The first look was right about Ube City and Tanoby Delta. Routes 405 and 407 can each be reached from their other end, so only Ube's side of them is broken.

### What's missing everywhere

- No trainers, item balls or hidden items. Each route and cave has one or two people who say one line.
- The Regis are all Lv. 40, in caves where wild Pokémon are Lv. 57 to 65.
- The five Guardians already have names and teams in `trainers.party` (Lv. 52 to 55), but their scripts only talk.
- Matt has no battle yet, and no trainer slot.
- The weather is sunny on every route, the frozen one included.
- Wild Pokémon are done for every map, and well matched to each place. Of 165 species, 18 are from Sinnoh or Hisui.

### Map by map

As found before phase 1.

| Map | Size | Tileset after General | State |
|---|---|---|---|
| Furong Village | 26 x 20 | Dewford | Painted. Centre, two houses, a pier with a boat |
| Ube City | 32 x 28 | UbeCity | Painted, but wide and empty. Centre, Mart, two houses. The Silph Co. office had no door until phase 3 |
| Drake Base Camp | 30 x 24 | Lavaridge | Painted. Centre, Mart, two houses |
| Tanglyn Town | 33 x 28 | Lilycove | Painted, with the owner's own edits. Centre, two houses (shut), the Mural Hall ("closed for restoration") |
| Tanoby Delta | 44 x 36 | TanobyDelta | Painted. Five sealed chambers, four on islets and a big one in the middle, with Unown pillars |
| Regolis, Ferrum, Gavani, Frigo | about 17 x 15 | Cave | Painted. One room each, with its Regi |
| Mt. Drake Summit | 17 x 16 | MeteorFalls | Painted. Regidrago's room |
| Route 401 | 180 x 36 | TosaPort | Placeholder. Over half of it is solid forest |
| Route 402 | 30 x 60 | TosaPort | Placeholder |
| Route 403 | 30 x 90 | TosaPort | Placeholder. Should be a desert, but is green grass |
| Route 404 | 144 x 48 | TosaPort | Placeholder |
| Route 405 | 30 x 150 | TosaPort | Placeholder |
| Route 406 | 210 x 30 | TosaPort | Placeholder. The longest of them |
| Route 407 | 60 x 120 | TosaPort | Placeholder |
| Route 408 | 130 x 52 | TosaPort | Placeholder, with a coast |
| Route 409 | 90 x 30 | TosaPort | Placeholder. Should be frozen, but is green grass |
| Route 410 | 30 x 30 | TosaPort | Placeholder. A two-wide path through forest |
| Frigo Cave Exterior | 30 x 30 | TosaPort | Placeholder, green. In `gMapGroup_Tiksi` like the rest |
| Mt. Drake South, North and West Faces, Peak | 30 x 30 or 36 | TosaPort | Placeholder. Flat sand with square rocks |
| Mt. Drake 1F, 2F, 3F | 44 x 34 to 36 x 30 | Cave | Placeholder. One open room each, five different tiles in all |

None of the placeholder routes and faces uses a single tile of its own from `gTileset_TosaPort`. They are pure General, so changing their second tileset costs nothing.

## How Sinnoh fits

Tiksi doesn't need to copy Sinnoh. It can be the same kind of land, told about by the same old stories, and it's even closer to **Hisui**, the Sinnoh of long ago: harsh, barely settled,
with a warden guarding each great Pokémon. That's what the Guardians already are. The land is drier and the people are Tiksi's own.

| Tiksi | Sinnoh or Hisui | What to borrow |
|---|---|---|
| Mt. Drake | Mt. Coronet | It splits the region in two. Everyone goes through it, more than once, and higher each time |
| Tiksi Temple, on the summit | Spear Pillar | Broken columns above the clouds, and the villain's last stand |
| The Guardians | Hisui's wardens | One per Regi, each with a duty handed down. One lends the player a climbing Pokémon |
| Furong Village | Canalave City | A harbour with a boat nobody talks about, and a child who can't sleep |
| Ube City | Hearthome and Jubilife | The one place with shops, news and an office block |
| Tanglyn Town | Celestic Town | Old paintings, and an old woman who knows what they mean |
| Drake Base Camp | The camps of Hisui | Tents, stew, climbers and a supply tent |
| Rimba Wood | Eterna Forest | Walked with a partner who heals you, but in dry thorn trees |
| Gavani Path | Sunyshore's side of Sinnoh | Thunder and charged rock |
| Ferrum Shrine | Iron Island | Raw ore, lodestone and Steel types |
| Route 403, Regolis Shrine | Route 228 | Sandstorm and buried things |
| Route 409, Frigo Cave | Routes 216 and 217, Snowpoint Temple | Blizzard, deep snow, a lodge to warm up in, sliding ice |
| Route 406 | Route 210 | A high road you can't see along, to the old town. Dust here, not fog |
| Tanoby Delta | Solaceon Ruins | Unown in small dark rooms |
| Three lakes | Verity, Valor, Acuity | Mesprit, Azelf, Uxie |
| The old tunnels | The Underground | Digging, and shortcuts between towns |

### The look: dry and brutal

Picked: look A in `route_402_looks.png`. Sinnoh is in the carved stones, the people, the Pokémon and the music, not in the weather.

| Where | Look | Weather |
|---|---|---|
| Nearly everywhere: the towns, 401, 402, 404 to 408, 410, Mt. Drake's faces | Straw-gold grass and rust-red rock in the south, sand and thorn scrub in the north. Few trees, little water | **Hard sun on 402 and the South Face** (the owner, 16 December 2026), and on the other faces when they're built. Dust storms on 406, plain sun elsewhere |
| Route 403, Regolis Shrine | Full desert | Sandstorm |
| **Route 409, Frigo Cave** | **Frozen. The only snow in Tiksi** | Blizzard |

**The cold has to feel wrong.** So there's no snow line on Mt. Drake and no frost on the way. Route 408 is bare, sunburnt coast to its last step, then the ground goes white. People on 408 won't go further, and
can't explain it. Regice can.

**Making it brutal** (suggestions):
- **Rest is scarce.** Nothing on a route heals you, apart from the lodge on 409. Towns are far apart and matter more for it.
- **The weather fights too.** Sandstorms and hard sun carry into battles, so a team needs planning.
- **Water is worth finding.** The few pools and the three lakes are landmarks, with people, Pokémon and items round them.
- **Trainers are few and good.** No easy ones, even on the first route. See "Difficulty".
- **Nothing is decorated.** Stone, rope, hide and bare wood. No bunting, flower beds or tidy hedges.

**Rugged ground** (the owner, 16 December 2026). Every route has slopes, broken edges and sand, and it builds up from south to north:

| | Where | How harsh |
|---|---|---|
| South | Furong, 401, 410, 407, Ube | Sandy shores and low broken cliffs. Straw-gold grass and some trees |
| Middle | 402, 405, Mt. Drake's South Face | Route 402 as picked: terraces, falls and gold grass that gives way to bare rock at its north end |
| North | 403, 404, 406, 408, Mt. Drake's other faces | The harshest, as in `north_rugged.png`: sand for ground, spurs, gullies and cliff paths |
| The outlier | 409, Frigo Cave | Frozen |

What "harsh" is made of, with more of each further north:

- **Up and down, often.** A route climbs, drops and climbs again, so nearly every screen has a change of height. The way forward is sometimes down.
- **Jagged edges.** No long straight cliffs. Every edge has teeth and notches, with gullies, spurs and blind canyons between them.
- **Cliff paths.** Narrow ways along a rock face, two or three steps wide, with the drop in view.
- **Sand.** In the south it's beaches, paths and drifts across the grass. In the north it's the ground itself, with only thorn scrub growing, so there's no drawn path and the rocks show the way.
- **Less to live on.** Trees and water thin out going north. The last river is on 402.
- Routes 401, 404, 406 and 407 can't grow, so their height has to be folded into the size they are now.

**How it's built:** walking from one map to the next never reloads the main tileset, so one dry palette covers the whole region and no new gatehouses are needed. Snow lives in Route 409's second tileset, as on
Kantu Peak, so it can start right at the edge of the map.

### How people talk

**Everyone in Tiksi calls the player "Outsider",** never by name. It isn't rude, it's just the culture (the owner, 16 December 2026).
How to write it (suggestions):

- **So it never works as an insult.** If someone is wary or cross, what they say shows it, not the word.
- **It never wears off.** The player is "Outsider" to a friend, and after saving the place.
- **Capital O,** as it stands in for a name: "Mind the sun, Outsider."
- **Not in every line.** Once in a conversation is plenty.
- **Who says it:** townspeople, trainers, Guardians, Bram and the partner in Rimba Wood. Nurses, shop clerks, kopi counters and gate attendants have Tiksi lines of their own, at the end of `data/maps/FurongVillage/scripts.pory`.
- **Who doesn't** (a suggestion): people from Tosa, such as Stern, Matt, Haru and Torrent's grunts, who use the player's name as before. It shows at once who belongs here.
- **Everyone already there says it,** since phase 1.

## The way round

One loop, clockwise, following the levels of the wild Pokémon (as raised in phase 1). Drake Base Camp is in the middle of it.

| Step | Place | Wild Lv. | What happens |
|---|---|---|---|
| 1 | Furong Village, Route 401 | 56-61 | Off the boat. The player hears "Outsider" for the first time |
| 2 | Route 407, Ube City | 57-61 | The base for the first half. Silph Co. knows who has been buying Torrent's Pokémon |
| 3 | Gavani Path | 60-63 | First Regi, at the west end of Route 401 |
| 4 | Route 402, Mt. Drake 1F | 58-63 | Up to the mountain. Torrent has shut the way to the upper floors |
| 5 | West Face, Ferrum Shrine | 62-66 | Second Regi. Its Guardian lends the player a climbing Pokémon |
| 6 | Route 403, Regolis Shrine | 63-67 | Third Regi, in the desert |
| 7 | Route 404, Drake Base Camp | 62-66 | A rest. The second base |
| 8 | Route 406, Tanglyn Town | 62-66 | The murals explain the five, and what Matt wants with them |
| 9 | Routes 408 and 409, Frigo Cave | 64-69 | The dry coast, then suddenly ice. Fourth Regi |
| 10 | Mt. Drake 2F to the Peak | 65-70 | Torrent's camp breaks. The climb |
| 11 | Summit, Tiksi Temple | 67-71 | Regidrago, then Matt |

- **The Regis can be done in any order the player can reach,** except Regidrago, who is always last. The four others open the way up.
- **Off the loop:** Route 405 and Rimba Wood, Route 410 and Tanoby Delta, and the lakes. None of them is needed for the story.
- **Fly points** are the four towns, which already work.

## The places

Trainer numbers are new battles, not counting Guardians. Items are balls plus hidden ones. Both are first drafts.

### Towns

- **Furong Village.** Keeps its map. Adds people who change through the story: wary of the boat, then friendly, then, after Matt, tired. Nobody should say why yet, because that's Choi's quest.
  The player has to come back here, so see "Reasons to come back". The land south of the village is Choi's cove (`tycoon_choi_part_two.md`). The door to Gavani Path is gone (phase 1).
- **Ube City.** Joined to 405 and 407, and given more to fill it: the Silph Co. office (two floors, two trainers, a salesperson with rare stock), a flat or two, and awnings against the sun. The office is where the player
  learns that boats, not planes, brought the Pokémon in. Song: Hearthome City.
- **Drake Base Camp.** Keeps its map. Tents, a supply stall selling Sinnoh's climbing food, and a board listing which Guardians you've beaten.
- **Tanglyn Town.** Its houses open now (phase 1). The Mural Hall opens when the player has two Regis: one room, five murals, and a sixth painted over. That last one hints at the lakes. The door to Frigo Cave is gone (phase 1).

### Routes

| Route | Look | What you do there | Trainers | Items |
|---|---|---|---|---|
| 401 | Dry gold coast, low broken cliffs | The gentlest route. A fork: east is Ube, west is Gavani. Smuggled crates on the beach | 6 | 5 + 2 |
| 407 | Dry gold, a low river between broken banks | Down to the river and up again. Cut and Surf open a short way and a long way to Ube | 5 | 4 + 2 |
| 410 | Thorn trees, deep shade | The locals' path: no sign, a gap in the trees on 401. No one will admit it's there | 1 | 2 + 2 |
| 402 | Gold, then bare red rock | Hard sun. Three terraces and two falls, as in the mockup. Standing stones at the top. Surf and Waterfall reach a tarn | 5 | 5 + 2 |
| 403 | Desert | Sandstorm, deep sand and half-buried walls. The way on to 404 is open at last | 5 | 4 + 4 |
| 404 | High plateau, cracked earth, spurs and gullies | Climbing walls give a way down to 403's far side | 4 | 3 + 1 |
| 405 | Dry ranch land | Cattle, wells, broken fences, honey trees and the edge of Rimba Wood | 4 | 4 + 2 |
| 406 | High, broken ridge, sand blown across it | Cliff paths on both sides. A dust storm hides trainers and a lower path. It settles for good after the murals | 6 | 5 + 2 |
| 408 | Sunburnt shore under jagged cliffs | Up over each headland and down to the next beach. The bay, cliffs and driftwood. The last house, where people warn the player about the cold | 5 | 4 + 2 |
| 409 | **Frozen** | Blizzard. Knee-deep snow slows you and hides the path. The **Snowbound Lodge** halfway heals for free | 4 | 3 + 3 |

Every route also gets bends, height, a way off the path that pays, and a one-way ledge home. Songs from the ten already in the game: Route 202 for 401, Route 205 for 405, Route 209 for 402, Route 216 for
409, Route 228 for 403.

**Length:** the routes keep their full size (the owner, 16 December 2026). The distance is part of what makes Tiksi brutal, but it has to be a journey and not one straight path, so (suggestions):

- **A landmark every 30 to 40 steps:** standing stones, a well, a wreck, a camp. The player should always be able to see or remember the next one.
- **Each long route in three or four stretches** that play differently. Route 406: the climb out of 404, the open ridge in the dust, the lower path under the cliff, then the ruined wall before Tanglyn.
- **A way to skip it the second time:** one-way ledges, climbing walls and, at the very end, the old tunnels. Fly points stay at the towns.
- **The numbers of trainers and items above stay as they are.** Long empty stretches are fine here, as long as there's something to look at.

**They can't grow.** The engine holds a map of up to 10,240 squares, counting a border of 15 across and 14 down. Routes 401, 404, 406 and 407 are almost there: 406 could gain one row and the others two. So the
height, bends and side paths have to fit inside the size they are now.

### Dungeons

Each Regi's own room stays as the last one. The rooms before it are new.

| Dungeon | New rooms | The puzzle | Already in the game |
|---|---|---|---|
| **Gavani Path** (thunder) | 3 | Red and blue crystals. Touching one opens every wall of its colour and shuts the other, so the way has to be planned | The crystals are already in the cave tileset. Same idea as Mauville Gym |
| **Ferrum Shrine** (Iron Island) | 3 | Lodestone: iron boulders slide towards the nearest seam of it, so each push has to be planned to bridge a chasm. Bram, the Guardian, fights beside you | Strength boulders, partner battles |
| **Regolis Shrine** (Route 228) | 3 | A dark cavern under the desert, with sand pouring through the roof. Stop a sandfall with a boulder and the sand settles elsewhere, which opens one way and buries another | Strength boulders, the cave and desert tiles |
| **Frigo Cave** (Snowpoint Temple) | 3 | Sliding ice, then thin ice that holds you once, then both | `dev_scripts/voyages/ice_puzzle.py` checks that a puzzle can be solved |
| **Mt. Drake** (Mt. Coronet) | 3 floors redone, 2 new | See below | |
| **Tiksi Temple** (Spear Pillar) | 2 | A broken stair above the clouds, then the hall | Holon's columns and carved stones |
| **Tanoby Delta** (Solaceon Ruins) | 6 | Five chambers, each spelling a word in Unown to be answered at the door. The sixth is the Chamber of Origin, under the middle one, shut until the gold symbols | Unown, the pillars and the chamber fronts |

**The shrines.** They're ancient, and nothing in them may look man-made (the owner, 16 December 2026). That covers Gavani Path, Ferrum, Regolis, Frigo Cave and the summit: raw rock, crystal, ore, sand, ice and
water only. No lifts, mine tracks, switches, lamps, crates, signs, stairs of cut stone or metal, and no camps. So the old mine in Ferrum and the braziers in Regolis have been replaced above, and the puzzles use
what's in the ground. The five Regi rooms already fit. Anyone met inside has brought nothing with them.

New trainers, about 42: Gavani 4, Ferrum 4, Regolis 3, Frigo 4, Mt. Drake and the Temple 13 (Matt included), the vents 3, Rimba Wood 5, the tunnels 4, Silph Co. 2. The routes have the other 45.
Items in dungeons: about 25 balls and 8 hidden.

**Mt. Drake** is climbed in three goes, and each time the player sees the next part before reaching it:

1. **1F,** on the way from 402. Mist, a lake, and Torrent grunts across the water. The ladder up is guarded. It leads out to the West Face.
2. **2F to 4F,** once four Regis are caught. Climbing walls, falls and Strength boulders, with the North Face in the middle as a way out to Base Camp. Eight grunts and one of Matt's lieutenants.
3. **The Peak, the Summit and the Temple.** Regidrago's Guardian, then Regidrago, then the stair. Matt is in the hall, with the Merlion Pokémon if that story is still wanted.

**B1F, the vents,** is for afterwards: one red floor deep below, from the second cave look. This is a suggestion, as the owner picked purple for the mountain. It explains the Torkoal, keeps the notes' "volcanic dragon mountain", and Heatran could live there.

**Partners** (Bram, and the one in Rimba Wood) can fight beside the player today. Having them walk behind the player too is a setting in the engine, `FNPC_ENABLE_NPC_FOLLOWERS`, which is off. Its data sits
near the front of `SaveBlock3`, so turning it on would break existing saves. Instead, they wait at set places and join in from there.

**Climbing.** Rock Climb's code is in the engine but switched off. An HM would need a new item, and the item list is full. So: Bram lends the player a climbing Pokémon for good, as Hisui's wardens do. It needs one
flag, a small change to one script, and three small tiles for the handholds. After that, every wall the player passed in Tiksi opens, so it also pays to go back.

### New places

The owner picked all three. The names and details are drafts.

- **Rimba Wood** (from *rimba*, jungle). Between Route 405 and the sea. Dry thorn trees grown so thick that it's dark inside, with five trainers who fight in pairs, and a partner who heals you, like Cheryl in Eterna Forest. A moss rock by its one spring could evolve
  Leafeon, with Glaceon's ice rock on Route 409. No haunted house, because Tosa already has one. Song: Eterna City (Night).
- **The three lakes.** Each is a small, quiet map, the greenest spot for miles, with a cave on an island, reached by Surf. No trainers. They wake after Matt is beaten:
  **Lake Rasa** (to feel: Mesprit) west of Ube, **Lake Ingat** (to remember: Uxie) below Route 406, **Lake Tekad** (resolve: Azelf) on 408's point. None of the three is anywhere else in the game.
  Song: Lake Caverns.
- **The old tunnels.** One long map under the region, with a ladder in each town and digging spots for stones and fossils. It's the biggest single job here and the region works without it, so it comes last. Song: The Underground.

### Wild Pokémon

The tables are good, so this is mostly a nudge. Route 408 is the exception: it was filled as a cold route, and now it's dry. Add Sinnoh and Hisui lines where they fit, through `dev_scripts/orchid_encounters/encounters.py`, never by hand:

| Where | Add |
|---|---|
| 401, 407 | Shinx line, Gastrodon, Hisuian Growlithe |
| 402, Mt. Drake | Bronzor, Gible and Chingling lines, Hisuian Sneasel |
| 403 | More Hippowdon, Drapion, Rhyperior |
| 405, Rimba Wood | Combee and Vespiquen, Carnivine, Burmy, Hisuian Zorua |
| 406 | Drifblim, Hisuian Braviary |
| 408 | **Take the cold ones out:** Abomasnow, Cetitan, Delibird, Froslass, Frosmoth, Piloswine, Vanillish, Sneasel and Weavile. Add Gastrodon, Floatzel and Drapion |
| 409, Frigo Cave | Delibird from 408, more Froslass, Hisuian Avalugg |
| Ferrum Shrine | Bastiodon and Rampardos lines, Lucario |

### Difficulty

Tiksi is post-game, so it should be a clear step up from the League (the owner, 16 December 2026). **Before phase 1 it would have been a step down:** Haru, the Champion, has Lv. 56 to 59 with a full set of chosen moves, while the
five Guardians were Lv. 52 to 55 and most of their Pokémon had no moves chosen. Route 401's wild Pokémon started at 50.

For comparison, from `trainers.party` on `dev`:

| | Highest Lv. |
|---|---|
| The Elite Four, then Champion Haru | 53 to 56, then 59 |
| Sevii Arc trainers | 59 to 68 |
| Holon's researchers, then Faba | 63 to 68, then 72 |
| Cynthia, in Holon | 74 |
| Steven | 78 |

**Levels** (suggestions, to be tuned by playing):

The Guardians, the Regis and the wild Pokémon are in the game since phase 1.

| | Before | Phase 1, or suggested |
|---|---|---|
| Trainers | none | 60 on Route 401, rising to 69 at the Peak |
| Guardians, best Pokémon | 55 | Gavani 63, Ferrum 65, Regolis 66, Frigo 68, Mt. Drake 70 |
| Regis | 40 | 65, and 70 for Regidrago |
| Matt | none | 70 to 72. Level with Faba, so there's still room above for Choi and Pak |

| Wild Pokémon | Before | Phase 1 |
|---|---|---|
| 401, 407, 410 | 50-56 | 56-61 |
| 402, 405, Mt. Drake 1F | 52-60 | 58-63 |
| Gavani Path | 57-61 | 60-63 |
| 404, Base Camp, 406 | 55-60 | 62-66 |
| West Face, Ferrum Shrine | 60-64 | 62-66 |
| 403, Regolis Shrine | 59-65 | 63-67 |
| 408, 409, Frigo Cave | 58-65 | 64-69 |
| Mt. Drake 2F to the Summit | 58-65 | 65-71 |

**Levels alone only mean more training,** so the battles themselves get harder too:

- **Everyone** has chosen moves and at least three Pokémon.
- **From Mt. Drake on,** trainers carry held items and build teams round the weather: sand on 403, sun on 402, snow on 409.
- **Guardians and Matt** have six Pokémon, an item each, perfect IVs, and the League's smarter AI (`Smart Switching` and `Ace Pokemon`).
- **Pairs.** Some trainers fight two at a time, above all in Rimba Wood and on the mountain.
- **Dungeons don't heal you** before their Regi, except where a partner does.
- **Fair, though:** there's always a way back out, and a heal before Matt.

## Where the story fits

- **Torrent** shows up four times before the end: crates on 401, the buyer's list at Silph Co., grunts across the lake on 1F, and footprints in the snow on 409.
- **Matt falls on the summit,** and that scene has a list of its own, below.
- **Choi's quest starts after that,** in Furong Village, and goes on to a cove and a sea cave south of it. It's in `tycoon_choi_part_two.md`.
- **The lakes, the vents and Tanoby** are what's left to explore while that goes on.

### What the Mt. Drake ending has to do

Phase 9, at the top of the Tiksi Temple. Once Matt is beaten and arrested, the scene has to:

1. **Set `FLAG_TEAM_TORRENT_FINISHED`.** Nothing sets it today. The Juran casino already reads it, for the grunts and for Shelly's next scene.
2. **Open the way for Tycoon Choi's part two,** in Tiksi. That quest can wait for the same flag.
3. **Open the Battle Park.** Haru sets it up afterwards, as `TODO.md` has it, so Haru says so here.
   - Its entrance from Pokétopia Gate is open from the start today. **Shut it in this phase, not before:** until this scene exists, nothing could open it again and the park couldn't be tested.
   - Somebody at the door says it isn't open yet, and the debug menu gets a way to open it.
4. **Set `FLAG_SYS_TIKSI_STORY_CLEAR`,** which gives the trainer card its star.

It shouldn't feel like the end of the game, because Choi and then Pak are still to come. Matt's song stops, Haru has a job to do, and there's a boat home.

### Reasons to come back

With Matt gone the loop is done, but the story isn't. Each place keeps something for afterwards (suggestions):

| Place | Why come back |
|---|---|
| **Furong Village** | Choi's part two starts here, and it's where the boat lands. Once Matt is beaten the boat runs both ways in daylight, the two houses have new things to say, and one new face a day sells what came in on the tide |
| **Ube City** | Silph Co. has an honest office at last, with rarer stock |
| **Drake Base Camp** | The Guardians meet here and take rematches, at higher levels |
| **Tanglyn Town** | The sixth mural is cleaned. It shows the three lakes |
| **Mt. Drake** | The vents open, deep under 1F |
| **Every route** | Walls the player couldn't climb the first time |
| **Tanoby Delta** | Something new after Holon, after the Sevii Arc, and after each set of symbols at the Battle Park |

No contests and no ribbons here, as those belong to Battle Resort.

## What it costs

Counted on `dev` on 16 December 2026. Other sessions are using flags and trainers too, so count again before each phase.

| Resource | Free now | This plan |
|---|---|---|
| Map numbers in `gMapGroup_Tiksi` | 85 (42 used of 127) | 34, which leaves 51 |
| Trainer slots marked `// FREE` | 280 | about 87. The Guardians have theirs already |
| Flags for item balls | 167 unused names, and 269 `FLAG_UNUSED` | about 65 |
| Flags for hidden items | 295 | about 30 |
| Flags for the story | from the 269 above | about 25 |
| Place names on the region map | about 34 unused in Tiksi's block | 6: the wood, three lakes, the temple, the tunnels |
| Item ids | **0** | 0. That's why climbing is a loan and not an HM |

**Tilesets** for look A:

| Tileset | What it is | New tiles |
|---|---|---|
| A dry palette set for General | Straw grass and rust-red rock, made the way `gTileset_General_Holon` was. One set for the whole region | none |
| A Tiksi set for the routes | Holon's carved stones, climbing handholds, dead trees | about 3 drawn for the handholds, the rest copied, with the north's cliff edges on sand among them. Dead trees only if there's art for them |
| A frozen set for Route 409 and Frigo Cave's outside | Kantu Peak's snow (112 tiles) | none |
| A Mt. Drake cave set | `gTileset_Cave` with a violet palette in its spare slot, plus Holon's columns | 1 redrawn (a column's foot without water) |
| `gTileset_Desert` | Route 403. Its temple isn't used inside Regolis, because it's man-made | none. About 310 tiles free |
| The four towns | Copies of their tilesets with grass to match, because some of their grass has its own colours | none |

**Art that would help, if the owner wants to supply it.** None of it is needed to start: dead or thorny trees, dry scrub and cracked earth, Mt. Coronet's cave walls, Spear Pillar's floor and columns, a snow-roofed house for the lodge, and a
rock-climb wall.

## Phases

Each can be built and tested on its own, with mockups before any new map.

| Phase | What | Maps |
|---|---|---|
| **1. Repairs** | Join Ube, Tanoby and 403, fix Tanglyn's doors, take out the two shortcuts, make the Guardians fight with real teams, raise the Regis and the wild Pokémon, add a way in from Tosa, and have everyone say "Outsider". No art | none new |
| **2. The look** | The dry palettes and the Tiksi set, proved on Route 402 as in its mockup, with a piece of the harsher north beside it | none new |
| **3. The south** | Furong, 401, 407, Ube, the Silph Co. office | 2 |
| **4. Gavani Path** | The crystal puzzle | 3 |
| **5. The mountain's foot** | Mt. Drake 1F, the West Face, Ferrum Shrine, the climbing Pokémon, and the trainers and items for 402 and the South Face | 3 |
| **6. The desert** | 403 and Regolis Shrine | 3 |
| **7. The high road** | 404, Base Camp, 405, 406, Tanglyn and the Mural Hall, Rimba Wood | 1 + 1 |
| **8. The coast and the cold** | 408, 409, the lodge, Frigo Cave | 4 |
| **9. The summit** | Mt. Drake 2F to 4F, the Temple, Matt. Then the ending's list: Torrent's flag, Choi, and the Battle Park's door. Tiksi's own story ends here, not the game's | 3 |
| **10. Afterwards** | 410 and Tanoby's chambers, then the vents, the lakes and the tunnels, each on its own | 6 + 1 + 6 + 1 |

Phases 3 to 8 can change places, as long as 2 comes first and 9 comes last.

### What phase 1 did

Built on 16 December 2026 and tested in the emulator.

- **Getting there.** The first time a Champion is in Telok Town, where the game continues after the credits, Captain Stern phones and asks to meet in Wavebreak Town. Stern waits on the old dock with the ship, explains,
  and sails to Furong's pier. Stern is on that pier too, so there's always a way back. `VAR_TIKSI_STORY` keeps track (0 to 3).
- **Walking round.** Ube City joins 405 and 407, Tanoby Delta joins 410, and 403 opens onto 404. Tanglyn's two houses open. A script walked every map from Furong's pier and reached all 42.
- **No shortcuts.** Furong's door to Gavani Path and Tanglyn's to Frigo Cave are gone. Gavani Path has a cave mouth at the west end of 401.
- **The Guardians** stand in their doorways, ask, fight, and step aside for good. Ines fights two against two. Alric won't fight until the other four Regis have been faced.
- **"Outsider"** is in everything Tiksi's people say, with Tiksi's own words for the nurses, shop clerks, kopi counters and gate attendants. Stern, who is from Tosa, uses the player's name.
- **Tiksi's two Marts** sold Telok Town's first Poké Balls and Potions. They now sell Ultra Balls, Hyper and Max Potions, Full Restores, Full Heals, Revives and Max Repels.
- **Not done:** the five gatehouse rooms still lead nowhere, and nobody has played the Guardians' battles to judge their difficulty.

### What phase 2 did

Built on 16 December 2026 and tested in the emulator.

- **`gTileset_General_Tiksi`:** General's own tiles with dry palettes, as `gTileset_General_Holon` does it. All 20 outdoor maps in Tiksi use it, because the main tileset isn't reloaded at a map edge. Caves and
  interiors don't.
- **`gTileset_Tiksi`:** the second tileset for the routes, Mt. Drake's faces and Frigo Cave's outside. Holon's carved stone on gold grass, rock and sand (0x200 to 0x205), then General's ground, scrub, trees, rock and banks
  again from 0x210, with pale sand where the grass was. Phase 3 added Kantu Falls' bridge (0x208 to 0x20A) and the town squares seen from the routes. 251 tiles used of 512, and no palette is free.
- **The towns and Tanoby Delta** have dry copies of their own second tilesets (`gTileset_Dewford_Tiksi` and so on). Palettes only, so the maps look as they did, but gold.
- **Route 402** is the picked mockup, square for square, with its sign added. It grew from 30 x 60 to 40 x 56. Its river ends in a small pool on Route 401, which phase 3 can replace.
- **Mt. Drake's South Face** is the piece of the harsher north, 40 x 40. The gorge at the top of 402 carries on into it, then: up onto sand, up again by the far stair, west along a high shelf and over a spur, and down
  to the cave into 1F. Its cliffs and 402's are one height map, so they meet exactly.
- **Grass rustling** is gold on gold grass and brown on sand (`src/field_tiksi.c`). Open sand takes footprints.
- **Wild Pokémon:** the river has Surf and fishing tables, with Dragonair on the Super Rod, and the South Face has its own (Lv. 60 to 63).
- **Music:** Route 209 from Diamond and Pearl, on Route 402.
- **Not done:** Route 402's five trainers and its items come with phase 5. The handholds for climbing need a mockup, also in phase 5. The other routes are still placeholders, only gold now. Surf and the two
  waterfalls on 402 are set up as on Kantu Falls, but nobody has swum them yet.

### What phase 3 did

16 and 17 December 2026. Each map is its picked mockup, with signs added.

- **Route 401.** Three shelves above a beach, from Furong to Gavani Path: 304 steps, five climbs and five drops, with a plank bridge over the river from Route 402. Six trainers, Lv. 56 to 59 (Dmitri, Perrin, Ansel,
  Timo, Marit and Aldous), six items and two hidden ones. Team Torrent's crates are on the beach. Ines still guards Gavani Path. Song: Route 202.
- **Ube City.** An awning shop with a tea seller outside, a block of flats, dry shrubs, and a door to the Silph Co. office. The shop and the flats have no insides. Song: Hearthome City.
- **The Silph Co. office.** Two floors (`UbeCity_SilphCo_1F` and `_2F`), two trainers at Lv. 59 to 61 (Florian and Ingrid), and a counter selling special balls and the items Pokémon evolve with when traded. Upstairs the manager says
  the Pokémon came in by boat, and that somebody at Mt. Drake buys them. The delivery log says the same. The manager gives an Up-Grade once.
- **Furong Village.** Two more people: someone mending nets and a lookout. Nobody mentions the bad dreams.

- **Route 407** is the picked mockup, square for square, with a sign added. Six shelves climb from Route 401 to Ube, with a tarn, a stream, two falls and a plank bridge.
- **Two ways up.** The long way is the road: 312 steps, five climbs and a drop, over the bridge. The short way is a stair with two Cut trees at its foot, and saves about 100 steps. The mockup had nothing on that stair, so anyone could
  have walked up it. The trees are a dry copy of the usual one (`OBJ_EVENT_GFX_CUTTABLE_TREE_TIKSI`).
- **Five trainers,** Lv. 59 to 61, with three or four Pokémon and chosen moves: Jory, Elke, Osric, Casimir and Radek.
- **Five items and two hidden ones:** Max Revive, Heat Rock, Dusk Stone, Rare Candy and Expert Belt, with a Big Pearl and a Star Piece by the water.
- **Wild Pokémon:** Luxray and Hisuian Growlithe in the grass, and Gastrodon in the tarn, with Surf and fishing tables.
- **Town edges.** From a route, the edge of Ube City or Furong Village used to be drawn with the wrong tiles, because each map has its own second tileset. `gTileset_Tiksi` now holds the squares that can be seen, under the towns' own
  numbers. `dev_scripts/tiksi/seams.py` checks every join. Phase 7 did the same for Tanglyn Town and Drake Base Camp (`gTileset_TiksiNorth`, `gTileset_DrakeCamp`).

**If Ube's or Furong's edge is redrawn in Porymap,** run `seams.py --plan`, then `tileset.py --install`. Don't paint with the town squares at the end of `gTileset_Tiksi` (0x2C0 onwards).

**For the next maps:** `dev_scripts/tiksi/tileset.py` makes the tilesets, `maps.py` Route 402 and the South Face, and `south.py --install` the south's routes. All of them stop rather than overwrite a file that was edited after they wrote it. Where a town or a map with another second
tileset touches a route, keep the sand pieces (0x210 and up) out of the last 8 columns or 7 rows, or they'll be drawn wrongly across the edge.

### What phase 4 did

17 December 2026. Three rooms (`GavaniPath_Room1` to `_Room3`) stand between Route 401 and Regieleki's room, which hasn't changed.

- **The puzzle.** Red and blue crystal walls take turns: while one colour is down, the other stands. Touching a big crystal puts its own colour down. The rooms need 1, 3 and 5 touches, and 95, 148 and 188 steps. The colour carries on from room to
  room, and is kept in `VAR_GAVANI_CRYSTALS`. Ledges in room 3 lead straight back to its entrance.
- **Nobody can be trapped.** `dev_scripts/tiksi/gavani.py --check` proves it from the installed maps, all three rooms together. **Run it after changing a room in Porymap.**
- **How the walls work.** `gTileset_GavaniPath` (296 tiles, 455 metatiles) gives every square that changes three metatiles in a row: red down, moving, blue down. The maps hold the first one, and `src/field_tiksi.c` shows the others. So paint
  walls with the first of each three.
- **Four trainers,** Lv. 59 to 62: Bogdan, Tarek, Leonid and Evander. They've left their things outside.
- **Six items and two hidden ones:** Magnet, Max Elixir, Life Orb, Rare Candy, Zap Plate and Full Restore, with a Blue Shard and a Red Shard.
- **Wild Pokémon** are the ones Regieleki's room had, but only on the rough ground, so they don't interrupt every step of the puzzle.

### What phase 5 did

17 December 2026. Route 402 and Mt. Drake's South Face got their trainers and items. The West and North Faces, Mt. Drake 1F and Ferrum Shrine are new.

- **The two faces** are bare sand shelves under jagged cliffs. They only join over the top shelf, and only by climbing, so a first-time player still goes round by Route 403. Nothing else in the region depends on that climb.
- **Mt. Drake 1F** is violet, with a lake and an island. Two Torrent grunts hold the island, where a ladder goes up. Surf there and land on the north shore.
- **Ferrum Shrine** (`FerrumShrine_Room1` to `_Room3`) stands in front of Registeel. Push iron boulders into the chasms to cross. The rooms need 4, 7 and 10 pushes. Dropped boulders stay dropped (`VAR_FERRUM_BRIDGES`), and the
  rest go back when you leave the room. `dev_scripts/tiksi/ferrum.py` checked every position that can be reached: **the way back out is always open,** so nobody can be trapped.
- **Bram** goes inside once he's beaten. In room 3 he fights beside the player against Oda and Varg, then lends his Sneasler.
- **Climbing.** Handholds are squares with Rock Climb's behaviour. With `FLAG_TIKSI_LENT_SNEASLER` set, pressing A climbs up or down. Handholds work on any map that has them.
- **17 trainers,** Lv. 58 to 65, and 20 items and 9 hidden ones.
- **A fault in battles with a partner is mended.** If the battle before was against a wild Pokémon, the game didn't cut the team to the three chosen, and afterwards it **wrote copies of the first three over the chosen three**. The Cold Storage
  battle beside Haru could do it too. Both are safe now (`BattleSetup_CheckMultiTeamSize`). Any new battle with a partner needs `Multi Party: Half` on both opponents.

**Assumptions to check,** made while the owner was away:

1. The look of both faces, 1F and the Ferrum rooms. None was shown as a mockup first.
2. The mist on 1F is drawn as nothing: the game's fog turned the violet cave white, and lowers accuracy in battle.
3. The grunts on 1F stay after they're beaten. There's no ladder to be seen until Regieleki, Registeel, Regirock and Regice have all been faced.
4. Mt. Drake 2F can still be entered from the North Face, as before. Phase 7 rebuilds it and closes that way in.
5. The battle beside Bram can be put off, and lost like any other. From behind, he's drawn as the old man from the catching lesson.
6. Sneasler is a loan kept as a flag, because there's no room for another item.
7. The boulders use the game's own boulder, and a dropped one shows as its top in the chasm.
8. The North Face has one trainer, as it's so close to Base Camp.

**For the next maps:** `north.py` draws the harsher land, `cavern.py` makes cave rooms and recoloured cave tilesets, and `holds.py` has the handholds. From Base Camp, the top seven rows of the North Face are drawn with the camp's own tiles, so keep
handholds and dark sand out of them. Use `cavern.py`'s doorways rather than the cave tileset's own, which lead nowhere.

### What phase 6 did

17 December 2026. Route 403 is a desert at last, and Regolis Shrine has three rooms in front of Regirock.

- **Route 403** keeps its 30 x 90. It climbs four shelves and comes down off one of them, and every stair is on the only way through. A sandstorm blows all the time. Deep sand, broken walls, columns and a round tower lie half buried.
  A long ledge down the east side is a dead end with an item. Its tileset, `gTileset_TiksiDesert`, keeps `gTileset_Tiksi`'s own pieces under the same numbers, so the maps either side match.
- **Regolis Shrine** (`RegolisShrine_Room1` to `_Room3`). Sand pours out of the walls into cracks, and wells up as dunes that bury some of the ways. Push a boulder on to a crack and that fall dries up: its dunes sink and others rise. The rooms
  need 11, 13 and 16 pushes, and the sand turns 1, 4 and 5 times. `dev_scripts/tiksi/regolis.py --check` tries every position that can be reached, with everybody standing in the rooms: **the way back out is always open.**
- **Leaving a room puts its sand back.** Reaching the far door lets that room's sand run out for good (`VAR_REGOLIS_SAND`), so nothing can shut the player in on the way back.
- **8 trainers,** Lv. 63 to 66, 9 items and 7 hidden ones. Hippowdon is now the commonest Pokémon on 403, and Rhyperior and Drapion live there.

**Assumptions to check:**

1. The look of the desert, the ruins and the dunes. None was shown as a mockup first.
2. Nobody in Tiksi knows who built the ruins on Route 403. They're outdoors only: nothing in the shrine is made by hand.
3. The boulders in the shrine move without Strength, as a puzzle that needs a hidden move could stop somebody at the door.
4. Tomas now hints at the puzzle once beaten: the sand pours where it likes, unless something sits on the crack.
5. Golurk and Torkoal left Route 403 to make room. Both are still found elsewhere in Tiksi.

### What phase 7 did

17 December 2026. The high road: Routes 404, 405 and 406 are laid again, Drake Base Camp has its camp, the Mural Hall is open, and Rimba Wood is new.

- **Route 404** (144 x 48) is a dry plateau of cracked earth above a strip of grass. The short way runs along the grass. The plateau has the Trainers and items, and three climbs. Its west end also meets the far side of Route 403.
- **Route 405** (30 x 150) is an old ranch going back to thorn: broken fences, dry wells, Miltank and Tauros, honey trees that can be used, and somebody who sells honey.
- **Route 406** (210 x 30) is an open ridge where the dust never stops, until the player has looked at all five giants in the Mural Hall. Then it clears for good (`FLAG_TIKSI_SAW_MURALS`).
- **Rimba Wood** (44 x 44, new, through the trees east of Route 405). Melati looks after the player's Pokémon and fights beside them at two gaps, each held by a pair of Trainers. The player picks three. Losing or backing out leaves the pair where it was.
  At the end are a spring and the moss rock: Eevee becomes Leafeon by levelling up in the wood.
- **Tanglyn's Mural Hall** (15 x 14, new) opens to anybody who has beaten two of the five giants. It shows the five, and a sixth painted over. The stairs up to it had been set at the wrong height, so nobody could climb them.
- **Drake Base Camp** has tents, fires, a stall, and a board where the beaten Guardians are chalked up.
- **19 Trainers,** Lv. 63 to 67, 16 items and 5 hidden ones.
- `dev_scripts/check_trainer_abilities.py` finds Trainers' Pokémon with an ability they can't have. One of those stops the game as the battle starts.

Both passes of the new tiles are in `dev_scripts/tiksi/mockups/high_road_tiles.png` and `murals.png`.

**Assumptions to check:**

1. The look of all of it: cracked earth, the ranch, the tents, the murals and the moss rock. None was shown as a mockup first.
2. Names: Rimba Wood, Melati and Maren are drafts.
3. Melati's picture from behind is Leaf's, in a straw hat and a rose top. The game has no Aroma Lady from behind.
4. The hall opens after two giants, not all five. Seeing the murals is what settles the dust.
5. Rimba Wood has no dot of its own on the region map. The cursor shows its name beside Route 405.
6. Base Camp sells food and herbs only. The Mart has everything else.

### What phase 8 did

17 December 2026. The coast and the cold: Routes 408 and 409 are laid again, the lodge and the last house are open, and Frigo Cave has three rooms before Regice.

- **Route 408** (130 x 52) goes over three headlands and down to the beach after each, in plain sun. Tanglyn is at the top, and the last house stands on the last beach. The people there warn the player, can't explain the cold, and give them
  Charcoal. A climb in the middle leads to a terrace with two items. The long point at x 78 to 98, y 26 to 42 is left open for Lake Tekad.
- **Route 409** (90 x 30) turns from dry grass to snow within a few steps, in a blizzard. Deep snow slows the player down and hides wild Pokémon. The road climbs and drops over two shelves. The sea has frozen over in plates, so nobody
  can swim to where the map ends.
- **The Snowbound Lodge** (new) heals for free. A guest there saw seven people in blue coats, and boot prints on the top shelf go to the cave and come back running. That's the hint of Team Torrent.
- **The ice rock** is on the same shelf. Eevee becomes Glaceon by levelling up anywhere on Route 409.
- **Frigo Cave.** Room 1 is sliding ice. Room 2 has two pools of thin ice that hold the player once: tread on every square and the pool sets hard, for good, and the icicles beyond it come down. Room 3 is both at once, with six thin patches.
  Anybody who falls through lands in the cave below, and its way out leads to the start of that room with the ice whole again.
- **Regice's room** has lost its ladder and its steps: the player walks in at the south and up a slope of worn ice.
- **13 Trainers,** Lv. 65 to 69, 11 items and 5 hidden ones.

`gTileset_TiksiSnow` (`dev_scripts/tiksi/snow.py`) is Kantu Peak's snow with the lodge, pack ice, the ice rock and the boot prints. `gTileset_FrigoCave` (`frigo.py`) is the cave's blue ice with thin ice and icicles. The ice is in
`src/field_tiksi.c`, and `VAR_FRIGO_ICE` keeps which pools have set. **After moving anybody or anything in the cave, run `frigo.py --check`:** it proves that every room can be solved and that nobody can be trapped.

Both passes of the new tiles are in `dev_scripts/tiksi/mockups/`: `frozen_road_tiles.png`, `frigo_cave_tiles.png` and `driftwood.png`. `route408.png` shows the coast.

**Assumptions to check:**

1. The look of all of it: the lodge is Pinestamp's cabin under snow, the last house is one of Tanglyn's, and the cave keeps its blue ice. None was shown as a mockup first.
2. The snow starts on Route 409's side of the join. The last house is on 408, about twenty paces from it.
3. Catching or beating Regice doesn't thaw the road. The people in the last house only say that the snow has stopped creeping closer.
4. The names: the Snowbound Lodge, and Alva and Einar in the last house, are drafts.
5. Route 408's land Pokémon are now Gastrodon, Floatzel, Drapion, Palossand, Cacturne, Mandibuzz and, at night, Sandaconda and Honchkrow, in place of the cold ones. The plan only named the first three.
6. One item lies on the shore below Frigo Cave and needs Surf.

### What phase 9 did

17 December 2026. The top of Mt. Drake, Matt, and the end of Team Torrent. Tiksi's own story can now be finished.

- **2F** (40 x 32) has a lake with falls in the middle: surf to the foot of them, climb them, and land at the top. A wall of handholds in the south-east leads out to the North Face. A grunt stands in that cave's mouth until the player has come
  up through the mountain, so nobody can walk in from Base Camp and skip 1F.
- **3F** (36 x 30) has two rooms of boulders to push, 12 pushes and then 17. The boulders go home when the player leaves the floor, and stay out of the way for good once 4F has been reached. A ledge to hop down makes a quick way back.
- **4F** (34 x 30) is all handholds, on three heights. Matt's lieutenant, Brine, stands behind a gap one square wide, so that battle can't be avoided.
- **The Peak** is laid again, with a climb, and Alric at the door of the summit cave as before.
- **The Summit.** Once Regidrago has been faced, beaten or caught, the back wall opens.
- **The Tiksi Temple** (new, two maps) stands in a sea of cloud. Alric is on the broken stair and heals the party. Matt is in the hall, in front of a netted pool.
- **The ending.** Matt let the player wake the giants, because the Guardians would never have let Torrent near them. Each giant shook the sea, and what came to look is in the net. Once Matt is beaten the net tears and it goes home. Haru comes
  up with two officers, Matt is arrested, and Haru decides to open the Battle Park. Haru offers to walk down to Stern's ship at Furong Village, or the player can stay.
- **What it sets:** `FLAG_TEAM_TORRENT_FINISHED`, `FLAG_SYS_TIKSI_STORY_CLEAR` and Matt's own Trainer flag.
- **The Battle Park is shut until then.** The attendant in the gatehouse turns back anybody walking north, and the first visit and the Pokétopia Pass wait for the same flag. Walking out is always allowed. **To open it for
  testing: debug menu, Flags & Vars, "Toggle Battle Park".** The gatehouse is the only way in on foot. The Night Safari comes out in front of it, so it needs no check of its own. Battle Resort is shut until the same
  moment, at the east end of Corral City's beach (`battle_resort.md`). **Nobody can fly to the park, open or shut,** as it has no square of its own on the map: checked on all 420 squares, with `FLAG_LANDMARK_BATTLE_FRONTIER` set. If it's ever given one,
  its case in `GetMapsecType` (`src/region_map.c`) needs the check that Battle Resort's has. An old save that last healed at the park's Pokémon Centre still wakes up there after losing a battle, and can walk out through the gatehouse.
- **8 grunts** at Lv. 67 and 68, **Brine** at 69 and 70, **Matt** at 70 to 72 with six Pokémon, 6 items and 3 hidden ones.

`gTileset_TiksiTemple` (`dev_scripts/tiksi/temple.py`) is new, because nothing in the game has broken stone above clouds. It has 487 of its 496 tiles. Both passes are in `tiksi_temple.png`. `gTileset_MtDrake` (`drake.py`) gained the falls.
The floors are in `upper.py` and `peak.py`. **After moving anybody or anything on 3F, run `upper.py <folder>`:** it proves that both rooms can be solved and that the way back always stays open. `walk.py <Map>:<warp>` walks any installed map by
the game's own rules (one-way edges, ledges, handholds, water) and lists what can't be reached.

**Assumptions to check:**

1. **The Merlion Pokémon is only a shape under the net,** called "the lion of the sea". There's no such species in the game, so it can't be battled or caught, and `TODO.md`'s "Merlion" isn't said aloud. If it gets a species, the hall is where
   to use it.
2. Matt's reason, and that Matt wants Tosa's harbour. Matt also says somebody "always takes over the books", which is a hint of Choi.
3. The lieutenant is new: Brine, who does the accounts. Shelly is only mentioned, and so is Archie, as Team Aqua's old leader.
4. Haru talks as if the park had been built and waiting. Tycoon Pak's part in it isn't mentioned.
5. Matt uses Team Aqua's old Matt picture in battle and the plain grunt sprite on the map.
6. The boulder rooms are harder than Ferrum's but have no timer and no wild Pokémon.
7. Alric leaves the Peak for the Temple once Regidrago has been faced.
8. If Regidrago flees, or the player runs, the wall stays shut and it can be faced again.
9. "Toggle Battle Park" uses the story's own flag, so Torrent counts as finished at the Juran casino too.

### What phase 10 did

17 December 2026. Everything there is to come back for once Matt is beaten. None of it's needed for the story.

**Tanoby Delta and Route 410**

- **Four chambers,** each asking for a word in Unown at the door. The answers are TIME, SPACE, VOID and HEART, and each is spelled out by the wild Unown inside. With all four answered, the middle chamber asks for a fifth, ORIGIN, and the way down opens.
- **Who's there:** Dialga (Lv. 75, once Holon is finished), Palkia (75, once the Sevii Arc is), Giratina (78, with every silver symbol from the Battle Park) and Arceus (80, with every gold symbol and the other three in the party). Until then each
  is a stone, and reading it says what it's waiting for.
- **Oriel** counts the Unown letters the player has caught, and gives something at 10, 20 and 28.
- **Route 410** has a new Trainer, two items and two hidden ones.

**The vents** are under Mt. Drake's first floor, down a ladder that appears once Matt is beaten. Eight pairs of steam vents throw the player across the lava. Three Trainers (70 to 73), three items and a hidden one, and the Magma Stone where Heatran stood (G15 moved Heatran to Ashfall Cave on Holon: the stone wakes it there).

**The three lakes:** Rasa through a gap in the trees west of Ube City, Ingat through a cave on Route 406, Tekad through one on Route 408. They can be visited at any time. Mesprit, Uxie and Azelf (70) wake in the caves on their islands after Matt.

**The old tunnels** (104 x 70) join Route 401, Route 404, Route 406 and Route 407. The four mouths are plain cliff until Matt is beaten. Four Trainers, five items, three hidden ones, and twelve places to dig each day, with the odd fossil.

**Elsewhere, after Matt**

| Place | What's new |
|---|---|
| **Drake Base Camp** | One Guardian a day, Monday to Friday (Ines, Bram, Tomas, Signe, Alric), takes a rematch at higher levels. A chalk board says who |
| **Furong Village** | Somebody on the quay sells what came in on the tide, from four stocks that go by the day. New lines in both houses |
| **Ube City** | Silph Co. sells rarer things, and its scientist wakes fossils at Lv. 60 |
| **Tanglyn Town** | The sixth mural is clean, and shows the three lakes |

The maps are drawn by `chamber.py`, `hidden.py`, `vents.py`, `lakes.py` and `tunnels.py`. Two tilesets are new: `gTileset_TanobyChamber` and `gTileset_DrakeVents`. The lakes and tunnels use tiles that were already there.

**Assumptions to check:**

1. **Palkia waits for `FLAG_SEVII_ARC_FINISHED`, and nothing sets it yet.** The Sevii Arc has to. Until then Palkia and Arceus can't be woken.
2. The five words, who sleeps in which chamber, and that Giratina and Arceus go by the Battle Park's symbols.
3. The lakes are green, not dry. Somebody at each one has been made to feel sorry, remember or finally do something, and that's the only hint of who sleeps there.
4. Nobody guards the lakes, and the three don't roam.
5. The tunnels were dug by soldiers in an old war, so that people could cross Tiksi unseen. Nothing in them mentions smugglers or Choi.
6. The Guardians' rematches give the usual prize money and no items.
7. The levels: 68 to 73 for new Trainers (Idunn, on Route 410, is 61 and 62), and 70 to 80 for what can be caught.

### What G10 did (26 December 2026)

The story from `story_plan.md` section 6 (Matt, Shelly and the giants), over phases 1 to 10. See "As built in G10" there.
Check before rerunning a phase installer on the maps G10 touched (Route 401, Mt. Drake 1F, 2F, 4F, the North Face, the Peak,
Drake Base Camp, Ube City, the West Face, Rimba Wood, Route 403, the Mural Hall, the Lodge and the Temple): their
scripts and objects were edited by hand. The Ines and Peak scenes run on arrival (ON_FRAME with a position check),
because a door warp walks the player off the square a coord event would sit on. Regigigas was added afterwards, in the
Temple hall (Lv 78, `FLAG_CAUGHT_REGIGIGAS`), and the five giants now come back until caught (`FLAG_CAUGHT_REGI*`); see
"As built in G10". `dev_scripts/tiksi_maps/gen_tiksi_maps.py` is out of date for the giants' chambers: don't rerun it.

## Smaller questions

1. **Do worn, carved stones count as man-made inside the shrines?** The plan has none inside, only natural rock, and keeps carvings for outdoors, the Tiksi Temple and Tanoby.
2. **Is the Merlion Pokémon still part of Matt's last scene?** `TODO.md` has it captured there. If so, it's needed by phase 9.
3. **Heatran in the vents?** It went in with phase 10; G15 moved it to Holon's Ashfall Cave and left the Magma Stone in its place.
4. **Who is Matt's lieutenant?** Shelly has been beaten in Tosa, and has her own ending at the casino.
5. **The names:** Rimba Wood, Lakes Rasa, Ingat and Tekad, the Snowbound Lodge and the Tiksi Temple are drafts, apart from the last, which is in `TODO.md`.
6. **Four more Diamond and Pearl songs** are in the owner's `dppt conv` folder. If they're meant for Tiksi, which places are they for?
7. **When does the player go home?** `TODO.md` has them return to Tosa after Matt, a few months pass, and Haru calls about the Battle Park. Choi's part two is in Tiksi, so is it before that or after?
8. **Do people from Tosa say "Outsider" too?** The plan has Stern, Matt, Haru and the grunts use the player's name.
9. **Is Holon now too easy after Tiksi?** Holon comes after Matt in the story, but its wild Pokémon are Lv. 50 to 63 and its researchers start at 62. It may want raising later. That isn't part of this plan.
