# 1 "data/maps/TosaPort/scripts.pory"

# 2 "data/maps/TosaPort/scripts.pory"
TosaPort_MapScripts::
# 3 "data/maps/TosaPort/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TosaPort_OnTransition
# 4 "data/maps/TosaPort/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TosaPort_OnWarp
# 5 "data/maps/TosaPort/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TosaPort_OnFrame
# 6 "data/maps/TosaPort/scripts.pory"
	.byte 0
# 7 "data/maps/TosaPort/scripts.pory"

# 8 "data/maps/TosaPort/scripts.pory"
@ The end of Tycoon Choi's story, part one
# 9 "data/maps/TosaPort/scripts.pory"
TosaPort_OnFrame:
# 10 "data/maps/TosaPort/scripts.pory"
	map_script_2 VAR_TEMP_4, 1, TosaPort_EventScript_Arrival
# 11 "data/maps/TosaPort/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, ChoiStory_EventScript_Jetty
# 12 "data/maps/TosaPort/scripts.pory"
	.2byte 0
# 13 "data/maps/TosaPort/scripts.pory"

# 14 "data/maps/TosaPort/scripts.pory"
@ The player arrives with their Rotom Phone (PHONE on the start menu). It stays offline until
# 15 "data/maps/TosaPort/scripts.pory"
@ Prof. Palm connects it in Palm Labs (FLAG_SYS_PHONE_ACTIVE); quest givers wait for that.
# 16 "data/maps/TosaPort/scripts.pory"
TosaPort_OnTransition:
# 17 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_VISITED_TOSA_PORT
# 18 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_SYS_ROTOM_PHONE_GET
# 19 "data/maps/TosaPort/scripts.pory"
	specialvar VAR_RESULT, OrchidIntro_IsArrival
# 20 "data/maps/TosaPort/scripts.pory"
	call_if_eq VAR_RESULT, TRUE, TosaPort_EventScript_SetArrival
# 21 "data/maps/TosaPort/scripts.pory"
	call PakStory_EventScript_PlaceOwner
# 22 "data/maps/TosaPort/scripts.pory"
	call ChoiStory_EventScript_PlaceTosaPort
# 23 "data/maps/TosaPort/scripts.pory"
	end
# 24 "data/maps/TosaPort/scripts.pory"

# 25 "data/maps/TosaPort/scripts.pory"
@ After object events exist; RunScriptImmediately — use only instant cmds (turnobject is OK).
# 26 "data/maps/TosaPort/scripts.pory"
TosaPort_OnWarp:
# 27 "data/maps/TosaPort/scripts.pory"
	map_script_2 VAR_TEMP_4, 1, TosaPort_EventScript_ArrivalHidePlayer
# 28 "data/maps/TosaPort/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, TosaPort_EventScript_WarpFaceNorthIfNoMon
# 29 "data/maps/TosaPort/scripts.pory"
	.2byte 0
# 30 "data/maps/TosaPort/scripts.pory"

# 31 "data/maps/TosaPort/scripts.pory"
@ The new game's intro (src/orchid_intro.c) ends out at sea, so the player arrives inside the docked Seagallop and
# 32 "data/maps/TosaPort/scripts.pory"
@ hops out onto the dock in front of it (dev_scripts/new_intro/arrive.py).
# 33 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_SetArrival::
# 34 "data/maps/TosaPort/scripts.pory"
	setvar VAR_TEMP_4, 1
# 35 "data/maps/TosaPort/scripts.pory"
	return
# 36 "data/maps/TosaPort/scripts.pory"

# 37 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_ArrivalHidePlayer::
# 38 "data/maps/TosaPort/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 39 "data/maps/TosaPort/scripts.pory"
	special OrchidIntro_HidePlayer
# 40 "data/maps/TosaPort/scripts.pory"
	end
# 41 "data/maps/TosaPort/scripts.pory"

# 42 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_Arrival::
# 43 "data/maps/TosaPort/scripts.pory"
	lockall
# 44 "data/maps/TosaPort/scripts.pory"
	delay 45
# 45 "data/maps/TosaPort/scripts.pory"
	special OrchidIntro_HopOffShip
# 46 "data/maps/TosaPort/scripts.pory"
	waitstate
# 47 "data/maps/TosaPort/scripts.pory"
	delay 16
# 48 "data/maps/TosaPort/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_SOUTH
# 49 "data/maps/TosaPort/scripts.pory"
	delay 8
# 50 "data/maps/TosaPort/scripts.pory"
	setvar VAR_TEMP_4, 0
# 51 "data/maps/TosaPort/scripts.pory"
	releaseall
# 52 "data/maps/TosaPort/scripts.pory"
	end
# 53 "data/maps/TosaPort/scripts.pory"

# 54 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_WarpFaceNorthIfNoMon::
# 55 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_SYS_POKEMON_GET, TosaPort_EventScript_WarpFaceNorthIfNoMon_End
# 56 "data/maps/TosaPort/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 57 "data/maps/TosaPort/scripts.pory"

# 58 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_WarpFaceNorthIfNoMon_End::
# 59 "data/maps/TosaPort/scripts.pory"
	end
# 60 "data/maps/TosaPort/scripts.pory"

# 61 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_TownSign::
# 62 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_TownSign, MSGBOX_SIGN
# 63 "data/maps/TosaPort/scripts.pory"
	end
# 64 "data/maps/TosaPort/scripts.pory"

# 65 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_TruckSign::
# 66 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_TruckSign, MSGBOX_SIGN
# 67 "data/maps/TosaPort/scripts.pory"
	end
# 68 "data/maps/TosaPort/scripts.pory"

# 69 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_ColdStorageSign::
# 70 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_ColdStorageSign, MSGBOX_SIGN
# 71 "data/maps/TosaPort/scripts.pory"
	end
# 72 "data/maps/TosaPort/scripts.pory"

