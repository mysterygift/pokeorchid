# Orchid UI — design notes

"Gen 5 layout, Gen 3 pixels." Black/White structure (round pocket wheel, pill rows,
flat patterned backdrops) drawn with Ruby/Sapphire/Emerald pixel rules (1px ink
outline, top-left light bevel, bottom-right shade, 3-step ramps, BGR555 colours).

Source of truth: `kit.py` (palette roles + primitives), `backdrop.py`, `windows.py`.
The satchel bag below (`bag_screen.py`, `mock_bag.py`, `mock_review.py`, `export_bag.py`) was replaced by
U1g, the BW2 Bag (2026-12-26, see the end); its notes stay as history.

## Status
- Design review in progress — **do not implement until the user approves the mockups.**

## Decisions so far
- Pocket-switch arrows in the bag header: small 6x9 Gen 3 chevrons (`kit.SMALL_ARROW`,
  original red.pal colours), not the 16x16 scroll indicators. (User request.)
- **No ▶ arrow cursor anywhere** — the gold pill alone marks the selection (bag list,
  context menus, YES/NO, start menu). (Review 1.)
- **Start menu rows get 16x16 icons** left of the label (`graphics/start_menu/menu_icons.png`,
  one shared OBJ palette). (Review 1.)
- **Shared windows use the Orchid (purple) theme for everyone**; gender themes only on
  player-owned screens like the bag. (Review 1, approved.)
- Satchel colours approved (tan leather, navy / rose flap). Flap must match body width;
  buckles sit on the body's sides facing outward with a small shoulder strap behind. (Review 1.)
- **Item art colour rule:** any item depiction (pocket icons, items peeking from the satchel,
  menu icons) uses Gen 3 item-icon saturation and perspective — derive ramps from
  `graphics/items/icon_palettes/*.pal`, don't invent colours. (Review 1.)

- **Unused list rows show the backdrop** (no ghost pills). (Review 2.)
- **Std window frame keeps the chunky 3px accent band.** (Review 2.)
- **BW-style scrollbar** (recessed track + gold thumb) replaces Gen 3's up/down list arrows. (Review 2.)
- **Description tray:** stitched seam stays; description text starts at tray y+2 with a
  **14px line pitch** so it clears the seam (FONT_NORMAL is 16px — implement via a
  text-printer line-pitch tweak or FONT_SHORT). (Review 2.)
- Context menus (USE / GIVE / TOSS) get **no icons**. (Review 2.)
- Poké Ball art: centre button must be small and round. (Review 2.)
- Orchid UI kit approved as the shared look. (Review 2.)

- **Backdrop = BW-style scrolling grid** on its own layer (BG3): near-black base with
  light 1px grid lines every 16px and faint minor lines at 8px (`backdrop.GRID_PAL`),
  scrolling diagonally down-right at 1px / 4 frames. Replaces the orchid-dot pattern
  kit-wide; screen art on BG2 leaves index 0 transparent so the grid shows through. (Review 3.)
- Poké Ball centre button sits on the band line (band bisects it). (Review 3.)

## Implementation notes (from review)
- **Pocket switching (L/R, D-pad ←/→):** the satchel sprite shakes (existing
  `ShakeBagSprite` affine wiggle) **and the gold selection circle moves along the ring
  from the old pocket button to the new one**; when it arrives, the new button shows its
  selected frame. Chained presses should retarget the circle smoothly. (User request.)
- Pill selection inside std windows (menus, YES/NO) needs a custom cursor routine that
  blits a pill into the window bitmap instead of printing the arrow glyph.
- List rows are BG2 art; highlight = per-cell palette swap (pal 0 normal, 1 selected).
  Unused rows are restored from a pill-free copy of the row tiles (backdrop only).
  Text windows stay transparent on pal 0.
- BG3 (free in the bag) holds the grid: 2x2 tiles + 32x32 map, own BG palette slot;
  scroll with BG3HOFS/VOFS from the bag's main callback. BG2 tile count must stay < 256
  if BG3's map goes at screenblock 28 (it overlaps charblock 3 from tile 256).
- Pocket-switch timing (see `anim_bag.py`): ring travels 12 frames ease-out; satchel shows
  the closed frame rising from y-5 for 6 frames with a decaying wiggle; list clears and
  pill rows wipe in over 16 frames, then text returns.
- New assets get new symbols — `menu.png`/`gBagScreen_Gfx` is shared with the Battle
  Pyramid bag and must stay.

## Rotom Phone (replaces the PokéNav) — approved 2026-11-17
Review page: https://claude.ai/artifact/VMCa72HNxA8greGsRFMW2a · mockups: `mock_phone.py`, `mock_quests.py`.

Home screen
- Start-menu entry **PHONE** takes POKéNAV's slot (new 16x16 Rotom Phone icon in `menu_icons.py`).
- Landscape Rotom phone over the BG3 grid; **always Rotom coral** (an object, not a gender-themed panel):
  bolt fin on top, tail spike below, Rotom-eye notch on the left bezel, diagonal screen glare.
- Status bar (location, signal, clock), 4 app tiles (32x32, colour field + white pictogram), gold pill
  around the selected tile + label, Rotom "Bzzt!" line in a bottom strip (normal font, 12px pitch).
- Apps: **MAP** (v1 = `FieldInitRegionMap`, no zoom), **CALL** (PokéNav Match Call via a new pokenav
  launch mode that returns to the phone), **QUESTS**, slot 4 = **RADIO** (see below).
- **Locked apps show a dimmed "?" tile** with a Rotom line; the grid stays 4 wide.
- Badge on QUESTS = number of quests in REWARD state; Rotom's eye glows/blinks while > 0.
- Rotom keeps its voice in the bottom strip.
- Contest Condition / Ribbons are dropped with the PokéNav main menu.

