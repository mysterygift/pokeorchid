AshfallCave_B1F_MapScripts::
# 3 "data/maps/AshfallCave_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AshfallCave_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/AshfallCave_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AshfallCave_B1F_MapScripts_MAP_SCRIPT_ON_LOAD
# 9 "data/maps/AshfallCave_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, AshfallCave_B1F_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

AshfallCave_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/AshfallCave_B1F/scripts.pory"
	callnative Ashfall_Arrive
	return

AshfallCave_B1F_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/AshfallCave_B1F/scripts.pory"
	callnative Ashfall_LayStones
	return

AshfallCave_B1F_MapScripts_MAP_SCRIPT_ON_RESUME:
# 10 "data/maps/AshfallCave_B1F/scripts.pory"
	callnative Ashfall_LayStones
	return

