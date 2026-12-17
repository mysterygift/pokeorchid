FrigoCave_Exterior_MapScripts::
# 3 "data/maps/FrigoCave_Exterior/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FrigoCave_Exterior_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FrigoCave_Exterior_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/FrigoCave_Exterior/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FRIGO
	goto_if 1, FrigoCave_Exterior_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

FrigoCave_Exterior_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/FrigoCave_Exterior/scripts.pory"
	setobjectxyperm LOCALID_FRIGO_GUARDIAN, 17, 8
	return


FrigoCave_Exterior_EventScript_Sign::
# 11 "data/maps/FrigoCave_Exterior/scripts.pory"
	msgbox FrigoCave_Exterior_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


FrigoCave_Exterior_EventScript_Npc1::
# 15 "data/maps/FrigoCave_Exterior/scripts.pory"
	msgbox FrigoCave_Exterior_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


FrigoCave_Exterior_EventScript_Guardian::
# 20 "data/maps/FrigoCave_Exterior/scripts.pory"
	lock
# 21 "data/maps/FrigoCave_Exterior/scripts.pory"
	faceplayer
# 22 "data/maps/FrigoCave_Exterior/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FRIGO
	goto_if 1, FrigoCave_Exterior_EventScript_Guardian_2
# 27 "data/maps/FrigoCave_Exterior/scripts.pory"
	msgbox FrigoCave_Exterior_EventScript_Guardian_Text_1, MSGBOX_YESNO
# 28 "data/maps/FrigoCave_Exterior/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FrigoCave_Exterior_EventScript_Guardian_5
# 33 "data/maps/FrigoCave_Exterior/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_FRIGO, FrigoCave_Exterior_Text_GuardianDefeat
# 34 "data/maps/FrigoCave_Exterior/scripts.pory"
	msgbox FrigoCave_Exterior_EventScript_Guardian_Text_3
# 35 "data/maps/FrigoCave_Exterior/scripts.pory"
	closemessage
# 36 "data/maps/FrigoCave_Exterior/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 37 "data/maps/FrigoCave_Exterior/scripts.pory"
	compare VAR_0x8004, 15
	goto_if_gt FrigoCave_Exterior_EventScript_Guardian_8
# 40 "data/maps/FrigoCave_Exterior/scripts.pory"
	applymovement LOCALID_FRIGO_GUARDIAN, FrigoCave_Exterior_EventScript_Guardian_Movement_1
FrigoCave_Exterior_EventScript_Guardian_7:
# 42 "data/maps/FrigoCave_Exterior/scripts.pory"
	waitmovement 0
# 43 "data/maps/FrigoCave_Exterior/scripts.pory"
	copyobjectxytoperm LOCALID_FRIGO_GUARDIAN
# 44 "data/maps/FrigoCave_Exterior/scripts.pory"
	release
	return

FrigoCave_Exterior_EventScript_Guardian_2:
# 23 "data/maps/FrigoCave_Exterior/scripts.pory"
	msgbox FrigoCave_Exterior_EventScript_Guardian_Text_0
# 24 "data/maps/FrigoCave_Exterior/scripts.pory"
	release
	end

FrigoCave_Exterior_EventScript_Guardian_5:
# 29 "data/maps/FrigoCave_Exterior/scripts.pory"
	msgbox FrigoCave_Exterior_EventScript_Guardian_Text_2
# 30 "data/maps/FrigoCave_Exterior/scripts.pory"
	release
	end

FrigoCave_Exterior_EventScript_Guardian_8:
# 38 "data/maps/FrigoCave_Exterior/scripts.pory"
	applymovement LOCALID_FRIGO_GUARDIAN, FrigoCave_Exterior_EventScript_Guardian_Movement_0
	goto FrigoCave_Exterior_EventScript_Guardian_7


# 38 "data/maps/FrigoCave_Exterior/scripts.pory"
FrigoCave_Exterior_EventScript_Guardian_Movement_0:
# 38 "data/maps/FrigoCave_Exterior/scripts.pory"
	walk_left
# 38 "data/maps/FrigoCave_Exterior/scripts.pory"
	walk_left
# 38 "data/maps/FrigoCave_Exterior/scripts.pory"
	face_down
	step_end

# 40 "data/maps/FrigoCave_Exterior/scripts.pory"
FrigoCave_Exterior_EventScript_Guardian_Movement_1:
# 40 "data/maps/FrigoCave_Exterior/scripts.pory"
	walk_right
# 40 "data/maps/FrigoCave_Exterior/scripts.pory"
	walk_right
# 40 "data/maps/FrigoCave_Exterior/scripts.pory"
	face_down
	step_end

FrigoCave_Exterior_EventScript_Sign_Text_0:
# 11 "data/maps/FrigoCave_Exterior/scripts.pory"
	.string "Frigo Cave\n"
	.string "A deep cave where Regice resides, off\l"
	.string "the coast of Tiksi's north shore.$"

FrigoCave_Exterior_EventScript_Npc1_Text_0:
# 15 "data/maps/FrigoCave_Exterior/scripts.pory"
	.string "The sea's gone cold out here, Outsider,\n"
	.string "colder every day. Something in that\l"
	.string "cave is chilling the whole shore.$"

FrigoCave_Exterior_EventScript_Guardian_Text_0:
# 23 "data/maps/FrigoCave_Exterior/scripts.pory"
	.string "If your fingers go numb, turn round,\n"
	.string "Outsider. The cave will wait.$"

FrigoCave_Exterior_EventScript_Guardian_Text_1:
# 27 "data/maps/FrigoCave_Exterior/scripts.pory"
	.string "You've walked a long way into the cold,\n"
	.string "Outsider. I am Signe. I guard Frigo Cave.\p"
	.string "The ice giant is back inside, and the\n"
	.string "frost has crept further down the road\l"
	.string "every day since.\p"
	.string "I've guarded this shore all my life. I\n"
	.string "won't let you pass unless you beat me.\l"
	.string "Will you battle?$"

FrigoCave_Exterior_EventScript_Guardian_Text_2:
# 29 "data/maps/FrigoCave_Exterior/scripts.pory"
	.string "Go and warm up, Outsider. I'll be here.$"

FrigoCave_Exterior_EventScript_Guardian_Text_3:
# 34 "data/maps/FrigoCave_Exterior/scripts.pory"
	.string "Go in, Outsider. Don't make me regret\n"
	.string "letting you pass.$"

FrigoCave_Exterior_Text_GuardianDefeat::
# 47 "data/maps/FrigoCave_Exterior/scripts.pory"
	.string "So there's some warmth in you after all…$"
