ChanguCity_MapScripts::
# 2 "data/maps/ChanguCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/ChanguCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChanguCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

ChanguCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/ChanguCity/scripts.pory"
	call ChanguCity_EventScript_GatePlace
# 4 "data/maps/ChanguCity/scripts.pory"
	setflag FLAG_VISITED_SLATEPORT_CITY
# 5 "data/maps/ChanguCity/scripts.pory"
	call PakStory_EventScript_PlaceOwner
# 6 "data/maps/ChanguCity/scripts.pory"
	call PalmTrain_EventScript_ReadyCall
	return

ChanguCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 9 "data/maps/ChanguCity/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, PalmTrain_EventScript_Call
	.2byte 0


ChanguCity_EventScript_TownSign::
# 14 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


ChanguCity_EventScript_GymSign::
# 18 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


ChanguCity_EventScript_Sign3::
# 22 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


ChanguCity_EventScript_Npc1::
# 26 "data/maps/ChanguCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq ChanguCity_EventScript_Npc1_1
# 28 "data/maps/ChanguCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq ChanguCity_EventScript_Npc1_2
# 30 "data/maps/ChanguCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge ChanguCity_EventScript_Npc1_3
# 33 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc1_Text_3, MSGBOX_NPC
	return

ChanguCity_EventScript_Npc1_1:
# 27 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

ChanguCity_EventScript_Npc1_2:
# 29 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

ChanguCity_EventScript_Npc1_3:
# 31 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc1_Text_2, MSGBOX_NPC
	return


ChanguCity_EventScript_Npc2::
# 38 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


ChanguCity_EventScript_Npc3::
# 42 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


ChanguCity_EventScript_Npc4::
# 46 "data/maps/ChanguCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq ChanguCity_EventScript_Npc4_1
# 46 "data/maps/ChanguCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq ChanguCity_EventScript_Npc4_1
# 48 "data/maps/ChanguCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge ChanguCity_EventScript_Npc4_2
# 51 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc4_Text_2, MSGBOX_NPC
	return

ChanguCity_EventScript_Npc4_1:
# 47 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

ChanguCity_EventScript_Npc4_2:
# 49 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc4_Text_1, MSGBOX_NPC
	return


ChanguCity_EventScript_Npc5::
# 56 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


ChanguCity_EventScript_CafeSign::
# 60 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_CafeSign_Text_0, MSGBOX_SIGN
	return


ChanguCity_EventScript_CafeTerracePatron::
# 64 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_CafeTerracePatron_Text_0, MSGBOX_NPC
	return


ChanguCity_EventScript_GatePlace::
# 69 "data/maps/ChanguCity/scripts.pory"
	getplayerxy VAR_TEMP_7, VAR_TEMP_8
# 70 "data/maps/ChanguCity/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, ChanguCity_EventScript_GatePlace_2
# 70 "data/maps/ChanguCity/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_EventScript_GatePlace_2
# 70 "data/maps/ChanguCity/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChanguCity_EventScript_GatePlace_2
# 72 "data/maps/ChanguCity/scripts.pory"
	compare VAR_TEMP_7, 15
	goto_if_eq ChanguCity_EventScript_GatePlace_4
ChanguCity_EventScript_GatePlace_1:
	return

ChanguCity_EventScript_GatePlace_2:
# 71 "data/maps/ChanguCity/scripts.pory"
	setflag FLAG_TEMP_9
	goto ChanguCity_EventScript_GatePlace_1

ChanguCity_EventScript_GatePlace_3:
# 73 "data/maps/ChanguCity/scripts.pory"
	setflag FLAG_TEMP_9
	goto ChanguCity_EventScript_GatePlace_1

ChanguCity_EventScript_GatePlace_4:
# 72 "data/maps/ChanguCity/scripts.pory"
	compare VAR_TEMP_8, 14
	goto_if_le ChanguCity_EventScript_GatePlace_3
	goto ChanguCity_EventScript_GatePlace_1


ChanguCity_EventScript_GatePerson::
# 79 "data/maps/ChanguCity/scripts.pory"
	msgbox ChanguCity_EventScript_GatePerson_Text_0, MSGBOX_NPC
	return


