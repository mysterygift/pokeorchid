UbeCity_SilphCo_3F_MapScripts::
# 5 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, UbeCity_SilphCo_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

UbeCity_SilphCo_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_IMPOSTOR_FLED, UbeCity_SilphCo_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
UbeCity_SilphCo_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 9 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	goto_if_unset FLAG_LODGE_PRESIDENT_FREED, UbeCity_SilphCo_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

UbeCity_SilphCo_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 7 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto UbeCity_SilphCo_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

UbeCity_SilphCo_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 10 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	setflag FLAG_TEMP_1
	return


UbeCity_SilphCo_3F_EventScript_Confront::
# 17 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	lockall
# 18 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	setvar VAR_TEMP_1, 1
# 19 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	playse SE_PIN
# 20 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	applymovement LOCALID_UBE_SILPH_IMPOSTOR, Common_Movement_ExclamationMark
# 21 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	waitmovement 0
# 22 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Confront_Text_0
# 23 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	closemessage
# 24 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	applymovement LOCALID_UBE_SILPH_IMPOSTOR, UbeCity_SilphCo_3F_Movement_ToStairs
# 25 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, UbeCity_SilphCo_3F_Movement_FaceLeft
# 26 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	waitmovement 0
# 27 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Confront_Text_1
# 28 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	trainerbattle_no_intro TRAINER_SILPH_IMPOSTOR_UBE, UbeCity_SilphCo_3F_Text_ImpostorDefeat
# 29 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Confront_Text_2
# 30 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	closemessage
# 31 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	applymovement LOCALID_UBE_SILPH_IMPOSTOR, UbeCity_SilphCo_3F_Movement_ToWindow
# 32 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	waitmovement 0
# 33 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 34 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	playse SE_WIN_OPEN
# 35 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	waitse
# 36 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	removeobject LOCALID_UBE_SILPH_IMPOSTOR
# 37 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	setflag FLAG_UBE_SILPH_IMPOSTOR_FLED
# 38 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	playse SE_M_GUST
# 39 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 40 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Confront_Text_3
# 41 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	releaseall
	return


# 48 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
UbeCity_SilphCo_3F_Movement_ToStairs:
# 49 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_right
# 49 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_right
# 49 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_right
# 49 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_right
# 49 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_right
# 50 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	face_right
	step_end

# 53 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
UbeCity_SilphCo_3F_Movement_ToWindow:
# 54 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_fast_left
# 54 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_fast_left
# 54 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_fast_left
# 54 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_fast_left
# 54 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_fast_left
# 54 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_fast_left
# 54 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	walk_fast_left
# 55 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	face_up
	step_end

# 58 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
UbeCity_SilphCo_3F_Movement_FaceLeft:
# 59 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	face_left
	step_end

UbeCity_SilphCo_3F_EventScript_Impostor::
# 64 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Impostor_Text_0, MSGBOX_NPC
	return


UbeCity_SilphCo_3F_EventScript_President::
# 68 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	lock
# 69 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	faceplayer
# 70 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_President_Text_0
# 71 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	release
	return


UbeCity_SilphCo_3F_EventScript_Orders::
# 75 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Orders_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_3F_EventScript_Window::
# 79 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_IMPOSTOR_FLED, UbeCity_SilphCo_3F_EventScript_Window_3
UbeCity_SilphCo_3F_EventScript_Window_2:
# 82 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Window_Text_1, MSGBOX_SIGN
	return

UbeCity_SilphCo_3F_EventScript_Window_1:
# 80 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Window_Text_0, MSGBOX_SIGN
	return

UbeCity_SilphCo_3F_EventScript_Window_3:
# 79 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	goto_if_unset FLAG_LODGE_PRESIDENT_FREED, UbeCity_SilphCo_3F_EventScript_Window_1
	goto UbeCity_SilphCo_3F_EventScript_Window_2


