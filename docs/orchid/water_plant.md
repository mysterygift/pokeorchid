# The water plant at Kantu Falls

A plan (written 17 December 2026). Nothing here is in the game, and no mockups are drawn yet. It picks up where `desalination_plant.md` ends, with the plant by Inka City a crater for good. It covers the water limits, the petition, the new plant, and Courtney's return on Kantu Peak. It ends with an outline of the last Tosa encounter with Matt, on a ship off Wavebreak Town.

## In short

1. Tosa has no water plant, so every town is rationed, and Marlin Co. sells water by the shipload.
2. Officials set up tables in Changu City and the small towns. They want to dig for water in the North Tosa Reserve and build a new plant at Kantu Falls. People disagree, for good reasons. The player can sign for or against.
3. It's approved. The site grows each time the player passes, and the Reserve gets its wells.
4. After the seventh Badge, the river at Kantu Falls runs warm. Courtney is in the cave on Kantu Peak, melting the ice above the plant. The player climbs up and stops her.
5. The plant is finished. The player follows Marlin Co.'s papers to a big ship off Wavebreak Town, and beats Matt there. Matt gets away to Tiksi.
6. Only then does Frea open Inka City's Gym. Her Badge is the eighth, and the League is next.

## The owner's decisions

All from 17 December 2026.

- The Desalination Plant stays a ruin, and its loss starts this story.
- **Water limits** are severe, all over the region.
- **Government officials** go round **Changu and small towns**, petitioning for approval to dig for **aquifers in the North Tosa Reserve**.
- They also propose **a new water plant near Kantu Falls**.
- **It divides the locals.**
- The site is **under construction until just before the player beats the Elite Four**.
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
| **5. The warm river** | The next town after stage 4 | Finished outside, with the cones still there. **The water is warm** | Pumps tested. The scientist is worried | A phone call: go to the falls |
| **6. Courtney beaten** | `FLAG_KANTU_COURTNEY_DEFEATED` (new) | Cones gone. "Opening soon" | Quiet | "Did you hear about the Peak?" |
| **7. Open** | Matt beaten on the ship | Doors open, windows lit | As in 6 | The limits end. **Inka City's Gym opens** |
| The eighth Badge | `FLAG_BADGE08_GET` | As in 7 | As in 7 | On to the League |
| After the League | `FLAG_SYS_GAME_CLEAR` | As in 7 | As in 7 | Stern's call about Tiksi, as already built |

The plant is under construction up to stage 6 and opens at 7. Only Frea is left between that and the League, so it fits the owner's "until just before you beat the elite four".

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

**What this makes compulsory.** The League now needs the Power Plant, the Desalination Plant, Matt in the control tower, Courtney, and Matt on the ship. Today it only needs the Badges. I checked the order with a script: nothing in it waits for something that comes later. W8 plays it through.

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

**The vote passes either way,** because the owner's story needs the plant. The player's answer still counts:

- **What people say.** Those on the same side remember it. Those on the other side are polite about it, mostly.
- **What they're given afterwards.** One present of the same worth from either side: from Quek, or from the Rangers.
- **The plaque.** When the plant opens, a plaque names those who spoke up, for and against, and the player is on it.

**The objectors win something too.** The Board wanted five wells and gets three. The temple island, the pools and the bathing days stay as they are. So nobody's argument was pointless, whichever one the player agreed with.

### Both sides

| | For | Against |
|---|---|---|
| **Water limits** | Two hours of tap water a day can't go on | Then mend the leaks and fine the hotels first |
| **The Reserve** | Three wells in a very big wood | Palm's work in the game is about exactly this: each small piece taken seemed harmless |
| **Faber Town** | It's the last town to get water, because it's all uphill | The falls are where they bathe once or twice a year |
| **Farmers** | Crops are dying now | Wells nearby could lower everybody's springs |
| **Money** | Ships are dearer every week | Who gets paid to build it? |
| **Trust** | The sea plant was attacked. This one is inland | "Safe" is what they said about the last one |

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

