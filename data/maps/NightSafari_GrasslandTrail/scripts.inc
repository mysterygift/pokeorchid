NightSafari_GrasslandTrail_MapScripts::
# 2 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_GrasslandTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NightSafari_GrasslandTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	call NightSafari_EventScript_DayNightObjects
	return


NightSafari_GrasslandTrail_EventScript_Person1::
# 8 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	msgbox NightSafari_GrasslandTrail_EventScript_Person1_Text_0, MSGBOX_NPC
	return


NightSafari_GrasslandTrail_EventScript_Person2::
# 12 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	msgbox NightSafari_GrasslandTrail_EventScript_Person2_Text_0, MSGBOX_NPC
	return


NightSafari_GrasslandTrail_EventScript_Person3::
# 16 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	msgbox NightSafari_GrasslandTrail_EventScript_Person3_Text_0, MSGBOX_NPC
	return


NightSafari_GrasslandTrail_EventScript_Sign::
# 20 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	msgbox NightSafari_GrasslandTrail_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


NightSafari_GrasslandTrail_EventScript_Person1_Text_0:
# 8 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	.string "Skorupi hide in this grass at night.\n"
	.string "Watch where you put your feet!$"

NightSafari_GrasslandTrail_EventScript_Person2_Text_0:
# 12 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	.string "My Boltund was born out here. It still\n"
	.string "runs laps whenever the moon comes up.$"

NightSafari_GrasslandTrail_EventScript_Person3_Text_0:
# 16 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	.string "Elgyem come down to the plains at night.\n"
	.string "Some folk say they come from the stars.$"

NightSafari_GrasslandTrail_EventScript_Sign_Text_0:
# 20 "data/maps/NightSafari_GrasslandTrail/scripts.pory"
	.string "Grassland Trail\n"
	.string "The Ridge Trail starts at the north\l"
	.string "gate.$"
