# Carmine's mochi, and Pecharunt

Status: **K1, opening the League, is built** and on dev (16 December 2026). **K2, Carmine's stall, is built and tested** (17 December 2026): see "K2, as built". **K3 and K4 are built and tested as well,** so this plan is finished: see "K3, as built" and "K4, as built". The story, Carmine, the Aquifer and the two-step hunt are the owner's, and so are the choices under "Decided". The numbers and dialogue are
first drafts to tune. It belongs to `pinestamp_allotments.md` and follows phase 5b, the rice terraces.

## In short

**Part 1.** The player cuts their first rice, and a traveller from Kitakami turns up to look at it. She's Carmine. She says she's a tourist. She stays, and sells mochi in Pinestamp on market days: the
player brings rice, and she pounds it into mochi that train a Pokémon's stats. Nothing else in Tosa does that cheaply, and every terrace rebuilt makes her stall bigger.

**Part 2.** The player becomes Champion. A purple mochi turns up on Carmine's stall, and she didn't make it. She admits what she's been following: **Pecharunt**, which got away from Kitakami. It's at the
Aquifer above the top terrace, in the water that feeds the rice. When the player climbs up, Okidogi, Munkidori and Fezandipiti run off across Tosa, and Pecharunt hides behind the fall at the head of the
stairs. It will only come out for the three of them, so the player has to catch all three and bring them back.

## Why it fits

- **It's one story in one place.** The terraces give the rice, the rice brings Carmine, and the water that makes the rice is what Pecharunt is after. Everything in part 1 is a clue to part 2.
- **The Aquifer already has the hiding place.** The stairs end on a landing two cells wide, and a fall two cells wide comes down right behind it. The player has walked past it since the top terrace was rebuilt.
- **The mochi already exist.** Six stat mochi and the Fresh-Start Mochi are in the item list with icons and working effects, and nothing in the game gives or sells them.
- **So do all four Pokémon.** Sprites, cries, learnsets, Pokédex entries, followers and abilities are all switched on.
- **It gives the terraces an ending.** Today they earn rice at ¥40 a bundle and nothing more.

## Carmine

From Mossui Town in Kitakami. Proud, brusque and quick to be annoyed, and far kinder than she lets on. She talks about her little brother Kieran when she forgets not to. She's a Trainer, she has money
from home, and she has never pounded mochi for a living in her life, so she's terrible at being a stallholder for about a week.

**What she hides until the player is Champion.** Pecharunt had the whole of Mossui Town eating its mochi and dancing to its tune, her included. It was beaten and got away, and she's furious about it. She
followed the purple mochi from port to port as far as Tosa, lost the trail, and then saw paddies on a hillside that looked like home. If it was going to settle anywhere, it would be here.

**She isn't a ninth neighbour.** She has no hearts, gifts or orders. The bytes that record who has been chatted to, given a gift and had a treat today hold eight people and are full, and the rockfall needs
everybody at four hearts, so a ninth would shut the path on old saves. She's a stallholder with a story.

### What she tells the player before part 2

One tale a market, in order, then they repeat. Each is a clue, and none of them says so.

| Tale | What it's really about |
|---|---|
| The Loyal Three's statues at home: "Heroes. There's a shrine and everything." A pause. "It's complicated." | The three aren't the good ones |
| An old couple and a Pokémon that only wanted to bring them presents | Pecharunt |
| Why you never accept mochi from someone you don't know | The mochi that make people dance |
| A dance everybody in Mossui knows, that nobody remembers learning | It had all of them, and her |
| "Does your spring always run that clear?" | She's checking the Aquifer |

## Part 1: how it plays out

| Step | Starts when | What happens |
|---|---|---|
| 1. The visitor | The first strip of rice has been cut, and the player next walks on to the terraces | Carmine is standing at the foot of the hill, looking up. She's rude about the walls and moved by the rice, in that order, and asks who sells the mochi. Nobody does. She decides to |
| 2. The stall | The next market day, Wednesday or Saturday, 6:00 to 20:00 | Her stall is up on the east side of the lane. She explains the swap, and gives one mochi free so that the player sees what they do |
| 3. The routine | Every market day after that | The player brings rice, picks mochi, and hears the next tale. The batch grows with each terrace |
| On other days | Always | She's on the grass at the foot of the terraces, where she watches the water and says something short |

