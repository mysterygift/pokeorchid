JuranCasino_Machines_MapScripts::
# 6 "data/maps/JuranCasino_Machines/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/JuranCasino_Machines/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_LOAD
# 18 "data/maps/JuranCasino_Machines/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/JuranCasino_Machines/scripts.pory"
	call JuranCasino_EventScript_SetPeople
# 8 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_MACHINES
	goto_if_lt JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 9 "data/maps/JuranCasino_Machines/scripts.pory"
	callnative JuranCasino_RigMachines
	return

JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_LOAD:
# 13 "data/maps/JuranCasino_Machines/scripts.pory"
	callnative JuranCasino_GetState
# 14 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_MACHINES
	goto_if_ge JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 15 "data/maps/JuranCasino_Machines/scripts.pory"
	call JuranCasino_Machines_EventScript_OpenDoors
	return

JuranCasino_Machines_MapScripts_MAP_SCRIPT_ON_RESUME:
# 19 "data/maps/JuranCasino_Machines/scripts.pory"
	setstepcallback STEP_CB_RIGGED_MACHINES
	return


JuranCasino_Machines_EventScript_OpenDoors:
# 24 "data/maps/JuranCasino_Machines/scripts.pory"
	setmetatile 13, 0, METATILE_JuranCasino_MachinesDoor_TopLeft, TRUE
# 25 "data/maps/JuranCasino_Machines/scripts.pory"
	setmetatile 14, 0, METATILE_JuranCasino_MachinesDoor_TopRight, TRUE
# 26 "data/maps/JuranCasino_Machines/scripts.pory"
	setmetatile 13, 1, METATILE_JuranCasino_MachinesDoor_Left, FALSE
# 27 "data/maps/JuranCasino_Machines/scripts.pory"
	setmetatile 14, 1, METATILE_JuranCasino_MachinesDoor_Right, FALSE
	return


JuranCasino_Machines_EventScript_Machine::
# 32 "data/maps/JuranCasino_Machines/scripts.pory"
	lockall
# 33 "data/maps/JuranCasino_Machines/scripts.pory"
	callnative JuranCasino_GetMachine
# 34 "data/maps/JuranCasino_Machines/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 35 "data/maps/JuranCasino_Machines/scripts.pory"
	callnative JuranCasino_GetState
# 36 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_Machines_EventScript_Machine_2
# 41 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_MACHINES
	goto_if_ge JuranCasino_Machines_EventScript_Machine_5
# 46 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_0x8009, CASINO_MACHINE_OFF_1
	goto_if_eq JuranCasino_Machines_EventScript_Machine_8
# 46 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_0x8009, CASINO_MACHINE_OFF_2
	goto_if_eq JuranCasino_Machines_EventScript_Machine_8
# 51 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Machine_Text_3, MSGBOX_YESNO
# 52 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq JuranCasino_Machines_EventScript_Machine_13
# 57 "data/maps/JuranCasino_Machines/scripts.pory"
	closemessage
# 58 "data/maps/JuranCasino_Machines/scripts.pory"
	playse SE_PIN
# 59 "data/maps/JuranCasino_Machines/scripts.pory"
	delay 40
# 60 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_0x8009, VAR_TEMP_1
	goto_if_eq JuranCasino_Machines_EventScript_Machine_16
# 68 "data/maps/JuranCasino_Machines/scripts.pory"
	playse SE_FAILURE
# 69 "data/maps/JuranCasino_Machines/scripts.pory"
	callnative JuranCasino_RigMachines
# 70 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Machine_Text_5
JuranCasino_Machines_EventScript_Machine_15:
# 72 "data/maps/JuranCasino_Machines/scripts.pory"
	releaseall
	end

JuranCasino_Machines_EventScript_Machine_2:
# 37 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Machine_Text_0
# 38 "data/maps/JuranCasino_Machines/scripts.pory"
	releaseall
	end

JuranCasino_Machines_EventScript_Machine_5:
# 42 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Machine_Text_1
# 43 "data/maps/JuranCasino_Machines/scripts.pory"
	releaseall
	end

JuranCasino_Machines_EventScript_Machine_8:
# 47 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Machine_Text_2
# 48 "data/maps/JuranCasino_Machines/scripts.pory"
	releaseall
	end

JuranCasino_Machines_EventScript_Machine_13:
# 53 "data/maps/JuranCasino_Machines/scripts.pory"
	closemessage
# 54 "data/maps/JuranCasino_Machines/scripts.pory"
	releaseall
	end

JuranCasino_Machines_EventScript_Machine_16:
# 61 "data/maps/JuranCasino_Machines/scripts.pory"
	playse SE_UNLOCK
# 62 "data/maps/JuranCasino_Machines/scripts.pory"
	call JuranCasino_Machines_EventScript_OpenDoors
# 63 "data/maps/JuranCasino_Machines/scripts.pory"
	special DrawWholeMapView
# 64 "data/maps/JuranCasino_Machines/scripts.pory"
	setvar VAR_0x8004, JURAN_CASINO_MACHINES
# 65 "data/maps/JuranCasino_Machines/scripts.pory"
	callnative JuranCasino_SetState
# 66 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Machine_Text_4
	goto JuranCasino_Machines_EventScript_Machine_15


JuranCasino_Machines_EventScript_Doors::
# 77 "data/maps/JuranCasino_Machines/scripts.pory"
	callnative JuranCasino_GetState
