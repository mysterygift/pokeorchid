BattleResort_Cafe_MapScripts::
# 3 "data/maps/BattleResort_Cafe/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/BattleResort_Cafe/scripts.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 0, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 7 "data/maps/BattleResort_Cafe/scripts.pory"
	specialvar VAR_TEMP_1, Script_GetDayOfWeek
# 8 "data/maps/BattleResort_Cafe/scripts.pory"
	switch VAR_TEMP_1
# 9 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_MON, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
# 10 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_FRI, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
# 13 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_TUE, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_6
# 16 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_WED, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
# 17 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_SAT, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
# 20 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_THU, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_8
# 24 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RICH_BOY
# 25 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_LESTER
	return

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/BattleResort_Cafe/scripts.pory"
	setflag FLAG_TEMP_2
	goto BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 11 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EXPERT_F
# 12 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_MADAM_ONG
	return

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_6:
# 14 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RICH_BOY
# 15 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_LESTER
	return

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 18 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WOMAN_5
# 19 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_RUKMINI
	return

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_8:
# 21 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MAN_4
# 22 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_AMIR
	return


BattleResort_Cafe_EventScript_Barista::
# 31 "data/maps/BattleResort_Cafe/scripts.pory"
	goto_if_set FLAG_DAILY_BATTLE_RESORT_CAFE, BattleResort_Cafe_EventScript_Barista_1
# 34 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Barista_Text_1, MSGBOX_NPC
	return

BattleResort_Cafe_EventScript_Barista_1:
# 32 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Barista_Text_0, MSGBOX_NPC
	return


BattleResort_Cafe_EventScript_Guest::
# 39 "data/maps/BattleResort_Cafe/scripts.pory"
	lock
# 40 "data/maps/BattleResort_Cafe/scripts.pory"
	faceplayer
# 41 "data/maps/BattleResort_Cafe/scripts.pory"
	goto_if_set FLAG_DAILY_BATTLE_RESORT_CAFE, BattleResort_Cafe_EventScript_Guest_2
# 46 "data/maps/BattleResort_Cafe/scripts.pory"
	switch VAR_TEMP_2
# 47 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_MADAM_ONG, BattleResort_Cafe_EventScript_Guest_6
# 48 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_LESTER, BattleResort_Cafe_EventScript_Guest_7
# 49 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_RUKMINI, BattleResort_Cafe_EventScript_Guest_8
# 50 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_AMIR, BattleResort_Cafe_EventScript_Guest_9
BattleResort_Cafe_EventScript_Guest_4:
# 52 "data/maps/BattleResort_Cafe/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_Cafe_EventScript_Guest_11
# 57 "data/maps/BattleResort_Cafe/scripts.pory"
	switch VAR_TEMP_2
# 58 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_MADAM_ONG, BattleResort_Cafe_EventScript_Guest_15
# 61 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_LESTER, BattleResort_Cafe_EventScript_Guest_16
# 64 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_RUKMINI, BattleResort_Cafe_EventScript_Guest_17
# 67 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_AMIR, BattleResort_Cafe_EventScript_Guest_18
BattleResort_Cafe_EventScript_Guest_13:
# 71 "data/maps/BattleResort_Cafe/scripts.pory"
	setflag FLAG_DAILY_BATTLE_RESORT_CAFE
# 72 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_0
# 73 "data/maps/BattleResort_Cafe/scripts.pory"
	release
	return

BattleResort_Cafe_EventScript_Guest_2:
# 42 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_0
# 43 "data/maps/BattleResort_Cafe/scripts.pory"
	release
	end

BattleResort_Cafe_EventScript_Guest_6:
# 47 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_1, MSGBOX_YESNO
	goto BattleResort_Cafe_EventScript_Guest_4

BattleResort_Cafe_EventScript_Guest_7:
# 48 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_2, MSGBOX_YESNO
	goto BattleResort_Cafe_EventScript_Guest_4

BattleResort_Cafe_EventScript_Guest_8:
# 49 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_3, MSGBOX_YESNO
	goto BattleResort_Cafe_EventScript_Guest_4

BattleResort_Cafe_EventScript_Guest_9:
# 50 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_4, MSGBOX_YESNO
	goto BattleResort_Cafe_EventScript_Guest_4

BattleResort_Cafe_EventScript_Guest_11:
# 53 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_5
# 54 "data/maps/BattleResort_Cafe/scripts.pory"
	release
	end

