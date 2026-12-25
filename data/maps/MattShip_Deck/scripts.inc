MattShip_Deck_MapScripts::
# 9 "data/maps/MattShip_Deck/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MattShip_Deck_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MattShip_Deck_MapScripts_MAP_SCRIPT_ON_LOAD:
# 10 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_PaintCranes
# 11 "data/maps/MattShip_Deck/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_POWER_GATE, MattShip_Deck_MapScripts_MAP_SCRIPT_ON_LOAD_2
MattShip_Deck_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 16 "data/maps/MattShip_Deck/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_POWER_DOOR, MattShip_Deck_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

MattShip_Deck_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 12 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8004, 4
# 13 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8005, TRUE
# 14 "data/maps/MattShip_Deck/scripts.pory"
	callnative MarlinCo_PaintState
	goto MattShip_Deck_MapScripts_MAP_SCRIPT_ON_LOAD_1

MattShip_Deck_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 17 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8004, 5
# 18 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8005, TRUE
# 19 "data/maps/MattShip_Deck/scripts.pory"
	callnative MarlinCo_PaintState
	return


MattShip_Deck_EventScript_PaintCranes::
# 26 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8005, TRUE
# 27 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_Crane1State
# 28 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_Crane2State
	return


MattShip_Deck_EventScript_Crane1State::
# 32 "data/maps/MattShip_Deck/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_ne MattShip_Deck_EventScript_Crane1State_1
	return

MattShip_Deck_EventScript_Crane1State_1:
# 33 "data/maps/MattShip_Deck/scripts.pory"
	copyvar VAR_0x8004, VAR_TEMP_1
# 34 "data/maps/MattShip_Deck/scripts.pory"
	subvar VAR_0x8004, 1
# 35 "data/maps/MattShip_Deck/scripts.pory"
	callnative MarlinCo_PaintState
	return


MattShip_Deck_EventScript_Crane2State::
# 40 "data/maps/MattShip_Deck/scripts.pory"
	compare VAR_TEMP_2, 0
	goto_if_ne MattShip_Deck_EventScript_Crane2State_1
	return

MattShip_Deck_EventScript_Crane2State_1:
# 41 "data/maps/MattShip_Deck/scripts.pory"
	copyvar VAR_0x8004, VAR_TEMP_2
# 42 "data/maps/MattShip_Deck/scripts.pory"
	addvar VAR_0x8004, 1
# 43 "data/maps/MattShip_Deck/scripts.pory"
	callnative MarlinCo_PaintState
	return


MattShip_Deck_EventScript_Crane1::
# 48 "data/maps/MattShip_Deck/scripts.pory"
	lockall
# 49 "data/maps/MattShip_Deck/scripts.pory"
	msgbox MattShip_Deck_EventScript_Crane1_Text_0, MSGBOX_YESNO
# 50 "data/maps/MattShip_Deck/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq MattShip_Deck_EventScript_Crane1_2
MattShip_Deck_EventScript_Crane1_1:
# 64 "data/maps/MattShip_Deck/scripts.pory"
	closemessage
# 65 "data/maps/MattShip_Deck/scripts.pory"
	releaseall
	return

MattShip_Deck_EventScript_Crane1_2:
# 51 "data/maps/MattShip_Deck/scripts.pory"
	closemessage
# 52 "data/maps/MattShip_Deck/scripts.pory"
	playse SE_SWITCH
# 53 "data/maps/MattShip_Deck/scripts.pory"
	waitse
# 54 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8005, FALSE
# 55 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_Crane1State
# 56 "data/maps/MattShip_Deck/scripts.pory"
	addvar VAR_TEMP_1, 1
# 57 "data/maps/MattShip_Deck/scripts.pory"
	compare VAR_TEMP_1, 3
	goto_if_ge MattShip_Deck_EventScript_Crane1_5
MattShip_Deck_EventScript_Crane1_4:
# 60 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8005, TRUE
# 61 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_Crane1State
# 62 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_CraneMoved
	goto MattShip_Deck_EventScript_Crane1_1

MattShip_Deck_EventScript_Crane1_5:
# 58 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_TEMP_1, 0
	goto MattShip_Deck_EventScript_Crane1_4


MattShip_Deck_EventScript_Crane2::
# 69 "data/maps/MattShip_Deck/scripts.pory"
	lockall
# 70 "data/maps/MattShip_Deck/scripts.pory"
	msgbox MattShip_Deck_EventScript_Crane1_Text_0, MSGBOX_YESNO
# 71 "data/maps/MattShip_Deck/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq MattShip_Deck_EventScript_Crane2_2
MattShip_Deck_EventScript_Crane2_1:
# 85 "data/maps/MattShip_Deck/scripts.pory"
	closemessage
# 86 "data/maps/MattShip_Deck/scripts.pory"
	releaseall
	return

MattShip_Deck_EventScript_Crane2_2:
# 72 "data/maps/MattShip_Deck/scripts.pory"
	closemessage
# 73 "data/maps/MattShip_Deck/scripts.pory"
	playse SE_SWITCH
# 74 "data/maps/MattShip_Deck/scripts.pory"
	waitse
# 75 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8005, FALSE
# 76 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_Crane2State
# 77 "data/maps/MattShip_Deck/scripts.pory"
	addvar VAR_TEMP_2, 1
# 78 "data/maps/MattShip_Deck/scripts.pory"
	compare VAR_TEMP_2, 3
	goto_if_ge MattShip_Deck_EventScript_Crane2_5