# 73 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_GatewaySign::
# 74 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_GatewaySign, MSGBOX_SIGN
# 75 "data/maps/TosaPort/scripts.pory"
	end
# 76 "data/maps/TosaPort/scripts.pory"

# 77 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideTop::
# 78 "data/maps/TosaPort/scripts.pory"
	lockall
# 79 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG, TosaPort_EventScript_StarterGuide_AfterStarter
# 80 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideNoticePlayer
# 81 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_WalkLeft
# 82 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 83 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideGiveStarter
# 84 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_WalkRight
# 85 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 86 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_EventScript_StarterGuideFinish
# 87 "data/maps/TosaPort/scripts.pory"

# 88 "data/maps/TosaPort/scripts.pory"
@ The tile below the aide (24,36) is off the jetty, so come round via (23,35).
# 89 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideBottom::
# 90 "data/maps/TosaPort/scripts.pory"
	lockall
# 91 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG, TosaPort_EventScript_StarterGuide_AfterStarter
# 92 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideNoticePlayer
# 93 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, TosaPort_Movement_AideToBottomRow
# 94 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 95 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideGiveStarter
# 96 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, TosaPort_Movement_AideFromBottomRow
# 97 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 98 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_EventScript_StarterGuideFinish
# 99 "data/maps/TosaPort/scripts.pory"

# 100 "data/maps/TosaPort/scripts.pory"
@ Coord-triggered cutscene: use MSGBOX_DEFAULT + closemessage, never MSGBOX_NPC
# 101 "data/maps/TosaPort/scripts.pory"
@ (its faceplayer/release would turn a stale object and unfreeze every NPC mid-scene).
# 102 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideNoticePlayer::
# 103 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_FacePlayer
# 104 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 105 "data/maps/TosaPort/scripts.pory"
	playse SE_M_METRONOME
# 106 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_QuestionMark
# 107 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 108 "data/maps/TosaPort/scripts.pory"
	delay 16
# 109 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_YouMustBePlayer, MSGBOX_DEFAULT
# 110 "data/maps/TosaPort/scripts.pory"
	closemessage
# 111 "data/maps/TosaPort/scripts.pory"
	return
# 112 "data/maps/TosaPort/scripts.pory"

# 113 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideGiveStarter::
# 114 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
# 115 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 116 "data/maps/TosaPort/scripts.pory"
	playse SE_PIN
# 117 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_ExclamationMark
# 118 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 119 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_GivePokemon, MSGBOX_DEFAULT
# 120 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_PeerInsideBag, MSGBOX_DEFAULT
# 121 "data/maps/TosaPort/scripts.pory"
	closemessage
# 122 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_SYS_POKEMON_GET
# 123 "data/maps/TosaPort/scripts.pory"
	fadescreen FADE_TO_BLACK
# 124 "data/maps/TosaPort/scripts.pory"
	special ChooseStarterOverworld
# 125 "data/maps/TosaPort/scripts.pory"
	waitstate
# 126 "data/maps/TosaPort/scripts.pory"
	lockall
# 127 "data/maps/TosaPort/scripts.pory"
	bufferleadmonspeciesname STR_VAR_2
# 128 "data/maps/TosaPort/scripts.pory"
	playfanfare MUS_OBTAIN_TMHM
# 129 "data/maps/TosaPort/scripts.pory"
	message TosaPort_Text_ReceivedPokemon
# 130 "data/maps/TosaPort/scripts.pory"
	waitmessage
# 131 "data/maps/TosaPort/scripts.pory"
	waitfanfare
# 132 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_Nickname, MSGBOX_YESNO
# 133 "data/maps/TosaPort/scripts.pory"
	call_if_eq VAR_RESULT, 1, TosaPort_EventScript_GiveNickname
# 134 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG
# 135 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_StarterGuideTelokHint, MSGBOX_DEFAULT
# 136 "data/maps/TosaPort/scripts.pory"
	closemessage
# 137 "data/maps/TosaPort/scripts.pory"
	return
# 138 "data/maps/TosaPort/scripts.pory"

# 139 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideFinish::
# 140 "data/maps/TosaPort/scripts.pory"
	setvar VAR_TOSA_PORT_STATE, 1
# 141 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_PASS_AIDE
# 142 "data/maps/TosaPort/scripts.pory"
	releaseall
# 143 "data/maps/TosaPort/scripts.pory"
	end
# 144 "data/maps/TosaPort/scripts.pory"

# 145 "data/maps/TosaPort/scripts.pory"
@ ChangePokemonNickname reads the party slot from VAR_0x8004. The naming screen
# 146 "data/maps/TosaPort/scripts.pory"
@ pauses the script itself, so no waitstate (one here would hang forever).
# 147 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_GiveNickname::
# 148 "data/maps/TosaPort/scripts.pory"
	call Common_EventScript_GetGiftMonPartySlot
# 149 "data/maps/TosaPort/scripts.pory"
	call Common_EventScript_NameReceivedPartyMon
# 150 "data/maps/TosaPort/scripts.pory"
	lockall
# 151 "data/maps/TosaPort/scripts.pory"
	return
# 152 "data/maps/TosaPort/scripts.pory"

# 153 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuide_AfterStarter::
# 154 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 155 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_StarterGuideTelokHint, MSGBOX_DEFAULT
# 156 "data/maps/TosaPort/scripts.pory"
	releaseall
# 157 "data/maps/TosaPort/scripts.pory"
	end
# 158 "data/maps/TosaPort/scripts.pory"

# 159 "data/maps/TosaPort/scripts.pory"
TosaPort_Movement_AideToBottomRow:
# 160 "data/maps/TosaPort/scripts.pory"
	walk_left
# 161 "data/maps/TosaPort/scripts.pory"
	walk_down
# 162 "data/maps/TosaPort/scripts.pory"
	face_left
