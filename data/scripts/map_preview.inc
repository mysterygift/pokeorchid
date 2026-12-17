@ A map preview for a place entered on foot (src/map_preview_screen.c). Warps show theirs while the map loads.
EventScript_WalkInMapPreview::
	lockall
	fadescreen FADE_TO_BLACK
	callnative ShowWalkInMapPreview
	waitstate
	releaseall
	end
