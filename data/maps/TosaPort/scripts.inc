# 1 "data/maps/TosaPort/scripts.pory"

# 2 "data/maps/TosaPort/scripts.pory"
TosaPort_MapScripts::
# 3 "data/maps/TosaPort/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TosaPort_OnTransition
# 4 "data/maps/TosaPort/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, TosaPort_OnWarp
# 5 "data/maps/TosaPort/scripts.pory"
	.byte 0
# 6 "data/maps/TosaPort/scripts.pory"

# 7 "data/maps/TosaPort/scripts.pory"
@ The player arrives with their Rotom Phone (PHONE on the start menu). It stays offline until
# 8 "data/maps/TosaPort/scripts.pory"
@ Prof. Palm connects it in Palm Labs (FLAG_SYS_PHONE_ACTIVE); quest givers wait for that.
# 9 "data/maps/TosaPort/scripts.pory"
TosaPort_OnTransition:
# 10 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_VISITED_TOSA_PORT
# 11 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_SYS_ROTOM_PHONE_GET
# 12 "data/maps/TosaPort/scripts.pory"
	call PakStory_EventScript_PlaceOwner
# 13 "data/maps/TosaPort/scripts.pory"
	end
# 14 "data/maps/TosaPort/scripts.pory"

# 15 "data/maps/TosaPort/scripts.pory"
@ After object events exist; RunScriptImmediately — use only instant cmds (turnobject is OK).
# 16 "data/maps/TosaPort/scripts.pory"
TosaPort_OnWarp:
# 17 "data/maps/TosaPort/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, TosaPort_EventScript_WarpFaceNorthIfNoMon
# 18 "data/maps/TosaPort/scripts.pory"
	.2byte 0
# 19 "data/maps/TosaPort/scripts.pory"

# 20 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_WarpFaceNorthIfNoMon::
# 21 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_SYS_POKEMON_GET, TosaPort_EventScript_WarpFaceNorthIfNoMon_End
# 22 "data/maps/TosaPort/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 23 "data/maps/TosaPort/scripts.pory"

# 24 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_WarpFaceNorthIfNoMon_End::
# 25 "data/maps/TosaPort/scripts.pory"
	end
# 26 "data/maps/TosaPort/scripts.pory"

# 27 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_TownSign::
# 28 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_TownSign, MSGBOX_SIGN
# 29 "data/maps/TosaPort/scripts.pory"
	end
# 30 "data/maps/TosaPort/scripts.pory"

# 31 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_TruckSign::
# 32 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_TruckSign, MSGBOX_SIGN
# 33 "data/maps/TosaPort/scripts.pory"
	end
# 34 "data/maps/TosaPort/scripts.pory"

# 35 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_ColdStorageSign::
# 36 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_ColdStorageSign, MSGBOX_SIGN
# 37 "data/maps/TosaPort/scripts.pory"
	end
# 38 "data/maps/TosaPort/scripts.pory"

# 39 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_GatewaySign::
# 40 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_GatewaySign, MSGBOX_SIGN
# 41 "data/maps/TosaPort/scripts.pory"
	end
# 42 "data/maps/TosaPort/scripts.pory"

# 43 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideTop::
# 44 "data/maps/TosaPort/scripts.pory"
	lockall
# 45 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG, TosaPort_EventScript_StarterGuide_AfterStarter
# 46 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideNoticePlayer
# 47 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_WalkLeft
# 48 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 49 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideGiveStarter
# 50 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_WalkRight
# 51 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 52 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_EventScript_StarterGuideFinish
# 53 "data/maps/TosaPort/scripts.pory"

# 54 "data/maps/TosaPort/scripts.pory"
@ The tile below the aide (24,36) is off the jetty, so come round via (23,35).
# 55 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideBottom::
# 56 "data/maps/TosaPort/scripts.pory"
	lockall
# 57 "data/maps/TosaPort/scripts.pory"
	goto_if_set FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG, TosaPort_EventScript_StarterGuide_AfterStarter
# 58 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideNoticePlayer
# 59 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, TosaPort_Movement_AideToBottomRow
# 60 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 61 "data/maps/TosaPort/scripts.pory"
	call TosaPort_EventScript_StarterGuideGiveStarter
# 62 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, TosaPort_Movement_AideFromBottomRow
# 63 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 64 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_EventScript_StarterGuideFinish
# 65 "data/maps/TosaPort/scripts.pory"

# 66 "data/maps/TosaPort/scripts.pory"
@ Coord-triggered cutscene: use MSGBOX_DEFAULT + closemessage, never MSGBOX_NPC
# 67 "data/maps/TosaPort/scripts.pory"
@ (its faceplayer/release would turn a stale object and unfreeze every NPC mid-scene).
# 68 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideNoticePlayer::
# 69 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_FacePlayer
# 70 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 71 "data/maps/TosaPort/scripts.pory"
	playse SE_M_METRONOME
