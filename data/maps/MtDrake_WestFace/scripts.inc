MtDrake_WestFace_MapScripts::
# 3 "data/maps/MtDrake_WestFace/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtDrake_WestFace/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FERRUM
	goto_if 1, MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MtDrake_WestFace_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/MtDrake_WestFace/scripts.pory"
	setflag FLAG_HIDE_WEST_FACE_BRAM
	return


MtDrake_WestFace_EventScript_Sign::
# 11 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


MtDrake_WestFace_EventScript_Guardian::
# 16 "data/maps/MtDrake_WestFace/scripts.pory"
	lock
# 17 "data/maps/MtDrake_WestFace/scripts.pory"
	faceplayer
# 18 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_0, MSGBOX_YESNO
# 19 "data/maps/MtDrake_WestFace/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MtDrake_WestFace_EventScript_Guardian_2
# 24 "data/maps/MtDrake_WestFace/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_FERRUM, MtDrake_WestFace_Text_GuardianDefeat
# 25 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_2
# 26 "data/maps/MtDrake_WestFace/scripts.pory"
	closemessage
# 27 "data/maps/MtDrake_WestFace/scripts.pory"
	applymovement LOCALID_FERRUM_GUARDIAN, MtDrake_WestFace_EventScript_Guardian_Movement_0
# 28 "data/maps/MtDrake_WestFace/scripts.pory"
	waitmovement 0
# 29 "data/maps/MtDrake_WestFace/scripts.pory"
	playse SE_EXIT
# 30 "data/maps/MtDrake_WestFace/scripts.pory"
	removeobject LOCALID_FERRUM_GUARDIAN
# 31 "data/maps/MtDrake_WestFace/scripts.pory"
	release
	return

MtDrake_WestFace_EventScript_Guardian_2:
# 20 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_1
# 21 "data/maps/MtDrake_WestFace/scripts.pory"
	release
	end


MtDrake_WestFace_EventScript_Halvard::
# 39 "data/maps/MtDrake_WestFace/scripts.pory"
	trainerbattle_single TRAINER_HALVARD, MtDrake_WestFace_Text_HalvardIntro, MtDrake_WestFace_Text_HalvardDefeat
# 40 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_Text_HalvardPost, MSGBOX_AUTOCLOSE
	return


MtDrake_WestFace_EventScript_Ilse::
# 56 "data/maps/MtDrake_WestFace/scripts.pory"
	trainerbattle_single TRAINER_ILSE, MtDrake_WestFace_Text_IlseIntro, MtDrake_WestFace_Text_IlseDefeat
# 57 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_Text_IlsePost, MSGBOX_AUTOCLOSE
	return


# 27 "data/maps/MtDrake_WestFace/scripts.pory"
MtDrake_WestFace_EventScript_Guardian_Movement_0:
# 27 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_up
	step_end

MtDrake_WestFace_EventScript_Sign_Text_0:
# 11 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Mt. Drake\n"
	.string "West Face. Ferrum Shrine lies within the\l"
	.string "rock.$"

MtDrake_WestFace_EventScript_Guardian_Text_0:
# 18 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Hold, Outsider. I am Bram, and I'm sworn\n"
	.string "to guard this door.\p"
	.string "Ferrum Shrine lies at the core of Mt.\n"
	.string "Drake. The steel giant has returned to\l"
	.string "it.\p"
	.string "Steel is tested by striking it. Shall I\n"
	.string "test you?$"

MtDrake_WestFace_EventScript_Guardian_Text_1:
# 20 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Then climb on by, Outsider. The door\n"
	.string "stays shut.$"

MtDrake_WestFace_EventScript_Guardian_Text_2:
# 25 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "You ring true, Outsider. The way is open.\p"
	.string "Iron boulders lie about in there. Push\n"
	.string "one and it won't stop until rock stops\l"
	.string "it, or lodestone catches it.\p"
	.string "If you roll them wrong, walk out. They're\n"
	.string "back in their places before you are.\l"
	.string "Come. I'll go ahead.$"

MtDrake_WestFace_Text_GuardianDefeat::
# 34 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Ha! Not a crack in you.$"

MtDrake_WestFace_Text_HalvardIntro::
# 43 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "People walk past this face and never\n"
	.string "look at it, Outsider. Look at it. Then\l"
	.string "look at me.$"

MtDrake_WestFace_Text_HalvardDefeat::
# 47 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "I blinked.$"

MtDrake_WestFace_Text_HalvardPost::
# 51 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Two ways down from this shelf, if you\n"
	.string "had claws. One, if you haven't.$"

MtDrake_WestFace_Text_IlseIntro::
# 60 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "I patrol this face, Outsider. Anyone who\n"
	.string "means harm to the shrine goes through\l"
	.string "me!$"

MtDrake_WestFace_Text_IlseDefeat::
# 64 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Through me you went.$"

MtDrake_WestFace_Text_IlsePost::
# 68 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Bram's the one you want. He's slow to\n"
	.string "talk and quick to hit.$"
