AbandonedHouse_MapScripts::
	.byte 0


AbandonedHouse_EventScript_TownSign::
# 5 "data/maps/AbandonedHouse/scripts.pory"
	msgbox AbandonedHouse_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


AbandonedHouse_EventScript_LockedDoor::
# 10 "data/maps/AbandonedHouse/scripts.pory"
	lockall
# 11 "data/maps/AbandonedHouse/scripts.pory"
	msgbox AbandonedHouse_EventScript_LockedDoor_Text_0, MSGBOX_DEFAULT
# 12 "data/maps/AbandonedHouse/scripts.pory"
	releaseall
	return


AbandonedHouse_EventScript_Npc1::
# 16 "data/maps/AbandonedHouse/scripts.pory"
	lock
# 17 "data/maps/AbandonedHouse/scripts.pory"
	faceplayer
# 18 "data/maps/AbandonedHouse/scripts.pory"
	gettimeofday
# 19 "data/maps/AbandonedHouse/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_ne AbandonedHouse_EventScript_Npc1_2
# 21 "data/maps/AbandonedHouse/scripts.pory"
	goto_if_set FLAG_HIDE_MANOR_HALL_GUEST, AbandonedHouse_EventScript_Npc1_3
# 24 "data/maps/AbandonedHouse/scripts.pory"
	msgbox AbandonedHouse_EventScript_Npc1_Text_2, MSGBOX_DEFAULT
AbandonedHouse_EventScript_Npc1_1:
# 26 "data/maps/AbandonedHouse/scripts.pory"
	release
	return

AbandonedHouse_EventScript_Npc1_2:
# 20 "data/maps/AbandonedHouse/scripts.pory"
	msgbox AbandonedHouse_EventScript_Npc1_Text_0, MSGBOX_DEFAULT
	goto AbandonedHouse_EventScript_Npc1_1

AbandonedHouse_EventScript_Npc1_3:
# 22 "data/maps/AbandonedHouse/scripts.pory"
	msgbox AbandonedHouse_EventScript_Npc1_Text_1, MSGBOX_DEFAULT
	goto AbandonedHouse_EventScript_Npc1_1


AbandonedHouse_EventScript_TownSign_Text_0:
# 5 "data/maps/AbandonedHouse/scripts.pory"
	.string "Abandoned House\n"
	.string "“…”$"

AbandonedHouse_EventScript_LockedDoor_Text_0:
# 11 "data/maps/AbandonedHouse/scripts.pory"
	.string "It's locked.\p"
	.string "The handle turns a little, from the\n"
	.string "other side.$"

AbandonedHouse_EventScript_Npc1_Text_0:
# 20 "data/maps/AbandonedHouse/scripts.pory"
	.string "It's locked. It always is by day.\p"
	.string "Come back after dark and it'll be open.\n"
	.string "I've never seen who opens it.$"

AbandonedHouse_EventScript_Npc1_Text_1:
# 22 "data/maps/AbandonedHouse/scripts.pory"
	.string "Somebody else in there? No. I've been\n"
	.string "here since it got dark, and nobody's\l"
	.string "gone in but you.\p"
	.string "And you left an hour ago. I watched you\n"
	.string "go.$"

AbandonedHouse_EventScript_Npc1_Text_2:
# 24 "data/maps/AbandonedHouse/scripts.pory"
	.string "People in Moongrove see lights in that\n"
	.string "house at night.\p"
	.string "Nobody has lived there since the early\n"
	.string "days of Tosa…$"