# 72 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_QuestionMark
# 73 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 74 "data/maps/TosaPort/scripts.pory"
	delay 16
# 75 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_YouMustBePlayer, MSGBOX_DEFAULT
# 76 "data/maps/TosaPort/scripts.pory"
	closemessage
# 77 "data/maps/TosaPort/scripts.pory"
	return
# 78 "data/maps/TosaPort/scripts.pory"

# 79 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideGiveStarter::
# 80 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
# 81 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 82 "data/maps/TosaPort/scripts.pory"
	playse SE_PIN
# 83 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_STARTER_AIDE, Common_Movement_ExclamationMark
# 84 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 85 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_GivePokemon, MSGBOX_DEFAULT
# 86 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_PeerInsideBag, MSGBOX_DEFAULT
# 87 "data/maps/TosaPort/scripts.pory"
	closemessage
# 88 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_SYS_POKEMON_GET
# 89 "data/maps/TosaPort/scripts.pory"
	fadescreen FADE_TO_BLACK
# 90 "data/maps/TosaPort/scripts.pory"
	special ChooseStarterOverworld
# 91 "data/maps/TosaPort/scripts.pory"
	waitstate
# 92 "data/maps/TosaPort/scripts.pory"
	lockall
# 93 "data/maps/TosaPort/scripts.pory"
	bufferleadmonspeciesname STR_VAR_2
# 94 "data/maps/TosaPort/scripts.pory"
	playfanfare MUS_OBTAIN_TMHM
# 95 "data/maps/TosaPort/scripts.pory"
	message TosaPort_Text_ReceivedPokemon
# 96 "data/maps/TosaPort/scripts.pory"
	waitmessage
# 97 "data/maps/TosaPort/scripts.pory"
	waitfanfare
# 98 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_Nickname, MSGBOX_YESNO
# 99 "data/maps/TosaPort/scripts.pory"
	call_if_eq VAR_RESULT, 1, TosaPort_EventScript_GiveNickname
# 100 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_SOUTH_TOSA_RESERVE_BIRCH_STARTERS_BAG
# 101 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_StarterGuideTelokHint, MSGBOX_DEFAULT
# 102 "data/maps/TosaPort/scripts.pory"
	closemessage
# 103 "data/maps/TosaPort/scripts.pory"
	return
# 104 "data/maps/TosaPort/scripts.pory"

# 105 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuideFinish::
# 106 "data/maps/TosaPort/scripts.pory"
	setvar VAR_TOSA_PORT_STATE, 1
# 107 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_PASS_AIDE
# 108 "data/maps/TosaPort/scripts.pory"
	releaseall
# 109 "data/maps/TosaPort/scripts.pory"
	end
# 110 "data/maps/TosaPort/scripts.pory"

# 111 "data/maps/TosaPort/scripts.pory"
@ ChangePokemonNickname reads the party slot from VAR_0x8004. The naming screen
# 112 "data/maps/TosaPort/scripts.pory"
@ pauses the script itself, so no waitstate (one here would hang forever).
# 113 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_GiveNickname::
# 114 "data/maps/TosaPort/scripts.pory"
	call Common_EventScript_GetGiftMonPartySlot
# 115 "data/maps/TosaPort/scripts.pory"
	call Common_EventScript_NameReceivedPartyMon
# 116 "data/maps/TosaPort/scripts.pory"
	lockall
# 117 "data/maps/TosaPort/scripts.pory"
	return
# 118 "data/maps/TosaPort/scripts.pory"

# 119 "data/maps/TosaPort/scripts.pory"
TosaPort_EventScript_StarterGuide_AfterStarter::
# 120 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 121 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Text_StarterGuideTelokHint, MSGBOX_DEFAULT
# 122 "data/maps/TosaPort/scripts.pory"
	releaseall
# 123 "data/maps/TosaPort/scripts.pory"
	end
# 124 "data/maps/TosaPort/scripts.pory"

# 125 "data/maps/TosaPort/scripts.pory"
TosaPort_Movement_AideToBottomRow:
# 126 "data/maps/TosaPort/scripts.pory"
	walk_left
# 127 "data/maps/TosaPort/scripts.pory"
	walk_down
# 128 "data/maps/TosaPort/scripts.pory"
	face_left
# 129 "data/maps/TosaPort/scripts.pory"
	step_end
# 130 "data/maps/TosaPort/scripts.pory"

# 131 "data/maps/TosaPort/scripts.pory"
TosaPort_Movement_AideFromBottomRow:
# 132 "data/maps/TosaPort/scripts.pory"
	walk_up
# 133 "data/maps/TosaPort/scripts.pory"
	walk_right
# 134 "data/maps/TosaPort/scripts.pory"
	step_end
# 135 "data/maps/TosaPort/scripts.pory"

