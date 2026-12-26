# Tycoon Pak, part two: his guards and the last battle

Status: **built, tested and on `dev` (17 December 2026).** This is phase **P2** on the tracker. It picks up where `tycoon_pak.md` (part one, **P1**) and `tycoon_choi_part_two.md` (**C2**) leave off, and ends the game's story.

The rooms, the town and what the villa brings to it are built already: see `battle_resort.md`.

## Decided (the owner)

- Pak is the money behind the Battle Park, and **beating him ends the game's story.** It comes after everything else: Matt, Holon and Choi.
- **The Spire Tycoon is a red herring.** It's cleared up in the Spire's lobby, so nobody has to climb 100 floors. What gives Pak away is who pays the bills, and those go to Battle Resort.
- He hides in **Villa de Pula**, and the player **fights through his guards**: eight, in seven battles.
- He disappears, vowing to return, but first hands over **the keys**.

## How it plays out

Three flags have the trail, and the trainers' own flags say who's beaten. `FLAG_VILLA_KEYS` ends it.

| Step | Where | What happens | Sets |
|---|---|---|---|
| 1 | Wavebreak's old dock | **Captain Stern has Faba's papers.** Holon's head of research sent them. Somebody paid for that whole tower, and every page has the abacus on it. Some of the Battle Park's bills got in with them | `FLAG_PAK_LAST_PAPERS` |
| 2 | Battle Park | **Everybody points up.** Ask who owns the park and people say "the Tycoon", and look at the Spire | |
| 3 | The Spire's lobby | **The guide laughs.** The Spire Tycoon has never had any money, only a title. The bills go to the resort, every week | `FLAG_PAK_LAST_PARK` |
| 4 | The Cove Inn | **The man with the wrong letters.** He's been given one of the villa's again. It's a bill for the Battle Park, with an abacus on it | `FLAG_PAK_LAST_BILLS` |
| 5 | The headland | **The guards,** from the little bridge to the villa's own rooms | |
| 6 | The trophy room | **Pak,** and the keys | `FLAG_VILLA_KEYS` |

- **Stern says where to go next** whenever he's asked, so nobody gets stuck.
- **Steps 2 to 4 are talk, with no battles.** A player who knows the island can do them in a few minutes.
- **Before step 4 nothing changes at the resort.** The guards turn people away, as they do now, and a player who goes there early learns only that the owner isn't receiving visitors.

## What has to come first

`PakLast_EventScript_CheckReady`, in `data/scripts/tycoon_pak_last.pory`, is the only place that decides whether step 1 can start. It needs all three:

| | How it's told |
|---|---|
| Part one is finished (P1) | `VAR_PAK_STORY` is `PAK_STORY_HOLON` |
| Faba is beaten | `FLAG_HOLON_FABA_DEFEATED` |
| Choi is beaten for good (C2) | `FLAG_TYCOON_CHOI_FINISHED`, which covers Matt too: Choi's part two only opens once Matt is beaten |

**What Stern says, in order,** whenever he's talked to:

1. **The papers,** the first time all three are done. Nothing else in that talk but the offer to sail.
2. **After that:** where to look next for Pak, then the word in Team Torrent's log if Newmoon Island hasn't been found. (G8 took the Krabby out.)
3. **Last, always:** shall we sail for Tiksi?

His old line, about keeping an eye open for the abacus, stops once he's shown the papers.

Pak is two levels ahead of Choi's last battle (Lv 72 to 74). Keep it that way if Choi's team changes.

## The guards

| | Where | Who | What happens |
|---|---|---|---|
| 1 | The little bridge | Black Belt Boon Leng | Turns everyone away until step 4. Then it's the first battle |
| 2 | The villa's steps | Ace Trainer Farah | Can't be avoided, even by surfing. **Beating them opens the villa's front door** |
| 3 | The gravel garden | Ace Trainer Kelvin | Walks up and down, and sees a few squares ahead. Can be slipped past |
| 4 | The poolside | Black Belt Siva | Off duty, with feet in the pool. The way there is round the back of the house. Only battles if you talk to them, and say yes |
| 5, 6 | The hall | Ace Trainers Marcus and Nadia | A double battle in front of the inner doors. They're standing there because the doors have **two locks**. A player with one Pokémon to send out battles them one after the other |
| 7 | The lounge | Black Belt Zul | Has one key. Under a dust sheet, and looks like furniture until you walk past or press A |
| 8 | The bedroom | Expert Mr Koh | Has the other key. Beaten, they let you lie down, and the bed heals the team |

