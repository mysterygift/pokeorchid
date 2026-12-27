TelokTown_PalmLabs_Flashback_Reserve_MapScripts::
# 3 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TelokTown_PalmLabs_Flashback_Reserve_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TelokTown_PalmLabs_Flashback_Reserve_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
# 12 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TelokTown_PalmLabs_Flashback_Reserve_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TelokTown_PalmLabs_Flashback_Reserve_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	special FieldGrayscaleOn
	return

TelokTown_PalmLabs_Flashback_Reserve_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 7 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, TelokTown_PalmLabs_Flashback_Reserve_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0
	.2byte 0

TelokTown_PalmLabs_Flashback_Reserve_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0:
# 8 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	special CutsceneHidePlayer
# 9 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

TelokTown_PalmLabs_Flashback_Reserve_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 13 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	map_script_2 VAR_TELOK_TOWN_STATE, 2, TelokTown_PalmLabs_Flashback_Reserve_EventScript_Narration
	.2byte 0


TelokTown_PalmLabs_Flashback_Reserve_EventScript_Narration::
# 18 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	call Cutscene_EventScript_Start
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	applymovement LOCALID_CAMERA, TelokTown_PalmLabs_Flashback_Reserve_EventScript_Narration_Movement_0
# 21 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	message TelokTown_PalmLabs_Flashback_Reserve_EventScript_Narration_Text_0
# 22 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	call Cutscene_EventScript_Read
# 23 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	message TelokTown_PalmLabs_Flashback_Reserve_EventScript_Narration_Text_1
# 24 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	call Cutscene_EventScript_Read
# 25 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	call Cutscene_EventScript_Finish
# 26 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	delay 30
# 27 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	setvar VAR_TELOK_TOWN_STATE, 3
# 28 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	warpsilent MAP_TELOK_TOWN_PALM_LABS, 9, 8
	return


# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
TelokTown_PalmLabs_Flashback_Reserve_EventScript_Narration_Movement_0:
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
# 20 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	walk_slow_diag_southeast
	step_end

TelokTown_PalmLabs_Flashback_Reserve_EventScript_Narration_Text_0:
# 21 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	.string "The League have had to crack down on\n"
	.string "Trainer licensing and imports. The\l"
	.string "entire ecosystem is on the cusp of\l"
	.string "collapse.$"

TelokTown_PalmLabs_Flashback_Reserve_EventScript_Narration_Text_1:
# 23 "data/maps/TelokTown_PalmLabs_Flashback_Reserve/scripts.pory"
	.string "That's why I'm so glad you're here. There\n"
	.string "is simply too much data to collect and\l"
	.string "analyse...$"
