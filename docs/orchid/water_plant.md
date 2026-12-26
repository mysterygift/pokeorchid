# The water plant that never opened

A plan (written 17 December 2026, and rewritten the same day when the owner changed the ending). It picks up where `desalination_plant.md` leaves the plant by Inka City as a crater. It covers the water limits, the petition, the building site at Kantu Falls, Courtney's return on Kantu Peak, the visitor centre, and an outline of the last Tosa encounter with Matt, on a ship off Wavebreak Town. What's already in the game is in `water_plant_build.md`.

## In short

1. Tosa has no water plant, so every town is rationed, and Marlin Co. sells water by the shipload.
2. Officials set up tables in Changu City and the small towns. They want to dig for water in the North Tosa Reserve and build a new plant at Kantu Falls. People disagree, for good reasons. The player can sign for or against.
3. It's approved. Walls go up at the falls, and the Reserve gets its wells.
4. After the seventh Badge, the river at Kantu Falls runs warm. Courtney is in the cave on Kantu Peak, melting the mountain's ice caps to flood the people out. The player climbs up and stops her.
5. **The plant at Kantu Falls never opens.** Tosa rallies instead to rebuild on the old site by Inka City, whatever it costs, and to look after the Reserve.
6. The player follows Marlin Co.'s papers to a big ship off Wavebreak Town, and beats Matt there. Matt gets away to Tiksi.
7. The rebuilt plant opens by Inka City, making fresh water from the sea without burning anything. The water limits end, the wells are filled in, and the half-built site at the falls becomes a visitor centre for the Reserve. Courtney is there, out of uniform, to say goodbye.
8. Only then does Frea open Inka City's Gym. Her Badge is the eighth, and the League is next.

## The owner's decisions

All from 17 December 2026.

- The loss of the Desalination Plant starts this story. It's a crater **until Courtney is beaten** (changed later the same day: it was going to be a ruin for good).
- **Water limits** are severe, all over the region.
- **Government officials** go round **Changu and small towns**, petitioning for approval to dig for **aquifers in the North Tosa Reserve**.
- They also propose **a new water plant near Kantu Falls**.
- **It divides the locals.**
- **The plant at Kantu Falls never opens** (this replaces "under construction until just before the Elite Four"). "There's no way that the water plant ever gets opened."
- **Beating Courtney brings a rally of public support** for rebuilding on the original site by Inka City, "despite soaring costs to protect the reserve", and "a surge of conservationsim across the region".
- **The well digging and the surveys stay in the story.** The wells are filled in after Courtney is beaten and the plant has reopened by Inka City.
- **The rebuilt plant works by reverse osmosis,** "not one that burns fossil fuels to heat water". It's look A, and belongs to `desalination_plant.md`.
- **When:** a crater at stages 1 to 5, building work at stage 6, and open at stage 7, when the water limits end and the wells are filled in.
- **Courtney is trying to cause a massive flood,** by melting the mountain's ice caps: "Washing away the scourge of humanity's encroachment on innocent Pokémon's habitats".
- **The half-built site becomes a visitor centre for the Reserve.** It teaches the natural history of Tosa and why its habitats matter, with small displays and models of places in Tosa. Rangers explain how Pokémon and their surroundings depend on each other, and how people can live with them better. It's full of fascinated children, their parents and other Trainers.
- **Courtney is at the centre once, in plain clothes.** She says a few last words and goodbye, then leaves on her own journey.
- **Inside the centre:** "You can repurpose existing museum tiles Just make it more green and conservationy".
- **The site is look C,** a pump house and two filter beds, but "really cleanly integrated into the landscape".
- **The cave's guards are Team Torrent grunts** (the Aqua sprites), not recruits.
- **The petition's table is look C,** with the pink-haired clerk.
- **Every new tile gets a perspective pass,** and has to sit well beside Emerald's own tiles.
- **Courtney returns.** The player has to fight her off in **the cave at the top of Kantu Peak**, before the final Tosa encounter with Matt.
- **Marlin Co. moves to the Industrial Park by Changu,** and nothing of it stays in Inka City, which already has the Desalination Plant. See "Marlin Co. moves to the Industrial Park".
- **The final Tosa encounter with Matt is on a big ship anchored off the coast of Wavebreak Town.** It isn't under Changu Airport.
- **Courtney is arrested** after the battle on Kantu Peak.
- **Inka City's Gym can only be challenged once Matt is beaten and has left Tosa.** Frea's Badge comes last, so the League waits for Matt too. This replaces an earlier idea of having the League's guards check for it.
- **Archie isn't in this game. It's only Matt.** Archie was a placeholder in Changu's control tower, and that battle is now Matt's. See "Matt in the control tower".
- **Courtney was brought to Tosa by Shelly,** after Team Magma was defeated years ago. That's her motive, and her lines have to show the bond between them.
- **Her dialogue is all in full sentences.** I've done the same for the story's other lines in this plan.
- **The sage at the falls gives Waterfall,** because they recognise the player as a prominent and capable Trainer who has earned the trust of their Pokémon.
- **One pond in the Reserve stays a little lower for good.**
- **The door to B1F, under Changu Airport, stays open.** The owner is still working on it, so nothing here touches it.

Already decided elsewhere, and kept to here:

- Courtney is version B, with the wave badge and cape. She and Matt both got away from the explosion (`desalination_plant.md`).
- Haru is the League's Champion (`kitakami_mochi.md`).
- Matt is arrested on Mt. Drake, in Tiksi, after the League (`tiksi.md`, and already built).
- "The Aquifer" is the spring above the Pinestamp rice terraces, where Pecharunt is (`kitakami_mochi.md`).
- Existing tiles first, then two passes on anything new. Chinese styling, not Japanese. No holding tanks.

**Everything from here on is a suggestion,** including every name, line, level and reason.

## What I found that changes the plan

| Found | Why it matters |
|---|---|
| **Nobody gives the player Waterfall.** No Tosa script hands out HM07 (Surf is in Senoko City, Dive in Corral City) | Without it there's no way up to Kantu Peak, so this story has to hand it over. It also needs `FLAG_BADGE08_GET` today, which now comes too late. See "Waterfall moves to Larry's Badge" |
| **Surf and Waterfall are enough.** I walked both maps with a script. Either river reaches the Peak, and from there it's stairs, one short swim and the cave door at (34, 18) | The Peak's map can stay as it is |
| **There are two empty floors under Changu Airport.** `ChanguAirport_HiddenBase` leads to `_B1F` (48 x 44, five bare rooms, warp pads), and `_B2F` is a copy of it that no warp reaches | They aren't part of this story any more, now that Matt is on the ship. The owner is working on B1F |
| **Nothing stops a player with eight Badges walking into the League.** The guards check the Badges and nothing else | They could become Champion with Courtney and Matt still waiting. With Frea's Badge last, the Badges are enough. See "Frea comes last" |
| **The word "Aquifer" is never said in the game.** It's only in script names and plans | The officials can use it without confusion, as long as nobody in Pinestamp does |
| **67 flags are free, not the 299 in the Power Plant plan.** That figure counts every line with `FLAG_UNUSED` in it, used ones too. Another 37 are cleared every day, so they're no good for a story | The three plans together need about 55. It fits, but it's worth counting before each phase |

## The timeline

### How the stages move

One variable, `VAR_WATER_PLANT_STATE`, holds the stage. Stages 2 to 4 count three things, in any order:

`FLAG_BADGE06_GET` (Marina), `FLAG_CHANGU_TOWER_MATT_DEFEATED` (Matt in the control tower), `FLAG_BADGE07_GET` (Larry).

Counting them, rather than naming one for each stage, means it doesn't matter which the player does first. The stage also goes up by **one at most each time the player enters a town**. So somebody who does all three before going to the Desalination Plant still sees every stage. Stage 5 needs nothing more: it comes at the next town after stage 4. That makes stage 4 the shortest.

