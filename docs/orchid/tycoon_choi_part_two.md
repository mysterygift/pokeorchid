# Tycoon Choi, part two: the cold box, Newmoon and Fullmoon Islands

Status: built and tested in the emulator (17 December 2026), rewritten in G8 (25 December 2026) with no carrots: see "G8" below. This is phase **C2** on the tracker. Part one (**C1**) is in `tycoon_choi.md`, and Pak's last battle comes after this, in `tycoon_pak_last_battle.md`.

The story is the owner's, from "For later: Tycoon Pak and Tycoon Choi" in `pinestamp_tycoon.md`. What's there is kept: once Matt is beaten, Choi takes over what's left of the smuggling from Furong Village, where nobody has
slept properly since the last shipment came in. The player finishes Choi there, and the nightmares lead to Newmoon and Fullmoon Islands, Darkrai and Cresselia. Crates with Meridian Lines' gold star are the trail.
The rest was chosen for the owner, who was away, and is listed under "Assumptions".

![The cove and the sea cave](../../dev_scripts/tiksi/mockups/choi_cove.png)

## In short

Choi bought Team Torrent's leftover boats cheap, with everything in them. One box was cold, and the label said not to open it after dark. Choi opened it after dark. What was inside went home over the water, and it left its dream
behind: nobody in Furong can sleep, except one little girl, who can't wake up.

## How it plays out

| Step | Where | What happens | `VAR_CHOI_TIKSI` after |
|---|---|---|---|
| 1 | Furong Village | **Everybody is worn out.** Captain Stern has seen empty crates with a gold star on washing up, and says to ask the old man in the south house. Lian, the girl who usually stands outside it, is asleep at his table. He's **Fen**, and he's the "F." who signed the letter in Choi's cabin. He rented out the pier and never asked what was in the boats. He goes out and cuts back the thorns he grew over the path south | 1, `CHOI_TIKSI_COVE` |
| 2 | The cove | Choi's boat, the Meridian Dusk, with a sailor and two of Torrent's old grunts on watch. None of them has slept either | 1 |
| 3 | The sea cave | Three more on guard, an empty box that's cold to the touch, and **Tycoon Choi**, awake for four days. Beaten, Choi starts to say there's always another boat. Captain Stern has tied them all together and brought an officer. Choi goes quietly, says nothing, and hands over Torrent's log with a veiled threat. There's a word in it: `NIGHTMARE` | 2, `CHOI_TIKSI_LOG` |
| 4 | Fen's house | **Lian still won't wake.** The player sits with her overnight and has the dream. The moon comes in at the window, and it's Cresselia. Lian wakes up hungry, and knows a word: `LUNARWING` | 3, `CHOI_TIKSI_AWAKE` |

**What has to come first:** Matt beaten (`FLAG_TEAM_TORRENT_FINISHED`) and part one finished (`VAR_CHOI_STORY` at 4). Until both are true Furong is as it was, and thorns cover the path.

**Nothing can be lost, and the player can't be shut in.** The path is open in the map file, and the thorns are only put there when the village loads and Fen hasn't cut them yet. So whoever is in the cove can always walk out of it. Lose to
Choi and Choi is still there. The guards stay after Choi's gone, for anybody who walked past them. Both words still work for any Champion who types them, as they did before.

## The battles

| Who | Where | Team |
|---|---|---|
| Sailor Corwin | The path down to the cove | Machamp 69, Tentacruel 69, Barraskewda 70 |
| Two old Torrent grunts | The beach | Mightyena 69, Crobat 69, Sharpedo 70; Alolan Muk 69, Drapion 70, Walrein 70 |
| Sailor Tully | The sea cave | Pelipper 70, Ludicolo 70, Kingdra 71, Poliwrath 71 (rain) |
| An old Torrent grunt | The sea cave | Hypno 70, Mismagius 70, Musharna 71 (sleep) |
| Gentleman Ambrose, who keeps Choi's books | Just below Choi | Persian 70, Gholdengo 71, Alakazam 71, Porygon-Z 72 |
| **Tycoon Choi** | The back of the cave | Honchkrow 72, Krookodile 72, Hydreigon 73, Tyranitar 73, Mega Gyarados 73, **Kingambit** 74 |

Choi stops at 74, so Pak's last battle doesn't have to go up.

## What it leaves behind

For Pak's last battle, or anything else that comes after:

- **`FLAG_TYCOON_CHOI_FINISHED` (0x2B0) is set the moment Choi is beaten.** It's the flag to look at. Step 4 doesn't have to be done first.
- **`PakLast_EventScript_ChoiIsFinished`** in `data/scripts/tycoon_pak_last.pory` looks at it, and at nothing else. It covers Matt as well.
- **`VAR_CHOI_TIKSI`** (0x40BB) is 2 after the battle and 3 once Lian's awake. Nothing uses 4.
- **Choi is under arrest,** on Captain Stern's ship and then in Tosa. Choi had no way out, didn't try one, and told the player to remember that it was only today. Choi never mentions Pak. The officer does mention the casino.
- **Torrent's boats** are tied up in the cove and Stern has the keys, so nobody else can buy them.
- **The cove empties** once Choi is arrested (`FLAG_TYCOON_CHOI_FINISHED`, the owner, 25 December): the Torrent grunts, the crates and Gentleman Ambrose are gone the next time the player comes in, in the cove and the sea cave. The sailors Corwin and Tully, the boat and any item balls stay.
- **The grunts** say Matt is locked up and Shelly has gone straight.
- **Darkrai and Cresselia** aren't caught or battled here. Both are still on their islands, as `src/voyages.c` has them.
- **Furong goes back to normal,** with a new line from nearly everybody. Fen puts his whole name on the pier.

## For whoever works on this next

- **The scripts** are all in `data/scripts/tycoon_choi_tiksi.pory`. The maps only call in: `FurongVillage`, its two houses, `QuietCove` and `QuietCove_SeaCave`.
- **The maps** are drawn by `dev_scripts/tiksi/cove.py`, from tiles that were already there. The cove uses Furong's own tileset, so the two join up.
- **Furong changed a little:** two squares of hedge at the bottom are now open ground under the thorns, the squares past the map's edge are sea instead of bushes, and the sand at the top has a shoreline.
- **Shared with part one:** `VAR_CHOI_STORY`, `constants/tycoon_choi.h` and `Voyage_BufferCode` are copied from part one's branch, letter for letter. The two merged without a conflict, and this now
  starts by itself, in whichever order Matt and part one are finished.
- **Debug menu:** Scripts, "Choi in Tiksi: next". The first press sets up what has to come first, and each one after that moves the story on a step.

## Tested

In the emulator, on a debug save:

- The whole story from Fen to Lian waking up, with all seven battles, every item and the way back out of the cave and the cove.
- Furong before, during and after: the thorns, who's where, and what people say.
- Losing to Choi: nothing moves on, and Choi is still there.
- The debug menu's script, all the way round and back to the start.

The battles were entered and then ended by the test, not fought, so **nobody has checked how hard they are**.

Again with part one merged in, in one unbroken run: part one from Telok Town to the jetty, then Matt, then this, to both islands. Furong changed by itself, and did with Matt beaten first as well. **One thing had to be put right:** the line
where Lian says her word ran to three rows, so `LUNARWING` was below the bottom of the box and never seen.

Both words again, from Captain Stern in Furong and in Wavebreak Town and from Lian indoors and out, and not once they've been used.

## Assumptions

The owner asked for this to be built without waiting. **Each is easy to change.**

1. **The cold box.** Torrent had shut Darkrai's shadow in it, and it went home by itself. Nobody says the name Darkrai.
2. **Fen and Lian** are the old man in the south house and the girl outside it, who were there already and had no names. Fen is sorry, and isn't punished.
3. **Cresselia comes to Furong** for a moment, before the player has been to Fullmoon Island. She can't be battled there.
4. **Lian's account of Darkrai:** "He was only frightened. People kept falling asleep whenever he came near." Cresselia lives next door to put people right again.
5. **Choi is arrested,** unlike Lee, who flew out, and like Matt.
6. The crew, their teams and levels, the name of the boat and all the words.
7. The cove shows up as Furong Village on the map, and has no name of its own.
8. **Both words can be heard again** by anybody who skipped past one, until it's been used. Captain Stern repeats `NIGHTMARE`, on the pier at Furong and on the dock in Wavebreak Town, and Lian repeats `LUNARWING`. It's how the
   ship's captain repeats `SOULDEW` in part one. `SEAGALLOP` (the old sailor at the ranch) could be heard again already. (`DELTA`, Captain Stern's, went in G14.)
9. The wild Pokémon in the sea cave feed on dreams: Drowzee, Hypno, Musharna, Haunter, Mismagius and so on, Lv. 64 to 67.

## G8: no carrots (25 December 2026)

- **The trail** is Meridian Lines' gold star. Fen's letter came with one to nail over the boathouse. The crates in the cave are `ChoiTiksi_EventScript_CrateStar`.
- **Choi** is cold and sleepless: "It changes nothing. The books still balance." His defeat line is "So." Stern followed the crates with the star.
- **Tully** remembers the Meridian Star at Tosa Port. Corwin, the grunt and Ambrose were rewritten to match. Nothing in the script says carrot, farmer or Crunch.
- Tested headless: `dev_scripts/g8_tycoons/play.py` (test `c2`).
