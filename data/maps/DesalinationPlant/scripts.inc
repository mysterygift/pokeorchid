DesalinationPlant_MapScripts::
# 4 "data/maps/DesalinationPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 32 "data/maps/DesalinationPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_LOAD
# 39 "data/maps/DesalinationPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_BUILDERS
# 6 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_VISITORS
# 7 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 23 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_CROWD
# 24 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_AT_GATE
	goto_if_eq DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 27 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_IN_HALL
	goto_if_ge DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_ge DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_9
# 11 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_10
# 15 "data/maps/DesalinationPlant/scripts.pory"
	setmaplayoutindex LAYOUT_DESALINATION_PLANT_RUIN
DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_8:
# 17 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_DESALINATION_STORY, DESALINATION_GONE
	goto_if_ne DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_15
DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_14:
	end

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 25 "data/maps/DesalinationPlant/scripts.pory"
	setobjectxyperm LOCALID_DESALINATION_HARU, 19, 33
# 26 "data/maps/DesalinationPlant/scripts.pory"
	setobjectmovementtype LOCALID_DESALINATION_HARU, MOVEMENT_TYPE_FACE_LEFT
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 28 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_9:
# 9 "data/maps/DesalinationPlant/scripts.pory"
	setmaplayoutindex LAYOUT_DESALINATION_PLANT_REBUILT
# 10 "data/maps/DesalinationPlant/scripts.pory"
	clearflag FLAG_TEMP_DESALINATION_HIDE_VISITORS
	goto DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_8

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_10:
# 12 "data/maps/DesalinationPlant/scripts.pory"
	setmaplayoutindex LAYOUT_DESALINATION_PLANT_SITE
# 13 "data/maps/DesalinationPlant/scripts.pory"
	clearflag FLAG_TEMP_DESALINATION_HIDE_BUILDERS
	goto DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_8

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_15:
# 18 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
# 19 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_CROWD
	goto DesalinationPlant_MapScripts_MAP_SCRIPT_ON_TRANSITION_14

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_LOAD:
# 33 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_MapScripts_MAP_SCRIPT_ON_LOAD_1
# 36 "data/maps/DesalinationPlant/scripts.pory"
	setdynamicwarp MAP_DESALINATION_PLANT_FILTER_HALL, 0
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 34 "data/maps/DesalinationPlant/scripts.pory"
	setdynamicwarp MAP_DESALINATION_PLANT_MEMBRANE_HALL, 0
	return

DesalinationPlant_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 40 "data/maps/DesalinationPlant/scripts.pory"
	map_script_2 VAR_DESALINATION_STORY, DESALINATION_GONE, DesalinationPlant_EventScript_Afterwards
	.2byte 0


DesalinationPlant_EventScript_Sign::
# 45 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_ge DesalinationPlant_EventScript_Sign_1
# 47 "data/maps/DesalinationPlant/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq DesalinationPlant_EventScript_Sign_2
# 49 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_EventScript_Sign_3
# 52 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_3, MSGBOX_SIGN
	return

DesalinationPlant_EventScript_Sign_1:
# 46 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_0, MSGBOX_SIGN
	return

DesalinationPlant_EventScript_Sign_2:
# 48 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_1, MSGBOX_SIGN
	return

DesalinationPlant_EventScript_Sign_3:
# 50 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Sign_Text_2, MSGBOX_SIGN
	return


DesalinationPlant_EventScript_BoilerDoor::
# 57 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, DesalinationPlant_EventScript_BoilerDoor_2
# 60 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_BoilerDoor_Text_0, MSGBOX_SIGN
	return

DesalinationPlant_EventScript_BoilerDoor_2:
	end


DesalinationPlant_EventScript_AtTheGate::
# 65 "data/maps/DesalinationPlant/scripts.pory"
	lockall
# 66 "data/maps/DesalinationPlant/scripts.pory"
	playse SE_PIN
# 67 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_0
# 68 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 69 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 70 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 71 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_0
# 72 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 73 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 74 "data/maps/DesalinationPlant/scripts.pory"
	special SpawnCameraObject
# 75 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_AtTheGate_Movement_2
# 76 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 77 "data/maps/DesalinationPlant/scripts.pory"
	delay 50
# 78 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_AtTheGate_Movement_3
# 79 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 80 "data/maps/DesalinationPlant/scripts.pory"
	special RemoveCameraObject
# 81 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_4
# 82 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 83 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_1
# 84 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_AtTheGate_Text_2
# 85 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 86 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_AtTheGate_Movement_5
# 87 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 88 "data/maps/DesalinationPlant/scripts.pory"
	copyobjectxytoperm LOCALID_DESALINATION_HARU