BattleResort_Cafe_EventScript_Guest_15:
# 59 "data/maps/BattleResort_Cafe/scripts.pory"
	cleartrainerflag TRAINER_MADAM_ONG
# 60 "data/maps/BattleResort_Cafe/scripts.pory"
	trainerbattle_no_intro TRAINER_MADAM_ONG, BattleResort_Cafe_EventScript_Guest_Text_6
	goto BattleResort_Cafe_EventScript_Guest_13

BattleResort_Cafe_EventScript_Guest_16:
# 62 "data/maps/BattleResort_Cafe/scripts.pory"
	cleartrainerflag TRAINER_LESTER
# 63 "data/maps/BattleResort_Cafe/scripts.pory"
	trainerbattle_no_intro TRAINER_LESTER, BattleResort_Cafe_EventScript_Guest_Text_7
	goto BattleResort_Cafe_EventScript_Guest_13

BattleResort_Cafe_EventScript_Guest_17:
# 65 "data/maps/BattleResort_Cafe/scripts.pory"
	cleartrainerflag TRAINER_RUKMINI
# 66 "data/maps/BattleResort_Cafe/scripts.pory"
	trainerbattle_no_intro TRAINER_RUKMINI, BattleResort_Cafe_EventScript_Guest_Text_8
	goto BattleResort_Cafe_EventScript_Guest_13

BattleResort_Cafe_EventScript_Guest_18:
# 68 "data/maps/BattleResort_Cafe/scripts.pory"
	cleartrainerflag TRAINER_AMIR
# 69 "data/maps/BattleResort_Cafe/scripts.pory"
	trainerbattle_no_intro TRAINER_AMIR, BattleResort_Cafe_EventScript_Guest_Text_9
	goto BattleResort_Cafe_EventScript_Guest_13


BattleResort_Cafe_EventScript_Regular::
# 77 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Regular_Text_0, MSGBOX_NPC
	return


BattleResort_Cafe_EventScript_Newlywed::
# 81 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Newlywed_Text_0, MSGBOX_NPC
	return


BattleResort_Cafe_EventScript_Barista_Text_0:
# 32 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "That was a good one! Somebody new will\n"
	.string "be in tomorrow.$"

BattleResort_Cafe_EventScript_Barista_Text_1:
# 34 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Welcome to Café Kopi Kosong! One guest\n"
	.string "battles here each day.\p"
	.string "Today's is at the corner table.$"

BattleResort_Cafe_EventScript_Guest_Text_0:
# 42 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Once a day is plenty. Try whoever's here\n"
	.string "tomorrow.$"

BattleResort_Cafe_EventScript_Guest_Text_1:
# 47 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "I have a pot of tea and nobody to\n"
	.string "battle. Sit down, or stand up. Your\l"
	.string "choice.$"

BattleResort_Cafe_EventScript_Guest_Text_2:
# 48 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "They've run out of the good cake. I\n"
	.string "need cheering up. You'll battle me, won't\l"
	.string "you?$"

BattleResort_Cafe_EventScript_Guest_Text_3:
# 49 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "I finished my last attraction at the\n"
	.string "Battle Park this morning. I'm not ready\l"
	.string "to stop. Are you?$"

BattleResort_Cafe_EventScript_Guest_Text_4:
# 50 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "One coffee, one battle, one nap. I've\n"
	.string "had the coffee.$"

BattleResort_Cafe_EventScript_Guest_Text_5:
# 53 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Another time, then.$"

BattleResort_Cafe_EventScript_Guest_Text_6:
# 60 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "And my tea's still warm. Well battled.$"

BattleResort_Cafe_EventScript_Guest_Text_7:
# 63 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "That didn't cheer me up at all!$"

BattleResort_Cafe_EventScript_Guest_Text_8:
# 66 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Now I'm ready to stop.$"

BattleResort_Cafe_EventScript_Guest_Text_9:
# 69 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Straight on to the nap, then.$"

BattleResort_Cafe_EventScript_Regular_Text_0:
# 77 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "I've a house up the hill, but I'm always\n"
	.string "down here. The house has nobody in it.$"

BattleResort_Cafe_EventScript_Newlywed_Text_0:
# 81 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "We booked two weeks of peace and quiet.\n"
	.string "It's day three, and I've read every\l"
	.string "menu.$"
