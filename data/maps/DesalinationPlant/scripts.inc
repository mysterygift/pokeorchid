DesalinationPlant_MapScripts::
# 3 "data/maps/DesalinationPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 7 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_AT_GATE
	goto_if_eq DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 10 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_IN_HALL
	goto_if_ge DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/DesalinationPlant/scripts.pory"
	setmaplayoutindex LAYOUT_DESALINATION_PLANT_RUIN
# 6 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/DesalinationPlant/scripts.pory"
	setobjectxyperm LOCALID_DESALINATION_HARU, 19, 33
# 9 "data/maps/DesalinationPlant/scripts.pory"
	setobjectmovementtype LOCALID_DESALINATION_HARU, MOVEMENT_TYPE_FACE_LEFT
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 11 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
	return


DesalinationPlant_EventScript_Sign::
# 17 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_EventScript_Sign_1
# 20 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_1, MSGBOX_SIGN
	return

DesalinationPlant_EventScript_Sign_1:
# 18 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_EventScript_BoilerDoor::
# 25 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_BoilerDoor_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_EventScript_AtTheGate::
# 30 "data/maps/DesalinationPlant/scripts.pory"
	lockall
# 31 "data/maps/DesalinationPlant/scripts.pory"
	playse SE_PIN
# 32 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_0
# 33 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 34 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 35 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 36 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_0
# 37 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 38 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 39 "data/maps/DesalinationPlant/scripts.pory"
	special SpawnCameraObject
# 40 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_AtTheGate_Movement_2
# 41 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 42 "data/maps/DesalinationPlant/scripts.pory"
	delay 50
# 43 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_AtTheGate_Movement_3
# 44 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 45 "data/maps/DesalinationPlant/scripts.pory"
	special RemoveCameraObject
# 46 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_4
# 47 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 48 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_1
# 49 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_2
# 50 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 51 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_5
# 52 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 53 "data/maps/DesalinationPlant/scripts.pory"
	copyobjectxytoperm LOCALID_DESALINATION_HARU
# 54 "data/maps/DesalinationPlant/scripts.pory"
	setvar VAR_DESALINATION_STORY, DESALINATION_AT_GATE
# 55 "data/maps/DesalinationPlant/scripts.pory"
	releaseall
	return


DesalinationPlant_EventScript_Haru::
# 59 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Haru_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Scientist::
# 63 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Worker::
# 67 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Worker_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Grunt1::
# 71 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_1, DesalinationPlant_EventScript_Grunt1_Text_0, DesalinationPlant_EventScript_Grunt1_Text_1
# 72 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_EventScript_Grunt2::
# 76 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_2, DesalinationPlant_EventScript_Grunt2_Text_0, DesalinationPlant_EventScript_Grunt2_Text_1
# 77 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_EventScript_Grunt3::
# 81 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_3, DesalinationPlant_EventScript_Grunt3_Text_0, DesalinationPlant_EventScript_Grunt3_Text_1
# 82 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt3_Text_2, MSGBOX_AUTOCLOSE
	return


# 32 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_0:
# 32 "data/maps/DesalinationPlant/scripts.pory"
	face_down
# 32 "data/maps/DesalinationPlant/scripts.pory"
	emote_exclamation_mark
# 32 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
# 32 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
# 32 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
	step_end

# 34 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_1:
# 34 "data/maps/DesalinationPlant/scripts.pory"
	face_up
	step_end

# 40 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_2:
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 40 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
	step_end

# 43 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_3:
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 43 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
	step_end

# 46 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_4:
# 46 "data/maps/DesalinationPlant/scripts.pory"
	face_down
	step_end

# 51 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_5:
# 51 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 51 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 51 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 51 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 51 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
	step_end

DesalinationPlant_EventScript_Sign_Text_0:
# 18 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”\p"
	.string "The paint has blistered, but the sign's\n"
	.string "still standing.$"

DesalinationPlant_EventScript_Sign_Text_1:
# 20 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”$"

DesalinationPlant_EventScript_BoilerDoor_Text_0:
# 25 "data/maps/DesalinationPlant/scripts.pory"
	.string "The boiler house door. It's too hot to\n"
	.string "touch.$"

DesalinationPlant_EventScript_AtTheGate_Text_0:
# 36 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: {PLAYER}! Torrent have shut\n"
	.string "everyone in. One of them says the\l"
	.string "boiler's been running dry since this\l"
	.string "morning.$"

DesalinationPlant_EventScript_AtTheGate_Text_1:
# 48 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: If it goes up, it won't stop at the\n"
	.string "fence. Inka City is over that hill.$"

DesalinationPlant_EventScript_AtTheGate_Text_2:
# 49 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: I'll get the people out. You find\n"
	.string "out where the water's going. I'll be\l"
	.string "right behind you.$"

DesalinationPlant_EventScript_Haru_Text_0:
# 59 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: Go on! I've got this end. I'll be\n"
	.string "right behind you.$"

DesalinationPlant_EventScript_Scientist_Text_0:
# 63 "data/maps/DesalinationPlant/scripts.pory"
	.string "They marched us out of the control\n"
	.string "room. There was still tea in my mug!\p"
	.string "The boiler has to have water in it. If it\n"
	.string "boils dry, it'll take the whole plant with\l"
	.string "it.$"

DesalinationPlant_EventScript_Worker_Text_0:
# 67 "data/maps/DesalinationPlant/scripts.pory"
	.string "There are more of us inside. They won't\n"
	.string "let anybody near the valves.$"

DesalinationPlant_EventScript_Grunt1_Text_0:
# 71 "data/maps/DesalinationPlant/scripts.pory"
	.string "Nobody goes in. Nobody comes out\n"
	.string "either. It's very simple.$"

DesalinationPlant_EventScript_Grunt1_Text_1:
# 71 "data/maps/DesalinationPlant/scripts.pory"
	.string "It's got less simple.$"

DesalinationPlant_EventScript_Grunt1_Text_2:
# 72 "data/maps/DesalinationPlant/scripts.pory"
	.string "If anybody asks, I was looking the\n"
	.string "other way.$"

DesalinationPlant_EventScript_Grunt2_Text_0:
# 76 "data/maps/DesalinationPlant/scripts.pory"
	.string "We're doing the plant a favour. It works\n"
	.string "far too hard.$"

DesalinationPlant_EventScript_Grunt2_Text_1:
# 76 "data/maps/DesalinationPlant/scripts.pory"
	.string "So do you, I see.$"

DesalinationPlant_EventScript_Grunt2_Text_2:
# 77 "data/maps/DesalinationPlant/scripts.pory"
	.string "The Admins are at the back, where it's\n"
	.string "warm. I'd leave them to it.$"

DesalinationPlant_EventScript_Grunt3_Text_0:
# 81 "data/maps/DesalinationPlant/scripts.pory"
	.string "Oi! That's our getaway van!$"

DesalinationPlant_EventScript_Grunt3_Text_1:
# 81 "data/maps/DesalinationPlant/scripts.pory"
	.string "It isn't even ours. And I don't have the\n"
	.string "keys.$"

DesalinationPlant_EventScript_Grunt3_Text_2:
# 82 "data/maps/DesalinationPlant/scripts.pory"
	.string "They told me to stand by the van. They\n"
	.string "didn't tell me what happens after that.$"