MattShip_Deck_EventScript_Crane2_4:
# 81 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_0x8005, TRUE
# 82 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_Crane2State
# 83 "data/maps/MattShip_Deck/scripts.pory"
	call MattShip_Deck_EventScript_CraneMoved
	goto MattShip_Deck_EventScript_Crane2_1

MattShip_Deck_EventScript_Crane2_5:
# 79 "data/maps/MattShip_Deck/scripts.pory"
	setvar VAR_TEMP_2, 0
	goto MattShip_Deck_EventScript_Crane2_4


MattShip_Deck_EventScript_CraneMoved::
# 90 "data/maps/MattShip_Deck/scripts.pory"
	special DrawWholeMapView
# 91 "data/maps/MattShip_Deck/scripts.pory"
	playse SE_BANG
# 92 "data/maps/MattShip_Deck/scripts.pory"
	waitse
# 93 "data/maps/MattShip_Deck/scripts.pory"
	msgbox MattShip_Deck_EventScript_CraneMoved_Text_0, MSGBOX_DEFAULT
	return


MattShip_Deck_EventScript_Gate::
# 97 "data/maps/MattShip_Deck/scripts.pory"
	goto_if_unset FLAG_MATT_SHIP_POWER_GATE, MattShip_Deck_EventScript_Gate_1
	return

MattShip_Deck_EventScript_Gate_1:
# 98 "data/maps/MattShip_Deck/scripts.pory"
	msgbox MattShip_Deck_EventScript_Gate_Text_0, MSGBOX_SIGN
	return


MattShip_Deck_EventScript_TowerDoor::
# 103 "data/maps/MattShip_Deck/scripts.pory"
	goto_if_unset FLAG_MATT_SHIP_POWER_DOOR, MattShip_Deck_EventScript_TowerDoor_1
	return

MattShip_Deck_EventScript_TowerDoor_1:
# 104 "data/maps/MattShip_Deck/scripts.pory"
	msgbox MattShip_Deck_EventScript_TowerDoor_Text_0, MSGBOX_SIGN
	return


MattShip_Deck_EventScript_CraneHand::
# 109 "data/maps/MattShip_Deck/scripts.pory"
	msgbox MattShip_Deck_EventScript_CraneHand_Text_0, MSGBOX_NPC
	return


MattShip_Deck_EventScript_WatchGrunt::
# 113 "data/maps/MattShip_Deck/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_8, MattShip_Deck_EventScript_WatchGrunt_Text_0, MattShip_Deck_EventScript_WatchGrunt_Text_1
# 114 "data/maps/MattShip_Deck/scripts.pory"
	msgbox MattShip_Deck_EventScript_WatchGrunt_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_Deck_EventScript_StacksGrunt::
# 118 "data/maps/MattShip_Deck/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_9, MattShip_Deck_EventScript_StacksGrunt_Text_0, MattShip_Deck_EventScript_StacksGrunt_Text_1
# 119 "data/maps/MattShip_Deck/scripts.pory"
	msgbox MattShip_Deck_EventScript_StacksGrunt_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_Deck_EventScript_Crane1_Text_0:
# 49 "data/maps/MattShip_Deck/scripts.pory"
	.string "It's the crane's controls. Move its\n"
	.string "container to the next yellow mark?$"

MattShip_Deck_EventScript_CraneMoved_Text_0:
# 93 "data/maps/MattShip_Deck/scripts.pory"
	.string "The crane runs its trolley along the\n"
	.string "beam and sets the container down.$"

MattShip_Deck_EventScript_Gate_Text_0:
# 98 "data/maps/MattShip_Deck/scripts.pory"
	.string "The gate is locked. Its lock runs on the\n"
	.string "ship's power, and there isn't any.$"

MattShip_Deck_EventScript_TowerDoor_Text_0:
# 104 "data/maps/MattShip_Deck/scripts.pory"
	.string "It's the door into the tower. It has no\n"
	.string "power, so it won't open.$"

MattShip_Deck_EventScript_CraneHand_Text_0:
# 109 "data/maps/MattShip_Deck/scripts.pory"
	.string "The cranes only stop where the deck's\n"
	.string "painted yellow.$"

MattShip_Deck_EventScript_WatchGrunt_Text_0:
# 113 "data/maps/MattShip_Deck/scripts.pory"
	.string "Nobody comes up that ladder! I'm\n"
	.string "supposed to be on watch!$"

MattShip_Deck_EventScript_WatchGrunt_Text_1:
# 113 "data/maps/MattShip_Deck/scripts.pory"
	.string "I was watching. I just wasn't very good\n"
	.string "at it.$"

MattShip_Deck_EventScript_WatchGrunt_Text_2:
# 114 "data/maps/MattShip_Deck/scripts.pory"
	.string "The boss is up on the bridge.\p"
	.string "The tower's door has had no power since\n"
	.string "the engines went cold.$"

MattShip_Deck_EventScript_StacksGrunt_Text_0:
# 118 "data/maps/MattShip_Deck/scripts.pory"
	.string "You climbed all the way up here? Then\n"
	.string "you can climb back down!$"

MattShip_Deck_EventScript_StacksGrunt_Text_1:
# 118 "data/maps/MattShip_Deck/scripts.pory"
	.string "It's a long way down, and I'm the one\n"
	.string "going.$"

MattShip_Deck_EventScript_StacksGrunt_Text_2:
# 119 "data/maps/MattShip_Deck/scripts.pory"
	.string "The forward hatch goes down into the\n"
	.string "hold.\p"
	.string "It's full of water, and none of it's ours.$"
