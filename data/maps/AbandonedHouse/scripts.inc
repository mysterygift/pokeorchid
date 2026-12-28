AbandonedHouse_MapScripts::
	.byte 0


AbandonedHouse_EventScript_TownSign::
# 5 "data/maps/AbandonedHouse/scripts.pory"
	msgbox AbandonedHouse_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


AbandonedHouse_EventScript_Npc1::
# 9 "data/maps/AbandonedHouse/scripts.pory"
	lock
# 10 "data/maps/AbandonedHouse/scripts.pory"
	faceplayer
# 11 "data/maps/AbandonedHouse/scripts.pory"
	goto_if_set FLAG_HIDE_MANOR_HALL_GUEST, AbandonedHouse_EventScript_Npc1_2
# 14 "data/maps/AbandonedHouse/scripts.pory"
	msgbox AbandonedHouse_EventScript_Npc1_Text_1, MSGBOX_DEFAULT
AbandonedHouse_EventScript_Npc1_1:
# 16 "data/maps/AbandonedHouse/scripts.pory"
	release
	return

AbandonedHouse_EventScript_Npc1_2:
# 12 "data/maps/AbandonedHouse/scripts.pory"
	msgbox AbandonedHouse_EventScript_Npc1_Text_0, MSGBOX_DEFAULT
	goto AbandonedHouse_EventScript_Npc1_1


AbandonedHouse_EventScript_TownSign_Text_0:
# 5 "data/maps/AbandonedHouse/scripts.pory"
	.string "Abandoned House\n"
	.string "“…”$"

AbandonedHouse_EventScript_Npc1_Text_0:
# 12 "data/maps/AbandonedHouse/scripts.pory"
	.string "Somebody else in there? No. I've been\n"
	.string "here since it got dark, and nobody's\l"
	.string "gone in but you.\p"
	.string "And you left an hour ago. I watched you\n"
	.string "go.$"

AbandonedHouse_EventScript_Npc1_Text_1:
# 14 "data/maps/AbandonedHouse/scripts.pory"
	.string "People in Moongrove see lights in that\n"
	.string "house at night.\p"
	.string "Nobody has lived there since the early\n"
	.string "days of Tosa…$"
