SouthTosaReserve2_MapScripts::
	.byte 0


SouthTosaReserve2_EventScript_PermitTrigger::
# 7 "data/maps/SouthTosaReserve2/scripts.pory"
	lockall
# 9 "data/maps/SouthTosaReserve2/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 10 "data/maps/SouthTosaReserve2/scripts.pory"
	compare VAR_RESULT, DIR_WEST
	goto_if_eq SouthTosaReserve2_EventScript_PermitTrigger_2
# 14 "data/maps/SouthTosaReserve2/scripts.pory"
	playse SE_PIN
# 15 "data/maps/SouthTosaReserve2/scripts.pory"
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
# 16 "data/maps/SouthTosaReserve2/scripts.pory"
	compare VAR_TEMP_2, 20
	goto_if_lt SouthTosaReserve2_EventScript_PermitTrigger_5
# 19 "data/maps/SouthTosaReserve2/scripts.pory"
	applymovement LOCALID_RESERVE2_RANGER, SouthTosaReserve2_EventScript_PermitTrigger_Movement_1
SouthTosaReserve2_EventScript_PermitTrigger_4:
# 21 "data/maps/SouthTosaReserve2/scripts.pory"
	waitmovement 0
# 22 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_PermitTrigger_Text_0, MSGBOX_DEFAULT
# 23 "data/maps/SouthTosaReserve2/scripts.pory"
	closemessage
# 24 "data/maps/SouthTosaReserve2/scripts.pory"
	call SouthTosaReserve2_EventScript_CheckPermit
# 25 "data/maps/SouthTosaReserve2/scripts.pory"
	compare VAR_NORTH_TOSA_RESERVE_STATE, 0
	goto_if_eq SouthTosaReserve2_EventScript_PermitTrigger_9
SouthTosaReserve2_EventScript_PermitTrigger_8:
# 29 "data/maps/SouthTosaReserve2/scripts.pory"
	applymovement LOCALID_RESERVE2_RANGER, SouthTosaReserve2_EventScript_PermitTrigger_Movement_3
# 30 "data/maps/SouthTosaReserve2/scripts.pory"
	waitmovement 0
# 31 "data/maps/SouthTosaReserve2/scripts.pory"
	releaseall
	end

SouthTosaReserve2_EventScript_PermitTrigger_2:
# 11 "data/maps/SouthTosaReserve2/scripts.pory"
	releaseall
	end

SouthTosaReserve2_EventScript_PermitTrigger_5:
# 17 "data/maps/SouthTosaReserve2/scripts.pory"
	applymovement LOCALID_RESERVE2_RANGER, SouthTosaReserve2_EventScript_PermitTrigger_Movement_0
	goto SouthTosaReserve2_EventScript_PermitTrigger_4

SouthTosaReserve2_EventScript_PermitTrigger_9:
# 26 "data/maps/SouthTosaReserve2/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, SouthTosaReserve2_EventScript_PermitTrigger_Movement_2
# 27 "data/maps/SouthTosaReserve2/scripts.pory"
	waitmovement 0
	goto SouthTosaReserve2_EventScript_PermitTrigger_8


SouthTosaReserve2_EventScript_PermitRanger::
# 36 "data/maps/SouthTosaReserve2/scripts.pory"
	lock
# 37 "data/maps/SouthTosaReserve2/scripts.pory"
	faceplayer
# 38 "data/maps/SouthTosaReserve2/scripts.pory"
	compare VAR_NORTH_TOSA_RESERVE_STATE, 1
	goto_if_ge SouthTosaReserve2_EventScript_PermitRanger_2
# 41 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_PermitRanger_Text_1, MSGBOX_DEFAULT
# 42 "data/maps/SouthTosaReserve2/scripts.pory"
	closemessage
# 43 "data/maps/SouthTosaReserve2/scripts.pory"
	call SouthTosaReserve2_EventScript_CheckPermit
SouthTosaReserve2_EventScript_PermitRanger_1:
# 45 "data/maps/SouthTosaReserve2/scripts.pory"
	closemessage
# 46 "data/maps/SouthTosaReserve2/scripts.pory"
	release
	end

SouthTosaReserve2_EventScript_PermitRanger_2:
# 39 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_PermitRanger_Text_0, MSGBOX_DEFAULT
	goto SouthTosaReserve2_EventScript_PermitRanger_1


SouthTosaReserve2_EventScript_CheckPermit::
# 52 "data/maps/SouthTosaReserve2/scripts.pory"
	delay 30
# 53 "data/maps/SouthTosaReserve2/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, SouthTosaReserve2_EventScript_CheckPermit_5
SouthTosaReserve2_EventScript_CheckPermit_3:
# 57 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_CheckPermit_Text_1, MSGBOX_DEFAULT
# 58 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_CheckPermit_Text_2, MSGBOX_DEFAULT
SouthTosaReserve2_EventScript_CheckPermit_1:
# 60 "data/maps/SouthTosaReserve2/scripts.pory"
	closemessage
	return

