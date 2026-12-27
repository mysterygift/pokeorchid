# Narrated cutscenes with a moving camera

A cutscene that cuts between places while the camera pans and the narration pages itself, with a black-and-white filter if
you want one. Prof. Palm's flashback uses it: `TelokTown_PalmLabs_Flashback` (Tosa Port, left to right), `_Falls` (Kantu
Falls, bottom to top) and `_Reserve` (East Tosa Reserve, diagonal). Copying one of those three is the quickest start.

## How it fits together

Each place is a small map of its own that borrows the real place's layout, so it can have its own cast and never touches
the real map. A story variable starts each scene. The player is there but hidden, an invisible camera object does the
moving, and each scene ends by warping to the next one.

| Piece | What it does | Where |
| --- | --- | --- |
| `call(Cutscene_EventScript_Start)` | First line of a scene: locks the controls, lets the cast move, puts the camera where the player stands, turns on self-paging text | `data/scripts/cutscene.pory` |
| `call(Cutscene_EventScript_Read)` | After each `message(...)`: prints it to the end and leaves it up for 2.5 seconds | same |
| `call(Cutscene_EventScript_Finish)` | Before leaving: waits for the camera, closes the box, turns self-paging text off | same |
| `special(CutsceneHidePlayer)` | Hides the player and the follower Pokémon | `src/field_specials.c` |
| `special(FieldGrayscaleOn)` / `Off` | The black-and-white filter, fades included | `src/field_specials.c`, `src/palette.c` |
| `warpsilent(MAP, x, y)` | A cut: fades out and in with no warp sound | engine |

## Making one

1. **Make the maps.** Copy a flashback map's folder for each place. In `map.json`, change `id`, `name`, `layout` (the real
   place's) and `object_events`. Keep `show_map_name` false, `connections` null, and no warps.
   Use the same `music` in every map, or it changes at the cut. Keep `region_map_section` on somewhere the player has
   already been: the real section would light the place up on the Town Map.
2. **Register them.** Add each map to the end of a group in `data/maps/map_groups.json` (adding in the middle renumbers
   the maps after it and breaks saves; `gMapGroup_TosaRoutesAndInteriors` is full), and its `scripts.inc` to
   `data/event_scripts.s`.
3. **Keep the map preview away.** Add each map to the cutscene cases in `GetMapPreviewId`, `src/map_preview_screen.c`.
   Otherwise the picture for its `region_map_section` can appear at the cut.
4. **Write the scene.** `VAR_MY_STORY` is any variable that is at 2 only while the cutscene runs:

```
mapscripts MyCutscene_Falls_MapScripts {
	MAP_SCRIPT_ON_TRANSITION {
		special(FieldGrayscaleOn)       // leave out for colour
	}
	MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE [
		VAR_TEMP_1, 0 {
			special(CutsceneHidePlayer)
			setvar(VAR_TEMP_1, 1)
		}
	]
	MAP_SCRIPT_ON_FRAME_TABLE [
		VAR_MY_STORY, 2: MyCutscene_Falls_EventScript_Scene
	]
}

script MyCutscene_Falls_EventScript_Scene {
	call(Cutscene_EventScript_Start)

	applymovement(LOCALID_CAMERA, moves(walk_slow_up * 30))
	message(format("First line of narration."))
	call(Cutscene_EventScript_Read)
	message(format("Second line, over the same pan."))
	call(Cutscene_EventScript_Read)

	call(Cutscene_EventScript_Finish)
	warpsilent(MAP_MY_CUTSCENE_NEXT, 45, 12)   // the last scene does setvar(VAR_MY_STORY, 3) first and goes home
}
```

5. **Start and end it.** Start with `setvar(VAR_MY_STORY, 2)` and a `warpsilent` to the first map. The map the last scene
   goes back to must run `special(FieldGrayscaleOff)` in its `MAP_SCRIPT_ON_TRANSITION`, or the game stays grey.

## Aiming the camera

- It starts at the warp's `x, y`. **Never start on water**: that brings up the surfing sprite. Pan onto it instead.
- The screen shows 7 tiles either side of the camera, 5 above and 4 below. The message box covers the bottom three rows.
- Pans: `walk_slow_right`, `walk_slow_up`, `walk_slow_diag_southeast` and so on. Slow steps take 32 frames a tile, or
  about 2 tiles a second. Palm's three pans are 18, 30 and 31 tiles.
- The camera ignores collision, but keep it 7 tiles from the map's edges or the border shows.
- The pan and the text run together and the scene waits for the longer one. A short pan just holds on its last view, so end
  it on something worth looking at.

## Casting

- Pokémon are `OBJ_EVENT_GFX_SPECIES(NAME)`. What lives where is in `src/data/wild_encounters.json`.
- **About five species near the camera at once.** Each takes roughly 110 of the 1,024 sprite tiles, and eight spread along
  one pan broke sprites up. Repeats of a species are free. Sixteen objects at most can be loaded, the player and camera included.
- Match `elevation` to the tile (3 for ground, 15 for the stepping stones in water). `MOVEMENT_TYPE_WANDER_AROUND` with a
  range of 1 looks alive without anyone leaving the shot.
- East Tosa Reserve's low stone lines count as shallow water, so anyone wandering over them splashes.
- With the filter on, mid-grey Pokémon such as Rhyhorn vanish against grass. Pick dark or pale ones.