QUESTS app (PSF Unbound Quest Menu, branch `unbound-quest-menu`, reskinned)
- Bag-style pill rows; selected row = gold palette swap; ★ favourite (Select); steps progress "2/5".
- State tags are pictograms, never words: ? new (PSF INACTIVE) / ! active / gift reward / ✓ done / padlock locked.
- Filter tabs under the header, L/R cycle All / New / Active / Reward / Done; Start = hidden A–Z toggle.
- Header count = completed / **unlocked** quests (don't reveal the total).
- **Locked quests are hidden** in the list; ?????? only for unreached steps inside a started quest.
- Tray: sprite in the icon well (item / mon / object), pin location pill, 2 description lines, Ⓐ Steps
  only on quests with subquests. Steps view: quest name header, segmented progress bar, B = back.
- Scrollbar hidden when everything fits.
- **New/updated quests: the Rotom Phone tells you** (`MSGBOX_ROTOM`: Rotom's cry + a message box, lines in
  data/scripts/rotom_phone.inc). The earlier phone-icon popup over the player was dropped (2026-11-23, user: non-standard).
- Gift pictogram: keep; redraw at 9x8 if it doesn't read in mGBA.
- Strings say Quests, not Missions; PSF/Skeli background art is not used.

RADIO app (slot 4) — approved 2026-11-17 · mockups: `mock_radio.py`
- Teal theme. LCD tuner (frequency, 88–108 scale, station markers, Gen 3 red needle OBJ), station card
  (region plate + name + tagline), now-playing tray with EQ bars. ←/→ tune (eased needle, crossfade), A on/off, B back.
- Stations play random songs from a region in the Gen 3 soundfont: TOSA FM 88.4, HOENN FM 91.3, KANTO GOLD 98.1,
  SINNOH SOUND 101.6 (added 2026-11-19), RADIO UNOVA 105.2, ABSOLUTE GALAR 107.7. **Town/route themes only** (no battle themes).
- Unlocks: Tosa, Hoenn, Kanto from the start; Sinnoh, Unova and Galar unlock through quests (no quest flags yet, so
  Sinnoh and Unova are open from the start for now).
- Music priority: battles/fanfares/cutscenes > script music (playbgm / fadenewbgm / savebgm / savedMusic; radio yields
  until fadedefaultbgm or the next map change with nothing saved) > radio (overrides map, night, surf, bike) > map music.
- **No signal** on underground and underwater map types: Rotom says "No signal…", map music plays.
- Rotation: each song plays its loop **twice**, ~1s fade, next from a shuffle bag (no repeats until all played);
  timer only runs while the radio song is playing; after a battle the next song starts.
- Field toast top-left (map-popup slot, station colour + station name + song title) when a song starts; queued behind
  the map-name popup.
- State = `VAR_RADIO_STATION` (0 = off), no save-block change. Loop lengths generated from MIDI loop markers.
- No quick toggle outside the phone for now.
- Hoenn + Kanto songs are already in the ROM. Sinnoh (10) + Unova (11) are GM MIDI rips converted by
  `dev_scripts/radio/import_radio_midi.py` (list: `songs.py`, registration: `register_songs.py`). Galar needs MIDIs.

CALL app — approved 2026-11-17 · mockups: `mock_call.py`
- Blue header (app header = the app's tile colour; QUESTS orchid, RADIO teal, MAP green — recommendation, not yet
  confirmed explicitly).
- Contact list: pill rows with the contact's OW head (people sheets: head at y 10–26 of the 16x32 frame), name,
  location; pictogram tags: home (Mom), Poké Ball = rematch, ! = new. Tray: location pill, status, profile.
- A opens the contact card (replaces PokéNav Call/Check/Cancel): trainer front pic on a dais (OW sprite at 2x for
  NPCs without one), name, location, profile, red "Wants a rematch!" strip; CALL / BACK buttons, CALL pre-selected.
- Ringing: round portrait, pulsing rings, "Calling…", B hangs up. Talking: standard Orchid dialogue box, header timer.
- Match-call data, rematch logic and messages unchanged; field interruptions stay, with a Rotom ringing icon.

MAP (region map) — v2, approved 2026-11-17
- User's terrain art unchanged; routes as 6px Gen 3 tubes on BG1 (gold visited, grey unvisited, blue sea);
  towns = disc nodes, landmarks = diamonds (OBJs, grey until visited); cursor = train-map gold ring; player head.
- **No rail view / no SELECT toggle. No name pill on the map. No "Town/City" type label** — the tray shows only the
  place name + a rail pictogram if the place has a Tosa Rail station (no Pokémon Center / Mart marks). Fly map = same screen, FLY header, "Ⓐ Fly here".
- Unvisited places shown greyed (nodes + routes), not hidden. User's Tosa terrain art kept exactly as is.

### Rotom Phone home: news ticker (approved 2026-11-17)
- The status-bar location text is removed. A newspaper pictogram is followed by a right-to-left scrolling headline strip, clipped at x 49–148 before the signal pips. Gold dots separate the headlines. The clock and signal are unchanged.
- Headlines come from a table `{ text, minBadges, maxBadges, flag, flagState }`. The eligible pool is built and shuffled once per phone open. The fallback line is "No news today, bzzt!".
- On hardware the strip is a wide text window on its own BG, scrolled with HOFS at 1px per frame and clipped with WIN0.

### Rotom Phone: implementation (2026-11-18, branch rotom-phone-impl)
- **Offline state (user request 2026-11-18):** until `FLAG_SYS_PHONE_ACTIVE` (was unused system flag 0x863) is set,
  the phone opens to an X-eyed Rotom face with empty signal bars and the clock only (no ticker, apps or strip).
  Mock: `mock_phone.py` 06_offline.png. Set the flag from the story script that switches the phone on.
- Home: `src/rotom_phone.c` (export_phone.py). The gold pill is an OBJ under the app tiles rather than a BG2 palette
  swap (the glare band crosses the slots, which would need more than 16 colours); it looks the same.
- CALL: `src/rotom_phone_call.c` is a standalone kit screen over the unchanged match-call data/logic (not a PokéNav
  mode). Contact heads come from a trainer-pic → overworld-sprite table (no data links trainers to OW sprites).
  No "new message" tag yet (there is no save data for it). Field calls show a buzzing Rotom Phone icon.
- QUESTS: `src/quests.c` (PSF port: data, save bits, script commands 0xe8-0xea, macros) + `src/rotom_phone_quests.c`.
  `startquest` / `rewardquest` / `completequest` / `unlockquest` / `completesubquest` buzz Rotom on the field.
  Quest content is placeholder (mockup samples + numbered quests) until real quests are written on dev.
- RADIO: `src/radio.c` + `src/rotom_phone_radio.c`; song lengths from `dev_scripts/radio/song_lengths.py`.
  Galar is stubbed (no songs, locked).
- MAP v2: `export_map_v2.py` + `RegionMap_LoadOrchidMapV2` in region_map.c. Placeholder places have no visited
  flags yet, so they stay grey. The Fly map cursor still moves freely (A only works on places you can fly to).
- PokéNav Condition / Ribbons retired behind `ORCHID_RETIRE_POKENAV_CONDITION_RIBBONS` (include/config/general.h).

## Pokédex HABITATS (2026-11-22 / 23)

Review page: https://claude.ai/artifact/DSMUW9W3u7BdwJ6APXue4b. Mock: `mock_habitats.py`; ROM art + data:
`export_habitats.py` → `graphics/pokedex/orchid/habitats_*`, `hab_*.png`, `src/data/pokedex_habitats.h`;
code: `src/pokedex_habitats.c` (START on the dex list).

Approved decisions:
- Region map view; the cursor hops habitat to habitat (sections with wild tables); the hovered habitat glows,
  its zone (Northern / Eastern / Southern / Western Tosa) is lit, other land dimmed (sea untouched), gold rim.
  Zones are set per area in the region map tagger (Habitat dropdown, `tags.json` "habitat"); Tiksi is one zone.
- "Ⓐ Route View" call to action above the route name. L / R switch region; the Tiksi tab appears once
  FLAG_VISITED_FURONG_VILLAGE is set. SELECT flips day / night (morning + day + evening share the day list).
- Seen → Captured → Catalogued. Captured = the caught flag (any acquisition); catalogued = caught a second time
  (`SaveBlock3.dexCatalogued`, set in `Cmd_trysetcaughtmondexflags`). One capture: category, HT/WT, AREA tab,
  level ranges. Two captures: dex description and encounter rates. Progress is per species, not per route.
- Icons: not seen = black silhouette, seen = greyscale, captured = colour + GREY Poké Ball, catalogued =
  colour + COLOUR Poké Ball (user 2026-11-23; replaced the gold book). The same balls mark list rows, the entry
  name pill, counts and map badges. A habitat badge needs both its day and night lists.
- A on a seen species opens its dex entry (B then returns to the list, not the route page).
- Wild tables: placeholders for every Tosa / Tiksi map (`dev_scripts/orchid_encounters/encounters.py`), day + night.

Day / night (OW_ENABLE_DNS) lives in `dev_scripts/orchid_dns/`: house windows, gym door, Pokémon Center upper
windows + door, Mart door only, station glass, Tosa Port jetty lamp bulbs (TosaPort tileset: lightpal.py,
lamps.py). Telok (Petalburg) and the Tiksi towns (Furong / Dewford, Drake Base Camp / Lavaridge, Ube City,
Tanglyn / Lilycove) use `towns.py`: the same lit Centre / Mart / house metatiles, plus each town's own buildings
(Palm Labs, Ube's tower, Tanglyn's mansion and houses); day look unchanged. Ube's olive house and street lamps
stay dark (no spare palette slot in UbeCity).

## Palm's research + Habitats round 4 (2026-11-23)

Mock: `mock_research.py` / `review_research.py` (all recommendations approved).
Code: `src/research.c` (+ `src/data/research_tasks.h`), QUESTS Research tab in `src/rotom_phone_quests.c`.

- Unlock: Professor Palm phones (pokenavcall) the first time you're outside in Timah City after the first badge
  (VAR_ORCHID_RESEARCH 0 -> 1 at the badge -> 2 after the call); the Research tab then appears in QUESTS
  (6-tab layout `quests_list6.bin`; the 5-tab layout stays before that). Call text must leave room for the
  "next" arrow (format width 168).
- Tasks are computed from the dex: zone surveys (one step per habitat, catalogue all day + night), night watches
  (zone's night-only species), Palm requests (catalogue one species; clipboard mark only in the habitat Palm
  names). Save keeps claimed / announced bits (SaveBlock3.researchClaimed / researchNotified).
- Claim in the app (A: Send to Palm): reward item + RP; Research Rank (5 ranks, 0/40/120/240/400 RP) with a gift
  per rank-up (key items already owned are skipped). The Rotom Phone says so (MSGBOX_ROTOM) when a catch finishes a task.
- Habitats: rows you can't use yet are locked (Surf / Rock Smash, per rod owned); unseen species with a share of
  5% or less show "?"; night lists show levels +2 with a moon.
- Night behaviour (wild_encounter.c): +2 levels and a 1-in-10 Hidden Ability at night.
- A on a species -> its dex entry; B returns to the same route page. No DexNav (user).
- Delta Leafeon / Glaceon location evolutions: Holon Mirage Forest / Holon Lake.

## Pokétopia Pass (replaces the Frontier Pass) — approved 2026-12-09
Review page: https://claude.ai/artifact/4Hso2AqPT56CrBqqtixeE4 · mockups: `mock_pass.py` + `pass_art.py`,
assets: `export_pass.py` → `graphics/poketopia_pass/`, `src/data/poketopia_pass.h` · code: `src/poketopia_pass.c`.

- A passport book over the BG3 grid, **always teal leather** (an object, not gender-themed; popups follow FRAME).
  Opens from a new start-menu entry **PASS** (between PLAYER and SAVE, icon `menu_icons.py` "PASS"), shown while
  `FLAG_SYS_FRONTIER_PASS` is set (no new flag). **PLAYER always opens the trainer card** now.
- Start menu: 9 rows use a 17 px pitch (9 × 17 + 6 = 159), fewer rows keep 18 (`export_start_bw2.pitch`).
- Three spreads, one index tab each (gold + 3 px further out when selected): **PASS** (inner cover with crest and
  perforated serial | data page: photo, name, ID No., BP, stamps n/12 (gold counts 2), Ⓐ Trainer Card, MRZ),
  **MAP** (island map with facility / place markers | details of the hovered marker), **STAMPS** (six passport
  stamps | the hovered stamp, how to earn silver / gold, the Brain; see "Pokétopia Pass: stamps" below). **No RECORDS** (Record Hall has them),
  **no Battle Video**.
- Controls: L / R turn pages, D-pad hops (map: nearest marker in that direction; stamps: 2 × 3 grid; on PASS
  ←/→ also turn), A acts (PASS: trainer card), B closes. The first open since power-on lands on PASS, later opens
  on the last page.
- Trainer card: Ⓐ fades to white into the card; B returns to the open pass on PASS without the cover animation.
- Facilities ↔ vanilla symbol flags: Spire = TOWER, Club = ARENA, Garden = PIKE, Market = PALACE, Factory =
  FACTORY, Dungeon = PYRAMID; DOME is a hidden spare. Stamp names: Summit, Groove, Bloom, Spice, Knowledge, Brave Stamp.
  Brains are placeholders except **Orchid Queen** (Garden). Everything is shown up front; only an unearned
  stamp's name reads ???.
- The Battle Market is held off the island (food market in Bura City): an edge chevron on the map.
- Map layout is a placeholder until the Battle Park maps exist; the player's head shows only on Pokétopia, at the
  current place (Pokétopia Gate / Corral City mapsecs).
- Index tabs sit **between the pages**: rooted at the paper edge, over the leather (behind the cover while it
  swings); the selected tab is gold and 3 px longer (user, 2026-12-09).
- Cursors: map = gold ring (6-frame ease-out glide, 1 px bob every 8 frames at rest); stamps = gold corner brackets
  (no pop: scaling breaks the 1 px ink rules); PASS = the gold Trainer Card pill.
- Motion: open = cover zooms in (0.25 → 1, overshoot, 12 f), slides onto the spine (8 f), swings open to the left
  (front → inside at the fold, 14 f), content fades in (6 f). Turn = content fades to paper (4 f), a **blank leaf**
  flips over the spine (14 f), new spread fades in (4 f). Close = reverse swing, shrink, fade to black.

### Pokétopia Pass: implementation (2026-12-09, branch poketopia-pass)
- BG0 page windows (pal 1 = copy of the book palette, so content fades without the book), BG1 static spread art
  (map in pal 2; PASS inner-cover border + crest in pal 1 and the photo backdrop in pal 2), BG2 book, BG3 grid.
- Page content = parts blitted from `parts.png` (pill / cap / header blanks, pictograms, stamps,
  serial digits) + text printed over them in the same window (glyph copies are masked, so text never erases art).
- A spread takes several frames to draw, so drawing goes through a **draw queue** with a per-frame scanline budget;
  windows reach VRAM only when their page is complete. The first spread is drawn (hidden) while the cover swings;
  later ones while the leaf flips.
- Cover / leaf = 2 × 3 OBJs (64x64 ×4, 64x32 ×2) on one double-size affine matrix; one 320-tile slot whose art
  (front / inside / leaf) is copied in VBlank when it changes. While scaled the matrix samples ~1 px wider than the
  placement so the separately rounded sprites never leave seams.
- The trainer photo is the front pic as an OBJ above the book, cropped to its frame in software.
- `SetBgAttribute` (priority etc.) only reaches the BG register on the next `ShowBg` — re-show the BG after it.

### Pokétopia Pass: stamps (approved 2026-12-09, look B)
Review page: https://claude.ai/artifact/WS7BSGsR5kvWZsKCftppco · art: `stamp_art.py` · mockups: `mock_stamps.py`.
- The facility symbols are **passport stamps** (tab + header STAMPS; Summit / Groove / Bloom / Spice / Knowledge /
  Brave Stamp). Flags stay the vanilla FLAG_SYS_*_SYMBOL ones.
- Each facility has its own stamp **shape**: Spire peaked, Club double circle, Garden scalloped, Market notched
  ticket, Factory octagon, Dungeon arch. Double ink rule + pictogram + short name, upright (tilting broke the text
  at GBA scale), nudged a pixel off-centre, a little ink wear on the rules.
- **Look B** (user's pick over A's facility inks + gold seal): silver stamp = slate ink (pass INK / INK_SOFT),
  gold stamp = gold ink (GOLD_DARK / GOLD) with dots between the rules. Wording: silver stamp / gold stamp.
- Unearned = a faint dashed outline of that facility's stamp shape and name (PAPER_SHADE).
- MAP details: a small stamp (no name) per grade; STAMPS right page: the stamp, its name, rubber-stamp icons on the
  Beat the Brain / Win a rematch rows.
- **New stamp:** the first time STAMPS opens after you earn one, it lands on the page (large and pale → lands with a
  1 px jolt and a knock), one after another if several. Seen grades: `VAR_PASS_STAMPS_SEEN` (=
  VAR_EVER_GRANDE_CITY_STATE; bit f silver, bit 8 + f gold).
- ROM: stamps are parts in the page palette blitted into the page windows; the landing stamp is one 64x64 affine OBJ
  (`stamps.png`, book palette).

## UI cleanup (2026-12-10) — message box + Trainer's Permit approved and built
Review page: https://claude.ai/artifact/L9yv5LdLy1wxtvu8FhX54H (branch `ui-cleanup`).
- **No coloured end-caps on text boxes.** `windows.dialogue_box` is a plain white panel with one ink edge
  (Gen 3 bevel, bottom hairline). The frame stays outside the text window: no more right-edge pass that put a
  blank frame tile over the window's last column (it clipped lines/▼ past 208 px). Field box, Mart (window back
  to 27 columns), PC, phone calls (184 px of text beside the Rotom icon), Rotom messages. User: "much better".
