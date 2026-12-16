MtDrake_Peak_MapScripts::
# 3 "data/maps/MtDrake_Peak/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtDrake_Peak/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_DRAKE
	goto_if 1, MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MtDrake_Peak_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/MtDrake_Peak/scripts.pory"
	setobjectxyperm LOCALID_DRAKE_GUARDIAN, 20, 6
	return


MtDrake_Peak_EventScript_Sign::
# 11 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


MtDrake_Peak_EventScript_Guardian::
# 16 "data/maps/MtDrake_Peak/scripts.pory"
	lock
# 17 "data/maps/MtDrake_Peak/scripts.pory"
	faceplayer
# 18 "data/maps/MtDrake_Peak/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_DRAKE
	goto_if 1, MtDrake_Peak_EventScript_Guardian_2
# 23 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_DEFEATED_REGIELEKI, MtDrake_Peak_EventScript_Guardian_5
# 23 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_DEFEATED_REGIROCK, MtDrake_Peak_EventScript_Guardian_5
# 23 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_DEFEATED_REGISTEEL, MtDrake_Peak_EventScript_Guardian_5
# 23 "data/maps/MtDrake_Peak/scripts.pory"
	goto_if_unset FLAG_DEFEATED_REGICE, MtDrake_Peak_EventScript_Guardian_5
# 28 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_2, MSGBOX_YESNO
# 29 "data/maps/MtDrake_Peak/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MtDrake_Peak_EventScript_Guardian_14
# 34 "data/maps/MtDrake_Peak/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_DRAKE, MtDrake_Peak_Text_GuardianDefeat
# 35 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_4
# 36 "data/maps/MtDrake_Peak/scripts.pory"
	closemessage
# 37 "data/maps/MtDrake_Peak/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 38 "data/maps/MtDrake_Peak/scripts.pory"
	compare VAR_0x8004, 18
	goto_if_gt MtDrake_Peak_EventScript_Guardian_17
# 41 "data/maps/MtDrake_Peak/scripts.pory"
	applymovement LOCALID_DRAKE_GUARDIAN, MtDrake_Peak_EventScript_Guardian_Movement_1
MtDrake_Peak_EventScript_Guardian_16:
# 43 "data/maps/MtDrake_Peak/scripts.pory"
	waitmovement 0
# 44 "data/maps/MtDrake_Peak/scripts.pory"
	copyobjectxytoperm LOCALID_DRAKE_GUARDIAN
# 45 "data/maps/MtDrake_Peak/scripts.pory"
	release
	return

MtDrake_Peak_EventScript_Guardian_2:
# 19 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_0
# 20 "data/maps/MtDrake_Peak/scripts.pory"
	release
	end

MtDrake_Peak_EventScript_Guardian_5:
# 24 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_1
# 25 "data/maps/MtDrake_Peak/scripts.pory"
	release
	end

MtDrake_Peak_EventScript_Guardian_14:
# 30 "data/maps/MtDrake_Peak/scripts.pory"
	msgbox MtDrake_Peak_EventScript_Guardian_Text_3
# 31 "data/maps/MtDrake_Peak/scripts.pory"
	release
	end

MtDrake_Peak_EventScript_Guardian_17:
# 39 "data/maps/MtDrake_Peak/scripts.pory"
	applymovement LOCALID_DRAKE_GUARDIAN, MtDrake_Peak_EventScript_Guardian_Movement_0
	goto MtDrake_Peak_EventScript_Guardian_16


# 39 "data/maps/MtDrake_Peak/scripts.pory"
MtDrake_Peak_EventScript_Guardian_Movement_0:
# 39 "data/maps/MtDrake_Peak/scripts.pory"
	walk_left
# 39 "data/maps/MtDrake_Peak/scripts.pory"
	walk_left
# 39 "data/maps/MtDrake_Peak/scripts.pory"
	face_down
	step_end

# 41 "data/maps/MtDrake_Peak/scripts.pory"
MtDrake_Peak_EventScript_Guardian_Movement_1:
# 41 "data/maps/MtDrake_Peak/scripts.pory"
	walk_right
# 41 "data/maps/MtDrake_Peak/scripts.pory"
	walk_right
# 41 "data/maps/MtDrake_Peak/scripts.pory"
	face_down
	step_end

MtDrake_Peak_EventScript_Sign_Text_0:
# 11 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Mt. Drake\n"
	.string "The peak. The summit cave is above.$"

MtDrake_Peak_EventScript_Guardian_Text_0:
# 19 "data/maps/MtDrake_Peak/scripts.pory"
	.string "The dragon giant waits at the top,\n"
	.string "Outsider. Be ready.$"

MtDrake_Peak_EventScript_Guardian_Text_1:
# 24 "data/maps/MtDrake_Peak/scripts.pory"
	.string "I am Alric, guardian of the summit. The\n"
	.string "dragon giant waits above, and I can't\l"
	.string "let you go to it. Not yet, Outsider.\p"
	.string "Four giants sleep below us: thunder,\n"
	.string "rock, steel and ice. Face all four. Then\l"
	.string "come back to me.$"

MtDrake_Peak_EventScript_Guardian_Text_2:
# 28 "data/maps/MtDrake_Peak/scripts.pory"
	.string "You've faced thunder, rock, steel and\n"
	.string "ice. Every guardian in Tiksi has sent\l"
	.string "word of you, Outsider.\p"
	.string "I am Alric, guardian of the summit. The\n"
	.string "last giant is above us, and I am the last\l"
	.string "door.\p"
	.string "Are you ready?$"

MtDrake_Peak_EventScript_Guardian_Text_3:
# 30 "data/maps/MtDrake_Peak/scripts.pory"
	.string "Rest, then. The mountain isn't going\n"
	.string "anywhere, Outsider.$"

MtDrake_Peak_EventScript_Guardian_Text_4:
# 35 "data/maps/MtDrake_Peak/scripts.pory"
	.string "The old trail climbs from here to the\n"
	.string "summit. Climb well, Outsider.$"

MtDrake_Peak_Text_GuardianDefeat::
# 48 "data/maps/MtDrake_Peak/scripts.pory"
	.string "In all my years… nobody from over the\n"
	.string "water has ever stood where you're\l"
	.string "standing.$"
