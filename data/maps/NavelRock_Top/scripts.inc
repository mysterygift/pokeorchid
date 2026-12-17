NavelRock_Top_MapScripts::
	.byte 0


NavelRock_Top_EventScript_Scene::
# 5 "data/maps/NavelRock_Top/scripts.pory"
	lockall
# 6 "data/maps/NavelRock_Top/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 7 "data/maps/NavelRock_Top/scripts.pory"
	waitmovement 0
# 8 "data/maps/NavelRock_Top/scripts.pory"
	msgbox NavelRock_Top_EventScript_Scene_Text_0
# 9 "data/maps/NavelRock_Top/scripts.pory"
	applymovement LOCALID_NAVEL_TOP_PELL, Common_Movement_FaceDown
# 10 "data/maps/NavelRock_Top/scripts.pory"
	waitmovement 0
# 11 "data/maps/NavelRock_Top/scripts.pory"
	playse SE_PIN
# 12 "data/maps/NavelRock_Top/scripts.pory"
	applymovement LOCALID_NAVEL_TOP_PELL, Common_Movement_ExclamationMark
# 13 "data/maps/NavelRock_Top/scripts.pory"
	waitmovement 0
# 14 "data/maps/NavelRock_Top/scripts.pory"
	msgbox NavelRock_Top_EventScript_Scene_Text_1
# 15 "data/maps/NavelRock_Top/scripts.pory"
	trainerbattle_no_intro TRAINER_PELL, NavelRock_Top_Text_PellDefeat
# 16 "data/maps/NavelRock_Top/scripts.pory"
	applymovement LOCALID_NAVEL_TOP_QUIST, Common_Movement_FaceRight
# 17 "data/maps/NavelRock_Top/scripts.pory"
	waitmovement 0
# 18 "data/maps/NavelRock_Top/scripts.pory"
	msgbox NavelRock_Top_EventScript_Scene_Text_2
# 19 "data/maps/NavelRock_Top/scripts.pory"
	trainerbattle_no_intro TRAINER_QUIST, NavelRock_Top_Text_QuistDefeat
# 20 "data/maps/NavelRock_Top/scripts.pory"
	msgbox NavelRock_Top_EventScript_Scene_Text_3
# 21 "data/maps/NavelRock_Top/scripts.pory"
	closemessage
# 22 "data/maps/NavelRock_Top/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 23 "data/maps/NavelRock_Top/scripts.pory"
	playse SE_EXIT
# 24 "data/maps/NavelRock_Top/scripts.pory"
	removeobject LOCALID_NAVEL_TOP_PELL
# 25 "data/maps/NavelRock_Top/scripts.pory"
	removeobject LOCALID_NAVEL_TOP_QUIST
# 26 "data/maps/NavelRock_Top/scripts.pory"
	delay 30
# 27 "data/maps/NavelRock_Top/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 28 "data/maps/NavelRock_Top/scripts.pory"
	applymovement LOCALID_NAVEL_TOP_LANCE, NavelRock_Top_Movement_LanceDown
# 29 "data/maps/NavelRock_Top/scripts.pory"
	waitmovement 0
# 30 "data/maps/NavelRock_Top/scripts.pory"
	msgbox NavelRock_Top_EventScript_Scene_Text_4
# 31 "data/maps/NavelRock_Top/scripts.pory"
	closemessage
# 32 "data/maps/NavelRock_Top/scripts.pory"
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
# 33 "data/maps/NavelRock_Top/scripts.pory"
	waitmoncry
# 34 "data/maps/NavelRock_Top/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 35 "data/maps/NavelRock_Top/scripts.pory"
	removeobject LOCALID_NAVEL_TOP_LANCE
# 36 "data/maps/NavelRock_Top/scripts.pory"
	setflag FLAG_SEVII_NINE_LANCE_LEFT
# 37 "data/maps/NavelRock_Top/scripts.pory"
	setvar VAR_SEVII_NINE, SEVII_NINE_GYM_OPEN
# 38 "data/maps/NavelRock_Top/scripts.pory"
	delay 30
# 39 "data/maps/NavelRock_Top/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 40 "data/maps/NavelRock_Top/scripts.pory"
	releaseall
	end


