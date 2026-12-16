# gTileset_WindPowerPlant: wind turbines for the Power Plant

The owner's approved turbines (V2, drawn by `dev_scripts/senoko_gym/turbines2.py`), three sizes, on grass and on the sea, turning.
The `PowerPlant` map uses the set already; it looks as it did before, and no turbine is placed yet.

## In Porymap
- Place them with the six "Wind turbine: ..." prefabs. Walls, heights and layers are set. Porymap shows them standing still.
- They stand on plain grass or open sea and bring that ground with them. A path or tree under the blades is painted over.
- Keep turbines 8 rows or more below the north edge: Senoko City draws that strip with Tosa Port's tileset.
- Don't reuse metatiles 520-538, 579 or 656-690 (path, sign, warehouse): they are Tosa Port's, kept at the same ids for the border.

## Space
34 of 496 tiles, 250 metatiles and palettes 7-12 are free for the plant's own art. Dropping turbines frees tiles:

| Without | Tiles freed |
|---|---|
| every small one | 50 |
| every medium one | 116 |
| every big one | 271 |
| big, at sea | 50 |
| big, on grass | 64 |

`install.py --only medium-grass,big-sea` packs just those; the ones you keep don't change ids. It rewrites the whole tileset, so run it
BEFORE adding other art to these files.

## Checked
Drawn back from the files, all four frames against the approved sheets: 26 pixels differ in all 24 pictures, moved to the nearest colour, as the frames of a tile share
a palette. In the emulator: all six on a test map, every frame right in video memory, walking in front and behind, the border with Senoko City both ways.
Not checked: opening it in Porymap, surfing behind the sea turbines.