# 163 "data/maps/TosaPort/scripts.pory"
	step_end
# 164 "data/maps/TosaPort/scripts.pory"

# 165 "data/maps/TosaPort/scripts.pory"
TosaPort_Movement_AideFromBottomRow:
# 166 "data/maps/TosaPort/scripts.pory"
	walk_up
# 167 "data/maps/TosaPort/scripts.pory"
	walk_right
# 168 "data/maps/TosaPort/scripts.pory"
	step_end
# 169 "data/maps/TosaPort/scripts.pory"

# 170 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_YouMustBePlayer:
# 171 "data/maps/TosaPort/scripts.pory"
	.string "Ah! You must be {PLAYER}.\p"
# 172 "data/maps/TosaPort/scripts.pory"
	.string "Professor Palm sent me to meet you\n"
# 173 "data/maps/TosaPort/scripts.pory"
	.string "once the Seagallop-20 made port.$"
# 174 "data/maps/TosaPort/scripts.pory"

# 175 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_GivePokemon:
# 176 "data/maps/TosaPort/scripts.pory"
	.string "I've brought you a little welcome\n"
# 177 "data/maps/TosaPort/scripts.pory"
	.string "present on behalf of the University.\p"
# 178 "data/maps/TosaPort/scripts.pory"
	.string "With the journey being so long from\n"
# 179 "data/maps/TosaPort/scripts.pory"
	.string "Galar, we figured you wouldn't bring\l"
# 180 "data/maps/TosaPort/scripts.pory"
	.string "your partners along.$"
# 181 "data/maps/TosaPort/scripts.pory"

# 182 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_PeerInsideBag:
# 183 "data/maps/TosaPort/scripts.pory"
	.string "You peer inside the bag.$"
# 184 "data/maps/TosaPort/scripts.pory"

# 185 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_ReceivedPokemon:
# 186 "data/maps/TosaPort/scripts.pory"
	.string "You received a {STR_VAR_2}!$"
# 187 "data/maps/TosaPort/scripts.pory"

# 188 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_Nickname:
# 189 "data/maps/TosaPort/scripts.pory"
	.string "Would you like to give {STR_VAR_2} a\n"
# 190 "data/maps/TosaPort/scripts.pory"
	.string "nickname?$"
# 191 "data/maps/TosaPort/scripts.pory"

# 192 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_StarterGuideTelokHint:
# 193 "data/maps/TosaPort/scripts.pory"
	.string "The road to TELOK TOWN runs through\n"
# 194 "data/maps/TosaPort/scripts.pory"
	.string "the Tosa nature reserve to the north.\p"
# 195 "data/maps/TosaPort/scripts.pory"
	.string "You'll find Palm Labs there.$"
# 196 "data/maps/TosaPort/scripts.pory"

# 197 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_TownSign:
# 198 "data/maps/TosaPort/scripts.pory"
	.string "Welcome to Tosa!\n"
# 199 "data/maps/TosaPort/scripts.pory"
	.string "- The Tosa Tourism Board$"
# 200 "data/maps/TosaPort/scripts.pory"

# 201 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_GatewaySign:
# 202 "data/maps/TosaPort/scripts.pory"
	.string "Tosa Reserve Gateway\n"
# 203 "data/maps/TosaPort/scripts.pory"
	.string "Trainer passes strictly required$"
# 204 "data/maps/TosaPort/scripts.pory"

# 205 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_TruckSign:
# 206 "data/maps/TosaPort/scripts.pory"
	.string "Machamp Moving Co.\n"
# 207 "data/maps/TosaPort/scripts.pory"
	.string "No Load too Lumbersome!$"
# 208 "data/maps/TosaPort/scripts.pory"

# 209 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_ColdStorageSign:
# 210 "data/maps/TosaPort/scripts.pory"
	.string "Tosa Port Cold Storage$"

TosaPort_PassAide::
# 215 "data/maps/TosaPort/scripts.pory"
	lockall
# 216 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_0, MSGBOX_AUTOCLOSE
# 217 "data/maps/TosaPort/scripts.pory"
	clearflag FLAG_HIDE_PASS_AIDE
# 218 "data/maps/TosaPort/scripts.pory"
	addobject LOCALID_PASS_AIDE
# 219 "data/maps/TosaPort/scripts.pory"
	showobjectat LOCALID_PASS_AIDE, MAP_TOSA_PORT
# 220 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PLAYER, TosaPort_PassAide_Movement_0
# 221 "data/maps/TosaPort/scripts.pory"
	playSE SE_M_METRONOME
# 223 "data/maps/TosaPort/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 224 "data/maps/TosaPort/scripts.pory"
	compare VAR_0x8004, 10
	goto_if_eq TosaPort_PassAide_2
# 226 "data/maps/TosaPort/scripts.pory"
	compare VAR_0x8004, 12
	goto_if_eq TosaPort_PassAide_3
# 229 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_3
TosaPort_PassAide_1:
# 231 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 232 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_1
# 233 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_TOSA_PASS
# 234 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_2
# 235 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_4
# 236 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 237 "data/maps/TosaPort/scripts.pory"
	delay 48
# 238 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_5
# 239 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 240 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_3
# 241 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_4
# 242 "data/maps/TosaPort/scripts.pory"
	closemessage
# 243 "data/maps/TosaPort/scripts.pory"
	compare VAR_0x8004, 10
	goto_if_eq TosaPort_PassAide_8
# 245 "data/maps/TosaPort/scripts.pory"
	compare VAR_0x8004, 12
	goto_if_eq TosaPort_PassAide_9
# 248 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_8
TosaPort_PassAide_7:
# 250 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 252 "data/maps/TosaPort/scripts.pory"
	removeobject LOCALID_PASS_AIDE