A save that has already cut rice sees her after its next cut.

### The stall

- **Where:** above the Mart, blocks (34–36, 16–19), with Carmine at (35, 18). The owner's pick. One tree made way. On a busy market day the town never has more than 13 characters near the player, and the stall
  doesn't change that: it's 15 of the game's 16 with the player and their follower.
- **On other days** the packed-up stall that the others use goes there (`setmetatile`, `data/maps/PinestampTown/scripts.pory:439`).
- **She isn't part of the market.** She's outside Tycoon Lee's grip, the glut, stakes, the Co-op and the stamp card, and she won't buy anything else. She has an opinion about Grand Table if it's still there.
- **The harvest festival (phase 7):** she's there if she has been met, with a line of her own. Her stall stays where it is, so the festival has nothing to move.

### The boon: rice for mochi

**4 rice makes 1 mochi, of whichever stat the player picks.** No money changes hands. She makes 3 for each terrace rebuilt, every market.

| Mochi | Adds 10 EVs to | | Mochi | Adds 10 EVs to |
|---|---|---|---|---|
| Health | HP | | Genius | Sp. Attack |
| Muscle | Attack | | Clever | Sp. Defence |
| Resist | Defence | | Swift | Speed |

**Fresh-Start Mochi** clears all of a Pokémon's EVs. She sells it for ¥300, as many as the player likes.

| Terraces | Mochi a market | Rice | Rice's price at the greengrocer | Those mochi as vitamins | Markets to fully train one Pokémon |
|---|---|---|---|---|---|
| 1 | 3 | 12 | ¥480 | ¥30,000 | 17 |
| 2 | 6 | 24 | ¥960 | ¥60,000 | 9 |
| 3 | 9 | 36 | ¥1,440 | ¥90,000 | 6 |
| 4 | **12** | 48 | ¥1,920 | ¥120,000 | **5** |

A Pokémon holds 510 EVs, so 51 mochi train one completely. The only other things in the game that raise EVs on demand are vitamins at the Battle Frontier, at ¥10,000 each or for points: ¥510,000 for the
same Pokémon.

**Why it's serious, and why it doesn't break anything:**

- It can't be turned back into money. A mochi sells for ¥125, and the rice in it for ¥160, so the farm's balance stays as it is.
- It pays off at every terrace, not just the first. The last three cost ¥12,000 in all.
- Four terraces cut 128 rice every 16 in-game hours, so 48 a market leaves plenty for dumplings, flour and orders.
- The batch is the limit, so it can't be emptied in one visit. A batch that isn't collected is lost, like a missed market.
- Without the barn the store holds 30 rice, which is 7 mochi. She says so when she could have made more: one more reason to build it.

**The options that weren't picked:** mochi for ¥500 each in any number (a full set for ¥25,500 in one visit, after which the terraces don't matter), and Carmine buying rice at ¥120 (about ¥5,800 a market
more, on a farm that already earns plenty).

## Part 2: how it plays out

**It needs both** the Champion's title and all four terraces. The stairs to the Aquifer run up through the terraces, and each ruined one blocks them. A Champion with work left is told so by Carmine.

| Step | Starts when | What happens |
|---|---|---|
| 1. The purple mochi | Champion, and the player speaks to Carmine, in town or on the terraces | There's a purple mochi on her counter that she didn't make. She tells the truth. If the stairs are clear she sends the player up; if not, she says how many terraces are in the way |
| 2. The Aquifer | The player climbs past the top terrace, (24–25, 9) | Pecharunt is on the landing with the three in the channel either side. They see the player. The three scatter, and Pecharunt slips backwards through the fall |
| 3. The hunt | Straight away | Okidogi, Munkidori and Fezandipiti roam Tosa, all at once |
| 4. Back to the water | Any time | With any of the three missing from the party, something behind the fall looks past the player and stays put. The game says who's missing |
| 5. The way out | All three are in the party, and the player faces the fall | The three step out into the channel and call. Pecharunt comes out of the fall, right in front of the player, and it's furious. Battle |
| 6. Afterwards | Pecharunt is caught | Carmine says thank you, badly. Her stall stays for good |

