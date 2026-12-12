# 1 "data/maps/TosaPort_Station/scripts.pory"

# 2 "data/maps/TosaPort_Station/scripts.pory"
TosaPort_Station_MapScripts::
# 3 "data/maps/TosaPort_Station/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TosaPort_Station_OnTransition
# 4 "data/maps/TosaPort_Station/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TosaPort_Station_OnFrame
# 5 "data/maps/TosaPort_Station/scripts.pory"
	.byte 0
# 6 "data/maps/TosaPort_Station/scripts.pory"

# 7 "data/maps/TosaPort_Station/scripts.pory"
@ The guard is down on the platform from the escort (VAR_RAILWAY_TUNNELS_STATE 1) until he hands
# 8 "data/maps/TosaPort_Station/scripts.pory"
@ over the Rail Card (4), so hide his gatehouse copy in between.
# 9 "data/maps/TosaPort_Station/scripts.pory"
TosaPort_Station_OnTransition:
# 10 "data/maps/TosaPort_Station/scripts.pory"
	call_if_ge VAR_RAILWAY_TUNNELS_STATE, 1, TosaPort_Station_EventScript_TryHideGuard
# 11 "data/maps/TosaPort_Station/scripts.pory"
	end
# 12 "data/maps/TosaPort_Station/scripts.pory"

# 13 "data/maps/TosaPort_Station/scripts.pory"
TosaPort_Station_EventScript_TryHideGuard::
# 14 "data/maps/TosaPort_Station/scripts.pory"
	goto_if_ge VAR_RAILWAY_TUNNELS_STATE, 4, Common_EventScript_NopReturn
# 15 "data/maps/TosaPort_Station/scripts.pory"
	setflag FLAG_TEMP_1
# 16 "data/maps/TosaPort_Station/scripts.pory"
	return
# 17 "data/maps/TosaPort_Station/scripts.pory"

# 18 "data/maps/TosaPort_Station/scripts.pory"
@ ON_WARP_INTO_MAP_TABLE uses RunScriptImmediately(), which stops at the first cmd that returns TRUE
# 19 "data/maps/TosaPort_Station/scripts.pory"
@ (e.g. lockall, waitmovement). That leaves the map stuck on a black screen. ON_FRAME_TABLE uses the
# 20 "data/maps/TosaPort_Station/scripts.pory"
@ normal field script runner after the map has faded in.
# 21 "data/maps/TosaPort_Station/scripts.pory"
@
# 22 "data/maps/TosaPort_Station/scripts.pory"
@ VAR_TEMP_E is 0 on map load; set to 1 before running or suppressing so this only arms once per visit.
# 23 "data/maps/TosaPort_Station/scripts.pory"
TosaPort_Station_OnFrame:
# 24 "data/maps/TosaPort_Station/scripts.pory"
	map_script_2 VAR_TEMP_E, 0, TosaPort_Station_EventScript_OnFrameTryRival
# 25 "data/maps/TosaPort_Station/scripts.pory"
	.2byte 0
# 26 "data/maps/TosaPort_Station/scripts.pory"

# 27 "data/maps/TosaPort_Station/scripts.pory"
TosaPort_Station_EventScript_OnFrameTryRival::
# 28 "data/maps/TosaPort_Station/scripts.pory"
	goto_if_set FLAG_HIDE_TOSA_GATEWAY_RIVAL, TosaPort_Station_EventScript_OnFrameTryRival_Suppress
# 29 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_TEMP_E, 1
# 30 "data/maps/TosaPort_Station/scripts.pory"
	call TosaGateway_RivalEncounter
# 31 "data/maps/TosaPort_Station/scripts.pory"
	end
# 32 "data/maps/TosaPort_Station/scripts.pory"

# 33 "data/maps/TosaPort_Station/scripts.pory"
TosaPort_Station_EventScript_OnFrameTryRival_Suppress::
# 34 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_TEMP_E, 1
# 35 "data/maps/TosaPort_Station/scripts.pory"
	goto_if_lt VAR_TELOK_TOWN_STATE, 4, TosaPort_Station_EventScript_End