# 253 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_RECEIVED_TOSA_PASS
# 254 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_PASS_AIDE
# 255 "data/maps/TosaPort/scripts.pory"
	setvar VAR_TOSA_PORT_STATE, 2
# 256 "data/maps/TosaPort/scripts.pory"
	releaseall
	end

TosaPort_PassAide_2:
# 225 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_1
	goto TosaPort_PassAide_1

TosaPort_PassAide_3:
# 227 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_2
	goto TosaPort_PassAide_1

TosaPort_PassAide_8:
# 244 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_6
	goto TosaPort_PassAide_7

TosaPort_PassAide_9:
# 246 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_7
	goto TosaPort_PassAide_7


TosaPort_ScrubbingSailor::
# 261 "data/maps/TosaPort/scripts.pory"
	lock
# 262 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 263 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq TosaPort_ScrubbingSailor_2
# 263 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TosaPort_ScrubbingSailor_2
# 266 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge TosaPort_ScrubbingSailor_3
# 269 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ScrubbingSailor_Text_2
TosaPort_ScrubbingSailor_1:
# 271 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_ScrubbingSailor_2:
# 264 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ScrubbingSailor_Text_0
	goto TosaPort_ScrubbingSailor_1

TosaPort_ScrubbingSailor_3:
# 267 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ScrubbingSailor_Text_1
	goto TosaPort_ScrubbingSailor_1


TosaPort_ShuntingSailor::
# 276 "data/maps/TosaPort/scripts.pory"
	lock
# 277 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 278 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TosaPort_ShuntingSailor_2
# 280 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq TosaPort_ShuntingSailor_3
# 282 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge TosaPort_ShuntingSailor_4
# 284 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_TOSA_PORT_CHOI_CRATES, TosaPort_ShuntingSailor_7
TosaPort_ShuntingSailor_6:
# 287 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_4
TosaPort_ShuntingSailor_1:
# 290 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_ShuntingSailor_2:
# 279 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_0
	goto TosaPort_ShuntingSailor_1

TosaPort_ShuntingSailor_3:
# 281 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_1
	goto TosaPort_ShuntingSailor_1

TosaPort_ShuntingSailor_4:
# 283 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_2
	goto TosaPort_ShuntingSailor_1

TosaPort_ShuntingSailor_5:
# 285 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_3
	goto TosaPort_ShuntingSailor_1

TosaPort_ShuntingSailor_7:
# 284 "data/maps/TosaPort/scripts.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_lt TosaPort_ShuntingSailor_5
	goto TosaPort_ShuntingSailor_6


TosaPort_VigorothCry::
# 296 "data/maps/TosaPort/scripts.pory"
	lock
# 297 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_TOSA_PORT_CHOI_CRATES, TosaPort_VigorothCry_3
TosaPort_VigorothCry_1:
# 316 "data/maps/TosaPort/scripts.pory"
	playmoncry SPECIES_VIGOROTH, CRY_MODE_NORMAL
# 317 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_4
# 318 "data/maps/TosaPort/scripts.pory"
	waitmoncry
# 319 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_VigorothCry_2:
# 298 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_0
# 299 "data/maps/TosaPort/scripts.pory"
	closemessage
# 300 "data/maps/TosaPort/scripts.pory"
	playse SE_BANG
# 301 "data/maps/TosaPort/scripts.pory"
	applymovement VAR_LAST_TALKED, TosaPort_VigorothCry_Movement_0
# 302 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 303 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_1
# 304 "data/maps/TosaPort/scripts.pory"
	closemessage
# 306 "data/maps/TosaPort/scripts.pory"
	playse SE_PIN
# 307 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_2
# 308 "data/maps/TosaPort/scripts.pory"
	closemessage
# 309 "data/maps/TosaPort/scripts.pory"
	applymovement VAR_LAST_TALKED, TosaPort_VigorothCry_Movement_1
# 310 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 311 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_3
# 312 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_TOSA_PORT_CHOI_CRATES
# 313 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_VigorothCry_3:
# 297 "data/maps/TosaPort/scripts.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_lt TosaPort_VigorothCry_2
	goto TosaPort_VigorothCry_1


TosaPort_ChefStall::
# 324 "data/maps/TosaPort/scripts.pory"
	lock
# 325 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 326 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_CHEF_STALL_MET, TosaPort_ChefStall_2
# 343 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_2
# 345 "data/maps/TosaPort/scripts.pory"
	call TosaPort_ChefStall_GateauHint
# 346 "data/maps/TosaPort/scripts.pory"
	pokemart ChefStallGoods
# 347 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_3
# 348 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_ChefStall_2:
# 327 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_0
# 336 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_CHEF_STALL_MET
# 337 "data/maps/TosaPort/scripts.pory"
	call TosaPort_ChefStall_GateauHint
# 338 "data/maps/TosaPort/scripts.pory"
	pokemart ChefStallGoods
# 339 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_1
# 340 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_ChefStall_GateauHint::
# 355 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_TASTE_OF_HOME
# 356 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_ChefStall_GateauHint_3
TosaPort_ChefStall_GateauHint_1:
	return

TosaPort_ChefStall_GateauHint_2:
# 357 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_GateauHint_Text_0
# 358 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_OLD_GATEAU
# 359 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_ChefStall_GateauHint_6
	goto TosaPort_ChefStall_GateauHint_1

TosaPort_ChefStall_GateauHint_3:
# 356 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_RECEIVED_CHEF_OLD_GATEAU, TosaPort_ChefStall_GateauHint_2
	goto TosaPort_ChefStall_GateauHint_1

TosaPort_ChefStall_GateauHint_6:
# 360 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_RECEIVED_CHEF_OLD_GATEAU
	goto TosaPort_ChefStall_GateauHint_1


	.align 2
