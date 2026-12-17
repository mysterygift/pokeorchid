SenokoCity_MapScripts::
# 2 "data/maps/SenokoCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SenokoCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SenokoCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/SenokoCity/scripts.pory"
	setflag FLAG_VISITED_MAUVILLE_CITY
	return


SenokoCity_EventScript_TownSign::
# 8 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_GymSign::
# 12 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_Sign3::
# 16 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


SenokoCity_EventScript_Npc1::
# 20 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


SenokoCity_EventScript_Npc2::
# 24 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


SenokoCity_EventScript_Npc3::
# 28 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


SenokoCity_EventScript_Npc4::
# 32 "data/maps/SenokoCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq SenokoCity_EventScript_Npc4_1
# 34 "data/maps/SenokoCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge SenokoCity_EventScript_Npc4_2
# 37 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_2, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_1:
# 33 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

SenokoCity_EventScript_Npc4_2:
# 35 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc4_Text_1, MSGBOX_NPC
	return


SenokoCity_EventScript_Npc5::
# 42 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


SenokoCity_EventScript_CaptainHassan::
# 47 "data/maps/SenokoCity/scripts.pory"
	lock
# 48 "data/maps/SenokoCity/scripts.pory"
	faceplayer
# 49 "data/maps/SenokoCity/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_SURF, SenokoCity_EventScript_CaptainHassan_2
SenokoCity_EventScript_CaptainHassan_1:
# 59 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_2
# 60 "data/maps/SenokoCity/scripts.pory"
	release
	return

SenokoCity_EventScript_CaptainHassan_2:
# 50 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_0
# 51 "data/maps/SenokoCity/scripts.pory"
	giveitem ITEM_HM_SURF
# 52 "data/maps/SenokoCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SenokoCity_EventScript_CaptainHassan_5
# 57 "data/maps/SenokoCity/scripts.pory"
	setflag FLAG_RECEIVED_HM_SURF
	goto SenokoCity_EventScript_CaptainHassan_1

SenokoCity_EventScript_CaptainHassan_5:
# 53 "data/maps/SenokoCity/scripts.pory"
	msgbox SenokoCity_EventScript_CaptainHassan_Text_1
# 54 "data/maps/SenokoCity/scripts.pory"
	release
	end


SenokoCity_EventScript_TownSign_Text_0:
# 8 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko City\n"
	.string "“Powering Tosa, one turbine at a time.”$"

SenokoCity_EventScript_GymSign_Text_0:
# 12 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko City Pokémon Gym\n"
	.string "Leader: Mo. Electric-type Pokémon.$"

SenokoCity_EventScript_Sign3_Text_0:
# 16 "data/maps/SenokoCity/scripts.pory"
	.string "TOSA NATIONAL GRID\n"
	.string "Senoko control office.$"

SenokoCity_EventScript_Npc1_Text_0:
# 20 "data/maps/SenokoCity/scripts.pory"
	.string "Mo runs the national power grid from\n"
	.string "Senoko. If the lights go out anywhere\l"
	.string "in Tosa, he's the one who gets the call.$"

SenokoCity_EventScript_Npc2_Text_0:
# 24 "data/maps/SenokoCity/scripts.pory"
	.string "The wind farms around town spin day and\n"
	.string "night. Electric Pokémon love napping by\l"
	.string "the turbines.$"

SenokoCity_EventScript_Npc3_Text_0:
# 28 "data/maps/SenokoCity/scripts.pory"
	.string "When the wind drops, Mo sends his\n"
	.string "Electric Pokémon to the Power Plant to\l"
	.string "help out. True story!$"

SenokoCity_EventScript_Npc4_Text_0:
# 33 "data/maps/SenokoCity/scripts.pory"
	.string "We've got forty-one turbines, and one's\n"
	.string "just for the pumps at Kantu.$"

SenokoCity_EventScript_Npc4_Text_1:
# 35 "data/maps/SenokoCity/scripts.pory"
	.string "We've all the power you like, and there's\n"
	.string "not a drop to pump with it.$"

SenokoCity_EventScript_Npc4_Text_2:
# 37 "data/maps/SenokoCity/scripts.pory"
	.string "I counted forty turbines on the hill!\n"
	.string "Then I lost count.$"

SenokoCity_EventScript_Npc5_Text_0:
# 42 "data/maps/SenokoCity/scripts.pory"
	.string "Senoko was a sleepy place before the\n"
	.string "turbines. Now it powers the whole\l"
	.string "region.$"

SenokoCity_EventScript_CaptainHassan_Text_0:
# 50 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: I ran the ferry from\n"
	.string "here to Corral City for twenty years.\l"
	.string "Then the trains came.\p"
	.string "The sea's still there, though. Take this,\n"
	.string "and let your Pokémon be the ferry.$"

SenokoCity_EventScript_CaptainHassan_Text_1:
# 53 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: No room in your Bag?\n"
	.string "Sort it out, then come back.$"

SenokoCity_EventScript_CaptainHassan_Text_2:
# 59 "data/maps/SenokoCity/scripts.pory"
	.string "Captain Hassan: Your Pokémon won't\n"
	.string "Surf for you until you have five Badges.\l"
	.string "Mo's makes the fifth.$"
