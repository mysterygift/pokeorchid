AbandonedManor_Nursery_MapScripts::
	.byte 0


AbandonedManor_Nursery_EventScript_Girl::
# 4 "data/maps/AbandonedManor_Nursery/scripts.pory"
	lockall
# 5 "data/maps/AbandonedManor_Nursery/scripts.pory"
	msgbox AbandonedManor_Nursery_EventScript_Girl_Text_0, MSGBOX_DEFAULT
# 6 "data/maps/AbandonedManor_Nursery/scripts.pory"
	closemessage
# 7 "data/maps/AbandonedManor_Nursery/scripts.pory"
	delay 40
# 8 "data/maps/AbandonedManor_Nursery/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 9 "data/maps/AbandonedManor_Nursery/scripts.pory"
	removeobject LOCALID_MANOR_GIRL
# 10 "data/maps/AbandonedManor_Nursery/scripts.pory"
	delay 80
# 11 "data/maps/AbandonedManor_Nursery/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 12 "data/maps/AbandonedManor_Nursery/scripts.pory"
	delay 40
# 13 "data/maps/AbandonedManor_Nursery/scripts.pory"
	msgbox AbandonedManor_Nursery_EventScript_Girl_Text_1, MSGBOX_DEFAULT
# 14 "data/maps/AbandonedManor_Nursery/scripts.pory"
	releaseall
	return


AbandonedManor_Nursery_EventScript_Bed::
# 18 "data/maps/AbandonedManor_Nursery/scripts.pory"
	msgbox AbandonedManor_Nursery_EventScript_Bed_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Nursery_EventScript_DollsHouse::
# 22 "data/maps/AbandonedManor_Nursery/scripts.pory"
	msgbox AbandonedManor_Nursery_EventScript_DollsHouse_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Nursery_EventScript_Marks::
# 26 "data/maps/AbandonedManor_Nursery/scripts.pory"
	msgbox AbandonedManor_Nursery_EventScript_Marks_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Nursery_EventScript_Girl_Text_0:
# 5 "data/maps/AbandonedManor_Nursery/scripts.pory"
	.string "“…ninety-seven. Ninety-eight.\n"
	.string "Ninety-nine.”\p"
	.string "“You're not hiding.”$"

AbandonedManor_Nursery_EventScript_Girl_Text_1:
# 13 "data/maps/AbandonedManor_Nursery/scripts.pory"
	.string "“A hundred.”$"

AbandonedManor_Nursery_EventScript_Bed_Text_0:
# 18 "data/maps/AbandonedManor_Nursery/scripts.pory"
	.string "The bed's too short for the shape in it.$"

AbandonedManor_Nursery_EventScript_DollsHouse_Text_0:
# 22 "data/maps/AbandonedManor_Nursery/scripts.pory"
	.string "A doll's house. It's this house. There's\n"
	.string "a light on in the study, and a doll in\l"
	.string "every room.\p"
	.string "One of them's standing in the nursery.$"

AbandonedManor_Nursery_EventScript_Marks_Text_0:
# 26 "data/maps/AbandonedManor_Nursery/scripts.pory"
	.string "A child's height, marked up the wall in\n"
	.string "pencil. It stops at seven years old.\p"
	.string "There's one more mark, a long way above\n"
	.string "your head. It's dated today.$"