# 366 "data/maps/TosaPort/scripts.pory"
ChefStallGoods:
# 367 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_LAVA_COOKIE
# 368 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_PEWTER_CRUNCHIES
# 369 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_OLD_GATEAU
# 370 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_BIG_MALASADA
# 371 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_SHALOUR_SABLE
	.2byte ITEM_NONE

TosaPort_GBAKid::
# 377 "data/maps/TosaPort/scripts.pory"
	lock
# 378 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 379 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_SYS_PHONE_ACTIVE, TosaPort_GBAKid_2
# 385 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES
# 386 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_5
# 391 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_GBA_BATTERIES
# 392 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_8
# 420 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_0
# 422 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_9
# 423 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_10, MSGBOX_YESNO
# 424 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TosaPort_GBAKid_11
# 429 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_12
# 430 "data/maps/TosaPort/scripts.pory"
	startquest QUEST_GBA_BATTERIES
# 431 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_2:
# 380 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_0
# 382 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_5:
# 387 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_1
# 388 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_8:
# 393 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES, SUB_QUEST_1
# 394 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_14
# 416 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_8
# 417 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_11:
# 425 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_11
# 426 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_14:
# 395 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_2
# 396 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_CELL_BATTERY
# 397 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_GBAKid_17
# 402 "data/maps/TosaPort/scripts.pory"
	removeitem ITEM_CELL_BATTERY
# 403 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_4
# 404 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_5
# 405 "data/maps/TosaPort/scripts.pory"
	checkplayergender
# 406 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, MALE
	goto_if_eq TosaPort_GBAKid_20
# 409 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_7
TosaPort_GBAKid_19:
# 411 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_COMPLETE_QUEST, QUEST_GBA_BATTERIES, SUB_QUEST_2
# 412 "data/maps/TosaPort/scripts.pory"
	completequest QUEST_GBA_BATTERIES
# 413 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_17:
# 398 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_3
# 399 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_20:
# 407 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_6
	goto TosaPort_GBAKid_19


TosaPort_StallDad::
# 436 "data/maps/TosaPort/scripts.pory"
	lock
# 437 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 438 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_GBA_BATTERIES
# 439 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_2
# 458 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES
# 459 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_5
# 464 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_5
# 465 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_2:
# 440 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES, SUB_QUEST_1
# 441 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_8
# 446 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_1
# 447 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_2
# 448 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_CELL_BATTERY
# 449 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_StallDad_11
# 453 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_3
# 454 "data/maps/TosaPort/scripts.pory"
	completesubquest QUEST_GBA_BATTERIES, SUB_QUEST_1
# 455 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_5:
# 460 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_4
# 461 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_8:
# 442 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_0
# 443 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_11:
# 450 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_RepelGuy::
# 470 "data/maps/TosaPort/scripts.pory"
	lock
# 471 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 472 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_RepelGuy_Text_0
# 475 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_BreakTrucker::
# 480 "data/maps/TosaPort/scripts.pory"
	lock
# 481 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 482 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_BreakTrucker_Text_0
# 483 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_LoadingTrucker::
# 488 "data/maps/TosaPort/scripts.pory"
	lock
# 489 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 490 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_LoadingTrucker_Text_0
# 492 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_OldMan::
# 499 "data/maps/TosaPort/scripts.pory"
	lock
# 500 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_SYS_PHONE_ACTIVE, TosaPort_OldMan_2
# 506 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_HEART_SCALE
# 507 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_5
# 512 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_HEART_SCALE
# 513 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_8
# 523 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_0
# 525 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 526 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_3
# 527 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_4
# 528 "data/maps/TosaPort/scripts.pory"
	startquest QUEST_HEART_SCALE
# 529 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_HEART_SCALE
# 530 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_11
TosaPort_OldMan_10:
# 533 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_2:
# 501 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_0
# 503 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_5:
# 508 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_1
# 509 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_8:
# 514 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_HEART_SCALE
# 515 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_14
TosaPort_OldMan_13:
# 518 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 519 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_2
# 520 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_11:
# 531 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_OldMan_ShowHeartScale
	goto TosaPort_OldMan_10

TosaPort_OldMan_14:
# 516 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_OldMan_ShowHeartScale
	goto TosaPort_OldMan_13


TosaPort_OldMan_ShowHeartScale::
# 538 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 539 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_0, MSGBOX_YESNO
# 540 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TosaPort_OldMan_ShowHeartScale_2
# 545 "data/maps/TosaPort/scripts.pory"
	checkitemspace ITEM_SOOTHE_BELL
# 546 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_OldMan_ShowHeartScale_5
# 551 "data/maps/TosaPort/scripts.pory"
	removeitem ITEM_HEART_SCALE
# 552 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_3
# 553 "data/maps/TosaPort/scripts.pory"
	closemessage
# 554 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_MAN, TosaPort_PassAide_Movement_4
# 555 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_VigorothCry_Movement_1
# 556 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 557 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_4
# 558 "data/maps/TosaPort/scripts.pory"
	closemessage
# 559 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_OldMan_ShowHeartScale_Movement_0
# 560 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 561 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_5
# 562 "data/maps/TosaPort/scripts.pory"
	closemessage
# 563 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_PassAide_Movement_5
# 564 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 565 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_6
# 566 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_SOOTHE_BELL
# 567 "data/maps/TosaPort/scripts.pory"
	completequest QUEST_HEART_SCALE
# 568 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_MAN, TosaPort_OldMan_ShowHeartScale_Movement_1
# 569 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_OldMan_ShowHeartScale_Movement_1
# 570 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 571 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_ShowHeartScale_2:
# 541 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_1
# 542 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_ShowHeartScale_5:
# 547 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_2
# 548 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_OldWoman::
# 576 "data/maps/TosaPort/scripts.pory"
	lock
# 577 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_HEART_SCALE
# 578 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldWoman_2
# 583 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldWoman_Text_1
# 585 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldWoman_2:
# 579 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldWoman_Text_0
# 580 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Skitty::
# 590 "data/maps/TosaPort/scripts.pory"
	lock
