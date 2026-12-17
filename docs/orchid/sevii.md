# Sevii: the arc and the Sevii League

The Sevii Islands are an archipelago off the coast of Kanto. All of them are in the game, with Trainers, wild Pokémon and people to talk to, but there's no story. This is the plan for one: a League of eight Gyms, what's wrong under the islands, and the last of Faba.

Status: **a plan and mockups (17 December 2026). Nothing in the game has changed.** It waits for the owner's answers, which are at the end. **Owner** marks what the owner has said. Everything else is a suggestion.

The mockups are in `dev_scripts/sevii/mockups/`, drawn by the scripts beside them:

| File | What it shows |
|---|---|
| `islands_and_gyms.png` | Where each Gym's door is, and where each Leader's scene starts |
| `nine_island.png` | The village round Navel Rock, in two layouts |
| `gym_mirror_hall.png` | Lostelle's Gym |
| `gym_monoliths.png` | Crag's Gym |
| `permit_badges.png` | Two ways to show the Badges on the Trainer's Permit |

## The short version

- **The islands have started a League of their own.** Eight Leaders, with Lance last, at Navel Rock.
- **Winning Badges is what causes the trouble.** Celio built the League's network, and some of its parts are secretly Faba's. They collect the energy of every big battle, and the player fights the biggest ones.
- **Faba wants Groudon and Kyogre,** asleep under Mt. Ember and the sea. The eighth Badge fills the machine, and Faba takes it.
- **It ends in a laboratory under the strait between Six and Seven Island.** Faba is arrested, and the islands are calm again.
- **The original islands keep their layouts.** Out of doors, one doorway is new.
- **Ten phases.** The first is the groundwork, and no island depends on another after that.

## What the owner has said

From `TODO.md`, "Sevii B-Side":

- A series of short side stories, one on each island.
- More tourists come from Kanto, and there's been "massive investment and growth since the players travelled to them in FRLG".
- An incident in Hoenn left the seas calm. Kyogre sleeps under the waters of Sevii, and Groudon in the chambers of Mt. Ember.
- Faba has left Holon, and tries to drain the two of them. That threatens "the balance the two Pokémon have finally achieved".
- The last clash is in "a hidden underground laboratory on Seven Island, near the dotted hole". The international police arrest Faba, perhaps with Looker and Anabel.
- Once Sevii is finished, Palkia can be found at Tanoby Delta.

The League (17 December 2026), which the owner is still "contemplating":

| Leader | Badge | Type | Island | Notes |
|---|---|---|---|---|
| Celio | Ferrum | Steel | One | |
| Lostelle | Mirage | Psychic | Two | |
| Janice | Bramble | Poison | Three | |
| Lorelei | Tundra | Ice | "four island?" | |
| Morty | Wisp | Ghost | Five | |
| Lucy | Chitin | Bug | Six | "She quit as a frontier brain and retired to a quiet life on the sevii islands", and runs a Gym to fight off her boredom |
| Crag | Monolith | not said | Seven | |
| Lance | Apex | Dragon | Navel Rock | "It's nine island and humans have settled around it after legend revealed that two legendary pokémon had nested there many years ago" |

And the rules for building it:

- **Layouts.** The original maps "should not change too much only to accomodate access to new routes/buildings".
- **Houses.** The owner likes the traditional houses Sevii has now. New buildings use them too.
- **Dialogue** fits the character, their role, the story, the region and their trainer class. People in Sevii talk normally. See "How people talk".
- **The build** is followed on the phase tracker, and one session coordinates it. See "How the build is run".

## What's there today

- **98 maps,** all joined up and walkable: seven islands, their caves and the sea routes. 33 Trainers (Lv. 58 to 68) and wild Pokémon (Lv. 55 to 68).
- **The ferry goes to all seven islands from the start.** The islands can't be kept shut without taking that away, so this plan doesn't try.
- **Two sealed places that nothing opens:** the Dotted Hole and the seven chambers of Tanoby Ruins.
- **Two placeholders to replace:** the lab in Five Island's old warehouse, which has people in Aqua clothes, and Lorelei, who's drawn as Glacia.
- **Missing from FireRed and LeafGreen:** Navel Rock, Green Path, Pattern Bush, Lost Cave, Resort Gorgeous, Trainer Tower and a few more. Their layouts can be taken back out of git.
- **No legendary Pokémon.** Lugia, Ho-Oh, Groudon, Kyogre and Moltres can't be met anywhere in the game, so Navel Rock has no encounter to keep or lose.

