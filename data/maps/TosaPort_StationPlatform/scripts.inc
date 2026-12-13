TosaPort_StationPlatform_MapScripts::
# 2 "data/maps/TosaPort_StationPlatform/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TosaPort_StationPlatform_OnTransition
# 3 "data/maps/TosaPort_StationPlatform/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TosaPort_StationPlatform_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

TosaPort_StationPlatform_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 4 "data/maps/TosaPort_StationPlatform/scripts.pory"
	map_script_2 VAR_RAILWAY_TUNNELS_STATE, 1, TosaPortStation_EventScript_GuardBriefing
# 5 "data/maps/TosaPort_StationPlatform/scripts.pory"
	map_script_2 VAR_RAILWAY_TUNNELS_STATE, 3, TosaPortStation_EventScript_GuardReward
	.2byte 0


TosaPort_StationPlatform_OnTransition::
# 21 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 0
	goto_if_eq TosaPort_StationPlatform_OnTransition_2
# 21 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 4
	goto_if_ge TosaPort_StationPlatform_OnTransition_2
TosaPort_StationPlatform_OnTransition_1:
# 24 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 3
	goto_if_lt TosaPort_StationPlatform_OnTransition_7
TosaPort_StationPlatform_OnTransition_6:
	end

TosaPort_StationPlatform_OnTransition_2:
# 22 "data/maps/TosaPort_StationPlatform/scripts.pory"
	setflag FLAG_TEMP_1
	goto TosaPort_StationPlatform_OnTransition_1

TosaPort_StationPlatform_OnTransition_7:
# 25 "data/maps/TosaPort_StationPlatform/scripts.pory"
	setflag FLAG_TEMP_2
	goto TosaPort_StationPlatform_OnTransition_6


TosaPortStation_EventScript_GuardBriefing::
# 32 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lockall
# 33 "data/maps/TosaPort_StationPlatform/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, TosaPortStation_EventScript_GuardBriefing_Movement_0
# 34 "data/maps/TosaPort_StationPlatform/scripts.pory"
	waitmovement 0
# 35 "data/maps/TosaPort_StationPlatform/scripts.pory"
	delay 16
# 36 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardBriefing_Text_0, MSGBOX_DEFAULT
# 37 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardBriefing_Text_1, MSGBOX_DEFAULT
# 38 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardBriefing_Text_2, MSGBOX_DEFAULT
# 39 "data/maps/TosaPort_StationPlatform/scripts.pory"
	giveitem ITEM_ANTIDOTE, 2
# 40 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardBriefing_Text_3, MSGBOX_DEFAULT
# 41 "data/maps/TosaPort_StationPlatform/scripts.pory"
	closemessage
# 42 "data/maps/TosaPort_StationPlatform/scripts.pory"
	setvar VAR_RAILWAY_TUNNELS_STATE, 2
# 43 "data/maps/TosaPort_StationPlatform/scripts.pory"
	releaseall
	end


TosaPortStation_EventScript_GuardReward::
# 49 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lockall
# 50 "data/maps/TosaPort_StationPlatform/scripts.pory"
	delay 16
# 51 "data/maps/TosaPort_StationPlatform/scripts.pory"
	playse SE_PIN
# 52 "data/maps/TosaPort_StationPlatform/scripts.pory"
	applymovement LOCALID_PLATFORM_GUARD, TosaPortStation_EventScript_GuardReward_Movement_0
# 53 "data/maps/TosaPort_StationPlatform/scripts.pory"
	waitmovement 0
# 54 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_0, MSGBOX_DEFAULT
# 55 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_1, MSGBOX_DEFAULT
# 56 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_2, MSGBOX_DEFAULT
# 57 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_3, MSGBOX_DEFAULT
# 58 "data/maps/TosaPort_StationPlatform/scripts.pory"
	giveitem ITEM_RAIL_CARD
# 59 "data/maps/TosaPort_StationPlatform/scripts.pory"
	settrainstation TRAIN_STATION_TIMAH_CITY, TRAIN_ACCESS_OPEN
# 60 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_4, MSGBOX_DEFAULT
# 61 "data/maps/TosaPort_StationPlatform/scripts.pory"
	closemessage
# 62 "data/maps/TosaPort_StationPlatform/scripts.pory"
	setvar VAR_RAILWAY_TUNNELS_STATE, 4
# 63 "data/maps/TosaPort_StationPlatform/scripts.pory"
	releaseall
	end


