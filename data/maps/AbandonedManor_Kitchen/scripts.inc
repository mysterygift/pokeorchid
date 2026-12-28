AbandonedManor_Kitchen_MapScripts::
	.byte 0


AbandonedManor_Kitchen_EventScript_Fridge::
# 4 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	lockall
# 5 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	msgbox AbandonedManor_Kitchen_EventScript_Fridge_Text_0, MSGBOX_DEFAULT
# 6 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	specialvar VAR_RESULT, IsRotomInParty
# 7 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq AbandonedManor_Kitchen_EventScript_Fridge_2
AbandonedManor_Kitchen_EventScript_Fridge_1:
# 16 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	releaseall
	return

AbandonedManor_Kitchen_EventScript_Fridge_2:
# 8 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	msgbox AbandonedManor_Kitchen_EventScript_Fridge_Text_1, MSGBOX_YESNO
# 9 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq AbandonedManor_Kitchen_EventScript_Fridge_4
	goto AbandonedManor_Kitchen_EventScript_Fridge_1

AbandonedManor_Kitchen_EventScript_Fridge_4:
# 10 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	closemessage
# 11 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	setvar VAR_0x8004, 3
# 12 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	special ChooseRotomForAppliance
# 13 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	waitstate
	goto AbandonedManor_Kitchen_EventScript_Fridge_1


AbandonedManor_Kitchen_EventScript_Oven::
# 20 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	lockall
# 21 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	msgbox AbandonedManor_Kitchen_EventScript_Oven_Text_0, MSGBOX_DEFAULT
# 22 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	specialvar VAR_RESULT, IsRotomInParty
# 23 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq AbandonedManor_Kitchen_EventScript_Oven_2
AbandonedManor_Kitchen_EventScript_Oven_1:
# 32 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	releaseall
	return

AbandonedManor_Kitchen_EventScript_Oven_2:
# 24 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	msgbox AbandonedManor_Kitchen_EventScript_Oven_Text_1, MSGBOX_YESNO
# 25 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq AbandonedManor_Kitchen_EventScript_Oven_4
	goto AbandonedManor_Kitchen_EventScript_Oven_1

AbandonedManor_Kitchen_EventScript_Oven_4:
# 26 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	closemessage
# 27 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	setvar VAR_0x8004, 1
# 28 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	special ChooseRotomForAppliance
# 29 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	waitstate
	goto AbandonedManor_Kitchen_EventScript_Oven_1


AbandonedManor_Kitchen_EventScript_Sink::
# 36 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	msgbox AbandonedManor_Kitchen_EventScript_Sink_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Kitchen_EventScript_Larder::
# 40 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	msgbox AbandonedManor_Kitchen_EventScript_Larder_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Kitchen_EventScript_Fridge_Text_0:
# 5 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	.string "The light comes on when you open the\n"
	.string "fridge. It's empty, and very clean.$"

AbandonedManor_Kitchen_EventScript_Fridge_Text_1:
# 8 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	.string "Rotom is staring at the fridge. Let it\n"
	.string "in?$"

AbandonedManor_Kitchen_EventScript_Oven_Text_0:
# 21 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	.string "The oven's cold. The timer has four\n"
	.string "minutes left on it.$"

AbandonedManor_Kitchen_EventScript_Oven_Text_1:
# 24 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	.string "Rotom is staring at the oven. Let it in?$"

AbandonedManor_Kitchen_EventScript_Sink_Text_0:
# 36 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	.string "The tap's dripping. It stops when you\n"
	.string "look at it.$"

AbandonedManor_Kitchen_EventScript_Larder_Text_0:
# 40 "data/maps/AbandonedManor_Kitchen/scripts.pory"
	.string "The larder door won't quite shut. The\n"
	.string "tins inside have had their labels taken\l"
	.string "off.$"