# 136 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_YouMustBePlayer:
# 137 "data/maps/TosaPort/scripts.pory"
	.string "Ah! You must be {PLAYER}.\p"
# 138 "data/maps/TosaPort/scripts.pory"
	.string "Professor Palm sent me to meet you\n"
# 139 "data/maps/TosaPort/scripts.pory"
	.string "once the Seagallop-20 made port.$"
# 140 "data/maps/TosaPort/scripts.pory"

# 141 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_GivePokemon:
# 142 "data/maps/TosaPort/scripts.pory"
	.string "I've brought you a little welcome\n"
# 143 "data/maps/TosaPort/scripts.pory"
	.string "present on behalf of the University.\p"
# 144 "data/maps/TosaPort/scripts.pory"
	.string "With the journey being so long from\n"
# 145 "data/maps/TosaPort/scripts.pory"
	.string "Galar, we figured you wouldn't bring\l"
# 146 "data/maps/TosaPort/scripts.pory"
	.string "your partners along.$"
# 147 "data/maps/TosaPort/scripts.pory"

# 148 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_PeerInsideBag:
# 149 "data/maps/TosaPort/scripts.pory"
	.string "You peer inside the bag.$"
# 150 "data/maps/TosaPort/scripts.pory"

# 151 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_ReceivedPokemon:
# 152 "data/maps/TosaPort/scripts.pory"
	.string "You received a {STR_VAR_2}!$"
# 153 "data/maps/TosaPort/scripts.pory"

# 154 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_Nickname:
# 155 "data/maps/TosaPort/scripts.pory"
	.string "Would you like to give {STR_VAR_2} a\n"
# 156 "data/maps/TosaPort/scripts.pory"
	.string "nickname?$"
# 157 "data/maps/TosaPort/scripts.pory"

# 158 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_StarterGuideTelokHint:
# 159 "data/maps/TosaPort/scripts.pory"
	.string "The road to TELOK TOWN runs through\n"
# 160 "data/maps/TosaPort/scripts.pory"
	.string "the Tosa nature reserve to the north.\p"
# 161 "data/maps/TosaPort/scripts.pory"
	.string "You'll find Palm Labs there.$"
# 162 "data/maps/TosaPort/scripts.pory"

# 163 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_TownSign:
# 164 "data/maps/TosaPort/scripts.pory"
	.string "Welcome to Tosa!\n"
# 165 "data/maps/TosaPort/scripts.pory"
	.string "- The Tosa Tourism Board$"
# 166 "data/maps/TosaPort/scripts.pory"

# 167 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_GatewaySign:
# 168 "data/maps/TosaPort/scripts.pory"
	.string "Tosa Reserve Gateway\n"
# 169 "data/maps/TosaPort/scripts.pory"
	.string "Trainer passes strictly required$"
# 170 "data/maps/TosaPort/scripts.pory"

# 171 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_TruckSign:
# 172 "data/maps/TosaPort/scripts.pory"
	.string "Machamp Moving Co.\n"
# 173 "data/maps/TosaPort/scripts.pory"
	.string "No Load too Lumbersome!$"
# 174 "data/maps/TosaPort/scripts.pory"

# 175 "data/maps/TosaPort/scripts.pory"
TosaPort_Text_ColdStorageSign:
# 176 "data/maps/TosaPort/scripts.pory"
	.string "Tosa Port Cold Storage$"

TosaPort_PassAide::
# 181 "data/maps/TosaPort/scripts.pory"
	lockall
# 182 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_0, MSGBOX_AUTOCLOSE
# 183 "data/maps/TosaPort/scripts.pory"
	clearflag FLAG_HIDE_PASS_AIDE
# 184 "data/maps/TosaPort/scripts.pory"
	addobject LOCALID_PASS_AIDE
# 185 "data/maps/TosaPort/scripts.pory"
	showobjectat LOCALID_PASS_AIDE, MAP_TOSA_PORT
# 186 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PLAYER, TosaPort_PassAide_Movement_0
# 187 "data/maps/TosaPort/scripts.pory"
	playSE SE_M_METRONOME
# 188 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_1
# 191 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 192 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_1
# 193 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_TOSA_PASS
# 194 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_2
# 195 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_2
# 196 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 197 "data/maps/TosaPort/scripts.pory"
	delay 48
# 198 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_3
# 199 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 200 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_3
# 201 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_PassAide_Text_4
# 202 "data/maps/TosaPort/scripts.pory"
	closemessage
# 203 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_PASS_AIDE, TosaPort_PassAide_Movement_4
# 204 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 205 "data/maps/TosaPort/scripts.pory"
	hideobjectat LOCALID_PASS_AIDE, MAP_TOSA_PORT
# 206 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_RECEIVED_TOSA_PASS
# 207 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_HIDE_PASS_AIDE
# 208 "data/maps/TosaPort/scripts.pory"
	setvar VAR_TOSA_PORT_STATE, 2
