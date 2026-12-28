AbandonedManor_GuestRoom_MapScripts::
	.byte 0


AbandonedManor_GuestRoom_EventScript_Bed::
# 4 "data/maps/AbandonedManor_GuestRoom/scripts.pory"
	msgbox AbandonedManor_GuestRoom_EventScript_Bed_Text_0, MSGBOX_SIGN
	return


AbandonedManor_GuestRoom_EventScript_Card::
# 8 "data/maps/AbandonedManor_GuestRoom/scripts.pory"
	msgbox AbandonedManor_GuestRoom_EventScript_Card_Text_0, MSGBOX_SIGN
	return


AbandonedManor_GuestRoom_EventScript_Suitcase::
# 12 "data/maps/AbandonedManor_GuestRoom/scripts.pory"
	msgbox AbandonedManor_GuestRoom_EventScript_Suitcase_Text_0, MSGBOX_SIGN
	return


AbandonedManor_GuestRoom_EventScript_Wardrobe::
# 16 "data/maps/AbandonedManor_GuestRoom/scripts.pory"
	msgbox AbandonedManor_GuestRoom_EventScript_Wardrobe_Text_0, MSGBOX_SIGN
	return


AbandonedManor_GuestRoom_EventScript_Bed_Text_0:
# 4 "data/maps/AbandonedManor_GuestRoom/scripts.pory"
	.string "The covers have been turned down for\n"
	.string "you.$"

AbandonedManor_GuestRoom_EventScript_Card_Text_0:
# 8 "data/maps/AbandonedManor_GuestRoom/scripts.pory"
	.string "A card on the bedside table.\p"
	.string "“Breakfast is at eight. Please don't\n"
	.string "answer if we knock before then.”$"

AbandonedManor_GuestRoom_EventScript_Suitcase_Text_0:
# 12 "data/maps/AbandonedManor_GuestRoom/scripts.pory"
	.string "A suitcase, packed and never opened.\n"
	.string "The label has your name on it, and an\l"
	.string "address you haven't lived at yet.$"

AbandonedManor_GuestRoom_EventScript_Wardrobe_Text_0:
# 16 "data/maps/AbandonedManor_GuestRoom/scripts.pory"
	.string "Empty, except for the hangers. They're\n"
	.string "moving.$"