**The player can get here before Tiksi or Holon.** The old seafarer only asks for the Champion title and the ranch's quests. Faba can't come back before leaving, so the last chapter waits for Holon. The eight Gyms don't.

**Two places in the brief don't match the map.** The Dotted Hole is on Six Island, not Seven. The plan puts the laboratory under the strait between them, with one way in from each.

## The layouts stay

| Island | What changes out of doors |
|---|---|
| One, Two, Three, Four, Seven | Nothing. Their Gyms are behind doors that already exist |
| Five | One doorway, in the cliff below the Memorial Pillar |
| Six | Nothing. The Water Path's west side is still open where the Green Path used to join, so the old path and Pattern Bush go back in their old places |
| Nine | New |

Some rooms indoors get a door or a staircase: the Net Center, the Game Corner, one house on Three Island, Icefall Cave's entrance, the Dotted Hole and Sevault Canyon's key chamber.

**The Pokémon Centers, the Poké Marts and the few red-roofed houses stay as they are.** New houses are the traditional ones. The Gyms don't get the usual Gym front: each has a sign by its door.

## How people talk

Sevii's people speak plainly. Nobody says "Outsider", and nobody has an island accent.

- **Kanto is the mainland.** People have cousins in Vermilion, and the tourists mostly come from there. Tosa is far away, and a visitor from Tosa is a small surprise.
- **They live by the sea:** ferries, tides, fishing and visitors. The oldest remember when the water was too rough to cross.
- **Trainer class decides the rest.** A Biker is blunt, a Lady is polite, a Bug Catcher talks too much about bugs, and a Scientist is exact.
- **Story people sound like themselves:**

| Who | How they talk |
|---|---|
| Celio | Quick, kind and over-precise. Apologises before anyone has complained |
| Lostelle | Warm and direct. Teases. Never talks down to a child |
| Janine | Formal and short, and very serious about it, until her father comes up |
| Lorelei | Cool and exact. Her kindness shows in what she does, not what she says |
| Morty | Soft and unhurried. Leaves gaps |
| Lucy | Says as little as she can. Being bored is the nearest she gets to a complaint |
| Crag | Slow, dry and friendly. Talks about stone as others talk about weather |
| Lance | Grand, but he means it. Speaks to the player as an equal |
| Faba | Long words, and furious at not being thanked |
| Looker | Over-dramatic, and his sentences come out slightly wrong |
| Anabel | Gentle and calm. Says clearly what happens next |

## The story

It's set about ten years after FireRed and LeafGreen.

**Where things stand.** The sea went calm, the ferries came, and the islands have money for the first time. The islands paid for the League between them, so that visitors would see more than One Island. No tycoon is behind it: the game has had three.

**What nobody knows.** Celio linked the eight Gyms with the Net Center's old machine, which runs on the **Ruby** and the **Sapphire**. The Ruby came from Mt. Ember and the Sapphire from the Dotted Hole. The islands' budget was small, so the counters in each Gym were bought second-hand, very cheaply. They're Faba's. What Holon's Power Spots taught Faba is that a strong battle leaves energy behind. The counters collect it, and with the two gems it can reach Groudon and Kyogre.

**The twist is that the player has been doing Faba's work.** Every Badge fills the machine a little more.

