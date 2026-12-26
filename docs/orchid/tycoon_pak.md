# Tycoon Pak, part one: Captain Stern and Holon

Status: built and tested (17 December 2026), rewritten in G8 (25 December 2026) with no Delta Pokémon: see "G8" below. This is phase **P1** on the tracker. It ends where Holon is unlocked. Pak's last battle, the bills at Battle Resort and Villa de Pula are part two (**P2**),
which belongs to `battle_resort.md`.

The story is the owner's, from "For later: Tycoon Pak and Tycoon Choi" in `pinestamp_tycoon.md`. What's marked as decided there is kept. The rest was chosen for the owner, who was away, and is listed under "Assumptions".

## In short

A freighter is carrying magnets and copper cable, bought in Tosa, to an island Captain Stern found thirty years ago and has never named. The player follows three receipts to Tycoon Pak, who walks away from it,
and the trail runs out there. Nobody in Tosa sees a Delta Pokémon. So Stern tells how he found the island in a typhoon, but keeps its name: he'll take the player there himself when the time's right. Since G14 that's after Matt, at his home in Corral City (`data/scripts/stern_holon.pory`), and there's no password.

## How it plays out

| Step | Where | What happens | `VAR_PAK_STORY` |
|---|---|---|---|
| 1 | Juran City | **Stern phones.** A freighter's heading out of Tosa with a hold full of magnets | 1, `PAK_STORY_CALLED` |
| 2 | Wavebreak's old dock | **Stern asks for help.** The freighter's going to the place he found, and somebody's sending it machines. Three people in Tosa sold them, and won't talk to the Elite Four | 2, `PAK_STORY_ASKED` |
| 3 | Juran City, Tosa Port and Changu City, in any order | **Three battles** with the sellers: Desmond's lodestones, Priscilla's copper cable, Lim's electromagnets. Beaten, each hands over a receipt, kept as the key item Receipts. All three are stamped with a tiny abacus, on the casino's paper | 2 |
| 4 | The casino's counting room | **The teller knows the stamp.** It's Pak's own, and a freight bill goes out of his account every week, from the cargo hall at Changu Airport | 3, `PAK_STORY_STAMP` |
| 5 | Changu Airport's cargo hall | **Pak, counting crates of magnets,** with a researcher who needs them for a tower. He leaves, and the player battles the researcher. Somebody has cut the same word out of every label | 4, `PAK_STORY_CARGO` |
| 6 | Wavebreak's old dock | **Stern tells the truth about the island,** without naming it. If the player has already seen his map in Corral City (`FLAG_VOYAGE_HOLON`), he says it's Holon and that he'll sail them over. | 5, `PAK_STORY_HOLON` |

**What has to come first:** the Champion's title, Tycoon Lee gone and the casino reopened, and hearing Stern out about Tiksi at the dock (`VAR_TIKSI_STORY` 3). If the player finds Stern before going to Juran City, it starts
at step 2.

**Nothing can be lost or missed.** Stern says where to go next whenever he's asked. Stern still sails to Tiksi all the way through. The
old sailor's list no longer has Holon (G14): Stern's own ship from Wavebreak is the only way there.

## The battles

| Who | Where | Team |
|---|---|---|
| Collector Desmond | Juran City, outside the casino | Aerodactyl 57, Lapras 57, **Probopass** 59 |
| Lady Priscilla | Tosa Port, above the quay | Delcatty 57, Roserade 58, **Sylveon** 58 |
| Gentleman Lim | Changu City, by the Pokémon Centre | Bronzong 57, Porygon2 58, **Magnezone** 59 |
| Scientist Soren | Changu Airport's cargo hall | Klinklang 62, Porygon-Z 62, Metagross 63 |

## What P2 starts from

- **`VAR_PAK_STORY` is 5** (`PAK_STORY_HOLON`) from the moment Stern has given the word. Nothing here uses a higher number, so P2 can carry on from 6.
- **Pak is free.** He was last seen walking out of the cargo hall, unbeaten there and with no new battle. `TRAINER_TYCOON_PAK` is still only his battle in the counting room, so his last one needs a slot of its own.
- **What the player knows:** Pak lends to people with ideas. "Some have a casino. Some have a tower." As he leaves he says he has "a park to look at". Nobody has said which park, where he lives or who pays its bills.
- **What the player doesn't know:** that Faba's tower was Pak's money. The researcher only says a tycoon pays for their work. Faba leaves no papers behind yet, so P2 can add them.
- **Stern's last line** changes once Faba is beaten (`FLAG_HOLON_FABA_DEFEATED`). He says somebody paid for that tower, and to look out for the abacus. It stops once he's shown the papers in P2 (`tycoon_pak_last_battle.md`): `PakStory_EventScript_SternAfter` in
  `data/scripts/tycoon_pak.pory`.