UbeCity_SilphCo_3F_EventScript_Chart::
# 87 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Chart_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_3F_EventScript_Tea::
# 91 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	goto_if_set FLAG_LODGE_PRESIDENT_FREED, UbeCity_SilphCo_3F_EventScript_Tea_1
# 94 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Tea_Text_1, MSGBOX_SIGN
	return

UbeCity_SilphCo_3F_EventScript_Tea_1:
# 92 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Tea_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_3F_EventScript_Cable::
# 99 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	msgbox UbeCity_SilphCo_3F_EventScript_Cable_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_3F_EventScript_Confront_Text_0:
# 22 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "Who let you up? This floor is closed. I\n"
	.string "closed it, because I'm the President. Of\l"
	.string "Silph. Obviously.$"

UbeCity_SilphCo_3F_EventScript_Confront_Text_1:
# 27 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "A Trainer! Silph loves Trainers. We make\n"
	.string "the round things for you. Poké Balls!\l"
	.string "And the… the duck.\p"
	.string "Porygon. Is that a duck? It doesn't\n"
	.string "matter.\p"
	.string "You've seen quite enough of my office,\n"
	.string "I think.$"

UbeCity_SilphCo_3F_EventScript_Confront_Text_2:
# 29 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "It was the tea, wasn't it? Milk or lemon.\n"
	.string "Who can remember a thing like that?\p"
	.string "I'd love to stay and talk about Silph.\n"
	.string "Truly. Goodbye!$"

UbeCity_SilphCo_3F_EventScript_Confront_Text_3:
# 40 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "He went out of the window, still in the\n"
	.string "suit. Snow is blowing in onto the carpet.$"

UbeCity_SilphCo_3F_EventScript_Impostor_Text_0:
# 64 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "The President is busy. Come back never.$"

UbeCity_SilphCo_3F_EventScript_President_Text_0:
# 70 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "Outsider! Come in. The window's mended,\n"
	.string "and the tea's made properly. Black, no\l"
	.string "sugar, as it always was.\p"
	.string "I've cancelled the cable and I've told\n"
	.string "Saffron everything. But the machine\l"
	.string "had already gone before I got back.\p"
	.string "It went north, up Mt. Drake.$"

UbeCity_SilphCo_3F_EventScript_Orders_Text_0:
# 75 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "Orders lie on the desk. Four drums of\n"
	.string "armoured cable, to be taken to the foot\l"
	.string "of Mt. Drake. One signal set of the kind\l"
	.string "Silph built for the mines, to be set up\l"
	.string "“wherever the buyer wishes”.\p"
	.string "Both are signed by the President, in his\n"
	.string "own hand. The pen has pressed very\l"
	.string "hard.$"

UbeCity_SilphCo_3F_EventScript_Window_Text_0:
# 80 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "The window's been left open. The cold\n"
	.string "pours in.$"

UbeCity_SilphCo_3F_EventScript_Window_Text_1:
# 82 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "You can see the whole of Ube from up\n"
	.string "here, and the snow on Mt. Drake behind\l"
	.string "it.$"

UbeCity_SilphCo_3F_EventScript_Chart_Text_0:
# 87 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "A chart of Tiksi's coast. Somebody has\n"
	.string "ringed the beach on Route 401 in red\l"
	.string "pencil.$"

UbeCity_SilphCo_3F_EventScript_Tea_Text_0:
# 92 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "A cup of black tea, still hot.$"

UbeCity_SilphCo_3F_EventScript_Tea_Text_1:
# 94 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "A cup of tea, gone cold. Milk, lemon and\n"
	.string "three sugars, all in the one cup. Nobody\l"
	.string "has drunk any of it.$"

UbeCity_SilphCo_3F_EventScript_Cable_Text_0:
# 99 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "A drum of heavy cable, as thick as your\n"
	.string "wrist. There's more of it in this room\l"
	.string "than Silph sells in a year.$"

UbeCity_SilphCo_3F_Text_ImpostorDefeat::
# 44 "data/maps/UbeCity_SilphCo_3F/scripts.pory"
	.string "Running a company is much harder than\n"
	.string "it looks.$"