Inka City's lines belong to the Desalination Plant. **It will need one more set for after the new plant opens,** because its "afterwards" lines have the taps on for two hours a day and the water coming by ship.

| Town | Stages 1 to 6 | Stage 7, the plant is open |
|---|---|---|
| Telok Town | A-ma says hide and seek is fine, but water fights are not. | We're having a water fight, and A-ma started it! |
| Tosa Port | Two water ships came in this morning. They're charging by the bucket. | There are no water ships today. It's just the fruit from Hoenn. |
| Moongrove City | I've got water up to my knees, and I can't drink a drop of it. | The tap's running! I'd forgotten that water doesn't taste of mud. |
| Timah City | The garden sprinklers are off. The Roselia are sulking. | Hana's planting again. She started at five this morning. |
| Faber Town | We're the last on the pipe. By the time it gets here, it's a drip. | We're the first town on the new pipe! Who'd have thought it? |
| Pinestamp Town | I water at midnight, with the washing-up. Don't tell anyone. | The beans have never looked better, and neither have I. |
| Changu City | We must synergise, innovate, and flush only when necessary! | Our office has its water cooler back. Morale is up nine per cent. |
| Bura City | You'll get a paper plate. There's no water for the washing-up, lah. | We've got real plates again, and the extra soup is free! |
| Juran City | The hotel still washes its steps every day. It buys from Marlin Co. | The hotel's steps are spotless. Mine are too, now. Come and look! |
| Corral City | I only get two minutes in the shower! I've still got half the beach on me. | I had a shower for a whole HOUR. Don't tell Marina. |
| Senoko City | We've all the power you like, and there's not a drop to pump with it. | We've got forty-one turbines, and one's just for the pumps at Kantu. |
| Wavebreak Town | Nobody came here with a petition, but then nobody ever does. | It rained all week here. We were never short, you know. |
| Challenger Gate | The café's only doing kopi-o, and you only get half a cup. | The cups are full again, so I've no excuse not to walk the Trail. |
| Victory Village | The jars by the palace have been full all along. The sages share. | The sages have gone back to only raking. They seem relieved. |

"Forty-one" follows the boy in the Power Plant plan, and the jars follow the sage on the League's summit.

The Pokémon Centres heal as normal. The farm's crops and the rice terraces don't change, because nobody should lose a harvest to a story.

## Kantu Falls

The map is `KantuFalls`, 65 x 84. The site goes on **the east lawn**, the big empty field between the second fall and Route 304.

**Kept clear, so nobody is ever stuck:**

- the strip under the cliff, y 40 to 43. Route 304's road comes in at y 40 and 41, and it's the way to the stairs at (53, 38);
- the west side of the lawn, x 41 to 43, which is the way up from the footbridge at (37, 58);
- everything from y 56 down;
- the last seven columns, x 58 to 64. Route 304 shows those before the map changes, so they can only use General's tiles and have to look the same at every stage.

That leaves about **14 x 11 squares,** x 44 to 57 and y 45 to 55. One building fills it and faces south. Two benches have to move.

| Stage | What's there | Existing tiles that could show it |
|---|---|---|
| 1 | A second board | The information stand's own sign |
| 2 | Cones, barriers, pegs | Changu Airport: "cone and barrier, grass". Pinestamp's plot markers |
| 3 | Bare earth, crates, pallets, a lorry, four workers | General's sand. Cargo: big crate, loaded pallet. The truck and `CONSTRUCTION_WORKER` are sprites already |
| 4 | Walls without a roof, and a pipe from the pool at (44 to 48, 39 to 41) | The Desalination Plant's outdoor pipes, once they're installed. The unfinished walls would be new |
| 5 and 6 | The building finished, windows dark | See below |
| 7 | Windows lit, door open, plaque, cones gone | The same, with lit windows |

**The building.** I looked at these, from drawings and prefabs only:

