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
# 19 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 0
	goto_if_eq TosaPort_StationPlatform_OnTransition_2
# 19 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 4
	goto_if_ge TosaPort_StationPlatform_OnTransition_2
TosaPort_StationPlatform_OnTransition_1:
	end

TosaPort_StationPlatform_OnTransition_2:
# 20 "data/maps/TosaPort_StationPlatform/scripts.pory"
	setflag FLAG_TEMP_1
	goto TosaPort_StationPlatform_OnTransition_1


TosaPortStation_EventScript_GuardBriefing::
# 27 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lockall
# 28 "data/maps/TosaPort_StationPlatform/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, TosaPortStation_EventScript_GuardBriefing_Movement_0
# 29 "data/maps/TosaPort_StationPlatform/scripts.pory"
	waitmovement 0
# 30 "data/maps/TosaPort_StationPlatform/scripts.pory"
	delay 16
# 31 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardBriefing_Text_0, MSGBOX_DEFAULT
# 32 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardBriefing_Text_1, MSGBOX_DEFAULT
# 33 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardBriefing_Text_2, MSGBOX_DEFAULT
# 34 "data/maps/TosaPort_StationPlatform/scripts.pory"
	giveitem ITEM_ANTIDOTE, 2
# 35 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardBriefing_Text_3, MSGBOX_DEFAULT
# 36 "data/maps/TosaPort_StationPlatform/scripts.pory"
	closemessage
# 37 "data/maps/TosaPort_StationPlatform/scripts.pory"
	setvar VAR_RAILWAY_TUNNELS_STATE, 2
# 38 "data/maps/TosaPort_StationPlatform/scripts.pory"
	releaseall
	end


TosaPortStation_EventScript_GuardReward::
# 44 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lockall
# 45 "data/maps/TosaPort_StationPlatform/scripts.pory"
	delay 16
# 46 "data/maps/TosaPort_StationPlatform/scripts.pory"
	playse SE_PIN
# 47 "data/maps/TosaPort_StationPlatform/scripts.pory"
	applymovement LOCALID_PLATFORM_GUARD, TosaPortStation_EventScript_GuardReward_Movement_0
# 48 "data/maps/TosaPort_StationPlatform/scripts.pory"
	waitmovement 0
# 49 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_0, MSGBOX_DEFAULT
# 50 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_1, MSGBOX_DEFAULT
# 51 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_2, MSGBOX_DEFAULT
# 52 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_3, MSGBOX_DEFAULT
# 53 "data/maps/TosaPort_StationPlatform/scripts.pory"
	giveitem ITEM_RAIL_CARD
# 54 "data/maps/TosaPort_StationPlatform/scripts.pory"
	settrainstation TRAIN_STATION_TIMAH_CITY, TRAIN_ACCESS_OPEN
# 55 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_GuardReward_Text_4, MSGBOX_DEFAULT
# 56 "data/maps/TosaPort_StationPlatform/scripts.pory"
	closemessage
# 57 "data/maps/TosaPort_StationPlatform/scripts.pory"
	setvar VAR_RAILWAY_TUNNELS_STATE, 4
# 58 "data/maps/TosaPort_StationPlatform/scripts.pory"
	releaseall
	end


TosaPortStation_EventScript_Guard::
# 63 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lock
# 64 "data/maps/TosaPort_StationPlatform/scripts.pory"
	faceplayer
# 65 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 4
	goto_if_ge TosaPortStation_EventScript_Guard_2
# 68 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_Guard_Text_1, MSGBOX_NPC
TosaPortStation_EventScript_Guard_1:
# 70 "data/maps/TosaPort_StationPlatform/scripts.pory"
	release
	end

TosaPortStation_EventScript_Guard_2:
# 66 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_EventScript_Guard_Text_0, MSGBOX_NPC
	goto TosaPortStation_EventScript_Guard_1


TosaPortStation_Attendant::
# 75 "data/maps/TosaPort_StationPlatform/scripts.pory"
	lock