### At the Aquifer

Everything happens on the existing `PinestampTerraces` map, at the foot of the rock. **There's no new map.**

- **The landing** is (24–25, 6–7), at the head of the stairs. The fall behind it is (24–25, 3–5).
- **The first scene** starts from two triggers on row 9, which is far enough down that all four are on the screen at once. Pecharunt is at (24, 6). The three stand in the shallow channel: Okidogi (22, 6),
  Munkidori (27, 6), Fezandipiti (29, 6). Nobody can walk in the channel, but a script can put Pokémon there and move them.
- **They leave** along the channel to the left and right, off the screen. Fezandipiti goes up over the rock.
- **The finale** needs the player on the landing. Facing the fall already runs `PinestampTerraces_EventScript_Aquifer`, since it's the only rock the player can reach, so it only needs a new branch.
  The landing only just holds the player, so the three stand in the channel again and Pecharunt fights from the foot of the fall, at (24, 5) or (25, 5).
- **Characters:** Uncle Seng or nobody, two farmers, Carmine, four Pokémon, the player and a follower: 10 of 16.

### The three on the run

| | Level | Moves it will have | To tune |
|---|---|---|---|
| Okidogi | 60 | Counter, Poison Jab, Brutal Swing, Crunch | |
| Munkidori | 60 | Poison Jab, Psychic, Sludge Wave, Nasty Plot | |
| Fezandipiti | 60 | Tail Slap, Beat Up, Swagger, Flatter | Give it one of its own attacks |

- **All three roam at once, each on its own.** They use the game's roamer rules: they change route whenever the player changes map, and run on their first turn unless something stops them.
- **Damage sticks.** HP and status carry over from one meeting to the next. The code does that already.
- **A little kinder than usual:** 1 in 2 to meet one on its route, not 1 in 4. Their catch rate is 3, so it's still a hunt.
- **Finding them:** the scene marks all four as seen (`setseenmon`), so each one's Pokédex page shows where it is now. Carmine passes on rumours too ("Something pink went over Route 305 this morning"), which are always true.
- **Knocked out:** it's back the next in-game day with full HP. Today a roamer that's knocked out is gone for good, so this is new.
- **Released or traded away before Pecharunt is caught:** if the player hasn't got it in their party, boxes or day care, speaking to Carmine sets it roaming again. After Pecharunt is caught this stops.
- **Where they go:** 17 maps of Tosa, all with wild Pokémon. Routes 302 to 305 and 307 to 310, Galangal Forest, Moongrove Marsh, and the Tosa Reserves except the first one by Tosa Port. Not water, caves,
  towns or Eon Island.

**No existing Pokémon is affected.** Nothing in the game starts a roamer today. Latias and Latios are met on Eon Island through the voyages, not on the roads.

### The party check

`checkspecies` (`src/field_specials.c:4514`) looks for each of the three in the party. Being in a box doesn't count. Being fainted, traded, nicknamed or holding something makes no difference. None of them
evolves or has other forms, so there's nothing else to trip over. A player with three free party places needs no special message: the game names whoever is missing.

### Pecharunt

- **Level 70,** the same as the voyage legendaries. The vanilla Champion tops out at 58.
- **Poison/Ghost, Poison Puppeteer** (its target is confused when Pecharunt poisons it), which already works. It has one form, so there's nothing to choose.
- **Moves:** Shadow Ball, Malignant Chain, Toxic and Nasty Plot, which is what it knows at that level. None of them can end the battle by accident.
- **It's a normal legendary battle:** any Ball, catch rate 3, `MUS_RG_VS_LEGEND`.
- **If it's knocked out, or the player runs or blacks out,** it goes back behind the fall and can be fought again the next in-game day. The three must be in the party again, but needn't be caught again.
  **Only catching it ends the story.**

## Sample dialogue

**Carmine, at the foot of the terraces:**

