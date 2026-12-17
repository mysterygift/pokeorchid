# Tycoon Pak, part two: his guards and the last battle

Status: a plan (17 December 2026), nothing built. This is phase **P2** on the tracker. It picks up where `tycoon_pak.md` (part one, **P1**) leaves off, and ends the game's story.

The rooms, the town and what the villa brings to it are built already: see `battle_resort.md`.

## Decided (the owner)

- Pak is the money behind the Battle Park, and **beating him ends the game's story.** It comes after everything else: Matt, Holon and Choi.
- **The Spire Tycoon is a red herring.** It's cleared up in the Spire's lobby, so nobody has to climb 100 floors. What gives Pak away is who pays the bills, and those go to Battle Resort.
- He hides in **Villa de Pula**, and the player **fights through his guards**: eight, in seven battles.
- He disappears, vowing to return, but first hands over **the keys**.

## How it plays out

`VAR_PAK_STORY` carries on from P1's 5 (`PAK_STORY_HOLON`).

| Step | Where | What happens | `VAR_PAK_STORY` |
|---|---|---|---|
| 1 | Wavebreak's old dock | **Captain Stern has Faba's papers.** Holon's head of research sent them. Somebody paid for that whole tower, and every page has the abacus on it. Pak said he had "a park to look at" | 6, `PAK_STORY_PAPERS` |
| 2 | Battle Park | **Everybody points up.** Ask who owns the park and people say "the Tycoon", and look at the Spire | 6 |
| 3 | The Spire's lobby | **The guide laughs.** The Spire Tycoon has never had any money, only a title. The bills go to the resort, every week | 7, `PAK_STORY_PARK` |
| 4 | The Cove Inn | **The man with the wrong letters.** He's been given one of the villa's again. It's a bill for the Battle Park, with an abacus on it | 8, `PAK_STORY_BILLS` |
| 5 | The headland | **The guards,** from the little bridge to the villa's own rooms | 8 |
| 6 | The trophy room | **Pak,** and the keys | 9, `PAK_STORY_KEYS` |

- **Stern says where to go next** whenever he's asked, so nobody gets stuck.
- **Steps 2 to 4 are talk, with no battles.** A player who knows the island can do them in a few minutes.
- **Before step 4 nothing changes at the resort.** The guards turn people away, as they do now, and a player who goes there early learns only that the owner isn't receiving visitors.

## What has to come first: one check

`PakStory_EventScript_CheckLastPart`, in `data/scripts/tycoon_pak.pory`, is the only place that decides whether step 1 can start. It needs all three:

| | How it's told |
|---|---|
| Part one is finished | `VAR_PAK_STORY` is 5 |
| Faba is beaten | `FLAG_HOLON_FABA_DEFEATED` |
| **Choi is beaten for good (C2)** | **Not built.** Until it is, the check always says no |

Choi's line gets a name of its own, `PakStory_EventScript_ChoiIsFinished`, so C2 only has to change that one script to look at its own flag. It covers Matt too, as Choi's part two only opens once Matt is beaten.

**P2 stays off `dev` until that line is real.** The debug menu can start any step without it.

## The guards

| | Where | Who | What happens |
|---|---|---|---|
| 1 | The little bridge | Black Belt | Turns everyone away until step 4. Then it's the first battle |
| 2 | The villa's steps | Ace Trainer | Can't be avoided, even by surfing. **Beating them opens the villa's front door** |
| 3 | The gravel garden | Ace Trainer | Walks up and down, and sees a few squares ahead. Can be slipped past |
| 4 | The poolside | Black Belt | Off duty by the loungers. Only battles if you talk to them, and say yes |
| 5, 6 | The hall | Two Ace Trainers | A double battle in front of the inner doors. They're standing there because the doors have **two locks** |
| 7 | The lounge | Black Belt | Has one key. Under a dust sheet, and looks like furniture until you walk past |
| 8 | The bedroom | Expert | Has the other key. Beaten, they let you lie down, and the bed heals the team |

- **Five battles have to be fought:** 1, 2, 5 and 6 together, 7 and 8. The two keys are why the lounge and the bedroom can't be skipped.
- **Beaten guards stay beaten.** Walk back to the Inn, heal, and carry on. If Pak wins, only his battle has to be fought again.
- **Nobody gets shut in.** Every door that has opened stays open.
- **The villa is somebody else's until the end.** Dust sheets, the catalogue and the stands can be looked at but not used before the player has the keys.

## The battles

