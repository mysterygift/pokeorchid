# G19 plan A: installing the six new Mt. Batok maps and the five re-laid caves

**Installed on 25 Dec**, on the owner's "Build it now", by `install.py --write` (the steps below, all at once), and walked
headless by `play.py` (step 8). `stage.py` builds every file the install needs into `staged/`, straight from the mockups the
owner saw (`../mockups/caves.py` and `outside.py`), and checks each map by the game's own movement rules, one-way rims included.

    .venv/bin/python -B dev_scripts/g19_batok/plan_a/stage.py
    .venv/bin/python -B dev_scripts/g19_batok/plan_a/install.py            # dry run; --write installs, and refuses if G19 is in

**Don't rerun `install.py --write`** now that it's in, and don't copy `staged/` over the maps after a Porymap edit: edit the
maps in Porymap from here on. After a mockup change, copy just the changed `map.bin` by hand.

## Picked by the owner (25 Dec)

- Plan A: six new maps above Faber Town, all on `gTileset_General` + `gTileset_Cave`.
- The White Rock: Mossdeep's small white rock, recoloured (V2), in a nook at the east end of the Upper Face's top shelf, (30, 10).
  No map of its own.
- The five caves there today (1F, 2F, 3F, East 1F, East 2F) re-laid as drawn: "Yes, as drawn".
- Every Trainer spot filled: "All 34".
- Meru at the summit: "Meru".
- The east side's wild levels: "Yes, 32 to 42".
- The water species, and weather and music outside, as on `mockups/g19_5_water_weather.png`: "yep those are fine". Mountain classes, no rematches (`trainers.py`).

## The six maps

| Map | Size | Kind | Joins |
|---|---|---|---|
| `MtBatok_East_3F` | 40 x 30 | cave | warp 0 ladder (34, 26) to East 2F's new ladder; warp 1 exit (8, 9) to the Lower Face |
| `MtBatok_LowerFace` | 36 x 44 | outside | warp 0 mouth (12, 32) to East 3F; warp 1 mouth (20, 4) to East 4F |
| `MtBatok_East_4F` | 30 x 24 | cave | warp 0 exit (14, 22) to the Lower Face; warp 1 exit (5, 2) to the Upper Face |
| `MtBatok_UpperFace` | 32 x 40 | outside | warp 0 (10, 29) East 4F; 1 (8, 22) and 2 (12, 15) tunnel A; 3 (24, 16) and 4 (20, 7) tunnel B; north edge to the Summit, offset 0 |
| `MtBatok_Crevice` | 28 x 14 | cave | tunnel A: warps 0 (5, 12) and 1 (6, 5); tunnel B: warps 2 (20, 12) and 3 (21, 5) |
| `MtBatok_Summit` | 28 x 22 | outside | south edge to the Upper Face, offset 0 |

`staged/check.txt` has each map's results, the five re-laid caves included: the main way joins on foot (Strength allowed), what Surf and Waterfall add,
nothing shut in, every item reachable, every warp pointing back at its partner, and the Upper Face and Summit edges open
on the same squares.

## Steps

1. **Layouts.** Copy `staged/<Map>/map.bin` and `border.bin` to `data/layouts/<Map>/`, and append the six entries of
   `staged/layouts.json` to `data/layouts/layouts.json`.