# 36 "data/maps/TosaPort_Station/scripts.pory"
	goto_if_ne VAR_RAILWAY_TUNNELS_STATE, 0, TosaPort_Station_EventScript_End
# 37 "data/maps/TosaPort_Station/scripts.pory"
	goto TosaGateway_EventScript_ReceptionistCallOut
# 38 "data/maps/TosaPort_Station/scripts.pory"

# 39 "data/maps/TosaPort_Station/scripts.pory"
TosaPort_Station_EventScript_End::
# 40 "data/maps/TosaPort_Station/scripts.pory"
	end

TosaGateway_RivalEncounter::
# 44 "data/maps/TosaPort_Station/scripts.pory"
	lockall
# 45 "data/maps/TosaPort_Station/scripts.pory"
	applymovement LOCALID_RIVAL, TosaGateway_RivalEncounter_Movement_0
# 46 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_PIN
# 47 "data/maps/TosaPort_Station/scripts.pory"
	waitmovement 0
# 48 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RivalEncounter_Text_0
# 49 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RivalEncounter_Text_1, MSGBOX_YESNO
# 50 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_ne TosaGateway_RivalEncounter_2
# 53 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RivalEncounter_Text_3
TosaGateway_RivalEncounter_1:
# 55 "data/maps/TosaPort_Station/scripts.pory"
	delay 24
# 56 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RivalEncounter_Text_4
# 57 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RivalEncounter_Text_5
# 58 "data/maps/TosaPort_Station/scripts.pory"
	closemessage
# 61 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_RESULT, FALSE
# 62 "data/maps/TosaPort_Station/scripts.pory"
	trainerbattle_earlyrival TRAINER_HARU_GATEWAY, RIVAL_BATTLE_HEAL_AFTER, TosaGateway_Haru_Defeat, TosaGateway_Haru_Victory
# 63 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq TosaGateway_RivalEncounter_6
TosaGateway_RivalEncounter_5:
# 74 "data/maps/TosaPort_Station/scripts.pory"
	call TosaGateway_Haru_Defeated
	return

TosaGateway_RivalEncounter_2:
# 51 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RivalEncounter_Text_2, MSGBOX_NPC
	goto TosaGateway_RivalEncounter_1

TosaGateway_RivalEncounter_6:
# 64 "data/maps/TosaPort_Station/scripts.pory"
	lockall
# 65 "data/maps/TosaPort_Station/scripts.pory"
	fadescreen FADE_TO_BLACK
# 66 "data/maps/TosaPort_Station/scripts.pory"
	special HealPlayerParty
# 67 "data/maps/TosaPort_Station/scripts.pory"
	playfanfare MUS_HEAL
# 68 "data/maps/TosaPort_Station/scripts.pory"
	waitfanfare
# 69 "data/maps/TosaPort_Station/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 70 "data/maps/TosaPort_Station/scripts.pory"
	bufferleadmonspeciesname STR_VAR_1
# 71 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RivalEncounter_Text_6
# 72 "data/maps/TosaPort_Station/scripts.pory"
	closemessage
	goto TosaGateway_RivalEncounter_5


TosaGateway_Haru_Defeated::
# 79 "data/maps/TosaPort_Station/scripts.pory"
	lockall
# 80 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_Haru_Defeated_Text_0, MSGBOX_NPC
# 81 "data/maps/TosaPort_Station/scripts.pory"
	applymovement LOCALID_RIVAL, TosaGateway_Haru_Defeated_Movement_0
# 82 "data/maps/TosaPort_Station/scripts.pory"
	waitmovement 0
# 83 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_EXIT
# 84 "data/maps/TosaPort_Station/scripts.pory"
	removeobject LOCALID_RIVAL, MAP_TOSA_PORT_STATION
# 85 "data/maps/TosaPort_Station/scripts.pory"
	setflag FLAG_HIDE_TOSA_GATEWAY_RIVAL