Matt and Faba are Lv 70 to 72, the café's four guests 68 to 70, and Choi is still to come. Only Cynthia goes higher today, at 74.

| Who | Pokémon | Levels |
|---|---|---|
| Bridge and poolside | 3 each | 70 to 71 |
| Steps and garden | 4 each | 70 to 72 |
| The hall's pair | 3 each, as a double battle | 71 to 72 |
| Lounge | 4 | 72 |
| Bedroom | 4 | 72 to 73 |
| **Pak** | **6** | **74 to 76** |

**Pak's team** is the four he had in the casino, grown up, and two he couldn't resist:

| | Level | Why |
|---|---|---|
| Klefki | 74 | It has the villa's keys on it |
| Sableye | 74 | Eats gems |
| Carbink | 74 | Is one |
| **Delta Persian** | 75 | The steel Persian from part one was sold. He kept the better one |
| Grimmsnarl | 75 | His last Pokémon in the casino |
| **Gholdengo** | 76 | A thousand coins that stood up and walked |

- All six get good moves, held items and full IVs, and he carries three Full Restores.
- Most of them are Steel, Fairy or Dark. Fire, Ground and Steel moves do well, so a player who loses knows what to try.
- **If Choi's battle ends up above 74,** Pak's goes up to stay two levels ahead.

## What Pak says

Plain, short and a little sad. He isn't Matt: he never hurt anybody himself, he only paid for it.

- **Before:** he's been expecting somebody to send him a bill. He lent Lee a casino, Faba a tower and Haru a park. Two were mistakes, and he'd like to know which one the player is.
- **After:** the park was the only one he did for the fun of it, and the only one that never made any money. He never sat by the pool. He never even took the sheets off.
- **The keys:** the villa should belong to somebody who'll have people round. Then he vows to be back, with a better offer, and leaves by the front door.
- **Haru didn't know.** Nothing Haru has said needs changing.

## Afterwards

- The keys set `FLAG_VILLA_KEYS`, which takes the guards away, and the town starts to grow as it does now with the debug menu's keys.
- **One guard stays on as the villa's doorkeeper.** Another turns up at the café, and a third on the beach.
- The man at the inn finally gets his own letters. The guide at the Spire, Stern, the counting room's teller and the rich boy in the park each get a new line.
- **The Spire Tycoon,** if the player ever gets to the top, mentions being mistaken for a banker.

## What it needs

| | |
|---|---|
| **Maps** | None. The resort and the villa's four rooms, with people added |
| **New art** | One small sprite: a guard-sized thing under a dust sheet, in the colours of the sheets already in the rooms. Two passes, like everything else |
| **Trainers** | Nine slots from the 209 marked free: eight guards and Pak |
| **Save** | Nothing new. `VAR_PAK_STORY` has the story, the trainers' own flags say who's beaten, and `FLAG_VILLA_KEYS` is there already |
| **Scripts** | `data/scripts/tycoon_pak.pory`, beside part one's |
| **Music** | The last battle uses the FireRed Champion's theme, which no battle in the game uses now |
| **Debug menu** | "Pak: next step" goes on through the new steps. "Villa: keys, or start over" stays |

**Maps it touches:** Wavebreak Town's dock (through part one's script), Pokétopia Park, the Battle Spire's lobby, the Cove Inn, Battle Resort, the villa's four rooms and Holon's research tower (one line).

## To test

- Every step in order, and each place visited too early.
- The check says no for each of its three reasons, one at a time.
- Surfing round the bridge, to the beach below the steps and to the spring. None should reach the villa without beating guard 2.
- The hall's double battle with a team of one, and with only one Pokémon still standing.
- Losing to each guard and to Pak, then coming back.
- The rooms' furniture code with people in the rooms: battles in a secret base room are new. Then the keys, the sheets off, and a room furnished as usual.
- The keys from the debug menu with no story played, and the other way round.
- A save where the player had the debug keys before P2.

## Assumptions

Made without asking the owner. **Each is easy to change.**

- **Stern already has Faba's papers,** so nobody has to sail back to Holon to pick them up. The player is at his dock anyway, coming back from Tiksi.
- **The two keys,** and which guards have them.
- **The villa's door opens when guard 2 is beaten,** because the guard has been told to let in anybody who can manage it.
- **No credits afterwards.** They've been shown at the League, and the villa is the reward.
- **Pak can't be battled again.** He's gone, vowing to return.
- **Each guard gets a short first name,** chosen when they're built.
- The guards' classes, the teams, the levels, the music and all the words.
