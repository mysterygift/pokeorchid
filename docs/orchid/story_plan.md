# The story plan

The owner's decisions so far, and suggestions for what's still open. Nothing here is built unless it says so. It replaces
`palm_research.md` and follows the owner's notes of 17 December 2026: the first notes that morning, the answers that
evening, and a fuller set of answers late that night. The facts come from reading the scripts and maps on dev. Nobody has
played it through.

**Built already:** the train to Corral City (Palm rings after the Desalination Plant and rides there with you), Tiksi's
region map, one catch counting as a full Pokédex entry, and Waterfall from the sage at Kantu Falls, usable with Larry's
Badge (phase W4).

## Still open

Nothing in this plan waits for an answer now. Section 10 (Jirachi and Deoxys) was decided on 25 December, with three small
points to settle while building.

**Decided later on 18 December:** Palm's quests give a mix of A and B below: mostly new lines from people and nudges
towards side adventures round the region, and sometimes a Ranger opening a new area with different Pokémon. The League
asks for **four** of the six. Palm's aide gives Surf once **30** species are registered in the Pokédex, and one catch
registers a species (cataloguing is already gone on dev).

**Decided on 18 December:** Cut is only sold at the casino. Surf comes from one of Palm's aides in a gatehouse once you've
caught enough Pokémon. Marina gives Whirlpool, on holiday at Resort Gorgeous on Five Island. Waterfall needs a stamp.
Stern's trust is earned by finishing the Tiksi story. Deoxys isn't used in Holon.

## 1. Palm's quests

Six quests replace the 20 tasks, the points and the five ranks. Each belongs to a part of the story that's already
there. **What Palm learns is the owner's (decided late on 17 December).**

| Quest | When | What you do | What Palm learns |
|---|---|---|---|
| **Under the city** | After Hana | Catch all four Pokémon in the Railway Tunnels: Koffing, Galarian Weezing, Alolan Rattata and Toxel | Many of them stowed away on ships, or came with visitors whose Pokémon then bred with Tosa's own |
| **The quiet pond** | After Maria, once the Rangers let you in | Evolve a Poliwhirl into Politoed. Palm gives you the King's Rock | Tosa's Pokémon react to a strange energy hidden in items like the King's Rock. It needs more study, so Palm writes to his colleague Professor Elm at Johto University |
| **The warning** | After Tork | Catch the Absol seen at night on Route 309. It stands on the map, so there's no 1% hunt | Palm is worried. Absol are known as an omen of strife and disaster, so why have they come all this way from Hoenn? Then the Power Plant blows |
| **The farm** | Any time after Maria | Show Palm your first harvest, or a Pokémon born on your ranch | These Pokémon have learnt to work closely with people, and the change has made it harder for them to live in the wild |
| **Out at sea** | After Mo, with Surf | Catch all seven Pokémon you meet while surfing on Route 312 | Set beside his survey of five years ago, there are far fewer Corsola. He's very worried |
| **Let loose** | After Matt in the control tower | Catch the Galarian Stunfisk somebody has seen on the Damp Path. It stands on the map too | He can't see how it reached Tosa. It's been a banned species since it was found in Galar, unless somebody brought it in on purpose |

- **If you have no farm by the seventh Badge,** Palm rings and suggests you meet Uncle Seng, an old friend who counts
  Pokémon for the research.
- **The League:** the guard wants Palm's signature as well as eight Badges. Palm signs after **four** of the six quests (decided), at an
  evening in the lab where the findings are read out.
- **Afterwards:** the findings hang on a wall of their own in the visitor centre at Kantu Falls (the water plant session
  is keeping it free), and Palm meets you off the boat from Tiksi.
- **None can be missed.** Each stays open until it's done, even after the League.
- **Hooks for later:** Elm's reply, the Absol and the Stunfisk can each lead somewhere. The Stunfisk fits Team Torrent,
  which dumped the Pokémon it couldn't sell.

**Built: G7 (25 December).** `src/research.c`, `src/data/research_tasks.h`, `data/scripts/palm_quests.pory`. Palm rings
by himself, only out of doors and never over a scene: once when a quest opens (one nudge), and once when it's done (what
he learns, then a parcel, which goes to the PC if the Bag is full). The Rotom Phone's Research tab lists the open quests,
counts the findings out of six, and shows one step per species for the tunnels and Route 312. The fourth finding asks you
to the lab; the evening there reads out what's done and sets `FLAG_PALM_SIGNED`, which the League's door guard asks for
after the eight Badges. The Absol stands on Route 309 at night and the Stunfisk lies on the Damp Path; if either is
knocked out or you run, it's back next time. Old saves' research bits are cleared once. Choices made while building, for
the owner to check:
- **When each opens:** tunnels with Palm's first call after Hana; the pond once the Rangers let you into the North Tosa
  Reserve (the permit after Hana, Meru and Maria); the warning after Tork; the farm after Maria; the sea after Mo with
  Surf; let loose after Matt in the control tower.
- **Parcels:** tunnels a Leaf Stone, pond a Prism Scale (and the King's Rock when it opens), warning a Scope Lens, farm a
  Miracle Seed, sea a Mystic Water, let loose an Ability Capsule.
- **Nudges:** the old man in Tosa Port, the Moongrove marsh (Feebas), the Rangers' meadow (it was Pinestamp's market days
  until the meadow was built), the diver on the Pokétopia Coast Road. Place changes: the Tosa Rail worker in the tunnels (fans and clean lamps), the scientist at the North
  Reserve ponds (the Poliwag sing again).
- **The farm** counts Seng's harvest lesson or Deng's first ranch hatchling; Palm hears it by phone, not in person.
- **The Railway Tunnels' wild table:** Toxel and Galarian Weezing were 1% each; two Koffing slots became Toxel (Lv 8-10)
  and Galarian Weezing (Lv 15-17), so each is about 5%.
- **One catch per species, by Pokédex number:** a Kanto Rattata or Weezing caught anywhere counts for the tunnels.
- **Levels:** the Absol is Lv 30, the Stunfisk Lv 42.
- **The evening** is a fade and "That evening..." when you walk in, so nobody waits for the real clock.
- **Ranger corners (V2 of the mockups, 25 December; `dev_scripts/g7_palm_quests/install_corners.py`, already run).** Two
  clearings cut into existing woods, no new tiles: the frogs' hollow in the North Tosa Reserve (cells 4-15, rows 89-97, all
  six of its layouts) opens with the pond finding, and the meadow in the South Tosa Reserve (32-45, 39-47) with the farm
  finding. A Ranger stands in each gap until then and steps aside when you speak to them (or already stands aside when
  you arrive). Each corner has its own wild table, the map's next one in `wild_encounters.json`, picked by
  `PalmQuests_InCorner()` in `GetCurrentMapWildMonHeaderId`: the hollow has Shelmet and Karrablast (found nowhere else in
  Tosa), Poliwag, Politoed in the water; the meadow has released farm Pokémon, Wooloo and Dubwool, Mareep, Smoliv, Skiddo,
  Miltank. Never rerun the installer: it refuses once the woods are gone.
- **Findings wall (V2, with each Pokémon a still sprite in its own colours; `install_wall.py`).** Six pinned photo cards
  over cells 12-20 of the back wall, one for each finding heard; until then, a pin hole. The cards are tiles in the wall's
  palette, with a backdrop colour behind a window left open in the top layer; the Pokémon (Koffing, Politoed, Absol,
  Combee for the farm, Corsola, Galarian Stunfisk) are plain sprites, not objects (the room is near the limit of 16), made
  by the map's ON_RESUME. The two pot plants under the wall went. Sprite palettes: at worst 15 of 16 (all 14 people,
  the player, a follower, field effects and six photos), proven headless with every one of the 64 sets of findings.

**What they give you (decided 18 December: a mix of A and B)**

The owner: A is mostly new dialogue, or people nudging you towards side adventures round the region. B is a new area that
a Ranger opens for you, with different Pokémon in it. C is not used.

- **A. The place changes.** The tunnels get fans and clean lamps, the frogs sing again, and so on, with one useful item
  each time. Today's tasks are the only way to get a Leaf Stone or a Prism Scale before the League, so those two should be
  among the items.
- **B. Access.** Each quest opens a closed corner of the Reserve with a Pokémon found nowhere else.
- **C. A partner.** All six earn one of the two starters you didn't pick.

## 2. Moves, permits and stamps (decided)

**The idea.** Palm's aide already says that Trainers are certified at eight ranks and that very few may ride their
Pokémon. Each Badge is a rank, and the Permit gets a page of stamps. A stamp goes on whenever the player is certified for
something new, so most come from the Gym Leader who checks you. City Hall shows the page but doesn't hand out stamps.

