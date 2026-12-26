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


Route403_EventScript_Barnabas::
# 52 "data/maps/Route403/scripts.pory"
	trainerbattle_single TRAINER_BARNABAS, Route403_Text_BarnabasIntro, Route403_Text_BarnabasDefeat
# 53 "data/maps/Route403/scripts.pory"
	msgbox Route403_Text_BarnabasPost, MSGBOX_AUTOCLOSE
	return


Route403_EventScript_Petra::
# 69 "data/maps/Route403/scripts.pory"
	trainerbattle_single TRAINER_PETRA, Route403_Text_PetraIntro, Route403_Text_PetraDefeat
# 70 "data/maps/Route403/scripts.pory"
	msgbox Route403_Text_PetraPost, MSGBOX_AUTOCLOSE
	return


Route403_EventScript_Dov::
# 86 "data/maps/Route403/scripts.pory"
	trainerbattle_single TRAINER_DOV, Route403_Text_DovIntro, Route403_Text_DovDefeat
# 87 "data/maps/Route403/scripts.pory"
	msgbox Route403_Text_DovPost, MSGBOX_AUTOCLOSE
	return


Route403_EventScript_Torsten::
# 103 "data/maps/Route403/scripts.pory"
	trainerbattle_single TRAINER_TORSTEN, Route403_Text_TorstenIntro, Route403_Text_TorstenDefeat
# 104 "data/maps/Route403/scripts.pory"
	msgbox Route403_Text_TorstenPost, MSGBOX_AUTOCLOSE
	return


Route403_EventScript_Isidor::
# 120 "data/maps/Route403/scripts.pory"
	trainerbattle_single TRAINER_ISIDOR, Route403_Text_IsidorIntro, Route403_Text_IsidorDefeat
# 121 "data/maps/Route403/scripts.pory"
	msgbox Route403_Text_IsidorPost, MSGBOX_AUTOCLOSE
	return


Route403_EventScript_Arguing::
# 138 "data/maps/Route403/scripts.pory"
	lockall
# 139 "data/maps/Route403/scripts.pory"
	applymovement LOCALID_ROUTE403_GRUNT_M, Route403_EventScript_Arguing_Movement_0
# 140 "data/maps/Route403/scripts.pory"
	applymovement LOCALID_ROUTE403_GRUNT_F, Route403_EventScript_Arguing_Movement_1
# 141 "data/maps/Route403/scripts.pory"
	waitmovement 0
# 142 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Arguing_Text_0
# 143 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Arguing_Text_1
# 144 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Arguing_Text_2
# 145 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Arguing_Text_3
# 146 "data/maps/Route403/scripts.pory"
	closemessage
# 147 "data/maps/Route403/scripts.pory"
	applymovement LOCALID_ROUTE403_GRUNT_F, Route403_EventScript_Arguing_Movement_2
# 148 "data/maps/Route403/scripts.pory"
	waitmovement 0
# 149 "data/maps/Route403/scripts.pory"
	msgbox Route403_EventScript_Arguing_Text_4
# 150 "data/maps/Route403/scripts.pory"
	closemessage
# 151 "data/maps/Route403/scripts.pory"
	applymovement LOCALID_ROUTE403_GRUNT_F, Route403_EventScript_Arguing_Movement_1
# 152 "data/maps/Route403/scripts.pory"
	waitmovement 0
# 153 "data/maps/Route403/scripts.pory"
	releaseall
	return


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

# 139 "data/maps/Route403/scripts.pory"
Route403_EventScript_Arguing_Movement_0:
# 139 "data/maps/Route403/scripts.pory"
	face_right
	step_end

# 140 "data/maps/Route403/scripts.pory"
Route403_EventScript_Arguing_Movement_1:
# 140 "data/maps/Route403/scripts.pory"
	face_left
	step_end

# 147 "data/maps/Route403/scripts.pory"
Route403_EventScript_Arguing_Movement_2:
# 147 "data/maps/Route403/scripts.pory"
	face_down
	step_end

Route403_EventScript_Sign_Text_0:
# 11 "data/maps/Route403/scripts.pory"
	.string "Route 403$"

Route403_EventScript_Npc1_Text_0:
# 15 "data/maps/Route403/scripts.pory"
	.string "The wind never drops past here,\n"
	.string "Outsider. The shrine is at the far end\l"
	.string "of the sand. We don't go near it.$"