# 591 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 592 "data/maps/TosaPort/scripts.pory"
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
# 593 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Skitty_Text_0
# 594 "data/maps/TosaPort/scripts.pory"
	waitmoncry
# 595 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Fisherman::
# 600 "data/maps/TosaPort/scripts.pory"
	lock
# 601 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 602 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Fisherman_Text_0
# 604 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Tuber::
# 609 "data/maps/TosaPort/scripts.pory"
	lock
# 610 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 611 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Tuber_Text_0
# 615 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_ColdStorageGuard::
# 620 "data/maps/TosaPort/scripts.pory"
	lock
# 621 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 622 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ColdStorageGuard_Text_0
# 624 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Martin::
# 629 "data/maps/TosaPort/scripts.pory"
	lock
# 630 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 631 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Martin_Text_0
# 633 "data/maps/TosaPort/scripts.pory"
	pokemart MartinsMartGoods
# 634 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Martin_Text_1
# 635 "data/maps/TosaPort/scripts.pory"
	release
	end


	.align 2
# 639 "data/maps/TosaPort/scripts.pory"
MartinsMartGoods:
# 640 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_POTION
# 641 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_POKE_BALL
# 642 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 643 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 644 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_REPEL
	.2byte ITEM_NONE

# 220 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_0:
# 220 "data/maps/TosaPort/scripts.pory"
	emote_question_mark
# 220 "data/maps/TosaPort/scripts.pory"
	face_down
	step_end

# 225 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_1:
# 225 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 225 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 225 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 225 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 225 "data/maps/TosaPort/scripts.pory"
	walk_fast_left
# 225 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
	step_end

# 227 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_2:
# 227 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 227 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 227 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 227 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 227 "data/maps/TosaPort/scripts.pory"
	walk_fast_right
# 227 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
	step_end

# 229 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_3:
# 229 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 229 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 229 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 229 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 229 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
	step_end

# 235 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_4:
# 235 "data/maps/TosaPort/scripts.pory"
	face_right
	step_end

# 238 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_5:
# 238 "data/maps/TosaPort/scripts.pory"
	face_player
	step_end

# 244 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_6:
# 244 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 244 "data/maps/TosaPort/scripts.pory"
	walk_fast_right
# 244 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 244 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 244 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 244 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
	step_end

# 246 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_7:
# 246 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 246 "data/maps/TosaPort/scripts.pory"
	walk_fast_left
# 246 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 246 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 246 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 246 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
	step_end

# 248 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_8:
# 248 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 248 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 248 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 248 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 248 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
	step_end

# 301 "data/maps/TosaPort/scripts.pory"
TosaPort_VigorothCry_Movement_0:
# 301 "data/maps/TosaPort/scripts.pory"
	emote_exclamation_mark
# 301 "data/maps/TosaPort/scripts.pory"
	delay_16
# 301 "data/maps/TosaPort/scripts.pory"
	delay_16
	step_end

# 309 "data/maps/TosaPort/scripts.pory"
TosaPort_VigorothCry_Movement_1:
# 309 "data/maps/TosaPort/scripts.pory"
	face_left
	step_end

# 559 "data/maps/TosaPort/scripts.pory"
TosaPort_OldMan_ShowHeartScale_Movement_0:
# 559 "data/maps/TosaPort/scripts.pory"
	emote_heart
	step_end

# 568 "data/maps/TosaPort/scripts.pory"
TosaPort_OldMan_ShowHeartScale_Movement_1:
# 568 "data/maps/TosaPort/scripts.pory"
	face_down
	step_end

TosaPort_PassAide_Text_0:
# 216 "data/maps/TosaPort/scripts.pory"
	.string "WAIT! {PLAYER}!$"

TosaPort_PassAide_Text_1:
# 232 "data/maps/TosaPort/scripts.pory"
	.string "I...I need to give you this as well.$"

TosaPort_PassAide_Text_2:
# 234 "data/maps/TosaPort/scripts.pory"
	.string "Without a Tosa Pass, you won't be\n"
	.string "allowed onto the reserve. Normally you\l"
	.string "could take the underground...$"

TosaPort_PassAide_Text_3:
# 240 "data/maps/TosaPort/scripts.pory"
	.string "One more thing, if you haven't already I\n"
	.string "recommend you check out the markets\l"
	.string "here in the port. There's all sorts of\l"
	.string "supplies a trainer might need.$"

TosaPort_PassAide_Text_4:
# 241 "data/maps/TosaPort/scripts.pory"
	.string "Anyway, that's all from me. You better\n"
	.string "get going, I wouldn't want to keep the\l"
	.string "Professor waiting!$"

TosaPort_ScrubbingSailor_Text_0:
# 264 "data/maps/TosaPort/scripts.pory"
	.string "Gotta keep this jetty looking ship-\n"
	.string "shape!$"

TosaPort_ScrubbingSailor_Text_1:
# 267 "data/maps/TosaPort/scripts.pory"
	.string "I scrub with sea water, and it dries\n"
	.string "white. Then I scrub off the salt.$"

TosaPort_ScrubbingSailor_Text_2:
# 269 "data/maps/TosaPort/scripts.pory"
	.string "I'm not allowed tap water for the jetty.\n"
	.string "Luckily, I've got the sea.$"

TosaPort_ShuntingSailor_Text_0:
# 279 "data/maps/TosaPort/scripts.pory"
	.string "There are no water ships today. It's\n"
	.string "just the fruit from Hoenn.$"

TosaPort_ShuntingSailor_Text_1:
# 281 "data/maps/TosaPort/scripts.pory"
	.string "They're rebuilding at Inka City! My\n"
	.string "Vigoroth gave them its lunch money.$"

