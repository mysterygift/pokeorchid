# The Bag (U1g, BW2 look G1 Tabs) — as built

Mockup: `mock_bag_bw2.py` (G1 is the owner's pick, G2 the other look). Assets: `export_bag_bw2.py` writes
`graphics/bag/bw2/` (bg.png, bg.pal, base.bin, dock.png, sel.png) and `src/data/item_menu_bw2.h` (tab and row
maps, the dock's frame column, layout constants). Re-run it after changing the mockup, then
`export_bag_bw2.py --check DIR`, which rebuilds every mock frame from the exported data and compares it with the
mock pixel for pixel. Code: `src/item_menu.c`, `src/item_menu_icons.c`, `include/item_menu.h`,
`include/item_menu_icons.h`, and the shared canvas in `src/orchid_canvas.c` / `include/orchid_canvas.h` (the PC
uses it too). The satchel wheel this replaced is history in `DESIGN.md`.

## Layers
| BG | char / map / prio | holds |
|----|-------------------|-------|
| BG0 | 0 / 31 / 0 | list text (`WIN_ITEM_LIST`), scrollbar thumb (`WIN_THUMB`), the dock's message (`WIN_DOCK_TEXT`) |
| BG1 | 0 / 30 / 1 | `WIN_DOCK` over the bottom 5 tile rows: the description or the dock, drawn with `OCanvas`; `WIN_MONEY` on the dais |
| BG2 | 2 / 29 / 2 | `base.bin`, the pocket's tab rows (31, 0, 1, 2), one row piece per list row |
| BG3 | — | free |

BG2VOFS is 255, so screen y = BG y + 1: the list's 16 px rows start at y 25 and are whole tile rows, and the
gold row is a palette swap (`OBAG_PAL_ROW` / `OBAG_PAL_ROW_SEL`). The TM pocket uses the number-cap piece;
CLOSE BAG is always the plain strip.

Palettes: `bg.pal` loads UI 0, ROW 1, ROW_SEL 2, DOCK 3. Slot 4 (`OBAG_PAL_MSG`) is UI with colour 2 set to ink,
for `WIN_DOCK_TEXT`: the text printer draws its down arrow outlined in colour 2 and filled with 4.

## Dock (`gBagMenu->dockMode`)
- `DOCK_DESC`: icon cap + description, centred on its lines (normal font, then narrow, at most 2 lines).
- `DOCK_MESSAGE`: `DisplayItemMessage` lays the text out with `BreakStringAutomatic` (2 lines a page) and prints
  it a page at a time (`Obag_PrintMessagePage`), each page centred on its own lines, 14 px apart;
  `Task_BagMenu_Message` runs `dockNext` once the last page has printed. Messages shown at once (menus, YES/NO,
  counts, "Threw away...") use `Obag_PrintDockTextStatic`, which shows the message's last page.
- `DOCK_MENU`: message box left, menu A buttons 2 x 2 at the right; five or six actions go three across the
  whole dock with no message; one row of buttons is centred where two would go. `ACTION_DUMMY` gaps are dropped.
- `DOCK_YESNO`: `BagMenu_YesNo(taskId, funcTable)` (item_use.c uses it for TMs), YES over a red NO.
- `DOCK_COUNT`: toss / sell / deposit counter: item icon, "×NN", gold up/down arrows.

Selling shows the money strip (`Obag_ShowMoney`) and lifts the satchel sprite over it
(`SetBagVisualMoneyShown`). The SEL pill marks the registered item. The swap line is 9 sprites under the gold
row. `PlaceBagItemIconSprite` centres the item icon by its drawn box, read back from OBJ VRAM.

## Don't break
All `ITEMMENULOCATION_*` contexts, Wally's tutorial (`Task_WallyTutorialBagMenu`: scripted right switch and
context menu), sell / deposit flows, berry-tree contexts (`pocketSwitchDisabled`), item swap, registered items,
the `item_use.c` callers of `DisplayItemMessage` / `CloseItemMessage` / `BagMenu_YesNo`, the
`berry_tag_screen.c` return path, and the Battle Pyramid bag (`gBagScreen_Gfx` stays for it).

## Tested headless (2026-12-26)
All five pockets, scrolling, the berry menu (five actions), toss (count, YES/NO, message), register, sort, swap,
a two-page message (Escape Rope), a TM (boot-up message, teach YES/NO, party), give, CHECK TAG, returning from
the party and the Berry Tag, sell with the money strip, deposit (and the key-item refusal), the battle Bag and
Wally's tutorial.