ChanguCity_EventScript_TownSign_Text_0:
# 14 "data/maps/ChanguCity/scripts.pory"
	.string "Changu City\n"
	.string "“Gateway to the Tosa region.”$"

ChanguCity_EventScript_GymSign_Text_0:
# 18 "data/maps/ChanguCity/scripts.pory"
	.string "Changu City Pokémon Gym\n"
	.string "Leader: Larry. Normal-type Pokémon.$"

ChanguCity_EventScript_Sign3_Text_0:
# 22 "data/maps/ChanguCity/scripts.pory"
	.string "CHANGU CITY HALL\n"
	.string "Open every day. Permit desk on the\l"
	.string "ground floor.$"

ChanguCity_EventScript_Npc1_Text_0:
# 27 "data/maps/ChanguCity/scripts.pory"
	.string "Our office has its water cooler back.\n"
	.string "Morale is up nine per cent.$"

ChanguCity_EventScript_Npc1_Text_1:
# 29 "data/maps/ChanguCity/scripts.pory"
	.string "My firm's sponsoring a swamp! It looks\n"
	.string "wonderful in the annual report.$"

ChanguCity_EventScript_Npc1_Text_2:
# 31 "data/maps/ChanguCity/scripts.pory"
	.string "We must synergise, innovate, and flush\n"
	.string "only when necessary!$"

ChanguCity_EventScript_Npc1_Text_3:
# 33 "data/maps/ChanguCity/scripts.pory"
	.string "Synergise! Innovate! Profit!\p"
	.string "Sorry, force of habit. I fly in every\n"
	.string "Monday for meetings.$"

ChanguCity_EventScript_Npc2_Text_0:
# 38 "data/maps/ChanguCity/scripts.pory"
	.string "The airport's just up Route 306. They\n"
	.string "call Changu the gateway to Tosa. So far\l"
	.string "it's mostly office blocks.$"

ChanguCity_EventScript_Npc3_Text_0:
# 42 "data/maps/ChanguCity/scripts.pory"
	.string "Our Gym Leader Larry was sent over from\n"
	.string "Paldea by their Champion. He seems…\l"
	.string "tired. Very, very tired.$"

ChanguCity_EventScript_Npc4_Text_0:
# 47 "data/maps/ChanguCity/scripts.pory"
	.string "I saw Larry at the hawker stall eating\n"
	.string "the same set lunch as yesterday. And\l"
	.string "the day before.$"

ChanguCity_EventScript_Npc4_Text_1:
# 49 "data/maps/ChanguCity/scripts.pory"
	.string "Larry's saving ten minutes a day by\n"
	.string "washing less. He spends them asleep.$"

ChanguCity_EventScript_Npc4_Text_2:
# 51 "data/maps/ChanguCity/scripts.pory"
	.string "Larry's set lunch comes without the\n"
	.string "soup now. He ate it just the same.$"

ChanguCity_EventScript_Npc5_Text_0:
# 56 "data/maps/ChanguCity/scripts.pory"
	.string "Customs has tightened up. Too many\n"
	.string "Pokémon have been coming in without\l"
	.string "import permits lately.$"

ChanguCity_EventScript_CafeSign_Text_0:
# 60 "data/maps/ChanguCity/scripts.pory"
	.string "BATTLE CAFÉ\n"
	.string "Kopi, kaya toast and a seat between\l"
	.string "flights.$"

ChanguCity_EventScript_CafeTerracePatron_Text_0:
# 64 "data/maps/ChanguCity/scripts.pory"
	.string "Best seat in Changu. You can watch the\n"
	.string "planes come in over the rooftops.$"

ChanguCity_EventScript_GatePerson_Text_0:
# 79 "data/maps/ChanguCity/scripts.pory"
	.string "I look after Larry's diary, and it's full.\n"
	.string "He only sees Trainers who've beaten\l"
	.string "Marina in Corral City.\p"
	.string "He'd rather not see anybody, if I'm\n"
	.string "honest.$"
