IndustrialPark_Unit1_Office_MapScripts::
# 7 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, IndustrialPark_Unit1_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

IndustrialPark_Unit1_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	setflag FLAG_MARLIN_OFFICE_REACHED
	return


IndustrialPark_Unit1_Office_EventScript_Foreman::
# 13 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	trainerbattle_single TRAINER_MARLIN_FOREMAN, IndustrialPark_Unit1_Office_EventScript_Foreman_Text_0, IndustrialPark_Unit1_Office_EventScript_Foreman_Text_1
# 14 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Foreman_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit1_Office_EventScript_Papers::
# 18 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	lockall
# 19 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	checktrainerflag TRAINER_MARLIN_FOREMAN
	goto_if 0, IndustrialPark_Unit1_Office_EventScript_Papers_2
# 21 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	goto_if_set FLAG_MARLIN_SHIP_PAPERS, IndustrialPark_Unit1_Office_EventScript_Papers_3
# 24 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Papers_Text_1, MSGBOX_DEFAULT
# 25 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 26 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Papers_Text_2, MSGBOX_DEFAULT
# 27 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	waitfanfare
# 28 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	setflag FLAG_MARLIN_SHIP_PAPERS
IndustrialPark_Unit1_Office_EventScript_Papers_1:
# 30 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	releaseall
	return

IndustrialPark_Unit1_Office_EventScript_Papers_2:
# 20 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Papers_Text_0, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Papers_1

IndustrialPark_Unit1_Office_EventScript_Papers_3:
# 22 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Papers_Text_1, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Papers_1


IndustrialPark_Unit1_Office_EventScript_Switch::
# 34 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	lockall
# 35 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	goto_if_set FLAG_MARLIN_FRONT_OPEN, IndustrialPark_Unit1_Office_EventScript_Switch_2
# 38 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Switch_Text_1, MSGBOX_YESNO
# 39 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq IndustrialPark_Unit1_Office_EventScript_Switch_5
IndustrialPark_Unit1_Office_EventScript_Switch_1:
# 48 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	closemessage
# 49 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	releaseall
	return

IndustrialPark_Unit1_Office_EventScript_Switch_2:
# 36 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Switch_Text_0, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Switch_1

IndustrialPark_Unit1_Office_EventScript_Switch_5:
# 40 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	closemessage
# 41 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	playse SE_SWITCH
# 42 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	waitse
# 43 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	setflag FLAG_MARLIN_FRONT_OPEN
# 44 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	playse SE_DOOR
# 45 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Switch_Text_2, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Switch_1


IndustrialPark_Unit1_Office_EventScript_Files::
# 54 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	lockall
# 55 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	checktrainerflag TRAINER_MARLIN_FOREMAN
	goto_if 0, IndustrialPark_Unit1_Office_EventScript_Files_2
# 57 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	compare VAR_PAK_STORY, PAK_STORY_STAMP
	goto_if_ge IndustrialPark_Unit1_Office_EventScript_Files_3
# 60 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Files_Text_2, MSGBOX_DEFAULT
IndustrialPark_Unit1_Office_EventScript_Files_1:
# 62 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	releaseall
	return

IndustrialPark_Unit1_Office_EventScript_Files_2:
# 56 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Files_Text_0, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Files_1

IndustrialPark_Unit1_Office_EventScript_Files_3:
# 58 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	msgbox IndustrialPark_Unit1_Office_EventScript_Files_Text_1, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_Office_EventScript_Files_1


IndustrialPark_Unit1_Office_EventScript_Foreman_Text_0:
# 13 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "You got through every unit? Then I'd\n"
	.string "better finish packing these papers\l"
	.string "quickly.$"

IndustrialPark_Unit1_Office_EventScript_Foreman_Text_1:
# 13 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "That's it. I'm not paid enough for this.$"

IndustrialPark_Unit1_Office_EventScript_Foreman_Text_2:
# 14 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "Take the papers, then. I'm done with\n"
	.string "Marlin Co., and I'm done with Matt.$"

IndustrialPark_Unit1_Office_EventScript_Papers_Text_0:
# 20 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "The foreman slaps a hand down on the\n"
	.string "papers before you can read them.$"

IndustrialPark_Unit1_Office_EventScript_Papers_Text_1:
# 22 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "They're a ship's papers. The ship is\n"
	.string "anchored off Wavebreak Town, and Matt\l"
	.string "signed for it.$"

IndustrialPark_Unit1_Office_EventScript_Papers_Text_2:
# 26 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "{PLAYER} took the ship's papers.$"

IndustrialPark_Unit1_Office_EventScript_Switch_Text_0:
# 36 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "It's the switch for the front shutter.\n"
	.string "The shutter is up.$"

IndustrialPark_Unit1_Office_EventScript_Switch_Text_1:
# 38 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "It's the switch for the front shutter.\n"
	.string "Press it?$"

IndustrialPark_Unit1_Office_EventScript_Switch_Text_2:
# 45 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "Down below, the front shutter rolls up\n"
	.string "onto the park.$"

IndustrialPark_Unit1_Office_EventScript_Files_Text_0:
# 56 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "The filing cabinets. The foreman is\n"
	.string "watching you, so you'd better not.$"

IndustrialPark_Unit1_Office_EventScript_Files_Text_1:
# 58 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "A loan agreement from the Tosa\n"
	.string "Mercantile Bank. Marlin Co. borrowed\l"
	.string "enough for four warehouses and a ship.\p"
	.string "In the corner there's a tiny abacus.\n"
	.string "Tycoon Pak lent Team Torrent the money\l"
	.string "for all of this.$"

IndustrialPark_Unit1_Office_EventScript_Files_Text_2:
# 60 "data/maps/IndustrialPark_Unit1_Office/scripts.pory"
	.string "Invoices, delivery notes, and a loan\n"
	.string "agreement from the Tosa Mercantile\l"
	.string "Bank. Marlin Co. borrowed enough for\l"
	.string "four warehouses and a ship.\p"
	.string "It was approved in a hurry. There's no\n"
	.string "signature, only a stamp: a tiny abacus.$"