TosaPort_ShuntingSailor_Text_2:
# 283 "data/maps/TosaPort/scripts.pory"
	.string "Two water ships came in this morning.\n"
	.string "They're charging by the bucket.$"

TosaPort_ShuntingSailor_Text_3:
# 285 "data/maps/TosaPort/scripts.pory"
	.string "Meridian Lines pays double, and all they\n"
	.string "ask is that nobody looks. So I don't.$"

TosaPort_ShuntingSailor_Text_4:
# 287 "data/maps/TosaPort/scripts.pory"
	.string "It's a good thing I have my Vigoroth\n"
	.string "with me!$"

TosaPort_VigorothCry_Text_0:
# 298 "data/maps/TosaPort/scripts.pory"
	.string "Vigoroth's carrying a crate with a gold\n"
	.string "star stamped on the side. It has four\l"
	.string "points, like a compass.$"

TosaPort_VigorothCry_Text_1:
# 303 "data/maps/TosaPort/scripts.pory"
	.string "The crate jumped. Something inside it\n"
	.string "moved!$"

TosaPort_VigorothCry_Text_2:
# 307 "data/maps/TosaPort/scripts.pory"
	.string "FOREMAN: Oi! That's Meridian Lines\n"
	.string "cargo. Fragile. Round the back of the\l"
	.string "truck with it, Vigoroth, now.$"

TosaPort_VigorothCry_Text_3:
# 311 "data/maps/TosaPort/scripts.pory"
	.string "FOREMAN: You didn't see that. Crates\n"
	.string "don't move. Mr. Choi's crates especially.$"

TosaPort_VigorothCry_Text_4:
# 317 "data/maps/TosaPort/scripts.pory"
	.string "Vigoroth: Urraw!$"

TosaPort_ChefStall_Text_0:
# 327 "data/maps/TosaPort/scripts.pory"
	.string "Bonjour!\p"
	.string "I have travelled many miles from my\n"
	.string "home in Kalos...mais alors I have grown\l"
	.string "tired.\p"
	.string "I decided that it was time to share my\n"
	.string "love for la cuisine du monde avec the\l"
	.string "people!\p"
	.string "Have a look at my goods, see they are\n"
	.string "the most fresh, non?$"

TosaPort_ChefStall_Text_1:
# 339 "data/maps/TosaPort/scripts.pory"
	.string "See you again, mon ami!$"

TosaPort_ChefStall_Text_2:
# 343 "data/maps/TosaPort/scripts.pory"
	.string "Good to see you mon ami!\n"
	.string "What can I get for you?$"

TosaPort_ChefStall_Text_3:
# 347 "data/maps/TosaPort/scripts.pory"
	.string "Always a pleasure, mon ami!$"

TosaPort_ChefStall_GateauHint_Text_0:
# 357 "data/maps/TosaPort/scripts.pory"
	.string "Quoi? Someone from Kalos is missing\n"
	.string "home? Bien sûr, they only need a taste\l"
	.string "of my delicious gateau! Bring this to\l"
	.string "ton ami, mon ami.$"

TosaPort_GBAKid_Text_0:
# 380 "data/maps/TosaPort/scripts.pory"
	.string "Ugh, Dad's making me watch his stall.\n"
	.string "At least he let me bring my GBA.$"

TosaPort_GBAKid_Text_1:
# 387 "data/maps/TosaPort/scripts.pory"
	.string "I've been helping my Dad sell fruit we\n"
	.string "import from Hoenn.$"

TosaPort_GBAKid_Text_2:
# 395 "data/maps/TosaPort/scripts.pory"
	.string "You found Dad? Did he give you some\n"
	.string "batteries?$"

TosaPort_GBAKid_Text_3:
# 398 "data/maps/TosaPort/scripts.pory"
	.string "Huh? Dad said he gave you one. Did you\n"
	.string "lose it?$"

TosaPort_GBAKid_Text_4:
# 403 "data/maps/TosaPort/scripts.pory"
	.string "{PLAYER} handed over the Cell\n"
	.string "Battery.$"

TosaPort_GBAKid_Text_5:
# 404 "data/maps/TosaPort/scripts.pory"
	.string "A Cell Battery? I guess that'd work!$"

TosaPort_GBAKid_Text_6:
# 407 "data/maps/TosaPort/scripts.pory"
	.string "Thanks mister. Now that I've got some\n"
	.string "power again, do you fancy trading\l"
	.string "Pokémon with me? If you have a\l"
	.string "Magnemite I can trade you my Corsola.$"

TosaPort_GBAKid_Text_7:
# 409 "data/maps/TosaPort/scripts.pory"
	.string "Thanks miss. Now that I've got some\n"
	.string "power again, do you fancy trading\l"
	.string "Pokémon with me? If you have a\l"
	.string "Magnemite I can trade you my Corsola.$"

TosaPort_GBAKid_Text_8:
# 416 "data/maps/TosaPort/scripts.pory"
	.string "Did you find Dad yet? He said he was\n"
	.string "only getting a snack. That was ages\l"
	.string "ago…$"

TosaPort_GBAKid_Text_9:
# 422 "data/maps/TosaPort/scripts.pory"
	.string "…And now the batteries are flat! Dad\n"
	.string "wandered off for a snack ages ago.$"

TosaPort_GBAKid_Text_10:
# 423 "data/maps/TosaPort/scripts.pory"
	.string "Could you find him and ask him for some\n"
	.string "batteries?$"

TosaPort_GBAKid_Text_11:
# 425 "data/maps/TosaPort/scripts.pory"
	.string "Ugh, adults are so lame!$"

TosaPort_GBAKid_Text_12:
# 429 "data/maps/TosaPort/scripts.pory"
	.string "Thanks! Dad said he was in the mood for\n"
	.string "something sweet.$"

TosaPort_StallDad_Text_0:
# 442 "data/maps/TosaPort/scripts.pory"
	.string "Go on, take that battery to my boy. I'll\n"
	.string "be back… after one more gateau.$"