# 89 "data/maps/DesalinationPlant/scripts.pory"
	setvar VAR_DESALINATION_STORY, DESALINATION_AT_GATE
# 90 "data/maps/DesalinationPlant/scripts.pory"
	releaseall
	return


DesalinationPlant_EventScript_Haru::
# 94 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Haru_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Scientist::
# 98 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Worker::
# 102 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Worker_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Grunt1::
# 106 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_1, DesalinationPlant_EventScript_Grunt1_Text_0, DesalinationPlant_EventScript_Grunt1_Text_1
# 107 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_EventScript_Grunt2::
# 111 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_2, DesalinationPlant_EventScript_Grunt2_Text_0, DesalinationPlant_EventScript_Grunt2_Text_1
# 112 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_EventScript_Grunt3::
# 116 "data/maps/DesalinationPlant/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_3, DesalinationPlant_EventScript_Grunt3_Text_0, DesalinationPlant_EventScript_Grunt3_Text_1
# 117 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Grunt3_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_EventScript_Afterwards::
# 122 "data/maps/DesalinationPlant/scripts.pory"
	lockall
# 123 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 124 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 125 "data/maps/DesalinationPlant/scripts.pory"
	delay 60
# 126 "data/maps/DesalinationPlant/scripts.pory"
	special SpawnCameraObject
# 127 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_Afterwards_Movement_0
# 128 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 129 "data/maps/DesalinationPlant/scripts.pory"
	delay 90
# 130 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_CAMERA, DesalinationPlant_EventScript_Afterwards_Movement_1
# 131 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 132 "data/maps/DesalinationPlant/scripts.pory"
	special RemoveCameraObject
# 133 "data/maps/DesalinationPlant/scripts.pory"
	delay 30
# 134 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Afterwards_Text_0
# 135 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 136 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_SURVIVOR, DesalinationPlant_EventScript_Afterwards_Movement_2
# 137 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 138 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_Afterwards_Movement_3
# 139 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 140 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Afterwards_Text_1
# 141 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 142 "data/maps/DesalinationPlant/scripts.pory"
	applymovement LOCALID_DESALINATION_HARU, DesalinationPlant_EventScript_Afterwards_Movement_4
# 143 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_Afterwards_Movement_5
# 144 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 145 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Afterwards_Text_2
# 146 "data/maps/DesalinationPlant/scripts.pory"
	closemessage
# 147 "data/maps/DesalinationPlant/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 148 "data/maps/DesalinationPlant/scripts.pory"
	setvar VAR_DESALINATION_STORY, DESALINATION_OVER
# 149 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_HARU
# 150 "data/maps/DesalinationPlant/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_CROWD
# 151 "data/maps/DesalinationPlant/scripts.pory"
	callnative DesalinationPlant_SendEverybodyHome
# 152 "data/maps/DesalinationPlant/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, DesalinationPlant_EventScript_AtTheGate_Movement_1
# 153 "data/maps/DesalinationPlant/scripts.pory"
	waitmovement 0
# 154 "data/maps/DesalinationPlant/scripts.pory"
	delay 30
# 155 "data/maps/DesalinationPlant/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 156 "data/maps/DesalinationPlant/scripts.pory"
	releaseall
	return


DesalinationPlant_EventScript_Survivor::
	end


DesalinationPlant_EventScript_Xatu::
	end


DesalinationPlant_EventScript_SiteBarrier::
# 171 "data/maps/DesalinationPlant/scripts.pory"
	goto_if_set FLAG_TEMP_DESALINATION_HIDE_BUILDERS, DesalinationPlant_EventScript_SiteBarrier_2
# 174 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_SiteBarrier_Text_0, MSGBOX_SIGN
	return

DesalinationPlant_EventScript_SiteBarrier_2:
	end


DesalinationPlant_EventScript_Builder1::
# 178 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Builder1_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Builder2::
# 182 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Builder2_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Builder3::
# 186 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Builder3_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Planner::
# 190 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Planner_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_Machoke::
# 194 "data/maps/DesalinationPlant/scripts.pory"
	lock
# 195 "data/maps/DesalinationPlant/scripts.pory"
	faceplayer
# 196 "data/maps/DesalinationPlant/scripts.pory"
	playmoncry SPECIES_MACHOKE, CRY_MODE_NORMAL
# 197 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Machoke_Text_0
# 198 "data/maps/DesalinationPlant/scripts.pory"
	waitmoncry
# 199 "data/maps/DesalinationPlant/scripts.pory"
	release
	return


DesalinationPlant_EventScript_Welcomer::
# 205 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_Welcomer_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_OldHand::
# 209 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_OldHand_Text_0, MSGBOX_NPC
	return


