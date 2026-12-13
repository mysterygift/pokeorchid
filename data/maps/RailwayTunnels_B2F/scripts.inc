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
# 9 "data/maps/RailwayTunnels_B2F/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 3
	goto_if_ge RailwayTunnels_B2F_OnTransition_2
RailwayTunnels_B2F_OnTransition_1:
	end

RailwayTunnels_B2F_OnTransition_2:
# 10 "data/maps/RailwayTunnels_B2F/scripts.pory"
	setflag FLAG_TEMP_1
# 11 "data/maps/RailwayTunnels_B2F/scripts.pory"
	setweather WEATHER_NONE
	goto RailwayTunnels_B2F_OnTransition_1


RailwayTunnels_B2F_EventScript_Deal::
# 17 "data/maps/RailwayTunnels_B2F/scripts.pory"
	lockall
# 18 "data/maps/RailwayTunnels_B2F/scripts.pory"
	delay 24
# 19 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_0, MSGBOX_DEFAULT
# 20 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_1, MSGBOX_DEFAULT
# 21 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 22 "data/maps/RailwayTunnels_B2F/scripts.pory"
	playse SE_PIN
# 23 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement LOCALID_RAILWAY_GRUNT, RailwayTunnels_B2F_EventScript_Deal_Movement_0
# 24 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 25 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_2, MSGBOX_DEFAULT
# 26 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 27 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement LOCALID_RAILWAY_OFFICER, RailwayTunnels_B2F_EventScript_Deal_Movement_1
# 28 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 29 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_3, MSGBOX_DEFAULT
# 30 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 33 "data/maps/RailwayTunnels_B2F/scripts.pory"
	checktrainerflag TRAINER_RAILWAY_TUNNELS_GRUNT
	goto_if 0, RailwayTunnels_B2F_EventScript_Deal_2
RailwayTunnels_B2F_EventScript_Deal_1:
# 45 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_6, MSGBOX_DEFAULT
# 46 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement LOCALID_RAILWAY_OFFICER, RailwayTunnels_B2F_EventScript_Deal_Movement_4
# 48 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 49 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, RailwayTunnels_B2F_EventScript_Deal_Movement_5
# 50 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 51 "data/maps/RailwayTunnels_B2F/scripts.pory"
	trainerbattle_no_intro TRAINER_OFFICER_TAN, RailwayTunnels_B2F_Text_OfficerDefeat
# 53 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_7, MSGBOX_DEFAULT
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_8, MSGBOX_DEFAULT
# 55 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 56 "data/maps/RailwayTunnels_B2F/scripts.pory"
	playse SE_M_HAZE
# 57 "data/maps/RailwayTunnels_B2F/scripts.pory"
	fadescreen FADE_TO_WHITE
# 58 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_GRUNT
# 59 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_OFFICER
# 60 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_1
# 61 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_2
# 62 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_3
# 63 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_4
# 64 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_5
# 65 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_6
# 66 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_7
# 67 "data/maps/RailwayTunnels_B2F/scripts.pory"
	removeobject LOCALID_RAILWAY_KOFFING_8
# 68 "data/maps/RailwayTunnels_B2F/scripts.pory"
	setvar VAR_RAILWAY_TUNNELS_STATE, 3
# 69 "data/maps/RailwayTunnels_B2F/scripts.pory"
	setweather WEATHER_NONE
# 70 "data/maps/RailwayTunnels_B2F/scripts.pory"
	doweather
# 71 "data/maps/RailwayTunnels_B2F/scripts.pory"
	delay 40
# 72 "data/maps/RailwayTunnels_B2F/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 73 "data/maps/RailwayTunnels_B2F/scripts.pory"
	releaseall
	end

RailwayTunnels_B2F_EventScript_Deal_2:
# 34 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_4, MSGBOX_DEFAULT
# 35 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
# 36 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement LOCALID_RAILWAY_GRUNT, RailwayTunnels_B2F_EventScript_Deal_Movement_2
# 37 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 38 "data/maps/RailwayTunnels_B2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, RailwayTunnels_B2F_EventScript_Deal_Movement_3
# 39 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmovement 0
# 40 "data/maps/RailwayTunnels_B2F/scripts.pory"
	trainerbattle_no_intro TRAINER_RAILWAY_TUNNELS_GRUNT, RailwayTunnels_B2F_Text_GruntDefeat
# 41 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Deal_Text_5, MSGBOX_DEFAULT
# 42 "data/maps/RailwayTunnels_B2F/scripts.pory"
	closemessage
	goto RailwayTunnels_B2F_EventScript_Deal_1


RailwayTunnels_B2F_EventScript_Grunt::
# 87 "data/maps/RailwayTunnels_B2F/scripts.pory"
	lock
# 88 "data/maps/RailwayTunnels_B2F/scripts.pory"
	faceplayer