| Set | Verdict |
|---|---|
| Tosa Port's cold warehouse (blue and white) | First choice. Clean, civic and clearly about water. The old plant's intake wing uses it too, so people will see it's the replacement |
| Changu Airport's sheds and control tower | Parts only. They're the front of the old plant, and this shouldn't look like the same building |
| The waterfall temple's blue tiled roof, already on this map | Worth trying on the entrance alone, so it belongs beside the falls and looks Chinese |
| The Power Plant's tanks and pipes | Pipes maybe. The tanks look industrial, and people were promised something discreet |
| `gTileset_ChanguBase` holding tanks | Not allowed |

**Tiles:** the map uses 215 of the 486 tiles in `gTileset_TosaReserveShrines`, and it's the only map on that set. Dropping the pieces it doesn't use leaves nearly 300 of 512 free. It uses two of the seven palettes a map's second set can have.

**Who changes**

| Person | Now | Suggested |
|---|---|---|
| Boy by the water | Brrr! The water's freezing… but I feel ten years younger! | Stage 5: **It's WARM! It's never been warm! This is the best day ever!** |
| Old woman | People of Faber come once or twice a year | Stage 3: They promised not to touch the pools. I come and count them. |
| Sage by the second fall, (49, 39) | Has no script | Gives Waterfall at stage 5 |
| Expert at the temple, (16, 56) | Has no script | Stage 4: The temple was here first. So was the water. We'll all have to share. |
| Hiker, swimmers, the other sage | Have no script | One line each, for and against |

The warm water is the clue. It's the best thing that has ever happened to the bathers, and it's the start of a flood.

## The North Tosa Reserve

The map is `NorthTosaReserve`, 40 x 100, south of Timah City. It opens with Badges 1 to 3, so every player can already get in. It has three ponds beside the path, which makes three wells easy to place: one near each.

| Stage | What changes | Existing tiles that could show it |
|---|---|---|
| 1 | Two officials. The sign by the path gets a notice | People only |
| 2 | Pegs and barriers at three spots | Cone and barrier, plot markers |
| 3 | Bare earth, a lorry, a worker at each. **The south pond (22 to 27, 48 to 53) is one ring smaller,** with a sandy edge | General's sand and pond edges |
| 4 to 7 | Three small fenced well houses with hand pumps | Pinestamp's allotments: tool shed, fence, hand pump. Vents from Changu Cargo |

- **The pond stays a little lower for good** as the owner agreed. It's the cost people warned about, and it's small and real.
- **The two people there now** tell that story. The Ranger at (15, 46) watches the Pokémon move. Palm's scientist at (20, 46) is already counting them, and now has a reason to.

> Ranger: The Surskit have moved to the middle pond. They didn't sign anything.
> Scientist: The pond's down by a hand, and they said it would be a finger.

**Tiles:** the Reserve's own set is nearly full (471 of 512), and nine maps share it. This one only uses 50 of those tiles, so it can have a small set of its own. The well houses must stay out of the first and last seven rows. `SouthTosaReserve3` shows the bottom ones, and they're all General trees today.

**Pokémon:** I wouldn't change the wild list.

## Courtney on Kantu Peak

### What she's doing

The river that fills the falls starts under the ice on Kantu Peak. Courtney has put **six heaters** in the cave. When the ice goes, it all comes down at once: over the falls, through the new plant, and into the pools.

It's the trick from the Desalination Plant again. There she let a boiler overheat, and here she's warming a glacier. She's good at this, she works alone, and she's always on schedule.

**Why:** she's doing it for Shelly.

- **Years ago,** Shelly was in Team Aqua and Courtney was in Team Magma, and each spent most of her time spoiling the other's plans. Then Team Magma was defeated. Everybody in it went home, and Courtney had nowhere to go.
- **Shelly went to find her.** Courtney was minding a boiler in a factory and not eating properly. Shelly brought her soup, told her she was wasted there, and asked her to come to Tosa.
- **So Courtney doesn't work for Matt, or for the sea, or for money.** She works for the one person who came looking for her.
- **Both plants were Shelly's plan:** she calls it "clearing the coast" in the Power Plant. If the lights and the taps stop, people leave. Shelly's half failed, because the player stopped her. Courtney promised to finish her own half, and a new water plant undoes it. So here she is.

