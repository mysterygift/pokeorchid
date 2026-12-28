FaberTown_MapScripts::
# 2 "data/maps/FaberTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FaberTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FaberTown_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FaberTown/scripts.pory"
	call FaberTown_EventScript_GatePlace
# 4 "data/maps/FaberTown/scripts.pory"
	setflag FLAG_VISITED_FABER_TOWN
# 5 "data/maps/FaberTown/scripts.pory"
	setflag FLAG_FABER_RELAID_SEEN
	return


FaberTown_EventScript_TownSign::
# 10 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


FaberTown_EventScript_GymSign::
# 14 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


FaberTown_EventScript_Npc1::
# 18 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_Npc2::
# 22 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq FaberTown_EventScript_Npc2_1
# 22 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq FaberTown_EventScript_Npc2_1
# 24 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge FaberTown_EventScript_Npc2_2
# 27 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

FaberTown_EventScript_Npc2_1:
# 23 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

FaberTown_EventScript_Npc2_2:
# 25 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc2_Text_1, MSGBOX_NPC
	return


FaberTown_EventScript_Npc3::
# 32 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_Npc4::
# 36 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq FaberTown_EventScript_Npc4_1
# 38 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq FaberTown_EventScript_Npc4_2
# 40 "data/maps/FaberTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge FaberTown_EventScript_Npc4_3
# 43 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_3, MSGBOX_NPC
	return

FaberTown_EventScript_Npc4_1:
# 37 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

FaberTown_EventScript_Npc4_2:
# 39 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_1, MSGBOX_NPC
	return

FaberTown_EventScript_Npc4_3:
# 41 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc4_Text_2, MSGBOX_NPC
	return


FaberTown_EventScript_Npc5::
# 48 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_Stall::
# 52 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_Stall_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_BridgeGirl::
# 56 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_BridgeGirl_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_WaySign::
# 60 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_WaySign_Text_0, MSGBOX_SIGN
	return


FaberTown_EventScript_LanternSign::
# 64 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_LanternSign_Text_0, MSGBOX_SIGN
	return


FaberTown_EventScript_GatePlace::
# 69 "data/maps/FaberTown/scripts.pory"
	getplayerxy VAR_TEMP_7, VAR_TEMP_8
# 70 "data/maps/FaberTown/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, FaberTown_EventScript_GatePlace_2
# 70 "data/maps/FaberTown/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, FaberTown_EventScript_GatePlace_2
# 70 "data/maps/FaberTown/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, FaberTown_EventScript_GatePlace_2
# 70 "data/maps/FaberTown/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, FaberTown_EventScript_GatePlace_2
# 70 "data/maps/FaberTown/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, FaberTown_EventScript_GatePlace_2
# 70 "data/maps/FaberTown/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, FaberTown_EventScript_GatePlace_2
# 70 "data/maps/FaberTown/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, FaberTown_EventScript_GatePlace_2
# 72 "data/maps/FaberTown/scripts.pory"
	compare VAR_TEMP_7, 56
	goto_if_eq FaberTown_EventScript_GatePlace_4
FaberTown_EventScript_GatePlace_1:
	return

FaberTown_EventScript_GatePlace_2:
# 71 "data/maps/FaberTown/scripts.pory"
	setflag FLAG_TEMP_9
	goto FaberTown_EventScript_GatePlace_1

FaberTown_EventScript_GatePlace_3:
# 73 "data/maps/FaberTown/scripts.pory"
	setflag FLAG_TEMP_9
	goto FaberTown_EventScript_GatePlace_1

FaberTown_EventScript_GatePlace_4:
# 72 "data/maps/FaberTown/scripts.pory"
	compare VAR_TEMP_8, 26
	goto_if_le FaberTown_EventScript_GatePlace_3
	goto FaberTown_EventScript_GatePlace_1


FaberTown_EventScript_GatePerson::
# 79 "data/maps/FaberTown/scripts.pory"
	msgbox FaberTown_EventScript_GatePerson_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_TownSign_Text_0:
# 10 "data/maps/FaberTown/scripts.pory"
	.string "Faber Town\n"
	.string "“A town carved from the cliffs.”$"

FaberTown_EventScript_GymSign_Text_0:
# 14 "data/maps/FaberTown/scripts.pory"
	.string "West: Faber Town Pokémon Gym\n"
	.string "Leader: Meru. Fighting-type Pokémon.$"

FaberTown_EventScript_Npc1_Text_0:
# 18 "data/maps/FaberTown/scripts.pory"
	.string "Meru heads up into the mountains alone\n"
	.string "to spar with wild Rock types.\l"
	.string "Bare-handed! That's our town leader.$"

FaberTown_EventScript_Npc2_Text_0:
# 23 "data/maps/FaberTown/scripts.pory"
	.string "I took the climb up Mt. Batok instead of\n"
	.string "the cable car. My knees will never\l"
	.string "forgive me.$"

FaberTown_EventScript_Npc2_Text_1:
# 25 "data/maps/FaberTown/scripts.pory"
	.string "I can carry four buckets up a cliff now.\n"
	.string "I used to have hobbies.$"

FaberTown_EventScript_Npc2_Text_2:
# 27 "data/maps/FaberTown/scripts.pory"
	.string "I carry water up from the falls now. My\n"
	.string "knees aren't speaking to me.$"

FaberTown_EventScript_Npc3_Text_0:
# 32 "data/maps/FaberTown/scripts.pory"
	.string "Faber's houses are built right into the\n"
	.string "cliff. Mind the edge after dark.$"

FaberTown_EventScript_Npc4_Text_0:
# 37 "data/maps/FaberTown/scripts.pory"
	.string "We're still the last on the pipe, but now\n"
	.string "it runs all day. I could hug it.$"

FaberTown_EventScript_Npc4_Text_1:
# 39 "data/maps/FaberTown/scripts.pory"
	.string "They're rebuilding by the sea, so the\n"
	.string "falls stay as they are. I cheered.$"

FaberTown_EventScript_Npc4_Text_2:
# 41 "data/maps/FaberTown/scripts.pory"
	.string "We're the last on the pipe. By the time\n"
	.string "it gets here, it's a drip.$"

FaberTown_EventScript_Npc4_Text_3:
# 43 "data/maps/FaberTown/scripts.pory"
	.string "The cable car's been out of service for\n"
	.string "months. Good thing the railway came\l"
	.string "through.$"

FaberTown_EventScript_Npc5_Text_0:
# 48 "data/maps/FaberTown/scripts.pory"
	.string "From up here you can see all the way to\n"
	.string "Kantu Falls. Folk bathe in the mineral\l"
	.string "water there once or twice a year.$"

FaberTown_EventScript_Stall_Text_0:
# 52 "data/maps/FaberTown/scripts.pory"
	.string "Buns, bandages and bootlaces!\n"
	.string "Everything a climber forgets.$"

FaberTown_EventScript_BridgeGirl_Text_0:
# 56 "data/maps/FaberTown/scripts.pory"
	.string "I've counted the bridges twice. There\n"
	.string "are six of them, and I've waved from\l"
	.string "every one.$"

FaberTown_EventScript_WaySign_Text_0:
# 60 "data/maps/FaberTown/scripts.pory"
	.string "West: Mt. Batok, and down to Route 302\n"
	.string "East: Mt. Batok, and down to Route 307\l"
	.string "North: Route 303$"

FaberTown_EventScript_LanternSign_Text_0:
# 64 "data/maps/FaberTown/scripts.pory"
	.string "The stonecutters' lantern. It was cut\n"
	.string "from the first rock they moved.$"

FaberTown_EventScript_GatePerson_Text_0:
# 79 "data/maps/FaberTown/scripts.pory"
	.string "Meru's got me minding the tunnel. It's a\n"
	.string "long way east, and she wants to know\l"
	.string "you're ready for it.\p"
	.string "Show me her Badge and I'll move. I don't\n"
	.string "argue with Meru.$"
