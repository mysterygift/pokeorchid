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
	map_script_2 VAR_TEMP_1, 1, ChoiStory_EventScript_Jetty
# 11 "data/maps/TosaPort/scripts.pory"
	.2byte 0
# 12 "data/maps/TosaPort/scripts.pory"

# 13 "data/maps/TosaPort/scripts.pory"
@ The player arrives with their Rotom Phone (PHONE on the start menu). It stays offline until
# 14 "data/maps/TosaPort/scripts.pory"
@ Prof. Palm connects it in Palm Labs (FLAG_SYS_PHONE_ACTIVE); quest givers wait for that.
# 15 "data/maps/TosaPort/scripts.pory"
TosaPort_OnTransition:
# 16 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_VISITED_TOSA_PORT
# 17 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_SYS_ROTOM_PHONE_GET
# 18 "data/maps/TosaPort/scripts.pory"
	call PakStory_EventScript_PlaceOwner
# 19 "data/maps/TosaPort/scripts.pory"
	call ChoiStory_EventScript_PlaceTosaPort
# 20 "data/maps/TosaPort/scripts.pory"
	end
# 21 "data/maps/TosaPort/scripts.pory"

# 22 "data/maps/TosaPort/scripts.pory"
@ After object events exist; RunScriptImmediately — use only instant cmds (turnobject is OK).
# 23 "data/maps/TosaPort/scripts.pory"
TosaPort_OnWarp:
# 24 "data/maps/TosaPort/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, TosaPort_EventScript_WarpFaceNorthIfNoMon
# 25 "data/maps/TosaPort/scripts.pory"
	.2byte 0
# 26 "data/maps/TosaPort/scripts.pory"

# 27 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_WarpFaceNorthIfNoMon::
# 28 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_SYS_POKEMON_GET, TosaPort_EventScript_WarpFaceNorthIfNoMon_End
# 29 "data/maps/TosaPort/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 30 "data/maps/TosaPort/scripts.pory"

# 31 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_WarpFaceNorthIfNoMon_End::
# 32 "data/maps/TosaPort/scripts.pory"
	end
# 33 "data/maps/TosaPort/scripts.pory"

# 34 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_TownSign::
# 35 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_TownSign, MSGBOX_SIGN
# 36 "data/maps/TosaPort/scripts.pory"
	end
# 37 "data/maps/TosaPort/scripts.pory"

# 38 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_TruckSign::
# 39 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_TruckSign, MSGBOX_SIGN
# 40 "data/maps/TosaPort/scripts.pory"
	end
# 41 "data/maps/TosaPort/scripts.pory"

# 42 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_ColdStorageSign::
# 43 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_ColdStorageSign, MSGBOX_SIGN
# 44 "data/maps/TosaPort/scripts.pory"
	end
# 45 "data/maps/TosaPort/scripts.pory"

# 46 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_GatewaySign::
# 47 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_GatewaySign, MSGBOX_SIGN
# 48 "data/maps/TosaPort/scripts.pory"
	end
# 49 "data/maps/TosaPort/scripts.pory"

# 50 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideTop::
# 51 "data/maps/TosaPort/scripts.pory"
	lockall
# 52 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG, TosaPort_EventScript_StarterGuide_AfterStarter
# 53 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideNoticePlayer
# 54 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_WalkLeft
# 55 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 56 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideGiveStarter
# 57 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_WalkRight
# 58 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 59 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_EventScript_StarterGuideFinish
# 60 "data/maps/TosaPort/scripts.pory"

# 61 "data/maps/TosaPort/scripts.pory"
@ The tile below the aide (24,36) is off the jetty, so come round via (23,35).
# 62 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideBottom::
# 63 "data/maps/TosaPort/scripts.pory"
	lockall
# 64 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG, TosaPort_EventScript_StarterGuide_AfterStarter
# 65 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideNoticePlayer
# 66 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, TosaPort_Movement_AideToBottomRow
# 67 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 68 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideGiveStarter
# 69 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, TosaPort_Movement_AideFromBottomRow
# 70 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 71 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_EventScript_StarterGuideFinish
# 72 "data/maps/TosaPort/scripts.pory"

# 73 "data/maps/TosaPort/scripts.pory"
@ Coord-triggered cutscene: use MSGBOX_DEFAULT + closemessage, never MSGBOX_NPC
# 74 "data/maps/TosaPort/scripts.pory"
@ (its faceplayer/release would turn a stale object and unfreeze every NPC mid-scene).
# 75 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideNoticePlayer::
# 76 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_FacePlayer
# 77 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 78 "data/maps/TosaPort/scripts.pory"
	playse SE_M_METRONOME
# 79 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_QuestionMark
# 80 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 81 "data/maps/TosaPort/scripts.pory"
	delay 16
# 82 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_YouMustBePlayer, MSGBOX_DEFAULT
# 83 "data/maps/TosaPort/scripts.pory"
	closemessage
# 84 "data/maps/TosaPort/scripts.pory"
	return
# 85 "data/maps/TosaPort/scripts.pory"

# 86 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideGiveStarter::
# 87 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
# 88 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 89 "data/maps/TosaPort/scripts.pory"
	playse SE_PIN
