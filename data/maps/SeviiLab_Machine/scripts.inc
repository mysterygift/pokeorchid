SeviiLab_Machine_MapScripts::
# 3 "data/maps/SeviiLab_Machine/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SeviiLab_Machine_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SeviiLab_Machine_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/SeviiLab_Machine/scripts.pory"
	setflag FLAG_TEMP_11
# 5 "data/maps/SeviiLab_Machine/scripts.pory"
	setflag FLAG_TEMP_12
# 6 "data/maps/SeviiLab_Machine/scripts.pory"
	setflag FLAG_TEMP_13
# 7 "data/maps/SeviiLab_Machine/scripts.pory"
	setflag FLAG_TEMP_14
	return


SeviiLab_Machine_EventScript_Scene::
# 12 "data/maps/SeviiLab_Machine/scripts.pory"
	lockall
# 13 "data/maps/SeviiLab_Machine/scripts.pory"
	applymovement LOCALID_LAB_FABA, Common_Movement_FaceDown
# 14 "data/maps/SeviiLab_Machine/scripts.pory"
	waitmovement 0
# 15 "data/maps/SeviiLab_Machine/scripts.pory"
	playse SE_PIN
# 16 "data/maps/SeviiLab_Machine/scripts.pory"
	applymovement LOCALID_LAB_FABA, Common_Movement_ExclamationMark
# 17 "data/maps/SeviiLab_Machine/scripts.pory"
	waitmovement 0
# 18 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Scene_Text_0
# 19 "data/maps/SeviiLab_Machine/scripts.pory"
	closemessage
# 20 "data/maps/SeviiLab_Machine/scripts.pory"
	trainerbattle_no_intro TRAINER_LAB_FABA, SeviiLab_Machine_EventScript_Scene_Text_1
# 21 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Scene_Text_2
# 22 "data/maps/SeviiLab_Machine/scripts.pory"
	closemessage
# 23 "data/maps/SeviiLab_Machine/scripts.pory"
	playse SE_M_SWAGGER
# 24 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Scene_Text_3
# 25 "data/maps/SeviiLab_Machine/scripts.pory"
	closemessage
# 26 "data/maps/SeviiLab_Machine/scripts.pory"
	setvar VAR_0x8004, 2
# 27 "data/maps/SeviiLab_Machine/scripts.pory"
	setvar VAR_0x8005, 2
# 28 "data/maps/SeviiLab_Machine/scripts.pory"
	setvar VAR_0x8006, 12
# 29 "data/maps/SeviiLab_Machine/scripts.pory"
	setvar VAR_0x8007, 5
# 30 "data/maps/SeviiLab_Machine/scripts.pory"
	special ShakeCamera
# 31 "data/maps/SeviiLab_Machine/scripts.pory"
	waitstate
# 32 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Scene_Text_4
# 33 "data/maps/SeviiLab_Machine/scripts.pory"
	setvar VAR_SEVII_LAB, SEVII_LAB_OFF
# 34 "data/maps/SeviiLab_Machine/scripts.pory"
	closemessage
# 35 "data/maps/SeviiLab_Machine/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 36 "data/maps/SeviiLab_Machine/scripts.pory"
	clearflag FLAG_TEMP_11
# 37 "data/maps/SeviiLab_Machine/scripts.pory"
	clearflag FLAG_TEMP_12
# 38 "data/maps/SeviiLab_Machine/scripts.pory"
	clearflag FLAG_TEMP_13
# 39 "data/maps/SeviiLab_Machine/scripts.pory"
	clearflag FLAG_TEMP_14
# 40 "data/maps/SeviiLab_Machine/scripts.pory"
	addobject LOCALID_LAB_LOOKER
# 41 "data/maps/SeviiLab_Machine/scripts.pory"
	addobject LOCALID_LAB_ANABEL
# 42 "data/maps/SeviiLab_Machine/scripts.pory"
	addobject LOCALID_LAB_LEE
# 43 "data/maps/SeviiLab_Machine/scripts.pory"
	addobject LOCALID_LAB_POLICEMAN
# 44 "data/maps/SeviiLab_Machine/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
# 45 "data/maps/SeviiLab_Machine/scripts.pory"
	waitmovement 0
# 46 "data/maps/SeviiLab_Machine/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 47 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Scene_Text_5
# 48 "data/maps/SeviiLab_Machine/scripts.pory"
	applymovement LOCALID_LAB_FABA, Common_Movement_FaceDown
# 49 "data/maps/SeviiLab_Machine/scripts.pory"
	waitmovement 0
# 50 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Scene_Text_6
# 51 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Scene_Text_7
# 52 "data/maps/SeviiLab_Machine/scripts.pory"
	giveitem ITEM_RUBY
# 53 "data/maps/SeviiLab_Machine/scripts.pory"
	giveitem ITEM_SAPPHIRE
# 54 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Scene_Text_8
# 55 "data/maps/SeviiLab_Machine/scripts.pory"
	closemessage
# 56 "data/maps/SeviiLab_Machine/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 57 "data/maps/SeviiLab_Machine/scripts.pory"
	removeobject LOCALID_LAB_FABA
# 58 "data/maps/SeviiLab_Machine/scripts.pory"
	removeobject LOCALID_LAB_LOOKER
# 59 "data/maps/SeviiLab_Machine/scripts.pory"
	removeobject LOCALID_LAB_ANABEL
# 60 "data/maps/SeviiLab_Machine/scripts.pory"
	removeobject LOCALID_LAB_LEE
# 61 "data/maps/SeviiLab_Machine/scripts.pory"
	removeobject LOCALID_LAB_POLICEMAN
# 62 "data/maps/SeviiLab_Machine/scripts.pory"
	setflag FLAG_SEVII_LAB_FABA_GONE