# 209 "data/maps/TosaPort/scripts.pory"
	releaseall
	end


TosaPort_ScrubbingSailor::
# 214 "data/maps/TosaPort/scripts.pory"
	lock
# 215 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 216 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ScrubbingSailor_Text_0
# 218 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_ShuntingSailor::
# 223 "data/maps/TosaPort/scripts.pory"
	lock
# 224 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 225 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ShuntingSailor_Text_0
# 227 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_VigorothCry::
# 232 "data/maps/TosaPort/scripts.pory"
	lock
# 233 "data/maps/TosaPort/scripts.pory"
	playmoncry SPECIES_VIGOROTH, CRY_MODE_NORMAL
# 234 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_VigorothCry_Text_0
# 235 "data/maps/TosaPort/scripts.pory"
	waitmoncry
# 236 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_ChefStall::
# 241 "data/maps/TosaPort/scripts.pory"
	lock
# 242 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 243 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_CHEF_STALL_MET, TosaPort_ChefStall_2
# 260 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_2
# 262 "data/maps/TosaPort/scripts.pory"
	call TosaPort_ChefStall_GateauHint
# 263 "data/maps/TosaPort/scripts.pory"
	pokemart ChefStallGoods
# 264 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_3
# 265 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_ChefStall_2:
# 244 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_0
# 253 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_CHEF_STALL_MET
# 254 "data/maps/TosaPort/scripts.pory"
	call TosaPort_ChefStall_GateauHint
# 255 "data/maps/TosaPort/scripts.pory"
	pokemart ChefStallGoods
# 256 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_Text_1
# 257 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_ChefStall_GateauHint::
# 272 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_TASTE_OF_HOME
# 273 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_ChefStall_GateauHint_3
TosaPort_ChefStall_GateauHint_1:
	return

TosaPort_ChefStall_GateauHint_2:
# 274 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ChefStall_GateauHint_Text_0
# 275 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_OLD_GATEAU
# 276 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_ChefStall_GateauHint_6
	goto TosaPort_ChefStall_GateauHint_1

TosaPort_ChefStall_GateauHint_3:
# 273 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_RECEIVED_CHEF_OLD_GATEAU, TosaPort_ChefStall_GateauHint_2
	goto TosaPort_ChefStall_GateauHint_1

TosaPort_ChefStall_GateauHint_6:
# 277 "data/maps/TosaPort/scripts.pory"
	setflag FLAG_RECEIVED_CHEF_OLD_GATEAU
	goto TosaPort_ChefStall_GateauHint_1


	.align 2
# 283 "data/maps/TosaPort/scripts.pory"
ChefStallGoods:
# 284 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_LAVA_COOKIE
# 285 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_PEWTER_CRUNCHIES
# 286 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_OLD_GATEAU
# 287 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_BIG_MALASADA
# 288 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_SHALOUR_SABLE
	.2byte ITEM_NONE

TosaPort_GBAKid::
# 294 "data/maps/TosaPort/scripts.pory"
	lock
# 295 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 296 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_SYS_PHONE_ACTIVE, TosaPort_GBAKid_2
# 302 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES
# 303 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_5
# 308 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_GBA_BATTERIES
# 309 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_8
# 337 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_0
# 339 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_9
# 340 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_10, MSGBOX_YESNO
# 341 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TosaPort_GBAKid_11
# 346 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_12
# 347 "data/maps/TosaPort/scripts.pory"
	startquest QUEST_GBA_BATTERIES
# 348 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_2:
# 297 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_0
# 299 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_5:
# 304 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_1
# 305 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_8:
# 310 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES, SUB_QUEST_1
# 311 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_GBAKid_14
# 333 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_8
# 334 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_11:
# 342 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_11
# 343 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_14:
# 312 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_2
# 313 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_CELL_BATTERY
# 314 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_GBAKid_17
# 319 "data/maps/TosaPort/scripts.pory"
	removeitem ITEM_CELL_BATTERY
# 320 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_4
# 321 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_5
# 322 "data/maps/TosaPort/scripts.pory"
	checkplayergender
# 323 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, MALE
	goto_if_eq TosaPort_GBAKid_20
# 326 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_7
TosaPort_GBAKid_19:
# 328 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_COMPLETE_QUEST, QUEST_GBA_BATTERIES, SUB_QUEST_2
# 329 "data/maps/TosaPort/scripts.pory"
	completequest QUEST_GBA_BATTERIES
# 330 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_17:
# 315 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_3
# 316 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_GBAKid_20:
# 324 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_GBAKid_Text_6
	goto TosaPort_GBAKid_19


TosaPort_StallDad::
# 353 "data/maps/TosaPort/scripts.pory"
	lock