- **Trainer Card → Trainer's Permit**, called PERMIT in all dialogue (Union Room, cable club, Pass shortcut
  "Permit", Frontier gate, FRLG sticker/printer text). User feedback in order: "borders for everything" → "a little
  too flat" → "anti-forgery detailing like a passport / driver's licence" → "really nice".
- Permit look (`mock_permit.py`, variant A): the card's own edge is the ONLY outline; flat accent header band with
  a fine guilloche weave + dark lip, tier-metal microprint line under it; face = braided guilloche in ACCENT_PALE;
  photo on a flat ACCENT_PALE block; label (small font, ACCENT_DARK) + value (right-aligned) fields with no rules;
  guilloche rosette behind the fields in a cleared disc; holographic tier seal (metal disc, rings, star, glints) on
  the photo's corner; flat badge row, empty spots = PANEL_SHADE discs; back = rows + half-tone ghost portrait +
  signature line + faint `TP<TOSA<nnnnn` number. Same card palette roles (gender accent, tier metal 11-13).
- Built ("Yes, build it"): `export_permit.py` (replaces export_card.py; same output files / C symbols) draws with
  mock_permit's code. BG0 = front, link front, back per gender (ghost portrait), star patch, earned-badge patches;
  all labels/values are BG1 text (labels FONT_SMALL ACCENT_DARK/ACCENT_PALE). No back-row icon strips any more.
  Pic window BG3 (2,4) 9x10 over the photo block. Verified in mGBA: fresh / 5 badges + dex / female, front + back.