2. **Maps.** Copy `staged/<Map>/map.json` to `data/maps/<Map>/`, and add a `scripts.pory` per map (step 6). The headers use
   Batok's caves' settings today (Mt. Pyre's music, no weather). For the three outside maps, take the weather and music in
   `staged/outside_headers.json`, already in their staged map.json (approved: Lower Face sunny, Upper Face and Summit sunny
   with clouds, all three Mt. Chimney's tune).
3. **Map group.** Group 8 (`gMapGroup_TosaRoutesAndInteriors`) is full at 128 maps. Add `gMapGroup_MtBatok` with the six
   maps (`staged/map_groups.json`), as Kantu Peak has a group of its own. The five maps there today stay in group 8.
4. **The five caves there today.** Copy `staged/<Map>/map.bin` over each one's `data/layouts/<Map>/map.bin` (same sizes; the
   borders stay). Then make the map.json changes in `staged/existing_maps.json`:
   - every warp stays on its square, and East 2F gains warp 2, a ladder up at (35, 3) to East 3F, behind two Strength boulders;
   - G2's rock Pokemon and the Strength hiker stay on their squares;
   - today's talking people: 1F's hiker moves to (9, 25), 2F's camper to (26, 14), East 1F's hiker to (18, 15); 3F's hiker and
     East 2F's Black Belt stay where they are;
   - the placeholder signs go, with their scripts.
   Their Trainers, items and boulders are in each `staged/<Map>/spots.json`, as for the new maps (step 6).
5. **The White Rock.** In `gTileset_Cave`: add the 4 tiles of `staged/white_rock/tiles.png` (about 80 tile slots free),
   palette 12 from `staged/white_rock/12.pal` (free today), and metatile 0x39E as in `staged/white_rock/metatile.json`
   (bottom layer General's grass, top layer the rock, attributes 0x1000, as Mossdeep's 0x300). The staged Upper Face already
   uses 0x39E at (30, 10), solid. Check first that nothing else has claimed 0x39E or palette 12 since 25 Dec.
6. **Events.** `staged/<Map>/spots.json` lists the mockup's items, hidden items, Trainers, people, Strength boulders and the
   White Rock. Items and hidden items need free flags (`dev_scripts/flag_slots/check_free.py`).
   **Trainers: all 34 spots are filled** (the owner: "All 34"). `trainers.py` writes the roster to `staged/TRAINERS.md`, the
   party entries to `staged/trainers.party`, and each one's map, square, sprite and three lines to `staged/trainers.json`.
   Install: take a plain `// FREE` slot from `opponents.h` per Trainer (the proposed ones are today's lowest; pick again with
   `dev_scripts/trainer_slots/check_free.py`, 172 free on 25 Dec), rename its define with a "(was TRAINER_OLD)" note, delete the
   `// FREE` mark, replace that slot's entry in `trainers.party` with the staged one, and give each map a `trainerbattle_single`
   object with the staged sprite. No rematches.
   **The Summit is Meru's** (the owner's pick): `TRAINER_MERU_SUMMIT`, a one-off sparring battle with a mountain team (Lv 40-42,
   none of the Gym's species), Meru's own sprite (`OBJ_EVENT_GFX_MERU`) at (14, 6), not a sighting Trainer. Meru's Gym and its
   daily rematch (G6, `TRAINER_LEADER_MERU_2`) stay in Faber. `staged/MtBatok_Summit/meru.pory` sketches the script: Meru
   talks, battles, gives a Black Belt once (claim a free flag for `FLAG_RECEIVED_BLACK_BELT_BATOK`), then talks of Faber's
   pools. Those lines and the gift are the coordinating session's suggestions, for the owner to change.
   Ace Trainers use `OBJ_EVENT_GFX_MAN_3` and `WOMAN_5`, never `COOLTRAINER_M` or `_F`, which are FRLG-only and crash a map. The White Rock gets a bg event (for G17's Wish Tag scene; a plain "It's a white rock." until then). Boulders
   use `OBJ_EVENT_GFX_PUSHABLE_BOULDER` with Strength. Only Emerald sprites (FRLG-only ones crash maps).
7. **Wild Pokémon.** `wild.py` writes `staged/wild_encounters.json`: 22 entries (day and night) in the game's own shape. Replace
   the five old caves' entries in `src/data/wild_encounters.json` and add the six new maps'. The east side is Lv 32-42 rising
   with the climb, as the owner approved ("Yes, 32 to 42"); the land tables keep today's families, evolved where the levels
   have passed them, and the west side's land tables are unchanged. Surf and fishing tables cover every map with water (1F,
   2F, 3F, East 1F to 4F, both Faces). The water species and the west side's water levels (Lv 30-34, with Kantu Falls) are
   approved as on `mockups/g19_5_water_weather.png` ("yep those are fine"). `staged/WILD.md` lists it all as text.
   `data/event_scripts.s` includes the six new maps' `scripts.inc` (after East 1F's); the generated `scripts.inc` of all
   eleven maps are committed with their `.pory`.