# 86 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_TOSA_PORT_STATE, 3
# 87 "data/maps/TosaPort_Station/scripts.pory"
	releaseall
	return


TosaGateway_Receptionist::
# 107 "data/maps/TosaPort_Station/scripts.pory"
	lock
# 108 "data/maps/TosaPort_Station/scripts.pory"
	faceplayer
# 109 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_TELOK_TOWN_STATE, 4
	goto_if_ge TosaGateway_Receptionist_3
TosaGateway_Receptionist_1:
# 112 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 4
	goto_if_ge TosaGateway_Receptionist_7
# 115 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_Receptionist_Text_1, MSGBOX_NPC
TosaGateway_Receptionist_6:
# 117 "data/maps/TosaPort_Station/scripts.pory"
	release
	end

TosaGateway_Receptionist_2:
# 110 "data/maps/TosaPort_Station/scripts.pory"
	goto TosaGateway_EventScript_Escort
	goto TosaGateway_Receptionist_1

TosaGateway_Receptionist_3:
# 109 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 0
	goto_if_eq TosaGateway_Receptionist_2
	goto TosaGateway_Receptionist_1

TosaGateway_Receptionist_7:
# 113 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_Receptionist_Text_0, MSGBOX_NPC
	goto TosaGateway_Receptionist_6


TosaGateway_RailwayGuard::
# 122 "data/maps/TosaPort_Station/scripts.pory"
	lock
# 123 "data/maps/TosaPort_Station/scripts.pory"
	faceplayer
# 124 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_TELOK_TOWN_STATE, 4
	goto_if_ge TosaGateway_RailwayGuard_3
TosaGateway_RailwayGuard_1:
# 127 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 4
	goto_if_ge TosaGateway_RailwayGuard_7
# 133 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RailwayGuard_Text_1, MSGBOX_DEFAULT
# 134 "data/maps/TosaPort_Station/scripts.pory"
	closemessage
# 135 "data/maps/TosaPort_Station/scripts.pory"
	applymovement LOCALID_STATION_GUARD, TosaGateway_RailwayGuard_Movement_0
# 136 "data/maps/TosaPort_Station/scripts.pory"
	applymovement LOCALID_STATION_RECEPTIONIST, TosaGateway_RailwayGuard_Movement_1
# 137 "data/maps/TosaPort_Station/scripts.pory"
	waitmovement 0
# 138 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RailwayGuard_Text_2, MSGBOX_DEFAULT
# 139 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RailwayGuard_Text_3, MSGBOX_DEFAULT
# 140 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RailwayGuard_Text_4, MSGBOX_DEFAULT
# 141 "data/maps/TosaPort_Station/scripts.pory"
	closemessage
# 142 "data/maps/TosaPort_Station/scripts.pory"
	applymovement LOCALID_STATION_RECEPTIONIST, TosaGateway_RailwayGuard_Movement_2
# 143 "data/maps/TosaPort_Station/scripts.pory"
	applymovement LOCALID_STATION_GUARD, TosaGateway_RailwayGuard_Movement_1
# 144 "data/maps/TosaPort_Station/scripts.pory"
	waitmovement 0
# 145 "data/maps/TosaPort_Station/scripts.pory"
	release
	end

TosaGateway_RailwayGuard_2:
# 125 "data/maps/TosaPort_Station/scripts.pory"
	goto TosaGateway_EventScript_Escort
	goto TosaGateway_RailwayGuard_1

TosaGateway_RailwayGuard_3:
# 124 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 0
	goto_if_eq TosaGateway_RailwayGuard_2
	goto TosaGateway_RailwayGuard_1

TosaGateway_RailwayGuard_7:
# 128 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_RailwayGuard_Text_0, MSGBOX_NPC
# 129 "data/maps/TosaPort_Station/scripts.pory"
	release
	end


TosaGateway_EventScript_ReceptionistCallOut::
# 151 "data/maps/TosaPort_Station/scripts.pory"
	lockall