| Move | How you get it | Where you may use it before you're certified | Certified by |
|---|---|---|---|
| **Surf** | One of Palm's aides, in a gatehouse, once **30** species are registered in your Pokédex (decided). As in FireRed and LeafGreen, the aides wait in gatehouses and reward your catches | Inside Mo's Gym, on a temporary licence | Mo, when you win his Badge |
| **Dive** | A diver at home in a house on a route near Corral City that's already open to you. "Do you love the sea?" Yes: "Then you'll love this," and the HM. No: "You'll come to love it," and the HM | Inside Marina's Gym | Marina, when you win her Badge |
| **Waterfall** | The sage at Kantu Falls, when the river turns warm (built, W4) | | Needs its own stamp (decided). Larry's, as his Badge is what lets you use it |
| **Cut** | Only bought from the casino in Juran City, once Tycoon Lee's story is over (decided: nobody else gives it) | | |
| **Strength** | A hiker partway through the second part of Mt. Batok | | |
| **Whirlpool** | A new HM, for the whirlpools round the Bronze Shrine on Sevii. **Marina,** Corral City's Gym Leader, gives it while she's on holiday at Resort Gorgeous on Five Island | | |
| **Rock Smash** | A boy on Corral City's beach who breaks rocks open with his Machop, looking for treasure (built 26 December, `FLAG_RECEIVED_HM_ROCK_SMASH`) | | Maria, when you win her Badge (the third), with her own stamp |
| **Fly** | Never given | | |
| **Flash** | Never given | | |

- **Uncle Seng stops giving Cut.** Today it's the reward for the farm's last early quest. The farm's light brush can
  still be cleared by any Pokémon that knows Cut, or by the Scyther and Scizor the farm already uses, and the quest needs
  another reward.
- **Southern Tosa's water is Routes 312 to 314** (the owner, 25 December): the sea route south of Wavebreak Town that
  runs round to the Inka Seawall. Nothing new is joined to it. Checked in G2: no land touches the edges where Wavebreak,
  the three routes and the Seawall meet, and the islands out there are cut off, so it can only be crossed by Surf. In the
  emulator, the last square of land at each end (Wavebreak (11,33), the Seawall (8,14)) won't let you on without Mo's
  Badge, and with it you Surf out onto Route 312 and Route 314. Nothing on the three routes is needed before then (one
  swimmer each and wild Pokémon), and before Mo's Gym the grass, caves and Old Rod waters hold 237 species, so 30 is
  well within reach.
- **Captain Hassan and Uncle Raj,** who hand out Surf and Dive today, were placeholders. Hassan can stay in Senoko as
  the old ferryman with no HM to give, and Raj can stay in Corral with his lines.
- **Whirlpool's item.** The item list has no free numbers, but Flash is never given, so **HM05 becomes Whirlpool.**
- **Fishing rods** have the same problem: nobody in Tosa gives one. An angler by the pond in Timah City could hand over
  the first.
- **Mt. Batok's east side stays shut until the fifth Badge** (the owner, 18 December). Roggenrola, Boldore and Gigalith
  sit in both of its entrances, the one from Faber Town (MtBatok_East_2F) and the one from Route 307 (MtBatok_East_1F),
  so before then players take the long way round. Once the player has the fifth Badge, the rock Pokémon are gone and
  that half of the mountain opens, which is where Strength's hiker waits. Both ends must be blocked, so neither side
  can be used to slip in.
  *28 December: a tunnel (`MtBatok_Tunnel`) now runs along the foot of the mountain from Faber Town to Route 307, and
  the rock Pokémon sleep inside it, in front of the doorways up to both halves. See "The road through the story".*
- Also in this phase: Mt. Drake's boulders move without Strength, as the ones in Tiksi's shrines do, and the gap that skips
  them is closed. Marina's guide checks for Mo's Badge.

**What G2 built (25 December, commit 1da68fdcd4; proven in the headless emulator, 37 checks).** No new flags or Trainer
slots: everything uses vanilla flags that mean the same thing (`FLAG_RECEIVED_HM_SURF`, `_STRENGTH`) or the bag.

- **Surf:** a new aide, one of Palm's, in Senoko City's west gatehouse (`SenokoCity_EastTosaReserve3_Gateway`). With
  fewer than 30 species registered she says how many you have; at 30 she hands over HM03 and tells you Mo certifies
  it. Captain Hassan keeps his Power Plant and ferry lines and gives nothing.
- **Temporary licences** (`src/field_move.c`): Surf works in Mo's Gym without his Badge, and Dive works in Marina's
  Gym and its underwater floor without hers. Dive now needs **Marina's** Badge (the sixth) everywhere else; it was
  Mo's before. Mo's Gym has no water, so his licence does nothing yet (to ask the owner).
- **Marina's guide** checks for Mo's Badge first ("Nobody Surfs in here until he's certified them!"), then says the
  Gym lends a Dive licence.
- **Mt. Batok:** Roggenrola, Boldore and a Gigalith sleep across both doorways of the east side (Route 307 into
  East_1F, Faber Town into East_2F) until the fifth Badge. They only appear when you walk in from outside, so a
  player whose save is already inside is never shut in. The Strength hiker waits on East_1F and gives HM04.
- **Cut:** the Juran casino's prize clerk sells HM01 for **1,000 coins** (a guess, to check) once the casino has reopened, until
  you have it. Uncle Seng gives a **Lucky Egg** instead (a guess, to check); the farm's brush still falls to Cut, Scyther or
  Scizor.
- **Old Rod:** an angler in Timah City gives it. Timah has no pond, so he stands by the gate to North Tosa Reserve,
  which has the nearest (to ask the owner).
- **Mt. Drake 3F:** the seven boulders roll without Strength (the map turns it on as you arrive), and the ledge gap
  at (19,22) that skipped them is closed. `dev_scripts/tiksi/upper.py`'s proof still passes.
- **Uncle Raj no longer gives Dive** (G2c): he sends you to the diver in the grey house by the beach, west of town, and
  keeps his lines, including the one about Marina's licence.

**Art (mockups in `dev_scripts/g2_moves/mockups/`).**

- **The stamp page: decided** (the owner, 25 December): look A "passport" (`permit_stamps_sheet.png`), five stamps of
  their own shapes with the Leader under each, on a third face of the Permit after the back; uncertified ones are a faint
  outline. When a Leader certifies you, the page opens and a wooden stamper presses the new stamp on (animation V2,
  `stamp_anim_V2_strip.png`): it comes down, the page thumps, the ink settles, the Leader's name appears, and it closes,
  in 1.6 seconds; A or B skips. **Built** (G2b): Hana, Tork, Mo, Marina and Larry each call
  `Common_EventScript_StampPermit` (`data/scripts/set_gym_trainers.inc`) with the stamp in `VAR_0x8004` right after their
  Badge line, and the special `ShowPermitCertification` opens the Permit on its stamp page (`src/trainer_card.c`). From the
  start menu, A on the Permit's back turns to the stamp page once any stamp is earned, B goes back, A closes it. Not
  shown on someone else's card or over the link. The art comes from `dev_scripts/orchid_ui/export_permit.py`
  (`stamps.png`, `stamp_ink.png`, `stamper.png`; the stamper's shading pass is `stamp_tool.py`, before and after in
  `stamp_anim_V2_stamper.png`). Proof: `dev_scripts/g2_moves/play.py stamp stampskip permit`, frames in
  `dev_scripts/g2_moves/mockups/stamp_ingame_strip.png` and `stamp_ingame.gif`. City Hall's desk isn't built yet. Savegames
  from before G2b already hold the Badges, so their stamps show as earned without the animation.
- **Rock Smash's stamp** (26 December, after G2): a sixth stamp, Maria's, in the shape of a peak with a split boulder and
  "ROCK SMASH" on two lines. The page now runs in Badge order, three to a row: Cut, Rock Smash, Strength / Surf, Dive,
  Waterfall. Rock Smash is stamp 5 (`VAR_0x8004`), so the other Leaders' numbers didn't change. The stamps use 326 of the
  327 tiles left in BG3's charblock, so a seventh would need a smaller stamp or another charblock.
- **The diver's house: built** (G2c; the owner picked B, 25 December). It is Corral City's grey-roofed house at the east
  end of the Pokétopia Coast Road, by the beach: house (29..34, 35..38), door (31, 38). The coast road's tileset was made
  from Corral City's, so the blocks are copied across unchanged and no tiles are new. Inside is
  `PoketopiaCoastRoad_DiverHouse`, on Corral City's own vanilla house layout (`LAYOUT_PACIFIDLOG_TOWN_HOUSE2`). The diver
  asks "Do you love the sea?" and gives HM08 Dive whatever you answer, using the vanilla `FLAG_RECEIVED_HM_DIVE`. The
  installer is `dev_scripts/g2_moves/install_diver_house.py` (run once). Proof: `play.py diver` covers Raj, the walk from
  Corral City to the door, and both answers.

