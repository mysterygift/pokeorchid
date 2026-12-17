SixIsland_Gym_Hall_MapScripts::
# 3 "data/maps/SixIsland_Gym_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_Gym_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/SixIsland_Gym_Hall/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SixIsland_Gym_Hall_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

SixIsland_Gym_Hall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/SixIsland_Gym_Hall/scripts.pory"
	callnative SeviiSilkCurtains_GetHint
# 5 "data/maps/SixIsland_Gym_Hall/scripts.pory"
	call SixIsland_Gym_EventScript_YanmaSquare
# 6 "data/maps/SixIsland_Gym_Hall/scripts.pory"
	setobjectxyperm LOCALID_SILK_YANMA_HALL, VAR_TEMP_4, 4
	return

SixIsland_Gym_Hall_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 9 "data/maps/SixIsland_Gym_Hall/scripts.pory"
	map_script_2 VAR_TEMP_8, 0, SixIsland_Gym_EventScript_TurnNorth
	.2byte 0

