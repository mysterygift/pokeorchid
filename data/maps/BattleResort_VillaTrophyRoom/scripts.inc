BattleResort_VillaTrophyRoom_MapScripts::
# 3 "data/maps/BattleResort_VillaTrophyRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_VillaTrophyRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/BattleResort_VillaTrophyRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, BattleResort_VillaTrophyRoom_MapScripts_MAP_SCRIPT_ON_RESUME
# 8 "data/maps/BattleResort_VillaTrophyRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, BattleResort_VillaTrophyRoom_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

BattleResort_VillaTrophyRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/BattleResort_VillaTrophyRoom/scripts.pory"
	call SecretBase_EventScript_SetDecorationFlags
# 5 "data/maps/BattleResort_VillaTrophyRoom/scripts.pory"
	callnative Cottage_EnterRoom
# 6 "data/maps/BattleResort_VillaTrophyRoom/scripts.pory"
	setvar VAR_SECRET_BASE_INITIALIZED, 0
	return

BattleResort_VillaTrophyRoom_MapScripts_MAP_SCRIPT_ON_RESUME:
# 12 "data/maps/BattleResort_VillaTrophyRoom/scripts.pory"
	setstepcallback STEP_CB_SECRET_BASE
	return

BattleResort_VillaTrophyRoom_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 9 "data/maps/BattleResort_VillaTrophyRoom/scripts.pory"
	map_script_2 VAR_SECRET_BASE_INITIALIZED, 0, SecretBase_EventScript_InitDecorations
	.2byte 0

