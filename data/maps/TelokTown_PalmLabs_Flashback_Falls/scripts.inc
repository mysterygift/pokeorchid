TelokTown_PalmLabs_Flashback_Falls_MapScripts::
# 3 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TelokTown_PalmLabs_Flashback_Falls_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TelokTown_PalmLabs_Flashback_Falls_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
# 12 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TelokTown_PalmLabs_Flashback_Falls_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TelokTown_PalmLabs_Flashback_Falls_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	special FieldGrayscaleOn
	return

TelokTown_PalmLabs_Flashback_Falls_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 7 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, TelokTown_PalmLabs_Flashback_Falls_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0
	.2byte 0

TelokTown_PalmLabs_Flashback_Falls_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0:
# 8 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	special CutsceneHidePlayer
# 9 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

TelokTown_PalmLabs_Flashback_Falls_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 13 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	map_script_2 VAR_TELOK_TOWN_STATE, 2, TelokTown_PalmLabs_Flashback_Falls_EventScript_Narration
	.2byte 0


TelokTown_PalmLabs_Flashback_Falls_EventScript_Narration::
# 18 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	call Cutscene_EventScript_Start
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	applymovement LOCALID_CAMERA, TelokTown_PalmLabs_Flashback_Falls_EventScript_Narration_Movement_0
# 21 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	message TelokTown_PalmLabs_Flashback_Falls_EventScript_Narration_Text_0
# 22 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	call Cutscene_EventScript_Read
# 23 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	call Cutscene_EventScript_Finish
# 24 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	warpsilent MAP_TELOK_TOWN_PALM_LABS_FLASHBACK_RESERVE, 45, 12
	return


# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
TelokTown_PalmLabs_Flashback_Falls_EventScript_Narration_Movement_0:
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	walk_slow_up
	step_end

TelokTown_PalmLabs_Flashback_Falls_EventScript_Narration_Text_0:
# 21 "data/maps/TelokTown_PalmLabs_Flashback_Falls/scripts.pory"
	.string "In all my 20 years living in Tosa I've\n"
	.string "never seen such dramatic changes in\l"
	.string "species, and it's no coincidence that as\l"
	.string "the region has developed, Pokémon\l"
	.string "numbers have dwindled.$"
