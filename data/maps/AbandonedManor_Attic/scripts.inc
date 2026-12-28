AbandonedManor_Attic_MapScripts::
	.byte 0


AbandonedManor_Attic_EventScript_Fan::
# 4 "data/maps/AbandonedManor_Attic/scripts.pory"
	lockall
# 5 "data/maps/AbandonedManor_Attic/scripts.pory"
	msgbox AbandonedManor_Attic_EventScript_Fan_Text_0, MSGBOX_DEFAULT
# 6 "data/maps/AbandonedManor_Attic/scripts.pory"
	specialvar VAR_RESULT, IsRotomInParty
# 7 "data/maps/AbandonedManor_Attic/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq AbandonedManor_Attic_EventScript_Fan_2
AbandonedManor_Attic_EventScript_Fan_1:
# 16 "data/maps/AbandonedManor_Attic/scripts.pory"
	releaseall
	return

AbandonedManor_Attic_EventScript_Fan_2:
# 8 "data/maps/AbandonedManor_Attic/scripts.pory"
	msgbox AbandonedManor_Attic_EventScript_Fan_Text_1, MSGBOX_YESNO
# 9 "data/maps/AbandonedManor_Attic/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq AbandonedManor_Attic_EventScript_Fan_4
	goto AbandonedManor_Attic_EventScript_Fan_1

AbandonedManor_Attic_EventScript_Fan_4:
# 10 "data/maps/AbandonedManor_Attic/scripts.pory"
	closemessage
# 11 "data/maps/AbandonedManor_Attic/scripts.pory"
	setvar VAR_0x8004, 4
# 12 "data/maps/AbandonedManor_Attic/scripts.pory"
	special ChooseRotomForAppliance
# 13 "data/maps/AbandonedManor_Attic/scripts.pory"
	waitstate
	goto AbandonedManor_Attic_EventScript_Fan_1


AbandonedManor_Attic_EventScript_Suitcases::
# 20 "data/maps/AbandonedManor_Attic/scripts.pory"
	msgbox AbandonedManor_Attic_EventScript_Suitcases_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Attic_EventScript_Wardrobe::
# 24 "data/maps/AbandonedManor_Attic/scripts.pory"
	msgbox AbandonedManor_Attic_EventScript_Wardrobe_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Attic_EventScript_Chair::
# 28 "data/maps/AbandonedManor_Attic/scripts.pory"
	msgbox AbandonedManor_Attic_EventScript_Chair_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Attic_EventScript_Fan_Text_0:
# 5 "data/maps/AbandonedManor_Attic/scripts.pory"
	.string "The electric fan's still turning, very\n"
	.string "slowly, as if somebody's only just\l"
	.string "switched it off.$"

AbandonedManor_Attic_EventScript_Fan_Text_1:
# 8 "data/maps/AbandonedManor_Attic/scripts.pory"
	.string "Rotom is staring at the fan. Let it in?$"

AbandonedManor_Attic_EventScript_Suitcases_Text_0:
# 20 "data/maps/AbandonedManor_Attic/scripts.pory"
	.string "Guests' suitcases. None of them has\n"
	.string "been collected.$"

AbandonedManor_Attic_EventScript_Wardrobe_Text_0:
# 24 "data/maps/AbandonedManor_Attic/scripts.pory"
	.string "It's locked. Something inside leans\n"
	.string "against the door when you do.$"

AbandonedManor_Attic_EventScript_Chair_Text_0:
# 28 "data/maps/AbandonedManor_Attic/scripts.pory"
	.string "An armchair, facing the stairs.$"
