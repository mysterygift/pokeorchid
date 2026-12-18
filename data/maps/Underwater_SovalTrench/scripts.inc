Underwater_SovalTrench_MapScripts::
# 2 "data/maps/Underwater_SovalTrench/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, Underwater_SovalTrench_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

Underwater_SovalTrench_MapScripts_MAP_SCRIPT_ON_RESUME:
# 3 "data/maps/Underwater_SovalTrench/scripts.pory"
	setdivewarp MAP_SOVAL_TRENCH_ENTRANCE, 10, 17
	return

