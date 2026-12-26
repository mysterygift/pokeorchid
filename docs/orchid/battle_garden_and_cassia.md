# The Battle Garden's gardens, its Head Gardener, and Cassia's table at the casino

Status: **planned; the owner picked on 25 December 2026** (below). Next: the tarot deck's mockups, then the gardens' tile mockups and the Head Gardener's second pass. It follows from S13 (`sevii.md`). Cassia was built as the Pike's Frontier
Brain, and in Orchid that slot is the Battle Garden's. The owner's answer:

> It should look much more like a series of Gardens then that the player moves through. Maybe put Cassia as the new manager of the Casino in
> Juran City and create some new luck based battle type for her as a challenge? And then we can create a new Head Gardener to lead the battle
> garden. They can be the head of the Tosa Reserve Pokémon Rangers. She moved over here from Almia to run the reserve by her colleague
> Professor Hastings (the professor from Almia).

So there are three pieces. **Owner** marks the owner's own decisions. The rest is a suggestion.

## 1. The Battle Garden as a series of gardens

**Before 25 December 2026:** the guide sent you to one square field of tall grass (`BattleGarden_Field`), then seven Trainers in
`BattleGarden_Court`, the Battle Tower's room. Both are replaced by the six gardens below (built, see "What waits for what", item 5).

**The idea:** you walk through the Tosa Reserve's show gardens, one gate after another, planted by its Rangers. Each garden is a habitat of
Tosa or one of Singapore's gardens. Three ways a set could run (`mockups/garden_routes.png`). **The owner picked A: catch first, then battle,** so the rules stay as they are and only the places change:

| | How a set runs | Changes to the rules |
|---|---|---|
| **A. Catch first, then battle** | Four gardens to catch in, rarer Pokémon in the later ones. Then seven pavilions, a battle in each | None. New maps only |
| **B. A garden for every battle** *(recommended)* | Seven gardens. Each has a bed or two to catch from, a few Park Balls, and a Trainer at the gate to the next. Your team grows as you go; Trainers bring as many Pokémon as you have; you can swap one for a new catch | The catch and the battles are mixed, so `src/orchid_garden.c` changes most |
| **C. Four seasons** | Four gardens, one per season. Catch in each and battle twice in its pavilion, in that garden's season. The glasshouse at the end turns through all four | The season follows the garden, not the turn count |

