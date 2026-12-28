AbandonedManor_Scullery_MapScripts::
	.byte 0


AbandonedManor_Scullery_EventScript_Washer::
# 4 "data/maps/AbandonedManor_Scullery/scripts.pory"
	lockall
# 5 "data/maps/AbandonedManor_Scullery/scripts.pory"
	msgbox AbandonedManor_Scullery_EventScript_Washer_Text_0, MSGBOX_DEFAULT
# 6 "data/maps/AbandonedManor_Scullery/scripts.pory"
	specialvar VAR_RESULT, IsRotomInParty
# 7 "data/maps/AbandonedManor_Scullery/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq AbandonedManor_Scullery_EventScript_Washer_2
AbandonedManor_Scullery_EventScript_Washer_1:
# 16 "data/maps/AbandonedManor_Scullery/scripts.pory"
	releaseall
	return

AbandonedManor_Scullery_EventScript_Washer_2:
# 8 "data/maps/AbandonedManor_Scullery/scripts.pory"
	msgbox AbandonedManor_Scullery_EventScript_Washer_Text_1, MSGBOX_YESNO
# 9 "data/maps/AbandonedManor_Scullery/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq AbandonedManor_Scullery_EventScript_Washer_4
	goto AbandonedManor_Scullery_EventScript_Washer_1

AbandonedManor_Scullery_EventScript_Washer_4:
# 10 "data/maps/AbandonedManor_Scullery/scripts.pory"
	closemessage
# 11 "data/maps/AbandonedManor_Scullery/scripts.pory"
	setvar VAR_0x8004, 2
# 12 "data/maps/AbandonedManor_Scullery/scripts.pory"
	special ChooseRotomForAppliance
# 13 "data/maps/AbandonedManor_Scullery/scripts.pory"
	waitstate
	goto AbandonedManor_Scullery_EventScript_Washer_1


AbandonedManor_Scullery_EventScript_Basin::
# 20 "data/maps/AbandonedManor_Scullery/scripts.pory"
	msgbox AbandonedManor_Scullery_EventScript_Basin_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Scullery_EventScript_Linen::
# 24 "data/maps/AbandonedManor_Scullery/scripts.pory"
	msgbox AbandonedManor_Scullery_EventScript_Linen_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Scullery_EventScript_Washer_Text_0:
# 5 "data/maps/AbandonedManor_Scullery/scripts.pory"
	.string "There's a load in the washing machine,\n"
	.string "still damp. Children's clothes, all one\l"
	.string "size, going back about a hundred years.$"

AbandonedManor_Scullery_EventScript_Washer_Text_1:
# 8 "data/maps/AbandonedManor_Scullery/scripts.pory"
	.string "Rotom is staring at the washing\n"
	.string "machine. Let it in?$"

AbandonedManor_Scullery_EventScript_Basin_Text_0:
# 20 "data/maps/AbandonedManor_Scullery/scripts.pory"
	.string "There's a ring round the basin. It isn't\n"
	.string "soap.$"

AbandonedManor_Scullery_EventScript_Linen_Text_0:
# 24 "data/maps/AbandonedManor_Scullery/scripts.pory"
	.string "Pressed napkins, each with a name sewn\n"
	.string "into the corner. The top one's half\l"
	.string "finished. It starts with the same\l"
	.string "letter as yours.$"
