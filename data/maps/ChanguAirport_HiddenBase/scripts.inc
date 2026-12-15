ChanguAirport_HiddenBase_MapScripts::
# 8 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguAirport_HiddenBase_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 15 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChanguAirport_HiddenBase_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

ChanguAirport_HiddenBase_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	goto_if_set FLAG_CHANGU_BASE_ENTRANCE_DONE, ChanguAirport_HiddenBase_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

ChanguAirport_HiddenBase_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 10 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	setobjectxyperm LOCALID_CHANGU_BASE_GRUNT_F, 19, 3
# 11 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	setobjectmovementtype LOCALID_CHANGU_BASE_GRUNT_F, MOVEMENT_TYPE_FACE_LEFT
# 12 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	setvar VAR_TEMP_0, 1
	return

ChanguAirport_HiddenBase_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 16 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, ChanguAirport_HiddenBase_EventScript_EntranceScene
	.2byte 0


ChanguAirport_HiddenBase_EventScript_EntranceScene::
# 21 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	lockall
# 22 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	setvar VAR_TEMP_0, 1
# 23 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	delay 16
# 25 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_M, ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_0
# 26 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement 0
# 27 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	playse SE_PIN
# 28 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_M, Common_Movement_ExclamationMark
# 29 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement 0
# 30 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_M, Common_Movement_Delay48
# 31 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement 0
# 32 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	msgbox ChanguAirport_HiddenBase_EventScript_EntranceScene_Text_0
# 33 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	msgbox ChanguAirport_HiddenBase_EventScript_EntranceScene_Text_1
# 34 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	closemessage
# 36 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_M, ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_1
# 37 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement 0
# 38 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	playse SE_BANG
# 39 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_F, ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_2
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_M, ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_3
# 41 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement LOCALID_CHANGU_BASE_GRUNT_F
# 42 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement LOCALID_CHANGU_BASE_GRUNT_M
# 43 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	removeobject LOCALID_CHANGU_BASE_GRUNT_M
# 44 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	delay 24
# 45 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_F, ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_0
# 46 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement 0
# 47 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	delay 16
# 49 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_F, ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_4
# 50 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement 0
# 51 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	msgbox ChanguAirport_HiddenBase_Text_GruntFIntro
# 52 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	trainerbattle_no_intro TRAINER_CHANGU_BASE_GRUNT, ChanguAirport_HiddenBase_Text_GruntFDefeat
# 53 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	msgbox ChanguAirport_HiddenBase_EventScript_EntranceScene_Text_2
# 54 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	closemessage
# 55 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	applymovement LOCALID_CHANGU_BASE_GRUNT_F, ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_5
# 56 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	waitmovement 0
# 57 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	setobjectxyperm LOCALID_CHANGU_BASE_GRUNT_F, 19, 3
# 58 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	setobjectmovementtype LOCALID_CHANGU_BASE_GRUNT_F, MOVEMENT_TYPE_FACE_LEFT
# 59 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	setflag FLAG_CHANGU_BASE_ENTRANCE_DONE
# 60 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	releaseall
	end


ChanguAirport_HiddenBase_EventScript_GruntF::
# 65 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	trainerbattle_single TRAINER_CHANGU_BASE_GRUNT, ChanguAirport_HiddenBase_Text_GruntFIntro, ChanguAirport_HiddenBase_Text_GruntFDefeat
# 66 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	msgbox ChanguAirport_HiddenBase_EventScript_GruntF_Text_0, MSGBOX_AUTOCLOSE
	return


# 25 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_0:
# 25 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	face_up
	step_end

# 36 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_1:
# 36 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	face_down
# 36 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_in_place_faster_down
	step_end

# 39 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_2:
# 39 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	lock_facing_direction
# 39 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	jump_down
# 39 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_fast_right
# 39 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	unlock_facing_direction
# 39 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	face_left
	step_end

# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_3:
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	delay_8
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_down
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_down
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
# 40 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_faster_left
	step_end

# 49 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_4:
# 49 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_left
# 49 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_up
# 49 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_up
# 49 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_up
	step_end

# 55 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
ChanguAirport_HiddenBase_EventScript_EntranceScene_Movement_5:
# 55 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	walk_right
# 55 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	face_left
	step_end

ChanguAirport_HiddenBase_EventScript_EntranceScene_Text_0:
# 32 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	.string "Grunt: You again?! How did you find this\n"
	.string "place?\p"
	.string "You're a persistent little cockroach,\n"
	.string "you know that?$"

ChanguAirport_HiddenBase_EventScript_EntranceScene_Text_1:
# 33 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	.string "Grunt: Forget this. I'm not getting\n"
	.string "caught down here! Out of my way!$"

ChanguAirport_HiddenBase_EventScript_EntranceScene_Text_2:
# 53 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	.string "Grunt: Ugh, fine! Go on, then. See how\n"
	.string "far you get.$"

ChanguAirport_HiddenBase_EventScript_GruntF_Text_0:
# 66 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	.string "Grunt: He just left me here! Some\n"
	.string "teammate he turned out to be.$"

ChanguAirport_HiddenBase_Text_GruntFIntro::
# 69 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	.string "Grunt: You're gonna regret messing with\n"
	.string "Team Torrent!$"

ChanguAirport_HiddenBase_Text_GruntFDefeat::
# 73 "data/maps/ChanguAirport_HiddenBase/scripts.pory"
	.string "Grunt: Ow! Okay, okay, you win!$"