- **The abacus** is Pak's private stamp. It's there to be found again, on the bills at Battle Resort for example.

## What was added

- **No new art and no new maps.** Pak and the researcher already had walking sprites. The cargo hall already had crates with Poké Balls on them.
- **`data/scripts/tycoon_pak.pory`** holds the story. The maps only call it.
- **`Voyage_BufferCode`** in `src/voyages.c` reads a destination's password, so it's only written down in one place. The old seafarer's window (phase 13) can use it for `SEAGALLOP`.
- **One variable,** `VAR_PAK_STORY` (was `VAR_UNUSED_0x40DC`), four trainer slots that were marked free. An old save has all of them at zero.
- **In the debug menu,** "Pak: next step" goes through the six steps, then back to none.

## Tested

17 December 2026, in the emulator, on a save with the debug menu's casino:

- The phone call, and no call without the casino or the talk about Tiksi. Finding Stern first.
- All three owners beaten, with the receipts in the order Changu City, Tosa Port, Juran City. Their lines before, after and at the end.
- The teller, the cargo hall won and lost (lost, the whole scene plays again), and Stern's line at every step.
- (Until G14: two unit tests checked the password, and `DELTA` was typed at the old sailor for the boat to Holon's Mirage Forest. Both are gone with the password.)

Still to come: the owner's play-test, how hard the four battles are with a real team, and the music by ear.

## Assumptions

The owner asked for this to be built without waiting. **Each is easy to change.**

- **It doesn't wait for Matt.** `tiksi.md` has Holon after Matt, but the scene that beats him isn't built, and the password has always worked for any Champion. To make it wait, add `FLAG_TEAM_TORRENT_FINISHED` to
  `PakStory_EventScript_CheckReady`.
- **It waits for the casino,** because the stamp only means something to somebody who knows Pak.
- **Pak doesn't battle here.** His first battle was in the counting room and his last is the end of the game's story, so he sends somebody else.
- **Stern found Holon thirty years ago** and kept it secret, which fits what he says before his battle at the League.
- **The word is given in an ordinary message.** The full-screen window for passwords belongs to phase 13, which isn't built.
- The three owners, the researcher, their teams, the levels and all the words.

## G8: no Delta Pokémon (25 December 2026)

The owner asked for P1 to show no Delta Pokémon, and for the receipt to be a key item.

- **The middle is magnets and cable,** the parts for Holon's tower and its magnetic field (see `holon_card_lore.md` in memory). The sellers keep their slots; their pets are Probopass, Sylveon and Magnezone,
  and the cargo hall's is a Magnemite.
- **Soren is a Scientist** with the Holon Researcher's picture, so Holon isn't named before Stern names it. He says the magnets are for a tower that "will change everything we know about Pokémon".
- **Stern's reveal** no longer explains Delta Pokémon, and **the Krabby is gone**: `FLAG_PAK_STORY_RECEIVED_KRABBY` is free again (`FLAG_UNUSED_0x1E3 // FREE`).
- **Receipts** (`ITEM_RECEIPTS`, 732, Letter's old id and icon) is one key item, given with the first receipt. Beating a seller again gives it back if it's missing. A save partway through P1 from before G8 won't have it
  until then.
- **P1 no longer ends with `DELTA`:** G14 took the word out, with Holon itself, from the old sailor's list. Stern names Holon and sails the player there himself from his home in Corral City, after Matt.
- **Not changed:** Stern's own League team still has Delta Pokémon, and Pak's last team (after Holon) a Delta Persian.
- **Pak's bank** is the Tosa Mercantile Bank. It lent Marlin Co. its money (the files in the Industrial Park's Unit 1 office), lends an umbrella in Timah City, and Pak brings its bill to City Hall's dinner.
- Tested headless: `dev_scripts/g8_tycoons/play.py` (tests `p1`, `marlin`, `umbrella`, `dinner`).
