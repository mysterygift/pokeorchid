DesalinationPlant_MapScripts::
# 3 "data/maps/DesalinationPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 20 "data/maps/DesalinationPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 12 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_CROWD
# 13 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_AT_GATE
	goto_if_eq DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 16 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_IN_HALL
	goto_if_ge DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/DesalinationPlant/scripts.pory"
	setmaplayoutindex LAYOUT_DESALINATION_PLANT_RUIN
# 6 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_GONE
	goto_if_ne DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_9
DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_8:
	end

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 14 "data/maps/DesalinationPlant/scripts.pory"
	setobjectxyperm LOCALID_DESALINATION_HARU, 19, 33
# 15 "data/maps/DesalinationPlant/scripts.pory"
	setobjectmovementtype LOCALID_DESALINATION_HARU, MOVEMENT_TYPE_FACE_LEFT
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 17 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_9:
# 7 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
# 8 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_CROWD
	goto DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_8

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 21 "data/maps/DesalinationPlant/scripts.pory"
	map_script_2 VAR_DESALINATION_STORY, DESALINATION_GONE, DesalinationPlant_EventScript_Afterwards
	.2byte 0


DesalinationPlant_EventScript_Sign::
# 26 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_EventScript_Sign_1
# 29 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_1, MSGBOX_SIGN
	return

DesalinationPlant_EventScript_Sign_1:
# 27 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_EventScript_BoilerDoor::
# 34 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_BoilerDoor_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_EventScript_AtTheGate::
# 39 "data/maps/DesalinationPlant/scripts.pory"
	lockall
# 40 "data/maps/DesalinationPlant/scripts.pory"
	playse SE_PIN
# 41 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_0
# 42 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 43 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 44 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 45 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_0
# 46 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 47 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 48 "data/maps/DesalinationPlant/scripts.pory"
	special SpawnCameraObject
# 49 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_AtTheGate_Movement_2
# 50 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 51 "data/maps/DesalinationPlant/scripts.pory"
	delay 50
# 52 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_AtTheGate_Movement_3
# 53 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 54 "data/maps/DesalinationPlant/scripts.pory"
	special RemoveCameraObject
# 55 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_4
# 56 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 57 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_1
# 58 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_2
# 59 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 60 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_5
# 61 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 62 "data/maps/DesalinationPlant/scripts.pory"
	copyobjectxytoperm LOCALID_DESALINATION_HARU
# 63 "data/maps/DesalinationPlant/scripts.pory"
	setvar VAR_DESALINATION_STORY, DESALINATION_AT_GATE
# 64 "data/maps/DesalinationPlant/scripts.pory"
	releaseall
	return


DesalinationPlant_EventScript_Haru::
# 68 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Haru_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Scientist::
# 72 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Worker::
# 76 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Worker_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Grunt1::
# 80 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_1, DesalinationPlant_EventScript_Grunt1_Text_0, DesalinationPlant_EventScript_Grunt1_Text_1
# 81 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_EventScript_Grunt2::
# 85 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_2, DesalinationPlant_EventScript_Grunt2_Text_0, DesalinationPlant_EventScript_Grunt2_Text_1
# 86 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_EventScript_Grunt3::
# 90 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_3, DesalinationPlant_EventScript_Grunt3_Text_0, DesalinationPlant_EventScript_Grunt3_Text_1
# 91 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt3_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_EventScript_Afterwards::
# 96 "data/maps/DesalinationPlant/scripts.pory"
	lockall
# 97 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 98 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 99 "data/maps/DesalinationPlant/scripts.pory"
	delay 60
# 100 "data/maps/DesalinationPlant/scripts.pory"
	special SpawnCameraObject
# 101 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_Afterwards_Movement_0
# 102 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 103 "data/maps/DesalinationPlant/scripts.pory"
	delay 90
# 104 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_Afterwards_Movement_1
# 105 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 106 "data/maps/DesalinationPlant/scripts.pory"
	special RemoveCameraObject
# 107 "data/maps/DesalinationPlant/scripts.pory"
	delay 30
# 108 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Afterwards_Text_0
# 109 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 110 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_SURVIVOR, DesalinationPlant_EventScript_Afterwards_Movement_2
# 111 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 112 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_Afterwards_Movement_3
# 113 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 114 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Afterwards_Text_1
# 115 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 116 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_Afterwards_Movement_4
# 117 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_Afterwards_Movement_5
# 118 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 119 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Afterwards_Text_2
# 120 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 121 "data/maps/DesalinationPlant/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 122 "data/maps/DesalinationPlant/scripts.pory"
	setvar VAR_DESALINATION_STORY, DESALINATION_OVER
# 123 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
# 124 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_CROWD
# 125 "data/maps/DesalinationPlant/scripts.pory"
	callnative DesalinationPlant_SendEverybodyHome
# 126 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 127 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 128 "data/maps/DesalinationPlant/scripts.pory"
	delay 30
# 129 "data/maps/DesalinationPlant/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 130 "data/maps/DesalinationPlant/scripts.pory"
	releaseall
	return


DesalinationPlant_EventScript_Survivor::
	end


DesalinationPlant_EventScript_Xatu::
	end


# 41 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_0:
# 41 "data/maps/DesalinationPlant/scripts.pory"
	face_down
# 41 "data/maps/DesalinationPlant/scripts.pory"
	emote_exclamation_mark
# 41 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
# 41 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
# 41 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
	step_end

# 43 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_1:
# 43 "data/maps/DesalinationPlant/scripts.pory"
	face_up
	step_end