DesalinationPlant_EventScript_NewHand::
# 213 "data/maps/DesalinationPlant/scripts.pory"
	msgbox DesalinationPlant_EventScript_NewHand_Text_0, MSGBOX_NPC
	return


# 67 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_0:
# 67 "data/maps/DesalinationPlant/scripts.pory"
	face_down
# 67 "data/maps/DesalinationPlant/scripts.pory"
	emote_exclamation_mark
# 67 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
# 67 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
# 67 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
	step_end

# 69 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_1:
# 69 "data/maps/DesalinationPlant/scripts.pory"
	face_up
	step_end

# 75 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_2:
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 75 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
	step_end

# 78 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_3:
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 78 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
	step_end

# 81 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_4:
# 81 "data/maps/DesalinationPlant/scripts.pory"
	face_down
	step_end

# 86 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_AtTheGate_Movement_5:
# 86 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_up
# 86 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 86 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 86 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
# 86 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_left
	step_end

# 127 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_0:
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
# 127 "data/maps/DesalinationPlant/scripts.pory"
	walk_up
	step_end

# 130 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_1:
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
# 130 "data/maps/DesalinationPlant/scripts.pory"
	walk_fast_down
	step_end

# 136 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_2:
# 136 "data/maps/DesalinationPlant/scripts.pory"
	walk_right
# 136 "data/maps/DesalinationPlant/scripts.pory"
	walk_down
# 136 "data/maps/DesalinationPlant/scripts.pory"
	face_right
	step_end

# 138 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_3:
# 138 "data/maps/DesalinationPlant/scripts.pory"
	face_left
	step_end

# 142 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_4:
# 142 "data/maps/DesalinationPlant/scripts.pory"
	face_left
# 142 "data/maps/DesalinationPlant/scripts.pory"
	delay_16
	step_end

# 143 "data/maps/DesalinationPlant/scripts.pory"
DesalinationPlant_EventScript_Afterwards_Movement_5:
# 143 "data/maps/DesalinationPlant/scripts.pory"
	face_right
	step_end

DesalinationPlant_EventScript_Sign_Text_0:
# 46 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”\p"
	.string "Visitors welcome. Please don't lick the\n"
	.string "tubes.$"

DesalinationPlant_EventScript_Sign_Text_1:
# 48 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”\p"
	.string "Somebody has taped a note to it: “Back\n"
	.string "soon. Sorry about the noise.”$"

DesalinationPlant_EventScript_Sign_Text_2:
# 50 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”\p"
	.string "The paint has blistered, but the sign's\n"
	.string "still standing.$"

DesalinationPlant_EventScript_Sign_Text_3:
# 52 "data/maps/DesalinationPlant/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "“Every drop, every day.”$"

DesalinationPlant_EventScript_BoilerDoor_Text_0:
# 60 "data/maps/DesalinationPlant/scripts.pory"
	.string "The boiler house door. It's too hot to\n"
	.string "touch.$"

DesalinationPlant_EventScript_AtTheGate_Text_0:
# 71 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: {PLAYER}! Torrent have shut\n"
	.string "everyone in. One of them says the\l"
	.string "boiler's been running dry since this\l"
	.string "morning.$"

DesalinationPlant_EventScript_AtTheGate_Text_1:
# 83 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: If it goes up, it won't stop at the\n"
	.string "fence. Inka City is over that hill.$"

DesalinationPlant_EventScript_AtTheGate_Text_2:
# 84 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: I'll get the people out. You find\n"
	.string "out where the water's going. I'll be\l"
	.string "right behind you.$"

DesalinationPlant_EventScript_Haru_Text_0:
# 94 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: Go on! I've got this end. I'll be\n"
	.string "right behind you.$"

DesalinationPlant_EventScript_Scientist_Text_0:
# 98 "data/maps/DesalinationPlant/scripts.pory"
	.string "They marched us out of the control\n"
	.string "room. There was still tea in my mug!\p"
	.string "The boiler has to have water in it. If it\n"
	.string "boils dry, it'll take the whole plant with\l"
	.string "it.$"

DesalinationPlant_EventScript_Worker_Text_0:
# 102 "data/maps/DesalinationPlant/scripts.pory"
	.string "There are more of us inside. They won't\n"
	.string "let anybody near the valves.$"

DesalinationPlant_EventScript_Grunt1_Text_0:
# 106 "data/maps/DesalinationPlant/scripts.pory"
	.string "Nobody goes in. Nobody comes out\n"
	.string "either. It's very simple.$"

