AbandonedManor_BootRoom_MapScripts::
	.byte 0


AbandonedManor_BootRoom_EventScript_Mower::
# 4 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	lockall
# 5 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	msgbox AbandonedManor_BootRoom_EventScript_Mower_Text_0, MSGBOX_DEFAULT
# 6 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	specialvar VAR_RESULT, IsRotomInParty
# 7 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq AbandonedManor_BootRoom_EventScript_Mower_2
AbandonedManor_BootRoom_EventScript_Mower_1:
# 16 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	releaseall
	return

AbandonedManor_BootRoom_EventScript_Mower_2:
# 8 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	msgbox AbandonedManor_BootRoom_EventScript_Mower_Text_1, MSGBOX_YESNO
# 9 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq AbandonedManor_BootRoom_EventScript_Mower_4
	goto AbandonedManor_BootRoom_EventScript_Mower_1

AbandonedManor_BootRoom_EventScript_Mower_4:
# 10 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	closemessage
# 11 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	setvar VAR_0x8004, 5
# 12 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	special ChooseRotomForAppliance
# 13 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	waitstate
	goto AbandonedManor_BootRoom_EventScript_Mower_1


AbandonedManor_BootRoom_EventScript_Shoes::
# 20 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	msgbox AbandonedManor_BootRoom_EventScript_Shoes_Text_0, MSGBOX_SIGN
	return


AbandonedManor_BootRoom_EventScript_ShoesWet::
# 24 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	msgbox AbandonedManor_BootRoom_EventScript_ShoesWet_Text_0, MSGBOX_SIGN
	return


AbandonedManor_BootRoom_EventScript_Mower_Text_0:
# 5 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	.string "There's fresh grass on the lawnmower's\n"
	.string "blades. Nobody's cut the lawn here for\l"
	.string "years.$"

AbandonedManor_BootRoom_EventScript_Mower_Text_1:
# 8 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	.string "Rotom is staring at the lawnmower. Let\n"
	.string "it in?$"

AbandonedManor_BootRoom_EventScript_Shoes_Text_0:
# 20 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	.string "Visitors' shoes, lined up in pairs. Some\n"
	.string "of them are very old.$"

AbandonedManor_BootRoom_EventScript_ShoesWet_Text_0:
# 24 "data/maps/AbandonedManor_BootRoom/scripts.pory"
	.string "The last pair's still wet from outside.\n"
	.string "They're your size.$"
