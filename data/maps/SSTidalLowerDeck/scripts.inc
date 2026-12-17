SSTidalLowerDeck_MapScripts::
# 3 "data/maps/SSTidalLowerDeck/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SSTidalLowerDeck_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SSTidalLowerDeck_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/SSTidalLowerDeck/scripts.pory"
	call ChoiStory_EventScript_PlaceHold
	return