| Chapter | Where | What happens |
|---|---|---|
| 1. Sign up | One Island | Celio recognises Tosa's Champion and is delighted. The player signs the League's book and gets its first challenge |
| 2. Small things | One to Three | Ember Spa runs too hot, then cold. People on Two Island have the same dream. Celio checks the counters and finds nothing |
| 3. Not so small | Four and Five | Icefall Cave is melting. Pokémon leave the Memorial Pillar at night. The people in the old warehouse are packing boxes, and one box has a Holon label |
| 4. Who sold them | Six and Seven | Lucy has watched lights go into the Dotted Hole. Crag hears a hum in the rock. Celio opens a counter and finds parts he can't explain |
| 5. The eighth Badge | Nine Island | The player beats Lance. The ground shakes, the lights go out, and the Ruby and Sapphire are gone from the Net Center |
| 6. Hot and wet | All | Harsh sun over some islands, and heavy rain over others. The Leaders each look after their own island. Celio blames himself, and the player can tell him what they think |
| 7. The laboratory | Under the strait | Celio opens the Dotted Hole. Faba's crew, then Faba. The machine is switched off, and the two stay asleep |
| 8. Afterwards | One Island | Looker and Anabel take Faba away. The gems go back where they were found, not into the machine. Sets `FLAG_SEVII_ARC_FINISHED`, so Palkia appears |

**Chapters 6 to 8 wait for Holon.** A player with eight Badges who hasn't beaten Faba there gets the quake and the dark, and Celio says it'll take time to find out what happened. He phones once Holon is done.

**Faba is alone this time.** Pak paid for the tower in Holon and has stopped. Faba has a handful of people left, a rented warehouse and old equipment. This is Faba's last appearance.

**Nobody catches Groudon or Kyogre in the story.** Waking them is what Faba wants. The player's part is to let them sleep.

## The Leaders

Each island has a short quest, and each gives the main story one thing. The quest can be done before or after the Gym, unless it says so.

### 1. Celio, One Island (Steel, Ferrum Badge)

- **Now:** he still runs the Net Center, and the League's network is the best thing he's made. He's a Leader because nobody else on the island would do it. He turned out to be good at it.
- **Quest:** a fault in the network. The player carries a part to Kindle Road and finds the spa running hot.
- **For the story:** the machine, the gems and the counters, shown before they matter.
- **Gym: the Switchboard.** Upstairs in the Net Center. Warp pads are wired to a board by the door, and moving a plug changes where every pad goes. You plan the route, walk it, and come back to change a plug.
- **Team:** Klinklang, Forretress, Bronzong, Skarmory, **Magnezone**.

### 2. Lostelle, Two Island (Psychic, Mirage Badge)

- **Now:** a teenager. A Hypno led her into Berry Forest when she was small. She went back for it when she was older, and it's her partner now. Her father still runs the Joyful Game Corner.
- **Quest:** half the island dreams the same dream, and a boy walks to Berry Forest in his sleep. The player and Lostelle follow him, and Janine is already there. Her Hypno isn't causing it. It's trying to wake him.
- **For the story:** something under the sea is dreaming too. Nobody works out what yet.
- **Gym: the Mirror Hall.** See the mockup. Your reflection walks behind a glass wall, left for right, and both of you have to reach a pad at once.
- **Team:** Mr. Mime, Slowbro, Espeon, Gardevoir, **Hypno**.

### 3. Janine, Three Island (Poison, Bramble Badge)

- **Now:** Koga's daughter, if "Janice" is her. She left Fuchsia's Gym to make one that was never her father's. Three Island asked her to do something about the bikers, so she gave them jobs.
- **Quest:** one biker has gone back to bad habits, driving for somebody who pays in cash. The cargo goes to Five Island.
- **For the story:** the first sight of Faba's deliveries.
- **Gym: the Bramble Garden.** A walled garden out of the back door of a house. Several people look just like Janine, and each says something true or false about the others. You work out who's who. Pushing through the thorns is quicker, but it poisons your team.
- **Team:** Ariados, Weezing, Venomoth, Muk, **Crobat**.

### 4. Lorelei, Four Island (Ice, Tundra Badge)