# 152 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_PIN
# 153 "data/maps/TosaPort_Station/scripts.pory"
	applymovement LOCALID_STATION_RECEPTIONIST, TosaGateway_EventScript_ReceptionistCallOut_Movement_0
# 154 "data/maps/TosaPort_Station/scripts.pory"
	waitmovement 0
# 155 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_EventScript_ReceptionistCallOut_Text_0, MSGBOX_DEFAULT
# 156 "data/maps/TosaPort_Station/scripts.pory"
	closemessage
# 157 "data/maps/TosaPort_Station/scripts.pory"
	releaseall
	end


TosaGateway_EventScript_Escort::
# 163 "data/maps/TosaPort_Station/scripts.pory"
	lockall
# 164 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_EventScript_Escort_Text_0, MSGBOX_DEFAULT
# 165 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_EventScript_Escort_Text_1, MSGBOX_DEFAULT
# 166 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_EventScript_Escort_Text_2, MSGBOX_DEFAULT
# 167 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_EventScript_Escort_Text_3, MSGBOX_DEFAULT
# 168 "data/maps/TosaPort_Station/scripts.pory"
	closemessage
# 169 "data/maps/TosaPort_Station/scripts.pory"
	fadescreen FADE_TO_BLACK
# 170 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_FARE_GATE_TAP
# 171 "data/maps/TosaPort_Station/scripts.pory"
	delay 16
# 172 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_FARE_GATE_OPEN
# 173 "data/maps/TosaPort_Station/scripts.pory"
	delay 24
# 174 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_FARE_GATE_SHUT
# 175 "data/maps/TosaPort_Station/scripts.pory"
	delay 30
# 176 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_RAILWAY_TUNNELS_STATE, 1
# 177 "data/maps/TosaPort_Station/scripts.pory"
	warp MAP_TOSA_PORT_STATION_PLATFORM, 3, 10
# 178 "data/maps/TosaPort_Station/scripts.pory"
	waitstate
	end


TosaGateway_Gentleman::
# 183 "data/maps/TosaPort_Station/scripts.pory"
	lock
# 184 "data/maps/TosaPort_Station/scripts.pory"
	faceplayer
# 185 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_Gentleman_Text_0, MSGBOX_NPC
# 186 "data/maps/TosaPort_Station/scripts.pory"
	release
	end


TosaGateway_Mum::
# 191 "data/maps/TosaPort_Station/scripts.pory"
	lock
# 192 "data/maps/TosaPort_Station/scripts.pory"
	faceplayer
# 193 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_Mum_Text_0, MSGBOX_NPC
# 194 "data/maps/TosaPort_Station/scripts.pory"
	release
	end


TosaGateway_Kid::
# 199 "data/maps/TosaPort_Station/scripts.pory"
	lock
# 200 "data/maps/TosaPort_Station/scripts.pory"
	faceplayer
# 201 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_Kid_Text_0, MSGBOX_NPC
# 202 "data/maps/TosaPort_Station/scripts.pory"
	release
	end


TosaGateway_FareGateNorth::
# 210 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_0x8004, 4
# 211 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_0x8005, 3
# 212 "data/maps/TosaPort_Station/scripts.pory"
	goto TosaGateway_FareGate
	return


TosaGateway_FareGateSouth::
# 216 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_0x8004, 4
# 217 "data/maps/TosaPort_Station/scripts.pory"
	setvar VAR_0x8005, 5
# 218 "data/maps/TosaPort_Station/scripts.pory"
	goto TosaGateway_FareGate
	return


TosaGateway_FareGate::
# 222 "data/maps/TosaPort_Station/scripts.pory"
	lockall
# 223 "data/maps/TosaPort_Station/scripts.pory"
	checkitem ITEM_RAIL_CARD
# 225 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TosaGateway_FareGate_3
TosaGateway_FareGate_1:
# 239 "data/maps/TosaPort_Station/scripts.pory"
	specialvar VAR_0x8006, GetPlayerFacingDirection
# 240 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_FARE_GATE_TAP
# 241 "data/maps/TosaPort_Station/scripts.pory"
	delay 16
