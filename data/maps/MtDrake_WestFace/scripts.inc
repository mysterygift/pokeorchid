MtDrake_WestFace_MapScripts::
# 3 "data/maps/MtDrake_WestFace/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtDrake_WestFace/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FERRUM
	goto_if 1, MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/MtDrake_WestFace/scripts.pory"
	goto_if_unset FLAG_TIKSI_LENT_SNEASLER, MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 8 "data/maps/MtDrake_WestFace/scripts.pory"
	goto_if_set FLAG_TIKSI_SHELLY_FERRUM, MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 8 "data/maps/MtDrake_WestFace/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/MtDrake_WestFace/scripts.pory"
	setflag FLAG_HIDE_WEST_FACE_BRAM
	goto MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 9 "data/maps/MtDrake_WestFace/scripts.pory"
	setflag FLAG_TEMP_1
	return


MtDrake_WestFace_EventScript_Sign::
# 15 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


MtDrake_WestFace_EventScript_Guardian::
# 20 "data/maps/MtDrake_WestFace/scripts.pory"
	lock
# 21 "data/maps/MtDrake_WestFace/scripts.pory"
	faceplayer
# 22 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_0, MSGBOX_YESNO
# 23 "data/maps/MtDrake_WestFace/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MtDrake_WestFace_EventScript_Guardian_2
# 28 "data/maps/MtDrake_WestFace/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_FERRUM, MtDrake_WestFace_Text_GuardianDefeat
# 29 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_2
# 30 "data/maps/MtDrake_WestFace/scripts.pory"
	closemessage
# 31 "data/maps/MtDrake_WestFace/scripts.pory"
	applymovement LOCALID_FERRUM_GUARDIAN, MtDrake_WestFace_EventScript_Guardian_Movement_0
# 32 "data/maps/MtDrake_WestFace/scripts.pory"
	waitmovement 0
# 33 "data/maps/MtDrake_WestFace/scripts.pory"
	playse SE_EXIT
# 34 "data/maps/MtDrake_WestFace/scripts.pory"
	removeobject LOCALID_FERRUM_GUARDIAN
# 35 "data/maps/MtDrake_WestFace/scripts.pory"
	release
	return

MtDrake_WestFace_EventScript_Guardian_2:
# 24 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_1
# 25 "data/maps/MtDrake_WestFace/scripts.pory"
	release
	end


MtDrake_WestFace_EventScript_Halvard::
# 43 "data/maps/MtDrake_WestFace/scripts.pory"
	trainerbattle_single TRAINER_HALVARD, MtDrake_WestFace_Text_HalvardIntro, MtDrake_WestFace_Text_HalvardDefeat
# 44 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_Text_HalvardPost, MSGBOX_AUTOCLOSE
	return


MtDrake_WestFace_EventScript_Ilse::
# 60 "data/maps/MtDrake_WestFace/scripts.pory"
	trainerbattle_single TRAINER_ILSE, MtDrake_WestFace_Text_IlseIntro, MtDrake_WestFace_Text_IlseDefeat
# 61 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_Text_IlsePost, MSGBOX_AUTOCLOSE
	return


MtDrake_WestFace_EventScript_Shelly::
# 78 "data/maps/MtDrake_WestFace/scripts.pory"
	lock
# 79 "data/maps/MtDrake_WestFace/scripts.pory"
	faceplayer
# 80 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Shelly_Text_0
# 81 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Shelly_Text_1
# 82 "data/maps/MtDrake_WestFace/scripts.pory"
	closemessage
# 83 "data/maps/MtDrake_WestFace/scripts.pory"
	delay 30
# 84 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Shelly_Text_2
# 85 "data/maps/MtDrake_WestFace/scripts.pory"
	closemessage
# 86 "data/maps/MtDrake_WestFace/scripts.pory"
	setflag FLAG_TIKSI_SHELLY_FERRUM
# 87 "data/maps/MtDrake_WestFace/scripts.pory"
	applymovement LOCALID_WEST_FACE_SHELLY, MtDrake_WestFace_EventScript_Shelly_Movement_0
# 88 "data/maps/MtDrake_WestFace/scripts.pory"
	waitmovement 0
# 89 "data/maps/MtDrake_WestFace/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 90 "data/maps/MtDrake_WestFace/scripts.pory"
	compare VAR_0x8005, 22
	goto_if_lt MtDrake_WestFace_EventScript_Shelly_2
# 93 "data/maps/MtDrake_WestFace/scripts.pory"
	applymovement LOCALID_WEST_FACE_SHELLY, MtDrake_WestFace_EventScript_Shelly_Movement_2
MtDrake_WestFace_EventScript_Shelly_1:
# 95 "data/maps/MtDrake_WestFace/scripts.pory"
	waitmovement 0
# 96 "data/maps/MtDrake_WestFace/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 97 "data/maps/MtDrake_WestFace/scripts.pory"
	removeobject LOCALID_WEST_FACE_SHELLY