# 63 "data/maps/SeviiLab_Machine/scripts.pory"
	setvar VAR_SEVII_LAB, SEVII_LAB_DONE
# 64 "data/maps/SeviiLab_Machine/scripts.pory"
	delay 30
# 65 "data/maps/SeviiLab_Machine/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 66 "data/maps/SeviiLab_Machine/scripts.pory"
	releaseall
	end


SeviiLab_Machine_EventScript_Faba::
# 71 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Faba_Text_0, MSGBOX_NPC
	return


SeviiLab_Machine_EventScript_Police::
	end


SeviiLab_Machine_EventScript_Machine::
# 79 "data/maps/SeviiLab_Machine/scripts.pory"
	compare VAR_SEVII_LAB, SEVII_LAB_OFF
	goto_if_ge SeviiLab_Machine_EventScript_Machine_1
# 82 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Machine_Text_1, MSGBOX_SIGN
	return

SeviiLab_Machine_EventScript_Machine_1:
# 80 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Machine_Text_0, MSGBOX_SIGN
	return


SeviiLab_Machine_EventScript_Dome::
# 87 "data/maps/SeviiLab_Machine/scripts.pory"
	compare VAR_SEVII_LAB, SEVII_LAB_OFF
	goto_if_ge SeviiLab_Machine_EventScript_Dome_1
# 90 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Dome_Text_1, MSGBOX_SIGN
	return

SeviiLab_Machine_EventScript_Dome_1:
# 88 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Dome_Text_0, MSGBOX_SIGN
	return


SeviiLab_Machine_EventScript_Shelves::
# 95 "data/maps/SeviiLab_Machine/scripts.pory"
	msgbox SeviiLab_Machine_EventScript_Shelves_Text_0, MSGBOX_SIGN
	return


SeviiLab_Machine_EventScript_Scene_Text_0:
# 18 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Faba: You! The Champion of Tosa, the\n"
	.string "nuisance of Holon, and now the islands'\l"
	.string "favourite pet as well.\p"
	.string "Faba: Have you any idea what you've\n"
	.string "done? Eight Badges. Eight magnificent\l"
	.string "battles, each one siphoned, condensed\l"
	.string "and stored. You powered all of this.\l"
	.string "You're welcome.\p"
	.string "Faba: With the Ruby and the Sapphire at\n"
	.string "the focus, the stored energy reaches\l"
	.string "down. Under Mt. Ember, and under the\l"
	.string "sea. Groudon and Kyogre, roused at my\l"
	.string "command, and the world obliged at last\l"
	.string "to recognise genius.\p"
	.string "Faba: Nobody in Holon thanked me.\n"
	.string "Nobody here will, either. I have entirely\l"
	.string "stopped expecting it!$"

SeviiLab_Machine_EventScript_Scene_Text_1:
# 20 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Unacceptable! Utterly, scientifically\n"
	.string "unacceptable!$"

SeviiLab_Machine_EventScript_Scene_Text_2:
# 21 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Faba: Don't touch that lever. That\n"
	.string "lever represents nine years of… Don't!$"

SeviiLab_Machine_EventScript_Scene_Text_3:
# 24 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "{PLAYER} pulled the big lever on the\n"
	.string "console.$"

SeviiLab_Machine_EventScript_Scene_Text_4:
# 32 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "The domes went dark, one after another.\n"
	.string "Far below, something enormous turned\l"
	.string "over, and settled back to sleep.$"

SeviiLab_Machine_EventScript_Scene_Text_5:
# 47 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Looker: Aha! Nobody is moving! Except\n"
	.string "you, {PLAYER}. You may move a little.\p"
	.string "Anabel: Dr. Faba, you'll come with us\n"
	.string "now. Mr. Lee has told us everything, and\l"
	.string "he asked to come along.\p"
	.string "Lee: I rang them myself, partner. Turns\n"
	.string "out I do have a conscience. It was very\l"
	.string "expensive.\p"
	.string "Looker: The international police\n"
	.string "thanks you for your cooperating! You\l"
	.string "are very thanked.$"

SeviiLab_Machine_EventScript_Scene_Text_6:
# 50 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Faba: Finally, somebody thanks\n"
	.string "somebody. And it isn't me.$"

SeviiLab_Machine_EventScript_Scene_Text_7:
# 51 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Anabel: The Ruby and the Sapphire\n"
	.string "belong to the islands. Would you take\l"
	.string "them back to Celio, {PLAYER}? He'll\l"
	.string "know where they go.$"

SeviiLab_Machine_EventScript_Scene_Text_8:
# 54 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Anabel: We'll take it from here. Thank\n"
	.string "you. That's from all of us.$"

SeviiLab_Machine_EventScript_Faba_Text_0:
# 71 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Faba: Not now. I'm concentrating.$"

SeviiLab_Machine_EventScript_Machine_Text_0:
# 80 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "The console is dark. The big lever is\n"
	.string "down, and somebody has taped it there.$"

SeviiLab_Machine_EventScript_Machine_Text_1:
# 82 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "A console of dials, and one big lever.\n"
	.string "Behind it, in the middle dome, a Ruby and\l"
	.string "a Sapphire turn slowly round each\l"
	.string "other.$"

SeviiLab_Machine_EventScript_Dome_Text_0:
# 88 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "The dome is cold to the touch.$"

SeviiLab_Machine_EventScript_Dome_Text_1:
# 90 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "The dome is warm, and it hums. The sound\n"
	.string "seems to come from a long way down.$"

SeviiLab_Machine_EventScript_Shelves_Text_0:
# 95 "data/maps/SeviiLab_Machine/scripts.pory"
	.string "Notebooks in very small handwriting.\n"
	.string "Every page ends the same way: “and\l"
	.string "nobody said thank you.”$"
