JuranCasino_Office_MapScripts::
# 5 "data/maps/JuranCasino_Office/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 17 "data/maps/JuranCasino_Office/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/JuranCasino_Office/scripts.pory"
	call JuranCasino_EventScript_SetPeople
# 8 "data/maps/JuranCasino_Office/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_lt JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/JuranCasino_Office/scripts.pory"
	setflag FLAG_TEMP_2
# 12 "data/maps/JuranCasino_Office/scripts.pory"
	goto_if_unset FLAG_JURAN_CASINO_CHOI_LEFT, JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	return

JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 9 "data/maps/JuranCasino_Office/scripts.pory"
	clearflag FLAG_TEMP_1
	goto JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 13 "data/maps/JuranCasino_Office/scripts.pory"
	clearflag FLAG_TEMP_2
# 14 "data/maps/JuranCasino_Office/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 12 "data/maps/JuranCasino_Office/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_lt JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

JuranCasino_Office_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 18 "data/maps/JuranCasino_Office/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, JuranCasino_Office_EventScript_ChoiLeaves
	.2byte 0


JuranCasino_Office_EventScript_ChoiLeaves::
# 23 "data/maps/JuranCasino_Office/scripts.pory"
	lockall
# 24 "data/maps/JuranCasino_Office/scripts.pory"
	setvar VAR_TEMP_1, 0
# 25 "data/maps/JuranCasino_Office/scripts.pory"
	delay 20
# 26 "data/maps/JuranCasino_Office/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_TYCOON_CHOI
# 27 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_ChoiLeaves_Text_0
# 28 "data/maps/JuranCasino_Office/scripts.pory"
	closemessage
# 29 "data/maps/JuranCasino_Office/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_CHOI, JuranCasino_Office_EventScript_ChoiLeaves_Movement_0
# 30 "data/maps/JuranCasino_Office/scripts.pory"
	waitmovement 0
# 31 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_ChoiLeaves_Text_1
# 32 "data/maps/JuranCasino_Office/scripts.pory"
	closemessage
# 33 "data/maps/JuranCasino_Office/scripts.pory"
	applymovement LOCALID_JURAN_CASINO_CHOI, JuranCasino_Office_EventScript_ChoiLeaves_Movement_1
# 34 "data/maps/JuranCasino_Office/scripts.pory"
	waitmovement 0
# 35 "data/maps/JuranCasino_Office/scripts.pory"
	playse SE_EXIT
# 36 "data/maps/JuranCasino_Office/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_CHOI
# 37 "data/maps/JuranCasino_Office/scripts.pory"
	setflag FLAG_JURAN_CASINO_CHOI_LEFT
# 38 "data/maps/JuranCasino_Office/scripts.pory"
	releaseall
	end


JuranCasino_Office_EventScript_Desk::
# 44 "data/maps/JuranCasino_Office/scripts.pory"
	lockall
# 45 "data/maps/JuranCasino_Office/scripts.pory"
	callnative JuranCasino_GetState
# 46 "data/maps/JuranCasino_Office/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_Office_EventScript_Desk_2
JuranCasino_Office_EventScript_Desk_1:
# 50 "data/maps/JuranCasino_Office/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_ge JuranCasino_Office_EventScript_Desk_5
# 55 "data/maps/JuranCasino_Office/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8005
# 56 "data/maps/JuranCasino_Office/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_JURAN_CASINO_LEE
# 57 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_1
# 58 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_2
# 59 "data/maps/JuranCasino_Office/scripts.pory"
	switch VAR_0x8009
# 60 "data/maps/JuranCasino_Office/scripts.pory"
	case ALLOTMENT_CONTRACT_SIGNED, JuranCasino_Office_EventScript_Desk_9
# 62 "data/maps/JuranCasino_Office/scripts.pory"
	case ALLOTMENT_CONTRACT_ENDED, JuranCasino_Office_EventScript_Desk_10
# 65 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_5
JuranCasino_Office_EventScript_Desk_7:
# 67 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_6
# 68 "data/maps/JuranCasino_Office/scripts.pory"
	trainerbattle_no_intro TRAINER_JURAN_CASINO_LEE, JuranCasino_Office_Text_TycoonDefeat
# 69 "data/maps/JuranCasino_Office/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_JURAN_CASINO_LEE
# 70 "data/maps/JuranCasino_Office/scripts.pory"
	switch VAR_0x8009
# 71 "data/maps/JuranCasino_Office/scripts.pory"
	case ALLOTMENT_CONTRACT_SIGNED, JuranCasino_Office_EventScript_Desk_14
