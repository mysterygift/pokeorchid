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
	setobjectxyperm LOCALID_FERRUM_GUARDIAN, 22, 28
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
	checktrainerflag TRAINER_GUARDIAN_FERRUM
	goto_if 1, MtDrake_WestFace_EventScript_Guardian_2
# 23 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_1, MSGBOX_YESNO
# 24 "data/maps/MtDrake_WestFace/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MtDrake_WestFace_EventScript_Guardian_5
# 29 "data/maps/MtDrake_WestFace/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_FERRUM, MtDrake_WestFace_Text_GuardianDefeat
# 30 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_3
# 31 "data/maps/MtDrake_WestFace/scripts.pory"
	closemessage
# 32 "data/maps/MtDrake_WestFace/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 33 "data/maps/MtDrake_WestFace/scripts.pory"
	compare VAR_0x8004, 20
	goto_if_gt MtDrake_WestFace_EventScript_Guardian_8
# 36 "data/maps/MtDrake_WestFace/scripts.pory"
	applymovement LOCALID_FERRUM_GUARDIAN, MtDrake_WestFace_EventScript_Guardian_Movement_1
MtDrake_WestFace_EventScript_Guardian_7:
# 38 "data/maps/MtDrake_WestFace/scripts.pory"
	waitmovement 0
# 39 "data/maps/MtDrake_WestFace/scripts.pory"
	copyobjectxytoperm LOCALID_FERRUM_GUARDIAN
# 40 "data/maps/MtDrake_WestFace/scripts.pory"
	release
	return

MtDrake_WestFace_EventScript_Guardian_2:
# 19 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_0
# 20 "data/maps/MtDrake_WestFace/scripts.pory"
	release
	end

MtDrake_WestFace_EventScript_Guardian_5:
# 25 "data/maps/MtDrake_WestFace/scripts.pory"
	msgbox MtDrake_WestFace_EventScript_Guardian_Text_2
# 26 "data/maps/MtDrake_WestFace/scripts.pory"
	release
	end

MtDrake_WestFace_EventScript_Guardian_8:
# 34 "data/maps/MtDrake_WestFace/scripts.pory"
	applymovement LOCALID_FERRUM_GUARDIAN, MtDrake_WestFace_EventScript_Guardian_Movement_0
	goto MtDrake_WestFace_EventScript_Guardian_7


# 34 "data/maps/MtDrake_WestFace/scripts.pory"
MtDrake_WestFace_EventScript_Guardian_Movement_0:
# 34 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_left
# 34 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_left
# 34 "data/maps/MtDrake_WestFace/scripts.pory"
	face_down
	step_end

# 36 "data/maps/MtDrake_WestFace/scripts.pory"
MtDrake_WestFace_EventScript_Guardian_Movement_1:
# 36 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_right
# 36 "data/maps/MtDrake_WestFace/scripts.pory"
	walk_right
# 36 "data/maps/MtDrake_WestFace/scripts.pory"
	face_down
	step_end

MtDrake_WestFace_EventScript_Sign_Text_0:
# 11 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Mt. Drake\n"
	.string "West Face. Ferrum Shrine lies within the\l"
	.string "rock.$"

MtDrake_WestFace_EventScript_Guardian_Text_0:
# 19 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Can you hear it humming in the rock,\n"
	.string "Outsider? That's the steel giant.$"

MtDrake_WestFace_EventScript_Guardian_Text_1:
# 23 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Hold, Outsider. I am Bram, and I'm sworn\n"
	.string "to guard this door.\p"
	.string "Ferrum Shrine lies at the core of Mt.\n"
	.string "Drake. The steel giant has returned to\l"
	.string "it.\p"
	.string "Steel is tested by striking it. Shall I\n"
	.string "test you?$"

MtDrake_WestFace_EventScript_Guardian_Text_2:
# 25 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Then climb on by, Outsider. The door\n"
	.string "stays shut.$"

MtDrake_WestFace_EventScript_Guardian_Text_3:
# 30 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "You ring true, Outsider. The way is open.$"

MtDrake_WestFace_Text_GuardianDefeat::
# 43 "data/maps/MtDrake_WestFace/scripts.pory"
	.string "Ha! Not a crack in you.$"