- Not done: seal shimmer (palette cycle on the glints) - open question on the review page.

## Plain std frames (2026-12-11)
User: "all textbox windows / YES/NO boxes match the new plain text box style" (the party menu prompt still had
the purple band). Decision (asked): **plain is the default, the other FRAME types stay.**
- `windows.std_frame` is now the plain message-box look on the 8px std border: white rounded panel (r4), one ink
  edge, shade on the bottom/right, bottom hairline 3px below the window. The old chunky band is `windows.band_frame`.
- FRAME **TYPE 1 = Plain** (replaces Orchid purple; its palette keeps the Orchid ramp for in-window accents like
  the save card band). TYPES 2-8 keep the band in their own ramp (`system_ext.kit_frame`).
- YES/NO art: `orchid_yesno.png` is plain, `orchid_yesno_band.png` is the band (tinted 13-15 as before);
  `LoadOrchidYesNoFrame` picks by `IsPlainWindowFrame()` (text_window.c). The PC loads through it too.
- Fixed-art boxes that bake `std_frame` follow automatically: bag frame (`orchid.png`), battle YES/NO dock and
  `sOrchidFrameTiles` (export_tray_bw2.py since U1b).
- Verified in headless mGBA (new game, TYPE 1): debug menu, party "Choose a POKéMON" / "Do what with…" + action
  menu, bag context menu + TOSS YES/NO. TYPE 2: bag context menu shows the blue band.
