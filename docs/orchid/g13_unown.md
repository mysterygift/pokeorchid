# G13: the Unown, Cynthia and the Alph Key

Section 8 of `story_plan.md`, built 25 December 2026. The scripting is in. The new art is only in mockups, waiting for
the owner's picks (see "Art" below). Until then the story runs without it: the niches stay dark and no tablets come up,
but every scene, flag and door works.

## When it starts

The research team at Tanoby Ruins rings the first time the player is free out of doors with all three of these set:

| Flag | Set by |
|---|---|
| `FLAG_HOLON_FABA_DEFEATED` (0x286) | Faba's battle on Holon Research Tower 2F. **G16 must keep setting it** when it rebuilds the tower |
| `FLAG_CYNTHIA_BEATEN_AT_LAKE` | Cynthia's battle at Holon Lake. She's only at the Battle Café after it |
| `FLAG_SEVII_TANOBY_OPEN` | Seven Island's Tanoby Key (Sevii S6). The chambers have to be open |

The trigger flag already existed, so no new flag was claimed for it. Debug: Flags & Vars, the last item, "Toggle Faba
beaten". The call is `UnownStory_Update` in `src/tanoby_delta.c`, run from the overworld frame beside Palm's calls.

## The story as built

1. **The call** (`data/scripts/unown_story.pory`). The research team says the Unown are all moving at once and the
   readings are off the charts, asks for "somebody who knows Unown", says Sinnoh's Champion is in Tosa, and is cut off.
2. **The Battle Café.** Talking to Cynthia: she was reading about the Sevii ruins, you tell her about the call, she puts
   the book down and says she'll meet you at Tanoby Ruins. She's gone from the café until the Key; her rematches
   continue afterwards.
3. **Tanoby Ruins.** A researcher from the team stands by Monean Chamber from the call on. Cynthia waits by Monean's door
   until the first chamber wakes, then she's in every chamber, by the door.
4. **The chambers.** Each of the seven has its own letters (the ones it had in FireRed). From the moment Cynthia arrives,
   a niche in the back wall lights for that chamber's letters the player owns, counted in the party and the PC. When they
   own all of them, the chamber wakes: a flash, every niche alight, a tablet for each letter in the maze, and Cynthia
   talks. Her seven talks come in order however the chambers are woken: the Ruins of Alph, Solaceon, the Johto story of
   wishes made real, her grandmother in Celestic Town, the hum, Sinnoh's oldest story, then the way down.
5. **The Heart.** Once all seven are awake, Viapois Chamber's middle eye slab sinks and opens on steps down to a new room,
   the Heart. Eight Unown circle a light there (they read ALPHKEY! clockwise from the top), vanish all at once and leave
   the Alph Key on the floor. Cynthia points you at Tanoby Delta and goes back to the café.
6. **Tanoby Delta.** All five doors are sealed with Seven Island's carved slab until the Key. At any door, with the Key,
   you put it in the hollow and all five sink. The Delta's word puzzle and Arceus are unchanged.

**Hints:** Cynthia gives one nudge in each chamber ("The Unown in here are the ones to ask", then "Each kind of Unown in
this room has a light of its own, I think"). The Delta's slab mentions a hollow shaped like a key. Nobody explains the
counting.

**Never locked in:** every chamber and the Heart keep their exits; the Viapois step only warps once it has sunk.

**How it differs from the Delta:** the Delta asks you to read the Unown and say a word at a door. Here you catch them,
and the room answers by itself.

## Flags

All from `// FREE` marks, story flags only (no item-ball flags):

| Flag | Id | Was |
|---|---|---|
| `FLAG_UNOWN_VIAPOIS_AWAKE` | 0x133 | `FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN` |
| `FLAG_RECEIVED_ALPH_KEY` | 0x134 | `FLAG_MET_ARCHIE_SOOTOPOLIS` |
| `FLAG_TANOBY_DELTA_UNSEALED` | 0x135 | `FLAG_MET_MAXIE_SOOTOPOLIS` |
| `FLAG_UNOWN_CALL` | 0x3B8 | `FLAG_RECEIVED_SHOAL_SALT_1` |
| `FLAG_UNOWN_CYNTHIA_JOINED` | 0x3B9 | `FLAG_RECEIVED_SHOAL_SALT_2` |
| `FLAG_UNOWN_MONEAN_AWAKE` .. `_RIXY_AWAKE` | 0x3BA-0x3BF | `FLAG_RECEIVED_SHOAL_SALT_3` .. `SHOAL_SHELL_4` |

No trainer slots. Temp flags: FLAG_TEMP_12 (Cynthia in a chamber or the Heart, the researcher outside), FLAG_TEMP_13
(Cynthia outside, the Key on the Heart's floor). VAR_TEMP_1 runs the waking and the ring from the frame tables.

## The Alph Key

A real key item, `ITEM_ALPH_KEY` = 739, in the place of the Key to Room 1, which nothing gave. It uses that key's icon
for now (option A on the pieces sheet). Option B is a new stone key with the Unown eye, V1 and V2.

## Maps

- `SevenIsland_TanobyRuins_Heart`: new, at the end of `gMapGroup_Sevii`, 17 x 12, made from Viapois Chamber's own outer
  walls and floor by `dev_scripts/g13_unown/heart.py` (no new tiles). Same map section as Viapois, no name pop-up, no
  wild Pokémon, no map preview.
- The seven chambers, Tanoby Ruins outside, `ChanguCity_Cafe` and `TanobyDelta` were edited by
  `dev_scripts/g13_unown/install_maps.py` (once; it refuses to run twice) and by hand. Edit them in Porymap from now on.

## Art (waiting for the owner)

Mockups in `dev_scripts/g13_unown/mockups/`, drawn by `art.py` and `mockups.py` (`.venv/bin/python -B
dev_scripts/g13_unown/mockups.py`):

- `g13_1_pieces.png`: the lit niche, the 28 letter tablets, the Heart's light, the sunk slab and the Key icon, V1 and V2.
- `g13_2_chambers.png`: Liptoo Chamber asleep, half lit and awake.
- `g13_3_heart.png`: Viapois with the way down, and the Heart before and after the ring.
- `g13_4_delta.png`: the Delta sealed and open (existing tiles only).

To install a pick: pack the chosen pieces into `gTileset_TanobyChamber` (263 tiles and 365 metatile ids free) and set the
`METATILE_TANOBY_*` ids in `include/constants/tanoby_unown.h`. While an id is 0 the game leaves that piece out. The way
down uses the Delta's open door (0x3A6, V1) until then.

## Testing

`dev_scripts/g13_unown/play.py` runs it headless: the call, the café, the chambers waking (Unown put in the PC by the
test), the Heart and the Key, and the Delta opening.