- **Now:** Four Island is her home. Her house and her dolls are in the game already. She left the Elite Four to look after Icefall Cave, and thinks tourists leave too much litter.
- **Quest:** the cave is melting from below. The player helps her bring the Lapras pups out before a chamber floods.
- **For the story:** the first proof that the heat is real, and that it comes from the direction of Mt. Ember.
- **Gym: the Cold Count.** A side door just inside Icefall Cave. You can only take so many steps before the cold sends you back to the last stove. Trainers stand beside unlit stoves, and beating one lights theirs. The question is always which stove to light next. There's no sliding: Icefall Cave and Tiksi's Frigo Cave both have that.
- **Team:** Dewgong, Cloyster, Jynx, Weavile, **Lapras**.

### 5. Morty, Five Island (Ghost, Wisp Badge)

- **Now:** Ecruteak's old Leader. He spent his life waiting for Ho-Oh, heard that one had nested at Navel Rock, and got here years too late. He stayed for the Memorial Pillar, where people come to remember their Pokémon.
- **Quest:** the spirits have left the pillar. At night Morty and the player follow them to the old warehouse, where a counter bigger than any Gym's is running.
- **For the story:** the warehouse, and the Holon label. The crew is gone by morning.
- **Gym: the Vault.** Under the pillar, and dark. Wisps follow you while your back is turned and stop when you look at them. You lead each one to a lantern by walking away from it.
- **Team:** Sableye, Drifblim, Mismagius, Dusknoir, **Gengar**.

### 6. Lucy, Six Island (Bug, Chitin Badge)

- **Now (owner):** retired from the Battle Frontier for a quiet life, and bored by it within a month.
- **Quest:** she wants to be beaten at something, and doesn't mind what. Three small contests, the last a walk through Pattern Bush at night, where she shows the player the lights at the Dotted Hole.
- **For the story:** somebody has a key to a sealed ruin.
- **Gym: the Silk Curtains.** Pattern Bush, hung with silk. It's a small version of her Battle Pike: three curtains each time, and behind them a battle, two at once, a cloud of powder, a place to rest or nothing. A Yanma over one of them gives a hint.
- **Team:** Shuckle, Heracross, Galvantula, Scolipede, **Centiskorch**, the nearest a bug gets to a snake.

### 7. Crag, Seven Island (Rock, Monolith Badge)

- **Now:** a new character. Crag is a stonecutter from Sevault Canyon who looks after Tanoby Ruins, as the family always has. Has never left the islands, and isn't sorry.
- **Quest:** there's a hum in the stone. Crag and the player open Tanoby's seven chambers, which have been shut until now. The walls tell of two sleepers and of somebody who kept them apart.
- **For the story:** what Groudon and Kyogre are doing here, and what happens if they're woken together.
- **Gym: the Monoliths.** See the mockup. Tall stones that topple, roll and stand up again, and must finish upright in a socket. It uses the old key chamber in Sevault Canyon.
- **Team:** Golem, Aerodactyl, Gigalith, Stonjourner, **Rhyperior**.

### 8. Lance, Nine Island (Dragon, Apex Badge)

- **Now:** he came to see the empty nests and stayed to guard them. The village made him Leader, and he lets them.
- **Quest:** poachers are climbing the Rock for feathers that aren't there. They're Faba's people, measuring.
- **For the story:** the eighth Badge. His battle is the strongest, and it's the one that fills the machine.
- **Gym: the Quiet Walk.** Inside Navel Rock, up to the top nest. Dragons sleep on the path. Some wake and look round, and if one sees you, it walks you back to the last stair. The game's own Trainer sight does this. At the top you wait for Lance.
- **Needs:** the other seven Badges.
- **Team:** Gyarados, Charizard, Aerodactyl, Salamence, Haxorus, **Dragonite**.

**No puzzle repeats one from Tosa or Tiksi.** Tosa has sprinklers, bouts with no healing, borrowed cats, currents, rationed power, a maze under glass, one pass at a time, and cranes. Tiksi has crystals, iron boulders, sandfalls, ice, handholds and vents. The two that come closest are Crag's stones, which are about which way up they are, and Celio's plugs, which change where you go and not what you can open.

## Nine Island

**Who lives there:** people who came for the legend and stayed, with a few families from Six and Seven. There's a Center, a Mart, a market stall, a shrine keeper, and six to eight traditional houses. Some are guest houses.

**Two layouts** are in `nine_island.png`:

- **A, the ring.** The old island made bigger. The village sits inside the crater wall with the Rock in the middle.
- **B, the terraces (recommended).** The Rock fills the north, and the village climbs to it from the harbour in three steps. You see where you're going as soon as you land.

**The ferry** adds Nine Island once the player has seven Badges. If anyone asks about Eight Island, nobody agrees on why there isn't one.

**The legendary Pokémon.** The brief says they *had* nested there, so both nests are empty through the whole arc. Once Faba is beaten and the balance is back, a feather falls on the village. **Ho-Oh** is at the top of the Rock and **Lugia** at the bottom, one encounter each at Lv. 75. Either can be caught, and comes back after the Hall of Fame if it was knocked out.

## Order and levels

The eight Gyms count up by island. The first seven can be done in any order, and Lance always comes last. Each Leader's team stays at its own level.

| | Leader | Highest level | For comparison |
|---|---|---|---|
| 1 | Celio | 63 | Haru, the Champion: 59 |
| 2 | Lostelle | 64 | |
| 3 | Janine | 65 | |
| 4 | Lorelei | 67 | Sevii's Trainers: 58 to 68 |
| 5 | Morty | 68 | |
| 6 | Lucy | 70 | |
| 7 | Crag | 71 | Faba in Holon: 72 |
| 8 | Lance | 74 | Cynthia: 74 |
| | Faba, under the strait | 75 | Steven: 78 |

**After the eighth Badge** there's no Elite Four. The finale is the arc's ending. Then:

- **The Navel Cup,** on Nine Island. Four Leaders in a row with no healing, and Lance last. It can be repeated, with a different four each time.
- **Rematches** with each Leader, once a day.

## The Badges

**They're kept apart from Tosa's.** The game counts on there being eight Badges in many places: obedience, field moves, the Permit, Orchard Avenue and the farm. `NUM_BADGES` stays 8, and Sevii's eight are a byte of their own in the save. They don't change obedience or field moves. Tiksi has no Badges, so there was nothing to copy there: it counts with story flags.

**On the Permit** (`permit_badges.png`):

- **A (recommended):** left and right on the front swap Tosa's row for Sevii's. It only appears once the first Sevii Badge is won.
- **B:** a smaller row on the back, which costs two lines of records.

The icons are being drawn by another session, in `dev_scripts/gym_badges/`.

## What's reused and what's new

| | Reused | New |
|---|---|---|
| **Maps** | 98 that exist. Green Path, Pattern Bush and Navel Rock, from git | Nine Island and its rooms, the Gyms' rooms, the laboratory. About 30 maps, the restored ones included |
| **Tiles** | Mossdeep's Gym, the caves, the Navel Rock set, Sevii's own towns, Holon's lab | The glass wall and mirrors, the monolith in three poses, its socket, stoves, silk curtains, plugs |
| **Battle pictures** | Lorelei, Lance, Lucy, Faba, Anabel | Celio, Lostelle, Janine, Morty, Crag, Looker |
| **Walking sprites** | Lorelei, Lance, Celio (in the game, but switched off in this build), Lucy, Anabel, Faba | Lostelle, Janine, Morty, Crag, Looker |
| **Music** | FireRed and LeafGreen's Gym, Leader and island songs, and Sevii's battle songs | Nothing |

**Limits to know about:**

- **The Sevii tileset is full,** with no free metatiles. New outdoor art would need a tileset of its own. This plan needs none.
- **The Sevii map group has 98 maps,** and a group stops at 128. New maps go in a new group, `gMapGroup_SeviiLeague`.
- **No unused variables are left,** and about 66 flags. Progress goes in a small `struct Sevii` in the save, after `struct Kitakami`: the chapter, the Badges, each island's quest and each puzzle's state. About 490 bytes are free there. Measure first.
- **133 free Trainer slots.** The arc needs about 60: 8 Leaders, 24 to 28 in their Gyms, Faba and crew, and the rematches.
- **Walking sprites inside `#if IS_FRLG` crash the map they're on.** Lorelei, Lance and Celio have to be moved out of it first.

## The phases