# 242 "data/maps/TosaPort_Station/scripts.pory"
	hidefollower
# 243 "data/maps/TosaPort_Station/scripts.pory"
	setmetatile VAR_0x8004, VAR_0x8005, METATILE_UrbanInterior_FareGate_Gate_Open_B, FALSE
# 244 "data/maps/TosaPort_Station/scripts.pory"
	special DrawWholeMapView
# 245 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_FARE_GATE_OPEN
# 246 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_0x8006, DIR_WEST
	goto_if_eq TosaGateway_FareGate_7
# 249 "data/maps/TosaPort_Station/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, TosaGateway_FareGate_Movement_1
TosaGateway_FareGate_6:
# 251 "data/maps/TosaPort_Station/scripts.pory"
	waitmovement 0
# 252 "data/maps/TosaPort_Station/scripts.pory"
	setmetatile VAR_0x8004, VAR_0x8005, METATILE_UrbanInterior_FareGate_Gate_B, TRUE
# 253 "data/maps/TosaPort_Station/scripts.pory"
	special DrawWholeMapView
# 254 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_FARE_GATE_SHUT
# 255 "data/maps/TosaPort_Station/scripts.pory"
	releaseall
	end

TosaGateway_FareGate_2:
# 226 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_FARE_GATE_DENIED
# 227 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_FareGate_Text_0, MSGBOX_DEFAULT
# 228 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_TELOK_TOWN_STATE, 4
	goto_if_ge TosaGateway_FareGate_11
TosaGateway_FareGate_10:
# 236 "data/maps/TosaPort_Station/scripts.pory"
	releaseall
	end

TosaGateway_FareGate_3:
# 225 "data/maps/TosaPort_Station/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 0
	goto_if_eq TosaGateway_FareGate_2
	goto TosaGateway_FareGate_1

TosaGateway_FareGate_7:
# 247 "data/maps/TosaPort_Station/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, TosaGateway_FareGate_Movement_0
	goto TosaGateway_FareGate_6

TosaGateway_FareGate_11:
# 229 "data/maps/TosaPort_Station/scripts.pory"
	closemessage
# 230 "data/maps/TosaPort_Station/scripts.pory"
	playse SE_PIN
# 231 "data/maps/TosaPort_Station/scripts.pory"
	applymovement LOCALID_STATION_GUARD, TosaGateway_EventScript_ReceptionistCallOut_Movement_0
# 232 "data/maps/TosaPort_Station/scripts.pory"
	waitmovement 0
# 233 "data/maps/TosaPort_Station/scripts.pory"
	msgbox TosaGateway_FareGate_Text_1, MSGBOX_DEFAULT
# 234 "data/maps/TosaPort_Station/scripts.pory"
	goto TosaGateway_EventScript_Escort
	goto TosaGateway_FareGate_10


# 45 "data/maps/TosaPort_Station/scripts.pory"
TosaGateway_RivalEncounter_Movement_0:
# 45 "data/maps/TosaPort_Station/scripts.pory"
	emote_exclamation_mark
# 45 "data/maps/TosaPort_Station/scripts.pory"
	walk_left
# 45 "data/maps/TosaPort_Station/scripts.pory"
	walk_down
# 45 "data/maps/TosaPort_Station/scripts.pory"
	walk_down
	step_end

# 81 "data/maps/TosaPort_Station/scripts.pory"
TosaGateway_Haru_Defeated_Movement_0:
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_up
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_left
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_left
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_up
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_up
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_up
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_up
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_up
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_up
# 81 "data/maps/TosaPort_Station/scripts.pory"
	walk_up
	step_end

# 135 "data/maps/TosaPort_Station/scripts.pory"
TosaGateway_RailwayGuard_Movement_0:
# 135 "data/maps/TosaPort_Station/scripts.pory"
	face_right
	step_end

# 136 "data/maps/TosaPort_Station/scripts.pory"
TosaGateway_RailwayGuard_Movement_1:
# 136 "data/maps/TosaPort_Station/scripts.pory"
	face_left
	step_end

