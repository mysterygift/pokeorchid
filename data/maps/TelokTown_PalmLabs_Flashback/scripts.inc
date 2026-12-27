TelokTown_PalmLabs_Flashback_MapScripts::
# 8 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TelokTown_PalmLabs_Flashback_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TelokTown_PalmLabs_Flashback_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
# 17 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TelokTown_PalmLabs_Flashback_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TelokTown_PalmLabs_Flashback_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	special FieldGrayscaleOn
	return

TelokTown_PalmLabs_Flashback_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 12 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, TelokTown_PalmLabs_Flashback_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0
	.2byte 0

TelokTown_PalmLabs_Flashback_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0:
# 13 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	special CutsceneHidePlayer
# 14 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

TelokTown_PalmLabs_Flashback_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 18 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	map_script_2 VAR_TELOK_TOWN_STATE, 2, TelokTown_PalmLabs_Flashback_EventScript_Narration
	.2byte 0


TelokTown_PalmLabs_Flashback_EventScript_Narration::
# 23 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	call Cutscene_EventScript_Start
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	applymovement LOCALID_CAMERA, TelokTown_PalmLabs_Flashback_EventScript_Narration_Movement_0
# 26 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	message TelokTown_PalmLabs_Flashback_EventScript_Narration_Text_0
# 27 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	call Cutscene_EventScript_Read
# 28 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	call Cutscene_EventScript_Finish
# 29 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	warpsilent MAP_TELOK_TOWN_PALM_LABS_FLASHBACK_FALLS, 18, 57
	return


# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
TelokTown_PalmLabs_Flashback_EventScript_Narration_Movement_0:
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
# 25 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	walk_slow_right
	step_end

TelokTown_PalmLabs_Flashback_EventScript_Narration_Text_0:
# 26 "data/maps/TelokTown_PalmLabs_Flashback/scripts.pory"
	.string "It's dire times in the Tosa region. We've\n"
	.string "seen unprecedented changes in Pokémon\l"
	.string "populations across the region.$"
