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
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq FaberTown_EventScript_Npc2_1
# 20 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq FaberTown_EventScript_Npc2_1
# 22 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge FaberTown_EventScript_Npc2_2
# 25 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

FaberTown_EventScript_Npc2_1:
# 21 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

FaberTown_EventScript_Npc2_2:
# 23 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc2_Text_1, MSGBOX_NPC
	return


FaberTown_EventScript_Npc3::
# 30 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_Npc4::
# 34 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq FaberTown_EventScript_Npc4_1
# 36 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq FaberTown_EventScript_Npc4_2
# 38 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge FaberTown_EventScript_Npc4_3
# 41 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_3, MSGBOX_NPC
	return

FaberTown_EventScript_Npc4_1:
# 35 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

FaberTown_EventScript_Npc4_2:
# 37 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_1, MSGBOX_NPC
	return

FaberTown_EventScript_Npc4_3:
# 39 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_2, MSGBOX_NPC
	return


FaberTown_EventScript_Npc5::
# 46 "data/maps/FaberTown/scripts.pory"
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
# 21 "data/maps/FaberTown/scripts.pory"
	.string "I took the climb up Mt. Batok instead of\n"
	.string "the cable car. My knees will never\l"
	.string "forgive me.$"

FaberTown_EventScript_Npc2_Text_1:
# 23 "data/maps/FaberTown/scripts.pory"
	.string "I can carry four buckets up a cliff now.\n"
	.string "I used to have hobbies.$"

FaberTown_EventScript_Npc2_Text_2:
# 25 "data/maps/FaberTown/scripts.pory"
	.string "I carry water up from the falls now. My\n"
	.string "knees aren't speaking to me.$"

FaberTown_EventScript_Npc3_Text_0:
# 30 "data/maps/FaberTown/scripts.pory"
	.string "Faber's houses are built right into the\n"
	.string "cliff. Mind the edge after dark.$"

FaberTown_EventScript_Npc4_Text_0:
# 35 "data/maps/FaberTown/scripts.pory"
	.string "We're still the last on the pipe, but now\n"
	.string "it runs all day. I could hug it.$"

FaberTown_EventScript_Npc4_Text_1:
# 37 "data/maps/FaberTown/scripts.pory"
	.string "They're rebuilding by the sea, so the\n"
	.string "falls stay as they are. I cheered.$"

FaberTown_EventScript_Npc4_Text_2:
# 39 "data/maps/FaberTown/scripts.pory"
	.string "We're the last on the pipe. By the time\n"
	.string "it gets here, it's a drip.$"

FaberTown_EventScript_Npc4_Text_3:
# 41 "data/maps/FaberTown/scripts.pory"
	.string "The cable car's been out of service for\n"
	.string "months. Good thing the railway came\l"
	.string "through.$"

FaberTown_EventScript_Npc5_Text_0:
# 46 "data/maps/FaberTown/scripts.pory"
	.string "From up here you can see all the way to\n"
	.string "Kantu Falls. Folk bathe in the mineral\l"
	.string "water there once or twice a year.$"
