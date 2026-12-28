AbandonedManor_DiningRoom_MapScripts::
# 2 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedManor_DiningRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 7 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AbandonedManor_DiningRoom_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

AbandonedManor_DiningRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	goto_if_unset FLAG_HIDE_MANOR_DINERS, AbandonedManor_DiningRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

AbandonedManor_DiningRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

AbandonedManor_DiningRoom_MapScripts_MAP_SCRIPT_ON_LOAD:
# 8 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	goto_if_set FLAG_HIDE_MANOR_DINERS, AbandonedManor_DiningRoom_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

AbandonedManor_DiningRoom_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 9 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	call AbandonedManor_DiningRoom_Stain
	return


AbandonedManor_DiningRoom_EventScript_Sit::
# 16 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	lockall
# 17 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setvar VAR_TEMP_1, 0
# 18 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	delay 50
# 19 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	applymovement LOCALID_MANOR_DINER_1, AbandonedManor_DiningRoom_Movement_LookUp
# 20 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	applymovement LOCALID_MANOR_DINER_2, AbandonedManor_DiningRoom_Movement_LookUp
# 21 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	applymovement LOCALID_MANOR_DINER_3, AbandonedManor_DiningRoom_Movement_LookUp
# 22 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	applymovement LOCALID_MANOR_DINER_4, AbandonedManor_DiningRoom_Movement_LookUp
# 23 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	waitmovement 0
# 24 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	delay 70
# 25 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 26 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	removeobject LOCALID_MANOR_DINER_1
# 27 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	removeobject LOCALID_MANOR_DINER_2
# 28 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	removeobject LOCALID_MANOR_DINER_3
# 29 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	removeobject LOCALID_MANOR_DINER_4
# 30 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	call AbandonedManor_DiningRoom_Stain
# 31 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	special DrawWholeMapView
# 32 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	delay 60
# 33 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 34 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	delay 30
# 35 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	releaseall
	return


AbandonedManor_DiningRoom_EventScript_Diner::
# 39 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	goto AbandonedManor_DiningRoom_EventScript_Sit
	return


AbandonedManor_DiningRoom_Stain::
# 43 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 5, 5, METATILE_AbandonedManor_DiningRoom_Stain_0, TRUE
# 44 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 6, 5, METATILE_AbandonedManor_DiningRoom_Stain_1, TRUE
# 45 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 7, 5, METATILE_AbandonedManor_DiningRoom_Stain_2, TRUE
# 46 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 5, 6, METATILE_AbandonedManor_DiningRoom_Stain_3, TRUE
# 47 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 6, 6, METATILE_AbandonedManor_DiningRoom_Stain_4, TRUE
# 48 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 7, 6, METATILE_AbandonedManor_DiningRoom_Stain_5, TRUE
# 49 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 5, 8, 0x2B0, TRUE
# 50 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 6, 8, 0x2B1, TRUE
# 51 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	setmetatile 7, 8, 0x2B2, TRUE
	return


# 55 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
AbandonedManor_DiningRoom_Movement_LookUp:
# 56 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	face_player
# 57 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	delay_16
	step_end

AbandonedManor_DiningRoom_EventScript_Table::
# 61 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	lockall
# 62 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	goto_if_set FLAG_HIDE_MANOR_DINERS, AbandonedManor_DiningRoom_EventScript_Table_2
# 65 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	msgbox AbandonedManor_DiningRoom_EventScript_Table_Text_1, MSGBOX_DEFAULT
AbandonedManor_DiningRoom_EventScript_Table_1:
# 67 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	releaseall
	return

AbandonedManor_DiningRoom_EventScript_Table_2:
# 63 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	msgbox AbandonedManor_DiningRoom_EventScript_Table_Text_0, MSGBOX_DEFAULT
	goto AbandonedManor_DiningRoom_EventScript_Table_1


AbandonedManor_DiningRoom_EventScript_Card::
# 71 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	msgbox AbandonedManor_DiningRoom_EventScript_Card_Text_0, MSGBOX_SIGN
	return


AbandonedManor_DiningRoom_EventScript_Portrait::
# 75 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	msgbox AbandonedManor_DiningRoom_EventScript_Portrait_Text_0, MSGBOX_SIGN
	return


AbandonedManor_DiningRoom_EventScript_Table_Text_0:
# 63 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	.string "Four plates, scraped clean. The cloth's\n"
	.string "still wet.$"

AbandonedManor_DiningRoom_EventScript_Table_Text_1:
# 65 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	.string "The table's laid for supper.$"

AbandonedManor_DiningRoom_EventScript_Card_Text_0:
# 71 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	.string "A fifth place has been laid, at the end\n"
	.string "nearest the door. There's a card on the\l"
	.string "plate.\p"
	.string "“{PLAYER}”$"

AbandonedManor_DiningRoom_EventScript_Portrait_Text_0:
# 75 "data/maps/AbandonedManor_DiningRoom/scripts.pory"
	.string "A family portrait. Father, mother and\n"
	.string "daughter, and a hand on the daughter's\l"
	.string "shoulder that doesn't belong to either\l"
	.string "of them.$"
