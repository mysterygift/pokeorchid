# Tycoon Choi, part one: the Meridian Star and Eon Island

Status: built and tested (17 December 2026), rewritten in G8 (25 December 2026) with no carrots: see "G8" below. This is phase **C1** on the tracker. It ends where Eon Island is unlocked. Part two (**C2**), in Tiksi, unlocks Newmoon and Fullmoon Islands and belongs to `tiksi.md`.

The story is the owner's, from "For later: Tycoon Pak and Tycoon Choi" in `pinestamp_tycoon.md`. What's there is kept: Choi is a shipping magnate who carried Team Torrent's smuggled Pokémon, is after a pair of Pokémon from an
island on no chart, is stopped on a ship at Tosa Port, is battled and gets away, and leaves the captain's chart behind with the password on it. Since G8 the trail is his shipping line's gold star, and he's cold and quiet, not a joke.
The rest was chosen for the owner, who was away, and is listed under "Assumptions".

## In short

At the casino, Choi's alibi was "I was in Telok all evening, seeing about a ship". It was true. The player follows a crate stamped with Meridian Lines' gold star from Telok Town to his ship, the Meridian
Star, at Tosa Port, gets aboard by delivering it, and stops Choi from sailing for Latias and Latios. A quiet girl turns up along the way. She never speaks, and she isn't a girl.

## How it plays out

| Step | Where | What happens | `VAR_CHOI_STORY` after |
|---|---|---|---|
| 1 | Telok Town, on the road to Palm's lab | **A quiet girl is standing in a sailor's way.** He's Bakri, a deckhand, carrying a crate with the star on. The player battles him and he goes, finished. The girl opens the crate: a silk net, for something that flies. When the player looks up, she's gone | 1, `CHOI_STORY_CRATE` |
| 2 | Tosa Port, the gangway | **The guard lets nobody aboard,** until he sees the star on the crate | 2, `CHOI_STORY_ABOARD` |
| 3 | The ship's passage and cabins | A sailor to battle or slip past, then the First Mate, who's standing on the stairs to the hold and has to be beaten. The captain is shut in Cabin 1, and says what Choi is after. The other cabins have the cook, two cleaners to battle and some clues | 2 |
| 4 | The hold | **Tycoon Choi,** among empty crates with air holes and two empty cages. Beaten, Choi goes over the side to a waiting boat, and drops the captain's chart. There's a word on it: `SOULDEW` | 3, `CHOI_STORY_CHART` |
| 5 | Tosa Port's jetty | **The quiet girl looks at the chart,** gives it back, and flies home. She was Latias. The captain has the ship back, and tells the player about the island | 4, `CHOI_STORY_EON` |

**What has to come first:** the Champion's title, with Tycoon Lee gone and the casino reopened. It doesn't matter how far Pak's story has got.

**Nothing can be lost, and nothing that matters can be missed.** The sailor and the girl wait in Telok Town until he's beaten. Lose to anybody and they're still there. The ship can be left and boarded again until Choi is beaten.
Then everybody goes ashore except the two cleaners, and once the player leaves there's no going back aboard. The captain stays on the jetty for good, and repeats the word. `SOULDEW` still works for any Champion who types it, as it did before.

## The battles

| Who | Where | Team |
|---|---|---|
| Sailor Bakri | Telok Town | Machamp 57, Tentacruel 57, Pelipper 58 |
| Sailor Dinesh | The ship's passage | Golduck 59, Poliwrath 59, Barraskewda 60 |
| Sailor Phillip and Sailor Leonard | Cabin 5, not needed | Tentacruel and Machamp 58; Pelipper and Quagsire 58 |
| Sailor Osman, the First Mate | On the stairs to the hold | Walrein 60, Toxapex 60, Kingdra 61 |
| **Tycoon Choi** | The hold | Honchkrow 62, Krookodile 62, Gyarados 63, Hydreigon 63, **Kingambit** 65 |

Choi's team is dark and patient, a boss's team (G8). Part two's is the same Pokémon, stronger, with Tyranitar and a Mega Gyarados.

## What C2 starts from

- **`VAR_CHOI_STORY` is 4** (`CHOI_STORY_EON`) from the moment the captain has explained the chart. Nothing here uses a higher number, so C2 can carry on from 5. C2 should wait for it to be 4 as well as for
  `FLAG_TEAM_TORRENT_FINISHED`.
- **Choi got away,** by boat, unhurt and still eating. The player has beaten Choi once. `TRAINER_TYCOON_CHOI` is that battle, so the last one needs a slot of its own, and a higher level: this team stops at 65, and Matt's is 70 to 72.
  Take one marked `// FREE` in `opponents.h`, but not 592 to 600: Pak's last battle has those, on `claude/battle-resort-villa`.