**Gardens to pick from:** an orchid garden (the national flower, and the game's name), a lotus pond, a Chinese garden with a moon gate, a
rainforest with a boardwalk, a mangrove walk, kampong herbs by a wooden house, a cool misty glasshouse like the Cloud Forest, and a Japanese
garden of raked gravel to match the hall outside.

**Building it:** existing tiles first (General, the Battle Park's set, Tosa Reserve's, Fortree and the shrines' tilesets), then a new tileset
for what's missing, with mockups and the perspective pass before anything goes in. The hall outside and its guide stay.

## 2. The Head Gardener: the head of the Tosa Reserve's Rangers

**Who (owner):** she runs the Tosa Reserve and its Pokémon Rangers, and leads the Battle Garden. She came from Almia, sent over by her colleague
Professor Hastings, to run the reserve. She takes the Garden's Frontier Brain slot from Cassia, with the same battles at sets 3 and 7.

**Where else she'd appear (suggested):**
- At the Reserve: the Rangers at the gates talk about her, and she's at the Rangers' post in the South Tosa Reserve.
  **Built (26 December):** the owner put her in the North Tosa Reserve. She stands at (12, 46), facing the Ranger who
  walks about by the path at (15, 46), well away from both map joins and the well sites. She uses her own walking sprite.
  Two lines: who she is, Almia and Hastings; then Pokémon turning up from all over, or, once the Battle Park is open
  (`FLAG_TEAM_TORRENT_FINISHED`), that her Rangers planted the Battle Garden and she waits in the glasshouse. The
  Rangers at the gates don't mention her yet.
- At the visitor centre at Kantu Falls (W6c), where the Rangers explain the habitats.
- In Palm's quests (G7), she's the Ranger who opens a new area as a reward.
- On the phone after you beat her, with a line about Hastings.

**Looks (`mockups/head_gardener.png`), first pass only. The owner picked B, the Almia veteran.** A, Reserve green (the Ranger uniform in forest green and khaki); B, Almia veteran
(the red Almia jacket, navy shorts, a Capture Styler); C, Scout leader (khaki with an orchid-pink neckerchief and a field cap). The one
picked gets her own details drawn on top, and a perspective and shading pass.

**Her name (owner): Linden.** Her second pass is `dev_scripts/battle_garden/linden.py` (`mockups/linden.png`): the cap's stripes become the Reserve's green leaf, and a green Reserve band goes round her forearm, with the same leaf on her walking sprite's cap. Waiting for the owner's OK before it goes in.

**Her team:** a Ranger's partners from all over the reserve rather than one type, at the Garden's flat level. To be written once she's picked.

## 3. Cassia at the casino

**Who:** Cassia leaves the Garden and becomes the casino's **new manager** in Juran City. The office already has an unnamed "new manager" at
the desk once the casino reopens (`JuranCasino_Office`, after `JURAN_CASINO_REOPENED`), whom the city chose after Tycoon Lee. Cassia takes
her place and her lines, with her own sprite and picture (both already made).

**Her challenge:** a room off the casino floor where you battle her croupiers, then her. You win coins, and your first full run wins a
prize from her. Three ways luck could come in (`mockups/cassia_table.png`). **The owner picked A, the cards: Pokémon tarot cards,** which need mockups of their own (`dev_scripts/cassia_table/`):

| | What happens |
|---|---|
| **A. The cards** *(recommended)* | Before each battle she deals three cards face down and you turn one over. Each card is a rule for that battle, for both sides: The Sun (harsh sun), The Tower (Trick Room), The Moon (every move can miss), The Wheel (your lead swapped at random), The Star (both sides heal each turn), and so on. Her own battle uses all three |
| **B. The wheel** | The casino's lucky wheel spins every third turn and lands on a weather, a terrain, Gravity, Trick Room, or every stat reset |
| **C. High stakes** | Bet coins before each battle and pull a slot machine for a team of three rentals. Each win doubles the pot, and you can walk away or bet it all. Her battle is double or nothing |

**The deck (`dev_scripts/cassia_table/tarot.py`, V1, which the owner likes, in `mockups/tarot_deck.png` and `mockups/tarot_screens.png`).** Eighteen
cards from the Major Arcana, each a Pokémon and a rule that holds for one battle, for both sides. Each card is 64x96: a frame in
Cassia's colours, with the panel's sky swapped per card, and the Pokémon's own battle sprite over it (its B frame, the second frame of its animation, as the owner asked), so two sprites and two
palettes. The numeral is Roman; the name on the plate is in the invented script, and only the text box says it in English.
**How it plays (owner, 25 December 2026):** before the battle she deals three face down on her plum velvet table and asks "Which card speaks to you?" You pick one, and she names it, "Ahh... The Sun.", with one short line of her own. In battle the text only states the effect ("The sunlight turned harsh!"), with no mention of the card. Every three turns you draw again, and the new card takes the old one's place. The Lovers shows two Luvdisc nose to nose; The Chariot's Rapidash is on a night-blue sky so its flames show. The back is pale with her gold spot, as in her hand. The World is hers alone: all three of her
cards at once, in her own battle. Wheel of Fortune is no longer the redraw (every card has that now): it turns the other two face up, and both hold. It is never dealt in her own battle.

| | Card | Pokémon | Rule | What Cassia says |
|---|---|---|---|---|
| 0 | The Fool | Psyduck | Wonder Room: every Pokémon's Defence and Sp. Def swap | "Ahh... The Fool." Everything's upside down, and you look so pleased about it. |
| I | The Magician | Alakazam | Magic Room: held items do nothing | "Ahh... The Magician." Whatever you're holding, it's only for show now. |
| II | The High Priestess | Xatu | Psychic Terrain | "Ahh... The High Priestess." She knows what you'll do next. So do I. |
| III | The Empress | Bellossom | Grassy Terrain | "Ahh... The Empress." Let the garden do the work for once. |
| IV | The Emperor | Tyranitar | A sandstorm | "Ahh... The Emperor." He hates to be kept waiting. Mind the sand. |
| V | The Hierophant | Claydol | Gravity: nothing flies or levitates, and moves hit more often | "Ahh... The Hierophant." Feet on the ground, everyone. Those are the rules. |
| VI | The Lovers | Luvdisc | Every Pokémon gets back a little HP each turn | "Ahh... The Lovers." Be kind to each other. A little, anyway. |
| VII | The Chariot | Rapidash | Sometimes a Pokémon moves first, out of turn | "Ahh... The Chariot." Somebody's in a hurry. |
| VIII | Strength | Machamp | Critical hits come more often (one stage up) | "Ahh... Strength." Hit where it hurts, and it'll hurt twice. |
| IX | The Hermit | Shuckle | Nobody can switch out | "Ahh... The Hermit." Nobody leaves. Make yourself comfortable. |
| X | Wheel of Fortune | Spinda | She turns the other two face up, and both hold | "Ahh... Wheel of Fortune." Why stop at one? |
| XIII | Death | Banette | A Perish Song on the first turn | "Ahh... Death." Don't look so worried. It only means change. |
| XVI | The Tower | Bronzong | Trick Room: the slowest move first | "Ahh... The Tower." Everything topples, and the slowest go first. |
| XVII | The Star | Starmie | Misty Terrain | "Ahh... The Star." Something gentle, for a change. |
| XVIII | The Moon | Lunatone | Every move can miss | "Ahh... The Moon." Nothing's quite where it seems tonight. |
| XIX | The Sun | Solrock | Harsh sunlight | "Ahh... The Sun." Bright, isn't it? Try not to squint. |
| XX | Judgement | Absol | Stat changes wear off at the end of each turn | "Ahh... Judgement." Whatever you build up, it won't last. |
| XXI | The World | Jirachi | Cassia's own card: all three of hers at once | "Ahh... The World." Mine, I'm afraid. All of it. |

**Her title in battle (owner): Tarot Queen,** so she battles as "Tarot Queen Cassia" (TRAINER_CLASS_TAROT_QUEEN; the Garden's old PIKE_MISTRESS class is Linden's HEAD_GARDENER now). You bring your own team (rentals belonged to idea C); an assumption, to change if the owner would rather.

**Built (25 December 2026).** Cassia stands behind the office desk once the casino has reopened (`data/scripts/cassia_table.pory`). Talk to
her and she heals you and runs the table: Croupier Vince, Mae and Iris (three each, levels 46-49), then her (six, 50-52). Before each battle
the three cards are dealt as sprites over the office, under the message box, and you pick one with left, right and A; in battle they're dealt
over the battle scene every three turns. There's no separate velvet screen. Losing costs nothing but the run (FLAG_NO_WHITEOUT). Coins for
each win, if you have a Coin Case (100, 150, 200, then 500), and a Lucky Egg the first time you clear it (FLAG_CASSIA_TABLE_CLEARED).
- The cards: `src/tarot.c` and `include/tarot.h`; their art from `tarot.py install` (`graphics/tarot/`).
- The rules: `KIND_TAROT` in `src/orchid_battle.c` (plus the crit hook in `battle_util.c` and the switch hooks in `CanBattlerEscape` and the AI).
  Rooms, terrain and weather are set with no timer and taken off at the next draw. Death is a Perish Song on everyone out when it's turned.
- Classes, trainers, the office and the flag: `dev_scripts/cassia_table/install.py` (safe to rerun).
- In Cassia's battle every card you pick turns into The World, and the other two are turned with it.

## What waits for what

1. ~~The owner picks a route, a look and a challenge.~~ A, B and A. Linden is the Head Gardener's name, and Cassia is a Tarot Queen. Everything is picked.
2. ~~The Head Gardener's second pass; screens for Cassia's challenge.~~ Done.
3. ~~Linden in the Brain slot; Cassia at the casino.~~ Both built 25 December 2026 (`dev_scripts/battle_garden/install_linden.py`, `dev_scripts/cassia_table/install.py`).
4. Tile mockups of the gardens: shown 25 December 2026 (`dev_scripts/battle_garden/gardens.py`, `mockups/gardens_route_a.png` and
   `mockups/gardens_pieces.png`). Six maps joined by moon gates: Meadow, Lotus pond, Rainforest and Orchid garden to catch in, the
   Pavilion for the six battles, and the Glasshouse for Linden. Existing tiles throughout (General's grass, paths, trees, canopy, water
   and falls; the shrines' benches, lanterns, footbridge and rocks; Moongrove's willows and lily pads). New pieces, each with V1 and
   a V2 depth pass: the moon gate wall, lotus, orchids, orchid arch, pavilion (built from the shrines' solids) and glasshouse glass.
   The owner asked for walls round the sides and bottom too, so each garden reads as a contained garden: side walls show only their
   tiled tops (they run edge-on), the near wall its top and a band of its outer face, with the way out between two piers. Then: moon gates as dark openings with the floor lit at their foot,
   and the near wall and piers rebuilt as solids (`depth.Stage`), piers 3 px proud of the wall with hipped caps, the coping running
   into their sides (`mockups/gardens_walls_closeup.png`). The owner approved them on 25 December 2026.
5. **Built (25 December 2026):** `dev_scripts/battle_garden/install_gardens.py` cuts the six maps out of `gardens.py`'s pictures, so
   nothing was redrawn. Untouched ground stays General's own metatiles, so tall grass, water and flowers still work and animate. Every
   other cell is a metatile of one of two new tilesets: the ground underneath, the new art on top, and shadows in the ground's own darker
   colours. gTileset_BattleGarden is for the four catch gardens (232 tiles, 116 metatiles, 6 palettes) and
   gTileset_BattleGardenPavilion for the pavilion and the glasshouse (234, 113, 5). Collision and elevation come from the maps already
   using each piece; footbridges follow `install_props.py`'s elevations.
   - **The walk:** the guide sends you to the Meadow. Moon gates (north) and the gateways in the near walls (south) join the Meadow,
     Lotus pond, Rainforest and Orchid garden, and you can walk back and forth while catching. The Meadow's gateway asks whether to go
     back to the hall, which ends the challenge. The Orchid garden's moon gate asks whether to go on to the pavilion, which ends the
     catch. So does the Ranger in the Meadow, as do Retire, running out of steps or balls, and catching six.
   - **Rarer farther in:** the Meadow draws only from the outer beds' sets, the Lotus pond 1 in 3 from the inner ones, the Rainforest
     2 in 3, and the Orchid garden only from the inner ones (`GardenDepth` in `src/orchid_garden.c`). The Lotus pond and the
     Rainforest can be fished and surfed.
   - **The battles:** battles 1 to 6 of a set are fought in front of the pavilion, the opponent coming down its steps. Then the far gate
     leads to the glasshouse, where battle 7 waits on the paving: Linden at sets 3 and 7, an elite Trainer otherwise.
   - **What changed from the mockups:** the glasshouse's glints and the palm shadows behind the glass now repeat every pane, to fit the
     tiles. The glasshouse has no mist: both of the game's fogs wash it out (the owner can ask for one).
   - The Meadow and the Pavilion took the old Field's and Court's slots in gMapGroup_BattlePark, so no other map's number moved.
     `dev_scripts/battle_facilities/garden_maps.py` is gone.
   - Tested in the emulator: the whole walk with catches, all six pavilion battles, the glasshouse, a second set, and Linden's silver
     battle with its stamp. The owner hasn't played it.