# 90 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_ExclamationMark
# 91 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 92 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_GivePokemon, MSGBOX_DEFAULT
# 93 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_PeerInsideBag, MSGBOX_DEFAULT
# 94 "data/maps/TosaPort/scripts.pory"
	closemessage
# 95 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_SYS_POKEMON_GET
# 96 "data/maps/TosaPort/scripts.pory"
	fadescreen FADE_TO_BLACK
# 97 "data/maps/TosaPort/scripts.pory"
	special ChooseStarterOverworld
# 98 "data/maps/TosaPort/scripts.pory"
	waitstate
# 99 "data/maps/TosaPort/scripts.pory"
	lockall
# 100 "data/maps/TosaPort/scripts.pory"
	bufferleadmonspeciesname STR_VAR_2
# 101 "data/maps/TosaPort/scripts.pory"
	playfanfare MUS_OBTAIN_TMHM
# 102 "data/maps/TosaPort/scripts.pory"
	message TosaPort_Text_ReceivedPokemon
# 103 "data/maps/TosaPort/scripts.pory"
	waitmessage
# 104 "data/maps/TosaPort/scripts.pory"
	waitfanfare
# 105 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_Nickname, MSGBOX_YESNO
# 106 "data/maps/TosaPort/scripts.pory"
	call_if_eq VAR_RESULT, 1, TosaPort_EventScript_GiveNickname
# 107 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG
# 108 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_StarterGuideTelokHint, MSGBOX_DEFAULT
# 109 "data/maps/TosaPort/scripts.pory"
	closemessage
# 110 "data/maps/TosaPort/scripts.pory"
	return
# 111 "data/maps/TosaPort/scripts.pory"

# 112 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideFinish::
# 113 "data/maps/TosaPort/scripts.pory"
	setvar VAR_TOSA_PORT_STATE, 1
# 114 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_PASS_AIDE
# 115 "data/maps/TosaPort/scripts.pory"
	releaseall
# 116 "data/maps/TosaPort/scripts.pory"
	end
# 117 "data/maps/TosaPort/scripts.pory"

# 118 "data/maps/TosaPort/scripts.pory"
@ ChangePokemonNickname reads the party slot from VAR_0x8004. The naming screen
# 119 "data/maps/TosaPort/scripts.pory"
@ pauses the script itself, so no waitstate (one here would hang forever).
# 120 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_GiveNickname::
# 121 "data/maps/TosaPort/scripts.pory"
	call Common_EventScript_GetGiftMonPartySlot
# 122 "data/maps/TosaPort/scripts.pory"
	call Common_EventScript_NameReceivedPartyMon
# 123 "data/maps/TosaPort/scripts.pory"
	lockall
# 124 "data/maps/TosaPort/scripts.pory"
	return
# 125 "data/maps/TosaPort/scripts.pory"

# 126 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuide_AfterStarter::
# 127 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 128 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_StarterGuideTelokHint, MSGBOX_DEFAULT
# 129 "data/maps/TosaPort/scripts.pory"
	releaseall
# 130 "data/maps/TosaPort/scripts.pory"
	end
# 131 "data/maps/TosaPort/scripts.pory"

# 132 "data/maps/TosaPort/scripts.pory"
TosaPort_Movement_AideToBottomRow:
# 133 "data/maps/TosaPort/scripts.pory"
	walk_left
# 134 "data/maps/TosaPort/scripts.pory"
	walk_down
# 135 "data/maps/TosaPort/scripts.pory"
	face_left
# 136 "data/maps/TosaPort/scripts.pory"
	step_end
# 137 "data/maps/TosaPort/scripts.pory"

# 138 "data/maps/TosaPort/scripts.pory"
TosaPort_Movement_AideFromBottomRow:
# 139 "data/maps/TosaPort/scripts.pory"
	walk_up
# 140 "data/maps/TosaPort/scripts.pory"
	walk_right
# 141 "data/maps/TosaPort/scripts.pory"
	step_end
# 142 "data/maps/TosaPort/scripts.pory"

# 143 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_YouMustBePlayer:
# 144 "data/maps/TosaPort/scripts.pory"
	.string "Ah! You must be {PLAYER}.\p"
# 145 "data/maps/TosaPort/scripts.pory"
	.string "Professor Palm sent me to meet you\n"
# 146 "data/maps/TosaPort/scripts.pory"
	.string "once the Seagallop-20 made port.$"
# 147 "data/maps/TosaPort/scripts.pory"

# 148 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_GivePokemon:
# 149 "data/maps/TosaPort/scripts.pory"
	.string "I've brought you a little welcome\n"
# 150 "data/maps/TosaPort/scripts.pory"
	.string "present on behalf of the University.\p"
# 151 "data/maps/TosaPort/scripts.pory"
	.string "With the journey being so long from\n"
# 152 "data/maps/TosaPort/scripts.pory"
	.string "Galar, we figured you wouldn't bring\l"
# 153 "data/maps/TosaPort/scripts.pory"
	.string "your partners along.$"
# 154 "data/maps/TosaPort/scripts.pory"

# 155 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_PeerInsideBag:
# 156 "data/maps/TosaPort/scripts.pory"
	.string "You peer inside the bag.$"