# 142 "data/maps/TosaPort_Station/scripts.pory"
TosaGateway_RailwayGuard_Movement_2:
# 142 "data/maps/TosaPort_Station/scripts.pory"
	face_down
	step_end

# 153 "data/maps/TosaPort_Station/scripts.pory"
TosaGateway_EventScript_ReceptionistCallOut_Movement_0:
# 153 "data/maps/TosaPort_Station/scripts.pory"
	emote_exclamation_mark
	step_end

# 247 "data/maps/TosaPort_Station/scripts.pory"
TosaGateway_FareGate_Movement_0:
# 247 "data/maps/TosaPort_Station/scripts.pory"
	walk_left
# 247 "data/maps/TosaPort_Station/scripts.pory"
	walk_left
	step_end

# 249 "data/maps/TosaPort_Station/scripts.pory"
TosaGateway_FareGate_Movement_1:
# 249 "data/maps/TosaPort_Station/scripts.pory"
	walk_right
# 249 "data/maps/TosaPort_Station/scripts.pory"
	walk_right
	step_end

TosaGateway_RivalEncounter_Text_0:
# 48 "data/maps/TosaPort_Station/scripts.pory"
	.string "Hey pal. I hope you aren't looking to\n"
	.string "catch the underground, the trains are\l"
	.string "closed until further notice.$"

TosaGateway_RivalEncounter_Text_1:
# 49 "data/maps/TosaPort_Station/scripts.pory"
	.string "Are you heading to Telok as well?$"

TosaGateway_RivalEncounter_Text_2:
# 51 "data/maps/TosaPort_Station/scripts.pory"
	.string "Well I hope you like the look of this\n"
	.string "waiting room...$"

TosaGateway_RivalEncounter_Text_3:
# 53 "data/maps/TosaPort_Station/scripts.pory"
	.string "Oh cool! Are you off to visit Professor\n"
	.string "Palm? I remember studying his books on\l"
	.string "Pokémon Migration in University...$"

TosaGateway_RivalEncounter_Text_4:
# 56 "data/maps/TosaPort_Station/scripts.pory"
	.string "Haru: I'm Haru by the way, it's a\n"
	.string "pleasure to meet you. I'm travelling the\l"
	.string "Tosa region in search of the ultimate\l"
	.string "Pokémon.$"

TosaGateway_RivalEncounter_Text_5:
# 57 "data/maps/TosaPort_Station/scripts.pory"
	.string "Haru: What's the ultimate Pokémon?\p"
	.string "Let's find out!$"

TosaGateway_RivalEncounter_Text_6:
# 71 "data/maps/TosaPort_Station/scripts.pory"
	.string "Haru: Don't beat yourself up. I get the\n"
	.string "sense that you and your buddy\l"
	.string "{STR_VAR_1} are just getting to\l"
	.string "know each other.$"

TosaGateway_Haru_Defeated_Text_0:
# 80 "data/maps/TosaPort_Station/scripts.pory"
	.string "Haru: I'm sure I'll see you around,\n"
	.string "{PLAYER}. Safe travels!$"

TosaGateway_Receptionist_Text_0:
# 113 "data/maps/TosaPort_Station/scripts.pory"
	.string "Welcome to Tosa Rail! Tap your Rail Card\n"
	.string "at the fare gates, then take the\l"
	.string "escalator down to the platform.$"

TosaGateway_Receptionist_Text_1:
# 115 "data/maps/TosaPort_Station/scripts.pory"
	.string "We apologise, but all Tosa Rail services\n"
	.string "are suspended while we deal with a\l"
	.string "problem in the tunnels.\p"
	.string "If you're heading inland, the trail\n"
	.string "through the reserve to Telok Town is\l"
	.string "still open.$"

TosaGateway_RailwayGuard_Text_0:
# 128 "data/maps/TosaPort_Station/scripts.pory"
	.string "Thanks to you, the trains are running\n"
	.string "on time again. I still can't believe it\l"
	.string "was one of our own police officers down\l"
	.string "there.$"

