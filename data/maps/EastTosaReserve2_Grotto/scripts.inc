EastTosaReserve2_Grotto_MapScripts::
# 3 "data/maps/EastTosaReserve2_Grotto/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, HiddenGrotto_EventScript_OnTransition
# 4 "data/maps/EastTosaReserve2_Grotto/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EastTosaReserve2_Grotto_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

EastTosaReserve2_Grotto_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 5 "data/maps/EastTosaReserve2_Grotto/scripts.pory"
	map_script_2 VAR_TEMP_4, 0, HiddenGrotto_EventScript_FaceNorth
	.2byte 0

