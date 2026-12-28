MtBatok_Crevice_MapScripts::
# 3 "data/maps/MtBatok_Crevice/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_Crevice_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_Crevice_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtBatok_Crevice/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
	return