# 76 "data/maps/TosaPort_StationPlatform/scripts.pory"
	faceplayer
# 77 "data/maps/TosaPort_StationPlatform/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 4
	goto_if_lt TosaPortStation_Attendant_2
# 82 "data/maps/TosaPort_StationPlatform/scripts.pory"
	usetrain
# 83 "data/maps/TosaPort_StationPlatform/scripts.pory"
	release
	end

TosaPortStation_Attendant_2:
# 78 "data/maps/TosaPort_StationPlatform/scripts.pory"
	msgbox TosaPortStation_Attendant_Text_0, MSGBOX_NPC
# 79 "data/maps/TosaPort_StationPlatform/scripts.pory"
	release
	end


# 28 "data/maps/TosaPort_StationPlatform/scripts.pory"
TosaPortStation_EventScript_GuardBriefing_Movement_0:
# 28 "data/maps/TosaPort_StationPlatform/scripts.pory"
	face_up
	step_end

# 47 "data/maps/TosaPort_StationPlatform/scripts.pory"
TosaPortStation_EventScript_GuardReward_Movement_0:
# 47 "data/maps/TosaPort_StationPlatform/scripts.pory"
	emote_exclamation_mark
# 47 "data/maps/TosaPort_StationPlatform/scripts.pory"
	walk_down
# 47 "data/maps/TosaPort_StationPlatform/scripts.pory"
	face_left
	step_end

TosaPortStation_EventScript_GuardBriefing_Text_0:
# 31 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: That escalator leads down to\n"
	.string "the maintenance tunnels. The smog is\l"
	.string "coming up from the lowest level, right\l"
	.string "at the far end.$"

TosaPortStation_EventScript_GuardBriefing_Text_1:
# 32 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Some rough types have been\n"
	.string "hanging around down there since the\l"
	.string "trains stopped, so keep your wits about\l"
	.string "you.$"

TosaPortStation_EventScript_GuardBriefing_Text_2:
# 33 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Koffing can poison your\n"
	.string "Pokémon, so take these with you.$"

TosaPortStation_EventScript_GuardBriefing_Text_3:
# 35 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Clear out the Koffing and come\n"
	.string "straight back up. I'll be waiting right\l"
	.string "here.$"

TosaPortStation_EventScript_GuardReward_Text_0:
# 49 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: You're back! The air up here's\n"
	.string "already clearing, so you must have done\l"
	.string "it.$"

TosaPortStation_EventScript_GuardReward_Text_1:
# 50 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "{PLAYER} told the guard about the\n"
	.string "Team Aqua Grunt and the police officer.$"

TosaPortStation_EventScript_GuardReward_Text_2:
# 51 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: A police officer, taking money\n"
	.string "from Team Aqua to keep our trains shut?\l"
	.string "I'll report it to head office, but I'm\l"
	.string "not sure who'll believe us.$"

TosaPortStation_EventScript_GuardReward_Text_3:
# 52 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Either way, you've got the line\n"
	.string "running again. Here's a Rail Card, on the\l"
	.string "house.$"

TosaPortStation_EventScript_GuardReward_Text_4:
# 55 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: Tap it at the fare gates and\n"
	.string "talk to the attendant on the platform\l"
	.string "when you want a train. The next one to\l"
	.string "Timah leaves whenever you're ready.$"

TosaPortStation_EventScript_Guard_Text_0:
# 66 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: I'd better get back up to my\n"
	.string "post. Safe travels, and thanks again!$"

TosaPortStation_EventScript_Guard_Text_1:
# 68 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Guard: The escalator down to the\n"
	.string "tunnels is just there. The smog's coming\l"
	.string "from the lowest level, so head for the\l"
	.string "far end.$"

TosaPortStation_Attendant_Text_0:
# 78 "data/maps/TosaPort_StationPlatform/scripts.pory"
	.string "Sorry, there are no trains running at\n"
	.string "the moment. Something in the tunnels\l"
	.string "has shut down the whole line.$"