> "Who built this wall? …You did? Well. It's crooked."
> "…It looks like home. Don't tell anyone I said that."
> "So who sells the mochi? What do you mean, nobody? You've got all this rice, and you're putting it in *soup*?"
> "Right. Fine. I'll do it. How hard can it be?"

**At the stall, the first market:**

> "Don't say anything. This is my second mortar."
> "You bring the rice, I do the hitting. Four bundles to a mochi, and you pick what it's good for."

**When the batch is gone:** "That's the lot. My arms have stopped working. Come back next market."

**When there's another terrace to rebuild:** "If you want more, grow more. There's a terrace up there doing nothing."

**The purple mochi:**

> "I didn't make this one."
> "I'm not here on holiday. I never was. Back home, something got the whole town eating out of its hand. Me as well. We *danced*. If you laugh, I'll hit you with the mortar."
> "It's called Pecharunt. It got away, and I've been one port behind it ever since."
> "That water goes into every bowl of rice in Pinestamp. I think it's noticed."

**At the Aquifer, first time:** "The four of them were eating mochi. They've stopped."

**Afterwards:**

> "Three of them, off in three directions. Typical. They only ever work together when there's food."
> "It's behind the water, isn't it? It won't come out for me, and it won't come out for you. But it's never once managed without those three."

**Facing the fall, with one missing:** "Something behind the water looks past you, at your team. It stays where it is.\pIt's looking for Munkidori."

**Facing the fall, with all three:** "Okidogi, Munkidori and Fezandipiti step up to the water.\pSomething small and round, and very cross, comes out to meet them."

**Once it's caught:**

> "…Good. That's that, then."
> "Kieran's going to want to hear about it. He'll want to hear about *you*, which is worse."
> "I could go home now. I've got an order for Saturday, though, so."

## Opening the League

Part 2 needs the Champion's title, and until K1 nobody could win it. **Now they can.** Everything below is built.

**Two maps, one walk.** The old League town is now **Victory Village** (`PokemonLeague`, `gTileset_VictoryVillage`). The trail leaves it under the beige gate and winds uphill through the trees onto
**the summit** (`PokemonLeague_Summit`, `gTileset_LeagueSummit`), where the palace stands in raked sand. The maps join without a fade, in a stretch that only uses `gTileset_General`. Both are drawn and
installed by `dev_scripts/league_town/install.py`. **Don't run it again after editing either map in Porymap:** it writes the layouts and tilesets whole.

- **The palace:** two galleries, wide deep red-orange roofs, rain chains into four water pots, two Arcanine, mossy rocks, five sages, and the building's shade on the sand, as in Juran City.
- **The village:** an inn, a scouts' lodge and three houses, all with people in them; the practice court; stone lanterns, the fire temple's spirit houses (one in a raked garden) and two Arcanine. No markets or
  bunting, by the owner's choice. Ace Trainers, scouts from Pokétopia's Battle Park and from Paldea, Galar and Unova, tourists and Poké Fans stand about.
- **Warm-ups:** Wei, Priya and Idris ask whether you fancy warming them up for the League. Say no and nothing happens. Each battles once, at Lv 47 to 49.
- **The rules:** the guards ask for all eight badges, a beaten challenger wakes at the village's Centre, and the lobby's doors lead back to the summit.

**Tosa's Elite Four** took over the old four's places, so nothing in the save moved. The flags and map names still say Sidney, Phoebe, Glacia and Drake.
The first three rooms were rethemed to their new types on 26 December 2026 (`dev_scripts/league_town/retheme_rooms.py`): Siya's is dusk violet over stone slabs and will-o'-wisps, Fue's warm basalt over lava, Stern's riveted steel over steel plates. Mawray's keeps Drake's spikes. All five rooms have battle backgrounds of their own.