Route403_EventScript_Guardian_Text_0:
# 23 "data/maps/Route403/scripts.pory"
	.string "No hand made the shrine, Outsider. The\n"
	.string "sand pours where it likes, unless\l"
	.string "something sits on the crack it drains\l"
	.string "into.\p"
	.string "Touch nothing in there but the boulders\n"
	.string "and the giant.$"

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

Route403_EventScript_Arguing_Text_0:
# 142 "data/maps/Route403/scripts.pory"
	.string "Grunt: Look at it! Sand! Miles of it!\p"
	.string "I joined Torrent to protect the sea.\n"
	.string "That's what it said. Protect the sea.\l"
	.string "And he's got me digging about in a\l"
	.string "desert.$"

Route403_EventScript_Arguing_Text_1:
# 143 "data/maps/Route403/scripts.pory"
	.string "Grunt: Keep your voice down. The boss\n"
	.string "knows what he's doing.$"

Route403_EventScript_Arguing_Text_2:
# 144 "data/maps/Route403/scripts.pory"
	.string "Grunt: Does he? Then why won't he say?\n"
	.string "Ask him what the sea gets out of a hole\l"
	.string "in the sand. Go on. Ask him.$"

Route403_EventScript_Arguing_Text_3:
# 145 "data/maps/Route403/scripts.pory"
	.string "Grunt: …$"

Route403_EventScript_Arguing_Text_4:
# 149 "data/maps/Route403/scripts.pory"
	.string "Grunt: And YOU can stop listening,\n"
	.string "{PLAYER}. This is a private argument.$"

Route403_Text_GuardianDefeat::
# 47 "data/maps/Route403/scripts.pory"
	.string "Like wind on stone… You've worn me down.$"

Route403_Text_BarnabasIntro::
# 56 "data/maps/Route403/scripts.pory"
	.string "Half a wall, Outsider! Half! The other\n"
	.string "half is under your feet. Off it!$"

Route403_Text_BarnabasDefeat::
# 60 "data/maps/Route403/scripts.pory"
	.string "I'm a ruin myself.$"

Route403_Text_BarnabasPost::
# 64 "data/maps/Route403/scripts.pory"
	.string "Nobody in Tiksi knows who built these.\n"
	.string "Nobody lived through it to say. I only\l"
	.string "draw them. Digging is how you get buried\l"
	.string "too.$"

Route403_Text_PetraIntro::
# 73 "data/maps/Route403/scripts.pory"
	.string "Keep your mouth shut out here,\n"
	.string "Outsider. No, really. Sand.$"

Route403_Text_PetraDefeat::
# 77 "data/maps/Route403/scripts.pory"
	.string "Pfah! Told you.$"

Route403_Text_PetraPost::
# 81 "data/maps/Route403/scripts.pory"
	.string "My team runs faster in a sandstorm. Put\n"
	.string "goggles on yours, or the wind will wear\l"
	.string "them down before I do.$"

Route403_Text_DovIntro::
# 90 "data/maps/Route403/scripts.pory"
	.string "People walk in here and don't walk out,\n"
	.string "Outsider. Show me I needn't follow you.$"

Route403_Text_DovDefeat::
# 94 "data/maps/Route403/scripts.pory"
	.string "You'll walk out.$"

Route403_Text_DovPost::
# 98 "data/maps/Route403/scripts.pory"
	.string "That tower's twice as deep as it's tall.\n"
	.string "I keep watch from it. The way north\l"
	.string "goes down again before it goes up.$"

Route403_Text_TorstenIntro::
# 107 "data/maps/Route403/scripts.pory"
	.string "I punch the cliff till one of us gives.\n"
	.string "Today you're the cliff, Outsider!$"

Route403_Text_TorstenDefeat::
# 111 "data/maps/Route403/scripts.pory"
	.string "The cliff won.$"

Route403_Text_TorstenPost::
# 115 "data/maps/Route403/scripts.pory"
	.string "Try the long ledge down the east side if\n"
	.string "you've the water for it. Somebody left a\l"
	.string "thing or two at the end.$"

Route403_Text_IsidorIntro::
# 124 "data/maps/Route403/scripts.pory"
	.string "Dragons sleep under this sand,\n"
	.string "Outsider. Mine are awake!$"

Route403_Text_IsidorDefeat::
# 128 "data/maps/Route403/scripts.pory"
	.string "Back to sleep, then.$"

Route403_Text_IsidorPost::
# 132 "data/maps/Route403/scripts.pory"
	.string "East is the way out, over Route 404.\n"
	.string "North is the shrine. Tomas won't let you\l"
	.string "by for asking nicely.$"