# 98 "data/maps/MtDrake_WestFace/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 99 "data/maps/MtDrake_WestFace/scripts.pory"
	release
	return

MtDrake_WestFace_EventScript_Shelly_2:
# 91 "data/maps/MtDrake_WestFace/scripts.pory"
	applymovement LOCALID_WEST_FACE_SHELLY, MtDrake_WestFace_EventScript_Shelly_Movement_1
	goto MtDrake_WestFace_EventScript_Shelly_1


# 31 "data/maps/MtDrake_WestFace/scripts.pory"
MtDrake_WestFace_EventScript_Guardian_Movement_0:
# 31 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_up
	step_end

# 87 "data/maps/MtDrake_WestFace/scripts.pory"
MtDrake_WestFace_EventScript_Shelly_Movement_0:
# 87 "data/maps/MtDrake_WestFace/scripts.pory"
	face_left
	step_end

# 91 "data/maps/MtDrake_WestFace/scripts.pory"
MtDrake_WestFace_EventScript_Shelly_Movement_1:
# 91 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_left
# 91 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_left
# 91 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_left
# 91 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_up
# 91 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_up
# 91 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_up
	step_end

# 93 "data/maps/MtDrake_WestFace/scripts.pory"
MtDrake_WestFace_EventScript_Shelly_Movement_2:
# 93 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_up
# 93 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_up
# 93 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_up
# 93 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_left
# 93 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_left
# 93 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_left
	step_end

MtDrake_WestFace_EventScript_Sign_Text_0:
# 15 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Mt. Drake\n"
	.string "West Face. Ferrum Shrine lies within the\l"
	.string "rock.$"

MtDrake_WestFace_EventScript_Guardian_Text_0:
# 22 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Hold, Outsider. I am Bram, and I'm sworn\n"
	.string "to guard this door.\p"
	.string "Ferrum Shrine lies at the core of Mt.\n"
	.string "Drake. The steel giant has returned to\l"
	.string "it.\p"
	.string "Steel is tested by striking it. Shall I\n"
	.string "test you?$"

MtDrake_WestFace_EventScript_Guardian_Text_1:
# 24 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Then climb on by, Outsider. The door\n"
	.string "stays shut.$"

MtDrake_WestFace_EventScript_Guardian_Text_2:
# 29 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "You ring true, Outsider. The way is open.\p"
	.string "Iron boulders lie about in there. Push\n"
	.string "one and it won't stop until rock stops\l"
	.string "it, or lodestone catches it.\p"
	.string "If you roll them wrong, walk out. They're\n"
	.string "back in their places before you are.\l"
	.string "Come. I'll go ahead.$"

MtDrake_WestFace_EventScript_Shelly_Text_0:
# 80 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Shelly: Don't. I'm not here to fight you,\n"
	.string "{PLAYER}. I came up here to think, and\l"
	.string "you can't think down there with all of\l"
	.string "them.\p"
	.string "You've met Matt. Then you know he never\n"
	.string "stops talking. He used to tell all of us\l"
	.string "everything. Every plan, every boat.\l"
	.string "Even the stupid ones.\p"
	.string "He's stopped. He sits up all night with a\n"
	.string "pile of books from Hisui, so old they\l"
	.string "fall apart when he turns the pages. He\l"
	.string "won't say what's in them.$"

MtDrake_WestFace_EventScript_Shelly_Text_1:
# 81 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Shelly: We've watched you, you know. One\n"
	.string "giant, then another. Every time, he's\l"
	.string "pleased. Not angry. Pleased.\p"
	.string "So you tell me, since nobody else will.\n"
	.string "What do you think happens when all five\l"
	.string "of them are awake at once?$"

MtDrake_WestFace_EventScript_Shelly_Text_2:
# 84 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Shelly: …No. I don't know either.\p"
	.string "I joined Torrent for the sea, and for\n"
	.string "what lives in it. I don't know what this\l"
	.string "is for.$"

MtDrake_WestFace_Text_GuardianDefeat::
# 38 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Ha! Not a crack in you.$"

MtDrake_WestFace_Text_HalvardIntro::
# 47 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "People walk past this face and never\n"
	.string "look at it, Outsider. Look at it. Then\l"
	.string "look at me.$"

MtDrake_WestFace_Text_HalvardDefeat::
# 51 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "I blinked.$"

MtDrake_WestFace_Text_HalvardPost::
# 55 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Two ways down from this shelf, if you\n"
	.string "had claws. One, if you haven't.$"

MtDrake_WestFace_Text_IlseIntro::
# 64 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "I patrol this face, Outsider. Anyone who\n"
	.string "means harm to the shrine goes through\l"
	.string "me!$"

MtDrake_WestFace_Text_IlseDefeat::
# 68 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Through me you went.$"

MtDrake_WestFace_Text_IlsePost::
# 72 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Bram's the one you want. He's slow to\n"
	.string "talk and quick to hit.$"
