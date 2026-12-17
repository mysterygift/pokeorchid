# Tycoon Pak, part one: Captain Stern and Holon

Status: built and tested (17 December 2026). This is phase **P1** on the tracker. It ends where Holon is unlocked. Pak's last battle, the bills at Battle Resort and Villa de Pula are part two (**P2**),
which belongs to `battle_resort.md`.

The story is the owner's, from "For later: Tycoon Pak and Tycoon Choi" in `pinestamp_tycoon.md`. What's marked as decided there is kept. The rest was chosen for the owner, who was away, and is listed under "Assumptions".

## In short

Somebody is selling Holon's Delta Pokémon in Tosa. Captain Stern recognises them, and has kept quiet about Holon for thirty years. The player follows three receipts to Tycoon Pak, who walks away from it, and
the trail runs out there. So Stern gives up the secret: the word `DELTA`, for the old sailor in Wavebreak Town.

## How it plays out

| Step | Where | What happens | `VAR_PAK_STORY` |
|---|---|---|---|
| 1 | Juran City | **Stern phones.** There's a steel Persian on a lead in the street | 1, `PAK_STORY_CALLED` |
| 2 | Wavebreak's old dock | **Stern asks for help.** Three Delta Pokémon have been sold in Tosa, and their owners won't talk to the Elite Four | 2, `PAK_STORY_ASKED` |
| 3 | Juran City, Tosa Port and Changu City, in any order | **Three battles** with the owners, each with one Delta Pokémon. Beaten, each hands over a receipt. All three are stamped with a tiny abacus, on the casino's paper | 2 |
| 4 | The casino's counting room | **The teller knows the stamp.** It's Pak's own, and money still comes in for him every week from the cargo hall at Changu Airport | 3, `PAK_STORY_STAMP` |
| 5 | Changu Airport's cargo hall | **Pak, counting boxes,** with a researcher. He leaves, and the player battles the researcher. Somebody has cut the same word out of every label | 4, `PAK_STORY_CARGO` |
| 6 | Wavebreak's old dock | **Stern tells the truth about Holon,** and gives the player `DELTA`. He also offers a Delta Krabby from the boxes, at Lv. 30 | 5, `PAK_STORY_HOLON` |

**What has to come first:** the Champion's title, Tycoon Lee gone and the casino reopened, and hearing Stern out about Tiksi at the dock (`VAR_TIKSI_STORY` 3). If the player finds Stern before going to Juran City, it starts
at step 2.

**Nothing can be lost or missed.** Stern says where to go next whenever he's asked, and repeats the word for good. The Krabby waits until there's room for it, and can be turned down and asked for later. Stern still sails
to Tiksi all the way through. `DELTA` still works for any Champion who types it, as it did before.

## The battles

| Who | Where | Team |
|---|---|---|
| Collector Desmond | Juran City, outside the casino | Aerodactyl 57, Lapras 57, **Delta Persian** 59 |
| Lady Priscilla | Tosa Port, above the quay | Delcatty 57, Roserade 58, **Delta Eevee** 58 |
| Gentleman Lim | Changu City, by the Pokémon Centre | Bronzong 57, Porygon2 58, **Delta Dragonair** 59 |
| Holon Researcher Soren | Changu Airport's cargo hall | **Delta Flygon** 62, **Delta Golduck** 62, **Delta Metagross** 63 |

## What P2 starts from

- **`VAR_PAK_STORY` is 5** (`PAK_STORY_HOLON`) from the moment Stern has given the word. Nothing here uses a higher number, so P2 can carry on from 6.
- **Pak is free.** He was last seen walking out of the cargo hall, unbeaten there and with no new battle. `TRAINER_TYCOON_PAK` is still only his battle in the counting room, so his last one needs a slot of its own.
- **What the player knows:** Pak lends to people with ideas. "Some have a casino. Some have a tower." As he leaves he says he has "a park to look at". Nobody has said which park, where he lives or who pays its bills.
- **What the player doesn't know:** that Faba's tower was Pak's money. The researcher only says a tycoon pays for their work. Faba leaves no papers behind yet, so P2 can add them.
- **Stern's last line** changes once Faba is beaten (`FLAG_HOLON_FABA_DEFEATED`). He says somebody paid for that tower, and to look out for the abacus. It stops once he's shown the papers in P2 (`tycoon_pak_last_battle.md`): `PakStory_EventScript_SternAfter` in
  `data/scripts/tycoon_pak.pory`.
- **The abacus** is Pak's private stamp. It's there to be found again, on the bills at Battle Resort for example.

## What was added

- **No new art and no new maps.** Pak, the Holon Researcher and Delta Krabby already had walking sprites. The cargo hall already had crates with Poké Balls on them.
- **`data/scripts/tycoon_pak.pory`** holds the story. The maps only call it.
- **`Voyage_BufferCode`** in `src/voyages.c` reads a destination's password, so it's only written down in one place. The old seafarer's window (phase 13) can use it for `SEAGALLOP`.
- **One variable,** `VAR_PAK_STORY` (was `VAR_UNUSED_0x40DC`), one flag, `FLAG_PAK_STORY_RECEIVED_KRABBY` (was `FLAG_UNUSED_0x1E3`), and four trainer slots that were marked free. An old save has all of them at zero.
- **In the debug menu,** "Pak: next step" goes through the six steps, then back to none.

## Tested

17 December 2026, in the emulator, on a save with the debug menu's casino:

- The phone call, and no call without the casino or the talk about Tiksi. Finding Stern first.
- All three owners beaten, with the receipts in the order Changu City, Tosa Port, Juran City. Their lines before, after and at the end.
- The teller, the cargo hall won and lost (lost, the whole scene plays again), and Stern's line at every step.
- The Krabby turned down, taken into the party, sent to a box, and refused with every box full.
- Two unit tests check that the password read out is the one the sailor takes.
- `DELTA` typed on the keyboard screen at the old sailor, and the boat taken to Holon's Mirage Forest.

Still to come: the owner's play-test, how hard the four battles are with a real team, and the music by ear.

## Assumptions

The owner asked for this to be built without waiting. **Each is easy to change.**

- **It doesn't wait for Matt.** `tiksi.md` has Holon after Matt, but the scene that beats him isn't built, and the password has always worked for any Champion. To make it wait, add `FLAG_TEAM_TORRENT_FINISHED` to
  `PakStory_EventScript_CheckReady`.
- **It waits for the casino,** because the stamp only means something to somebody who knows Pak.
- **Pak doesn't battle here.** His first battle was in the counting room and his last is the end of the game's story, so he sends somebody else.
- **Stern found Holon thirty years ago** and kept it secret, which fits what he says before his battle at the League.
- **The word is given in an ordinary message.** The full-screen window for passwords belongs to phase 13, which isn't built.
- **The Delta Krabby is a thank-you,** and becomes a Kingler like Stern's.
- The three owners, the researcher, their teams, the levels and all the words.