# 157 "data/maps/TosaPort/scripts.pory"

# 158 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_ReceivedPokemon:
# 159 "data/maps/TosaPort/scripts.pory"
	.string "You received a {STR_VAR_2}!$"
# 160 "data/maps/TosaPort/scripts.pory"

# 161 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_Nickname:
# 162 "data/maps/TosaPort/scripts.pory"
	.string "Would you like to give {STR_VAR_2} a\n"
# 163 "data/maps/TosaPort/scripts.pory"
	.string "nickname?$"
# 164 "data/maps/TosaPort/scripts.pory"

# 165 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_StarterGuideTelokHint:
# 166 "data/maps/TosaPort/scripts.pory"
	.string "The road to TELOK TOWN runs through\n"
# 167 "data/maps/TosaPort/scripts.pory"
	.string "the Tosa nature reserve to the north.\p"
# 168 "data/maps/TosaPort/scripts.pory"
	.string "You'll find Palm Labs there.$"
# 169 "data/maps/TosaPort/scripts.pory"

# 170 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_TownSign:
# 171 "data/maps/TosaPort/scripts.pory"
	.string "Welcome to Tosa!\n"
# 172 "data/maps/TosaPort/scripts.pory"
	.string "- The Tosa Tourism Board$"
# 173 "data/maps/TosaPort/scripts.pory"

# 174 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_GatewaySign:
# 175 "data/maps/TosaPort/scripts.pory"
	.string "Tosa Reserve Gateway\n"
# 176 "data/maps/TosaPort/scripts.pory"
	.string "Trainer passes strictly required$"
# 177 "data/maps/TosaPort/scripts.pory"

# 178 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_TruckSign:
# 179 "data/maps/TosaPort/scripts.pory"
	.string "Machamp Moving Co.\n"
# 180 "data/maps/TosaPort/scripts.pory"
	.string "No Load too Lumbersome!$"
# 181 "data/maps/TosaPort/scripts.pory"

# 182 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_ColdStorageSign:
# 183 "data/maps/TosaPort/scripts.pory"
	.string "Tosa Port Cold Storage$"

TosaPort_PassAide::
# 188 "data/maps/TosaPort/scripts.pory"
	lockall
# 189 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_0, MSGBOX_AUTOCLOSE
# 190 "data/maps/TosaPort/scripts.pory"
	clearflag FLAG_HIDE_PASS_AIDE
# 191 "data/maps/TosaPort/scripts.pory"
	addobject LOCALID_PASS_AIDE
# 192 "data/maps/TosaPort/scripts.pory"
	showobjectat LOCALID_PASS_AIDE, MAP_TOSA_PORT
# 193 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PLAYER, TosaPort_PassAide_Movement_0
# 194 "data/maps/TosaPort/scripts.pory"
	playSE SE_M_METRONOME
# 195 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_1
# 198 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 199 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_1
# 200 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_TOSA_PASS
# 201 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_2
# 202 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_2
# 203 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 204 "data/maps/TosaPort/scripts.pory"
	delay 48
# 205 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_3
# 206 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 207 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_3
# 208 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_4
# 209 "data/maps/TosaPort/scripts.pory"
	closemessage
# 210 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_4
# 211 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 212 "data/maps/TosaPort/scripts.pory"
	hideobjectat LOCALID_PASS_AIDE, MAP_TOSA_PORT
# 213 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_RECEIVED_TOSA_PASS
# 214 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_PASS_AIDE
# 215 "data/maps/TosaPort/scripts.pory"
	setvar VAR_TOSA_PORT_STATE, 2
# 216 "data/maps/TosaPort/scripts.pory"
	releaseall
	end


TosaPort_ScrubbingSailor::
# 221 "data/maps/TosaPort/scripts.pory"
	lock
# 222 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 223 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq TosaPort_ScrubbingSailor_2
# 223 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TosaPort_ScrubbingSailor_2
# 226 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge TosaPort_ScrubbingSailor_3
# 229 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ScrubbingSailor_Text_2
TosaPort_ScrubbingSailor_1:
# 231 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_ScrubbingSailor_2:
# 224 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ScrubbingSailor_Text_0
	goto TosaPort_ScrubbingSailor_1

TosaPort_ScrubbingSailor_3:
# 227 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ScrubbingSailor_Text_1
	goto TosaPort_ScrubbingSailor_1


TosaPort_ShuntingSailor::
# 236 "data/maps/TosaPort/scripts.pory"
	lock
# 237 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 238 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq TosaPort_ShuntingSailor_2
# 240 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq TosaPort_ShuntingSailor_3
# 242 "data/maps/TosaPort/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge TosaPort_ShuntingSailor_4
# 244 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_TOSA_PORT_CHOI_CRATES, TosaPort_ShuntingSailor_7
TosaPort_ShuntingSailor_6:
# 247 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_4
TosaPort_ShuntingSailor_1:
# 250 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_ShuntingSailor_2:
# 239 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_0
	goto TosaPort_ShuntingSailor_1

TosaPort_ShuntingSailor_3:
# 241 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_1
	goto TosaPort_ShuntingSailor_1

TosaPort_ShuntingSailor_4:
# 243 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_2
	goto TosaPort_ShuntingSailor_1