# 354 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 355 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_GBA_BATTERIES
# 356 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_2
# 375 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES
# 376 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_5
# 381 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_5
# 382 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_2:
# 357 "data/maps/TosaPort/scripts.pory"
	subquestmenu QUEST_MENU_CHECK_COMPLETE, QUEST_GBA_BATTERIES, SUB_QUEST_1
# 358 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_StallDad_8
# 363 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_1
# 364 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_2
# 365 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_CELL_BATTERY
# 366 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_StallDad_11
# 370 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_3
# 371 "data/maps/TosaPort/scripts.pory"
	completesubquest QUEST_GBA_BATTERIES, SUB_QUEST_1
# 372 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_5:
# 377 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_4
# 378 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_8:
# 359 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_StallDad_Text_0
# 360 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_StallDad_11:
# 367 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_RepelGuy::
# 387 "data/maps/TosaPort/scripts.pory"
	lock
# 388 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 389 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_RepelGuy_Text_0
# 392 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_BreakTrucker::
# 397 "data/maps/TosaPort/scripts.pory"
	lock
# 398 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 399 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_BreakTrucker_Text_0
# 400 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_LoadingTrucker::
# 405 "data/maps/TosaPort/scripts.pory"
	lock
# 406 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 407 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_LoadingTrucker_Text_0
# 409 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_OldMan::
# 416 "data/maps/TosaPort/scripts.pory"
	lock
# 417 "data/maps/TosaPort/scripts.pory"
	goto_if_unset FLAG_SYS_PHONE_ACTIVE, TosaPort_OldMan_2
# 423 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_HEART_SCALE
# 424 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_5
# 429 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_ACTIVE, QUEST_HEART_SCALE
# 430 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_8
# 440 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_0
# 442 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 443 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_3
# 444 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_4
# 445 "data/maps/TosaPort/scripts.pory"
	startquest QUEST_HEART_SCALE
# 446 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_HEART_SCALE
# 447 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_11
TosaPort_OldMan_10:
# 450 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_2:
# 418 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_0
# 420 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_5:
# 425 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_1
# 426 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_8:
# 431 "data/maps/TosaPort/scripts.pory"
	checkitem ITEM_HEART_SCALE
# 432 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldMan_14
TosaPort_OldMan_13:
# 435 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 436 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_Text_2
# 437 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_11:
# 448 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_OldMan_ShowHeartScale
	goto TosaPort_OldMan_10

TosaPort_OldMan_14:
# 433 "data/maps/TosaPort/scripts.pory"
	goto TosaPort_OldMan_ShowHeartScale
	goto TosaPort_OldMan_13


TosaPort_OldMan_ShowHeartScale::
# 455 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 456 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_0, MSGBOX_YESNO
# 457 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TosaPort_OldMan_ShowHeartScale_2
# 462 "data/maps/TosaPort/scripts.pory"
	checkitemspace ITEM_SOOTHE_BELL
# 463 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq TosaPort_OldMan_ShowHeartScale_5
# 468 "data/maps/TosaPort/scripts.pory"
	removeitem ITEM_HEART_SCALE
# 469 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_3
# 470 "data/maps/TosaPort/scripts.pory"
	closemessage
# 471 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_MAN, TosaPort_PassAide_Movement_2
# 472 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_OldMan_ShowHeartScale_Movement_0
# 473 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 474 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_4
# 475 "data/maps/TosaPort/scripts.pory"
	closemessage
# 476 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_OldMan_ShowHeartScale_Movement_1
# 477 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 478 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_5
# 479 "data/maps/TosaPort/scripts.pory"
	closemessage
# 480 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_PassAide_Movement_3
# 481 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 482 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_6
# 483 "data/maps/TosaPort/scripts.pory"
	giveitem ITEM_SOOTHE_BELL
# 484 "data/maps/TosaPort/scripts.pory"
	completequest QUEST_HEART_SCALE
# 485 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_MAN, TosaPort_OldMan_ShowHeartScale_Movement_2
# 486 "data/maps/TosaPort/scripts.pory"
	applymovement LOCALID_TOSA_PORT_OLD_WOMAN, TosaPort_OldMan_ShowHeartScale_Movement_2
# 487 "data/maps/TosaPort/scripts.pory"
	waitmovement 0
# 488 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_ShowHeartScale_2:
# 458 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_1
# 459 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldMan_ShowHeartScale_5:
# 464 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldMan_ShowHeartScale_Text_2
# 465 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_OldWoman::
# 493 "data/maps/TosaPort/scripts.pory"
	lock
# 494 "data/maps/TosaPort/scripts.pory"
	questmenu QUEST_MENU_CHECK_COMPLETE, QUEST_HEART_SCALE
# 495 "data/maps/TosaPort/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne TosaPort_OldWoman_2
# 500 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldWoman_Text_1
# 502 "data/maps/TosaPort/scripts.pory"
	release
	end

TosaPort_OldWoman_2:
# 496 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_OldWoman_Text_0
# 497 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Skitty::
# 507 "data/maps/TosaPort/scripts.pory"
	lock