TosaPort_StallDad_Text_1:
# 446 "data/maps/TosaPort/scripts.pory"
	.string "Huh? My boy sent you? He wants\n"
	.string "batteries for that game of his?$"

TosaPort_StallDad_Text_2:
# 447 "data/maps/TosaPort/scripts.pory"
	.string "Hmm… All I've got is this. I picked it up\n"
	.string "at the market this morning. A battery's\l"
	.string "a battery, right?$"

TosaPort_StallDad_Text_3:
# 453 "data/maps/TosaPort/scripts.pory"
	.string "Tell him I'll be back once I've finished\n"
	.string "my Old Gateau. Or two.$"

TosaPort_StallDad_Text_4:
# 460 "data/maps/TosaPort/scripts.pory"
	.string "My boy runs that fruit stall better\n"
	.string "than I do! Shh… don't tell him I said\l"
	.string "that.$"

TosaPort_StallDad_Text_5:
# 464 "data/maps/TosaPort/scripts.pory"
	.string "Mmm! The Old Gateau at this stall is\n"
	.string "magnifique. Don't tell anyone you saw me\l"
	.string "here. I'm meant to be minding our fruit\l"
	.string "stall.$"

TosaPort_RepelGuy_Text_0:
# 472 "data/maps/TosaPort/scripts.pory"
	.string "I read in “Pokémon Garden” that\n"
	.string "spraying repel on your flowers can keep\l"
	.string "bug Pokémon at bay.$"

TosaPort_BreakTrucker_Text_0:
# 482 "data/maps/TosaPort/scripts.pory"
	.string "Buzz off, I'm on my break!$"

TosaPort_LoadingTrucker_Text_0:
# 490 "data/maps/TosaPort/scripts.pory"
	.string "I wish my Pokémon was strong enough to\n"
	.string "load this truck...$"

TosaPort_OldMan_Text_0:
# 501 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu-fu...I met my wife at this very\n"
	.string "spot 10 years ago.$"

TosaPort_OldMan_Text_1:
# 508 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu-fu… I asked her again, and she\n"
	.string "said yes again. Some things never\l"
	.string "change.$"

TosaPort_OldMan_Text_2:
# 519 "data/maps/TosaPort/scripts.pory"
	.string "(Psst… When I was young, Heart Scales\n"
	.string "used to wash up on the riverbanks of\l"
	.string "the reserve, just north of here.)$"

TosaPort_OldMan_Text_3:
# 526 "data/maps/TosaPort/scripts.pory"
	.string "(Psst… I proposed to her right here,\n"
	.string "with a Heart Scale. I lost it years ago.)$"

TosaPort_OldMan_Text_4:
# 527 "data/maps/TosaPort/scripts.pory"
	.string "(I'd love to see one again… Fu-fu…)$"

TosaPort_OldMan_ShowHeartScale_Text_0:
# 539 "data/maps/TosaPort/scripts.pory"
	.string "Wh-what's that? A Heart Scale?! Could\n"
	.string "I… borrow it? There's something I'd like\l"
	.string "to do.$"

TosaPort_OldMan_ShowHeartScale_Text_1:
# 541 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu… I understand. It's a precious\n"
	.string "thing.$"

TosaPort_OldMan_ShowHeartScale_Text_2:
# 547 "data/maps/TosaPort/scripts.pory"
	.string "Hm? Your Bag looks awfully full, young\n"
	.string "one. Come back once you've made a little\l"
	.string "room.$"

TosaPort_OldMan_ShowHeartScale_Text_3:
# 552 "data/maps/TosaPort/scripts.pory"
	.string "{PLAYER} handed over the Heart Scale.$"

TosaPort_OldMan_ShowHeartScale_Text_4:
# 557 "data/maps/TosaPort/scripts.pory"
	.string "Dear… do you remember this? Will you\n"
	.string "marry me… again?$"

TosaPort_OldMan_ShowHeartScale_Text_5:
# 561 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha! You old romantic… Of course I\n"
	.string "will!$"

TosaPort_OldMan_ShowHeartScale_Text_6:
# 565 "data/maps/TosaPort/scripts.pory"
	.string "Thank you, dearie. Please, take this. It\n"
	.string "was a gift for our Pokémon we received\l"
	.string "on our wedding day. I hope it brings you\l"
	.string "and your Pokémon as much joy as it did\l"
	.string "for us.$"

TosaPort_OldWoman_Text_0:
# 579 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha… he proposed again! At our\n"
	.string "age! Life is too short, dearie.$"

TosaPort_OldWoman_Text_1:
# 583 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha...we were so reckless back\n"
	.string "then...life is too short...$"

TosaPort_Skitty_Text_0:
# 593 "data/maps/TosaPort/scripts.pory"
	.string "Skitty: Meooow!$"

TosaPort_Fisherman_Text_0:
# 602 "data/maps/TosaPort/scripts.pory"
	.string "I came all this way from Pasira City to\n"
	.string "fish in the reserve.$"

TosaPort_Tuber_Text_0:
# 611 "data/maps/TosaPort/scripts.pory"
	.string "Awww...\n"
	.string "I was hoping to swim while visiting\l"
	.string "Daddy, but the current here is too\l"
	.string "strong!$"

TosaPort_ColdStorageGuard_Text_0:
# 622 "data/maps/TosaPort/scripts.pory"
	.string "The site's open, pal, but mind your\n"
	.string "step. The floor in there is solid ice.$"

TosaPort_Martin_Text_0:
# 631 "data/maps/TosaPort/scripts.pory"
	.string "Welcome to Martin's Mart!\n"
	.string "Trainer Supplies and Sundries.$"

TosaPort_Martin_Text_1:
# 634 "data/maps/TosaPort/scripts.pory"
	.string "Come back soon!$"