TosaPort_ShuntingSailor_5:
# 245 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_3
	goto TosaPort_ShuntingSailor_1

TosaPort_ShuntingSailor_7:
# 244 "data/maps/TosaPort/scripts.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_lt TosaPort_ShuntingSailor_5
	goto TosaPort_ShuntingSailor_6


TosaPort_VigorothCry::
# 256 "data/maps/TosaPort/scripts.pory"
	lock
# 257 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_TOSA_PORT_CHOI_CRATES, TosaPort_VigorothCry_3
TosaPort_VigorothCry_1:
# 276 "data/maps/TosaPort/scripts.pory"
	playmoncry SPECIES_VIGOROTH, CRY_MODE_NORMAL
# 277 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_4
# 278 "data/maps/TosaPort/scripts.pory"
	waitmoncry
# 279 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_VigorothCry_2:
# 258 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_0
# 259 "data/maps/TosaPort/scripts.pory"
	closemessage
# 260 "data/maps/TosaPort/scripts.pory"
	playse SE_BANG
# 261 "data/maps/TosaPort/scripts.pory"
	applymovement VAR_LAST_TALKED, TosaPort_VigorothCry_Movement_0
# 262 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 263 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_1
# 264 "data/maps/TosaPort/scripts.pory"
	closemessage
# 266 "data/maps/TosaPort/scripts.pory"
	playse SE_PIN
# 267 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_2
# 268 "data/maps/TosaPort/scripts.pory"
	closemessage
# 269 "data/maps/TosaPort/scripts.pory"
	applymovement VAR_LAST_TALKED, TosaPort_VigorothCry_Movement_1
# 270 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 271 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_3
# 272 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_TOSA_PORT_CHOI_CRATES
# 273 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_VigorothCry_3:
# 257 "data/maps/TosaPort/scripts.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_lt TosaPort_VigorothCry_2
	goto TosaPort_VigorothCry_1


TosaPort_ChefStall::
# 284 "data/maps/TosaPort/scripts.pory"
	lock
# 285 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 286 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_CHEF_STALL_MET, TosaPort_ChefStall_2
# 303 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_2
# 305 "data/maps/TosaPort/scripts.pory"
	call TosaPort_ChefStall_GateauHint
# 306 "data/maps/TosaPort/scripts.pory"
	pokemart ChefStallGoods
# 307 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_3
# 308 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_ChefStall_2:
# 287 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_0
# 296 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_CHEF_STALL_MET
# 297 "data/maps/TosaPort/scripts.pory"
	call TosaPort_ChefStall_GateauHint
# 298 "data/maps/TosaPort/scripts.pory"
	pokemart ChefStallGoods
# 299 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_1
# 300 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_ChefStall_GateauHint::
# 315 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_TASTE_OF_HOME
# 316 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_ChefStall_GateauHint_3
TosaPort_ChefStall_GateauHint_1:
	return

TosaPort_ChefStall_GateauHint_2:
# 317 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_GateauHint_Text_0
# 318 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_OLD_GATEAU
# 319 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_ChefStall_GateauHint_6
	goto TosaPort_ChefStall_GateauHint_1

TosaPort_ChefStall_GateauHint_3:
# 316 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_RECEIVED_CHEF_OLD_GATEAU, TosaPort_ChefStall_GateauHint_2
	goto TosaPort_ChefStall_GateauHint_1

TosaPort_ChefStall_GateauHint_6:
# 320 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_RECEIVED_CHEF_OLD_GATEAU
	goto TosaPort_ChefStall_GateauHint_1


	.align 2
# 326 "data/maps/TosaPort/scripts.pory"
ChefStallGoods:
# 327 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_LAVA_COOKIE
# 328 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_PEWTER_CRUNCHIES
# 329 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_OLD_GATEAU
# 330 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_BIG_MALASADA
# 331 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_SHALOUR_SABLE
	.2byte ITEM_NONE

TosaPort_GBAKid::
# 337 "data/maps/TosaPort/scripts.pory"
	lock
# 338 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 339 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_SYS_PHONE_ACTIVE, TosaPort_GBAKid_2
# 345 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES
# 346 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_5
# 351 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_GBA_BATTERIES
# 352 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_8
# 380 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_0
# 382 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_9
# 383 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_10, MSGBOX_YESNO
# 384 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TosaPort_GBAKid_11
# 389 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_12
# 390 "data/maps/TosaPort/scripts.pory"
	startquest QUEST_GBA_BATTERIES
# 391 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_2:
# 340 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_0
# 342 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_5:
# 347 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_1
# 348 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_8:
# 353 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES, SUB_QUEST_1
# 354 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_14
# 376 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_8
# 377 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_11:
# 385 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_11
# 386 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_14:
# 355 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_2
# 356 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_CELL_BATTERY
# 357 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_GBAKid_17
# 362 "data/maps/TosaPort/scripts.pory"
	removeitem ITEM_CELL_BATTERY
# 363 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_4
# 364 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_5
# 365 "data/maps/TosaPort/scripts.pory"
	checkplayergender
# 366 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, MALE
	goto_if_eq TosaPort_GBAKid_20