| Stage | When | Kantu Falls | North Tosa Reserve | In the towns |
|---|---|---|---|---|
| 0 | Before `FLAG_DESALINATION_PLANT_DESTROYED` | As now | As now | As now |
| **1. The petition** | The flag above | An official's board by the information stand | Two officials walking about with a map | Water limits. The tables are out |
| **2. Approved** | One of the three | Pegs, cones and barriers on the east lawn | Three spots marked out | Tables gone. The result is posted |
| **3. Digging** | Two of the three | Bare earth, crates, a lorry, workers | Three wells being dug. The south pond is lower | People argue about the mud and the lorries |
| **4. Building** | All three | Walls up, no roof. The pipe from the pool is in | Wells finished and fenced | Both sides start to soften, or don't |
| **5. The warm river** | The next town after stage 4 | Half the roof is on. **The water is warm, and higher** | The ponds are warm and brim-full. The scientist is worried | A phone call: go to the falls |
| **6. The rally** | `FLAG_KANTU_COURTNEY_DEFEATED` (new) | Work has stopped. Nobody is on the site but a Ranger | The pumps are off | Everybody wants the old plant rebuilt. **The building work starts by Inka City** |
| **7. Reopened** | Matt beaten on the ship | **The visitor centre is open** | The wells are filled in and planted over | **The plant by Inka City opens** and the limits end. Inka City's Gym opens |
| The eighth Badge | `FLAG_BADGE08_GET` | As in 7 | As in 7 | On to the League |
| After the League | `FLAG_SYS_GAME_CLEAR` | As in 7 | As in 7 | Stern's call about Tiksi, as already built |

The stages keep their names in the code. `WATER_PLANT_COURTNEY_BEATEN` is the rally, and `WATER_PLANT_OPEN` means the plant by Inka City. `VAR_WATER_PLANT_STATE` picks that map's layout too, so neither plan needs a flag of its own for it.

### Where Haru is

Haru helps at stages 5 and 6, then leaves for the League, where they're Champion. At the cave they say nothing about the League, so the surprise in the last room still works.

### Frea comes last

**The owner's decision, 17 December 2026.** How it's done is a suggestion.

**The reason is water.** Frea's yard has coolant pools, which the blue containers freeze into paths. While Tosa is rationed, she has drained them for the town, and the Gym can't run without them. Matt's ship fills them again.

So the Gym is shut from the start of the game until `FLAG_MATT_SHIP_DEFEATED` (new), and the reason changes as the story goes on. The Gym Guide already stands in front of the door in the blackout, and would simply stand there the rest of the time too:

| When | What the Guide says |
|---|---|
| Before the blackout | Guide: Frea only battles Trainers with seven Badges, so come back then! |
| The blackout | As built: Frea's at the cold store |
| Water limits, without the other seven | Guide: The Gym is shut, because Frea gave all our water to the town. |
| Water limits, with the other seven | Guide: You're next on Frea's list, but there's no water for the pools. |
| Once Courtney is beaten | Guide: They say one ship has all the water. Ask about Marlin Co. |
| Matt beaten | The Guide is back inside, and the door is clear |

There's never a gap. In the Power Plant's plan the fifth Badge sets off the blackout, so nobody can have seven Badges and still be in the first row.

Frea, before the battle, instead of her line today:

> Frea: I was sent a whole shipful of water, and I'm told that was you.
> Frea: The pools are full again, and you're next on my list. Shall we begin?

**The League needs no change.** Its guards already check for all eight Badges.

**What this makes compulsory.** The League now needs the Power Plant, the Desalination Plant, Matt in the control tower, Courtney, and Matt on the ship. Today it only needs the Badges. I checked the order with a script: nothing in it waits for something that comes later. W8 plays it through. The visitor centre isn't on the way to anything.

### Waterfall moves to Larry's Badge

Kantu Peak comes before Matt, and Matt before Frea, so **Waterfall can't need Frea's Badge any more.** I'd have it need the seventh, Larry's. It's one line in `src/field_move.c`, next to Dive, which was moved to the fifth Badge for Marina's Gym.

It opens nothing else early. I looked for waterfalls on every map, and before the League the only ones are on Kantu Falls and Kantu Peak.

### The levels climb again

Frea has to be harder than Matt now, and Courtney easier than Frea is today.

| | Levels | Today |
|---|---|---|
| Larry | 44 to 46 | The same |
| **Courtney** | 45 to 47 | Was 48 to 50 in this plan |
| **Matt** | 47 to 49 | Was 50 to 52 in this plan |
| **Frea** | 48 to 50 | 46 to 48. Her yard's Trainers go up by two as well |
| The Elite Four | 50 to 56 | The same |

### Don't shut the Gym early

**The Gym mustn't close until Matt can be beaten,** or nobody could finish the game. So the Guide, Frea's levels and her new line all go in with W7, and not before. A save that already has Frea's Badge keeps it, and the Guide stays inside.