- Not touched: vanilla screens that load `gTextWindowFrame1_Gfx` directly (save-failed screen, DexNav search box).

## Battle, party, summary and field: BW2 strips (round 4, picked 2026-12-26)
Mockups: `mock_battle_bw2.py` (battle, party, summary) and `mock_start_bw2.py` (start menu, field pills); review
page https://claude.ai/artifact/U8zDYBcHGvTESza1hvNRx2. Replaces round 3's healthbox direction B. **Not built yet.**
- **Healthboxes: look V3 Two-tier.** One pointed 26-row block from the screen edge: white tier (name in today's
  gender colours, no glyph; Lv; caught ball) over a navy rail (gold HP tag + 48 px bar; the player's numbers left of
  the tag); EXP on its own bar under the player's block. Doubles/multi: same block, no EXP. Safari / Battle Garden:
  the ball label in the white tier, ball icon + "Left: n" in the rail.
- **Status: S1 pill.** 9-row pill after the name (ink rim, status colour, white 3x5 code).
- **Commands: menu A (BW2 row).** FIGHT across the top, BAG / RUN / POKéMON below; chamfered buttons, navy face
  with a coloured rim and label, selected = colour face with a gold rim. Safari commands use the 2x2 grid
  (POKéBLOCK doesn't fit the row). YES/NO: two stacked buttons at the tray's right.
- Move select: 22-row strips, type icon on a navy cap, name over PP; B BACK + L INFO hint tabs. Move Info (L):
  type + name on a tab above the tray, the tray laid out like the summary's move info (category tag, POWER / ACC.,
  two-line description).
- Party and summary use the same strips; summary tabs: three equal tabs, gold selected, chevrons dimmed at the ends.
- **Start menu: A, the banner restyled.** Right-edge navy column, selected entry = gold pointed tab with its name
  (approved slide-in kept).
- **Field pills: H2, two boxes.** Location + weather pill top-left, clock + time-of-day pill bottom-left, each a
  two-tier block; indoors the location box is the white tier alone. Radio toast: same block in the location slot,
  station name in its colour + frequency pill, song in the rail.
- Every element follows the spacing rule (nothing touches a border or another element, centred vertically);
  the mockups' checkers prove it.
- **PC boxes and Pokédex** (`mock_pcdex_bw2.py`, approved 2026-12-26): menu A buttons for PARTY POKéMON / CLOSE
  BOX, box title as a navy strip + count pill, navy dais + two-tier name block + type plate + item row on the
  left, recessed navy slots with a gold cursor rim; party panel = small party strips; context menu = a bottom
  dock (message left, 2 x 3 buttons, RELEASE red). Dex list = tab bar (TOSA / TIKSI), SEEN / OWN label rows,
  number-cap strips with the caught ball; INFO = four tabs, label rows, type plate + footprint, white
  description panel; SEARCH = label rows + menu A buttons.

**Build phases** (owner: "Approve, start build", 2026-12-26), each on its own branch:
U1a battle healthboxes (singles, doubles, Safari / Park) + S1 status pills; U1b command menu A, move select,
Move Info, YES/NO, lineups, and the battle message box (owner 2026-12-26: the text boxes must match the rest;
mock it in the V3 style first, then build; owner picked **T2 Two-tier** 2026-12-26: white text tier over a navy
rail holding the gold arrow, right end chamfered, level-up window as a 3x2 grid between the healthboxes, `mock_msgbox_bw2.py`); U1c party + summary; U1d start menu banner + field pills + radio toast; U1e PC;
U1f Pokédex; U1g the Bag (owner 2026-12-26: after U1a; mock it in the V3 style first).

**Old UI goes when the new lands** (owner 2026-12-26): each phase deletes the art, code paths and exporters it
replaces. U1a removed the vanilla healthboxes (art, element table, bar font, HP-text swap, `B_HP_PERCENTAGE_DISPLAY`),
the unused vanilla windows and bars, the vanilla lineup art and the direction-B healthbox export. The enemy shadow
keeps its palette as `enemy_mon_shadow.pal`. The 16x16 status icons went with U1c; U1b
removed the round-3 tray.

