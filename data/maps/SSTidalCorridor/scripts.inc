SSTidalCorridor_MapScripts::
# 3 "data/maps/SSTidalCorridor/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SSTidalCorridor_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SSTidalCorridor_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/SSTidalCorridor/scripts.pory"
	call ChoiStory_EventScript_PlacePassage
	return