**Built, 25 December 2026, after W7** (the owner: "Build the fix"). The Guide stands in front of the Gym's door (31,14) until `FLAG_MATT_SHIP_DEFEATED`, or for good on a save that already has Frea's Badge (`FLAG_HIDE_INKA_GYM_GUIDE`, 0x2D4, set in Inka City's ON_TRANSITION). His lines follow the table above, by `VAR_WATER_PLANT_STATE`, the blackout and the Badges:

| When | What the Guide says, as built |
|---|---|
| Before the blackout | Frea only battles Trainers with seven Badges. Come back when you have them! |
| The blackout | As before: Frea's at the cold store |
| Water limits, without the other seven | The Gym's shut. Frea drained the pools and gave all their water to the town. |
| Water limits, with the other seven | You're next on Frea's list! But there's no water for the yard's pools yet. |
| Once Courtney is beaten | One ship has all the water, they say. / Ask about Marlin Co. at the Industrial Park. |

Frea's intro is the two lines above. Her team is Lv 48 to 50, and her yard's seven Trainers are two levels up (45 to 48). The emulator test is `dev_scripts/water_plant/play_frea_gate.py`. Nothing between Courtney and Matt's ship needs the eighth Badge: no field move asks for it (Waterfall needs the seventh), and the game has no level cap (`B_LEVEL_CAP_TYPE` is `LEVEL_CAP_NONE`).

## The petition

### Who's asking

**Secretary Quek** of the Tosa Water Board goes from town to town with a folding table, two clerks and a very long list. Quek isn't a villain. They're tired, polite and probably right about the numbers.

Somebody from **Marlin Co.** stands at the edge of the crowd in Changu, with a smart suit and a leaflet with the company's address on it (Unit 2, the Industrial Park): why dig, when the ships are already here? The company front for Torrent is making money from the shortage, and a working plant would end that. The money is Matt's reason for all of this. It isn't Courtney's.

### Where the tables are

| Place | Where | Who else is there |
|---|---|---|
| **Changu City** | On the paved square outside the station | The launch. A crowd in two halves, and the Marlin Co. rep. The scene plays once |
| **Faber Town** | By the road north to the falls | Meru, and the people who bathe there |
| **Pinestamp Town** | By the road south of the Pokémon Centre, well away from the green | Farmers |
| **Telok Town** | Outside Professor Palm's lab | Palm, who has questions |
| **Timah City** | By the gatehouse to the Reserve | Rangers, and Hana. It isn't a small town, but it's the Reserve's front door, so I'd include it |

Wavebreak Town gets no table, and somebody there has noticed.

Pinestamp's green is already at the game's limit of 16 people on market and festival days. That's why the table isn't on it.

### What the player can do

Talk to the official at any table and there are three answers: **sign for, sign against, not yet**. The player signs once, and every other table knows. They can change their mind until stage 2.

**The vote passes either way,** because the surveys, the digging and Courtney's flood need the site. That's my reading, and it's under Assumed. The player's answer still counts:

- **What people say.** Those on the same side remember it. Those on the other side are polite about it, mostly.
- **What they're given afterwards.** One present of the same worth from either side: from Quek, or from the Rangers.
- **The wall of names.** The visitor centre has the petition itself on its wall, both sides of it, and the player can find their own line.

**The objectors win something too.** The Board wanted five wells and gets three. The temple island, the pools and the bathing days stay as they are. In the end they win everything, since the wells are filled in and the falls are left alone. Those who signed for it get what they needed too, which was water.

### Both sides

| | For | Against |
|---|---|---|
| **Water limits** | Two hours of tap water a day can't go on | Then mend the leaks and fine the hotels first |
| **The Reserve** | Three wells in a very big wood | Palm's work in the game is about exactly this: each small piece taken seemed harmless |
| **Faber Town** | It's the last town to get water, because it's all uphill | The falls are where they bathe once or twice a year |
| **Farmers** | Crops are dying now | Wells nearby could lower everybody's springs |
| **Money** | Ships are dearer every week | Who gets paid to build it? |
| **Trust** | The sea plant was attacked. This one is inland | "Safe" is what they said about the last one |
| **The old site** | Rebuilding by the sea would cost three times as much | Then pay it. That's what the sea is for |

Two people are torn, which I'd like the player to notice:

- **Hana** (Timah) loves the Reserve, and has a garden of orchids that needs a great deal of water.
- **Meru** (Faber) trains in those mountains, and leads the town with the driest taps.

### What they say

Each line below is one message box.

**Changu City, the launch**

> Quek: Good morning. My name is Quek, from the Tosa Water Board.
> Quek: The plant by Inka City is gone, and it isn't coming back.
> Quek: There is clean water under the North Reserve. We call it an aquifer.
> Quek: We'd like your permission to dig for it, and to build at Kantu Falls.
> Woman: My baby's bath is a soup bowl. Where do I sign?
> Ranger: You're asking the wrong people. You should ask what lives there!
> Marlin Co. rep: You could simply do nothing. Our ships will look after you.

**At any table**

> Clerk: Should Tosa dig in the Reserve, and build at the falls?

| Answer | Reply |
|---|---|
| For | Thank you. That's one more. Please mind the ink, because it's still wet. |
| Against | Thank you. We count those too. I do mean that. |
| Not yet | Please take your time. The table's here until they've all been counted. |

**Faber Town**

> Old woman: I was washed in those falls the day I was born.
> Old woman: Last night I washed in a cup, so don't ask me. I don't know!
> Meru: I carried forty buckets up here today. That's no way to live.
> Meru: They should build it, but if one pool goes dry, they'll answer to me.

**Pinestamp Town**

> Farmer: Our spring's never stopped. I don't want to find out what stops it.
> Farmer: That's easy for you to say. My pak choi's had nothing since Tuesday.

**Telok Town**

> Palm: They say three wells is nothing. They always say it's nothing, {PLAYER}.
> Palm: People need to drink, though. Let's measure it, and be honest.

**Timah City**

> Hana: Orchids drink more than you'd think. I've let half the garden go.
> Hana: I'd still rather lose the garden than the wood.

**The result, at stage 2**

> Quek: The vote has passed, and it was closer than I'd like.
> Quek: We'll dig three wells, not five. The temple and the pools are safe.

### The water limits, town by town

Inka City's lines belong to the Desalination Plant.

| Town | Stages 1 to 5 | Stage 6, the rally | Stage 7, the plant by Inka City is open |
|---|---|---|---|
| Telok Town | A-ma says hide and seek is fine, but water fights are not. | The whole town walked to the rally! I hid behind the banner. | We're having a water fight, and A-ma started it! |
| Tosa Port | Two water ships came in this morning. They're charging by the bucket. | They're rebuilding at Inka City! My Vigoroth gave them its lunch money. | There are no water ships today. It's just the fruit from Hoenn. |
| Moongrove City | I've got water up to my knees, and I can't drink a drop of it. | I put the small ones back now. If the Reserve's worth saving, so is this. | The tap's running! I'd forgotten that water doesn't taste of mud. |
| Timah City | The garden sprinklers are off. The Roselia are sulking. | Nobody picks orchids in the Reserve any more. They ask Hana for seeds. | Hana's planting again. She started at five this morning. |
| Faber Town | We're the last on the pipe. By the time it gets here, it's a drip. | They're rebuilding by the sea, so the falls stay as they are. I cheered. | We're still the last on the pipe, but now it runs all day. I could hug it. |
| Pinestamp Town | I water at midnight, with the washing-up. Don't tell anyone. | No more holes in the Reserve! I painted that on a sheet, and then I marched. | The beans have never looked better, and neither have I. |
| Changu City | We must synergise, innovate, and flush only when necessary! | My firm's sponsoring a swamp! It looks wonderful in the annual report. | Our office has its water cooler back. Morale is up nine per cent. |
| Bura City | You'll get a paper plate. There's no water for the washing-up, lah. | One coin from every bowl goes to the new plant. Nobody's complained, lah! | We've got real plates again, and the extra soup is free! |
| Juran City | The hotel still washes its steps every day. It buys from Marlin Co. | It'll cost a fortune to rebuild, and for once nobody here minds paying. | The hotel's steps are spotless. Mine are too, now. Come and look! |
| Corral City | I only get two minutes in the shower! I've still got half the beach on me. | We picked up all the rubbish on the beach! The Krabby watched us do it. | I had a shower for a whole HOUR. Don't tell Marina. |
| Senoko City | We've all the power you like, and there's not a drop to pump with it. | The new plant won't burn a thing! It'll run on our turbines. I told them all. | We've got forty-one turbines, and one's just for the new plant at Inka. |
| Wavebreak Town | Nobody came here with a petition, but then nobody ever does. | Somebody came here about the rally! They were lost, but they had some tea. | It rained all week here. We were never short, you know. |
| Challenger Gate | The café's only doing kopi-o, and you only get half a cup. | The café gives you a whole cup of kopi if you're off to the rally. | The cups are full again, so I've no excuse not to walk the Trail. |
| Victory Village | The jars by the palace have been full all along. The sages share. | The sages sent a jar of water to the rally. They carried it down by hand. | The sages have gone back to only raking. They seem relieved. |

"Forty-one" follows the boy in the Power Plant plan, and the jars follow the sage on the League's summit.

The Pokémon Centres heal as normal. The farm's crops and the rice terraces don't change, because nobody should lose a harvest to a story.

## Kantu Falls

The map is `KantuFalls`, 65 x 84. The site goes on **the east lawn**, the big empty field between the second fall and Route 304.

**Kept clear, so nobody is ever stuck:**

- the strip under the cliff, y 40 to 43. Route 304's road comes in at y 40 and 41, and it's the way to the stairs at (53, 38);
- the way up from the footbridge at (37, 58), which goes round the south of the site and up its east side;
- the last seven columns, x 58 to 64. Route 304 shows those before the map changes, so they can only use General's tiles and have to look the same at every stage.

**Route 304's road runs on to the stairs,** at every stage. It used to stop dead at the border. It follows y 40 and 41 to the foot of the stairs at (53, 39). From stage 3 a track branches off it down to the yard.

**The site is about 13 x 17 squares,** x 41 to 53 and y 43 to 60, in the corner between the cliff and the pool. The pump house is x 41 to 47 and y 43 to 50. The beds are x 49 to 52, and the yard is y 52 and 53. Both benches go. `dev_scripts/water_plant/falls_site.py` checks at every stage that you can still walk from the footbridge to the stairs, the door, the pool and Route 304.

| Stage | What's there | Existing tiles that could show it |
|---|---|---|
| 1 | A second board | The information stand's own sign |
| 2 | Cones, barriers, pegs | Changu Airport: "cone and barrier, grass". Pinestamp's plot markers |
| 3 | Bare earth, crates, pallets, a lorry, four workers | General's sand. Cargo: big crate, loaded pallet. The truck and `CONSTRUCTION_WORKER` are sprites already |
| 4 | Walls without a roof, the filter beds dug and dry, and a pipe from the pool | The Desalination Plant's outdoor pipes, once they're installed. The unfinished walls would be new |
| 5 | Half the roof. The river is over its banks at the pool, and the dry beds are filling by themselves | General's water and shore |
| 6 | The same, with nobody working. The scaffolding and the pipe are coming down | Nothing new |
| 7 | **The visitor centre.** The pump house is finished as its hall, and the filter beds are ponds with reeds, lilies and wild Lotad. The pipe has gone | General's and the Reserve's own ponds, grass, trees and flowers |

**The building is look C,** which the owner picked: Tosa Port's blue warehouse as a small pump house, with two filter beds beside it. It's blue like the water, and nothing like the old plant's brick.

**Set into the land,** as the owner asked:

- it stands in the corner between the cliff and the pool, instead of in the middle of the grass;
- the beds step down the slope beside it, with General's own pond banks and a ledge between them. Water falls from one to the next, goes under the road, and winds down to the river;
- a sandy track runs from the stairs down to the yard and the door, and the ground is bare earth where they're digging;
- bushes, flowers, a mossy log and bamboo close in round it, and it gets the Reserve's own thatch and timber as a visitor centre.
- **Built as look C** (sheet 18, 18 December 2026): a timber hall between two wings, all roofed in the Day Care's red tiles. The owner turned down the thatch and roof gardens.

**Tiles:** the map uses 215 of the 486 tiles in `gTileset_TosaReserveShrines`, and it's the only map on that set. Dropping the pieces it doesn't use leaves nearly 300 of 512 free. It uses two of the seven palettes a map's second set can have.

**Who changes**

| Person | Now | Suggested |
|---|---|---|
| Boy by the water | Brrr! The water's freezing… but I feel ten years younger! | Stage 5: **It's WARM! It's never been warm! This is the best day ever!** |
| Old woman | People of Faber come once or twice a year | Stage 3: They promised not to touch the pools. I come and count them. |
| Sage by the second fall, (49, 39) | Has no script | Gives Waterfall at stage 5 |
| Expert at the temple, (16, 56) | Has no script | Stage 4: The temple was here first. So was the water. We'll all have to share. Stage 7: The temple was here first, and it looks as if it'll be here last, too. |
| Hiker, swimmers, the other sage | Have no script | One line each, for and against |

The warm water is the clue. It's the best thing that has ever happened to the bathers, and it's the start of a flood. **The river is higher too:** at stage 5 the pool is over its edge, and the stones the boy used to stand on are under water.

## The North Tosa Reserve

The map is `NorthTosaReserve`, 40 x 100, south of Timah City. It opens with Badges 1 to 3, so every player can already get in. It has three ponds beside the path, which makes three wells easy to place: one near each.

| Stage | What changes | Existing tiles that could show it |
|---|---|---|
| 1 | Two officials. The sign by the path gets a notice | People only |
| 2 | Pegs and barriers at three spots | Cone and barrier, plot markers |
| 3 | Bare earth, a lorry, a worker at each. **The south pond (22 to 27, 48 to 53) is one ring smaller,** with a sandy edge | General's sand and pond edges |
| 4 to 6 | Three small fenced well houses with hand pumps. At stage 5 the ponds are warm, and over their edges | Pinestamp's allotments: tool shed, fence, hand pump. Vents from Changu Cargo |
| 7 | **The wells are filled in.** Three patches of turned earth with saplings, a low fence and flowers | General's earth, the Reserve's small trees |

- **The pond stays a little lower for good** as the owner agreed. It's the cost people warned about, and it's small and real. Filling in the wells doesn't bring it back, and a Ranger says so.
- **The two people there now** tell that story. The Ranger at (15, 46) watches the Pokémon move. Palm's scientist at (20, 46) is already counting them, and now has a reason to.

> Ranger: The Surskit have moved to the middle pond. They didn't sign anything.
> Scientist: The pond's down by a hand, and they said it would be a finger.

At stage 5, and at stage 7:

> Scientist: The pond's back up, and it's warm. That isn't good news. It's melt.
> Ranger: We filled in the last well this morning. The Lotad came to watch.
> Scientist: The south pond won't come all the way back. I've left the peg in.

**Tiles:** the Reserve's own set is nearly full (471 of 512), and nine maps share it. This one only uses 50 of those tiles, so it can have a small set of its own. The well houses must stay out of the first and last seven rows. `SouthTosaReserve3` shows the bottom ones, and they're all General trees today.

**Pokémon:** I wouldn't change the wild list.

## Courtney on Kantu Peak

### What she's doing

**She's going to flood them out.** The owner's words: she's "trying to cause a massive flood by melting to glacial caps of the mountain, Washing away the scourge of humanity's encroachment on innocent Pokémon's habitats".

The river that fills the falls starts under the ice caps of Kantu Peak. Courtney has put **six heaters** in the cave below them. When the ice goes, it all comes down at once: over the falls, through the building site, along the river and out across the Reserve. It takes the walls, the wells, the roads and everybody on them.

It's the trick from the Desalination Plant again. There she let a boiler overheat, and here she's warming a glacier. She's good at this, she works alone, and she's always on schedule.

**She has a point, and that's what makes it work.** The Reserve does need protecting. She's wrong about how: the flood would drown the very places she wants to save. Afterwards Tosa chooses to look after them without her.

**Why:** she's doing it for Shelly.

- **Years ago,** Shelly was in Team Aqua and Courtney was in Team Magma, and each spent most of her time spoiling the other's plans. Then Team Magma was defeated. Everybody in it went home, and Courtney had nowhere to go.
- **Shelly went to find her.** Courtney was minding a boiler in a factory and not eating properly. Shelly brought her soup, told her she was wasted there, and asked her to come to Tosa.
- **So Courtney doesn't work for Matt, or for the sea, or for money.** She works for the one person who came looking for her.
- **Both plants were Shelly's plan:** she calls it "clearing the coast" in the Power Plant. If the lights and the taps stop, people leave. Shelly's half failed, because the player stopped her. Courtney promised to finish her own.
- **Then people didn't leave.** They went up the river with pegs and string, and started digging in the Reserve. So she stopped waiting for them to go.

She's precise, polite and a little odd, and she only sounds warm when she talks about Shelly.

**Why it's different this time:** last time the player did everything right and the plant still blew up. This time there's no second boiler. If the player gets there, it works.

### How the player hears

Entering any town at stage 5, the phone rings. It's Meru.

> Meru: Is that {PLAYER}? It's Meru, from Faber. The river's gone warm.
> Meru: It's up to the second step as well, and it hasn't rained for weeks.
> Meru: Everybody's thrilled, but I'm not. That's the mountain coming down.
> Meru: Please come to the falls. There's a sage here who wants to meet you.

At the falls Haru is getting the workers off the site, and the sage by the second fall has been waiting.

> Haru: {PLAYER}! I've just seen the woman with the gauge, and she went UP.
> Haru: If the ice caps go, all of this goes with them, right down to the sea.
> Haru: I'll get everybody off the river. Please go and turn it off!

The sage has heard of the player, and says why they're the one to ask:

> Sage: So you are {PLAYER}. They speak of you in every town in Tosa.
> Sage: Seven Leaders have trusted you with a Badge. That is no small thing.
> Sage: I have been watching your Pokémon. They trust you completely.
> Sage: Nobody can be given that kind of trust. You have earned it.
> Sage: This river is cold. It has been cold since before there was a temple.
> Sage: It has always come down to us, and now somebody must go up.
> Sage: My teacher gave me this, and I would like you to have it.

The player gets **HM07, Waterfall.** They have Larry's Badge by then, which is the one it will need.

### The way up

1. **Kantu Falls.** Up the second river, from the pool by the sage: five falls to the top of the map. The bigger west river works as well.
2. **Kantu Peak.** Land at the bottom, take the steps up the middle, go up the right-hand shelves, swim one short pool, take the last steps, then walk west to the cave. It needs no change. There are **two Torrent grunts** on the top shelf, boot prints in the snow, and crates by the cave door. **The snow is going:** bare rock and puddles on the top shelves, meltwater running down the steps, and the pool up over its edge. It all freezes again at stage 6.
3. **Nothing can be missed.** Going down and coming back is always possible. The cave's first room is the way out.

The grunts don't all know what they're guarding:

> Grunt: She said to bring a coat. Now she says to bring a boat!
> Grunt: When the ice goes, it all goes. The site, the wells and the road.
> Grunt: I asked where WE should stand. She said that I should stand higher.

If somebody gets a Pokémon with Waterfall another way, they can climb up early, after Larry's Badge. Before stage 5 the cave is just its first room, with a wall of ice at the back.

### Growing the cave

Today `KantuCave` is one room, 19 x 16, with a patch of ice and some rocks. I'd keep it as the first room and add three, all blue ice to match it.

| Room | Size | What's in it |
|---|---|---|
| `KantuCave` (as now) | 19 x 16 | The way in. A heater's cable runs along the floor and out through a gap melted in the back wall |
| **The Galleries** | 27 x 33 | Sliding ice, two grunts, and the first heater, which teaches the rule of the next room. Two items |
| **The Melt Hall** | 35 x 33 | The puzzle. Four heaters, four pools, two grunts, one item |
| **The Spring** | 23 x 26 | Where the river starts, right under the ice caps. Cracks in the ceiling, water pouring down the walls, and the lake up over its shore. Courtney, on a shelf of ice over the water |

**The puzzle.** Each heater does two things: it keeps one pool warm, and it stops one curtain of icicles from forming.

- **On:** the pool is too hot for any Pokémon to swim in, and the passage is open.
- **Off:** the pool is ice, so you can slide across it, but icicles close the passage.

So each heater opens one way and closes another. The way on is across a warm stream, which freezes only when all four are off.

**Proved** by `dev_scripts/water_plant/melt_hall.py --check`, square by square, with the sliding, the grunts and the items counted. The shortest answer is eight switches. From every position you can reach, the hall can still be solved, and you can still get back out. Run it again after moving anything.

Two things changed from the first draft when I drew it. A warm pool can't be swum, because if it could, there'd be no reason to shut a heater. And there's no thin ice, because that would need a fifth map to fall into, and it's Frigo Cave's trick.

**Already there to build it from:**

| Need | From |
|---|---|
| Walls, floor, ice | `gTileset_Cave`, as the room uses now |
| Sliding ice, icicles | `gTileset_FrigoCave` and `src/field_tiksi.c`, from Tiksi's Frigo Cave |
| Freezing and thawing a patch from a switch | The coolant console in `ColdStorageTest`. That's a test map, but the script works |
| Crates and drums | Changu Cargo |
| Red light, then blue | The Desalination Plant's planned palette function |
| The heater | **Probably new.** I'd look first at the old hideout's small boiler, which the Desalination Plant has drawn already |

It should look different from Frigo Cave. That one is frozen and still. This one drips: puddles, steam, and a lower sound. The water gets deeper from room to room, so the player can see what's coming.

### The scene

The Spring is lit red by the last heater. Courtney has her back to the player, and she's reading a gauge.

> Courtney: You are late, but I allowed for that.
> Courtney: This ice is older than every town in Tosa, and today it melts.
> Courtney: It will all go down at once, and it will take the site with it.
> Courtney: It will take the wells, and the roads, and everybody on them.
> Courtney: The Pokémon were here first. I am only giving them the room back.
> Courtney: Shelly calls it clearing the coast, and I promised her my half.

The player can't answer, so she does it for them:

> Courtney: You are wondering why I would do all this for Shelly.
> Courtney: Team Magma was defeated years ago, and the others went home.
> Courtney: I had no home to go to. I found a boiler, and I looked after it.
> Courtney: Shelly had been my enemy for years, and she came and found me.
> Courtney: She brought me soup. Then she asked me to come to Tosa with her.

One more line, which depends on whether Shelly has walked out of the Juran casino yet. That part of the game can be done before or after this:

| Shelly | What Courtney says |
|---|---|
| Still in Torrent | Courtney: She still rings me every night to ask if I have eaten. |
| Has left Torrent | Courtney: She has left the team now. I told her I had one thing to finish. |

> Courtney: You have turned off five of my heaters. You may try for the sixth.

**The battle.** Single, with no partner: Haru was beside the player last time, and this is the player's own.

| Pokémon | Level | Why |
|---|---|---|
| Torkoal, Drought | 45 | Harsh sun inside an ice cave, which weakens the player's Water moves |
| Weezing, Levitate | 45 | From the first battle |
| Houndoom, Flash Fire | 46 | From the first battle |
| Coalossal, Steam Engine | 46 | She works with boilers. Hit it with water and it speeds up |
| Camerupt, Solid Rock | 47 | Her strongest, as before |

- **The levels** sit between Larry (44 to 46) and Matt (47 to 49).
- **The four cave grunts and two outside** have Lv. 43 to 45.
- All five abilities are ones the species can have, which matters because an illegal one crashes the battle.

**Beaten:**

> Courtney: That was not in the plan.

Meru has come in behind the player, and asks what nobody has asked her:

> Meru: There are Lotad in those pools, and Marill. Where do they go?
> Courtney: They float.
> Meru: They float down a cliff?
> Courtney: I did not have a column for that. I should have had a column.

The player shuts the last heater. The red light goes out, the room turns blue, and the dripping stops.

> Courtney: You are looking for a second boiler, but there isn't one this time.
> Courtney: I kept this gauge from the sea plant. I was going to show Shelly.
> Courtney: Please tell her that I kept my promise for as long as I could.

That answers her last line at the plant, "The gauge is in my pocket". It's only text: there's no item.

### What happens to her

**She's arrested,** which is the owner's decision, and by stage 7 she has been let go (see "Courtney says goodbye"). The rest is a suggestion. Meru has climbed the outside of the mountain with two Rangers. Meru spars with wild Rock types up there, so it fits.

> Meru: It's cold up here, isn't it? You can warm up by walking.
> Courtney: May I stay for one minute? I would like to see it reach zero.

Then she tells the player where Matt is. She has no reason to protect Matt, who never did for her what Shelly did. Her lines are in "Marlin Co. moves to the Industrial Park".

- **It feels like a win.** She got away last time.
- **It fits Tiksi.** Nobody there mentions her. The people who used to be in Torrent say Matt is locked up and Shelly has gone straight, and Matt's second in command is Brine.

### Shelly's side of it

It only works if Shelly feels the same. These are lines for scenes that belong to other plans, so they're suggestions to pass on:

| Where | Line |
|---|---|
| The Power Plant, Shelly beaten (not built yet) | Shelly: My friend's at the other plant, and she's never been late in her life. |
| The Juran casino, if Courtney has been arrested | SHELLY: I brought Courtney to Tosa. I should have taken her home, too. |
| The Juran casino, if she hasn't, and the player has met her | SHELLY: I asked Courtney to come too. She says she has one thing to finish. |
| The Juran casino, once the visitor centre is open | SHELLY: Courtney rang me from the road. She'd eaten, and she told me what. |

The second line still works: it's only heard between the arrest and the centre opening, which is when she's in a cell. Shelly's scene in the casino hasn't got any of these lines yet.

### Afterwards

- **Kantu Falls:** the water is freezing again, and the boy is furious.
- **The rally.** Nobody wants a plant under that mountain any more, and nobody wants the Reserve dug up either. Every town talks about rebuilding by the sea, and about what else they could look after. One board at the site says it plainly:

> Works stopped permanently. / - Tosa Water Board

- **The cave** stays open, with the heaters cold and everything frozen. Wild Pokémon appear there and on the Peak. Neither has any today.
- **The sage** has a Never-Melt Ice for the player.

## The visitor centre

The owner's decision, 17 December 2026: the half-built site at Kantu Falls is turned into a visitor centre for the Reserve, full of children, parents and Trainers, with Rangers explaining small displays of places in Tosa. How it's done is a suggestion. It's phase W6c, and it opens at stage 7.

### Outside

**Being redrawn.** Sheet 17 has three versions on the pump house's own footprint, made by `centre_out.py`: A, one big thatched roof with a gable over the doors; B, a garden on the roof and glass below; C, a thatched hall between two garden wings. All three have a veranda, two ponds with a boardwalk between them, and a plank bridge over the stream. Until one's picked, the game has the older outside described here.

The pump house gets its roof, a thatched timber front and green doors. **The two filter beds become ponds,** with reeds, lilies and wild Lotad and Marill in them. The pipe from the pool has gone, and the stream runs there instead.

### Inside

One room, 21 x 16. It's built from the museum tiles already in the game, with green floors and trim, and plants in and round the cases, as the owner asked. Signs and panels use the invented script.

Five model habitats, each a real place with Pokémon that live there in the game's own tables:

| Model | Place | Pokémon | What the Ranger says |
|---|---|---|---|
| **In the middle, the biggest** | Kantu Falls and the Reserve's ponds | Marill, Psyduck, Lotad | Lotad carry smaller Pokémon across the pond. If the pond shrinks, nobody crosses. |
| **The marsh** | Moongrove Marsh | Wooper, Goomy, Croagunk | A marsh holds on to the rain, so Moongrove doesn't flood. It asks for nothing. |
| **The grassland** | The East Reserve | Phanpy, Girafarig, Doduo | Phanpy dig for water in the dry months, and everybody else drinks after them. |
| **The reef** | The sea by Corral City | Corsola, Luvdisc, Mantine | Corsola only grow where the sea is clean. If you see one, we're doing well. |
| **The cave** | Mt. Batok | Aron, Geodude, Zubat | Aron eat iron, so please take your cans home. They can't tell which are ours. |

**Who's there:** a Ranger at each model, six or seven children, three or four parents, two Trainers, the Water Board's clerk on the front desk, and Courtney, once.

> Clerk: It's you! There's nothing to sign this time. You just walk in.
> Girl: Mum, that one's WATCHING us! Can we stay until it blinks?
> Dad: We only came in for the toilet. That was three hours ago.
> Boy: I'm going to be a Ranger, or a Lotad. I haven't decided yet.
> Trainer: I've caught one of these, and I never once asked what it eats.
> Ranger: You don't have to keep away. You only have to notice them.

**The wall of names** is the petition, framed. The player can look for their own line:

| Signed | What it says |
|---|---|
| For | Your name is on page nine, under "for". There's still a blot beside it. |
| Against | Your name is on page nine, under "against". Somebody has drawn a Lotad beside it. |
| Not at all | There's an empty line on page nine. It's about the right length for your name. |

### Courtney says goodbye

She's in front of the model of the falls, in ordinary clothes, reading every label. Matt has been beaten by then, so she can mention it.

> Courtney: You are early. I did not allow for that.
> Courtney: They let me go. The Rangers spoke up for me. I did not plan for that.
> Courtney: I showed them where to put the water, so that nobody has to dig.
> Courtney: I used to think that a place was only safe with nobody in it.
> Courtney: That boy has been talking to a model Lotad for ten minutes.
> Courtney: He will never build on a pond. No flood could have done that.
> Courtney: Shelly still rings every night to ask. Now I tell her what I had.
> Courtney: Matt has gone, and for once nobody needs me to be on time.
> Courtney: So I am going for a walk. I would like to see it all for myself.
> Courtney: Goodbye, {PLAYER}. Thank you for being in the way.

She walks out, and she's gone for good. On the model's rail she leaves **the gauge** from the sea plant, reading zero. It's only something to look at.

## Marlin Co. moves to the Industrial Park

The owner's decision, 17 December 2026. Everything below about how it's done is a suggestion.

### Why it fits

- **The map is already in the game** (`IndustrialPark`, 34 x 28), south of Route 308. It has four warehouses, with no doors and nothing inside.
- **The hint is there too.** A woman says: "Half these units belong to companies nobody's ever heard of. Funny that." She stands right below Unit 2.
- **It's close to Torrent's other base.** On the region map there's one empty square between it and Changu Airport.

### Unit 2

Marlin Co. is **Unit 2**, the south-west one, on the airport's side. Its sign says "No entry" today.

1. **From the start of the game** the name is on the sign and the door is shut. Anybody who walks down from Route 308 can read it.
2. **At stage 1** the rep in Changu hands out the address.
3. **When Courtney is arrested** she sends the player there, and Unit 2 is open.
4. **Inside** is one room: an ordinary shipping warehouse, stacked with water for sale. Two grunts are packing up in a hurry.
5. **On the desk** are the papers for a ship, anchored off Wavebreak Town. That's where Matt is.

It's a short stop, not a dungeon. There's no hatch and no tunnel.

### What people say there

| Who | Before | Stages 1 to 6 | Stage 7 |
|---|---|---|---|
| Unit 2's sign | UNIT 2: MARLIN CO. SHIPPING / Authorised personnel only. | The same | UNIT 2 / Closed by order of the police. |
| Port worker by Unit 1 | Marlin Co. keeps odd hours. Its trucks come at night with the lights off. | Marlin Co.'s never been busier. The water goes out and the money comes in. | The police are all over Unit 2, and I'd only just learned their names. |
| Woman by Unit 2 | Her line about companies nobody's heard of, as now | Everyone's heard of Marlin Co. now. I liked it better before. | I said it was funny, didn't I? Nobody ever listens. |
| A boy (new) | I peeked inside Unit 2! A man in a blue bandana told me to scram! | They've got a hundred crates in there, and they're ALL water! | The police carried out every single crate! I counted them ALL! |

"Hard hats on past this point" goes to the third worker, by the square. The line about forklifts goes.

Courtney, as she's led away:

> Courtney: Matt is on a ship. The papers are in Unit 2, at the Industrial Park.
> Courtney: I don't mind telling you. Matt has never once brought me soup.

### What changes in Inka City

The Desalination Plant's session owns `InkaCity`, `InkaCity_House3` and `InkaCity_ColdStore`, and has written new lines for them on its own branch. **So these changes are its to make.** The road works stay exactly where they are, and just lose the company's name.

| Where | Now | Instead |
|---|---|---|
| Warehouse sign, (36, 13) | MARLIN CO. SHIPPING / Authorised personnel only. | INKA LORRY DEPOT / Keep the gates clear. |
| Second port worker, before | Marlin Co.? Shipping company. Keeps odd hours... | Lorries queue from here to the seawall by six. Mind your toes. |
| Second port worker, afterwards | Marlin Co.'s bringing the water now... | The water comes by ship now. Funny how quickly the ships were ready. |
| Schoolboy, before | I tried to peek inside Marlin Co... | I asked to drive a forklift. They said when I'm taller than one. |
| First workman | Marlin Co. is laying a new water main. Road's shut. | We're laying a new water main. Road's shut. |
| Barrier | ROAD CLOSED / Marlin Co. apologises for any delay. | ROAD CLOSED / We apologise for any delay. |
| Frea, in the cold store | The road east, past Marlin Co. It had no permit... | Frea: The road east. Those road works had no permit. Go and see why. |
| House 3, before | Marlin Co. offered me a job... | I was offered a job on the road works. Good pay, no questions asked. |
| House 3, in the dark | Marlin Co. has a generator running in there... | The road works had a generator running. Who keeps one of those ready? |
| House 3, afterwards | They've asked me again about that job... | Nobody's called back about that job. I can't say I'm sorry. |

House 3 keeps its second box, "That's exactly what worried me." It's a better clue this way: it points at the road works, which really were Torrent's.

The tie to the water money isn't lost. Inka only hears that somebody had ships ready, and the name turns up in Changu, with the rep.

Nothing in Inka's map has to be redrawn. The warehouse is the same plain shed. The truck and pipes beside the street belong to the road works.

These need the same change: `desalination_plant.md`, and the Inka lines in `dev_scripts/tosa_maps/town_text.py` and `placeholders.py`, so a rerun doesn't bring the name back.

## The final Tosa encounter with Matt

### What exists

| Where | What it says |
|---|---|
| The game's scripts | **Nothing.** Matt's only battle is in Tiksi (`TRAINER_MATT_TEMPLE`, Lv. 70 to 72). No map in Tosa has Matt in it |
| `TODO.md`, the broad plot | Matt is beaten in Tosa, escapes, and flees to Tiksi with the team. The five Regis and the last battle, on Mt. Drake, belong to Tiksi |
| `TODO.md`, Inka City | Team Torrent's hidden base was there, behind Marlin Co. The owner has moved Marlin Co. to the Industrial Park |
| Under Changu Airport | Torrent's base is built, and opens after the control tower. The owner is working on the floors below |
| Changu's control tower | Matt, after the sixth Badge, so the ship is the third battle with Matt in Tosa |
| Captain Stern, after the League | A Torrent ship left Wavebreak Town at night. "Her last crossing took a full crew over" |
| `desalination_plant.md` | Matt's first battle, beside Courtney, Lv. 37 to 39 |

**So the scene itself is new.** What's fixed is how it has to end: **Matt gets away, to Tiksi, with a full crew.**

### The ship

**The owner's decision, 17 December 2026: a big ship, anchored off the coast of Wavebreak Town.** Everything below is a suggestion, including its name, the *Blue Marlin*.

**Where:** the north end of **Route 312**, the sea that joins the bottom of Wavebreak Town. All of it from x 0 to 25 and y 9 to 26 is open water, so a ship about 24 squares long fits. Nothing has to move, and no new outdoor map is needed. Anybody who surfs south from the town passes it.

**What it looks like:** a rusty water freighter, side on, very low in the water because it's full. It should be nothing like the neat ship Tycoon Choi is on at Tosa Port after the League.

| Stage | The ship |
|---|---|
| 0 | Not there |
| 1 to 5 | Anchored. The ladder is up, and somebody on deck shouts at the player to keep away |
| 6, before Unit 2 | The same |
| 6, after Unit 2 | The ladder is down. Surf to it and climb |
| 7, and after the League | Still there, held by the police. An officer lets the player aboard, so no item can be missed |

It has been filling up all through the shortage, and the towns have been paying for what's in it.

### On board

| | Room | What happens |
|---|---|---|
| 1 | **The passage and cabins** | Grunts throwing things into bags. One cabin has a chart of a coast that isn't Tosa's, with five places ringed in red. That's all anybody says about the Regis here |
| 2 | **The hold** | Water tanks, crates and empty cages. One grunt has had enough, and opens the door to the bridge |
| 3 | **The bridge** | The first mate, the last Trainer before Matt. The chance to heal |
| 4 | **The foredeck** | Matt, in heavy rain |

**No puzzle.** The Desalination Plant and the cave both have a water puzzle, and this comes straight after the second. It should be quick, loud and nearly over.

**The tanks hold water and nothing else.** No Pokémon is in a tank, here or anywhere.

**The rain** makes the deck dark at any hour, so the scene works whatever the clock says. It also suits Matt's Pelipper, whose Drizzle is already part of the Tiksi team.

### Matt

The same six as in Tiksi, over twenty levels lower: Pelipper 47, Crobat 47, Alolan Muk 48, Ferrothorn 48, Basculegion 48, Swampert 49. It comes after Courtney at 45 to 47, and before Frea at 48 to 50.

In the hold:

> Grunt: I joined Team Torrent to help Pokémon, and all I do is move cages.
> Grunt: I'm not stopping you. Matt's up on deck, and the door's open.

On the foredeck:

> Matt: You've beaten Shelly and Courtney, and you've beaten me twice.
> Matt: Do you know what's on this ship? It's only water, and everybody needs it.
> Matt: When people are thirsty, they never ask who they're buying it from.

Beaten:

> Matt: You can keep the ship, and you can keep the water. It was only money.
> Matt: I know a coast where nobody asks any questions at all.

**The escape.** A small boat has been tied up on the far side all along, with the crew already in it. Matt goes over the rail, and it's gone into the rain before the player reaches the side.

### How it leads to Tiksi

**That small boat is the one Captain Stern finds.** After the League, Stern waits on Wavebreak's dock with "this old tub", which Torrent ran "out of this dock at night". Her log shows the same course every time, and "her last crossing took a full crew over". All of that still holds, so the scene can stay as it is.

One line would help, because the player has now seen her before. Stern's "Not much, is she?" could become:

> Stern: I think you've met. This is the boat that Matt got away in.

### Afterwards

- **The water goes to the towns,** for nothing, and to Frea's pools. Inka City is where Tosa's deliveries are sorted, so she's the one who sends it out. It's free, and it's what keeps everybody going until the rebuilt plant by Inka City is up to speed. That's how the limits can end on the same day.
- **Wavebreak Town** finally gets some attention:

> Fisherman: That ship sat there for weeks. I thought it was the view.
> Old man: We had a ship, the police and the news in one day! It's like old times.

### When, and getting there

After Courtney, before Frea. **Wavebreak Town is easy to miss,** because it has no station and nothing in the story sends the player there. The way in on foot is from Telok Town, by Route 311 and the Damp Path. The ship's papers have to name the town, and Haru should offer the way there by phone.

This is big enough to need a plan of its own before it's built.

## Matt in the control tower

**The owner's decision, 17 December 2026:** the battle at the top of Changu's control tower is Matt's. Archie was only holding the place. **This is done,** on the owner's go-ahead the same day.

It comes after the sixth Badge, so it's the player's second battle with Matt: the boiler hall (37 to 39), **the tower (41 to 44)**, the ship (47 to 49), then Tiksi (70 to 72).

| Where | What changed |
|---|---|
| `ChanguAirport_Tower` | Matt's sprite and lines. It's the same sprite as the grunts', as in the boiler hall and in Tiksi |
| `TRAINER_CHANGU_TOWER_MATT` | The same Trainer slot, with Matt's team: Pelipper 41, Crobat 42, Alolan Muk 42, Basculegion 43, Swampert 44. The levels are the same as before |
| `DesalinationPlant_BoilerHall`, `MtDrake_4F` | One line each no longer mentions Archie |
| `ColdStorageTest` | Matt there too, though it's only a test map |
| `FLAG_CHANGU_TOWER_MATT_DEFEATED` | The old flag with a new name and the same number, so saves still work. The casino uses it too |
| `TiksiTemple_Hall` | **Left alone:** "Archie wanted to save the sea. I only want to own it." Archie led Team Aqua years ago in Hoenn |
| The other plans | They all say Matt now |

In the tower, with the grunts listening:

> Matt: A plane lands here every ninety seconds, and it's full of people.
> Matt: Every one of them takes something from Tosa.

Then one of two lines, because the player can get here without having been to the Desalination Plant until the Power Plant is joined to the fifth Badge:

| Before | Matt says |
|---|---|
| Already met in the boiler hall | Matt: It's you again. Somebody had to Teleport you out of our last meeting. |
| Not met yet | Matt: So you're the one Shelly keeps talking about. |

> Matt: This land belonged to the Pokémon first. I'm only giving it back.

Beaten, again with two versions of the first line ("Shelly told me you were good, and I should have listened." for a first meeting):

> Matt: That's twice now, and I'm starting to take it personally.
> Matt: Enjoy the view, {PLAYER}. This tower was never the prize.
> Matt: You'll be seeing me again, and it'll be sooner than you think.

The grunts still believe the part about giving the land back. Matt doesn't, and says so on the ship, where there's nobody left to pretend to.

## What it needs

### Maps

| Map | Change |
|---|---|
| `KantuFalls` | Done: six more layouts of the same map (stages 2 to 7), changed with `setmaplayoutindex`, as Pinestamp's festival does. Cones and barriers are single squares |
| `NorthTosaReserve` | Done: five more layouts (stages 2, 3, 4 and 6, 5, and 7) |
| `KantuPeak` | One more layout, for stage 5: bare rock, puddles and running meltwater. Grunts, crates, boot prints, wild Pokémon |
| `KantuCave` | One gap in the back wall |
| `KantuCave_Galleries`, `_MeltHall`, `_Spring` | New, in `gMapGroup_KantuPeak`, which has two maps in it. `gMapGroup_TosaRoutesAndInteriors` is full |
| The visitor centre | New, one room, 21 x 16. The group is still to be chosen, because `gMapGroup_TosaRoutesAndInteriors` is full |
| Changu, Faber, Pinestamp, Telok, Timah | A table, three or four people, and lines |
| Nine other towns | Lines only |
| `InkaCity`, `InkaCity_Gym` | The Gym Guide outside for longer, Frea's new line, two levels on everybody |
| `IndustrialPark` | A door on Unit 2, and something more like an industrial park: it has lawns and flower beds today. Tarmac, crates and lorries |
| Marlin Co.'s warehouse | New, one room, in `gMapGroup_ChanguAirport`, which has four maps in it. It starts from `ChanguAirport_Cargo` (20 x 14) |
| `Route312` | One more layout, with the ship on it, for stage 1 onwards |
| `WavebreakTown` | Lines only |
| The ship: passage and cabins, hold, bridge, foredeck | Four new maps, in `gMapGroup_Voyages`, which has five. The S.S. Tidal's three maps are Tycoon Choi's ship, so copy from them and don't change them |

With their borders, the biggest are Route 312 at 8,470 squares and Kantu Falls at 7,840. The limit is 10,240.

### Tiles

| Set | What for | New art expected |
|---|---|---|
| Copies of the Shrines set for Kantu Falls | The site, then the visitor centre | Done: four sets, because one couldn't hold every stage |
| A set for the North Reserve | Wells, and where they were | Done |
| A copy of a museum set, in green | Inside the visitor centre | The five models |
| A cave set: Frigo Cave's ice with drips and heaters | The four cave rooms | The heater, puddles, the gap in the ice |
| `gTileset_ChanguCargo`, as it is | Marlin Co.'s warehouse | Little or none. It's being redrawn in another session, so use it once that's in |
| `gTileset_InsideShip` (169 tiles drawn of 512) | Inside the ship | Water tanks, the bridge's wheel and window. The hold, crates, passage and cabins are there already |
| A set for Route 312 and the foredeck | The ship from outside, and its deck | **The biggest new piece in this plan.** Nothing in the game is a ship this size. Two passes, as usual |
| `gTileset_TosaPort`, as it is | The Industrial Park | Perhaps a door for the shed |
| `gTileset_KantuPeak` (103 tiles used of 512) | Crates and boot prints | None. The boot prints are in Tiksi's snow set |
| The petition's table | The five towns | Done. It's a sprite, so it costs no tiles |

### Flags, variables and Trainers

| | Needs | Available |
|---|---|---|
| Flags | About 27. Up to Courtney, 18: how the player signed (2), the launch seen, Waterfall given, Courtney beaten, the two presents, people to hide (5), items (6). Unit 2 and the ship, about 9: the papers, Matt, people to hide (3), items (4) | 67 on this branch, before the two plants take about 26 |
| Variables | 2: the stage, and the heaters | 33 marked `// Unused Var` in `vars.h`, and none is used anywhere. The two plants want 3 |
| Trainer slots | About 17: Courtney and six grunts, then two grunts in Unit 2, six on the ship, the first mate and Matt | 133 marked `// FREE`. The two plants want 53, which leaves 80 |
| Sprites | One: Courtney in plain clothes. Her others are part of the Desalination Plant. Meru, Hana, the Rangers, sages and workers are in the game | |
| HM | HM07 exists already. Only the sage's script is missing | |

- **Pick Trainer slots from the middle of the list,** because the Desalination Plant takes the first 21.
- **Don't use the S.S. Anne sprite for the ship.** It's FireRed-only, so it would crash the map, and at 8 squares long it isn't big.
- **Don't use `WORKER_M` or `WORKER_F`** until the Power Plant's changes are merged. On this branch they're FireRed-only and crash the map. `CONSTRUCTION_WORKER` is fine.

### Phases

Each can be tested on its own with a debug switch that sets the stage.

| | Phase | Needs first |
|---|---|---|
| W1 | **The stage counter,** the debug switch, and the water limits in every town | The Desalination Plant's flag |
| W2 | **The petition:** five tables, the launch, signing, the result | W1 |
| W3 | **Kantu Falls and the Reserve** at every stage. Built: see `water_plant_build.md` | W1, and mockups picked |
| W4 | **The way up:** Meru's call, Haru, the sage, Waterfall (and its change to the seventh Badge), the Peak's grunts. Built: see `water_plant_build.md` | W3 |
| W5 | **The cave:** the proof, then the rooms, ice, heaters and grunts. Built: see `water_plant_build.md`, with the way in from the first room (sheet 4 V2) | Mockups picked |
| W6 | **Courtney:** the scene, the battle, the arrest, and everything afterwards. Built: see `water_plant_build.md` | W4, W5, and her sprites |
| W6c | **The visitor centre,** outside and in, and Courtney's goodbye. Built: see `water_plant_build.md` | W3 and W6, and mockups picked |
| W7 | **Marlin Co. and Matt in Tosa,** with a plan of its own: Unit 2, then the ship. It shuts Frea's Gym until then, with her new levels and line. Beating Matt sets stage 7, which opens the rebuilt plant (the Desalination Plant's plan), ends the limits and opens the centre | W6, and the ship's mockups picked |
| W8 | **A play-through** from Badge 5 to the Hall of Fame | W7 |

