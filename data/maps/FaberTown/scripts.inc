FaberTown_MapScripts::
# 2 "data/maps/FaberTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FaberTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FaberTown_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FaberTown/scripts.pory"
	setflag FLAG_VISITED_FABER_TOWN
	return


FaberTown_EventScript_TownSign::
# 8 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


FaberTown_EventScript_GymSign::
# 12 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


FaberTown_EventScript_Npc1::
# 16 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_Npc2::
# 20 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_Npc3::
# 24 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_Npc4::
# 28 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_Npc5::
# 32 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_TownSign_Text_0:
# 8 "data/maps/FaberTown/scripts.pory"
	.string "Faber Town\n"
	.string "“A town carved from the cliffs.”$"

FaberTown_EventScript_GymSign_Text_0:
# 12 "data/maps/FaberTown/scripts.pory"
	.string "Faber Town Pokémon Gym\n"
	.string "Leader: Meru. Fighting-type Pokémon.$"

FaberTown_EventScript_Npc1_Text_0:
# 16 "data/maps/FaberTown/scripts.pory"
	.string "Meru heads up into the mountains alone\n"
	.string "to spar with wild Rock types.\l"
	.string "Bare-handed! That's our town leader.$"

FaberTown_EventScript_Npc2_Text_0:
# 20 "data/maps/FaberTown/scripts.pory"
	.string "I took the climb up Mt. Batok instead of\n"
	.string "the cable car. My knees will never\l"
	.string "forgive me.$"

FaberTown_EventScript_Npc3_Text_0:
# 24 "data/maps/FaberTown/scripts.pory"
	.string "Faber's houses are built right into the\n"
	.string "cliff. Mind the edge after dark.$"

FaberTown_EventScript_Npc4_Text_0:
# 28 "data/maps/FaberTown/scripts.pory"
	.string "The cable car's been out of service for\n"
	.string "months. Good thing the railway came\l"
	.string "through.$"

FaberTown_EventScript_Npc5_Text_0:
# 32 "data/maps/FaberTown/scripts.pory"
	.string "From up here you can see all the way to\n"
	.string "Kantu Falls. Folk bathe in the mineral\l"
	.string "water there once or twice a year.$"