**U1b as built** (`export_tray_bw2.py`, imports `mock_battle_bw2` and `mock_msgbox_bw2` with `T.BUILD`): BG0 keeps
103 static tiles (the tray, pages 0-2) and every changing window is copied from a 534-tile pool
(`orchid_tray_pool.png`, 17 KB) by `OrchidDrawPoolWindow` / `OrchidFillPoolWindow`; the gold move strip is a
palette swap (12 SEL, 13 UPSEL). Button palettes come from a solver over slots 7 and 14: BG palettes 8-11 hold the
battlers' colours (`BattleLoadMonSpriteGfx`, doubles reach 11), 6 is the link VS frame, 15 the Arena judge and
debug menu, and 7 is free outside FRLG builds (Pokédude box). `orchid_tray_ext.pal` holds one palette per slot
in `sOrchidTrayExtSlots`. Geometry: box top 117, 13 px text pitch, the white tier's shade row is redrawn after
each fill and scroll (`OrchidTrayTextShade` / `OrchidTrayTextScrolled`), the rail arrow pulses in place instead of
bobbing. Level-up is the 3x2 grid (+N, then totals); the vanilla level-up banner is gone. Questions answered on
the dock wrap at 158 px (`IsOrchidYesNoQuestion`). Move names fall back small -> narrow -> narrower (every name a
player can get fits; Z-Moves and G-Max don't, and neither is obtainable). Removed with it: the round-3 tray art and
`export_battle.py`, the level-up banner, the vanilla "Move Info" prompt sprite. ROM: -13,312 bytes against U1a.

**U1c party as built** (`export_party_bw2.py`, records `mock_battle_bw2.party_row` / `party_lead` for the
positions and checks its own game emulation against the mockup pixel for pixel): rows are the player's battle
strip (26 rows on a 27 pitch, open on the right), leads the big slot with the HP numbers on a navy lip. Strips
don't sit on the tile grid, so every slot is its own window with its own palette (3-8), leads on BG1 and rows
alternating BG0 / BG1 so no two windows share a tile; the lip is a separate BG0 window over the lead (palette 9).
BG1 moved to char base 2, BG3 (weave) to char base 3. States are palette swaps (normal, gold selected, light
blue moving, grey partner); the player-gender themes are gone. Status is the S1 pill from U1a after the name
(a lead whose name is too wide puts it after the Lv); TM / evolution words are plain text (grey NOT ABLE).
Popups use a 9-slice BW2 white frame (tile 0x4F). The switch slide buffers each slot's window and lip on
whichever BG it is on (`OrchidSlide*`); the multi showcase slides the partner's slots in the same way, tile by
tile, instead of scrolling BG2 (tested in the North Face battle beside Haru, `g10_tiksi/play.py` b11). Row HP bars are 38 px (`PARTY_ROW_BAR_W`) so "999/999" clears them;
the mockup checks that worst case. Removed with it: round 3's `orchid_slots/buttons/grid.png`, `export_party.py`,
`mock_party.py`, `anim_party.py`, `mock_party_fixes.py`, the vanilla party background, Poké Ball sprites and
slot tilemaps, and 52 unused vanilla tables. ROM: +9,760 bytes against U1b (the summary half is still to come).

**U1c summary as built** (`export_summary_bw2.py`, renders `mock_battle_bw2.summary_page` / `summary_moves` with
the runtime pieces stubbed and records where they go; `--check DIR` rebuilds all 9 screens from the tilemaps and
compares them with the mockup): BG1 holds the rail (tabs, or "Forget which move?" with its scroll marks), the left
column and the button hints (patched over rows 17-19); BG2 the right-hand page, which still slides 136 px under
WIN0; BG3 the still navy weave; BG0 five windows. One palette set (`screen.pal`: art, bars, text) replaces the
male / female themes. The SKILLS page cycles STATS / IVs / EVs with A; IV and EV bars are gold, HP takes its green /
yellow / red ramp from the 48 px scale. Move strips are 4 slots; the learn screen (option A) scrolls the five
moves by one and marks the new one with a gold NEW tag. The front pic is centred on the dais by its drawn box.
The left plate's HP bar is 38 px like the party rows, so "999/999" clears it; a long nature name ("Naughty")
and both marks only fit in small-narrower, so that row steps down as a whole (`OSum_PrintNature`; the mockup
checks all 25 natures). Text lines are placed one by one at the mockup's pitch, so AddTextPrinter's u8 line
spacing never comes into it. 695 tiles of 704 at char base 2. With `P_CAN_FORGET_HIDDEN_MOVE` TRUE the HM
message never shows (the tray still has a place for it). Removed with it: round 3's `export_summary.py`,
`mock_summary.py`, `summary_ext.py`, `summary_extras.py`, `anim_summary.py`, the male / female palettes, the Poké
Ball, item icon and arrow sprites, the markings, every vanilla summary graphic (tiles, page tilemaps, move-effect
tilemaps, move selector, A/B buttons) and the 16x16 status icons with `export_status.py` (the pills replaced them
everywhere). `voyages/delta/ui_mocks.py` imported the old party / summary / PC / Pokédex mocks; it went with U1e.
ROM: -18,176 bytes against the U1c party build, so U1c as a whole is -8,416 bytes against U1b.

**U1d start menu, field boxes and radio toast as built** (`export_start_bw2.py`, renders
`mock_start_bw2.start_a` / `place_box` / `clock_box` / `toast_box`; `--check DIR` rebuilds them from the
pieces the game uses and compares them with the mockup, every entry count 1-9 at every cursor): every shape is
an end piece plus one repeating column, so `graphics/start_menu/hud_pieces.png` holds the four end pieces
(tab end, both box ends, the note), the 16 weather / time pills and the 6 frequency pills, and
`src/orchid_hud.c` draws the boxes into a window by filling the column a row at a time and blitting the rest.
Colours are `start_obj.pal` roles; each box loads its own copy with the pill's ramp in the accent slots (place
box: the weather now; clock: the time of day; toast: the station, BG palette 14). The rail keeps round 3's
banner strip (`banner.png`, 1-9 entries) and slide, scaled to clear the tab and the 128 px box canvas. Icons are
no longer muted; each is centred in its row by its drawn box. Indoors the place box is the white tier alone.
Checked headless against the mockup pixel for pixel (8 and 9 entries at every cursor, all 11 weathers, indoors,
five stations' toasts). Safari / Pyramid chips and the map-name popup are unchanged. Removed with it: the v2
banner header block, `weather_caps.png`, `menu_icons_muted.pal`, `mock_start_v2.py` and their exporters in
`export_system.py`. ROM: +1,440 bytes.

**U1e PC boxes as built** (`export_pc_bw2.py`, renders `mock_pcdex_bw2`'s PC states; `--check DIR` rebuilds the
static screen, every gold cursor and the party panel at each slide step and fill from the game's own pieces
and compares them with the mockup). BG1 is the screen art (weave, info column, header buttons, title strip, box
frame) and is opaque except the box's hole, so no window clipping is needed; the info and title windows start
as copies of the art (their own LEFT palette) and are printed over, and the party panel slides in over the box
a tile row at a time. Gold cursors on PARTY POKéMON, CLOSE BOX, the title strip and the party slots are tile
variants; the ring is used only in the box. BG2 is the box's floor and 30 spots in one of six box colours
(COLOUR in the title menu replaces wallpapers), 512 px wide for the slide. BG0 holds the party slots' Lv and HP
fill (transparent windows that slide with the panel) and the dock along the bottom, which replaces every popup:
messages, the menu as two columns of buttons (RELEASE red), YES over NO, the box chooser strip for jump and
deposit, the colour swatches and item descriptions. The dock is drawn into its window once a frame at most, with
word-wide fills. The multi-move layer borrows BG0 at the 24 x 23 spot pitch; the dock and slots are redrawn
after it. Markings and the count pill are drawn in C. Checked headless: box, hover, menu, pick up and place,
SHIFT, the party panel and CANCEL, title menu, jump (and the message clearing after it), colour picker with live
preview, multi-move (icons line up with the box sprites), MOVE ITEMS (give from the Bag, INFO, TAKE, carry,
give), deposit, and Continue BOX operations. MARK moved into the dock afterwards (owner picked "A", 2026-12-26):
the four marks as buttons, 7 x 7 glyphs centred on the face, white when set, over OK / CANCEL; A toggles, OK keeps,
CANCEL or B leaves them as they were. The PC no longer uses the vanilla markings popup (the Rotom Phone's
conditions page still does, so `mon_markings.c` stays). Wells (owner 2026-12-26, "on the pc it should match the
Pokédex"): the box spots and party slots are Habitats' white wells (ink rim, shade top-left lip, white bottom-right),
the cursor's gold; the box colour is now the floor between the wells. Spots round one row more than Habitats'
radius 3 (`SPOT_CORNER`) so the top-left one clears the panel's slanted ends. The cursor sprite is the gold well's
inside at priority 2 under the icons (`RING`, `RING_FLASH`); while moving several it is the gold outline
(`CHIP_RING`, also the colour swatches' ring) at priority 0, since a filled well would cover the multi-move layer.
ROM: -1,376 bytes (the wells repeat and flip more than the strips did). Still vanilla: the box naming screen (the shared naming
screen). Removed with
it: round 3's `export_pc.py`, `mock_pc.py`, `anim_pc.py`, `graphics/pokemon_storage/orchid/`,
`pokemon_storage_orchid.h`, the chevron and chooser sprites, every vanilla PC graphic (scrolling background,
hand cursor, display frame, party menu, close box button, chooser popup, item info frame, waveform, text window
palette) and all the wallpapers with their build rules (`wallpapers.h` keeps the enum and Walda's two counts), the
storage-menu and wallpaper entries in `graphics.c`, and `voyages/delta/ui_mocks.py`. ROM: +8,672 bytes (the
cleanup took off 1,312).

**U1f Pokédex as built** (`export_dex_bw2.py`, renders `mock_pcdex_bw2`'s Pokédex pages into four sheets: list,
entry (INFO, AREA, post-catch), other (CRY, SIZE) and search; `--check DIR` rebuilds all 15 pages from the
sheets and tilemaps and compares them with the mockup). Layout numbers come from `src/data/pokedex_bw2.h`.
The list is a 16 x 32 tile ring window on BG2. Each row is drawn in a scratch window, from the white or gold
row piece plus number, name and ball, then copied into the ring at `(entry * 17) & 0xFF`. Only the touched
tile rows are uploaded, and BG2VOFS scrolls it. Rows sit 17 px apart, so they share tile rows: the gold row is
its own piece (reprint old and new), not a palette swap. BG1 under the rows is the weave, and BG3 art covers
it everywhere except the list hole. A flashes the gold face (UI colour 15, used only by the row piece). The
tab rail is in the art in four variants: TOSA/NATIONAL either way round, TOSA alone, and RESULTS. The mock's
TIKSI tab became NATIONAL (the game's modes). Pictures are centred on their drawn pixels (bounding box from
the sprite's frame image, as in the PC). Unseen species show neither picture nor types. Every caught
Pokémon gets the colour ball (the old "catalogued" flag is gone). Entry tabs are one tilemap each with the
tab bar and chevrons baked in, so the arrow sprites are gone. The AREA map shows through the well's
square hole (WIN0). CRY's waveform window shows through the scope hole, and its hint is in the art. SIZE's
silhouettes take INK and NAVY_LIGHT from the UI palette. The post-catch page's NEW tab and title are in the
art and no longer pulse (the mock is still). Search has one map per cursor (rows 0-3, SEARCH, CANCEL):
chevrons are bitmaps blitted into the text window, type icons are sprites, and an empty slot says ANY.
Habitats keeps its round-3 layout (`ODex_FillGrid`, `gOrchidDexScreen_Pal`, `gOrchidDexBall_Gfx`; `export_dex.py`
now writes only those) but was restyled to match afterwards (2026-12-26, no mock round): `dex_ext.HAB_THEME`
("bw2") turns the accent roles navy, `HAB_GRID_PAL` makes the grid navy, and `hab_header` / `hab_tray` add the
gold rule the BW2 rails and docks have and drop the stitched seam. The layout is unchanged. Removed: `pokedex_orchid.h`, the round-3 dex sheets and tilemaps, row, thumb,
needle and scope art, `anim_dex.py`, `postcatch_dex.py`, the arrow sprite field, and 14 vanilla dex
graphics nothing used (menu, list, info, cry, size and search maps and sheets, start-menu maps). `mock_dex.py`
stays: Habitats, the Tosa map tools and the SIZE mock use it. ROM: +2,912 bytes on U1e (the vanilla cleanup
took off 5,728).

**U1g Bag as built** (`export_bag_bw2.py`, renders `mock_bag_bw2`'s G1 Tabs frames; `--check DIR` rebuilds all 11
frames (items, TMs, key items, menus of two, four and five actions, toss count, YES/NO, message, sell count and
sell YES/NO) from the exported pieces and compares them with the mockup pixel for pixel). BG2 holds the screen
art, the pocket tab rail (rows 31 and 0-2 swapped per pocket) and one row piece per list row (white or gold by
palette, a plain strip or a number cap in the TM pocket); it sits 1 px higher than the screen (BG2VOFS 255) so the
16 px rows are whole tile rows. BG1 is one window over the bottom five tile rows that holds either the
description (icon cap and white box) or the dock, drawn from pieces with the shared `orchid_canvas.c` (split
out of the PC's canvas, which now uses it too): message box at the left with menu A buttons at the right, three
columns across the dock for five or six actions with no message, YES over a red NO, the counter with the item
icon, "×NN" and gold arrows; one row of buttons is centred where two would go. BG0 holds the list text, the
scrollbar thumb, the SEL pill on the registered item and the dock's message, which has its own palette slot so
the text printer's down arrow is outlined in ink. Messages print a page at a time, each centred on its own
lines, 14 px apart. Selling puts a money strip on the dais and lifts the satchel over it. The swap line is 9
sprites under the gold row. The item icon is centred by its drawn box, read back from OBJ VRAM. BG3 is free.
Checked headless: all five pockets, scrolling, the five-action berry menu, toss (count, YES/NO, message),
register (SEL), sort, swap, a two-page Escape Rope message, a TM (boot-up, teach YES/NO, party), give, CHECK TAG,
returning from the party and the Berry Tag, sell with money, deposit (and the key-item refusal) and the battle
Bag. Differences from the mockup: real item descriptions and counts (no ×99 cap; items that are never used up, such as key items and the reusable Escape Rope, show no count),
the TM pocket's CLOSE BAG is a plain strip, TM stats are gone. Removed with it: the satchel screen art, wheel,
ring, pocket icons in the ROM, thumb, HM icons, rotating ball, select button, the vanilla bag art and menu map,
`item_menu_satchel.h`, the old windows, scroll and switch arrows, pocket-name and TM-stat printing, and
`export_bag.py`, `mock_bag.py`, `anim_bag.py`, `bag_screen.py`, `mock_review.py`. Kept: `gBagScreen_Gfx` (Battle
Pyramid bag), the satchel sprites, `satchel_arrow.png` (Rotom Phone radio and Habitats) and `pocket_icons.png`
(not in the ROM; `mock_bag_bw2`'s G2 look and `sprites.py` use it). ROM: -2,880 bytes on U1f.

**U1h save card as built (SV2, picked 2026-12-26)** (`export_save_bw2.py`, renders `mock_save_party_bw2.sv2`;
`--check DIR` rebuilds the card from the rows the game uses and compares it with the mockup, both genders, with
and without the Pokédex, and checks the widest map name fits the white tier): the HUD's place box grown
downwards, docked top left. The place on the white tier, then PLAYER / BADGES / POKéDEX / TIME on navy, gold
labels at x 6, white values right-aligned, the player's name in its dark-background gender colour. POKéDEX is
left out before the Pokédex, so there is a 4-line and a 3-line card; the slant runs the card's full height, so
each is stored as rows (`sOsvRows4` / `sOsvRows3`: one colour up to two end pixels, 496 bytes) and drawn into a
canvas that becomes six 64x32 OBJs in their own copy of `start_obj.pal` (the name colour in SPARE_A). Removed
with it: the purple card (`save_card.png`, `system_ext.save_card`, `export_system.export_card`, the
`OSM_CARD_*` numbers, the std save window). `mock_system.render_save` now draws SV2. ROM: -3,552 bytes.

**U1i party screen as built (P3 staggered cards, picked 2026-12-26)** (`export_party_bw2.py`, renders
`mock_save_party_bw2.card(..., "P3")`; the check rebuilds the cards from the exported art and positions and
compares them with the mockup, and spacing-checks the no-HP card with every description word): six 117x36 cards
with pointed ends, two columns, the right column 18 px lower, so the slots read 0-5 down the screen in a zigzag.
UP / DOWN still step one slot; LEFT / RIGHT hop across the pair. Built with a 2 px gap (mocked 3) and the top row
at y 1, so the bottom-right card clears the message box frame (y 133). The same six places serve singles,
doubles (the top two are the battlers), multi and the showcase; switching slides each card off its own side.
Card rows alternate BG0 / BG1 (cards in a column share a tile row). TM / evolution / contest descriptions sit
in place of the HP numbers, right-aligned, in a narrower small font if they would come within 3 px of the Lv
(Lv100 + DON'T HAVE). Removed with it: the lead art, the lead's navy HP lip windows and palette, the three
per-layout window tables, the left / right column info rects, `IsLeadPartyBox`, the pill-after-Lv fallback,
and `mock_battle_bw2.party_lead` / `party_row` / `party_screen`. ROM: -10,816 bytes.

**U1j last-used-Ball box as built (V2 gold tab, picked 2026-12-26)** (`export_lastball_bw2.py`): the R box beside
the battle menu in wild battles is a navy card with an ink outline and 2 px corner cuts, a gold tab across the
top holding the white R key (centred, 5 px each side), and gold cycle arrows by the Ball's foot that show only
while R is held. Same 32x64 sprite and placement as before; its colours sit in the ability pop-up palette's
free indices 8-15 (roles as ArrowsChangeColorLastBallCycle reads them). The L-button and no-cycle variants
are deleted (an #error guards the config). ROM: unchanged.

**U1k Ability / held-item pop-up as built (P1 Navy tab, picked 2026-12-26)** (`mock_popup_bw2.py`,
`export_popup_bw2.py`): when an Ability or a held item (a Berry, an Orb, a Gem, White Herb...) takes effect, the
battler's side shows a navy plate with the name in white ("Blaziken's") over the Ability or item in gold. The
player's runs in from the left screen edge, the foe's from the right; the pointed end follows the longer line
(5 px from the straight end and the point, 6 px point), so short names give a short plate. Both lines are
centred in their tier on one text box (rows 2-12, apostrophes to descender shadows). battle_interface.c draws
the plate and text in a canvas and copies it into the battler's two 64x32 sprites (OrchidPopUp_Draw), so
UpdateAbilityPopup redraws it whole; if OBJ VRAM is full there is no pop-up (the battle text still says it).
Colours are the pop-up palette's indices 1-7 (8-15 stay the R box's). The old white/grey art, its make rule
and the sprite text printing are deleted. Tested headless: Berry (singles, doubles), foe Ability (singles,
doubles); pixel-identical to the mock. ROM: -1,376 B.