# 49 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_2:
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 49 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
	step_end

# 52 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_3:
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 52 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
	step_end

# 55 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_4:
# 55 "data/maps/DesalinationPlant/scripts.pory"
	face_down
	step_end

# 60 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_5:
# 60 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 60 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 60 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 60 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 60 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
	step_end

# 101 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_0:
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 101 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
	step_end

# 104 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_1:
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 104 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
	step_end

# 110 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_2:
# 110 "data/maps/DesalinationPlant/scripts.pory"
	walk_right
# 110 "data/maps/DesalinationPlant/scripts.pory"
	walk_down
# 110 "data/maps/DesalinationPlant/scripts.pory"
	face_right
	step_end

# 112 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_3:
# 112 "data/maps/DesalinationPlant/scripts.pory"
	face_left
	step_end

# 116 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_4:
# 116 "data/maps/DesalinationPlant/scripts.pory"
	face_left
# 116 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
	step_end

# 117 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_5:
# 117 "data/maps/DesalinationPlant/scripts.pory"
	face_right
	step_end

DesalinationPlant_EventScript_Sign_Text_0:
# 27 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”\p"
	.string "The paint has blistered, but the sign's\n"
	.string "still standing.$"

DesalinationPlant_EventScript_Sign_Text_1:
# 29 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”$"

DesalinationPlant_EventScript_BoilerDoor_Text_0:
# 34 "data/maps/DesalinationPlant/scripts.pory"
	.string "The boiler house door. It's too hot to\n"
	.string "touch.$"

DesalinationPlant_EventScript_AtTheGate_Text_0:
# 45 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: {PLAYER}! Torrent have shut\n"
	.string "everyone in. One of them says the\l"
	.string "boiler's been running dry since this\l"
	.string "morning.$"

DesalinationPlant_EventScript_AtTheGate_Text_1:
# 57 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: If it goes up, it won't stop at the\n"
	.string "fence. Inka City is over that hill.$"

DesalinationPlant_EventScript_AtTheGate_Text_2:
# 58 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: I'll get the people out. You find\n"
	.string "out where the water's going. I'll be\l"
	.string "right behind you.$"

DesalinationPlant_EventScript_Haru_Text_0:
# 68 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: Go on! I've got this end. I'll be\n"
	.string "right behind you.$"

DesalinationPlant_EventScript_Scientist_Text_0:
# 72 "data/maps/DesalinationPlant/scripts.pory"
	.string "They marched us out of the control\n"
	.string "room. There was still tea in my mug!\p"
	.string "The boiler has to have water in it. If it\n"
	.string "boils dry, it'll take the whole plant with\l"
	.string "it.$"

DesalinationPlant_EventScript_Worker_Text_0:
# 76 "data/maps/DesalinationPlant/scripts.pory"
	.string "There are more of us inside. They won't\n"
	.string "let anybody near the valves.$"

DesalinationPlant_EventScript_Grunt1_Text_0:
# 80 "data/maps/DesalinationPlant/scripts.pory"
	.string "Nobody goes in. Nobody comes out\n"
	.string "either. It's very simple.$"

DesalinationPlant_EventScript_Grunt1_Text_1:
# 80 "data/maps/DesalinationPlant/scripts.pory"
	.string "It's got less simple.$"

DesalinationPlant_EventScript_Grunt1_Text_2:
# 81 "data/maps/DesalinationPlant/scripts.pory"
	.string "If anybody asks, I was looking the\n"
	.string "other way.$"

DesalinationPlant_EventScript_Grunt2_Text_0:
# 85 "data/maps/DesalinationPlant/scripts.pory"
	.string "We're doing the plant a favour. It works\n"
	.string "far too hard.$"

DesalinationPlant_EventScript_Grunt2_Text_1:
# 85 "data/maps/DesalinationPlant/scripts.pory"
	.string "So do you, I see.$"

DesalinationPlant_EventScript_Grunt2_Text_2:
# 86 "data/maps/DesalinationPlant/scripts.pory"
	.string "The Admins are at the back, where it's\n"
	.string "warm. I'd leave them to it.$"

DesalinationPlant_EventScript_Grunt3_Text_0:
# 90 "data/maps/DesalinationPlant/scripts.pory"
	.string "Oi! That's our getaway van!$"

DesalinationPlant_EventScript_Grunt3_Text_1:
# 90 "data/maps/DesalinationPlant/scripts.pory"
	.string "It isn't even ours. And I don't have the\n"
	.string "keys.$"

DesalinationPlant_EventScript_Grunt3_Text_2:
# 91 "data/maps/DesalinationPlant/scripts.pory"
	.string "They told me to stand by the van. They\n"
	.string "didn't tell me what happens after that.$"

DesalinationPlant_EventScript_Afterwards_Text_0:
# 108 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: Everyone got out. We counted\n"
	.string "twice. But the plant…$"

DesalinationPlant_EventScript_Afterwards_Text_1:
# 114 "data/maps/DesalinationPlant/scripts.pory"
	.string "Scientist: With both boilers, it would\n"
	.string "have taken the coast. The hill, Inka\l"
	.string "City, all of it.\p"
	.string "You stopped one.$"

DesalinationPlant_EventScript_Afterwards_Text_2:
# 119 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: They let us win that. I'm not\n"
	.string "letting them do it again.\p"
	.string "I'll see everybody back to Inka. You get\n"
	.string "some rest, {PLAYER}. I mean it.$"