8. **Build and walk it** headless (mGBA): `play.py`, on a harness ROM (see its docstring). 25 Dec, every check passed:
   - west: 1F to 2F to 3F to Faber Town, warp to warp;
   - east: East 1F to East 2F, both boulders pushed with Strength to the new ladder, East 3F, the Lower Face, East 4F, the
     Upper Face, in and out of both Crevice tunnels, and over the top edge onto the Summit, all on foot, no Surf;
   - the White Rock's text; Meru's talk and battle (`TRAINER_MERU_SUMMIT`); after it, the Black Belt once, then only the
     pools; Bala (East 3F) spots the player and battles; Lower Face grass starts a wild battle.
   Found on the way and fixed: the cave shelf's back rim (metatile 0x209) is a one-way wall (`MB_IMPASSABLE_NORTH`), so 24
   squares where a corridor ran onto a shelf from the north became shelf floor (0x211) in 1F, 2F, 3F, East 1F, East 3F and
   East 4F (`../mockups/common.py`; sheets redrawn). `stage.py` and `play.py` now check one-way edges as the game does.

## Second pass (25 Dec, on the coordinating session's go-ahead: the owner's "Yes, build G19")

Rebased on dev 58277b9b9d (G9 had taken flags 0x470, 0x472, 0x479 and Trainer slots 67-68; none of them G19's).

- **Old saves.** The five old caves were placeholder boxes, open almost wall to wall, so a save made in one before G19
  can stand the player in what is now rock, water or a Surf-only room. `old_saves.py` counts the squares: 217 to 585 per
  cave. The fix:
  - `FLAG_BATOK_RELAID_SEEN` (0x156, was the FREE `FLAG_MET_SLATEPORT_FANCLUB_CHAIRMAN`; G7 took 0xE5) is set by each re-laid cave's
    `MAP_SCRIPT_ON_TRANSITION`.
  - `MtBatok_RescueOldSave` in `src/overworld.c` (`CB2_ContinueSavedGame`): a save that loads in one of the five caves
    without the flag continues at that cave's warp 0, using the game's own continue-game warp, so the cave loads fresh.
- **`no_traps.py`** (`dev_scripts/sevii_sea_routes/`) takes map names now, counts warp squares as joins, follows one-way
  walls, and has `--foot` (no Surf). All eleven Batok maps: no traps either way. The Sevii sea routes give the same
  results as before.
- **`play.py`**, on a harness ROM (main.c keys; `MonKnowsMove` says yes to Surf and Waterfall; `NewGameInitData` gives
  a Lv 50 Lapras; `ReadFlash` reads an embedded save). The new tests:
  - `r302`, `r307` and `faber`: walks to the Summit;
  - `side`: every Surf/Waterfall room, in and out by warp 0;
  - Trainers by define, e.g. `TRAINER_GOH_BATOK`;
  - `oldsave=<bank-0 dump>,<map>,<x>,<y>`: a real pre-G19 save. It's made with the old ROM: walk there, save twice,
    and read 0x0E000000 (bank 0 holds slot A);
  - `newsave`: a save made since G19 isn't moved.
- **Battle backdrop on the Faces:** the game's standard "plain" scene, as on every route without grass or sand (Kantu
  Peak too). A mountain backdrop needs `MB_MOUNTAIN_TOP` tiles: a follow-up if the owner wants it.

## Still open with the owner

Nothing to pick. The owner hasn't played it: battle difficulty and the feel of the climb are untested by hand. Meru's
summit lines, the Black Belt and the pools talk are as suggested; change them in `data/maps/MtBatok_Summit/scripts.pory`.
