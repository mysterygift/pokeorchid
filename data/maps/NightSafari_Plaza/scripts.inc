NightSafari_Plaza_MapScripts::
# 2 "data/maps/NightSafari_Plaza/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_Plaza_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NightSafari_Plaza_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_Plaza/scripts.pory"
	call NightSafari_EventScript_DayNightObjects
	return


NightSafari_EventScript_DayNightObjects::
# 8 "data/maps/NightSafari_Plaza/scripts.pory"
	clearflag FLAG_TEMP_1
# 9 "data/maps/NightSafari_Plaza/scripts.pory"
	clearflag FLAG_TEMP_2
# 10 "data/maps/NightSafari_Plaza/scripts.pory"
	gettimeofday
# 11 "data/maps/NightSafari_Plaza/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq NightSafari_EventScript_DayNightObjects_1
# 14 "data/maps/NightSafari_Plaza/scripts.pory"
	setflag FLAG_TEMP_2
	return

NightSafari_EventScript_DayNightObjects_1:
# 12 "data/maps/NightSafari_Plaza/scripts.pory"
	setflag FLAG_TEMP_1
	return


NightSafari_EventScript_PlantBerries::
# 19 "data/maps/NightSafari_Plaza/scripts.pory"
	setberrytree BERRY_TREE_NIGHT_SAFARI_1, BERRY_ID_LEPPA, BERRY_STAGE_BERRIES
# 20 "data/maps/NightSafari_Plaza/scripts.pory"
	setberrytree BERRY_TREE_NIGHT_SAFARI_2, BERRY_ID_LUM, BERRY_STAGE_BERRIES
# 21 "data/maps/NightSafari_Plaza/scripts.pory"
	setberrytree BERRY_TREE_NIGHT_SAFARI_3, BERRY_ID_KASIB, BERRY_STAGE_BERRIES
# 22 "data/maps/NightSafari_Plaza/scripts.pory"
	setberrytree BERRY_TREE_NIGHT_SAFARI_4, BERRY_ID_PAYAPA, BERRY_STAGE_BERRIES
# 23 "data/maps/NightSafari_Plaza/scripts.pory"
	setberrytree BERRY_TREE_NIGHT_SAFARI_5, BERRY_ID_COLBUR, BERRY_STAGE_BERRIES
# 24 "data/maps/NightSafari_Plaza/scripts.pory"
	setberrytree BERRY_TREE_NIGHT_SAFARI_6, BERRY_ID_DURIN, BERRY_STAGE_BERRIES
# 25 "data/maps/NightSafari_Plaza/scripts.pory"
	setflag FLAG_NIGHT_SAFARI_BERRIES_PLANTED
	return


NightSafari_Plaza_EventScript_Gardener::
# 29 "data/maps/NightSafari_Plaza/scripts.pory"
	lock
# 30 "data/maps/NightSafari_Plaza/scripts.pory"
	faceplayer
# 31 "data/maps/NightSafari_Plaza/scripts.pory"
	goto_if_set FLAG_DAILY_NIGHT_SAFARI_BERRY, NightSafari_Plaza_EventScript_Gardener_2
# 36 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_Gardener_Text_1
# 37 "data/maps/NightSafari_Plaza/scripts.pory"
	random 4
# 38 "data/maps/NightSafari_Plaza/scripts.pory"
	switch VAR_RESULT
# 39 "data/maps/NightSafari_Plaza/scripts.pory"
	case 0, NightSafari_Plaza_EventScript_Gardener_6
# 40 "data/maps/NightSafari_Plaza/scripts.pory"
	case 1, NightSafari_Plaza_EventScript_Gardener_7
# 41 "data/maps/NightSafari_Plaza/scripts.pory"
	case 2, NightSafari_Plaza_EventScript_Gardener_8
# 42 "data/maps/NightSafari_Plaza/scripts.pory"
	giveitem ITEM_DURIN_BERRY
NightSafari_Plaza_EventScript_Gardener_4:
# 44 "data/maps/NightSafari_Plaza/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq NightSafari_Plaza_EventScript_Gardener_11
# 49 "data/maps/NightSafari_Plaza/scripts.pory"
	setflag FLAG_DAILY_NIGHT_SAFARI_BERRY
# 50 "data/maps/NightSafari_Plaza/scripts.pory"
	release
	return

NightSafari_Plaza_EventScript_Gardener_2:
# 32 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_Gardener_Text_0
# 33 "data/maps/NightSafari_Plaza/scripts.pory"
	release
	end

NightSafari_Plaza_EventScript_Gardener_6:
# 39 "data/maps/NightSafari_Plaza/scripts.pory"
	giveitem ITEM_KASIB_BERRY
	goto NightSafari_Plaza_EventScript_Gardener_4

NightSafari_Plaza_EventScript_Gardener_7:
# 40 "data/maps/NightSafari_Plaza/scripts.pory"
	giveitem ITEM_COLBUR_BERRY
	goto NightSafari_Plaza_EventScript_Gardener_4