# 508 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 509 "data/maps/TosaPort/scripts.pory"
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
# 510 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Skitty_Text_0
# 511 "data/maps/TosaPort/scripts.pory"
	waitmoncry
# 512 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Fisherman::
# 517 "data/maps/TosaPort/scripts.pory"
	lock
# 518 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 519 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Fisherman_Text_0
# 521 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Tuber::
# 526 "data/maps/TosaPort/scripts.pory"
	lock
# 527 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 528 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Tuber_Text_0
# 532 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_ColdStorageGuard::
# 537 "data/maps/TosaPort/scripts.pory"
	lock
# 538 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 539 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_ColdStorageGuard_Text_0
# 541 "data/maps/TosaPort/scripts.pory"
	release
	end


TosaPort_Martin::
# 546 "data/maps/TosaPort/scripts.pory"
	lock
# 547 "data/maps/TosaPort/scripts.pory"
	faceplayer
# 548 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Martin_Text_0
# 550 "data/maps/TosaPort/scripts.pory"
	pokemart MartinsMartGoods
# 551 "data/maps/TosaPort/scripts.pory"
	msgbox TosaPort_Martin_Text_1
# 552 "data/maps/TosaPort/scripts.pory"
	release
	end


	.align 2
# 556 "data/maps/TosaPort/scripts.pory"
MartinsMartGoods:
# 557 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_POTION
# 558 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_POKE_BALL
# 559 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_ANTIDOTE
# 560 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_PARALYZE_HEAL
# 561 "data/maps/TosaPort/scripts.pory"
	.2byte ITEM_REPEL
	.2byte ITEM_NONE

# 186 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_0:
# 186 "data/maps/TosaPort/scripts.pory"
	emote_question_mark
# 186 "data/maps/TosaPort/scripts.pory"
	face_down
	step_end

# 188 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_1:
# 189 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 189 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 189 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 189 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
# 189 "data/maps/TosaPort/scripts.pory"
	walk_fast_up
	step_end

# 195 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_2:
# 195 "data/maps/TosaPort/scripts.pory"
	face_right
	step_end

# 198 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_3:
# 198 "data/maps/TosaPort/scripts.pory"
	face_player
	step_end

# 203 "data/maps/TosaPort/scripts.pory"
TosaPort_PassAide_Movement_4:
# 203 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 203 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 203 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 203 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
# 203 "data/maps/TosaPort/scripts.pory"
	walk_fast_down
	step_end

# 472 "data/maps/TosaPort/scripts.pory"
TosaPort_OldMan_ShowHeartScale_Movement_0:
# 472 "data/maps/TosaPort/scripts.pory"
	face_left
	step_end

# 476 "data/maps/TosaPort/scripts.pory"
TosaPort_OldMan_ShowHeartScale_Movement_1:
# 476 "data/maps/TosaPort/scripts.pory"
	emote_heart
	step_end

# 485 "data/maps/TosaPort/scripts.pory"
TosaPort_OldMan_ShowHeartScale_Movement_2:
# 485 "data/maps/TosaPort/scripts.pory"
	face_down
	step_end

TosaPort_PassAide_Text_0:
# 182 "data/maps/TosaPort/scripts.pory"
	.string "WAIT! {PLAYER}!$"

TosaPort_PassAide_Text_1:
# 192 "data/maps/TosaPort/scripts.pory"
	.string "I...I need to give you this as well.$"

TosaPort_PassAide_Text_2:
# 194 "data/maps/TosaPort/scripts.pory"
	.string "Without a Tosa Pass, you won't be\n"
	.string "allowed onto the reserve. Normally you\l"
	.string "could take the underground...$"

TosaPort_PassAide_Text_3:
# 200 "data/maps/TosaPort/scripts.pory"
	.string "One more thing, if you haven't already I\n"
	.string "recommend you check out the markets\l"
	.string "here in the port. There's all sorts of\l"
	.string "supplies a trainer might need.$"

TosaPort_PassAide_Text_4:
# 201 "data/maps/TosaPort/scripts.pory"
	.string "Anyway, that's all from me. You better\n"
	.string "get going, I wouldn't want to keep the\l"
	.string "Professor waiting!$"

TosaPort_ScrubbingSailor_Text_0:
# 216 "data/maps/TosaPort/scripts.pory"
	.string "Gotta keep this jetty looking ship-\n"
	.string "shape!$"

TosaPort_ShuntingSailor_Text_0:
# 225 "data/maps/TosaPort/scripts.pory"
	.string "It's a good thing I have my Vigoroth\n"
	.string "with me!$"

TosaPort_VigorothCry_Text_0:
# 234 "data/maps/TosaPort/scripts.pory"
	.string "Vigoroth: Urraw!$"

