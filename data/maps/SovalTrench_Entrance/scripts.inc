SovalTrench_Entrance_MapScripts::
# 2 "data/maps/SovalTrench_Entrance/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SovalTrench_Entrance_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

SovalTrench_Entrance_MapScripts_MAP_SCRIPT_ON_RESUME:
# 3 "data/maps/SovalTrench_Entrance/scripts.pory"
	setdivewarp MAP_UNDERWATER_SOVAL_TRENCH, 9, 6
	return

