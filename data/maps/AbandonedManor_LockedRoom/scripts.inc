AbandonedManor_LockedRoom_MapScripts::
# 2 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedManor_LockedRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbandonedManor_LockedRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	checkplayergender
# 5 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	compare VAR_RESULT, MALE
	goto_if_eq AbandonedManor_LockedRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 8 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_MAY_NORMAL
	return

AbandonedManor_LockedRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL
	return


AbandonedManor_LockedRoom_EventScript_Tally::
# 14 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	msgbox AbandonedManor_LockedRoom_EventScript_Tally_Text_0, MSGBOX_SIGN
	return


AbandonedManor_LockedRoom_EventScript_Wall::
# 18 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	msgbox AbandonedManor_LockedRoom_EventScript_Wall_Text_0, MSGBOX_SIGN
	return


AbandonedManor_LockedRoom_EventScript_Bolt::
# 22 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	msgbox AbandonedManor_LockedRoom_EventScript_Bolt_Text_0, MSGBOX_SIGN
	return


AbandonedManor_LockedRoom_EventScript_Tally_Text_0:
# 14 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	.string "Tally marks, hundreds of them, in fives.\n"
	.string "The last five isn't finished.$"

AbandonedManor_LockedRoom_EventScript_Wall_Text_0:
# 18 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	.string "The plaster's cracked where somebody\n"
	.string "has been leaning on it. For years, by the\l"
	.string "look of it.$"

AbandonedManor_LockedRoom_EventScript_Bolt_Text_0:
# 22 "data/maps/AbandonedManor_LockedRoom/scripts.pory"
	.string "There used to be a door here. The bolt\n"
	.string "was on the inside.$"