# 44 "data/maps/NavelRock_Top/scripts.pory"
NavelRock_Top_Movement_LanceDown:
# 45 "data/maps/NavelRock_Top/scripts.pory"
	walk_down
# 45 "data/maps/NavelRock_Top/scripts.pory"
	walk_down
# 45 "data/maps/NavelRock_Top/scripts.pory"
	walk_down
# 45 "data/maps/NavelRock_Top/scripts.pory"
	walk_down
# 46 "data/maps/NavelRock_Top/scripts.pory"
	face_down
	step_end

NavelRock_Top_EventScript_Lance::
# 58 "data/maps/NavelRock_Top/scripts.pory"
	lock
# 59 "data/maps/NavelRock_Top/scripts.pory"
	msgbox NavelRock_Top_EventScript_Lance_Text_0
# 60 "data/maps/NavelRock_Top/scripts.pory"
	release
	end


NavelRock_Top_EventScript_Nest::
# 65 "data/maps/NavelRock_Top/scripts.pory"
	msgbox NavelRock_Top_EventScript_Nest_Text_0, MSGBOX_SIGN
	return


NavelRock_Top_EventScript_Scene_Text_0:
# 8 "data/maps/NavelRock_Top/scripts.pory"
	.string "Lance: I won't say it again. There's\n"
	.string "nothing up here. The nest has been\l"
	.string "empty for a hundred years.\p"
	.string "Pell: We're not here for the nest. We're\n"
	.string "here for the stone. We have tickets!\p"
	.string "Lance: A ticket gets you up a ladder. It\n"
	.string "doesn't make this place yours.$"

NavelRock_Top_EventScript_Scene_Text_1:
# 14 "data/maps/NavelRock_Top/scripts.pory"
	.string "Pell: Another one? Look, kid, we've got\n"
	.string "two readings left. Stand back and you\l"
	.string "won't get hurt.$"

NavelRock_Top_EventScript_Scene_Text_2:
# 18 "data/maps/NavelRock_Top/scripts.pory"
	.string "Quist: Pell, don't be dramatic. I'll take\n"
	.string "this. My readings were all done anyway.$"

NavelRock_Top_EventScript_Scene_Text_3:
# 20 "data/maps/NavelRock_Top/scripts.pory"
	.string "Quist: Fine. We've got what we came for.\n"
	.string "The boss will want to see these\l"
	.string "numbers.\p"
	.string "Pell: The stone here could power a city.\n"
	.string "All of it wasted on a nest.$"

NavelRock_Top_EventScript_Scene_Text_4:
# 30 "data/maps/NavelRock_Top/scripts.pory"
	.string "Lance: Thank you. They've been up and\n"
	.string "down this Rock for a week, with their\l"
	.string "tape measures and their boxes.\p"
	.string "I'd have thrown them off, but I'd rather\n"
	.string "the Rock didn't remember me that way.\p"
	.string "You're the Champion of Tosa. The whole\n"
	.string "village has been telling me. And you've\l"
	.string "seven of the islands' Badges.\p"
	.string "Then you've come for the eighth. My\n"
	.string "Gym's on the square at the foot of the\l"
	.string "Rock. I've let it sit empty far too long.\p"
	.string "I'll be waiting at the end of the hall.\n"
	.string "Walk softly. My dragons are light\l"
	.string "sleepers.$"

NavelRock_Top_EventScript_Lance_Text_0:
# 59 "data/maps/NavelRock_Top/scripts.pory"
	.string "Lance: Not now, please. I'll deal with\n"
	.string "these two first.$"

NavelRock_Top_EventScript_Nest_Text_0:
# 65 "data/maps/NavelRock_Top/scripts.pory"
	.string "It's a great hollow of woven branches,\n"
	.string "bleached white by the sun. Something\l"
	.string "enormous once slept here.\p"
	.string "There's nothing in it but a few red\n"
	.string "threads, caught in the weave.$"

NavelRock_Top_Text_PellDefeat::
# 49 "data/maps/NavelRock_Top/scripts.pory"
	.string "My instruments! Mind the instruments!$"

NavelRock_Top_Text_QuistDefeat::
# 53 "data/maps/NavelRock_Top/scripts.pory"
	.string "Our numbers are still good, you know.$"