TosaPort_ChefStall_Text_0:
# 244 "data/maps/TosaPort/scripts.pory"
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
# 256 "data/maps/TosaPort/scripts.pory"
	.string "See you again, mon ami!$"

TosaPort_ChefStall_Text_2:
# 260 "data/maps/TosaPort/scripts.pory"
	.string "Good to see you mon ami!\n"
	.string "What can I get for you?$"

TosaPort_ChefStall_Text_3:
# 264 "data/maps/TosaPort/scripts.pory"
	.string "Always a pleasure, mon ami!$"

TosaPort_ChefStall_GateauHint_Text_0:
# 274 "data/maps/TosaPort/scripts.pory"
	.string "Quoi? Someone from Kalos is missing\n"
	.string "home? Bien sûr, they only need a taste\l"
	.string "of my delicious gateau! Bring this to\l"
	.string "ton ami, mon ami.$"

TosaPort_GBAKid_Text_0:
# 297 "data/maps/TosaPort/scripts.pory"
	.string "Ugh, Dad's making me watch his stall.\n"
	.string "At least he let me bring my GBA.$"

TosaPort_GBAKid_Text_1:
# 304 "data/maps/TosaPort/scripts.pory"
	.string "I've been helping my Dad sell fruit we\n"
	.string "import from Hoenn.$"

TosaPort_GBAKid_Text_2:
# 312 "data/maps/TosaPort/scripts.pory"
	.string "You found Dad? Did he give you some\n"
	.string "batteries?$"

TosaPort_GBAKid_Text_3:
# 315 "data/maps/TosaPort/scripts.pory"
	.string "Huh? Dad said he gave you one. Did you\n"
	.string "lose it?$"

TosaPort_GBAKid_Text_4:
# 320 "data/maps/TosaPort/scripts.pory"
	.string "{PLAYER} handed over the Cell\n"
	.string "Battery.$"

TosaPort_GBAKid_Text_5:
# 321 "data/maps/TosaPort/scripts.pory"
	.string "A Cell Battery? I guess that'd work!$"

TosaPort_GBAKid_Text_6:
# 324 "data/maps/TosaPort/scripts.pory"
	.string "Thanks mister. Now that I've got some\n"
	.string "power again, do you fancy trading\l"
	.string "Pokémon with me? If you have a\l"
	.string "Magnemite I can trade you my Corsola.$"

TosaPort_GBAKid_Text_7:
# 326 "data/maps/TosaPort/scripts.pory"
	.string "Thanks miss. Now that I've got some\n"
	.string "power again, do you fancy trading\l"
	.string "Pokémon with me? If you have a\l"
	.string "Magnemite I can trade you my Corsola.$"

TosaPort_GBAKid_Text_8:
# 333 "data/maps/TosaPort/scripts.pory"
	.string "Did you find Dad yet? He said he was\n"
	.string "only getting a snack. That was ages\l"
	.string "ago…$"

TosaPort_GBAKid_Text_9:
# 339 "data/maps/TosaPort/scripts.pory"
	.string "…And now the batteries are flat! Dad\n"
	.string "wandered off for a snack ages ago.$"

TosaPort_GBAKid_Text_10:
# 340 "data/maps/TosaPort/scripts.pory"
	.string "Could you find him and ask him for some\n"
	.string "batteries?$"

TosaPort_GBAKid_Text_11:
# 342 "data/maps/TosaPort/scripts.pory"
	.string "Ugh, adults are so lame!$"

TosaPort_GBAKid_Text_12:
# 346 "data/maps/TosaPort/scripts.pory"
	.string "Thanks! Dad said he was in the mood for\n"
	.string "something sweet.$"

TosaPort_StallDad_Text_0:
# 359 "data/maps/TosaPort/scripts.pory"
	.string "Go on, take that battery to my boy. I'll\n"
	.string "be back… after one more gateau.$"

TosaPort_StallDad_Text_1:
# 363 "data/maps/TosaPort/scripts.pory"
	.string "Huh? My boy sent you? He wants\n"
	.string "batteries for that game of his?$"

TosaPort_StallDad_Text_2:
# 364 "data/maps/TosaPort/scripts.pory"
	.string "Hmm… All I've got is this. I picked it up\n"
	.string "at the market this morning. A battery's\l"
	.string "a battery, right?$"

TosaPort_StallDad_Text_3:
# 370 "data/maps/TosaPort/scripts.pory"
	.string "Tell him I'll be back once I've finished\n"
	.string "my Old Gateau. Or two.$"

TosaPort_StallDad_Text_4:
# 377 "data/maps/TosaPort/scripts.pory"
	.string "My boy runs that fruit stall better\n"
	.string "than I do! Shh… don't tell him I said\l"
	.string "that.$"

TosaPort_StallDad_Text_5:
# 381 "data/maps/TosaPort/scripts.pory"
	.string "Mmm! The Old Gateau at this stall is\n"
	.string "magnifique. Don't tell anyone you saw me\l"
	.string "here. I'm meant to be minding our fruit\l"
	.string "stall.$"