# 369 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_7
TosaPort_GBAKid_19:
# 371 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_COMPLETE_QUEST, QUEST_GBA_BATTERIES, SUB_QUEST_2
# 372 "data/maps/TosaPort/scripts.pory"
	completequest QUEST_GBA_BATTERIES
# 373 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_17:
# 358 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_3
# 359 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_20:
# 367 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_6
	goto TosaPort_GBAKid_19


TosaPort_StallDad::
# 396 "data/maps/TosaPort/scripts.pory"
	lock
# 397 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 398 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_GBA_BATTERIES
# 399 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_2
# 418 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES
# 419 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_5
# 424 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_5
# 425 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_2:
# 400 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES, SUB_QUEST_1
# 401 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_8
# 406 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_1
# 407 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_2
# 408 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_CELL_BATTERY
# 409 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_StallDad_11
# 413 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_3
# 414 "data/maps/TosaPort/scripts.pory"
	completesubquest QUEST_GBA_BATTERIES, SUB_QUEST_1
# 415 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_5:
# 420 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_4
# 421 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_8:
# 402 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_0
# 403 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_11:
# 410 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_RepelGuy::
# 430 "data/maps/TosaPort/scripts.pory"
	lock
# 431 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 432 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_RepelGuy_Text_0
# 435 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_BreakTrucker::
# 440 "data/maps/TosaPort/scripts.pory"
	lock
# 441 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 442 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_BreakTrucker_Text_0
# 443 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_LoadingTrucker::
# 448 "data/maps/TosaPort/scripts.pory"
	lock
# 449 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 450 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_LoadingTrucker_Text_0
# 452 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_OldMan::
# 459 "data/maps/TosaPort/scripts.pory"
	lock
# 460 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_SYS_PHONE_ACTIVE, TosaPort_OldMan_2
# 466 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_HEART_SCALE
# 467 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_5
# 472 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_HEART_SCALE
# 473 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_8
# 483 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_0
# 485 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 486 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_3
# 487 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_4
# 488 "data/maps/TosaPort/scripts.pory"
	startquest QUEST_HEART_SCALE
# 489 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_HEART_SCALE
# 490 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_11
TosaPort_OldMan_10:
# 493 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_2:
# 461 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_0
# 463 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_5:
# 468 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_1
# 469 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_8:
# 474 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_HEART_SCALE
# 475 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_14
TosaPort_OldMan_13:
# 478 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 479 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_2
# 480 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_11:
# 491 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_OldMan_ShowHeartScale
	goto TosaPort_OldMan_10

TosaPort_OldMan_14:
# 476 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_OldMan_ShowHeartScale
	goto TosaPort_OldMan_13


TosaPort_OldMan_ShowHeartScale::
# 498 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 499 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_0, MSGBOX_YESNO
# 500 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TosaPort_OldMan_ShowHeartScale_2
# 505 "data/maps/TosaPort/scripts.pory"
	checkitemspace ITEM_SOOTHE_BELL
# 506 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_OldMan_ShowHeartScale_5
# 511 "data/maps/TosaPort/scripts.pory"
	removeitem ITEM_HEART_SCALE
# 512 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_3
# 513 "data/maps/TosaPort/scripts.pory"
	closemessage
# 514 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_MAN, TosaPort_PassAide_Movement_2
# 515 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_VigorothCry_Movement_1
# 516 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 517 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_4
# 518 "data/maps/TosaPort/scripts.pory"
	closemessage
# 519 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_OldMan_ShowHeartScale_Movement_0
# 520 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 521 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_5
# 522 "data/maps/TosaPort/scripts.pory"
	closemessage
# 523 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_PassAide_Movement_3
# 524 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 525 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_6
# 526 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_SOOTHE_BELL
# 527 "data/maps/TosaPort/scripts.pory"
	completequest QUEST_HEART_SCALE
# 528 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_MAN, TosaPort_OldMan_ShowHeartScale_Movement_1
# 529 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_OldMan_ShowHeartScale_Movement_1
# 530 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 531 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_ShowHeartScale_2:
# 501 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_1
# 502 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_ShowHeartScale_5:
# 507 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_2
# 508 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_OldWoman::
# 536 "data/maps/TosaPort/scripts.pory"
	lock
# 537 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_HEART_SCALE
# 538 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldWoman_2
# 543 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldWoman_Text_1
# 545 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldWoman_2:
# 539 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldWoman_Text_0
# 540 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Skitty::
# 550 "data/maps/TosaPort/scripts.pory"
	lock
# 551 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 552 "data/maps/TosaPort/scripts.pory"
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
# 553 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Skitty_Text_0
# 554 "data/maps/TosaPort/scripts.pory"
	waitmoncry
# 555 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Fisherman::
# 560 "data/maps/TosaPort/scripts.pory"
	lock
# 561 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 562 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Fisherman_Text_0
# 564 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Tuber::
# 569 "data/maps/TosaPort/scripts.pory"
	lock
# 570 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 571 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Tuber_Text_0
# 575 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_ColdStorageGuard::
# 580 "data/maps/TosaPort/scripts.pory"
	lock
# 581 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 582 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ColdStorageGuard_Text_0
# 584 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Martin::
# 589 "data/maps/TosaPort/scripts.pory"
	lock