SouthTosaReserve2_EventScript_CheckPermit_2:
# 54 "data/maps/SouthTosaReserve2/scripts.pory"
	setvar VAR_NORTH_TOSA_RESERVE_STATE, 1
# 55 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_CheckPermit_Text_0, MSGBOX_DEFAULT
	goto SouthTosaReserve2_EventScript_CheckPermit_1

SouthTosaReserve2_EventScript_CheckPermit_4:
# 53 "data/maps/SouthTosaReserve2/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, SouthTosaReserve2_EventScript_CheckPermit_2
	goto SouthTosaReserve2_EventScript_CheckPermit_3

SouthTosaReserve2_EventScript_CheckPermit_5:
# 53 "data/maps/SouthTosaReserve2/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, SouthTosaReserve2_EventScript_CheckPermit_4
	goto SouthTosaReserve2_EventScript_CheckPermit_3


SouthTosaReserve2_EventScript_PlaceholderSign::
# 65 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


SouthTosaReserve2_EventScript_Route1::
# 71 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_Route1_Text_0, MSGBOX_NPC
	return


SouthTosaReserve2_EventScript_WoodRanger::
# 77 "data/maps/SouthTosaReserve2/scripts.pory"
	msgbox SouthTosaReserve2_EventScript_WoodRanger_Text_0, MSGBOX_NPC
	return


# 17 "data/maps/SouthTosaReserve2/scripts.pory"
SouthTosaReserve2_EventScript_PermitTrigger_Movement_0:
# 17 "data/maps/SouthTosaReserve2/scripts.pory"
	face_up
# 17 "data/maps/SouthTosaReserve2/scripts.pory"
	emote_exclamation_mark
	step_end

# 19 "data/maps/SouthTosaReserve2/scripts.pory"
SouthTosaReserve2_EventScript_PermitTrigger_Movement_1:
# 19 "data/maps/SouthTosaReserve2/scripts.pory"
	face_down
# 19 "data/maps/SouthTosaReserve2/scripts.pory"
	emote_exclamation_mark
	step_end

# 26 "data/maps/SouthTosaReserve2/scripts.pory"
SouthTosaReserve2_EventScript_PermitTrigger_Movement_2:
# 26 "data/maps/SouthTosaReserve2/scripts.pory"
	walk_left
	step_end

# 29 "data/maps/SouthTosaReserve2/scripts.pory"
SouthTosaReserve2_EventScript_PermitTrigger_Movement_3:
# 29 "data/maps/SouthTosaReserve2/scripts.pory"
	face_left
	step_end

SouthTosaReserve2_EventScript_PermitTrigger_Text_0:
# 22 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "Hold on a moment! You're entering a\n"
	.string "protected part of the reserve, so I'll\l"
	.string "need to see your permit.$"

SouthTosaReserve2_EventScript_PermitRanger_Text_0:
# 39 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "Your permit's all in order. Take care out\n"
	.string "there, the Pokémon past here are much\l"
	.string "stronger!$"

SouthTosaReserve2_EventScript_PermitRanger_Text_1:
# 41 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "Hi there! If you're looking to head\n"
	.string "further into the reserve I'll need to\l"
	.string "see your permit.$"

SouthTosaReserve2_EventScript_CheckPermit_Text_0:
# 55 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "Ah, it looks like you've got the right\n"
	.string "certification. You may proceed.$"

SouthTosaReserve2_EventScript_CheckPermit_Text_1:
# 57 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "Ah, it doesn't look like you've got the\n"
	.string "right certification yet. The Pokémon\l"
	.string "past here are far too strong, so I can't\l"
	.string "let you through.$"

SouthTosaReserve2_EventScript_CheckPermit_Text_2:
# 58 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "Come back once you've earned the Gym\n"
	.string "Badges from Timah City, Faber Town and\l"
	.string "Bura City.$"

SouthTosaReserve2_EventScript_PlaceholderSign_Text_0:
# 65 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "South Tosa Reserve. A sprawling nature\n"
	.string "reserve at the heart of the Tosa\l"
	.string "region, home to all manner of species.\l"
	.string "Pokémon Rangers watch over it; invasive\l"
	.string "species from other regions are a\l"
	.string "growing problem.$"

SouthTosaReserve2_EventScript_Route1_Text_0:
# 71 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "Rangers patrol the Tosa Reserve to\n"
	.string "protect the native Pokémon. Lately we\l"
	.string "spend most of our time tracking\l"
	.string "invasive species.$"

SouthTosaReserve2_EventScript_WoodRanger_Text_0:
# 77 "data/maps/SouthTosaReserve2/scripts.pory"
	.string "We let these trees close up so the shy\n"
	.string "ones get some peace. If the Rangers\l"
	.string "have signed for your Cut, you're\l"
	.string "welcome in.$"