# 73 "data/maps/JuranCasino_Office/scripts.pory"
	case ALLOTMENT_CONTRACT_ENDED, JuranCasino_Office_EventScript_Desk_15
# 76 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_9
JuranCasino_Office_EventScript_Desk_12:
# 78 "data/maps/JuranCasino_Office/scripts.pory"
	closemessage
# 79 "data/maps/JuranCasino_Office/scripts.pory"
	playse SE_DOOR
# 80 "data/maps/JuranCasino_Office/scripts.pory"
	delay 40
# 81 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_10
# 82 "data/maps/JuranCasino_Office/scripts.pory"
	closemessage
# 83 "data/maps/JuranCasino_Office/scripts.pory"
	fadescreen FADE_TO_BLACK
# 84 "data/maps/JuranCasino_Office/scripts.pory"
	warpsilent MAP_CHANGU_AIRPORT, 23, 48
# 85 "data/maps/JuranCasino_Office/scripts.pory"
	waitstate
	end

JuranCasino_Office_EventScript_Desk_2:
# 47 "data/maps/JuranCasino_Office/scripts.pory"
	releaseall
# 48 "data/maps/JuranCasino_Office/scripts.pory"
	goto JuranCasino_EventScript_Cassia
	goto JuranCasino_Office_EventScript_Desk_1

JuranCasino_Office_EventScript_Desk_5:
# 51 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_0
# 52 "data/maps/JuranCasino_Office/scripts.pory"
	releaseall
	end

JuranCasino_Office_EventScript_Desk_9:
# 61 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_3
	goto JuranCasino_Office_EventScript_Desk_7

JuranCasino_Office_EventScript_Desk_10:
# 63 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_4
	goto JuranCasino_Office_EventScript_Desk_7

JuranCasino_Office_EventScript_Desk_14:
# 72 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_7
	goto JuranCasino_Office_EventScript_Desk_12

JuranCasino_Office_EventScript_Desk_15:
# 74 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Desk_Text_8
	goto JuranCasino_Office_EventScript_Desk_12


JuranCasino_Office_EventScript_Aquarium::
# 94 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Aquarium_Text_0, MSGBOX_SIGN
	return


JuranCasino_Office_EventScript_Plans::
# 98 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Plans_Text_0, MSGBOX_SIGN
	return


JuranCasino_Office_EventScript_Portrait::
# 102 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Portrait_Text_0, MSGBOX_SIGN
	return


JuranCasino_Office_EventScript_Safe::
# 106 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Safe_Text_0, MSGBOX_SIGN
	return


JuranCasino_Office_EventScript_Monitors::
# 110 "data/maps/JuranCasino_Office/scripts.pory"
	callnative JuranCasino_GetState
# 111 "data/maps/JuranCasino_Office/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_Office_EventScript_Monitors_2
# 115 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Monitors_Text_1, MSGBOX_SIGN
	end

JuranCasino_Office_EventScript_Monitors_2:
# 112 "data/maps/JuranCasino_Office/scripts.pory"
	msgbox JuranCasino_Office_EventScript_Monitors_Text_0, MSGBOX_SIGN
	end


# 29 "data/maps/JuranCasino_Office/scripts.pory"
JuranCasino_Office_EventScript_ChoiLeaves_Movement_0:
# 29 "data/maps/JuranCasino_Office/scripts.pory"
	walk_down
# 29 "data/maps/JuranCasino_Office/scripts.pory"
	walk_down
# 29 "data/maps/JuranCasino_Office/scripts.pory"
	walk_down
# 29 "data/maps/JuranCasino_Office/scripts.pory"
	walk_down
# 29 "data/maps/JuranCasino_Office/scripts.pory"
	face_left
	step_end

# 33 "data/maps/JuranCasino_Office/scripts.pory"
JuranCasino_Office_EventScript_ChoiLeaves_Movement_1:
# 33 "data/maps/JuranCasino_Office/scripts.pory"
	walk_down
	step_end

JuranCasino_Office_EventScript_ChoiLeaves_Text_0:
# 27 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: …and if\n"
	.string "anybody asks, I was never here. I was in\l"
	.string "Telok, buying carrots.$"

JuranCasino_Office_EventScript_ChoiLeaves_Text_1:
# 31 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Ah. The farmer.\p"
	.string "You grow a decent carrot. (Crunch.)$"

