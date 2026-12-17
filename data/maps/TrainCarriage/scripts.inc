TrainCarriage_MapScripts::
# 3 "data/maps/TrainCarriage/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TrainCarriage_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/TrainCarriage/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TrainCarriage_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
# 12 "data/maps/TrainCarriage/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TrainCarriage_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TrainCarriage_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/TrainCarriage/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

TrainCarriage_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 7 "data/maps/TrainCarriage/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, TrainCarriage_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0
	.2byte 0

TrainCarriage_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE_0:
# 8 "data/maps/TrainCarriage/scripts.pory"
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	end

TrainCarriage_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 13 "data/maps/TrainCarriage/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, PalmTrain_EventScript_Ride
	.2byte 0

