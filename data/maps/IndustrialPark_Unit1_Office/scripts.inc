IndustrialPark_Unit1_Office_MapScripts::
# 6 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, IndustrialPark_Unit1_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

IndustrialPark_Unit1_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	setflag FLAG_MARLIN_OFFICE_REACHED
	return


IndustrialPark_Unit1_Office_EventScript_Foreman::
# 12 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	trainerbattle_single TRAINER_MARLIN_FOREMAN, IndustrialPark_Unit1_Office_EventScript_Foreman_Text_0, IndustrialPark_Unit1_Office_EventScript_Foreman_Text_1
# 13 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Foreman_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit1_Office_EventScript_Papers::
# 17 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	lockall
# 18 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	checktrainerflag TRAINER_MARLIN_FOREMAN
	goto_if 0, IndustrialPark_Unit1_Office_EventScript_Papers_2
# 20 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	goto_if_set FLAG_MARLIN_SHIP_PAPERS, IndustrialPark_Unit1_Office_EventScript_Papers_3
# 23 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Papers_Text_1, MSGBOX_DEFAULT
# 24 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 25 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Papers_Text_2, MSGBOX_DEFAULT
# 26 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	waitfanfare
# 27 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	setflag FLAG_MARLIN_SHIP_PAPERS
IndustrialPark_Unit1_Office_EventScript_Papers_1:
# 29 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	releaseall
	return

IndustrialPark_Unit1_Office_EventScript_Papers_2:
# 19 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Papers_Text_0, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Papers_1

IndustrialPark_Unit1_Office_EventScript_Papers_3:
# 21 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Papers_Text_1, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Papers_1


IndustrialPark_Unit1_Office_EventScript_Switch::
# 33 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	lockall
# 34 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	goto_if_set FLAG_MARLIN_FRONT_OPEN, IndustrialPark_Unit1_Office_EventScript_Switch_2
# 37 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Switch_Text_1, MSGBOX_YESNO
# 38 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq IndustrialPark_Unit1_Office_EventScript_Switch_5
IndustrialPark_Unit1_Office_EventScript_Switch_1:
# 47 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	closemessage
# 48 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	releaseall
	return

IndustrialPark_Unit1_Office_EventScript_Switch_2:
# 35 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Switch_Text_0, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Switch_1

IndustrialPark_Unit1_Office_EventScript_Switch_5:
# 39 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	closemessage
# 40 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	playse SE_SWITCH
# 41 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	waitse
# 42 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	setflag FLAG_MARLIN_FRONT_OPEN
# 43 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	playse SE_DOOR
# 44 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Switch_Text_2, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Switch_1


IndustrialPark_Unit1_Office_EventScript_Foreman_Text_0:
# 12 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "You got through every unit? Then I'd\n"
	.string "better finish packing these papers\l"
	.string "quickly.$"

IndustrialPark_Unit1_Office_EventScript_Foreman_Text_1:
# 12 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "That's it. I'm not paid enough for this.$"

IndustrialPark_Unit1_Office_EventScript_Foreman_Text_2:
# 13 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "Take the papers, then. I'm done with\n"
	.string "Marlin Co., and I'm done with Matt.$"

IndustrialPark_Unit1_Office_EventScript_Papers_Text_0:
# 19 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "The foreman slaps a hand down on the\n"
	.string "papers before you can read them.$"

IndustrialPark_Unit1_Office_EventScript_Papers_Text_1:
# 21 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "They're a ship's papers. The ship is\n"
	.string "anchored off Wavebreak Town, and Matt\l"
	.string "signed for it.$"

IndustrialPark_Unit1_Office_EventScript_Papers_Text_2:
# 25 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "{PLAYER} took the ship's papers.$"

IndustrialPark_Unit1_Office_EventScript_Switch_Text_0:
# 35 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "It's the switch for the front shutter.\n"
	.string "The shutter is up.$"

IndustrialPark_Unit1_Office_EventScript_Switch_Text_1:
# 37 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "It's the switch for the front shutter.\n"
	.string "Press it?$"

IndustrialPark_Unit1_Office_EventScript_Switch_Text_2:
# 44 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "Down below, the front shutter rolls up\n"
	.string "onto the park.$"
