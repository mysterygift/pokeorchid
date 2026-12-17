# Senoko Power Plant: mockups and installer

The plan is in `docs/orchid/power_plant.md`. `install_outside.py --write` packs the outdoor map and rewrites `map.bin`, so don't run it after editing the map in Porymap. Run from the repo root with `.venv/bin/python -B`.

- `scenes.py dev_scripts/power_plant/mockups` redraws the maps, scenes and animations. `teeter.py` (same argument) redraws the balancing sprites.
- `art.py FILE.png` draws the first and second passes of most new pieces. The gantry and roof fan rows of `two_passes.png` were added by hand.
- `install_power.py --write` writes the outdoor puzzle's tables (`src/data/power_plant.h`). Run it after `install_outside.py`.
- `install_inside.py --write` puts the Station and the Hall in the game: two tilesets, four layouts and `src/data/power_plant_inside.h`. `packer.py` does the packing: tiles, palettes, animated tiles, metatiles.
- `install_basement.py --write` does the same for B1F. `basement_reentry.py` proves that blacking out can't shut you out of it.
- `power.py` proves the outdoor puzzle, `board.py` and `basement_board.py` the indoor ones, and `check.py` that the drawn rooms match them.
- `gust_art.py SHEET.png [--write]` draws the wind on the sea turbine's beam. The game copies of the balancing sprites are in `graphics/object_events/pics/people/*/balancing.png`.
- `base_art.py` is B1F's new pieces.
- `repaint.py [--write]` puts a piece's new colours into the installed tiles and touches nothing else. It did the third pass of the tank and the transformer. If `install_basement.py` is ever rerun, run this after it: B1F's edges are a step darker than outside, because the slate is its floor's own colour.
- `yard_art.py` is the outdoor detailing pass, and `count_outside.py` counts the outdoor tiles.
- `ppkit.py` draws real metatiles and prefabs.
- `third.py [--fit]` is the mockup of the other pieces with vanilla's outline, which the owner picked for all but the gantry. Only the Station's and the Hall's boards have it in the game so far. `--fit` tries it in B1F's tilesets without writing anything.