NightSafari_Plaza_EventScript_Gardener_8:
# 41 "data/maps/NightSafari_Plaza/scripts.pory"
	giveitem ITEM_CHESTO_BERRY
	goto NightSafari_Plaza_EventScript_Gardener_4

NightSafari_Plaza_EventScript_Gardener_11:
# 45 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_Gardener_Text_2
# 46 "data/maps/NightSafari_Plaza/scripts.pory"
	release
	end


NightSafari_Plaza_EventScript_NightRanger::
# 54 "data/maps/NightSafari_Plaza/scripts.pory"
	lock
# 55 "data/maps/NightSafari_Plaza/scripts.pory"
	faceplayer
# 56 "data/maps/NightSafari_Plaza/scripts.pory"
	goto_if_set FLAG_SYS_SAFARI_MODE, NightSafari_Plaza_EventScript_NightRanger_2
# 59 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_NightRanger_Text_1
NightSafari_Plaza_EventScript_NightRanger_1:
# 61 "data/maps/NightSafari_Plaza/scripts.pory"
	release
	return

NightSafari_Plaza_EventScript_NightRanger_2:
# 57 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_NightRanger_Text_0
	goto NightSafari_Plaza_EventScript_NightRanger_1


NightSafari_Plaza_EventScript_Person1::
# 65 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_Person1_Text_0, MSGBOX_NPC
	return


NightSafari_Plaza_EventScript_Person2::
# 69 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_Person2_Text_0, MSGBOX_NPC
	return


NightSafari_Plaza_EventScript_Person3::
# 73 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_Person3_Text_0, MSGBOX_NPC
	return


NightSafari_Plaza_EventScript_Person4::
# 77 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_Person4_Text_0, MSGBOX_NPC
	return


NightSafari_Plaza_EventScript_PlazaBoard::
# 81 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_PlazaBoard_Text_0, MSGBOX_SIGN
	return


NightSafari_Plaza_EventScript_PlazaWest::
# 85 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_PlazaWest_Text_0, MSGBOX_SIGN
	return


NightSafari_Plaza_EventScript_PlazaNorth::
# 89 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_PlazaNorth_Text_0, MSGBOX_SIGN
	return


NightSafari_Plaza_EventScript_PlazaEast::
# 93 "data/maps/NightSafari_Plaza/scripts.pory"
	msgbox NightSafari_Plaza_EventScript_PlazaEast_Text_0, MSGBOX_SIGN
	return


NightSafari_Plaza_EventScript_Gardener_Text_0:
# 32 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Come back tomorrow, dear. Berry trees\n"
	.string "need their rest, same as us.$"

NightSafari_Plaza_EventScript_Gardener_Text_1:
# 36 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "I grow berries for the night keepers.\n"
	.string "Here, take one for your journey.$"

NightSafari_Plaza_EventScript_Gardener_Text_2:
# 45 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Oh, your bag is full. Make some room and\n"
	.string "come back.$"

NightSafari_Plaza_EventScript_NightRanger_Text_0:
# 57 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Safari Pokémon can run at any moment.\n"
	.string "Get close quietly, then throw.$"

NightSafari_Plaza_EventScript_NightRanger_Text_1:
# 59 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "You'll need a ticket from the lodge\n"
	.string "counter to catch anything tonight.$"

NightSafari_Plaza_EventScript_Person1_Text_0:
# 65 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Welcome to the Night Safari! By day it's\n"
	.string "a quiet park. The real show starts at 8\l"
	.string "PM.$"

NightSafari_Plaza_EventScript_Person2_Text_0:
# 69 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Our class came to sketch the trails.\n"
	.string "Everything's asleep, so I drew a lot of\l"
	.string "bushes.$"

NightSafari_Plaza_EventScript_Person3_Text_0:
# 73 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "I took the train from Juran just for\n"
	.string "this. I'll stay up all night if I have to!$"

NightSafari_Plaza_EventScript_Person4_Text_0:
# 77 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "No flash allowed on the trails. My best\n"
	.string "photo so far is a very dark bush.$"

NightSafari_Plaza_EventScript_PlazaBoard_Text_0:
# 81 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Night Safari Trail Map\n"
	.string "West: Riverbank. North: Rainforest.\l"
	.string "East: Grassland and the Ridge.$"

NightSafari_Plaza_EventScript_PlazaWest_Text_0:
# 85 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Riverbank Trail\n"
	.string "Bring a rod. The river is busiest after\l"
	.string "dark.$"

NightSafari_Plaza_EventScript_PlazaNorth_Text_0:
# 89 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Rainforest Trail\n"
	.string "Mind the roots. Ghost and Poison\l"
	.string "Pokémon roam here.$"

NightSafari_Plaza_EventScript_PlazaEast_Text_0:
# 93 "data/maps/NightSafari_Plaza/scripts.pory"
	.string "Grassland Trail\n"
	.string "Open plains. The Ridge Trail climbs from\l"
	.string "the far side.$"