# 89 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Grunt_Text_0, MSGBOX_NPC
# 90 "data/maps/RailwayTunnels_B2F/scripts.pory"
	release
	end


RailwayTunnels_B2F_EventScript_Officer::
# 95 "data/maps/RailwayTunnels_B2F/scripts.pory"
	lock
# 96 "data/maps/RailwayTunnels_B2F/scripts.pory"
	faceplayer
# 97 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Officer_Text_0, MSGBOX_NPC
# 98 "data/maps/RailwayTunnels_B2F/scripts.pory"
	release
	end


RailwayTunnels_B2F_EventScript_Koffing::
# 103 "data/maps/RailwayTunnels_B2F/scripts.pory"
	lock
# 104 "data/maps/RailwayTunnels_B2F/scripts.pory"
	faceplayer
# 105 "data/maps/RailwayTunnels_B2F/scripts.pory"
	playmoncry SPECIES_KOFFING, CRY_MODE_NORMAL
# 106 "data/maps/RailwayTunnels_B2F/scripts.pory"
	msgbox RailwayTunnels_B2F_EventScript_Koffing_Text_0, MSGBOX_DEFAULT
# 107 "data/maps/RailwayTunnels_B2F/scripts.pory"
	waitmoncry
# 108 "data/maps/RailwayTunnels_B2F/scripts.pory"
	release
	end


# 23 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_0:
# 23 "data/maps/RailwayTunnels_B2F/scripts.pory"
	emote_exclamation_mark
# 23 "data/maps/RailwayTunnels_B2F/scripts.pory"
	face_up
	step_end

# 27 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_1:
# 27 "data/maps/RailwayTunnels_B2F/scripts.pory"
	face_up
	step_end

# 36 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_2:
# 36 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_right
# 36 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 36 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 36 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
	step_end

# 38 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_3:
# 38 "data/maps/RailwayTunnels_B2F/scripts.pory"
	face_down
	step_end

# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_4:
# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_up
# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_right
# 47 "data/maps/RailwayTunnels_B2F/scripts.pory"
	walk_right
	step_end

# 49 "data/maps/RailwayTunnels_B2F/scripts.pory"
RailwayTunnels_B2F_EventScript_Deal_Movement_5:
# 49 "data/maps/RailwayTunnels_B2F/scripts.pory"
	face_left
	step_end

RailwayTunnels_B2F_EventScript_Deal_Text_0:
# 19 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: That's forty Koffing, just like\n"
	.string "we agreed. Keep the station shut a few\l"
	.string "more days and nobody will ask where\l"
	.string "they came from.$"

RailwayTunnels_B2F_EventScript_Deal_Text_1:
# 20 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: Look as long as the money\n"
	.string "keeps coming, the trains can stay\l"
	.string "broken for as long as Team Torrent\l"
	.string "likes.$"

RailwayTunnels_B2F_EventScript_Deal_Text_2:
# 25 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Officer, we've got company.$"

RailwayTunnels_B2F_EventScript_Deal_Text_3:
# 29 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: These tunnels are closed by\n"
	.string "order of the Tosa Police, kid. You've\l"
	.string "walked into something that's none of\l"
	.string "your business.$"

RailwayTunnels_B2F_EventScript_Deal_Text_4:
# 34 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Leave this one to me. Nobody's\n"
	.string "leaving here to tell tales!$"

RailwayTunnels_B2F_EventScript_Deal_Text_5:
# 41 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Officer, I'm out of Koffing!\n"
	.string "You'll have to deal with this guy\l"
	.string "yourself.$"

RailwayTunnels_B2F_EventScript_Deal_Text_6:
# 45 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: Useless. Fine, I'll handle this\n"
	.string "myself.$"

RailwayTunnels_B2F_EventScript_Deal_Text_7:
# 53 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: It's your word against an\n"
	.string "officer of the law, kid. Nobody in Tosa\l"
	.string "is going to believe a word you say.$"

RailwayTunnels_B2F_EventScript_Deal_Text_8:
# 54 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Forget the shipment, we're\n"
	.string "getting out of here! Koffing, use\l"
	.string "Smokescreen!$"

RailwayTunnels_B2F_EventScript_Grunt_Text_0:
# 89 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Grunt: Beat it, kid. This is Team Torrent\n"
	.string "business.$"

RailwayTunnels_B2F_EventScript_Officer_Text_0:
# 97 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Officer: Move along. There's nothing to\n"
	.string "see down here.$"

RailwayTunnels_B2F_EventScript_Koffing_Text_0:
# 106 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Koffing: Kofff...\p"
	.string "The Koffing is puffing out clouds of\n"
	.string "thick, choking smog.$"

RailwayTunnels_B2F_Text_GruntDefeat::
# 77 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "Ugh! Useless Pokémon!$"

RailwayTunnels_B2F_Text_OfficerDefeat::
# 81 "data/maps/RailwayTunnels_B2F/scripts.pory"
	.string "You've got a lot of nerve for a tourist.$"