# 78 "data/maps/JuranCasino_Machines/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_MACHINES
	goto_if_lt JuranCasino_Machines_EventScript_Doors_2
JuranCasino_Machines_EventScript_Doors_1:
	end

JuranCasino_Machines_EventScript_Doors_2:
# 79 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Doors_Text_0, MSGBOX_SIGN
	goto JuranCasino_Machines_EventScript_Doors_1


JuranCasino_Machines_EventScript_Grunt1::
# 85 "data/maps/JuranCasino_Machines/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_MACHINES_GRUNT_1, JuranCasino_Machines_Text_Grunt1Intro, JuranCasino_Machines_Text_Grunt1Defeat
# 86 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Grunt1_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_Machines_EventScript_Suit::
# 93 "data/maps/JuranCasino_Machines/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_MACHINES_SUIT, JuranCasino_Machines_Text_SuitIntro, JuranCasino_Machines_Text_SuitDefeat
# 94 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Suit_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_Machines_EventScript_Grunt2::
# 101 "data/maps/JuranCasino_Machines/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_MACHINES_GRUNT_2, JuranCasino_Machines_Text_Grunt2Intro, JuranCasino_Machines_Text_Grunt2Defeat
# 102 "data/maps/JuranCasino_Machines/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, JuranCasino_Machines_EventScript_Grunt2_1
# 105 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Grunt2_Text_1, MSGBOX_AUTOCLOSE
	return

JuranCasino_Machines_EventScript_Grunt2_1:
# 103 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Grunt2_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_Machines_EventScript_Engineer::
# 115 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Engineer_Text_0, MSGBOX_NPC
	return


JuranCasino_Machines_EventScript_Attendant::
# 119 "data/maps/JuranCasino_Machines/scripts.pory"
	msgbox JuranCasino_Machines_EventScript_Attendant_Text_0, MSGBOX_NPC
	return


JuranCasino_Machines_EventScript_Machine_Text_0:
# 37 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "“Evidence. Do not play.”\n"
	.string "These are the crooked ones.$"

JuranCasino_Machines_EventScript_Machine_Text_1:
# 42 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "The machines have all stopped winning.\n"
	.string "They've nothing left to hide.$"

JuranCasino_Machines_EventScript_Machine_Text_2:
# 47 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "This one's switched off.$"

JuranCasino_Machines_EventScript_Machine_Text_3:
# 51 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "The reels are spinning by themselves.\p"
	.string "Is this the machine that never loses?\n"
	.string "Pull its lever?$"

JuranCasino_Machines_EventScript_Machine_Text_4:
# 66 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "Three sevens! And behind you,\n"
	.string "something heavy slides back.\p"
	.string "The red doors are unlocked!$"

JuranCasino_Machines_EventScript_Machine_Text_5:
# 70 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "Nothing. That one loses now and then.\p"
	.string "There's a click under the floor. The\n"
	.string "lock's been wired to a different\l"
	.string "machine!$"

JuranCasino_Machines_EventScript_Doors_Text_0:
# 79 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "They're locked, and there's no keyhole.\n"
	.string "A cable runs from the frame to the slot\l"
	.string "machines.\p"
	.string "There's a note taped up for the staff.\p"
	.string "“Wired to the machine that NEVER loses.\n"
	.string "Watch them a few spins if you forget\l"
	.string "which. Pull the wrong lever, and it\l"
	.string "moves!”$"

JuranCasino_Machines_EventScript_Grunt1_Text_0:
# 86 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "They pay out when he says so. All\n"
	.string "except one. That one can't help itself.$"

JuranCasino_Machines_EventScript_Suit_Text_0:
# 94 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "From this aisle you can see all sixteen.\n"
	.string "Four spins is all it takes, if you keep\l"
	.string "your eyes open.$"

JuranCasino_Machines_EventScript_Grunt2_Text_0:
# 103 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "I had a uniform and no team. He had a\n"
	.string "team and no uniforms. It made sense at\l"
	.string "the time.$"

JuranCasino_Machines_EventScript_Grunt2_Text_1:
# 105 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "You beat me, but you can't beat the\n"
	.string "doors. I can't either. I've been stuck\l"
	.string "on this side since lunch.$"

JuranCasino_Machines_EventScript_Engineer_Text_0:
# 115 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "I'm taking the cables out. Thirty metres\n"
	.string "of them, all to make sure nobody got\l"
	.string "lucky.$"

JuranCasino_Machines_EventScript_Attendant_Text_0:
# 119 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "We let people look round back here now.\n"
	.string "The police wanted the machines kept,\l"
	.string "and the guests want their photo taken\l"
	.string "with them.$"

JuranCasino_Machines_Text_Grunt1Intro::
# 89 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "Hey! Nobody plays these. They play\n"
	.string "themselves!$"

JuranCasino_Machines_Text_Grunt1Defeat::
# 90 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "And I had such a good run going.$"

JuranCasino_Machines_Text_SuitIntro::
# 97 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "The house always wins. Allow me to\n"
	.string "demonstrate.$"

JuranCasino_Machines_Text_SuitDefeat::
# 98 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "Always, I said. Not every time.$"

JuranCasino_Machines_Text_Grunt2Intro::
# 109 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "Nobody gets through these doors. I'm\n"
	.string "standing right in front of them!$"

JuranCasino_Machines_Text_Grunt2Defeat::
# 110 "data/maps/JuranCasino_Machines/scripts.pory"
	.string "All right, next to them.$"