- **Five battles have to be fought:** 1, 2, 5 and 6 together, 7 and 8. The two keys are why the lounge and the bedroom can't be skipped.
- **Beaten guards stay beaten.** Walk back to the Inn, heal, and carry on. If Pak wins, only his battle has to be fought again.
- **Nobody gets shut in.** Every door that has opened stays open.
- **The villa is somebody else's until the end.** Dust sheets, the catalogue and the stands can be looked at but not used before the player has the keys.

## The battles

Matt and Faba are Lv 70 to 72, the café's four guests 68 to 70, and Choi 72 to 74. Cynthia goes up to 74 as well.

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
| **Delta Persian** | 75 | Kept since part one. G8 took the sold one out, and this one, after Holon, stays |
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
- The man at the inn finally gets his own letters. The guide at the Spire, Stern and the rich boy in the park each get a new line. The teller in the casino's counting room has had a letter from Pak, to close the account.
- **The Spire Tycoon,** if the player ever gets to the top, mentions being mistaken for a banker.

## What it needs

| | |
|---|---|
| **Maps** | None. The resort and the villa's four rooms, with people added |
| **New art** | None. The guard under the dust sheet is a fifth sheeted chair, from the four already in the lounge |
| **Trainers** | Nine slots that were marked free: 592 to 600 |
| **Save** | Three flags nothing used: 0x29E to 0x2A0. No new variable |
| **Scripts** | `data/scripts/tycoon_pak_last.pory`, a file of its own. The hidden guard is in `src/villa.c` |
| **Music** | The last battle uses the FireRed Champion's theme, which no battle in the game uses now |
| **Debug menu** | "Pak's end: next step": the papers, the park, the bills, every guard beaten, back to the start. "Villa: keys, or start over" stays |

**Maps it touches:** Wavebreak Town's dock, Pokétopia Park, the Battle Spire's lobby, the Cove Inn, Battle Resort, the villa's four rooms and Holon's research tower (one line).

## Tested in the emulator

- **The whole story,** from Stern's papers to the keys, without the debug menu's steps, on a save where Holon, Faba and Choi are finished. With any one of those missing, it doesn't start.
- Everything Stern says, before, during and after, with and without the Krabby and the log. (The Krabby is gone since G8.)
- Every step of the trail, and the bridge, the steps and the villa's rooms visited too early.
- All eight guards and Pak beaten. The hall as a double battle, and one after the other with one Pokémon.
- The garden guard seeing the player. The poolside guard told no, then yes.
- The inner doors with no keys, one and two. The dust sheet from all four sides.
- Losing to Pak and to every guard in turn: whoever was beaten before stays beaten, and the same battle is waiting. In the hall with one Pokémon, beating Marcus and losing to Nadia leaves only Nadia.
- A save from the build before this one, with the debug menu's keys: it loads, the villa is still the player's, and there are no guards. Stern never brings the papers on a save like that. To play the story on it, use "Pak's end: next step" until it says "back to the start", which takes the keys and furniture away.
- Saving in the lounge with the guard still hidden, and loading it.
- The sheets, the catalogue and the bed refuse the player before it's their turn, and the sheets come off once the keys are theirs.
- The debug menu's steps, its keys, and going back to the start.
- The unit tests for the villa, the contest hall and the ribbons.

**Not tested:**

- Surfing round the bridge. The steps' guard was checked by coming down from the villa instead, with the story not started.
- How hard the battles are. The test beat them by setting the other side's HP to 1.

## Assumptions

Made without asking the owner. **Each is easy to change.**

- **Stern already has Faba's papers,** so nobody has to sail back to Holon to pick them up. The player is at his dock anyway, coming back from Tiksi.
- **The two keys,** and which guards have them.
- **The villa's door opens when guard 2 is beaten,** because the guard has been told to let in anybody who can manage it.
- **No credits afterwards.** They've been shown at the League, and the villa is the reward.
- **Pak can't be battled again.** He's gone, vowing to return.
- **The guards' names.**
- The guards' classes, the teams, the levels, the music and all the words.