JuranCasino_Office_EventScript_Desk_Text_0:
# 51 "data/maps/JuranCasino_Office/scripts.pory"
	.string "There's a police notice on the desk, and\n"
	.string "nobody behind it.$"

JuranCasino_Office_EventScript_Desk_Text_1:
# 57 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: There you are!\n"
	.string "Pinestamp's finest. I'd offer you a\l"
	.string "seat, but I'm afraid my staff have all\l"
	.string "just resigned.$"

JuranCasino_Office_EventScript_Desk_Text_2:
# 58 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Do you know\n"
	.string "what you were worth to me? I had it\l"
	.string "worked out. It's all in a little book\l"
	.string "somewhere.$"

JuranCasino_Office_EventScript_Desk_Text_3:
# 61 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: My best\n"
	.string "investment! A quarter over the market,\l"
	.string "and you carried every crate to me\l"
	.string "yourself.\p"
	.string "Strictly speaking, you still work for me.\n"
	.string "Page four.$"

JuranCasino_Office_EventScript_Desk_Text_4:
# 63 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: A good partner,\n"
	.string "for a while. Then you tore me up in front\l"
	.string "of my own pumpkins.\p"
	.string "I kept the pieces, you know. You can\n"
	.string "still read page four.$"

JuranCasino_Office_EventScript_Desk_Text_5:
# 65 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Nothing! Not\n"
	.string "one carrot did you ever sell me. And\l"
	.string "you've cost me more than everyone who\l"
	.string "did.\p"
	.string "I should have offered you half.$"

JuranCasino_Office_EventScript_Desk_Text_6:
# 67 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: It isn't\n"
	.string "personal. A town like yours is only a car\l"
	.string "park that hasn't been built yet.\p"
	.string "No guards, no partners. Just the two of\n"
	.string "us, and what's on the table. Shall we?$"

JuranCasino_Office_EventScript_Desk_Text_7:
# 72 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Beaten by my\n"
	.string "own best grower. I suppose that's the\l"
	.string "contract over.$"

JuranCasino_Office_EventScript_Desk_Text_8:
# 74 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: You did say you\n"
	.string "were ending it. I ought to have listened\l"
	.string "the first time.$"

JuranCasino_Office_EventScript_Desk_Text_9:
# 76 "data/maps/JuranCasino_Office/scripts.pory"
	.string "TYCOON {STR_VAR_1}: You never did\n"
	.string "sign anything. It's very hard to win\l"
	.string "against somebody who doesn't want what\l"
	.string "you're selling.$"

JuranCasino_Office_EventScript_Desk_Text_10:
# 81 "data/maps/JuranCasino_Office/scripts.pory"
	.string "There's a knock at the vault. It's the\n"
	.string "police, and they'd like to see that\l"
	.string "ledger.$"

JuranCasino_Office_EventScript_Aquarium_Text_0:
# 94 "data/maps/JuranCasino_Office/scripts.pory"
	.string "A Goldeen swims up to the glass, sees\n"
	.string "that it's only you, and swims away.$"

JuranCasino_Office_EventScript_Plans_Text_0:
# 98 "data/maps/JuranCasino_Office/scripts.pory"
	.string "It's Pinestamp, from above. The green's\n"
	.string "been coloured in grey.$"

JuranCasino_Office_EventScript_Portrait_Text_0:
# 102 "data/maps/JuranCasino_Office/scripts.pory"
	.string "A portrait of the tycoon. There's one on\n"
	.string "each side, so that he can look at\l"
	.string "himself.$"

JuranCasino_Office_EventScript_Safe_Text_0:
# 106 "data/maps/JuranCasino_Office/scripts.pory"
	.string "It's open, and there's nothing in it but\n"
	.string "a carrot top.$"

JuranCasino_Office_EventScript_Monitors_Text_0:
# 112 "data/maps/JuranCasino_Office/scripts.pory"
	.string "Every screen shows the casino floor.\n"
	.string "Nobody's winning much, and nobody's\l"
	.string "been told to.$"

JuranCasino_Office_EventScript_Monitors_Text_1:
# 115 "data/maps/JuranCasino_Office/scripts.pory"
	.string "The floor, the machines, the stores, the\n"
	.string "vault. Every room you came through is\l"
	.string "on here.\p"
	.string "Somebody's been watching you the whole\n"
	.string "way.$"

JuranCasino_Office_Text_TycoonDefeat::
# 89 "data/maps/JuranCasino_Office/scripts.pory"
	.string "Well, well. The house doesn't always win.$"