- **Choi has no ship.** The captain took the Meridian Star back, and sanded the star off her bow. Choi said there's always another boat, that Team Torrent has a good many, and that they'll be going cheap before long.
- **The player has heard that Choi knows a quiet pier** where nobody asks questions. A letter in Cabin 4 says the same, and is signed "F." Neither says where it is, and nobody has said Furong or Tiksi. The letter can be C2's clue.
- **Nothing here mentions** bad dreams, Darkrai, Cresselia, or anybody sleeping badly. That's still C2's to tell.
- **The trail** is Meridian Lines' gold star, four points like a compass, on crates and boats. Part two's crates wash up empty in Tiksi.
- **The quiet girl** is Latias and has flown home to Eon Island. She's free to turn up again, or not to.
- **What Choi says about the player:** "the Champion. Lee's little problem." He never forgets who cost him money.
- **Bakri,** the deckhand, is ruined afterwards: back in Telok once the story reaches `CHOI_STORY_EON`, the girl gone, his life in pieces. Nobody touched him.

## For whoever works on this next

- **The scripts** are all in `data/scripts/tycoon_choi.pory`. The maps only call in: `TelokTown`, `TosaPort`, and the ship, which is `SSTidalCorridor`, `SSTidalRooms` and `SSTidalLowerDeck`.
- **The old cruise is gone.** Its scripts, its step counter in `field_control_avatar.c` and its places on the region map were left over from Emerald and nothing reached them. The ship's maps now count as Tosa Port.
- **Slots used again:** `VAR_CHOI_STORY` is `0x40E5`. The three sailors are trainers 294, 255 and 256, and the cleaners keep 494 and 495. All five only appeared on the old cruise.
- **The captain's sprite** (`OBJ_EVENT_GFX_CAPTAIN`) was left out of this game with the other FireRed ones, so it was invisible. It's been brought over, like the chef's and the clerk's.
- **Debug menu:** "Choi: next step" goes through the five steps and back to none.

## Tested

17 December 2026, in the emulator, on a save with the debug menu's casino:

- The scene in Telok Town, and no scene without the Champion's title or the reopened casino.
- Losing to the sailor, the First Mate and Choi. Each time, the story stays where it was and they can be battled again.
- Boarding, leaving and boarding again. Every cabin, every sign, and all five battles aboard.
- The end on the jetty, both straight off the ship and after coming back to Tosa Port on foot. The captain's lines before and after the word has been used.
- `SOULDEW` typed on the keyboard screen at the old sailor, and the boat taken to Eon Island.
- Saving aboard and loading again, and the region map aboard.
- Again after merging Tiksi phases 7 and 8 and ranch phases 11 to 13: Telok, the end aboard and on the jetty, and all three of the old sailor's words (`SEAGALLOP`, `DELTA`, `SOULDEW`) in one save. No slot, variable or sprite of this story had to move.
- Straight on into part two, in one unbroken run: see "Tested" in `tycoon_choi_part_two.md`.

Still to come: the owner's play-test, how hard the battles are with a real team, and the music by ear.

## Assumptions

The owner asked for this to be built without waiting. **Each is easy to change.**

- **The quiet girl is new.** Latias takes a person's shape in other stories, and somebody had to mind about the pair. She uses a walking sprite that was already in the game.
- **Choi hasn't caught anything.** The cages are empty and the ship hasn't sailed, so both Pokémon are still on the island.
- **It doesn't wait for Pak's story,** or for anything in Tiksi. Both tycoons have to be dealt with before Pak's last battle anyway.
- **The ship is the one already at the jetty,** and inside it's the old S.S. Tidal, which nothing in the game led to. No new tiles were needed.
- **The captain's lines give away** that the red one is there by day and the blue one at night, because the island works that way and nothing else says so.
- The ship's name, the crew, their teams, the levels and all the words.

## G8: no carrots (25 December 2026)

The owner asked for Choi to be cold and quiet, like Giovanni or Cyrus: charming in public, ruthless in private, and ruinous to anybody who fails him. The farm's carrots stay, as a crop.

- **Meridian Lines** is his company, a gold star with four points like a compass its mark. The ship is the Meridian Star.
- **The crate** from Telok holds a silk net. The crates in the hold are empty, with air holes. Tosa Port's Vigoroth carries one once (`FLAG_TOSA_PORT_CHOI_CRATES`), before the player's been aboard, and
  something inside it moves: the foreman hurries it off.
- **Bakri** (`FLAG_CHOI_BAKRI_TALKED`) is the one Choi ruined: the bank called in his mother's loan, his brother lost his job, his wife left, and nobody at the port will hire him. After C2 he's asking questions.
- **The script** has no "carrot" left in it. `CHOI_STORY_CARROTS` is `CHOI_STORY_CRATE`, and the hold's sign script is `ChoiStory_EventScript_HoldCrates`.
- **His battle picture** holds up a gold token with Meridian Lines' star instead of the carrot: V2 of the two mockups in `dev_scripts/g8_tycoons/mockups/`, the owner's pick ("V2 for Choi's battle pic"), installed over `graphics/trainers/front_pics/big_boss.png` on 26 December. Only Choi's two trainers use that picture.
- Tested headless: `dev_scripts/g8_tycoons/play.py` (tests `crates` and `c1`).
