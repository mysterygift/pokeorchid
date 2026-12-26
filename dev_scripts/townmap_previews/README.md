# Town Map previews (FRLG's "dungeon preview", for every place)

The owner's brief: hovering a city, route or landmark on the Town Map shows that place's map preview picture and a
description, once the player has been there.

## Status (2026-12-26): built (layout B)
- **The owner picked layout B** (full panel). Built: `src/town_map_preview.c`, hooked into `src/field_region_map.c`, so it
  works the same from the Bag, the Rotom Phone's MAP app and wall maps. The Fly map is unchanged apart from nodes lighting up.
- **When it shows:** the cursor rests on a visited place for half a second (not when the map first opens); any move
  closes it, as do A, B and R. A place's own picture only (none is borrowed from a building inside it, the owner's
  word: "those places just don't need pictures"); the evening/night picture from evening to dawn.
- **Descriptions** (`descriptions.md`, 117 places): written in the owner's register, about the place only (no Gym
  Leaders, owner 2026-12-26), no late-story spoilers. After editing, run `descs.py` (fits 3 lines?) then
  `export.py`, which writes `src/data/region_map/town_map_descriptions.h` with the lines already broken
  (`export.py --check` says if the header is out of date).
- **Visits:** a bit per map section in `SaveBlock3.townMapVisited` (36 bytes carved out of the unused
  `unusedDexCatalogued`, no new save space), set on every change of map and on loading a save. Old saves had stale bits
  there, so the bytes are cleared the first time and a mark ("TMV1") is written after them. Routes and landmarks without
  a picture now count as visited too, so their nodes and tubes turn gold.
- **Screen:** picture tiles at BG0 tile 512, its palette in BG palette 9 (no terrain map reaches it: they stop at colour
  143, so palette 8 is *not* free), description window at tile 160, WIN0 over the panel shows BG0 alone.
- **Proof:** `prove.py` (22 checks, all pass) with frames in `proof/`: new game records Tosa Port; old-save bytes count
  for nothing and are cleared on the next map change; no panel on opening; picture + text, text alone top and bottom;
  nothing for unvisited places; a move closes it; the Fly map still opens and flies. R = Fly from the Town Map is off
  in Orchid (`OW_FLAG_POKE_RIDER` is 0), so there was no R flow to break.
- **Cost:** about 15.6 KB (13 KB of text, 1 KB table, 1.6 KB code). ROM 96.32% full after it, about 1.18 MiB left.

- `mockups/sheet_compare_A_vs_B.png`: the same places both ways, side by side.
- `mockups/sheet_A_side_card.png`, `mockups/sheet_B_full_panel.png`: every sample in each layout; single screens `A01..A10`, `B01..B10`.
- `descriptions.md`: every place's description, for the owner to read and edit. `places.md`: every place on every region map and whether it has a picture.
- `mockup.py` renders them: `bases/` are real Town Map screens captured headless from the Bag (`capture_bases.py`, `emu.py`),
  the pictures are the installed ones rendered from their own tiles, cropped, never redrawn.

## How FRLG does it (pret/pokefirered `region_map.c`)
On the Town Map, a visited dungeon (its `FLAG_WORLD_MAP_*` flag) shows an A-button guide; **A** opens a 200x88 window that
grows out of the cursor, showing a crop of the dungeon's map preview with its name and a short description
(`sDungeonInfo`, `gText_RegionMap_AreaDesc_*`, 19 dungeons, no towns). Unvisited: the name only, in red, and no preview.
None of that code is in this build (expansion's region_map.c is Emerald's), so this is new code, not a borrowed one.

## The two layouts
- **A, side card**: shows as soon as the cursor rests on a visited place, on the half of the map away from the cursor
  (it changes sides as the cursor crosses the middle). Picture 104x56, description in the small font, up to 4 lines.
  Places with no picture get the card with the text only.
- **B, full panel (FRLG's way)**: after the cursor has rested on a visited place for about half a second, a panel covers
  the map: picture 240x72, description in up to 3 lines below it. Any move puts the map back. With no picture, only the
  description box shows, at the top or bottom, whichever is away from the cursor.
- Unvisited (both): the name in the tray, as today, and nothing else.

## Pictures
117 places on the maps (Tosa 50, Tiksi 27, Sevii 33, voyages 7); 38 have a picture of their own. Without one: most Tosa
towns and routes (only Kantu Falls, Mt. Batok, Challenger's Trail, Power Plant, Abandoned House, Railway Tunnels,
Moongrove Marsh, Battle Resort, Desalination Plant and Resort Boardwalk have one), Tiksi's four towns and Quiet Cove,
most of Sevii and all of the voyage maps. Those show the description alone. Some could borrow a picture from a place
inside them (Victory Village: the Pokémon League; Changu Airport: the Control Tower; Pinestamp: the Allotments); not in
the mockups, the owner's call. Every picture is letterboxed (name tab, black bars): crops stay inside rows 24-136.

## Visited
1. A place with its own picture: its `mapPreviewsSeen` bit (what the map already uses to light nodes).
2. A town with a fly point: its `FLAG_VISITED_*` (through `GetMapsecType`).
3. Everything else (routes, reserves, Galangal Forest, Damp Path, Industrial Park, Changu Airport, Inka Seawall, ...):
   nothing records these today, which is also why their nodes and tubes on the map never turn gold. Proposal: one bit
   per map section, set on every map change, 31 bytes carved out of SaveBlock3's `unusedDexCatalogued` (marked free to
   reuse; cleared once behind one free flag). No new save space. Old saves see these as unvisited until walked again.

## Hardware notes for the build
The Town Map runs in BG mode 1 (the terrain is an affine BG2), so there is no BG3 as FRLG had. Free while it's open:
BG palettes 8 and 9, BG0 char space after the text windows (~800 tiles), WIN0. The picture goes on BG0 with its two
palettes moved from 13/14 to 8/9 and its tilemap remapped; WIN0 hides the nodes and map under it.

## Cost
Description text is the main cost: 117 places, 13,055 bytes of text, plus ~3 KB of code. About 16 KB of the ~1.2 MB left.
