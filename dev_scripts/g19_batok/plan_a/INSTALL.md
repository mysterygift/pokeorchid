# G19 plan A: installing the six new Mt. Batok maps

Nothing here is installed yet. `stage.py` builds every file the install needs into `staged/`, straight from the mockups the
owner saw (`../mockups/caves.py` and `outside.py`), and checks each map by the game's own movement rules. Rerun it after any
mockup change:

    .venv/bin/python -B dev_scripts/g19_batok/plan_a/stage.py

## Picked by the owner (25 Dec)

- Plan A: six new maps above Faber Town, all on `gTileset_General` + `gTileset_Cave`.
- The White Rock: Mossdeep's small white rock, recoloured (V2), in a nook at the east end of the Upper Face's top shelf, (30, 10).
  No map of its own.

## The six maps

| Map | Size | Kind | Joins |
|---|---|---|---|
| `MtBatok_East_3F` | 40 x 30 | cave | warp 0 ladder (34, 26) to East 2F's new ladder; warp 1 exit (8, 9) to the Lower Face |
| `MtBatok_LowerFace` | 36 x 44 | outside | warp 0 mouth (12, 32) to East 3F; warp 1 mouth (20, 4) to East 4F |
| `MtBatok_East_4F` | 30 x 24 | cave | warp 0 exit (14, 22) to the Lower Face; warp 1 exit (5, 2) to the Upper Face |
| `MtBatok_UpperFace` | 32 x 40 | outside | warp 0 (10, 29) East 4F; 1 (8, 22) and 2 (12, 15) tunnel A; 3 (24, 16) and 4 (20, 7) tunnel B; north edge to the Summit, offset 0 |
| `MtBatok_Crevice` | 28 x 14 | cave | tunnel A: warps 0 (5, 12) and 1 (6, 5); tunnel B: warps 2 (20, 12) and 3 (21, 5) |
| `MtBatok_Summit` | 28 x 22 | outside | south edge to the Upper Face, offset 0 |

`staged/check.txt` has each map's results: the main way joins on foot (Strength allowed), what Surf and Waterfall add,
nothing shut in, every item reachable, every warp pointing back at its partner, and the Upper Face and Summit edges open
on the same squares.

## Steps

1. **Layouts.** Copy `staged/<Map>/map.bin` and `border.bin` to `data/layouts/<Map>/`, and append the six entries of
   `staged/layouts.json` to `data/layouts/layouts.json`.
2. **Maps.** Copy `staged/<Map>/map.json` to `data/maps/<Map>/`, and add a `scripts.pory` per map (step 6). The headers use
   Batok's caves' settings today (Mt. Pyre's music, no weather) until the owner picks weather and music.
3. **Map group.** Group 8 (`gMapGroup_TosaRoutesAndInteriors`) is full at 128 maps. Add `gMapGroup_MtBatok` with the six
   maps (`staged/map_groups.json`), as Kantu Peak has a group of its own. The five maps there today stay in group 8.
4. **East 2F.** It needs a ladder up to East 3F: warp 2 at (35, 3) (`staged/existing_maps.json`). That square is in the
   re-laid East 2F of the caves sheet, behind two Strength boulders. Today's East 2F has rock there, so this step waits for the
   owner's pick of the caves as drawn. If today's layout stays, put the ladder on another square and change nothing else.
5. **The White Rock.** In `gTileset_Cave`: add the 4 tiles of `staged/white_rock/tiles.png` (about 80 tile slots free),
   palette 12 from `staged/white_rock/12.pal` (free today), and metatile 0x39E as in `staged/white_rock/metatile.json`
   (bottom layer General's grass, top layer the rock, attributes 0x1000, as Mossdeep's 0x300). The staged Upper Face already
   uses 0x39E at (30, 10), solid. Check first that nothing else has claimed 0x39E or palette 12 since 25 Dec.
6. **Events.** `staged/<Map>/spots.json` lists the mockup's items, hidden items, Trainers, people, Strength boulders and the
   White Rock. Items and hidden items need free flags (`dev_scripts/flag_slots/check_free.py`), Trainers free slots in
   `opponents.h`. The White Rock gets a bg event (for G17's Wish Tag scene; a plain "It's a white rock." until then). Boulders
   use `OBJ_EVENT_GFX_PUSHABLE_BOULDER` with Strength. Only Emerald sprites (FRLG-only ones crash maps).
7. **Wild Pokémon.** Land tables for the three caves and grass tables for the three outside maps, plus Surf tables where there
   is water (East 3F, both Faces). Levels and water species wait for the owner (suggested Lv 34 rising to about 40).
8. **Build and walk it** headless (mGBA): Route 307 through East 1F, 2F, the new floors and the Faces to the Summit, with
   Strength and without Surf, and the White Rock's nook.

## Still open with the owner

The caves as drawn (step 4), how many Trainer spots to fill, who stands at the summit, the wild levels and water species, and
weather and music on the outside maps.
