BattleResort_VillaLounge_MapScripts::
# 3 "data/maps/BattleResort_VillaLounge/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_VillaLounge_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/BattleResort_VillaLounge/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, BattleResort_VillaLounge_MapScripts_MAP_SCRIPT_ON_RESUME
# 9 "data/maps/BattleResort_VillaLounge/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, BattleResort_VillaLounge_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

BattleResort_VillaLounge_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/BattleResort_VillaLounge/scripts.pory"
	call SecretBase_EventScript_SetDecorationFlags
# 5 "data/maps/BattleResort_VillaLounge/scripts.pory"
	callnative Cottage_EnterRoom
# 6 "data/maps/BattleResort_VillaLounge/scripts.pory"
	setvar VAR_SECRET_BASE_INITIALIZED, 0
# 7 "data/maps/BattleResort_VillaLounge/scripts.pory"
	call PakLast_EventScript_PlaceLounge
	return

BattleResort_VillaLounge_MapScripts_MAP_SCRIPT_ON_RESUME:
# 13 "data/maps/BattleResort_VillaLounge/scripts.pory"
	setstepcallback STEP_CB_SECRET_BASE
	return

BattleResort_VillaLounge_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 10 "data/maps/BattleResort_VillaLounge/scripts.pory"
	map_script_2 VAR_SECRET_BASE_INITIALIZED, 0, SecretBase_EventScript_InitDecorations
	.2byte 0