TosaPortStation_EventScript_Guard::
# 68 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lock
# 69 "data/maps/TosaPort_StationPlatform/scripts.pory"
	faceplayer
# 70 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 4
	goto_if_ge TosaPortStation_EventScript_Guard_2
# 73 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_Guard_Text_1, MSGBOX_NPC
TosaPortStation_EventScript_Guard_1:
# 75 "data/maps/TosaPort_StationPlatform/scripts.pory"
	release
	end

TosaPortStation_EventScript_Guard_2:
# 71 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_Guard_Text_0, MSGBOX_NPC
	goto TosaPortStation_EventScript_Guard_1


TosaPortStation_Attendant::
# 80 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lock
# 81 "data/maps/TosaPort_StationPlatform/scripts.pory"
	faceplayer
# 82 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 4
	goto_if_lt TosaPortStation_Attendant_2
# 87 "data/maps/TosaPort_StationPlatform/scripts.pory"
	usetrain
# 88 "data/maps/TosaPort_StationPlatform/scripts.pory"
	release
	end

TosaPortStation_Attendant_2:
# 83 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_Attendant_Text_0, MSGBOX_NPC
# 84 "data/maps/TosaPort_StationPlatform/scripts.pory"
	release
	end


# 33 "data/maps/TosaPort_StationPlatform/scripts.pory"
TosaPortStation_EventScript_GuardBriefing_Movement_0:
# 33 "data/maps/TosaPort_StationPlatform/scripts.pory"
	face_up
	step_end

# 52 "data/maps/TosaPort_StationPlatform/scripts.pory"
TosaPortStation_EventScript_GuardReward_Movement_0:
# 52 "data/maps/TosaPort_StationPlatform/scripts.pory"
	emote_exclamation_mark
# 52 "data/maps/TosaPort_StationPlatform/scripts.pory"
	walk_down
# 52 "data/maps/TosaPort_StationPlatform/scripts.pory"
	face_left
	step_end

TosaPortStation_EventScript_GuardBriefing_Text_0:
# 36 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: That escalator leads down to\n"
	.string "the maintenance tunnels. The smog is\l"
	.string "coming up from the lowest level, right\l"
	.string "at the far end.$"

TosaPortStation_EventScript_GuardBriefing_Text_1:
# 37 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Some rough types have been\n"
	.string "hanging around down there since the\l"
	.string "trains stopped, so keep your wits about\l"
	.string "you.$"

TosaPortStation_EventScript_GuardBriefing_Text_2:
# 38 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Koffing can poison your\n"
	.string "Pokémon, so take these with you.$"

TosaPortStation_EventScript_GuardBriefing_Text_3:
# 40 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Clear out the Koffing and come\n"
	.string "straight back up. I'll be waiting right\l"
	.string "here.$"

TosaPortStation_EventScript_GuardReward_Text_0:
# 54 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: You're back! The air up here's\n"
	.string "already clearing, so you must have done\l"
	.string "it.$"

TosaPortStation_EventScript_GuardReward_Text_1:
# 55 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "{PLAYER} told the guard about the\n"
	.string "Team Aqua Grunt and the police officer.$"

TosaPortStation_EventScript_GuardReward_Text_2:
# 56 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: A police officer, taking money\n"
	.string "from Team Aqua to keep our trains shut?\l"
	.string "I'll report it to head office, but I'm\l"
	.string "not sure who'll believe us.$"

TosaPortStation_EventScript_GuardReward_Text_3:
# 57 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Either way, you've got the line\n"
	.string "running again. Here's a Rail Card, on the\l"
	.string "house.$"

TosaPortStation_EventScript_GuardReward_Text_4:
# 60 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Tap it at the fare gates and\n"
	.string "talk to the attendant on the platform\l"
	.string "when you want a train. The next one to\l"
	.string "Timah leaves whenever you're ready.$"

TosaPortStation_EventScript_Guard_Text_0:
# 71 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: I'd better get back up to my\n"
	.string "post. Safe travels, and thanks again!$"

TosaPortStation_EventScript_Guard_Text_1:
# 73 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: The escalator down to the\n"
	.string "tunnels is just there. The smog's coming\l"
	.string "from the lowest level, so head for the\l"
	.string "far end.$"

TosaPortStation_Attendant_Text_0:
# 83 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Sorry, there are no trains running at\n"
	.string "the moment. Something in the tunnels\l"
	.string "has shut down the whole line.$"
