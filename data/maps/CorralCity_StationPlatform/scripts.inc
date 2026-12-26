CorralCity_StationPlatform_MapScripts::
# 2 "data/maps/CorralCity_StationPlatform/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, CorralCity_StationPlatform_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 5 "data/maps/CorralCity_StationPlatform/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CorralCity_StationPlatform_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

CorralCity_StationPlatform_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/CorralCity_StationPlatform/scripts.pory"
	call PalmTrain_EventScript_PlaceAtCorral
	return

CorralCity_StationPlatform_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 6 "data/maps/CorralCity_StationPlatform/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, PalmTrain_EventScript_Goodbye
	.2byte 0