**How climbing works now (the owner asked).** Rock Climb's code is in the engine but switched off, and an HM would need
another item number. So in Tiksi, at Ferrum Shrine, the Guardian Bram lends you a climbing Pokémon for good, as Hisui's
wardens did. From then on you can climb every wall with handholds, in Tiksi and on Mt. Drake, and walls you passed
earlier open up. Nothing needs it before Tiksi.

## 3. City Hall, Changu City (decided)

The empty office block in Changu City, with its "Offices to let" sign, becomes City Hall. **It's mostly for world
building**: clerks, a residents' noticeboard, a council chamber with portraits, the petition's result on the wall, and
people queueing for things that have nothing to do with the player.

- **The Permit desk** shows your ranks and stamps.
- **The one story moment is an evening there,** a dinner for the water fund after Larry's Badge. The Tycoons are among
  the guests, and during the evening a casino patron leaves a key card in the bathrooms. Finding it gives the casino a
  second way in, so nobody needs the farm to reach the ending.
- The petition's result could later move indoors here, with Quek, once City Hall exists (agreed with the water plant
  session).
- **The Import License** (the owner, 25 December): a key item given here to the Champion of Tosa, as one of the
  Champion's privileges. It's the in-game answer to how Pokémon from Sevii and Holon are allowed into Tosa. Where it's
  checked, and what happens without it, is still to be decided.

## 4. Bura City's library (decided)

A new building in Bura's empty north-west corner, with the old museum's and Pokémon School's furniture. It's flavour text:
shelves with a line each, a newspaper room whose front page changes after each big event, and the Unown book that
nobody can read yet. **One reader offers you a trade.**

## 5. The Tycoons (decided)

**Choi, rewritten.** The carrots go, everywhere: the alibi, the crates, the trail, the ship's name and the jokes.

- **How Choi speaks:** like Giovanni or Cyrus. Short, cold, sure of himself, never raising his voice.
- **What he wants:** power, and nothing else. People and Pokémon are tools.
- **In public** he's charming and generous, the shipping magnate everybody wants at their dinner.
- **In private,** when the player catches him alone, the charm is gone and the cut-throat shows.
- **With his own people,** failure isn't allowed. He never says what happens to those who fail, but the player meets one
  afterwards, and his life is in pieces.

This changes two phases that are built: **C1** (Tosa Port, the ship and Eon Island) and **C2** (Furong Village and the
cove). Both need new dialogue, a new way for the player to pick up Choi's trail in place of the carrots, a new name for
his ship, and a team that suits him in place of the carrot eaters. The farm's own carrots, as a crop, stay.

**Small scenes on the way**