# 590 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 591 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Martin_Text_0
# 593 "data/maps/TosaPort/scripts.pory"
	pokemart MartinsMartGoods
# 594 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Martin_Text_1
# 595 "data/maps/TosaPort/scripts.pory"
	release
	end


	.align 2
# 599 "data/maps/TosaPort/scripts.pory"
MartinsMartGoods:
# 600 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_POTION
# 601 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_POKE_BALL
# 602 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 603 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 604 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_REPEL
	.2byte ITEM_NONE

# 193 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_0:
# 193 "data/maps/TosaPort/scripts.pory"
	emote_question_mark
# 193 "data/maps/TosaPort/scripts.pory"
	face_down
	step_end

# 195 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_1:
# 196 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 196 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 196 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 196 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 196 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
	step_end

# 202 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_2:
# 202 "data/maps/TosaPort/scripts.pory"
	face_right
	step_end

# 205 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_3:
# 205 "data/maps/TosaPort/scripts.pory"
	face_player
	step_end

# 210 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_4:
# 210 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 210 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 210 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 210 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 210 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
	step_end

# 261 "data/maps/TosaPort/scripts.pory"
TosaPort_VigorothCry_Movement_0:
# 261 "data/maps/TosaPort/scripts.pory"
	emote_exclamation_mark
# 261 "data/maps/TosaPort/scripts.pory"
	delay_16
# 261 "data/maps/TosaPort/scripts.pory"
	delay_16
	step_end

# 269 "data/maps/TosaPort/scripts.pory"
TosaPort_VigorothCry_Movement_1:
# 269 "data/maps/TosaPort/scripts.pory"
	face_left
	step_end

# 519 "data/maps/TosaPort/scripts.pory"
TosaPort_OldMan_ShowHeartScale_Movement_0:
# 519 "data/maps/TosaPort/scripts.pory"
	emote_heart
	step_end

# 528 "data/maps/TosaPort/scripts.pory"
TosaPort_OldMan_ShowHeartScale_Movement_1:
# 528 "data/maps/TosaPort/scripts.pory"
	face_down
	step_end

TosaPort_PassAide_Text_0:
# 189 "data/maps/TosaPort/scripts.pory"
	.string "WAIT! {PLAYER}!$"

TosaPort_PassAide_Text_1:
# 199 "data/maps/TosaPort/scripts.pory"
	.string "I...I need to give you this as well.$"

TosaPort_PassAide_Text_2:
# 201 "data/maps/TosaPort/scripts.pory"
	.string "Without a Tosa Pass, you won't be\n"
	.string "allowed onto the reserve. Normally you\l"
	.string "could take the underground...$"

TosaPort_PassAide_Text_3:
# 207 "data/maps/TosaPort/scripts.pory"
	.string "One more thing, if you haven't already I\n"
	.string "recommend you check out the markets\l"
	.string "here in the port. There's all sorts of\l"
	.string "supplies a trainer might need.$"

TosaPort_PassAide_Text_4:
# 208 "data/maps/TosaPort/scripts.pory"
	.string "Anyway, that's all from me. You better\n"
	.string "get going, I wouldn't want to keep the\l"
	.string "Professor waiting!$"

TosaPort_ScrubbingSailor_Text_0:
# 224 "data/maps/TosaPort/scripts.pory"
	.string "Gotta keep this jetty looking ship-\n"
	.string "shape!$"

TosaPort_ScrubbingSailor_Text_1:
# 227 "data/maps/TosaPort/scripts.pory"
	.string "I scrub with sea water, and it dries\n"
	.string "white. Then I scrub off the salt.$"

TosaPort_ScrubbingSailor_Text_2:
# 229 "data/maps/TosaPort/scripts.pory"
	.string "I'm not allowed tap water for the jetty.\n"
	.string "Luckily, I've got the sea.$"

TosaPort_ShuntingSailor_Text_0:
# 239 "data/maps/TosaPort/scripts.pory"
	.string "There are no water ships today. It's\n"
	.string "just the fruit from Hoenn.$"

TosaPort_ShuntingSailor_Text_1:
# 241 "data/maps/TosaPort/scripts.pory"
	.string "They're rebuilding at Inka City! My\n"
	.string "Vigoroth gave them its lunch money.$"

TosaPort_ShuntingSailor_Text_2:
# 243 "data/maps/TosaPort/scripts.pory"
	.string "Two water ships came in this morning.\n"
	.string "They're charging by the bucket.$"

TosaPort_ShuntingSailor_Text_3:
# 245 "data/maps/TosaPort/scripts.pory"
	.string "Meridian Lines pays double, and all they\n"
	.string "ask is that nobody looks. So I don't.$"

TosaPort_ShuntingSailor_Text_4:
# 247 "data/maps/TosaPort/scripts.pory"
	.string "It's a good thing I have my Vigoroth\n"
	.string "with me!$"

TosaPort_VigorothCry_Text_0:
# 258 "data/maps/TosaPort/scripts.pory"
	.string "Vigoroth's carrying a crate with a gold\n"
	.string "star stamped on the side. It has four\l"
	.string "points, like a compass.$"

