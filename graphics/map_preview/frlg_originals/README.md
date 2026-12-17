# FireRed and LeafGreen's own map previews

Kept for reference only: nothing here is built into the ROM. Each folder has the original `tiles.png` and `tilemap.bin`, and `preview.png`, the whole screen as the game drew it.

Orchid's previews are in the folder above. Their pictures come from `dev_scripts/map_previews`:

1. Draw the scene (`scenes_*.py`) and render it with `build.py mockups/new --new`.
2. Run `install.py` to turn the pictures into `tiles.png` and `tilemap.bin`.
3. Add it to the **end** of `enum MapPreviewScreenId` (`include/map_preview_screen.h`), since saves remember which previews have been seen by that order, and to the table in `src/map_preview_screen.c`.

`install.py` takes the name box from `rocket_hideout` in this folder, so don't delete it.
