JuranCity_StationPlatform_MapScripts::
# 2 "data/maps/JuranCity_StationPlatform/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCity_StationPlatform_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

JuranCity_StationPlatform_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/JuranCity_StationPlatform/scripts.pory"
	call JuranCity_EventScript_OpenPoketopiaLine
	return