TosaPort_VigorothCry_Text_1:
# 263 "data/maps/TosaPort/scripts.pory"
	.string "The crate jumped. Something inside it\n"
	.string "moved!$"

TosaPort_VigorothCry_Text_2:
# 267 "data/maps/TosaPort/scripts.pory"
	.string "FOREMAN: Oi! That's Meridian Lines\n"
	.string "cargo. Fragile. Round the back of the\l"
	.string "truck with it, Vigoroth, now.$"

TosaPort_VigorothCry_Text_3:
# 271 "data/maps/TosaPort/scripts.pory"
	.string "FOREMAN: You didn't see that. Crates\n"
	.string "don't move. Mr. Choi's crates especially.$"

TosaPort_VigorothCry_Text_4:
# 277 "data/maps/TosaPort/scripts.pory"
	.string "Vigoroth: Urraw!$"

TosaPort_ChefStall_Text_0:
# 287 "data/maps/TosaPort/scripts.pory"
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
# 299 "data/maps/TosaPort/scripts.pory"
	.string "See you again, mon ami!$"

TosaPort_ChefStall_Text_2:
# 303 "data/maps/TosaPort/scripts.pory"
	.string "Good to see you mon ami!\n"
	.string "What can I get for you?$"

TosaPort_ChefStall_Text_3:
# 307 "data/maps/TosaPort/scripts.pory"
	.string "Always a pleasure, mon ami!$"

TosaPort_ChefStall_GateauHint_Text_0:
# 317 "data/maps/TosaPort/scripts.pory"
	.string "Quoi? Someone from Kalos is missing\n"
	.string "home? Bien sûr, they only need a taste\l"
	.string "of my delicious gateau! Bring this to\l"
	.string "ton ami, mon ami.$"

TosaPort_GBAKid_Text_0:
# 340 "data/maps/TosaPort/scripts.pory"
	.string "Ugh, Dad's making me watch his stall.\n"
	.string "At least he let me bring my GBA.$"

TosaPort_GBAKid_Text_1:
# 347 "data/maps/TosaPort/scripts.pory"
	.string "I've been helping my Dad sell fruit we\n"
	.string "import from Hoenn.$"

TosaPort_GBAKid_Text_2:
# 355 "data/maps/TosaPort/scripts.pory"
	.string "You found Dad? Did he give you some\n"
	.string "batteries?$"

TosaPort_GBAKid_Text_3:
# 358 "data/maps/TosaPort/scripts.pory"
	.string "Huh? Dad said he gave you one. Did you\n"
	.string "lose it?$"

TosaPort_GBAKid_Text_4:
# 363 "data/maps/TosaPort/scripts.pory"
	.string "{PLAYER} handed over the Cell\n"
	.string "Battery.$"

TosaPort_GBAKid_Text_5:
# 364 "data/maps/TosaPort/scripts.pory"
	.string "A Cell Battery? I guess that'd work!$"

TosaPort_GBAKid_Text_6:
# 367 "data/maps/TosaPort/scripts.pory"
	.string "Thanks mister. Now that I've got some\n"
	.string "power again, do you fancy trading\l"
	.string "Pokémon with me? If you have a\l"
	.string "Magnemite I can trade you my Corsola.$"

TosaPort_GBAKid_Text_7:
# 369 "data/maps/TosaPort/scripts.pory"
	.string "Thanks miss. Now that I've got some\n"
	.string "power again, do you fancy trading\l"
	.string "Pokémon with me? If you have a\l"
	.string "Magnemite I can trade you my Corsola.$"

TosaPort_GBAKid_Text_8:
# 376 "data/maps/TosaPort/scripts.pory"
	.string "Did you find Dad yet? He said he was\n"
	.string "only getting a snack. That was ages\l"
	.string "ago…$"

TosaPort_GBAKid_Text_9:
# 382 "data/maps/TosaPort/scripts.pory"
	.string "…And now the batteries are flat! Dad\n"
	.string "wandered off for a snack ages ago.$"

TosaPort_GBAKid_Text_10:
# 383 "data/maps/TosaPort/scripts.pory"
	.string "Could you find him and ask him for some\n"
	.string "batteries?$"

TosaPort_GBAKid_Text_11:
# 385 "data/maps/TosaPort/scripts.pory"
	.string "Ugh, adults are so lame!$"

TosaPort_GBAKid_Text_12:
# 389 "data/maps/TosaPort/scripts.pory"
	.string "Thanks! Dad said he was in the mood for\n"
	.string "something sweet.$"

TosaPort_StallDad_Text_0:
# 402 "data/maps/TosaPort/scripts.pory"
	.string "Go on, take that battery to my boy. I'll\n"
	.string "be back… after one more gateau.$"

TosaPort_StallDad_Text_1:
# 406 "data/maps/TosaPort/scripts.pory"
	.string "Huh? My boy sent you? He wants\n"
	.string "batteries for that game of his?$"

TosaPort_StallDad_Text_2:
# 407 "data/maps/TosaPort/scripts.pory"
	.string "Hmm… All I've got is this. I picked it up\n"
	.string "at the market this morning. A battery's\l"
	.string "a battery, right?$"

TosaPort_StallDad_Text_3:
# 413 "data/maps/TosaPort/scripts.pory"
	.string "Tell him I'll be back once I've finished\n"
	.string "my Old Gateau. Or two.$"

