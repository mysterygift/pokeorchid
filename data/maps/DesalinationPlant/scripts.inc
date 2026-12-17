DesalinationPlant_MapScripts::
# 3 "data/maps/DesalinationPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/DesalinationPlant/scripts.pory"
	setmaplayoutindex LAYOUT_DESALINATION_PLANT_RUIN
	return


DesalinationPlant_EventScript_Sign::
# 11 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_EventScript_Sign_1
# 14 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_1, MSGBOX_SIGN
	return

DesalinationPlant_EventScript_Sign_1:
# 12 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_EventScript_Sign_Text_0:
# 12 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”\p"
	.string "The paint has blistered, but the sign's\n"
	.string "still standing.$"

DesalinationPlant_EventScript_Sign_Text_1:
# 14 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”$"
