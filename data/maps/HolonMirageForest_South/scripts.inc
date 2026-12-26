HolonMirageForest_South_MapScripts::
# 3 "data/maps/HolonMirageForest_South/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, HolonMirageForest_South_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/HolonMirageForest_South/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, HolonMirageForest_South_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

HolonMirageForest_South_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/HolonMirageForest_South/scripts.pory"
	callnative HolonForest_SetWeather
	return

HolonMirageForest_South_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/HolonMirageForest_South/scripts.pory"
	callnative HolonForest_LayWeather
	return