She's precise, polite and a little odd, and she only sounds warm when she talks about Shelly.

**Why it's different this time:** last time the player did everything right and the plant still blew up. This time there's no second boiler. If the player gets there, it works.

### How the player hears

Entering any town at stage 5, the phone rings. It's Meru.

> Meru: Is that {PLAYER}? It's Meru, from Faber. The river's gone warm.
> Meru: Everybody's thrilled, but I'm not. Snow melts from the top.
> Meru: Please come to the falls. There's a sage here who wants to meet you.

At the falls Haru is getting the workers off the site, and the sage by the second fall has been waiting.

> Haru: {PLAYER}! I've just seen the woman with the gauge, and she went UP.
> Haru: I'll clear the site. If that ice comes down, it'll land on nobody.

The sage has heard of the player, and says why they're the one to ask:

> Sage: So you are {PLAYER}. They speak of you in every town in Tosa.
> Sage: Seven Leaders have trusted you with a Badge. That is no small thing.
> Sage: I have been watching your Pokémon. They trust you completely.
> Sage: Nobody can be given that kind of trust. You have earned it.
> Sage: The river has always come down to us, and now somebody must go up.
> Sage: My teacher gave me this, and I would like you to have it.

The player gets **HM07, Waterfall.** They have Larry's Badge by then, which is the one it will need.

### The way up

1. **Kantu Falls.** Up the second river, from the pool by the sage: five falls to the top of the map. The bigger west river works as well.
2. **Kantu Peak.** Land at the bottom, take the steps up the middle, go up the right-hand shelves, swim one short pool, take the last steps, then walk west to the cave. It needs no change. There are **two Torrent grunts** on the top shelf, boot prints in the snow, and crates by the cave door.
3. **Nothing can be missed.** Going down and coming back is always possible. The cave's first room is the way out.

If somebody gets a Pokémon with Waterfall another way, they can climb up early, after Larry's Badge. Before stage 5 the cave is just its first room, with a wall of ice at the back.

### Growing the cave

Today `KantuCave` is one room, 19 x 16, with a patch of ice and some rocks. I'd keep it as the first room and add three, all blue ice to match it.

| Room | Size | What's in it |
|---|---|---|
| `KantuCave` (as now) | 19 x 16 | The way in. A heater's cable runs along the floor and out through a gap melted in the back wall |
| **The Galleries** | 27 x 33 | Sliding ice, two grunts, and the first heater, which teaches the rule of the next room. Two items |
| **The Melt Hall** | 35 x 33 | The puzzle. Four heaters, four pools, two grunts, one item |
| **The Spring** | 23 x 26 | Where the river starts. Courtney, on a shelf of ice over the water |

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

It should look different from Frigo Cave. That one is frozen and still. This one drips: puddles, steam, and a lower sound.

### The scene

The Spring is lit red by the last heater. Courtney has her back to the player, and she's reading a gauge.

> Courtney: You are late, but I allowed for that.
> Courtney: The ice is above us, and your new plant is right below it.
> Courtney: Both plants were Shelly's idea. She calls it clearing the coast.
> Courtney: You stopped her half. I promised her that I would finish mine.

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

The player shuts the last heater. The red light goes out, the room turns blue, and the dripping stops.

> Courtney: You are looking for a second boiler, but there isn't one this time.
> Courtney: I kept this gauge from the sea plant. I was going to show Shelly.
> Courtney: Please tell her that I kept my promise for as long as I could.

That answers her last line at the plant, "The gauge is in my pocket". It's only text: there's no item.

### What happens to her

**She's arrested,** which is the owner's decision. The rest is a suggestion. Meru has climbed the outside of the mountain with two Rangers. Meru spars with wild Rock types up there, so it fits.

