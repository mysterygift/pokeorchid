Route403_MapScripts::
# 3 "data/maps/Route403/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route403_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route403_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/Route403/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_REGOLIS
	goto_if 1, Route403_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

Route403_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/Route403/scripts.pory"
	setobjectxyperm LOCALID_REGOLIS_GUARDIAN, 17, 4
	return


Route403_EventScript_Sign::
# 11 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route403_EventScript_Npc1::
# 15 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route403_EventScript_Guardian::
# 20 "data/maps/Route403/scripts.pory"
	lock
# 21 "data/maps/Route403/scripts.pory"
	faceplayer
# 22 "data/maps/Route403/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_REGOLIS
	goto_if 1, Route403_EventScript_Guardian_2
# 27 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Guardian_Text_1, MSGBOX_YESNO
# 28 "data/maps/Route403/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq Route403_EventScript_Guardian_5
# 33 "data/maps/Route403/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_REGOLIS, Route403_Text_GuardianDefeat
# 34 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Guardian_Text_3
# 35 "data/maps/Route403/scripts.pory"
	closemessage
# 36 "data/maps/Route403/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 37 "data/maps/Route403/scripts.pory"
	compare VAR_0x8004, 15
	goto_if_gt Route403_EventScript_Guardian_8
# 40 "data/maps/Route403/scripts.pory"
	applymovement LOCALID_REGOLIS_GUARDIAN, Route403_EventScript_Guardian_Movement_1
Route403_EventScript_Guardian_7:
# 42 "data/maps/Route403/scripts.pory"
	waitmovement 0
# 43 "data/maps/Route403/scripts.pory"
	copyobjectxytoperm LOCALID_REGOLIS_GUARDIAN
# 44 "data/maps/Route403/scripts.pory"
	release
	return

Route403_EventScript_Guardian_2:
# 23 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Guardian_Text_0
# 24 "data/maps/Route403/scripts.pory"
	release
	end

Route403_EventScript_Guardian_5:
# 29 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Guardian_Text_2
# 30 "data/maps/Route403/scripts.pory"
	release
	end

Route403_EventScript_Guardian_8:
# 38 "data/maps/Route403/scripts.pory"
	applymovement LOCALID_REGOLIS_GUARDIAN, Route403_EventScript_Guardian_Movement_0
	goto Route403_EventScript_Guardian_7


# 38 "data/maps/Route403/scripts.pory"
Route403_EventScript_Guardian_Movement_0:
# 38 "data/maps/Route403/scripts.pory"
	walk_left
# 38 "data/maps/Route403/scripts.pory"
	walk_left
# 38 "data/maps/Route403/scripts.pory"
	face_down
	step_end

# 40 "data/maps/Route403/scripts.pory"
Route403_EventScript_Guardian_Movement_1:
# 40 "data/maps/Route403/scripts.pory"
	walk_right
# 40 "data/maps/Route403/scripts.pory"
	walk_right
# 40 "data/maps/Route403/scripts.pory"
	face_down
	step_end

Route403_EventScript_Sign_Text_0:
# 11 "data/maps/Route403/scripts.pory"
	.string "Route 403$"

Route403_EventScript_Npc1_Text_0:
# 15 "data/maps/Route403/scripts.pory"
	.string "The shrine up north sits in the middle\n"
	.string "of a desert. We don't go near it,\l"
	.string "Outsider.$"

Route403_EventScript_Guardian_Text_0:
# 23 "data/maps/Route403/scripts.pory"
	.string "Touch nothing in there but the giant,\n"
	.string "Outsider. The shrine is as our\l"
	.string "ancestors found it.$"

Route403_EventScript_Guardian_Text_1:
# 27 "data/maps/Route403/scripts.pory"
	.string "That's far enough, Outsider. I am Tomas,\n"
	.string "guardian of Regolis Shrine.\p"
	.string "Behind me is a place older than Tiksi. No\n"
	.string "hand has changed it, and the rock giant\l"
	.string "sleeps there once more.\p"
	.string "If you mean to wake it, you'll come\n"
	.string "through me first. Are you ready?$"

Route403_EventScript_Guardian_Text_2:
# 29 "data/maps/Route403/scripts.pory"
	.string "Sensible. The stone will still be here\n"
	.string "tomorrow, Outsider.$"

Route403_EventScript_Guardian_Text_3:
# 34 "data/maps/Route403/scripts.pory"
	.string "I've stood here forty years and never\n"
	.string "stepped aside. Go on, Outsider.$"

Route403_Text_GuardianDefeat::
# 47 "data/maps/Route403/scripts.pory"
	.string "Like wind on stone… You've worn me down.$"