TosaPort_RepelGuy_Text_0:
# 389 "data/maps/TosaPort/scripts.pory"
	.string "I read in “Pokémon Garden” that\n"
	.string "spraying repel on your flowers can keep\l"
	.string "bug Pokémon at bay.$"

TosaPort_BreakTrucker_Text_0:
# 399 "data/maps/TosaPort/scripts.pory"
	.string "Buzz off, I'm on my break!$"

TosaPort_LoadingTrucker_Text_0:
# 407 "data/maps/TosaPort/scripts.pory"
	.string "I wish my Pokémon was strong enough to\n"
	.string "load this truck...$"

TosaPort_OldMan_Text_0:
# 418 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu-fu...I met my wife at this very\n"
	.string "spot 10 years ago.$"

TosaPort_OldMan_Text_1:
# 425 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu-fu… I asked her again, and she\n"
	.string "said yes again. Some things never\l"
	.string "change.$"

TosaPort_OldMan_Text_2:
# 436 "data/maps/TosaPort/scripts.pory"
	.string "(Psst… When I was young, Heart Scales\n"
	.string "used to wash up on the riverbanks of\l"
	.string "the reserve, just north of here.)$"

TosaPort_OldMan_Text_3:
# 443 "data/maps/TosaPort/scripts.pory"
	.string "(Psst… I proposed to her right here,\n"
	.string "with a Heart Scale. I lost it years ago.)$"

TosaPort_OldMan_Text_4:
# 444 "data/maps/TosaPort/scripts.pory"
	.string "(I'd love to see one again… Fu-fu…)$"

TosaPort_OldMan_ShowHeartScale_Text_0:
# 456 "data/maps/TosaPort/scripts.pory"
	.string "Wh-what's that? A Heart Scale?! Could\n"
	.string "I… borrow it? There's something I'd like\l"
	.string "to do.$"

TosaPort_OldMan_ShowHeartScale_Text_1:
# 458 "data/maps/TosaPort/scripts.pory"
	.string "Fu-fu… I understand. It's a precious\n"
	.string "thing.$"

TosaPort_OldMan_ShowHeartScale_Text_2:
# 464 "data/maps/TosaPort/scripts.pory"
	.string "Hm? Your Bag looks awfully full, young\n"
	.string "one. Come back once you've made a little\l"
	.string "room.$"

TosaPort_OldMan_ShowHeartScale_Text_3:
# 469 "data/maps/TosaPort/scripts.pory"
	.string "{PLAYER} handed over the Heart Scale.$"

TosaPort_OldMan_ShowHeartScale_Text_4:
# 474 "data/maps/TosaPort/scripts.pory"
	.string "Dear… do you remember this? Will you\n"
	.string "marry me… again?$"

TosaPort_OldMan_ShowHeartScale_Text_5:
# 478 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha! You old romantic… Of course I\n"
	.string "will!$"

TosaPort_OldMan_ShowHeartScale_Text_6:
# 482 "data/maps/TosaPort/scripts.pory"
	.string "Thank you, dearie. Please, take this. It\n"
	.string "was a gift for our Pokémon we received\l"
	.string "on our wedding day. I hope it brings you\l"
	.string "and your Pokémon as much joy as it did\l"
	.string "for us.$"

TosaPort_OldWoman_Text_0:
# 496 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha… he proposed again! At our\n"
	.string "age! Life is too short, dearie.$"

TosaPort_OldWoman_Text_1:
# 500 "data/maps/TosaPort/scripts.pory"
	.string "Ha-ha-ha...we were so reckless back\n"
	.string "then...life is too short...$"

TosaPort_Skitty_Text_0:
# 510 "data/maps/TosaPort/scripts.pory"
	.string "Skitty: Meooow!$"

TosaPort_Fisherman_Text_0:
# 519 "data/maps/TosaPort/scripts.pory"
	.string "I came all this way from Pasira City to\n"
	.string "fish in the reserve.$"

TosaPort_Tuber_Text_0:
# 528 "data/maps/TosaPort/scripts.pory"
	.string "Awww...\n"
	.string "I was hoping to swim while visiting\l"
	.string "Daddy, but the current here is too\l"
	.string "strong!$"

TosaPort_ColdStorageGuard_Text_0:
# 539 "data/maps/TosaPort/scripts.pory"
	.string "The site's open, pal, but mind your\n"
	.string "step. The floor in there is solid ice.$"

TosaPort_Martin_Text_0:
# 548 "data/maps/TosaPort/scripts.pory"
	.string "Welcome to Martin's Mart!\n"
	.string "Trainer Supplies and Sundries.$"

TosaPort_Martin_Text_1:
# 551 "data/maps/TosaPort/scripts.pory"
	.string "Come back soon!$"