> Meru: It's cold up here, isn't it? You can warm up by walking.
> Courtney: May I stay for one minute? I would like to see it reach zero.

Then she tells the player where Matt is. She has no reason to protect Matt, who never did for her what Shelly did. Her lines are in "Marlin Co. moves to the Industrial Park".

- **It feels like a win.** She got away last time.
- **It fits Tiksi.** Nobody there mentions her. The people who used to be in Torrent say Matt is locked up and Shelly has gone straight, and Matt's second in command is Brine.
- She could still turn up later, with one line in a cell, if the owner wants more of her.

### Shelly's side of it

It only works if Shelly feels the same. These are lines for scenes that belong to other plans, so they're suggestions to pass on:

| Where | Line |
|---|---|
| The Power Plant, Shelly beaten (not built yet) | Shelly: My friend's at the other plant, and she's never been late in her life. |
| The Juran casino, if Courtney has been arrested | SHELLY: I brought Courtney to Tosa. I should have taken her home, too. |
| The Juran casino, if she hasn't, and the player has met her | SHELLY: I asked Courtney to come too. She says she has one thing to finish. |

### Afterwards

- **Kantu Falls:** the water is freezing again, and the boy is furious.
- **The cave** stays open, with the heaters cold and everything frozen. Wild Pokémon appear there and on the Peak. Neither has any today.
- **The sage** has a Never-Melt Ice for the player.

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

- **The water goes to the towns,** for nothing, and to Frea's pools. Inka City is where Tosa's deliveries are sorted, so she's the one who sends it out. It's free, and lasts until the plant is running. That's how the limits can end on the same day.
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
| `KantuFalls` | Four more layouts of the same map (stages 2, 3, 4, and 5 to 7), changed with `setmaplayoutindex`, as Pinestamp's festival does. The lit windows and the cones are single squares |
| `NorthTosaReserve` | Three more layouts (stages 2, 3 and 4 to 7) |
| `KantuPeak` | No new layout. Grunts, crates, boot prints, wild Pokémon |
| `KantuCave` | One gap in the back wall |
| `KantuCave_Galleries`, `_MeltHall`, `_Spring` | New, in `gMapGroup_KantuPeak`, which has two maps in it. `gMapGroup_TosaRoutesAndInteriors` is full |
| The water plant's lobby | Optional: one small room for stage 7, with the plaque |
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
| A copy of the Shrines set for Kantu Falls | The site and the building | Unfinished walls, the sign, perhaps the roof |
| A small set for the North Reserve | Wells | Little or none |
| A cave set: Frigo Cave's ice with drips and heaters | The four cave rooms | The heater, puddles, the gap in the ice |
| `gTileset_ChanguCargo`, as it is | Marlin Co.'s warehouse | Little or none. It's being redrawn in another session, so use it once that's in |
| `gTileset_InsideShip` (169 tiles drawn of 512) | Inside the ship | Water tanks, the bridge's wheel and window. The hold, crates, passage and cabins are there already |
| A set for Route 312 and the foredeck | The ship from outside, and its deck | **The biggest new piece in this plan.** Nothing in the game is a ship this size. Two passes, as usual |
| `gTileset_TosaPort`, as it is | The Industrial Park | Perhaps a door for the shed |
| `gTileset_KantuPeak` (103 tiles used of 512) | Crates and boot prints | None. The boot prints are in Tiksi's snow set |
| The petition table | The five towns | Perhaps none: I'd try Pinestamp's packed-up stall and the airport's counter first |

Each town has its own tileset, and several are nearly full. **If the table won't fit, make it a sprite.**

### Flags, variables and Trainers

