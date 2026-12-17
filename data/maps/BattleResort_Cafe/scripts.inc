BattleResort_Cafe_MapScripts::
# 3 "data/maps/BattleResort_Cafe/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/BattleResort_Cafe/scripts.pory"
	specialvar VAR_TEMP_1, Script_GetDayOfWeek
# 5 "data/maps/BattleResort_Cafe/scripts.pory"
	switch VAR_TEMP_1
# 6 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_MON, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 7 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_FRI, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 10 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_TUE, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
# 13 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_WED, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 14 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_SAT, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 17 "data/maps/BattleResort_Cafe/scripts.pory"
	case WEEKDAY_THU, BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
# 21 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RICH_BOY
# 22 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_LESTER
	return

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_EXPERT_F
# 9 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_MADAM_ONG
	return

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 11 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RICH_BOY
# 12 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_LESTER
	return

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 15 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_WOMAN_5
# 16 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_RUKMINI
	return

BattleResort_Cafe_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 18 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_MAN_4
# 19 "data/maps/BattleResort_Cafe/scripts.pory"
	setvar VAR_TEMP_2, TRAINER_AMIR
	return


BattleResort_Cafe_EventScript_Barista::
# 28 "data/maps/BattleResort_Cafe/scripts.pory"
	goto_if_set FLAG_DAILY_BATTLE_RESORT_CAFE, BattleResort_Cafe_EventScript_Barista_1
# 31 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Barista_Text_1, MSGBOX_NPC
	return

BattleResort_Cafe_EventScript_Barista_1:
# 29 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Barista_Text_0, MSGBOX_NPC
	return


BattleResort_Cafe_EventScript_Guest::
# 36 "data/maps/BattleResort_Cafe/scripts.pory"
	lock
# 37 "data/maps/BattleResort_Cafe/scripts.pory"
	faceplayer
# 38 "data/maps/BattleResort_Cafe/scripts.pory"
	goto_if_set FLAG_DAILY_BATTLE_RESORT_CAFE, BattleResort_Cafe_EventScript_Guest_2
# 43 "data/maps/BattleResort_Cafe/scripts.pory"
	switch VAR_TEMP_2
# 44 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_MADAM_ONG, BattleResort_Cafe_EventScript_Guest_6
# 45 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_LESTER, BattleResort_Cafe_EventScript_Guest_7
# 46 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_RUKMINI, BattleResort_Cafe_EventScript_Guest_8
# 47 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_AMIR, BattleResort_Cafe_EventScript_Guest_9
BattleResort_Cafe_EventScript_Guest_4:
# 49 "data/maps/BattleResort_Cafe/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_Cafe_EventScript_Guest_11
# 54 "data/maps/BattleResort_Cafe/scripts.pory"
	switch VAR_TEMP_2
# 55 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_MADAM_ONG, BattleResort_Cafe_EventScript_Guest_15
# 58 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_LESTER, BattleResort_Cafe_EventScript_Guest_16
# 61 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_RUKMINI, BattleResort_Cafe_EventScript_Guest_17
# 64 "data/maps/BattleResort_Cafe/scripts.pory"
	case TRAINER_AMIR, BattleResort_Cafe_EventScript_Guest_18
BattleResort_Cafe_EventScript_Guest_13:
# 68 "data/maps/BattleResort_Cafe/scripts.pory"
	setflag FLAG_DAILY_BATTLE_RESORT_CAFE
# 69 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_0
# 70 "data/maps/BattleResort_Cafe/scripts.pory"
	release
	return

BattleResort_Cafe_EventScript_Guest_2:
# 39 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_0
# 40 "data/maps/BattleResort_Cafe/scripts.pory"
	release
	end

BattleResort_Cafe_EventScript_Guest_6:
# 44 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_1, MSGBOX_YESNO
	goto BattleResort_Cafe_EventScript_Guest_4

BattleResort_Cafe_EventScript_Guest_7:
# 45 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_2, MSGBOX_YESNO
	goto BattleResort_Cafe_EventScript_Guest_4

BattleResort_Cafe_EventScript_Guest_8:
# 46 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_3, MSGBOX_YESNO
	goto BattleResort_Cafe_EventScript_Guest_4

BattleResort_Cafe_EventScript_Guest_9:
# 47 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_4, MSGBOX_YESNO
	goto BattleResort_Cafe_EventScript_Guest_4

BattleResort_Cafe_EventScript_Guest_11:
# 50 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Guest_Text_5
# 51 "data/maps/BattleResort_Cafe/scripts.pory"
	release
	end