### Mockups

In `dev_scripts/water_plant/mockups/`. Sheets 10 to 12 (the petition) are picked and in the game. Sheets 1 and 2 are the first round, where C was picked. The others wait for the owner.

1. Kantu Falls at stages 2 to 7, with look C set into the land (sheet 13).
2. The building's front in three looks (sheet 1). **C is picked.**
3. The North Reserve at stages 1 to 7, with the low pond, and the wells filled in (sheet 3).
4. The four cave rooms, and the puzzle step by step (sheets 4 to 8).
5. Courtney's room in red and in blue, with the water rising (sheet 9).
6. The Peak's top shelf, melting, with the grunts (sheet 15).
7. The visitor centre's room with its crowd, the museums it's made from, and Courtney in plain clothes (sheet 14).
8. Every new piece: before, after, and the nearest one from Emerald (sheet 16).

For W7 (`unit2.py`, `ship_out.py`, `ship_in.py`):

9. Unit 2's way in, three ways (sheet 19). **C is picked:** the shed's own shutter raised over two squares.
10. The warehouse inside Unit 2, full or half packed up, from the cargo room's pieces (sheet 21).
11. The ship on Route 312: a tanker, an old cargo ship or a container ship, and its ladder up and down (sheet 20). Route 312 gets a tileset of its own, which keeps the 16 Tosa Port pieces Wavebreak Town's edge needs at their numbers and leaves three palettes and about 470 tiles for the ship.
12. The passage, a cabin with the chart, and the hold, copied from the S.S. Tidal, as they are or worn (palettes only), with the chart, water tanks and cages drawn in a first pass (sheet 22).