TosaGateway_RailwayGuard_Text_1:
# 133 "data/maps/TosaPort_Station/scripts.pory"
	.string "Sorry, the trains are suspended until\n"
	.string "further notice. My supervisor reckons\l"
	.string "there are wild Koffing loose in the\l"
	.string "tunnels.$"

TosaGateway_RailwayGuard_Text_2:
# 138 "data/maps/TosaPort_Station/scripts.pory"
	.string "Receptionist: Has head office said\n"
	.string "when the maintenance crew can go back\l"
	.string "down?$"

TosaGateway_RailwayGuard_Text_3:
# 139 "data/maps/TosaPort_Station/scripts.pory"
	.string "Not while the tunnels are full of smog.\n"
	.string "Nobody can last five minutes down\l"
	.string "there without coughing their lungs up.$"

TosaGateway_RailwayGuard_Text_4:
# 140 "data/maps/TosaPort_Station/scripts.pory"
	.string "Receptionist: Then we'll be turning\n"
	.string "passengers away all week. Brilliant.$"

TosaGateway_EventScript_ReceptionistCallOut_Text_0:
# 155 "data/maps/TosaPort_Station/scripts.pory"
	.string "Receptionist: Excuse me! Are you\n"
	.string "{PLAYER}? Professor Palm rang ahead\l"
	.string "about you.\p"
	.string "Could you come over to the desk for a\n"
	.string "moment, please?$"

TosaGateway_EventScript_Escort_Text_0:
# 164 "data/maps/TosaPort_Station/scripts.pory"
	.string "Receptionist: You must be Professor\n"
	.string "Palm's research assistant! He said\l"
	.string "you'd be catching the metro to Timah.$"

TosaGateway_EventScript_Escort_Text_1:
# 165 "data/maps/TosaPort_Station/scripts.pory"
	.string "Guard: That's the problem, I'm afraid.\n"
	.string "Wild Koffing have filled the lower\l"
	.string "tunnels with smog, and none of our\l"
	.string "maintenance crew can get near them.$"

TosaGateway_EventScript_Escort_Text_2:
# 166 "data/maps/TosaPort_Station/scripts.pory"
	.string "Guard: Your Pokémon could handle a bit\n"
	.string "of smog, though. If you clear those\l"
	.string "Koffing out, I'll make sure you're on the\l"
	.string "first train to Timah.$"

TosaGateway_EventScript_Escort_Text_3:
# 167 "data/maps/TosaPort_Station/scripts.pory"
	.string "Guard: Follow me, I'll let you through\n"
	.string "the gates and show you the way down.$"

TosaGateway_Gentleman_Text_0:
# 185 "data/maps/TosaPort_Station/scripts.pory"
	.string "I've re-read this newspaper five times.\n"
	.string "Maybe I should've bought myself a\l"
	.string "Rotom Phone after all...$"

TosaGateway_Mum_Text_0:
# 193 "data/maps/TosaPort_Station/scripts.pory"
	.string "We're resting up before going for a walk\n"
	.string "in the reserve.$"

TosaGateway_Kid_Text_0:
# 201 "data/maps/TosaPort_Station/scripts.pory"
	.string "I can't wait to catch a Mareep in the\n"
	.string "reserve! They're so fluffy!$"

TosaGateway_FareGate_Text_0:
# 227 "data/maps/TosaPort_Station/scripts.pory"
	.string "The gate won't open. Passengers need a\n"
	.string "Rail Card to go through.$"

TosaGateway_FareGate_Text_1:
# 233 "data/maps/TosaPort_Station/scripts.pory"
	.string "Guard: Hang on! You're Professor Palm's\n"
	.string "assistant, aren't you?$"

TosaGateway_Haru_Victory::
# 91 "data/maps/TosaPort_Station/scripts.pory"
	.string "Yes! Great work Axew.$"

TosaGateway_Haru_Defeat::
# 95 "data/maps/TosaPort_Station/scripts.pory"
	.string "You floored me!$"