| | Needs | Available |
|---|---|---|
| Flags | About 27. Up to Courtney, 18: how the player signed (2), the launch seen, Waterfall given, Courtney beaten, the two presents, people to hide (5), items (6). Unit 2 and the ship, about 9: the papers, Matt, people to hide (3), items (4) | 67 on this branch, before the two plants take about 26 |
| Variables | 2: the stage, and the heaters | 33 marked `// Unused Var` in `vars.h`, and none is used anywhere. The two plants want 3 |
| Trainer slots | About 17: Courtney and six grunts, then two grunts in Unit 2, six on the ship, the first mate and Matt | 133 marked `// FREE`. The two plants want 53, which leaves 80 |
| Sprites | None. Courtney's are part of the Desalination Plant. Meru, Hana, the Rangers, sages and workers are in the game | |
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
| W3 | **Kantu Falls and the Reserve** at every stage | W1, and mockups picked |
| W4 | **The way up:** Meru's call, Haru, the sage, Waterfall (and its change to the seventh Badge), the Peak's grunts | W3 |
| W5 | **The cave:** the proof, then the rooms, ice, heaters and grunts | Mockups picked |
| W6 | **Courtney:** the scene, the battle, the arrest, and everything afterwards | W4, W5, and her sprites |
| W7 | **Marlin Co. and Matt in Tosa,** with a plan of its own: Unit 2, then the ship. It also opens the plant, and shuts Frea's Gym until then, with her new levels and line. The sign and the Park's first lines can go in with W2, and the ship at anchor with W3 | W6, and the ship's mockups picked |
| W8 | **A play-through** from Badge 5 to the Hall of Fame | W7 |

### Mockups I'd make

Numbers 1 to 5 and 7 are drawn, in `dev_scripts/water_plant/mockups/`, and wait for the owner's pick. The rest come with their phases. In this order:

1. Kantu Falls at stages 2 to 7, side by side.
2. The building's front, in two or three looks.
3. The North Reserve at stages 1, 3 and 4, with the low pond.
4. The four cave rooms, and the puzzle step by step.
5. Courtney's room in red and in blue.
6. The petition in Changu, and the table in each of the other four towns.
7. The heater and anything else new, as first and second passes.
8. The Peak's top shelf with the grunts and crates.
9. The Industrial Park with Marlin Co.'s door, and its warehouse.
10. The ship on Route 312, in two or three looks, and as seen from the town's beach.
11. The ship's four rooms, with the foredeck in the rain.

## Question for the owner

Only one is left.

**Can the player's answer at the petition stop the new plant?** At the tables, an official asks the player to sign for or against digging in the Reserve and building at Kantu Falls. The plant has to be built, because Courtney's and Matt's scenes need it. So I'd say no: the vote passes whatever the player signs. Their answer only changes a few lines, which side thanks them with a present, and how they're named on the plaque when the plant opens.

Answered on 17 December: Courtney's motive, her arrest, the League, the lower pond, who gives Waterfall, B1F's door, and Archie. They're all under "The owner's decisions".

## Assumed

- "Small towns" means Faber, Pinestamp and Telok. I added Timah City and left out Wavebreak.
- Nobody is hurt, and the plant isn't damaged.
- The player can always reach every other part of the game while the site is being built.
- Names such as Secretary Quek, the Galleries, the Melt Hall, the Spring and the *Blue Marlin* are drafts.

## Not confirmed

- **No flag for this exists yet.** `FLAG_DESALINATION_PLANT_DESTROYED` and `FLAG_POWER_PLANT_SAVED` are only in plans on this branch, and so are Courtney's sprites, the palette function and the plant's pipes.
- **The Power Plant's plan** was read from the main checkout, where it isn't committed. It may change.
- **The way up** was checked by a script that follows walls, heights, water and waterfalls. Nobody has swum it in the emulator.
- **Tile counts** for the new art are guesses until there are mockups. Only the free space was measured.
- **The 14 x 11 squares** for the building come from the map as it is. Whether a building that size looks right there needs a mockup.
- **How hard Courtney, Matt and the stronger Frea are** hasn't been tested.
- **The ship's size** on Route 312 was measured from the map. How it looks there needs a mockup.
