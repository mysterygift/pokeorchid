MattShip_Passage_MapScripts::
# 6 "data/maps/MattShip_Passage/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MattShip_Passage_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MattShip_Passage_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/MattShip_Passage/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_POWER_SHUTTER, MattShip_Passage_MapScripts_MAP_SCRIPT_ON_LOAD_2
MattShip_Passage_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 12 "data/maps/MattShip_Passage/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_POWER_DOOR, MattShip_Passage_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

MattShip_Passage_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 8 "data/maps/MattShip_Passage/scripts.pory"
	setvar VAR_0x8004, 16
# 9 "data/maps/MattShip_Passage/scripts.pory"
	setvar VAR_0x8005, 2
# 10 "data/maps/MattShip_Passage/scripts.pory"
	callnative MarlinCo_OpenSquare
	goto MattShip_Passage_MapScripts_MAP_SCRIPT_ON_LOAD_1

MattShip_Passage_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 13 "data/maps/MattShip_Passage/scripts.pory"
	setvar VAR_0x8004, 1
# 14 "data/maps/MattShip_Passage/scripts.pory"
	setvar VAR_0x8005, 11
# 15 "data/maps/MattShip_Passage/scripts.pory"
	callnative MarlinCo_OpenSquare
	return


MattShip_Passage_EventScript_StairsDown::
# 21 "data/maps/MattShip_Passage/scripts.pory"
	goto_if_unset FLAG_MATT_SHIP_POWER_SHUTTER, MattShip_Passage_EventScript_StairsDown_1
	return

MattShip_Passage_EventScript_StairsDown_1:
# 22 "data/maps/MattShip_Passage/scripts.pory"
	msgbox MattShip_Passage_EventScript_StairsDown_Text_0, MSGBOX_SIGN
	return


MattShip_Passage_EventScript_TowerDoor::
# 27 "data/maps/MattShip_Passage/scripts.pory"
	goto_if_unset FLAG_MATT_SHIP_POWER_DOOR, MattShip_Passage_EventScript_TowerDoor_1
	return

MattShip_Passage_EventScript_TowerDoor_1:
# 28 "data/maps/MattShip_Passage/scripts.pory"
	msgbox MattShip_Passage_EventScript_TowerDoor_Text_0, MSGBOX_SIGN
	return


MattShip_Passage_EventScript_Grunt1::
# 33 "data/maps/MattShip_Passage/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_4, MattShip_Passage_EventScript_Grunt1_Text_0, MattShip_Passage_EventScript_Grunt1_Text_1
# 34 "data/maps/MattShip_Passage/scripts.pory"
	msgbox MattShip_Passage_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_Passage_EventScript_Grunt2::
# 38 "data/maps/MattShip_Passage/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_5, MattShip_Passage_EventScript_Grunt2_Text_0, MattShip_Passage_EventScript_Grunt2_Text_1
# 39 "data/maps/MattShip_Passage/scripts.pory"
	msgbox MattShip_Passage_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_Passage_EventScript_Packer::
# 43 "data/maps/MattShip_Passage/scripts.pory"
	msgbox MattShip_Passage_EventScript_Packer_Text_0, MSGBOX_NPC
	return


MattShip_Passage_EventScript_StairsDown_Text_0:
# 22 "data/maps/MattShip_Passage/scripts.pory"
	.string "The stairs go down to a steel shutter.\n"
	.string "It's shut.$"

MattShip_Passage_EventScript_TowerDoor_Text_0:
# 28 "data/maps/MattShip_Passage/scripts.pory"
	.string "The stairs go up to the door onto the\n"
	.string "deck. It has no power, so it won't open.$"

MattShip_Passage_EventScript_Grunt1_Text_0:
# 33 "data/maps/MattShip_Passage/scripts.pory"
	.string "We're clearing out tonight. You're not\n"
	.string "taking anything!$"

MattShip_Passage_EventScript_Grunt1_Text_1:
# 33 "data/maps/MattShip_Passage/scripts.pory"
	.string "Take what you like. None of it's mine.$"

MattShip_Passage_EventScript_Grunt1_Text_2:
# 34 "data/maps/MattShip_Passage/scripts.pory"
	.string "The first mate never locks his cabin. He\n"
	.string "never leaves anything in it, either.$"

MattShip_Passage_EventScript_Grunt2_Text_0:
# 38 "data/maps/MattShip_Passage/scripts.pory"
	.string "Who let you up here? The tower's for\n"
	.string "crew only!$"

MattShip_Passage_EventScript_Grunt2_Text_1:
# 38 "data/maps/MattShip_Passage/scripts.pory"
	.string "I'm only crew because the pay's good.$"

MattShip_Passage_EventScript_Grunt2_Text_2:
# 39 "data/maps/MattShip_Passage/scripts.pory"
	.string "The canteen's through the last door.\n"
	.string "The cook isn't one of us.$"

MattShip_Passage_EventScript_Packer_Text_0:
# 43 "data/maps/MattShip_Passage/scripts.pory"
	.string "I'm putting everything into bags. Matt\n"
	.string "wants us gone before the police come.$"
