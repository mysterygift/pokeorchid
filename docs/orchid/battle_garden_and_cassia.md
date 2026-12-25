# The Battle Garden's gardens, its Head Gardener, and Cassia's table at the casino

Status: **planned, waiting for the owner's picks (25 December 2026).** It follows from S13 (`sevii.md`). Cassia was built as the Pike's Frontier
Brain, and in Orchid that slot is the Battle Garden's. The owner's answer:

> It should look much more like a series of Gardens then that the player moves through. Maybe put Cassia as the new manager of the Casino in
> Juran City and create some new luck based battle type for her as a challenge? And then we can create a new Head Gardener to lead the battle
> garden. They can be the head of the Tosa Reserve Pokémon Rangers. She moved over here from Almia to run the reserve by her colleague
> Professor Hastings (the professor from Almia).

So there are three pieces. **Owner** marks the owner's own decisions. The rest is a suggestion.

## 1. The Battle Garden as a series of gardens

**Today:** the guide in the Garden's hall sends you to `BattleGarden_Field`, one square field of tall grass with a hedge (a placeholder from
`dev_scripts/battle_facilities/garden_maps.py`). You catch up to six Pokémon with 15 Park Balls in 400 steps, then fight seven Trainers in
`BattleGarden_Court`, which is the Battle Tower's room. The court's seasons turn every two turns. The Head Gardener ends sets 3 and 7.

**The idea:** you walk through the Tosa Reserve's show gardens, one gate after another, planted by its Rangers. Each garden is a habitat of
Tosa or one of Singapore's gardens. Three ways a set could run (`mockups/garden_routes.png`):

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
- At the visitor centre at Kantu Falls (W6c), where the Rangers explain the habitats.
- In Palm's quests (G7), she's the Ranger who opens a new area as a reward.
- On the phone after you beat her, with a line about Hastings.

**Looks (`mockups/head_gardener.png`), first pass only:** A, Reserve green (the Ranger uniform in forest green and khaki); B, Almia veteran
(the red Almia jacket, navy shorts, a Capture Styler); C, Scout leader (khaki with an orchid-pink neckerchief and a field cap). The one
picked gets her own details drawn on top, and a perspective and shading pass.

**Still to choose:** her name. Suggestions: **Linden**, **Sorrel** or **Hazel**.

**Her team:** a Ranger's partners from all over the reserve rather than one type, at the Garden's flat level. To be written once she's picked.

## 3. Cassia at the casino

**Who:** Cassia leaves the Garden and becomes the casino's **new manager** in Juran City. The office already has an unnamed "new manager" at
the desk once the casino reopens (`JuranCasino_Office`, after `JURAN_CASINO_REOPENED`), whom the city chose after Tycoon Lee. Cassia takes
her place and her lines, with her own sprite and picture (both already made).

**Her challenge:** a room off the casino floor where you battle her croupiers, then her. You win coins, and your first full run wins a
prize from her. Three ways luck could come in (`mockups/cassia_table.png`):

| | What happens |
|---|---|
| **A. The cards** *(recommended)* | Before each battle she deals three cards face down and you turn one over. Each card is a rule for that battle, for both sides: The Sun (harsh sun), The Tower (Trick Room), The Moon (every move can miss), The Wheel (your lead swapped at random), The Star (both sides heal each turn), and so on. Her own battle uses all three |
| **B. The wheel** | The casino's lucky wheel spins every third turn and lands on a weather, a terrain, Gravity, Trick Room, or every stat reset |
| **C. High stakes** | Bet coins before each battle and pull a slot machine for a team of three rentals. Each win doubles the pot, and you can walk away or bet it all. Her battle is double or nothing |

**Still to choose:** her title in battle. "Pike Mistress" no longer fits; suggestions are **Fortune Teller**, **Casino Manager** or
**Croupier**. And whether your own team or rentals are used (C is rentals; A and B could be either).

**Where it's built:** the casino's games are in `src/casino_games.c` and its rules in `src/casino_rules.c`. The battle rules can follow the
Garden's seasons, which change a battle each turn (`src/orchid_battle.c`).

## What waits for what

1. The owner picks a route for the gardens, a look and a name for the Head Gardener, and a challenge and a title for Cassia.
2. Then: tile mockups of the gardens; the Head Gardener's second pass; screens for Cassia's challenge.
3. Built in this order: the Head Gardener into the Brain slot (so nothing is left without one), Cassia at the casino, then the gardens.