BattleResort_Cafe_EventScript_Guest_15:
# 56 "data/maps/BattleResort_Cafe/scripts.pory"
	cleartrainerflag TRAINER_MADAM_ONG
# 57 "data/maps/BattleResort_Cafe/scripts.pory"
	trainerbattle_no_intro TRAINER_MADAM_ONG, BattleResort_Cafe_EventScript_Guest_Text_6
	goto BattleResort_Cafe_EventScript_Guest_13

BattleResort_Cafe_EventScript_Guest_16:
# 59 "data/maps/BattleResort_Cafe/scripts.pory"
	cleartrainerflag TRAINER_LESTER
# 60 "data/maps/BattleResort_Cafe/scripts.pory"
	trainerbattle_no_intro TRAINER_LESTER, BattleResort_Cafe_EventScript_Guest_Text_7
	goto BattleResort_Cafe_EventScript_Guest_13

BattleResort_Cafe_EventScript_Guest_17:
# 62 "data/maps/BattleResort_Cafe/scripts.pory"
	cleartrainerflag TRAINER_RUKMINI
# 63 "data/maps/BattleResort_Cafe/scripts.pory"
	trainerbattle_no_intro TRAINER_RUKMINI, BattleResort_Cafe_EventScript_Guest_Text_8
	goto BattleResort_Cafe_EventScript_Guest_13

BattleResort_Cafe_EventScript_Guest_18:
# 65 "data/maps/BattleResort_Cafe/scripts.pory"
	cleartrainerflag TRAINER_AMIR
# 66 "data/maps/BattleResort_Cafe/scripts.pory"
	trainerbattle_no_intro TRAINER_AMIR, BattleResort_Cafe_EventScript_Guest_Text_9
	goto BattleResort_Cafe_EventScript_Guest_13


BattleResort_Cafe_EventScript_Regular::
# 74 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Regular_Text_0, MSGBOX_NPC
	return


BattleResort_Cafe_EventScript_Newlywed::
# 78 "data/maps/BattleResort_Cafe/scripts.pory"
	msgbox BattleResort_Cafe_EventScript_Newlywed_Text_0, MSGBOX_NPC
	return


BattleResort_Cafe_EventScript_Barista_Text_0:
# 29 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "That was a good one! Somebody new will\n"
	.string "be in tomorrow.$"

BattleResort_Cafe_EventScript_Barista_Text_1:
# 31 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Welcome to Café Kopi Kosong! One guest\n"
	.string "battles here each day.\p"
	.string "Today's is at the corner table.$"

BattleResort_Cafe_EventScript_Guest_Text_0:
# 39 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Once a day is plenty. Try whoever's here\n"
	.string "tomorrow.$"

BattleResort_Cafe_EventScript_Guest_Text_1:
# 44 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "I have a pot of tea and nobody to\n"
	.string "battle. Sit down, or stand up. Your\l"
	.string "choice.$"

BattleResort_Cafe_EventScript_Guest_Text_2:
# 45 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "They've run out of the good cake. I\n"
	.string "need cheering up. You'll battle me, won't\l"
	.string "you?$"

BattleResort_Cafe_EventScript_Guest_Text_3:
# 46 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "I finished my last attraction at the\n"
	.string "Battle Park this morning. I'm not ready\l"
	.string "to stop. Are you?$"

BattleResort_Cafe_EventScript_Guest_Text_4:
# 47 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "One coffee, one battle, one nap. I've\n"
	.string "had the coffee.$"

BattleResort_Cafe_EventScript_Guest_Text_5:
# 50 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Another time, then.$"

BattleResort_Cafe_EventScript_Guest_Text_6:
# 57 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "And my tea's still warm. Well battled.$"

BattleResort_Cafe_EventScript_Guest_Text_7:
# 60 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "That didn't cheer me up at all!$"

BattleResort_Cafe_EventScript_Guest_Text_8:
# 63 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Now I'm ready to stop.$"

BattleResort_Cafe_EventScript_Guest_Text_9:
# 66 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "Straight on to the nap, then.$"

BattleResort_Cafe_EventScript_Regular_Text_0:
# 74 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "I've a house up the hill, but I'm always\n"
	.string "down here. The house has nobody in it.$"

BattleResort_Cafe_EventScript_Newlywed_Text_0:
# 78 "data/maps/BattleResort_Cafe/scripts.pory"
	.string "We booked two weeks of peace and quiet.\n"
	.string "It's day three, and I've read every\l"
	.string "menu.$"
