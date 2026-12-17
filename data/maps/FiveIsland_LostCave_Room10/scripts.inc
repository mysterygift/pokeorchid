FiveIsland_LostCave_Room10_MapScripts::
# 3 "data/maps/FiveIsland_LostCave_Room10/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_LostCave_Room10_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FiveIsland_LostCave_Room10_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/FiveIsland_LostCave_Room10/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, FiveIsland_LostCave_Room10_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 4 "data/maps/FiveIsland_LostCave_Room10/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_ge FiveIsland_LostCave_Room10_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

FiveIsland_LostCave_Room10_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/FiveIsland_LostCave_Room10/scripts.pory"
	setflag FLAG_TEMP_11
	return