DesalinationPlant_EventScript_Grunt1_Text_1:
# 106 "data/maps/DesalinationPlant/scripts.pory"
	.string "It's got less simple.$"

DesalinationPlant_EventScript_Grunt1_Text_2:
# 107 "data/maps/DesalinationPlant/scripts.pory"
	.string "If anybody asks, I was looking the\n"
	.string "other way.$"

DesalinationPlant_EventScript_Grunt2_Text_0:
# 111 "data/maps/DesalinationPlant/scripts.pory"
	.string "We're doing the plant a favour. It works\n"
	.string "far too hard.$"

DesalinationPlant_EventScript_Grunt2_Text_1:
# 111 "data/maps/DesalinationPlant/scripts.pory"
	.string "So do you, I see.$"

DesalinationPlant_EventScript_Grunt2_Text_2:
# 112 "data/maps/DesalinationPlant/scripts.pory"
	.string "The Admins are at the back, where it's\n"
	.string "warm. I'd leave them to it.$"

DesalinationPlant_EventScript_Grunt3_Text_0:
# 116 "data/maps/DesalinationPlant/scripts.pory"
	.string "Oi! That's our getaway van!$"

DesalinationPlant_EventScript_Grunt3_Text_1:
# 116 "data/maps/DesalinationPlant/scripts.pory"
	.string "It isn't even ours. And I don't have the\n"
	.string "keys.$"

DesalinationPlant_EventScript_Grunt3_Text_2:
# 117 "data/maps/DesalinationPlant/scripts.pory"
	.string "They told me to stand by the van. They\n"
	.string "didn't tell me what happens after that.$"

DesalinationPlant_EventScript_Afterwards_Text_0:
# 134 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: Everyone got out. We counted\n"
	.string "twice. But the plant…$"

DesalinationPlant_EventScript_Afterwards_Text_1:
# 140 "data/maps/DesalinationPlant/scripts.pory"
	.string "Scientist: With both boilers, it would\n"
	.string "have taken the coast. The hill, Inka\l"
	.string "City, all of it.\p"
	.string "You stopped one.$"

DesalinationPlant_EventScript_Afterwards_Text_2:
# 145 "data/maps/DesalinationPlant/scripts.pory"
	.string "Haru: They let us win that. I'm not\n"
	.string "letting them do it again.\p"
	.string "I'll see everybody back to Inka. You get\n"
	.string "some rest, {PLAYER}. I mean it.$"

DesalinationPlant_EventScript_SiteBarrier_Text_0:
# 174 "data/maps/DesalinationPlant/scripts.pory"
	.string "NEW PLANT, COMING SOON.\n"
	.string "No chimneys. Hard hats only.$"

DesalinationPlant_EventScript_Builder1_Text_0:
# 178 "data/maps/DesalinationPlant/scripts.pory"
	.string "Mind the barrier! It's the only thing\n"
	.string "here that's finished.$"

DesalinationPlant_EventScript_Builder2_Text_0:
# 182 "data/maps/DesalinationPlant/scripts.pory"
	.string "People keep sending us lunch. I haven't\n"
	.string "bought a sandwich since we started.$"

DesalinationPlant_EventScript_Builder3_Text_0:
# 186 "data/maps/DesalinationPlant/scripts.pory"
	.string "We filled the whole crater with sand.\n"
	.string "I've still got most of it in my boots.$"

DesalinationPlant_EventScript_Planner_Text_0:
# 190 "data/maps/DesalinationPlant/scripts.pory"
	.string "No boilers this time! We'll push the sea\n"
	.string "through a skin so fine that the salt\l"
	.string "can't follow.\p"
	.string "It costs more, but people marched for\n"
	.string "it. So we're building it.$"

DesalinationPlant_EventScript_Machoke_Text_0:
# 197 "data/maps/DesalinationPlant/scripts.pory"
	.string "Machoke looks up at the crane, and\n"
	.string "flexes.$"

DesalinationPlant_EventScript_Welcomer_Text_0:
# 205 "data/maps/DesalinationPlant/scripts.pory"
	.string "Go in and have a look! There's nothing\n"
	.string "to hide in there, and nothing to blow up.$"

DesalinationPlant_EventScript_OldHand_Text_0:
# 209 "data/maps/DesalinationPlant/scripts.pory"
	.string "Same gate, same shift. No more chimneys\n"
	.string "to sweep, though, so I'm learning about\l"
	.string "pumps.$"

DesalinationPlant_EventScript_NewHand_Text_0:
# 213 "data/maps/DesalinationPlant/scripts.pory"
	.string "I carried a banner at the rally, and now\n"
	.string "I've got a job here. I still have the\l"
	.string "banner.$"
