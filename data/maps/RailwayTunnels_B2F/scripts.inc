RailwayTunnels_B2F_MapScripts::
# 2 "data/maps/RailwayTunnels_B2F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, RailwayTunnels_B2F_OnTransition
# 3 "data/maps/RailwayTunnels_B2F/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RailwayTunnels_B2F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

RailwayTunnels_B2F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 4 "data/maps/RailwayTunnels_B2F/scripts.pory"
	map_script_2 VAR_RAILWAY_TUNNELS_STATE, 2, RailwayTunnels_B2F_EventScript_Deal
	.2byte 0


RailwayTunnels_B2F_OnTransition::
# 16 "data/maps/RailwayTunnels_B2F/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 3
	goto_if_ge RailwayTunnels_B2F_OnTransition_2
RailwayTunnels_B2F_OnTransition_1:
	end

RailwayTunnels_B2F_OnTransition_2:
# 17 "data/maps/RailwayTunnels_B2F/scripts.pory"
	setflag FLAG_TEMP_1
# 18 "data/maps/RailwayTunnels_B2F/scripts.pory"
	setweather WEATHER_NONE
	goto RailwayTunnels_B2F_OnTransition_1


RailwayTunnels_B2F_EventScript_Deal::
# 24 "data/maps/RailwayTunnels_B2F/scripts.pory"
	lockall
# 25 "data/maps/RailwayTunnels_B2F/scripts.pory"
	delay 24
# 26 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_0, MSGBOX_DEFAULT
# 27 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_1, MSGBOX_DEFAULT
# 28 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 29 "data/maps/RailwayTunnels_B2F/scripts.pory"
	playse SE_PIN
# 30 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement LOCALID_RAILWAY_GRUNT, RailwayTunnels_B2F_EventScript_Deal_Movement_0
# 31 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 32 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_2, MSGBOX_DEFAULT
# 33 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 34 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement LOCALID_RAILWAY_OFFICER, RailwayTunnels_B2F_EventScript_Deal_Movement_1
# 35 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 36 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_3, MSGBOX_DEFAULT
# 37 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 40 "data/maps/RailwayTunnels_B2F/scripts.pory"
	checktrainerflag TRAINER_RAILWAY_TUNNELS_GRUNT
	goto_if 0, RailwayTunnels_B2F_EventScript_Deal_2
RailwayTunnels_B2F_EventScript_Deal_1:
# 52 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_6, MSGBOX_DEFAULT
# 53 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement LOCALID_RAILWAY_OFFICER, RailwayTunnels_B2F_EventScript_Deal_Movement_4
# 55 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 56 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, RailwayTunnels_B2F_EventScript_Deal_Movement_5
# 57 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 58 "data/maps/RailwayTunnels_B2F/scripts.pory"
	trainerbattle_no_intro TRAINER_OFFICER_TAN, RailwayTunnels_B2F_Text_OfficerDefeat
# 60 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_7, MSGBOX_DEFAULT
# 61 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_8, MSGBOX_DEFAULT
# 62 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 63 "data/maps/RailwayTunnels_B2F/scripts.pory"
	playse SE_M_HAZE
# 64 "data/maps/RailwayTunnels_B2F/scripts.pory"
	fadescreen FADE_TO_WHITE
# 65 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_GRUNT
# 66 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_OFFICER
# 67 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_1
# 68 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_2
# 69 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_3
# 70 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_4
# 71 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_5
# 72 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_6
# 73 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_7
# 74 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_8
# 75 "data/maps/RailwayTunnels_B2F/scripts.pory"
	setvar VAR_RAILWAY_TUNNELS_STATE, 3
# 76 "data/maps/RailwayTunnels_B2F/scripts.pory"
	setweather WEATHER_NONE
# 77 "data/maps/RailwayTunnels_B2F/scripts.pory"
	doweather
# 78 "data/maps/RailwayTunnels_B2F/scripts.pory"
	delay 40
# 79 "data/maps/RailwayTunnels_B2F/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 80 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_9, MSGBOX_DEFAULT
# 81 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 82 "data/maps/RailwayTunnels_B2F/scripts.pory"
	releaseall
	end

RailwayTunnels_B2F_EventScript_Deal_2:
# 41 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_4, MSGBOX_DEFAULT
# 42 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement LOCALID_RAILWAY_GRUNT, RailwayTunnels_B2F_EventScript_Deal_Movement_2
# 44 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 45 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, RailwayTunnels_B2F_EventScript_Deal_Movement_3
# 46 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
	trainerbattle_no_intro TRAINER_RAILWAY_TUNNELS_GRUNT, RailwayTunnels_B2F_Text_GruntDefeat
# 48 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_5, MSGBOX_DEFAULT
# 49 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
	goto RailwayTunnels_B2F_EventScript_Deal_1