13. **The owner's pick for the ship, 25 December 2026: C, the container ship, "much bigger", with only part of it on screen, and the ladder leading to a deck map of its own, which leads to the rooms inside.** Redrawn 36 squares long and 15 high on Route 312, south of the sand island on rows 19 to 33, where one rock at (17, 27) has to move (sheet 23, `ship_big.py`).
14. The deck map, 44 x 18 squares at the player's scale, with the sea as its border: containers against the far rail, a walkway along the near one, the bridge tower aft with its door, a gate across the walkway that opens after the bridge, and Matt in the bow, dry and in the rain (sheet 24). The way through: ladder, deck, tower door, passage and cabins, hold, bridge, then out past the gate to Matt. The foredeck is no longer a room of its own: it's the deck map's bow.

After four more answers from the owner on 25 December 2026, Unit 2 became a dungeon through all four warehouses, and the ship a dungeon through every part of a container ship, ending with Matt on the bridge. Their plan and sheets 22b, 25 and 26 are in `water_plant_w7.md`, which replaces "Marlin Co. moves to the Industrial Park" and "The ship" here where they differ.

## Questions for the owner

- Which outside should the visitor centre have: A, B or C on sheet 17?

The owner's answer on the second round, 17 December 2026: "Yes to all but let's give the outdoor visitor centre a nicer look it needs more finesse." That covers the centre's room (sheet 14), the melting Peak (15), Courtney's room (9), the heater puzzle (6) and Route 304's road. Sheets 4, 7 and 8 weren't asked about, so show anything in them that differs from 5, 6 and 9 first.