TosaPort_StallDad_Text_4:
# 420 "data/maps/TosaPort/scripts.pory"
	.string "My boy runs that fruit stall better\n"
	.string "than I do! Shh… don't tell him I said\l"
	.string "that.$"

TosaPort_StallDad_Text_5:
# 424 "data/maps/TosaPort/scripts.pory"
	.string "Mmm! The Old Gateau at this stall is\n"
	.string "magnifique. Don't tell anyone you saw me\l"
	.string "here. I'm meant to be minding our fruit\l"
	.string "stall.$"

TosaPort_RepelGuy_Text_0:
# 432 "data/maps/TosaPort/scripts.pory"
	.string "I read in “Pokémon Garden” that\n"
	.string "spraying repel on your flowers can keep\l"
	.string "bug Pokémon at bay.$"

TosaPort_BreakTrucker_Text_0:
# 442 "data/maps/TosaPort/scripts.pory"
	.string "Buzz off, I'm on my break!$"

TosaPort_LoadingTrucker_Text_0:
# 450 "data/maps/TosaPort/scripts.pory"
	.string "I wish my Pokémon was strong enough to\n"
	.string "load this truck...$"

TosaPort_OldMan_Text_0:
# 461 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu-fu...I met my wife at this very\n"
	.string "spot 10 years ago.$"

TosaPort_OldMan_Text_1:
# 468 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu-fu… I asked her again, and she\n"
	.string "said yes again. Some things never\l"
	.string "change.$"

TosaPort_OldMan_Text_2:
# 479 "data/maps/TosaPort/scripts.pory"
	.string "(Psst… When I was young, Heart Scales\n"
	.string "used to wash up on the riverbanks of\l"
	.string "the reserve, just north of here.)$"

TosaPort_OldMan_Text_3:
# 486 "data/maps/TosaPort/scripts.pory"
	.string "(Psst… I proposed to her right here,\n"
	.string "with a Heart Scale. I lost it years ago.)$"

TosaPort_OldMan_Text_4:
# 487 "data/maps/TosaPort/scripts.pory"
	.string "(I'd love to see one again… Fu-fu…)$"

TosaPort_OldMan_ShowHeartScale_Text_0:
# 499 "data/maps/TosaPort/scripts.pory"
	.string "Wh-what's that? A Heart Scale?! Could\n"
	.string "I… borrow it? There's something I'd like\l"
	.string "to do.$"

TosaPort_OldMan_ShowHeartScale_Text_1:
# 501 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu… I understand. It's a precious\n"
	.string "thing.$"

TosaPort_OldMan_ShowHeartScale_Text_2:
# 507 "data/maps/TosaPort/scripts.pory"
	.string "Hm? Your Bag looks awfully full, young\n"
	.string "one. Come back once you've made a little\l"
	.string "room.$"

TosaPort_OldMan_ShowHeartScale_Text_3:
# 512 "data/maps/TosaPort/scripts.pory"
	.string "{PLAYER} handed over the Heart Scale.$"

TosaPort_OldMan_ShowHeartScale_Text_4:
# 517 "data/maps/TosaPort/scripts.pory"
	.string "Dear… do you remember this? Will you\n"
	.string "marry me… again?$"

TosaPort_OldMan_ShowHeartScale_Text_5:
# 521 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha! You old romantic… Of course I\n"
	.string "will!$"

TosaPort_OldMan_ShowHeartScale_Text_6:
# 525 "data/maps/TosaPort/scripts.pory"
	.string "Thank you, dearie. Please, take this. It\n"
	.string "was a gift for our Pokémon we received\l"
	.string "on our wedding day. I hope it brings you\l"
	.string "and your Pokémon as much joy as it did\l"
	.string "for us.$"

TosaPort_OldWoman_Text_0:
# 539 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha… he proposed again! At our\n"
	.string "age! Life is too short, dearie.$"

TosaPort_OldWoman_Text_1:
# 543 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha...we were so reckless back\n"
	.string "then...life is too short...$"

TosaPort_Skitty_Text_0:
# 553 "data/maps/TosaPort/scripts.pory"
	.string "Skitty: Meooow!$"

TosaPort_Fisherman_Text_0:
# 562 "data/maps/TosaPort/scripts.pory"
	.string "I came all this way from Pasira City to\n"
	.string "fish in the reserve.$"

TosaPort_Tuber_Text_0:
# 571 "data/maps/TosaPort/scripts.pory"
	.string "Awww...\n"
	.string "I was hoping to swim while visiting\l"
	.string "Daddy, but the current here is too\l"
	.string "strong!$"

TosaPort_ColdStorageGuard_Text_0:
# 582 "data/maps/TosaPort/scripts.pory"
	.string "The site's open, pal, but mind your\n"
	.string "step. The floor in there is solid ice.$"

TosaPort_Martin_Text_0:
# 591 "data/maps/TosaPort/scripts.pory"
	.string "Welcome to Martin's Mart!\n"
	.string "Trainer Supplies and Sundries.$"

TosaPort_Martin_Text_1:
# 594 "data/maps/TosaPort/scripts.pory"
	.string "Come back soon!$"
