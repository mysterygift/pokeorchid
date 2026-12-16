Route401_MapScripts::
# 3 "data/maps/Route401/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/Route401/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_GAVANI
	goto_if 1, Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

Route401_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/Route401/scripts.pory"
	setobjectxyperm LOCALID_GAVANI_GUARDIAN, 16, 28
	return


Route401_EventScript_Sign::
# 11 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route401_EventScript_Npc1::
# 15 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route401_EventScript_Guardian::
# 20 "data/maps/Route401/scripts.pory"
	lock
# 21 "data/maps/Route401/scripts.pory"
	faceplayer
# 22 "data/maps/Route401/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_GAVANI
	goto_if 1, Route401_EventScript_Guardian_2
# 27 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_1, MSGBOX_YESNO
# 28 "data/maps/Route401/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq Route401_EventScript_Guardian_5
# 33 "data/maps/Route401/scripts.pory"
	special HasEnoughMonsForDoubleBattle
# 34 "data/maps/Route401/scripts.pory"
	compare VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS
	goto_if_ne Route401_EventScript_Guardian_8
# 39 "data/maps/Route401/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_GAVANI, Route401_Text_GuardianDefeat
# 40 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_4
# 41 "data/maps/Route401/scripts.pory"
	closemessage
# 42 "data/maps/Route401/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 43 "data/maps/Route401/scripts.pory"
	compare VAR_0x8004, 14
	goto_if_gt Route401_EventScript_Guardian_11
# 46 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_GAVANI_GUARDIAN, Route401_EventScript_Guardian_Movement_1
Route401_EventScript_Guardian_10:
# 48 "data/maps/Route401/scripts.pory"
	waitmovement 0
# 49 "data/maps/Route401/scripts.pory"
	copyobjectxytoperm LOCALID_GAVANI_GUARDIAN
# 50 "data/maps/Route401/scripts.pory"
	release
	return

Route401_EventScript_Guardian_2:
# 23 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_0
# 24 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_5:
# 29 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_2
# 30 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_8:
# 35 "data/maps/Route401/scripts.pory"
	msgbox Route401_EventScript_Guardian_Text_3
# 36 "data/maps/Route401/scripts.pory"
	release
	end

Route401_EventScript_Guardian_11:
# 44 "data/maps/Route401/scripts.pory"
	applymovement LOCALID_GAVANI_GUARDIAN, Route401_EventScript_Guardian_Movement_0
	goto Route401_EventScript_Guardian_10


# 44 "data/maps/Route401/scripts.pory"
Route401_EventScript_Guardian_Movement_0:
# 44 "data/maps/Route401/scripts.pory"
	walk_left
# 44 "data/maps/Route401/scripts.pory"
	walk_left
# 44 "data/maps/Route401/scripts.pory"
	face_down
	step_end

# 46 "data/maps/Route401/scripts.pory"
Route401_EventScript_Guardian_Movement_1:
# 46 "data/maps/Route401/scripts.pory"
	walk_right
# 46 "data/maps/Route401/scripts.pory"
	walk_right
# 46 "data/maps/Route401/scripts.pory"
	face_down
	step_end

Route401_EventScript_Sign_Text_0:
# 11 "data/maps/Route401/scripts.pory"
	.string "Route 401$"

Route401_EventScript_Npc1_Text_0:
# 15 "data/maps/Route401/scripts.pory"
	.string "You came on that boat, Outsider?\n"
	.string "Nobody comes to Tiksi on purpose.\l"
	.string "Furong's just east of here, if you need\l"
	.string "a bed.$"

Route401_EventScript_Guardian_Text_0:
# 23 "data/maps/Route401/scripts.pory"
	.string "The thunder giant is restless tonight\n"
	.string "and every night. Tread carefully,\l"
	.string "Outsider.$"

Route401_EventScript_Guardian_Text_1:
# 27 "data/maps/Route401/scripts.pory"
	.string "Stop there, Outsider. I am Ines,\n"
	.string "guardian of Gavani Path.\p"
	.string "The thunder giant has come home to its\n"
	.string "cave. Our elders swore to keep people\l"
	.string "from it, and I keep their word.\p"
	.string "Nobody passes on a promise. They pass\n"
	.string "by beating me, two Pokémon against two.\l"
	.string "Will you try?$"

Route401_EventScript_Guardian_Text_2:
# 29 "data/maps/Route401/scripts.pory"
	.string "Then keep to the road, Outsider. There's\n"
	.string "no shame in it.$"

Route401_EventScript_Guardian_Text_3:
# 35 "data/maps/Route401/scripts.pory"
	.string "You'll need two Pokémon fit to battle,\n"
	.string "Outsider. Come back when you have them.$"

Route401_EventScript_Guardian_Text_4:
# 40 "data/maps/Route401/scripts.pory"
	.string "You didn't flinch. Go in, then, Outsider.\n"
	.string "Keep clear of its sparks.$"

Route401_Text_GuardianDefeat::
# 53 "data/maps/Route401/scripts.pory"
	.string "The storm breaks on you, and you're\n"
	.string "still standing…$"