| Where | Who | What happens |
|---|---|---|
| Tosa Port, at the start | Choi | Dockers unload crates stamped with Choi's company mark. One of them moves, and a foreman hurries it out of sight |
| Timah City, after Hana | Pak | A polite man from the bank is buying up leases. He lends you his umbrella, and later sends a bill for it |
| Bura's hawker centre | Lee | He wants to buy the whole place. His mother runs the chicken rice stall and won't sell (the owner likes this one) |
| The Industrial Park | Pak | His bank's name is on Marlin Co.'s loan (agreed with the water plant session: Marlin Co. is Torrent's front) |
| City Hall, after Larry | All three | The evening, with the key card |

**What G8 built (25 December; proven in the headless emulator, `dev_scripts/g8_tycoons/play.py`).** Choices made for the
owner, each easy to change:

- **Choi's company is Meridian Lines,** a gold star with four points like a compass. His ships are the Meridian Star (C1)
  and the Meridian Dusk (C2). The trail is crates with the star: a silk net in Telok, empty crates with air holes in the
  hold, empty crates washing up in Tiksi. The man whose life is in pieces is **Bakri**, the deckhand who lost the crate,
  sitting in Telok after C1. Choi's teams are dark and dragon types, topping out at 74 as before. His battle picture
  still holds a carrot: two versions without it are mocked up (`dev_scripts/g8_tycoons/mockups/`), not installed.
- **P1's middle is magnets and cable** bought in Tosa and shipped to Holon, the parts for the tower. The sellers' pets
  are Probopass, Sylveon and Magnezone; Soren is a Scientist, so Holon isn't named early; the Krabby gift is gone and its
  flag is free. **Receipts** is one key item in Letter's old id (732). Since G14, P1 ends without a word: Stern names Holon at his house, after Matt.
- **Pak's bank is the Tosa Mercantile Bank.** Its loan is in Marlin Co.'s files (Unit 1's office); its man lends the
  umbrella in Timah City after Hana; Pak hands over the umbrella's bill at City Hall's dinner (¥10, interest ¥140).
- **Lee** is at his mother's stall while the casino is still shut, once. Tosa Port's moving crate plays once, before C1.
- **The evening:** each Tycoon is at the dinner until his story's done; their lines know the water story and what the
  player has seen of them. **With no farm,** the card opens the side door, Lee in the office has never met the player,
  the airport farewell has its own line, and Lee never turns up at Pinestamp's market afterwards. Nothing in the casino's
  back rooms asks about the farm. Pinestamp's pitch and festival become reachable once Lee's gone, farm or not.

## 6. Tiksi (decided)

### What Matt wants

**Today,** the built ending (phase X9) says Matt wanted Tosa's harbour, and that he netted "the lion of the sea", which
came to look when the giants shook the sea. That was a guess made while the owner was away. **The owner's story replaces
it:**

Matt is waking the giants to summon **Regigigas,** the king who once dragged the continents into place. He means to have
it tear them apart again, wipe Tosa, Tiksi and the wider world back to nothing, and raise a new land for Pokémon alone,
with people kept out, as in the old days of Hisui. He believes people are a plague on the Pokémon's world.

**The arc is Matt's downfall,** and Team Torrent splitting apart. Shelly has only ever cared about Pokémon, and the
further Matt goes, the less she can follow him. She tells him it isn't what he (Archie) wanted, and he turns on her.

### The beats, in the order the player meets them

1. **Furong Village.** Captain Stern's ship puts in at a village that has stopped asking questions. Torrent's boats have
   come and gone all year. Nine boats go out at dawn and ten come back at night (there now).
2. **Route 401.** Two grunts are checking crates on the beach. They hold cable and anchor chain, far too heavy for
   fishing and far too much of it. The grunts leave north for Mt. Drake.
3. **Gavani Path, the first giant.** Once its Regi is faced, the Guardian tells you what her family has always been told:
   the giants were made by something far greater, and while they sleep, it sleeps.
4. **The foot of Mt. Drake.** The two grunts are guarding the way in. You beat them and they still won't move. One of
   them wonders aloud whether the others have finished at the Silph office in Ube, and the other tells him to be quiet.
5. **Ube City.** Silph's staff say the President hasn't been himself since he came back from his holiday. He asked what a
   Porygon was, he can't remember how he takes his tea, and he's had the top floor closed. His office gives him away. He
   battles you and escapes through the window, still in the suit. On his desk are orders for cable and for a machine that
   Silph built to send a signal through rock, signed in the real President's hand.
6. **Ferrum Shrine, the second giant.** Bram lends you his climbing Pokémon. Shelly is on the hillside above the shrine,
   alone. She doesn't want a battle. She says Matt has stopped talking to the crew and spends his nights with old books
   from Hisui, and she asks you what you think happens when all five giants are awake at once.
7. **Route 403 and Regolis Shrine, the third giant.** Grunts are arguing in the sand. Some of them joined Torrent to
   protect the sea, and they can't see what digging in a desert has to do with that. This is the first crack in Team
   Torrent.
8. **Drake Base Camp.** Haru meets you (section 6, Haru). The climbing race is here too.
9. **Tanglyn Town's murals, with two giants.** Five giants are painted in a ring, and above them a sixth figure, far
   larger, has been painted over. The old woman who keeps the hall tells you why. It's the king of the giants, who pulled
   the land into place with ropes of stone. The old saying is that if all five wake together, the king wakes, and the
   land moves again. Now the player knows what Matt is doing.
10. **Rimba Wood.** Shelly is here with a handful of grunts who have walked out on Matt. They're opening the cages Torrent
    left in the wood and letting the Pokémon go. A grunt still loyal to Matt arrives to drag them back, and you battle
    him. Shelly says quietly that this isn't what he wanted, and doesn't say who.
11. **The Snowbound Lodge.** The false President has fled here. The lodge is remote and snowed in, and Team Torrent has been
    holding the real President in it since his "holiday". You beat the impostor again, free the real President and
    learn why Matt needed him: Silph built the signal machine, and the President was made to sign for it. The impostor's
    Torrent pass gets you past the guards on Mt. Drake.
12. **Frigo Cave, the fourth giant.** The ice, and Regice.
13. **The upper floors of Mt. Drake.** Torrent is coming apart. Some grunts block the way, and some have simply sat down
    and refused to climb any further. Matt's lieutenant Brine is on 4F.
14. **The Peak.** Shelly has gone up ahead of you to stop Matt. You find her on the Peak with her Pokémon taken from her.
    She tells you what happened: she said it to his face, that this was never what he wanted, and Matt had his own grunts
    hold her and left her there. She tells you how the signal machine works, so you know what to break.
15. **The Temple.** Matt is in the hall with the signal machine and the five giants' call. The mountain shakes and the sea
    draws back from the shore. He tells you what he believes: that people have spoilt everything they touch, and the
    only fair world is one where Pokémon have their own land and people have none. You battle him. The machine fails, and
    the king sleeps on.
16. **Afterwards.** Haru arrives with the police, and Matt is arrested. Shelly gives the police her statement and won't go
    with them as one of Torrent. The grunts who walked out follow her, and what's left of Team Torrent becomes something
    that looks after Pokémon. Haru opens the Battle Park, as now.

**Changes to what's built (X9):** the netted pool and "the lion of the sea" go, and Matt's reason changes. Regigigas could
be met later at the Temple, once you have all five giants with you.

### As built in G10 (26 December 2026)

Scripts in the Tiksi maps; proof `dev_scripts/g10_tiksi/play.py` (every beat in order, then Merapura and the floors
afterwards). The owner hasn't played it.
- **Beats 1 to 16** are all in. Ines (Gavani's Guardian) tells beat 3 when you come out of Gavani Path after the giant.
  Maren (now a woman) keeps the Mural Hall, and the sixth mural is painted over. Rimba's cages are crates.
- **The Torrent pass is a flag,** not a key item. The impostor drops it at the Lodge. Haru then leaves Base Camp and
  meets you at the North Face cave, where you and he battle the two guards together (three Pokémon each, as at
  Ferrum Shrine). After that the 2F pocket opens with the Sneasler climb.
- **Shelly** is on the West Face above Ferrum Shrine until you talk to her. Rimba needs that talk first, and the Peak
  needs Rimba.
- **The Temple** has Silph's signal machine (V1, Silph's set, the owner's pick). Matt's reason is Regigigas. The pool
  isn't netted any more, but Merapura rises from it exactly as before once Matt is gone; the text only hints at it
  ("something in the pool turned over once").
- **Regigigas** (the owner's go-ahead, 26 December: "Regigigas should be added in that manner yes"). After Matt, on any
  visit with all five giants in your party, the king stands at the back of the hall, beyond the pool and the dead machine
  (12,4). Your Poké Balls shake as you come in ("Something beyond the pool is answering"). It's a Lv 78 legendary battle
  (Regi music): above Merapura (75) and the giants (65, Regidrago 70), level with Giratina. Beaten or run from, it sinks
  back under the hall and is there again next visit; caught, it never comes back (`FLAG_CAUGHT_REGIGIGAS`, 0x64, was
  `FLAG_MOSSDEEP_GYM_SWITCH_1`). The nudge is the five-ring emblem in the hall floor, which gives the murals' saying,
  "If all five wake together, the king wakes." No new art: the follower sprite and the expansion's Regigigas. Proof:
  `dev_scripts/g10_tiksi/play.py`, beat b21.
- **The giants come back** (the owner, 26 December: "The giants should come back if beaten"). Beaten or run from, each of
  the five is back in its chamber on the next visit; caught, it's gone for good (`FLAG_CAUGHT_REGIROCK` 0x6D, `_REGICE`
  0x6E, `_REGISTEEL` 0x71, `_REGIELEKI` 0x76, `_REGIDRAGO` 0x79, all from `// FREE` marks). So Regigigas can't be locked
  out. `FLAG_DEFEATED_*` still means "faced" (beaten or caught), as the story reads it, and Regidrago's way to the Temple
  opens only the first time. The rooms before each chamber keep their own state, so nothing there needs solving twice.
  The giants' scripts also gained the `waitstate` after `StartRegiBattle` that vanilla has: without it the outcome was
  read before the battle. Proof: `dev_scripts/g10_tiksi/play.py`, beat b22.

### Where the false President goes (decided: the Snowbound Lodge)

Beat 11, above.

**As built in G9 (25 Dec 2026, `dev_scripts/g9_silph_office/`, proof `play.py`):**
- **Beat 4:** the two grunts on Mt. Drake 1F say the Ube line.
- **Beat 5, Silph Co. Ube:**
  - The clerk in front of the new 2F stairs stands aside once the 2F employee (Porygon) or the Manager (the tea) has told you about the President.
  - On 3F the false President ("Harlan", Executive, Lv 60-61: Ditto, Sharpedo, Crawdaunt) meets you below the stairs, battles you and goes out of the window.
  - The orders are on the desk, and the cold tea is by it.
- **Beat 11, the Lodge:** the impostor (Lv 66-67, now with Zoroark) and the real Harlan stand side by side; the keeper thinks they're twins. The impostor battles you again and runs into the snow. The real Harlan explains the signal set and goes home to 3F.
- **Not built, left for G10:**
  - the Torrent pass and the guards it gets you past. Today the 1F grunts move only after all four Regis, so a pass there would change Tiksi's order.
  - Haru's call after Ube.
- **Guesses to confirm:** the President's name, both teams, and the impostor staying in the suit for the second battle.

### Haru

- **After losing to you:** he stays at Victory Village and runs the League while you travel. You can visit him.
- **After Ube:** he rings. Silph's name has come up in Tosa too, and he's coming on the next boat.
- **At Base Camp:** once you have the Torrent pass, he meets you and you battle the two guards together. Then he takes the
  north side with the police, which is how he reaches the Temple in time.
- **Later:** the Battle Park, as now, and a rematch.

### Good days in Tiksi (decided: the climbing race)

Base Camp times you up the practice wall against Bram's Sneasler, as a small minigame.

**What G11 built (25 December).** A new little map, the practice wall, joins Base Camp on the east through a one-row
gap in the camp's trees (row 18). It is made only of tiles that were already there: four bands of General's cliff with
Tiksi's handholds cut through them, two-row ledges between, split by boulders. Two ledges lead nowhere: the middle one
right in front of the start, and one near the top on the right.

- **Edda** keeps the time at the foot of the wall, between two boulders, so you always start from the same square.
  Before Bram has lent you a Sneasler she only says nobody climbs it without claws. After: "Race her up it?" Her one
  hint, the first time only: "Look up before you climb. Not every ledge goes anywhere."
- **Bram's old Sneasler** climbs her own lane on the right, fenced off by boulders, stopping on each ledge to look back
  down at you. The handholds don't ask "climb?" during a race, and the Sneasler's picture and pose are skipped.
- **Times.** Bram's time is 11.9 seconds. The fastest way up takes about 9 seconds, so a first try that goes up a dead
  end loses. Beat her and Edda gives you a **Razor Claw**; from then on she goes all out (9.8 seconds), and beating that
  gives a **Gold Bottle Cap**. After that you can race her for fun. The camp's board shows who is fastest.
- **Never trapped.** Every ledge has its way back down, and `dev_scripts/tiksi_race/wall.py --check` proves it. At
  the finish, or if you ask Edda to call it off, you are put back at the start. Leaving the wall, or reloading, ends a
  race.
- **Flags:** `FLAG_TIKSI_RACE_WON` (0x4F9) and `FLAG_TIKSI_RACE_RECORD` (0x4FA), both from FREE slots. No var: the
  times aren't kept.
- **Code:** `src/climb_race.c` keeps the clock (frames, in EWRAM) and drives the Sneasler from a task, because the
  player's climbs freeze every other object. The wall, the camp's gap and her timetable come from
  `dev_scripts/tiksi_race/wall.py --write`; `dev_scripts/tiksi_race/play.py` plays it in the headless emulator.

### The lakes

The story doesn't need them. Mesprit, Uxie and Azelf appear after Matt, with one gentle pointer from Cynthia, who says
Tiksi's three lakes sound like home.

## 7. Tanoby Delta's tiles and sprites

The puzzle stays as it is. **The owner asked for a perspective pass on its tiles (17 December, late),** which has gone to
the tile session, with mockups first. What needs it:

- Six identical pillars. Each gets its own shape or symbol.
- The three stones and the inscriptions are only signs on those pillars. They need to be real objects.
- The four side chambers share one room.
- The Unown use tiny walking sprites, and some are nearly a line. They need proper ones (a separate job).

## 8. The Unown, Cynthia and the Alph Key (decided)

It opens once Faba is beaten in Holon. **The owner's story (18 December):**

1. **A call from Seven Island.** The research team at Tanoby Ruins rings in a hurry. Something is wrong with the Unown, and
   their energy readings are off the charts. Then the call cuts off.
2. **Cynthia.** She's reading at the Battle Café in Changu City. You tell her about the strange call, and the moment you
   mention the Unown she puts her book down and comes with you.
3. **The chambers, with Cynthia.** Tanoby Ruins' seven chambers change as you catch more Unown: walls light up, carvings
   appear and new rooms open. Between chambers Cynthia talks about her own journeys and the Unown she has met: the Ruins
   of Alph in Johto, the Solaceon Ruins in Sinnoh, and the old stories about what the Unown can do, such as shaping what
   people wish for into something real. She talks like somebody who has spent years in ruins, not like a guidebook.
4. **The last chamber.** A ring of Unown circles a glowing light in the middle of the room. They vanish all at once, and
   on the floor they leave the **Alph Key**.
5. **Tanoby Delta.** The Alph Key opens Tanoby Delta in Tiksi, and the Delta's puzzle begins there. Until then the Delta is
   sealed. The battle with Arceus stays at the end of the Delta, as now.

**For the builders:** the item list has no free numbers, so the Alph Key is either a flag that the scenes and the Delta's
door check, or it takes the place of a key item that nothing gives. The library's Unown book is just flavour now.

**Built (G13, 25 December), scripting only; the new art waits for the owner's picks.** See `g13_unown.md`. The call waits
for `FLAG_HOLON_FABA_DEFEATED` (already set by Faba's battle; **G16 keeps setting it**), `FLAG_CYNTHIA_BEATEN_AT_LAKE`
(she's at the café only after Holon Lake) and Seven Island's open chambers. Each chamber wakes once the player owns all
of its letters; all seven open the Heart under Viapois, where the ring leaves the Alph Key (`ITEM_ALPH_KEY`, in the place
of the Key to Room 1). Tanoby Delta's five doors stay sealed until it.

## 9. Holon (decided in outline, 18 December)

**The owner's notes:** Holon's story should lean on the Holon of the Pokémon Trading Card Game. No Delta Pokémon are seen
in Tosa. Captain Stern introduces them after Matt is beaten in Tiksi, and once you've fully earned his trust he tells you
about Holon at his home. The domes, pillars and spheres stay, but the maps need more to them, and **the player opens both
caves by the lake before facing Faba in the laboratory upstairs.** Faba's arrest on Sevii waits for Holon (the Sevii
session has this).

### What the cards give us

The card sets of 2005 and 2006 (EX Delta Species, Legend Maker, Holon Phantoms, Crystal Guardians and Dragon Frontiers)
are set in Holon. Worth using, to be checked against the cards themselves:

- **The Holon Research Tower,** which studies the **Delta Species:** familiar Pokémon whose types have changed. The cards
  put the change down to something in Holon's land, its strange magnetic field.
- **Holon's own Pokémon,** such as Holon's Castform and Holon's Magneton, which give their energy to others.
- **Holon's people,** each a card: the Mentor, the Adventurer, the Farmer, the Lass, the Researcher and the Scientist.
- **Places and things:** Holon Lake, the Holon Ruins, the Holon Fossil, the Holon Transceiver, Holon Energy and the Holon
  Circle.
- **Crystal Guardians:** Pokémon with crystal bodies that take in any kind of energy.
- **Dragon Frontiers:** Holon's Delta dragons.
- **Holon Phantoms** featured Deoxys, but **Deoxys isn't used in Holon** (decided). It gets an event of its own on Six Island (section 10).

### The cards' own story (the owner, 25 December)

The owner sent the cards' account of Holon and Mirage Forest as the one to follow:

- **Holon was built on the Power Spot.** Researchers came to study a place deep in Mirage Forest whose power was said to
  heal people, and built their village on top of it. In time the village and the Power Spot were both called Holon.
- **The tower changes the Pokémon.** The Research Tower makes a strong magnetic field, which wakes a power sleeping in the
  Pokémon nearby, so their types change. These are the Delta Species. Fully evolved ones sometimes gain Steel as well.
- **Holon's own Pokémon** can turn themselves into energy. From them and the Delta Species, the researchers made three
  kinds of synthetic Holon Energy: FF, GL and WP.
- **Mirage Forest** is a dense forest that looks Jurassic, home to Fossil Pokémon and Mew. Its ground is studded with rock
  and broken by clearings, with a stretch of dead, leafless trees and hills of bare rock. It reaches the sea, with a beach
  and pink coral, perhaps an ice sheet, and a smoking volcano.
- **Its landmarks:** a modern town of stone brick, with paved streets, glass windows and streetlights; the Cursed Shrine,
  a cave entrance; the Lasting Flame, a Poké Ball-shaped ring of fire in a clearing that never goes out; the Strange Large
  Tree (the Power Tree) in a clearing; the Giant Stump of an even bigger tree; the Strange Cave, full of stalactites and
  lit a soft yellow; and the Power Spot itself, deep in the forest.

**What this changes in the plan below, still to agree with the owner:** the legend says the energy rising from the ground
changed the Pokémon. In the cards it's the tower's field, so Faba's tower would be the cause of the Delta Species, not
only a drain on the Power Spot. Mirage Forest gets far more than twisting paths: the dead trees, the coast, the Lasting
Flame, the Power Tree and the Giant Stump, the Cursed Shrine and the Strange Cave. Mew and the Fossil Pokémon live there,
which ties in with Eight Island's Lab.

**Mew** lives in the Faraway Forest, a hidden place deep in Mirage Forest: see section 11 and phase G18.

### How you find it

1. **After Matt, in Tiksi.** On the voyage home, Stern sees one of your Pokémon and says he once saw one like it with the
   wrong colours and the wrong type, a long way from anywhere. He won't say more.
2. **Earning his trust (decided).** Finishing the Tiksi story earns it. Once Matt is beaten, Stern invites you to his
   home in Corral City (a house there that isn't used yet).
3. **At his home,** he shows you an ancient map he found as a young sailor. It led him to Holon, a hidden land
   kept apart from the troubles of the world and protected by an energy that wells up from its Power Spots. He has kept
   it secret for thirty years. He sails you there himself from Wavebreak, because the old sailor's boat now waits for the
   Sevii Arc.

**As built in G14 (26 December 2026):**
- **Beats 1 and 2** happen together, the first time you sail home from Furong after Matt, or at Wavebreak's dock if you
  came back another way. Stern looks at your lead Pokémon, then takes you straight to his house: **Corral City's House
  2**, where the sailor lodger lives. `FLAG_STERN_INVITED`.
- **Beat 3:** he unrolls the map. He found it at seventeen in an old sea chest, and a typhoon later took him through
  the reefs it shows (matching Pak's story, if you've heard it). He names Holon and the Power Spots, and leaves for his
  ship. `FLAG_VOYAGE_HOLON`.
- **Wavebreak:** Stern now asks Tiksi, Holon or Not now. Holon needs the Import License; without it he sends you to
  City Hall. At Mirage Forest's jetty Stern (in place of the old sailor) takes you home.
- **No password:** `DELTA` is gone from the old sailor's voyages. In P1 Stern tells of the island but keeps its name.

**This changes Tycoon Pak's first part (P1),** which is built: Delta Pokémon are sold in Tosa there, and Holon's word comes
from Stern at the end of it. P1 needs a new middle with no Delta Pokémon in it. Pak's link to Holon stays, as the money
behind Faba's tower, found in Faba's papers in Pak's last part (P2).

**The receipt is a key item** (the owner, 25 December). Today P1's three receipts are only flags. When P1 gets its new
middle, the receipt goes in the Key Items pocket, so the player can look at it.

**Both new key items need ids.** The item list has no free ids (HM05 took the last change of this kind, becoming
Whirlpool), so each takes the place of an unused vanilla key item.

### The places

| Map | Today | Fleshed out |
|---|---|---|
| **Mirage Forest** | Where the boat lands, with twisting paths and a researcher | The trails really do shift. Holon's Castform changes the weather, and each weather opens a different way through. The Adventurer camps here and teaches you to read it |
| **Holon Village** | Grey fields, seven houses, a house of old ruins | The Farmer's fields are grey nearest the tower. The Mentor, the village's elder, tells the legend of the Power Spots. The Lass trades Delta Pokémon for Tosa's. The house of ruins becomes the Holon Ruins' keeper's house, with the old note "The Power Spots must never be tapped" |
| **Holon Lake** | Humming pillars, a stone sphere on a plinth, two sealed domes | The pillars carry the Power Spot's energy to the sphere, and the sphere lights the domes. With Faba draining it, they're dim. Surfing between the pillars and tuning them in the right order (the Holon Transceiver picks up their hum) lights the sphere and opens the first dome |
| **The first cave** (new, under the west dome) | Sealed | **The crystal cave.** Crystal Pokémon live here, among crystals that pass light along. Turn them to carry the sphere's light through the cave. At the end are a carving of the first half of the legend and the Holon Fossil. The cave's own crystal lights, and its beam crosses the lake to the second dome |
| **The second cave** (new, under the east dome) | Sealed | **The dragons' hollow.** Delta dragons, and a floor of iron and magnetite that pulls the player along, like Holon's magnetic field. At the end, the second half of the legend, and something worse: a cable running out of the rock and up towards the tower. Faba isn't studying the Power Spot, he's draining it |
| **The Research Tower** | Visitors on 1F, Faba and his machines on 2F | 1F gets displays on the Delta Species. The Researcher on the stairs has turned you away before. Shown what's in the second cave, she lets you up. On 2F, three machines each drink from one pillar. Switch them off one by one past Faba's staff, then battle Faba |

**The legend, told across the two caves:** long ago the energy welled up out of Holon's ground. Wherever it rose,
Pokémon changed. The first people built the pillars to share it out, and sealed the records in the domes so that nobody
would ever take it all.

**Afterwards:** the fields green again, both caves stay open with their Pokémon, Cynthia's battle at the lake can happen,
and Faba gets away, which is how he turns up on Sevii.

## 10. Jirachi on Mt. Batok, and Deoxys on Six Island (decided, 25 December)

The Wavebreak voyage idea is dropped. **The owner's story, 25 December:**

**Jirachi and the White Rock**
- **Mt. Batok gets taller.** The cave system past Faber Town (Mt. Batok's east side, `MtBatok_East_2F` and `_East_1F`)
  gains more floors. The path winds in and out of the mountain, inside and then along the outside, more and more as the
  player climbs to the top.
- **On the way up, an optional fork** ends at a **white rock, a wishing rock,** outside on the mountain near the top.
- **The Wish Tag** is a key item. An NPC on the Battle Resort Boardwalk gives it once all the Tycoons are beaten (Lee,
  Choi and Pak).
- **Bring the Wish Tag to the White Rock:** the screen flashes white, Jirachi slowly floats down, and the player can
  battle and catch it.
- The east side is shut by rock Pokémon until the fifth Badge (section 2), so the new floors sit behind that block.

**Deoxys and the meteorite**
- **A meteorite crashes onto the south of Six Island.** What sets it off is still to be decided.
- At the crash site, the **triangle puzzle** from Birth Island is recreated: a triangle that moves when touched, until it
  stops in the right place. The map is gone from this game, but its code is still there (`DoDeoxysRockInteraction` in
  `src/field_specials.c`).
- **Four battles, one per form.** The player beats Deoxys's Attack, Defense and Speed Forms first, and none of these
  can be caught. Then it comes back in its Normal Form, and that one can be caught.
- **Blocking Poké Balls:** wild battles have a switch for this already, `WE_FLAG_NO_CATCHING` in
  `include/config/wild_encounter.h`. It's set to 0 (off) today, so it needs one of the free flags. Set it for the
  first three battles and clear it for the last. Trainer battles already refuse Poké Balls.

**Where (from the Sevii session, 25 December):** the free spot is the southern part of **Ruin Valley**
(`SixIsland_RuinValley`, south-east), which is still FireRed's layout. The Dotted Hole at (24, 24) is the way down to
Faba's lab, so keep clear of it. The islet just south of Six Island is Nine Island with Navel Rock, so not there. The
originals should change only a little, so the crater is either a small change to Ruin Valley or its own little map off
it.

**Still to decide while building:** what makes the meteorite fall, and whether a form that is fainted or run from comes
back the same way.

**Item ids:** the Wish Tag needs one, and there are none free, so it takes the place of an unused vanilla key item (like
the Import License and the receipt in section 9).

**Built (G17, 26 December; branch `claude/g17-jirachi-deoxys`, proved headless, the owner hasn't played it):**
- **The Wish Tag** is item 737 (was the Scanner), with the Cleanse Tag's picture in the Spell Tag's colours. The old woman
  raking gravel on the Boardwalk (41, 27) gives it once all three are gone for good, by G8's checks: Lee has flown (the Juran
  casino's state is GONE or later), Choi is finished (`FLAG_TYCOON_CHOI_FINISHED`) and Pak's last battle is won
  (`TRAINER_PAK_LAST`). After that she only says where the White
  Rock is.
- **Jirachi:** at the White Rock (Upper Face, 30, 10) with the Tag, yes to "Tie it to the rock?" turns the screen white,
  and Jirachi floats down six squares and battles at Lv 70. If you run, or it faints, it floats away and the Tag blows
  back to you; it comes again each time until caught.
- **The meteorite falls** the first time you are on Six Island or in Ruin Valley after the Sevii arc ends
  (`FLAG_SEVII_ARC_FINISHED`): a streak of light, a crash and a shake. Ruin Valley's south-east dead end (the Sun Stone
  corner, behind Strength boulders as in FireRed) splits open at (42, 30) into its own small map,
  `SixIsland_MeteorCrater` (26 x 26, on its own tileset `gTileset_MeteorCrater`). **Second pass, 26 December** (the
  owner asked for a more dramatic crater and picked V2): a 3 x 3 meteorite sunk in a pit whose back wall you see, still
  glowing at its seams and foot; sand thrown up round the pit and scorched darker towards it; dark streaks and cracks;
  four pieces you can't walk through, each in one of Meteor Falls' craters (shifted half a square up to sit in them, the
  owner's note), and pebbles to step over (`dev_scripts/g17_legends/crater2.py`, `install_crater2.py`; mockups
  `g17_5_crater_v1_v2.png`, `g17_6_pit_close.png`). 492 of the tileset's 495 tiles are used. The first rock's tiles went
  back to gTileset_SeviiIslands.
- **The triangle** stands on Birth Island's eleven squares (moved two west), with Birth Island's own step limits.
  Walking too far sends it back to the start. On the last touch it breaks and the Attack Form comes down.
- **Four battles:** Attack, Defense and Speed at Lv 72 refuse every Poké Ball (`FLAG_WILD_NO_CATCHING`, claimed for
  `WE_FLAG_NO_CATCHING`). The Normal Form at Lv 75 can be caught. **Choices for the owner to change:** a form you beat
  changes into the next and waits (so you can heal); a form you run from or lose to stays the same; the Normal Form comes
  back on every visit until caught.
- **Flags:** 0x14F Wish Tag received, 0x150 Jirachi caught, 0x151 no catching, 0x139 the meteorite fell, 0x137/0x136
  Attack/Defense beaten, 0x11E Speed beaten, 0x11D Deoxys caught. The objects use temp flags. No item-ball flags.
- **Tests:** `dev_scripts/g17_legends/play.py` (tag, jirachi, fall, fall_rv, crater: 59 checks, all pass). Never rerun
  G19's `install.py --write` or G17's first `install.py --write` (it now refuses), and don't rerun `install_crater2.py
  --write` after Porymap edits to the crater: it rebuilds the crater's map.bin.

## 11. Mew in the Faraway Forest (G18, decided, 25 December)

**The owner's words:** "there's also a mew encounter that should happen in [Holon] – in the Faraway Forest", and, asked
whether it's a hidden place deep in Mirage Forest, "Yes, deep in it". It's named after Emerald's Faraway Island.

**How it plays (the owner):**

1. The player walks into the Faraway Forest. Mew is there among a group of the forest's own Pokémon.
2. Mew looks at the player and transforms into one of them.
3. They all scatter across the map.
4. The player has to find which one is really Mew.
5. A wrong pick makes the Pokémon change places again, and sends the player back to the Faraway Forest's entrance.
6. Finding the real Mew starts the battle with it (an assumption, as the owner didn't say).

**The place.** A new map, reached from Mirage Forest once G15 has fleshed it out. It's in the spirit of the cards' Mirage
Forest: dense and Jurassic-looking, with rocky ground and clearings. Mockups first, reusing existing tiles where they fit.

**To settle while building (suggestions, for the owner to change):**

- **The group:** six to eight of the forest's own Pokémon, all as overworld sprites the game already has, with none from
  inside `#if IS_FRLG` (those crash maps). Mew's disguise is one of the same species, so the player can't tell by looking.
- **A tell:** one short nudge only, never a rule. For example, the real Mew's disguise sometimes hops or flickers when the
  player is near, or a local says "Mew can copy anything, but it can't keep still".
- **Never lost for good:** if Mew faints or runs, it comes back to the forest the next time the player enters, as the
  other legends do. The player can never be trapped: the way out at the entrance always works.
- **Room:** the game file was at 93.45% on 25 December. The forest should share Holon's or Mirage Forest's tileset if it can.

## 12. Mt. Batok, all the way up (G19, asked for by the owner, 25 December)

**The owner's words:** "is there a phase that accounts for expanding mt batok past faber town? There's mention of a
section of it in the jirachi/deoxys quest lines but we'd need more floors and exterior maps for it on the way to the
summit", and "this phase should flesh out the interiors of the mt maps properly with water passages as well".

**What's there now (25 December).** Five cave maps on `gTileset_General` + `gTileset_Cave`, each with almost nothing in it:

| Map | Size | Joins |
|---|---|---|
| `MtBatok_1F` | 44 × 32 | Route 302, 2F |
| `MtBatok_2F` | 40 × 32 | 1F, 3F |
| `MtBatok_3F` | 36 × 28 | 2F, Faber Town |
| `MtBatok_East_1F` | 40 × 32 | Route 307, East 2F (the hiker with Strength is here) |
| `MtBatok_East_2F` | 40 × 30 | East 1F, Faber Town |

**What G19 builds:**

1. **Past Faber Town, up to the summit.** New floors above the east side, and new outside maps on the mountain's face. The
   path goes in and out of the mountain, inside and then along the outside, more and more often as it climbs (section 10),
   and ends at the summit. The optional fork to the White Rock near the top is drawn and walkable here. Jirachi itself and
   the Wish Tag stay in G17.
2. **Every Mt. Batok cave fleshed out,** the five above included: real cave layouts with rooms, ledges, boulders for
   Strength (east side), Trainers, items and the wild Pokémon they already have.
3. **Water passages:** underground pools and streams that open side passages to items, shortcuts or a hidden room, reached
   by Surf (and Waterfall where a stream drops, with Larry's stamp). The main way up never needs a move the player can't
   have by the fifth Badge, so nobody is stuck.
4. The rock Pokémon blocking the east side until the fifth Badge (G2) stay where they are, so the climb is all behind them.

**Rules:** mockups first, of each new floor, the outside maps and the summit, reusing `gTileset_Cave` and the mountain
tiles of Mt. Chimney, Meteor Falls and Kantu Peak before drawing anything new; any new tile gets its V1 and V2 passes. Long
routes stay long. The player is never locked in: every water room and dead end has a way back out on foot.

**Settled with the owner (25 December):** plan A, six new maps; the five caves re-laid as drawn; every Trainer spot filled;
Meru at the summit; the east side's wild Pokémon at Lv 32-42; the water species, weather and music as on the sheet; the
White Rock is Mossdeep's small white rock, recoloured, in a nook.

**What was built (25 December, G19).** Mockups, staging and install scripts are in `dev_scripts/g19_batok/`
(`plan_a/INSTALL.md` has the details).

- **Six new maps** in a map group of their own (`gMapGroup_MtBatok`; group 8 is full), all on `gTileset_General` +
  `gTileset_Cave`:

  | Map | Size | Joins |
  |---|---|---|
  | `MtBatok_East_3F` | 40 × 30 | East 2F's new ladder, the Lower Face |
  | `MtBatok_LowerFace` | 36 × 44 | East 3F, East 4F (outside: pools and short falls down the face) |
  | `MtBatok_East_4F` | 30 × 24 | the Lower Face, the Upper Face |
  | `MtBatok_UpperFace` | 32 × 40 | East 4F, two tunnels through the Crevice, the Summit over its top edge |
  | `MtBatok_Crevice` | 28 × 14 | two short tunnels between the Upper Face's shelves |
  | `MtBatok_Summit` | 28 × 22 | the Upper Face |

- **The five old caves re-laid** as real caves, every old warp on its old square. East 2F has a new ladder up at (35, 3),
  behind two Strength boulders, so the climb starts behind G2's rock Pokémon, which stay where they are. So does the
  Strength hiker.
- **34 Trainers**, in mountain classes with Tosa names and no rematches:
  - west side Lv 12-16, east side 32-35, the climb 34-39;
  - **Meru** at the summit: a one-off sparring battle with a mountain team at Lv 40-42, none of the Gym's species, Meru's
    own sprite.
  - Meru's scene is the coordinating session's suggestion, not yet the owner's: Meru talks, battles, gives a Black Belt
    once, then talks about Faber's pools. Change it in `data/maps/MtBatok_Summit/scripts.pory`.
- **Items:** 33 item balls and 8 hidden items, some in the water rooms.
- **Water passages:** pools and falls open side rooms by Surf, and by Waterfall where a stream drops, on 1F, 2F, 3F,
  East 1F, 2F, 3F and both Faces. The main way up needs only Strength.
- **Wild Pokémon:**
  - the west side's land tables are unchanged;
  - the east side rises from Lv 32 to 42, today's families kept and evolved where the levels have passed them;
  - Surf and fishing tables on every map with water.
- **Weather and music:** sunny on the Lower Face, sun and clouds on the Upper Face and the Summit, all three with Mt.
  Chimney's music. The caves keep Mt. Pyre's.
- **The White Rock:** Mossdeep's small white rock, recoloured, in a nook at the east end of the Upper Face's top shelf,
  (30, 10). For now it only says what it is; Jirachi and the Wish Tag are G17's.
- **Old saves:** a save made in one of the five old placeholder caves can stand the player in what is now rock or water.
  Such a save continues at that cave's first warp instead. Saves made since carry `FLAG_BATOK_RELAID_SEEN` and load
  where they were made.
- **Tested headless (mGBA)** with `plan_a/play.py`:
  - from Route 302, Route 307 and Faber Town to the Summit;
  - every Surf and Waterfall side room, in and back out;
  - the White Rock;
  - four Trainers' battles and Meru's;
  - three old saves from inside the old caves, and a new save.
  - `no_traps.py` finds no trap on any of the eleven maps, with Surf or on foot.
- **Not yet:** the owner hasn't played it, so battle difficulty is untested by hand.

**Laid again as one climb (28 December).** The owner asked for the caves, crag and cliffs to feel like a climb, wilder and less
like a grid. All eleven maps were drawn again; their Trainers, items, wild Pokémon, ways in and out and scripts carried over.
The tools are in `dev_scripts/kantu_haru/` (never rerun `install_batok.py` or `install_cave_pieces.py` with `--write`).

| Map | Size | What it is now |
|---|---|---|
| 1F | 56 × 56 | A lake under a waterfall, a bridge over it, up to a gallery |
| 2F | 52 × 58 | Up and round a shaft, and over it |
| 3F | 56 × 50 | Up a lake shore to a balcony over Faber Town; a bridge to a lost ledge |
| East 1F | 58 × 54 | An underground lake; boulders shut two side caves |
| East 2F | 64 × 54 | A gorge under a bridge; the way up is behind boulders, so it needs Strength |
| East 3F | 62 × 58 | A stream falling through the middle, crossed above the water |
| East 4F | 56 × 60 | A tall chimney |
| Crevice | 62 × 36 | Two short climbs through the Upper Face's spurs |
| Lower Face | 44 × 62 | Woods, a gorge with a bridge across the falls, two ways up |
| Upper Face | 44 × 57 | Rock stacks joined by bridges; the White Rock has a top of its own |
| Summit | 44 × 34 | The top of the mountain, with nothing above it |

- **Heights do the bridges:** 4 on a deck, 15 on a deck over floor or water (over and under), 0 on the rock at each end, 3 elsewhere.
- **The rock Pokémon** now sit left of, above and right of each doorway, since the floor there is wider.
- **Jirachi** comes down at the White Rock's new square, (41, 15) on the Upper Face.
- **Old saves** made inside the mountain before this continue at that map's first way in (`FLAG_BATOK_RELAID_SEEN`, a new number).
- **The Lower Face's falls under the bridge can't be ridden,** because a rider would come out on the deck.

## The road through the story (28 December)

Each Badge opens the way to the next Gym. `dev_scripts/tosa_routes/gates.py` walks the whole of Tosa at every Badge
count and prints what opens; run it again after changing a map join, a gatehouse or a guard.

| Badges | Next Gym | What this Badge opens | What stops you until then |
|---|---|---|---|
| 0 | Hana, Timah City | Timah City, by the train from Tosa Port | A hiker in the Route 302 gatehouse |
| 1 | Meru, Faber Town | Route 302, Mt. Batok 1F to 3F, Faber Town, Route 303 | One of Meru's students at the cave mouth in Faber Town |
| 2 | Maria, Bura City | The tunnel, Routes 307 to 309, Pinestamp, Bura. Changu City, Route 306 and the Industrial Park can be visited early | The Reserve's permit Rangers, at Timah and in the South Reserve |
| 3 | Tork, Moongrove City | The North and South Reserves, Moongrove | The sages below Kantu Falls; a fallen cable on the Senoko road (East Tosa Reserve 3); a Ranger at the foot of Route 305 |
| 4 | Mo, Senoko City | Senoko City, the Power Plant, Kantu Falls, Route 304, Galangal Forest, Route 305 | A Ranger at the top of Route 310; the rock Pokémon in the tunnel |
| 5 | Marina, Corral City | Juran City, Mt. Batok's east side, Surf, Inka City by train, then Palm's train to Corral | Larry's assistant outside Changu Gym |
| 6 | Larry, Changu City | Changu Gym, the airport's control tower | Frea's guide, until Matt's ship |
| 7 | Frea, Inka City | City Hall, Orchard Avenue, Kantu Peak, Matt's ship, then Inka Gym | The Challenger's Trail |
| 8 | The League | The Challenger's Trail | |

- **Faber Town had no road to Bura.** Since Faber Town was relaid on 27 December, a player with two Badges had nowhere to
  go: the sages want the fourth, the Rangers the third, and Mt. Batok's east side the fifth. The tunnel is that road.
- A guard lets you by with their Badge or any later one. The Senoko and Juran guards also let by anybody who has already
  been to that city, so an old save isn't held up. Nobody is stopped coming back the other way.
- **Route 302's upper shelf** is for coming back to: over the upper lake in Mt. Batok 1F by Surf, and out of the top-left
  chamber. TM26 Earthquake lies there (the owner, 28 December).
- **Routes 311 to 314** were redrawn the same day, the last of the plain ones (`dev_scripts/tosa_routes/`). Route 311 West runs
  from Wavebreak Town round a lagoon and a headland to the Damp Path; its East half comes out by a waterfall and a brook on the
  way to Telok Town. Route 312 goes south past sandbanks, a wooded island and rocky islets; Route 313 circles a drowned crater
  whose rim you can climb in three places; Route 314 has a beach island, shallows and a wood. The people, scripts, reefs and
  sandbanks already placed there were kept. Played headless with `play.py` (tests in `play_sea.py`); how hard the battles are is untested.
- **Palm's aide with Surf** stood in a Senoko gatehouse that no door led to any more. The aide now waits inside Senoko
  City, by the road from the Reserve.

## Order of building

| Phase | What | Waits for |
|---|---|---|
| **G2** | Moves and stamps: Palm's aides in gatehouses with Surf, Mo's temporary licence, sea routes in the south, the diver's house near Corral, Strength on Mt. Batok, with its east side blocked by rock Pokémon at both ends until the fifth Badge, Cut only at the casino, the Permit's stamp page with Waterfall's stamp, the Mt. Drake repairs. Whirlpool (HM05, from Marina at Resort Gorgeous) is on dev from the Sevii session (S11) | Nothing |
| **G3** | City Hall, mostly for world building, the evening with the key card, and the Import License for the Champion | Mockups |
| **G4** | Bura's library: flavour text and a trade | Mockups |
| **G6** | Rematches: the eight Leaders, the Elite Four and Haru. **Built 25 December** (`dev_scripts/g6_rematches/`): once you are Champion, each Leader offers a battle, YES or NO, once a day, as in Sevii (S12). Their teams are Lv. 67 to 70, in the old Hoenn Leaders' second slots. After the first Hall of Fame the Elite Four (Lv. 69 to 73) and Haru (72 to 75) greet you differently and use stronger teams. Proven to start in the emulator, and not before the title. Not judged: how hard the battles are | Nothing |
| **G7** | Palm's six quests (rewards: new lines and nudges, sometimes a Ranger opening a new area), the League's check for four, and the findings. **Built 25 December**, Ranger corners and the wall's photos too (see "Built: G7" in section 1), proven headless (`dev_scripts/g7_palm_quests/play.py`, 71 checks); the owner hasn't played it | W7 for the findings wall |
| **G8** | The Tycoons: Choi rewritten without carrots (C1 and C2), Pak's first part without Delta Pokémon (P1), the small scenes and the evening. **Built 25 December** (see section 5), played headless; the owner hasn't played it | G3. Agreed with W7 about Marlin Co. |
| **G9** | Tiksi: the road to Ube, the two Presidents and the Lodge | Mockups of the office |
| **G10** | Tiksi: Matt, Shelly and the giants, beats 1 to 16, with the Temple rewritten. **Built 26 December** (see "As built in G10" in section 6), proven headless (`dev_scripts/g10_tiksi/play.py`); the owner hasn't played it, and the new teams are untested for balance. Regigigas added 26 December (beat b21), and the giants come back until caught (b22) | G9 |
| **G11** | Tiksi's climbing race. **Built 25 December** (see "Good days in Tiksi"), played in the emulator; the owner hasn't raced it yet | Nothing |
| **G12** | Tanoby Delta's tiles and sprites | The tile session's mockups |
| **G13** | The Unown and Cynthia, the Alph Key, and Tanoby Delta sealed until then. **Scripting built 25 December** (`g13_unown.md`); art in mockups | G12, and Holon (G16) |
| **G14** | Holon, finding it: Stern after Matt, his home in Corral City, the map, his ship. **Built 26 December** (see "As built in G14" in section 9), proven headless with G10's play.py (beats b18 to b20); the owner hasn't played it | G10 |
| **G15** | Holon, the places: Mirage Forest's weather paths (the forest now four maps of 80 x 56 joined at their edges, with long winding trails; Stern lands at (5,28) on today's map), the village, the lake's pillars and both caves; the frozen lagoon's rocks; the path up the volcano and its dungeon (Ashfall Cave, G15's suggestion), with Heatran deep inside. Heatran moves from Mt. Drake B1F: the Magma Stone (ITEM_MAGMA_STONE, 740, was Key to Room 2) lies where it stood, and held at the footprints on Ashfall Cave B4F it wakes Heatran. The owner's picks: Lv 75, the stone only (no Faba condition), and it comes back each visit until caught (FLAG_CAUGHT_HEATRAN carried over); the stone's art is V2; it is kept after Heatran (Bag text: "Magma remains sealed inside this warm stone."). Ashfall Cave has five floors, a layout the owner approved (winding caves on 1F and B2F, boulder puzzles on B1F and B3F, Heatran on B4F), no Fossil Pokémon, and a script that sinks a boulder pushed onto lava. Once built, Mirage Forest, Holon Lake and the volcano each get a map preview. Both sides go in one commit, so there is never no Heatran or two. Mockups in `dev_scripts/g15_holon/mockups/`. **Built on `claude/g15-holon-mockups-8e1d2f` (26 Dec), not on dev yet**: installs `dev_scripts/g15_holon/inst_*.py` (never rerun them after Porymap edits), claims in `claims_g15.py`, C in `src/holon_places.c`, headless proof `play.py`; the three previews are drafted for the owner, not installed | G14, the owner's answers on the mockups, and a word with the session that owns Tiksi before Mt. Drake B1F changes |
| **G16** | Holon, the tower: the displays, the three machines and Faba. **Built on `claude/g16-holon-tower-0ad042` (26 Dec)**, from the mockups the owner picked (round 2, `dev_scripts/g16_holon_tower/mockups/`): 1F is a gallery of four Delta models ("It's a model of a Delta Pokémon. It's eerily realistic!") on its own layout, with a Researcher on the stairs until FLAG_HOLON_HOLLOW_CABLE_FOUND; 2F (20 x 14) has three machines joined by the Power Plant basement's floor cables, recoloured: B into A, A into C, C into Faba's collector, and a switch won't move while power still comes in, so B, A, C. Each run goes dark with its machine (palettes 10-12, `Holon_TowerRefresh` in `src/holon.c`); when C goes off the sphere dims and Faba walks over. A loss leaves the machines off and him by the sphere for a rematch; a win sets FLAG_HOLON_FABA_DEFEATED and FLAG_HOLON_POWER_SPOTS_HEALED and his Hypno Teleports him away. Cynthia's lake battle is unchanged. The head of research is Expert F. VAR_HOLON_TOWER (was VAR_GIFT_UNUSED_4), TRAINER_HOLON_IVO (was TRAINER_BROOKE_5), no new flags. Install `install.py` (never rerun it after Porymap edits), headless proof `play.py` | G15 |
| **G17** | Jirachi: the White Rock and the Wish Tag, on the mountain G19 builds. Deoxys: the meteorite on Six Island, the triangle puzzle and four forms. **Built 26 December** (section 10) | G19 (Mt. Batok up to the summit), G8 (all the Tycoons) for the Wish Tag, and the Sevii Arc for Six Island |
| **G18** | Mew in the Faraway Forest: a new map deep in Mirage Forest, Mew transforming into one of the forest's Pokémon, the search for the real one (a wrong pick reshuffles them and sends you back to the entrance), and the battle | G15 (Mirage Forest fleshed out), and mockups of the Faraway Forest |
| **G19** | Mt. Batok all the way up: new floors and outside maps past Faber Town to the summit, the White Rock's fork, every Mt. Batok cave fleshed out, and water passages by Surf and Waterfall. **Built 25 December** (section 12) | Nothing. Before G17 |

## To check while building

- Whether you can walk round the outside of Mt. Drake from the south to the west, which would pass the guards.
- Whether one harvest is quick enough for a player who only starts the farm at the seventh Badge.
- Which southern routes can take water without breaking the maps beside them.
- Room: the game file is at 91.18% of its limit (18 December). Holon's two caves are new maps and may need a tileset of their own.