S is the shortest and L the longest, compared with each other. Every phase ends with a build, a run through it in the emulator and an old save that still loads.

| | Phase | Size | What it adds | Done when |
|---|---|---|---|---|
| **S1** | The groundwork | M | `struct Sevii`, the Badges and their place on the Permit, the map group, reserved Trainer slots and flags, a debug menu page, the League's book and Celio at the Net Center | A Badge given from the debug menu shows on the Permit, and Tosa's eight haven't moved |
| **S2** | One and Two Island | L | Celio and Lostelle: quests, Gyms and battles | Both Gyms can be finished, and neither can trap you |
| **S3** | Three and Four Island | L | Janine and Lorelei. The placeholder Lorelei goes | The same |
| **S4** | Five Island | M | Morty, the vault, the warehouse redone as Faba's | The same, and the warehouse is empty afterwards |
| **S5** | Six Island | L | Green Path and Pattern Bush return, with Lucy | The same, and you can walk there from the Water Path |
| **S6** | Seven Island | M | Crag, the Monoliths and the seven chambers of Tanoby Ruins | The same, and every stone can be put back |
| **S7** | Nine Island | M | The village, its rooms, the ferry and the region map | You can sail there with seven Badges and not with six |
| **S8** | Navel Rock | L | Lance, the Quiet Walk, the quake and the theft | The eighth Badge sets off chapter 5, with Holon done and without |
| **S9** | The laboratory | L | The weather, the Dotted Hole, the lab, Faba, Looker and Anabel | It plays from the quake to the arrest, and Palkia appears |
| **S10** | Afterwards | M | Ho-Oh, Lugia, the Navel Cup, rematches | Each can be met once, and the Cup can be run twice |

**What waits for what:** S1 comes first. S2 to S7 can be built in any order. S8 needs S7. S9 needs all of them, and S10 needs S9.

**New tiles and sprites get two passes,** and the owner sees them before they go in.

## How the build is run

- **The tracker** is the owner's phase page, "Pokémon Orchid phases", with S1 to S10 as a part of its own. It changes whenever a phase starts, passes its check, reaches `dev` or leaves a decision.
- **One session coordinates.** It keeps this plan and the tracker up to date, gives out the phases, checks what comes back and raises decisions. Each phase is built in a session and branch of its own.
- **At most two phases are built at once.** They'd share the Trainer list, the flags and the ferry's script, so S1 reserves each phase's slots and names before the others start.
- **Every phase's brief includes** the rules under "What the owner has said" and the "How people talk" section.
- **Nothing is pushed without the owner's go-ahead.**

## Questions for the owner

1. **Is the League on?** It's the biggest choice. *Recommended: yes. The short stories in `TODO.md` become the Leaders' quests.*
2. **Is it all right that the player's own Badges power Faba's machine?** *Recommended: yes. It ties the League and Faba together.*
3. **Is "Janice" Janine, Koga's daughter?** *Recommended: yes, spelt Janine.*
4. **Is Crag a Rock Leader, and a new character?** *Recommended: yes to both.*
5. **Is Lorelei on Four Island?** *Recommended: yes. It's her home, and her house is there.*
6. **Ferrum is already a shrine in Tiksi.** Does Celio's Badge keep the name? *Recommended: keep it. It only means iron, and the two are far apart. If not, "Alloy Badge".*
7. **Lucy still runs the Battle Pike in this game.** Who takes over? *Recommended: she stays until the player first signs up in Sevii, and a new Brain with the same teams takes her place. Simplest: leave the Pike alone and have her joke that they still use her picture.*
8. **Nine Island: A, the ring, or B, the terraces?** *Recommended: B.*
9. **Badges on the Permit: A or B?** *Recommended: A.*
10. **Is the laboratory under the strait, with a way in from both islands?** *Recommended: yes. The Dotted Hole is on Six.*
11. **Can Ho-Oh and Lugia be caught afterwards?** *Recommended: yes, and leave Groudon and Kyogre asleep for good.*
12. **How long after FireRed is it?** *Recommended: about ten years, so Lostelle is a teenager.*
