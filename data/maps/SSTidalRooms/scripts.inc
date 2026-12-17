SSTidalRooms_MapScripts::
# 3 "data/maps/SSTidalRooms/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SSTidalRooms_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SSTidalRooms_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/SSTidalRooms/scripts.pory"
	call ChoiStory_EventScript_PlaceCabins
	return