What I've taken for granted is below, so say if any of it is wrong.

## Assumed

- "Small towns" means Faber, Pinestamp and Telok. I added Timah City and left out Wavebreak.
- **The petition passes whatever the player signs.** The surveys, the digging and Courtney's flood all need the site to be there. `WATER_PETITION_CAN_STOP_PLANT` in the code can still change it, though the story after it would need another version.
- **Courtney is arrested on the Peak, and let go before the centre opens.** The owner decided on the arrest earlier and hasn't withdrawn it. The Rangers speak up for her, because nobody was hurt and she showed them how every heater worked.
- **The visitor centre opens at stage 7,** with the plant by Inka City and the filled-in wells, so the Reserve is whole again when the player visits.
- **She's right that the Reserve needs protecting and wrong about how,** and Tosa then protects it without her.
- The old plant's boilers stay as they are in the story so far. Only the rebuilt one works by reverse osmosis.
- The pond that stays a little lower does so even after the wells are filled in.
- Nobody is hurt, and the site isn't washed away.
- The player can always reach every other part of the game while the site is being built.
- Names such as Secretary Quek, the Galleries, the Melt Hall, the Spring and the *Blue Marlin* are drafts.

## Not confirmed

- **The Power Plant's plan** was read from the main checkout, where it isn't committed. It may change.
- **The way up** was checked by a script that follows walls, heights, water and waterfalls. Nobody has swum it in the emulator.
- **Tile counts** for the new art are guesses until there are mockups. Only the free space was measured.
- **How hard Courtney, Matt and the stronger Frea are** hasn't been tested.
- **The ship's size** on Route 312 was measured from the map. How it looks there needs a mockup.