| Room | Name | Type | Levels | Team | Placeholder sprites |
|---|---|---|---|---|---|
| 1 | **Siya** | Ghost | 50–53 | Sableye, Trevenant, Golurk, Chandelure, Dusknoir | Sage Leader (the owner's choice of sprite) |
| 2 | **Fue** | Fire | 51–54 | Torkoal, Talonflame, Arcanine, Ninetales, Volcarona. No Deltas, by the owner's choice | Flannery |
| 3 | **Stern** | Steel | 52–55 | Skarmory, Dhelmise, Delta Kingler, Delta Gyarados, Mawlusc. The only one of the five with Holon's Deltas | Drake |
| 4 | **Mawray** | Dragon | 53–56 | Altaria, Dragalge, Kingdra, Goodra, Dragapult | Glacia |
| Last | **Haru**, the Champion | Mixed | 56–59 | Torpesquid, Gengar, Typhlosion, Togekiss, Metagross, Haxorus | Wally, as elsewhere in the game |

The Elite Four's types come from `TODO.md`; teams and words are first drafts. **Haru is the Champion** (the owner, 16 December 2026). The surprise battle with him at the end of Challenger's Trail is cut. Haxorus is the Axew
from Tosa Port Station, and Torpesquid is from the Cold Storage. Hoenn's rival and Professor Birch no longer walk in after the last battle.

**After the Hall of Fame,** Continue puts the player outside Professor Palm's lab in Telok Town (`HEAL_LOCATION_TELOK_TOWN_PALM_LABS`, set in `src/post_battle_event_funcs.c`). A blackout before the next
heal goes to Telok's Pokémon Centre.

**The flag** is `FLAG_SYS_GAME_CLEAR`, which the voyages and the Orchard Avenue nursery also use. The debug menu can switch it on (Flags & Vars, “Toggle Game clear”).

## How the roamers are built

The game has room for one roamer, in the middle of the main save (`ROAMER_COUNT`, `include/constants/global.h:110`; `include/global.h:1336`). Making that three would shift everything after it and break old saves.

- **Leave that one alone** and keep three more with the farm's save. One function in `src/roamer.c` hands back the right one, and the loops count to four. Three places read the save directly
  and have to use it: the repel checks in `src/wild_encounter.c:765` and `:816`, and the Pokédex's area page in `src/pokedex_area_screen.c:379`.
- **The map group.** `ROAMER_MAP_GROUP` is 0, and the list of routes is Hoenn's. Tosa's are in group 8. As it stands a roamer could never be met, and its area page would look up a map that isn't there.
- **The routes** need a new table. Each row is a map and where it can go next. Two rules come from the code: at least three different maps in a row, and at least two different starting maps.

| On | Can go to |
|---|---|
| Route 302 | 303, 307, North Reserve |
| Route 303 | 302, 304, 307 |
| Route 304 | 303, 305, Galangal Forest |
| Route 305 | 304, Galangal Forest, East Reserve |
| Route 307 | 302, 303, 308 |
| Route 308 | 307, 309, 310 |
| Route 309 | 308, East Reserve, East Reserve 2 |
| Route 310 | 309, East Reserve 2, East Reserve 3 |
| Galangal Forest | 303, 304, 305 |
| Moongrove Marsh | South Reserve 3, South Reserve 4 |
| North Reserve | 302, South Reserve 2, South Reserve 3 |
| South Reserve 2 | North Reserve, South Reserve 3 |
| South Reserve 3 | North Reserve, South Reserve 2, South Reserve 4 |
| South Reserve 4 | North Reserve, South Reserve 3, Moongrove Marsh |
| East Reserve | 305, 309, East Reserve 2 |
| East Reserve 2 | 309, 310, East Reserve, East Reserve 3 |
| East Reserve 3 | 310, East Reserve 2 |

  It follows the real roads. A copy of the movement rule was run over it for 300,000 moves: nothing got stuck, and every map was visited, from 1.6% of the time (the marsh) to 8.4% (East Reserve 2).

- **Knocked out or caught?** Both clear `active`, but only one leaves HP at 0. So "not active and no HP, after the scene at the Aquifer" means it was knocked out. No new field is needed.
- **The battle** plays the ordinary wild music today. These three should get `MUS_RG_VS_LEGEND`, as one line in `GetBattleBGM`.
- **Where they are isn't saved,** but the game shuffles them when a save is loaded, so nothing needs doing.

## What's saved

Everything goes in one new struct in `SaveBlock3`, **after the ranch's `struct Ranch`**, which itself follows `struct Allotment`. An old save reads it as "hasn't met her yet".

| What | Bytes |
|---|---|
| The three roamers, 28 each | 84 |
| How far the story has got (nothing, rice cut, met, told, seen, caught) | 1 |
| Mochi made this market | 1 |
| Tales told | 1 |
| Pecharunt knocked out today, free mochi given, and room for six more | 1 |
| **Total** | **88** |

The whole struct went in with K2, so K3 and K4 move nothing: `SaveBlock3` is at 1,132 of 1,624 bytes, which leaves 492.

- **Order matters.** The order is `struct Allotment`, `struct Ranch` (farm phase 8, on dev), then this. **Nothing goes inside or between the first two,** and neither can grow. `struct Allotment`
  has only 2 spare bits left, and the end of `struct PokemonStorage` is the ranch's herd.
- **No permanent flags or vars.** The Pokémon and Carmine are shown and hidden with temporary flags worked out on the way in, as Uncle Seng is: `FLAG_TEMP_13` to `16` on the terraces, and two in town.
- **No new items.** The spare item IDs stay spare.
- **No new maps.** Map group 8 is full, and this doesn't need it.

## What it needs from the farm's own files

K2's share of these is done.

| File | Change |
|---|---|
| `include/global.h` | The new struct, after `struct Ranch` |
| `src/allotment.c`, `Allotment_CutPaddy` | Note the first cut |
| `src/allotment.c`, `Allotment_NewDay` | A fresh batch after a market, beside `kitchenSold`; knocked-out Pokémon come back |
| `src/data/kitakami.h` | Her numbers: the rice for one mochi, and mochi per terrace |
| `data/maps/PinestampTown` | Carmine and her stall, open and packed up |
| `data/maps/PinestampTerraces` | Carmine, the four Pokémon, two triggers, and the new branch in the Aquifer's script |
| `pinestamp_allotments.md` | Who Carmine is, and what rice is now worth |

Carmine's own rules can live in a new `src/kitakami.c`, so the farm's file barely grows. After changing the town's map, run `dev_scripts/pinestamp_tileset/festival_layout.py --install`, so the festival's copy changes too.

## New art

The owner picks everything from mockups first. Supplied art is used as it is.

| Piece | Size | From |
|---|---|---|
| **Carmine, walking** | 16 × 32, 9 frames, one palette | The owner's base sprite **by misusin**, at true size 15 × 19 pixels with 15 colours or fewer, so it drops straight in. Changed to match the owner's reference: yellow headband, red under the hair, navy tracksuit, white and red shoes |
| **Mochi stall** | 3 × 4 blocks, 27 new tiles | **A, the owner's pick:** the satay grill's plank roof over a navy curtain with white mochi on it, a mortar and trays of mochi. The town's tileset has 43 tiles free. The festival's had 7, so the giant pumpkin and the ring toss, which nothing placed, were taken out and freed 53 more |
| Carmine in battle | 64 × 64 | **Only if she ever battles.** Not in this plan |

The Pokémon need nothing: all four have walking sprites already.

**Credit misusin** in `CREDITS.md` and beside the sprite's source, in the same commit that adds the sprite. Both reference images are kept with the session's notes, in `carmine_refs`.

## Build phases

| # | Phase | Size | Waits for | Done when |
|---|---|---|---|---|
| K1 | **The League opens:** palace, summit, Victory Village, Tosa's Elite Four, eight badges, where you wake up. **Built** | M | Nothing | A player with eight badges can walk from Challenger's Gate to the Hall of Fame and is Champion. One with seven is turned away |
| K2 | **Carmine and the stall:** her sprite, the scene, the swap, the tales | M | Nothing: the ranch is on dev | Rice becomes mochi, the batch follows the terraces and resets at each market, and an old save loads with the farm as it was |
| K3 | **The three on the run:** the roamer changes, Tosa's routes, coming back when knocked out | M | K2, for the save's order | All three can be met, weakened, lost, found and caught, and none can be lost for good |
| K4 | **The Aquifer:** the purple mochi, both scenes, the party check, Pecharunt | M | K3 | It plays from the Hall of Fame to catching Pecharunt, and knocking it out or running never ends it |

### K2, as built

Her sprite (look B, long hair), stall A above the Mart in both of the town's tilesets, the meeting on the terraces, the swap, five tales, the Fresh-Start Mochi for ¥300, and two debug entries ("Carmine: next
step" and "Carmine: next batch"). `dev_scripts/kitakami/install.py` put the art in: don't run it again.

**What building it settled:**

- **"How many?" starts on CANCEL,** so pressing A over and over never swaps any rice. Moving the swap to the Mart-style screen comes later.
- **The giant pumpkin and the ring toss are gone from the festival's tileset.** Both were drawn for the festival but nothing placed them. Their drawing code is still in `dev_scripts/pinestamp_tileset`.
- **The crowd:** the game holds 16 people at once. At most there are 13 townspeople in reach, plus the player and a follower. The festival reached 14, so during it the gentleman shopper stands by the pitch, at
  (14, 19). **Anybody new on the green needs counting again.**
- **At the festival** her stall stays open until midnight, like the rest.

**Tested** (17 December 2026), with dev merged in: 10 unit tests of her own, and the Allotment, Ranch and Orchard tests. In the emulator: the first cut and the meeting from both sides of the path; one, two and four
terraces; no barn; a full Bag; too little rice; three markets running, with the days and hours between; all five tales; the festival by day and by night; and a save from dev with a farm, two pairs of ranch
Pokémon and two eggs, which loaded unchanged. The owner's play-test is still to come.

### K3, as built

Okidogi, Munkidori and Fezandipiti roam 17 of Tosa's maps, as planned above. The Aquifer starts the hunt (K4), and so can the debug menu's "Carmine: next step" (to 4) or "Carmine: bring a
roamer", which brings the next of the three to the map the player's on.

**What building it settled:**

- **The Pokédex needed more than the plan said.** The game's own Pokédex has an AREA tab of its own, which keeps quiet until a Pokémon's been caught. One that's on the run now shows there anyway: the map goes
  to it, and the tray says "Right now it's at Route 305".
- **None of the three is in Tosa's own Pokédex,** and nothing in the game switched the National one on. Starting the hunt does, or they couldn't be looked up at all.
- **The Roar bug isn't one here.** The game's fix for it is already on, so a roamer that's scared off stays on the run.
- **The ranch counts too.** One that's in the party, a box, the day care or the ranch isn't lost, so Carmine only sets one roaming again when it's in none of them.

**Tested** (17 December 2026): six more unit tests, among them 60,000 moves along the routes, with nothing stuck and all 17 maps visited. In the emulator: met on Route 302, paralysed, hurt and run from, with the wounds still
there the next time; knocked out, gone for the day and back the next with full HP; all three caught with the Ball shortcut; saved, switched off and loaded in the middle; everything Carmine can say about them, at her
stall and on the terraces; and the Pokédex's AREA tab. They're Poison types, so "poison" in the list below was done with paralysis. The owner's play-test is still to come.

### K4, as built

It plays from the Hall of Fame to catching Pecharunt, all on the rice terraces. Nothing new is needed on the map but five objects and two triggers.

1. **The purple mochi.** Once the player's Champion and has had their free mochi, there's a purple one beside Carmine, on her counter or at her feet. She tells the truth, sets the Pokédex to National and says how many
   terraces are still in the way. It's drawn by `dev_scripts/kitakami/purple.py`, in three passes in `mockups/k4_1_purple_mochi.png`. V3, on a leaf, is the one in the game.
2. **At their supper.** Three steps from the top of the stairs, with all four terraces rebuilt, the player sees the four of them eating. They stop and scatter, and the hunt starts.
3. **At the water.** Face the fall with all three in the party, fainted or not, and Pecharunt comes out: Lv. 70, with Shadow Ball, Malignant Chain, Toxic and Nasty Plot. With any missing, it says who it's looking for.
4. **One go a day.** The day's go is used up before the battle starts, so running, knocking it out and blacking out all count, and it's back the next day. **Only catching it ends the story.**
5. **Afterwards** Carmine says thank you, once, and has two new lines from then on.

**What building it settled:**

- **The battle has the lake behind it,** not the floor the game would have used for the stairs.
- **Pecharunt comes out beside the player,** on the other half of the stairs, because the player's own head would hide it.
- **Every box full and a full party:** the game won't let a Ball be thrown, as anywhere else. Pecharunt's back the next day, once there's room.

**Tested** (17 December 2026): three more unit tests (19 in all). In the emulator: the truth at the stall and on the terraces, with two terraces, three and four; every mix of the three in the party; Fezandipiti and the others
fainted, and one left in a box; running, knocking out and blacking out, and nothing there for the rest of the day; caught into the party and into a box; every box full; and Carmine's lines before, during and after. Nobody has
listened to the music, and the owner's play-test is still to come.

**In the farm's order:** phases 7 to 9 are on dev. K1 to K4 are all built.

**How each is tested,** in the emulator on a copy of the game:

- **K1:** walk the whole way with a strong party from the debug menu, then again with seven badges.
- **K2:** a save from before the change; one, two and four terraces; a full bag; too little rice; two markets running; the crowd counted at the stall at noon on market day.
- **K3:** each Pokémon brought to the player's route from the debug menu. Run, poison, knock out, catch, release. A new day after each. Saving and loading in between. Every row of the table walked by a
  program thousands of times, to show that none gets stuck.
- **K4:** every mix of the three in the party, in boxes and fainted. Faint, run, black out and catch. A full party and full boxes.
- **New debug entries:** Carmine's next step, next batch, bring one of the three here, and Pecharunt back today.

The owner play-tests the lot at the end.

## Decided

By the owner, 16 December 2026:

1. The traveller is **Carmine**, from Pokémon Scarlet and Violet. Her walking sprite is based on misusin's, with credit.
2. She swaps **rice for mochi**, 4 to 1, 3 a market for each terrace.
3. She arrives after the **first rice harvest**.
4. She's **secretly on Pecharunt's trail**, and tells the truth once the player is Champion.
5. "The top of the falls" is the **Aquifer** above the rice terraces, at the foot of the rock. It isn't Kantu Falls.
6. Part 2 needs **the Champion's title and all four terraces.**
7. **Open the League.** Tosa's own Elite Four stand in it with placeholder sprites, and Haru is the Champion.

Drafts to tune: levels, moves, 1 in 2 to meet one, mochi a terrace, the stall's exact place, and all the words.

## Assumptions

The owner asked for the rest to be built without waiting (17 December 2026), so these were chosen for them. **Each is easy to change.**

| Phase | What was assumed |
|---|---|
| K3 | Fezandipiti's "attack of its own" is **Cross Poison**, in place of Swagger |
| K3 | **The National Pokédex comes on** when the hunt starts. Nothing else in the game gives it |
| K3 | **Carmine stops telling tales** once she's told the truth. Rumours, and later thanks, take their place |
| K3 | A rumour names the place, not the reserve's number: the map calls several of them "South Tosa Reserve" |
| K3 | The three get the legendary music, and so would any other roamer added later |
| K4 | Carmine only tells the truth after the player's first free mochi, and never on the day they meet |
| K4 | **The National Pokédex comes from Carmine** when she tells the truth, so the hunt no longer needs to switch it on by itself |
| K4 | The purple mochi is V3, on a leaf: it's the only one that shows against both her counter and the grass |
| K4 | Pecharunt is Lv. 70, as hard to catch as it is anywhere else, and healthy again at each new go |
| K4 | **Running away counts as the day's go,** like knocking it out |
| K4 | After it's caught she stays in Pinestamp and goes on making mochi |

## Left for later

- **Sprites of their own** for the Elite Four and Haru.
- **Nobody gives the player Waterfall.** Surf and Dive can be had, but HM07 can't, so Kantu Peak can't be reached without the debug menu. This plan no longer needs it.
- **Carmine as a Trainer.** A battle with her after Pecharunt would suit her. It needs a battle sprite and a team.
- **Kieran,** who'd want to see for himself.
