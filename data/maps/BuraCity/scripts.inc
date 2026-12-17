BuraCity_MapScripts::
# 2 "data/maps/BuraCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BuraCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

BuraCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/BuraCity/scripts.pory"
	setflag FLAG_VISITED_BURA_CITY
	return


BuraCity_EventScript_TownSign::
# 8 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


BuraCity_EventScript_GymSign::
# 12 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


BuraCity_EventScript_Npc1::
# 16 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


BuraCity_EventScript_Npc2::
# 20 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


BuraCity_EventScript_Npc3::
# 24 "data/maps/BuraCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq BuraCity_EventScript_Npc3_1
# 24 "data/maps/BuraCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq BuraCity_EventScript_Npc3_1
# 26 "data/maps/BuraCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge BuraCity_EventScript_Npc3_2
# 29 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc3_Text_2, MSGBOX_NPC
	return

BuraCity_EventScript_Npc3_1:
# 25 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return

BuraCity_EventScript_Npc3_2:
# 27 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc3_Text_1, MSGBOX_NPC
	return


BuraCity_EventScript_Npc4::
# 34 "data/maps/BuraCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq BuraCity_EventScript_Npc4_1
# 36 "data/maps/BuraCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq BuraCity_EventScript_Npc4_2
# 38 "data/maps/BuraCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge BuraCity_EventScript_Npc4_3
# 41 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc4_Text_3, MSGBOX_NPC
	return

BuraCity_EventScript_Npc4_1:
# 35 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

BuraCity_EventScript_Npc4_2:
# 37 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc4_Text_1, MSGBOX_NPC
	return

BuraCity_EventScript_Npc4_3:
# 39 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc4_Text_2, MSGBOX_NPC
	return


BuraCity_EventScript_Npc5::
# 46 "data/maps/BuraCity/scripts.pory"
	msgbox BuraCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


BuraCity_EventScript_TownSign_Text_0:
# 8 "data/maps/BuraCity/scripts.pory"
	.string "Bura City\n"
	.string "“Stop a while.”$"

BuraCity_EventScript_GymSign_Text_0:
# 12 "data/maps/BuraCity/scripts.pory"
	.string "Bura City Pokémon Gym\n"
	.string "Leader: Maria. Cat-type Pokémon.$"

BuraCity_EventScript_Npc1_Text_0:
# 16 "data/maps/BuraCity/scripts.pory"
	.string "Bura? I'm only here to change trains.\n"
	.string "Though the hawker centre's worth\l"
	.string "getting off for.$"

BuraCity_EventScript_Npc2_Text_0:
# 20 "data/maps/BuraCity/scripts.pory"
	.string "Maria's gone to Juran for the weekend\n"
	.string "again. Her cats are minding the Gym till\l"
	.string "Monday.$"

BuraCity_EventScript_Npc3_Text_0:
# 25 "data/maps/BuraCity/scripts.pory"
	.string "Maria dressed her Skitty up as a Wingull\n"
	.string "yesterday. It did not look happy.$"

BuraCity_EventScript_Npc3_Text_1:
# 27 "data/maps/BuraCity/scripts.pory"
	.string "I tried to wash like a cat. I got as far\n"
	.string "as my elbows.$"

BuraCity_EventScript_Npc3_Text_2:
# 29 "data/maps/BuraCity/scripts.pory"
	.string "Maria says her cats wash without any\n"
	.string "water, so why can't we?$"

BuraCity_EventScript_Npc4_Text_0:
# 35 "data/maps/BuraCity/scripts.pory"
	.string "We've got real plates again, and the\n"
	.string "extra soup is free!$"

BuraCity_EventScript_Npc4_Text_1:
# 37 "data/maps/BuraCity/scripts.pory"
	.string "One coin from every bowl goes to the\n"
	.string "new plant. Nobody's complained, lah!$"

BuraCity_EventScript_Npc4_Text_2:
# 39 "data/maps/BuraCity/scripts.pory"
	.string "You'll get a paper plate. There's no\n"
	.string "water for the washing-up, lah.$"

BuraCity_EventScript_Npc4_Text_3:
# 41 "data/maps/BuraCity/scripts.pory"
	.string "Chicken rice! Laksa! Char kway teow!\n"
	.string "The best food between Changu and\l"
	.string "Juran!$"

BuraCity_EventScript_Npc5_Text_0:
# 46 "data/maps/BuraCity/scripts.pory"
	.string "Skitty: Nyaa!\p"
	.string "(It's wearing a tiny sailor hat.)$"