RailwayTunnels_B2F_EventScript_Grunt::
# 96 "data/maps/RailwayTunnels_B2F/scripts.pory"
	lock
# 97 "data/maps/RailwayTunnels_B2F/scripts.pory"
	faceplayer
# 98 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Grunt_Text_0, MSGBOX_NPC
# 99 "data/maps/RailwayTunnels_B2F/scripts.pory"
	release
	end


RailwayTunnels_B2F_EventScript_Officer::
# 104 "data/maps/RailwayTunnels_B2F/scripts.pory"
	lock
# 105 "data/maps/RailwayTunnels_B2F/scripts.pory"
	faceplayer
# 106 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Officer_Text_0, MSGBOX_NPC
# 107 "data/maps/RailwayTunnels_B2F/scripts.pory"
	release
	end


RailwayTunnels_B2F_EventScript_Koffing::
# 112 "data/maps/RailwayTunnels_B2F/scripts.pory"
	lock
# 113 "data/maps/RailwayTunnels_B2F/scripts.pory"
	faceplayer
# 114 "data/maps/RailwayTunnels_B2F/scripts.pory"
	playmoncry SPECIES_KOFFING, CRY_MODE_NORMAL
# 115 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Koffing_Text_0, MSGBOX_DEFAULT
# 116 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmoncry
# 117 "data/maps/RailwayTunnels_B2F/scripts.pory"
	release
	end


# 30 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_0:
# 30 "data/maps/RailwayTunnels_B2F/scripts.pory"
	emote_exclamation_mark
# 30 "data/maps/RailwayTunnels_B2F/scripts.pory"
	face_up
	step_end

# 34 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_1:
# 34 "data/maps/RailwayTunnels_B2F/scripts.pory"
	face_up
	step_end

# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_2:
# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_right
# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 43 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
	step_end

# 45 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_3:
# 45 "data/maps/RailwayTunnels_B2F/scripts.pory"
	face_down
	step_end

# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_4:
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_right
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_right
	step_end

# 56 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_5:
# 56 "data/maps/RailwayTunnels_B2F/scripts.pory"
	face_left
	step_end

RailwayTunnels_B2F_EventScript_Deal_Text_0:
# 26 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: That's forty Koffing, just like\n"
	.string "we agreed. Keep the station shut a few\l"
	.string "more days and nobody will ask where\l"
	.string "they came from.$"

RailwayTunnels_B2F_EventScript_Deal_Text_1:
# 27 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: As long as the money keeps\n"
	.string "coming, the trains can stay broken for\l"
	.string "as long as Team Aqua likes.$"

RailwayTunnels_B2F_EventScript_Deal_Text_2:
# 32 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Officer, we've got company.$"

RailwayTunnels_B2F_EventScript_Deal_Text_3:
# 36 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: These tunnels are closed by\n"
	.string "order of the Tosa Police, kid. You've\l"
	.string "walked into something that's none of\l"
	.string "your business.$"

RailwayTunnels_B2F_EventScript_Deal_Text_4:
# 41 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Leave this one to me. Nobody's\n"
	.string "leaving here to tell tales!$"

RailwayTunnels_B2F_EventScript_Deal_Text_5:
# 48 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Officer, I'm out of Koffing!\n"
	.string "You'll have to deal with this kid\l"
	.string "yourself.$"

RailwayTunnels_B2F_EventScript_Deal_Text_6:
# 52 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: Useless. Fine, I'll handle this\n"
	.string "myself.$"

RailwayTunnels_B2F_EventScript_Deal_Text_7:
# 60 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: It's your word against an\n"
	.string "officer of the law, kid. Nobody in Tosa\l"
	.string "is going to believe a word you say.$"

RailwayTunnels_B2F_EventScript_Deal_Text_8:
# 61 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Forget the shipment, we're\n"
	.string "getting out of here! Koffing, use\l"
	.string "Smokescreen!$"

RailwayTunnels_B2F_EventScript_Deal_Text_9:
# 80 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "When the smoke cleared, the Grunt, the\n"
	.string "officer and every last Koffing had\l"
	.string "vanished.\p"
	.string "The smog in the tunnel is already\n"
	.string "starting to lift.$"

RailwayTunnels_B2F_EventScript_Grunt_Text_0:
# 98 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Beat it, kid. This is Team Aqua\n"
	.string "business.$"

RailwayTunnels_B2F_EventScript_Officer_Text_0:
# 106 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: Move along. There's nothing to\n"
	.string "see down here.$"

RailwayTunnels_B2F_EventScript_Koffing_Text_0:
# 115 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Koffing: Kofff...\p"
	.string "The Koffing is puffing out clouds of\n"
	.string "thick, choking smog.$"

RailwayTunnels_B2F_Text_GruntDefeat::
# 86 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Ugh! My Koffing are all puffed out!$"

RailwayTunnels_B2F_Text_OfficerDefeat::
# 90 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "You've got a lot of nerve for a tourist.$"
