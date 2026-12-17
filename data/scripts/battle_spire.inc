BattleSpire_EventScript_Guide::
# 7 "data/scripts/battle_spire.pory"
	lock
# 8 "data/scripts/battle_spire.pory"
	faceplayer
# 9 "data/scripts/battle_spire.pory"
	call PakLast_EventScript_SpireGuide
# 10 "data/scripts/battle_spire.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER
# 11 "data/scripts/battle_spire.pory"
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES
# 12 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_0
# 13 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_1
# 14 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_2
# 15 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_3
# 16 "data/scripts/battle_spire.pory"
	message BattleSpire_EventScript_Guide_Text_4
# 17 "data/scripts/battle_spire.pory"
	waitmessage
# 18 "data/scripts/battle_spire.pory"
	multichoice 17, 6, MULTI_LEVEL_MODE, FALSE
# 19 "data/scripts/battle_spire.pory"
	switch VAR_RESULT
# 20 "data/scripts/battle_spire.pory"
	case FRONTIER_LVL_TENT, BattleSpire_EventScript_Guide_3
# 21 "data/scripts/battle_spire.pory"
	case MULTI_B_PRESSED, BattleSpire_EventScript_Guide_3
BattleSpire_EventScript_Guide_1:
# 24 "data/scripts/battle_spire.pory"
	frontier_checkineligible
# 25 "data/scripts/battle_spire.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq BattleSpire_EventScript_Guide_5
BattleSpire_EventScript_Guide_4:
# 29 "data/scripts/battle_spire.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, VAR_RESULT
# 30 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_6
# 31 "data/scripts/battle_spire.pory"
	fadescreen FADE_TO_BLACK
# 32 "data/scripts/battle_spire.pory"
	callnative RemoveFollowingPokemon
# 33 "data/scripts/battle_spire.pory"
	call BattleFrontier_EventScript_GetLvlMode
# 34 "data/scripts/battle_spire.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 35 "data/scripts/battle_spire.pory"
	setvar VAR_0x8005, FRONTIER_PARTY_SIZE
# 36 "data/scripts/battle_spire.pory"
	special ChoosePartyForBattleFrontier
# 37 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleSpire_EventScript_Guide_8
BattleSpire_EventScript_Guide_7:
# 40 "data/scripts/battle_spire.pory"
	frontier_set FRONTIER_DATA_SELECTED_MON_ORDER
# 41 "data/scripts/battle_spire.pory"
	special SavePlayerParty
# 42 "data/scripts/battle_spire.pory"
	setvar VAR_0x8004, FRONTIER_UTIL_FUNC_SET_PARTY_ORDER
# 43 "data/scripts/battle_spire.pory"
	setvar VAR_0x8005, FRONTIER_PARTY_SIZE
# 44 "data/scripts/battle_spire.pory"
	special CallFrontierUtilFunc
# 45 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_StartRun
# 46 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_7
# 47 "data/scripts/battle_spire.pory"
	closemessage
# 48 "data/scripts/battle_spire.pory"
	playse SE_WARP_IN
# 49 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_WarpToCurrentFloor
# 50 "data/scripts/battle_spire.pory"
	waitstate
# 51 "data/scripts/battle_spire.pory"
	release
	end

BattleSpire_EventScript_Guide_3:
# 22 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_GuideCancel
	goto BattleSpire_EventScript_Guide_1

BattleSpire_EventScript_Guide_5:
# 26 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_5
# 27 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_GuideCancel
	goto BattleSpire_EventScript_Guide_4

BattleSpire_EventScript_Guide_8:
# 38 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_GuideCancel
	goto BattleSpire_EventScript_Guide_7


BattleSpire_EventScript_GuideCancel::
# 56 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_GuideCancel_Text_0
# 57 "data/scripts/battle_spire.pory"
	release
	end


BattleSpire_EventScript_FloorOnTransition::
# 64 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 65 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_EnterFloor
# 66 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleSpire_EventScript_FloorOnTransition_1
	return

BattleSpire_EventScript_FloorOnTransition_1:
# 67 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_1
	return


BattleSpire_EventScript_PadOut::
# 72 "data/scripts/battle_spire.pory"
	playse SE_WARP_IN
	return


BattleSpire_EventScript_Guard::
# 76 "data/scripts/battle_spire.pory"
	lock
# 77 "data/scripts/battle_spire.pory"
	faceplayer
# 78 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_PrepareFloorBattle
# 79 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_0
# 80 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_BufferFloorConditions
# 82 "data/scripts/battle_spire.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq BattleSpire_EventScript_Guard_2
BattleSpire_EventScript_Guard_1:
# 85 "data/scripts/battle_spire.pory"
	compare VAR_0x8006, TRUE
	goto_if_eq BattleSpire_EventScript_Guard_5
BattleSpire_EventScript_Guard_4:
# 88 "data/scripts/battle_spire.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq BattleSpire_EventScript_Guard_8
BattleSpire_EventScript_Guard_7:
# 91 "data/scripts/battle_spire.pory"
	tower_getopponentintro 0
# 92 "data/scripts/battle_spire.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
# 93 "data/scripts/battle_spire.pory"
	closemessage
# 94 "data/scripts/battle_spire.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 95 "data/scripts/battle_spire.pory"
	waitstate
# 96 "data/scripts/battle_spire.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 97 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleSpire_EventScript_Guard_11
BattleSpire_EventScript_Guard_10:
# 100 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ScoreTrial
# 101 "data/scripts/battle_spire.pory"
	compare VAR_0x8005, 1
	goto_if_eq BattleSpire_EventScript_Guard_14
# 104 "data/scripts/battle_spire.pory"
	compare VAR_0x8005, 2
	goto_if_eq BattleSpire_EventScript_Guard_15
BattleSpire_EventScript_Guard_13:
# 107 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ClearFloor
# 108 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_1
# 109 "data/scripts/battle_spire.pory"
	fadescreenspeed FADE_TO_BLACK, 4
# 110 "data/scripts/battle_spire.pory"
	removeobject VAR_LAST_TALKED
# 111 "data/scripts/battle_spire.pory"
	fadescreenspeed FADE_FROM_BLACK, 4
# 112 "data/scripts/battle_spire.pory"
	release
	end

BattleSpire_EventScript_Guard_2:
# 83 "data/scripts/battle_spire.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
	goto BattleSpire_EventScript_Guard_1

BattleSpire_EventScript_Guard_5:
# 86 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_1
	goto BattleSpire_EventScript_Guard_4

BattleSpire_EventScript_Guard_8:
# 89 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_2
	goto BattleSpire_EventScript_Guard_7

BattleSpire_EventScript_Guard_11:
# 98 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_Lost
	goto BattleSpire_EventScript_Guard_10

BattleSpire_EventScript_Guard_14:
# 102 "data/scripts/battle_spire.pory"
	playse SE_SUCCESS
# 103 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_3
	goto BattleSpire_EventScript_Guard_13

BattleSpire_EventScript_Guard_15:
# 105 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_4
	goto BattleSpire_EventScript_Guard_13


BattleSpire_EventScript_Lost::
# 117 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_GetFloorsCleared
# 118 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Lost_Text_0
# 119 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	return


BattleSpire_EventScript_LeaveSpire::
# 123 "data/scripts/battle_spire.pory"
	special LoadPlayerParty
# 124 "data/scripts/battle_spire.pory"
	special HealPlayerParty
# 125 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_EndRun
# 126 "data/scripts/battle_spire.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 6, 7
# 127 "data/scripts/battle_spire.pory"
	waitstate
	end


BattleSpire_EventScript_RestOnTransition::
# 134 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 135 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_EnterRestFloor
	return


BattleSpire_EventScript_RestNurse::
# 139 "data/scripts/battle_spire.pory"
	lock
# 140 "data/scripts/battle_spire.pory"
	faceplayer
# 141 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_GetFloorsCleared
# 142 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_0
# 143 "data/scripts/battle_spire.pory"
	closemessage
# 144 "data/scripts/battle_spire.pory"
	special HealPlayerParty
# 145 "data/scripts/battle_spire.pory"
	playfanfare MUS_HEAL
# 146 "data/scripts/battle_spire.pory"
	waitfanfare
# 147 "data/scripts/battle_spire.pory"
	call BattleSpire_EventScript_BoonShop
# 148 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_1, MSGBOX_YESNO
# 149 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleSpire_EventScript_RestNurse_2
BattleSpire_EventScript_RestNurse_1:
# 152 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_2
# 153 "data/scripts/battle_spire.pory"
	release
	end

BattleSpire_EventScript_RestNurse_2:
# 150 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	goto BattleSpire_EventScript_RestNurse_1


BattleSpire_EventScript_TopOnTransition::
# 160 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 161 "data/scripts/battle_spire.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER
# 162 "data/scripts/battle_spire.pory"
	frontier_setbrainobj
	return


BattleSpire_EventScript_Tycoon::
# 166 "data/scripts/battle_spire.pory"
	lock
# 167 "data/scripts/battle_spire.pory"
	faceplayer
# 168 "data/scripts/battle_spire.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 1, BattleSpire_EventScript_Tycoon_2
# 171 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_1
BattleSpire_EventScript_Tycoon_1:
# 173 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_PrepareFloorBattle
# 174 "data/scripts/battle_spire.pory"
	closemessage
# 175 "data/scripts/battle_spire.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 176 "data/scripts/battle_spire.pory"
	waitstate
# 177 "data/scripts/battle_spire.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 178 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleSpire_EventScript_Tycoon_6
BattleSpire_EventScript_Tycoon_5:
# 181 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ClearFloor
# 182 "data/scripts/battle_spire.pory"
	frontier_getsymbols
# 183 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 2
	goto_if_eq BattleSpire_EventScript_Tycoon_9
# 186 "data/scripts/battle_spire.pory"
	callnative OrchidFacility_BufferStamp
# 187 "data/scripts/battle_spire.pory"
	frontier_givesymbol
# 188 "data/scripts/battle_spire.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 189 "data/scripts/battle_spire.pory"
	message BattleSpire_EventScript_Tycoon_Text_3
# 190 "data/scripts/battle_spire.pory"
	waitmessage
# 191 "data/scripts/battle_spire.pory"
	waitfanfare
# 192 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_4
BattleSpire_EventScript_Tycoon_8:
# 194 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	return

BattleSpire_EventScript_Tycoon_2:
# 169 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_0
	goto BattleSpire_EventScript_Tycoon_1

BattleSpire_EventScript_Tycoon_6:
# 179 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_Lost
	goto BattleSpire_EventScript_Tycoon_5

BattleSpire_EventScript_Tycoon_9:
# 184 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_2
	goto BattleSpire_EventScript_Tycoon_8


BattleSpire_EventScript_BoonShop::
# 199 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_BufferBoons
# 200 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleSpire_EventScript_BoonShop_2
# 203 "data/scripts/battle_spire.pory"
	buffernumberstring STR_VAR_1, VAR_RESULT
# 204 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonShop_Text_0
# 205 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_BoonMenu
	return

BattleSpire_EventScript_BoonShop_2:
	return


BattleSpire_EventScript_BoonMenu::
# 209 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_BufferBoons
# 210 "data/scripts/battle_spire.pory"
	message BattleSpire_EventScript_BoonMenu_Text_0
# 211 "data/scripts/battle_spire.pory"
	waitmessage
# 212 "data/scripts/battle_spire.pory"
	dynmultipush BattleSpire_EventScript_BoonMenu_Text_1, 0
# 213 "data/scripts/battle_spire.pory"
	dynmultipush BattleSpire_EventScript_BoonMenu_Text_2, 1
# 214 "data/scripts/battle_spire.pory"
	dynmultipush BattleSpire_EventScript_Guard_Text_1, 2
# 215 "data/scripts/battle_spire.pory"
	dynmultipush BattleSpire_EventScript_BoonMenu_Text_3, 3
# 216 "data/scripts/battle_spire.pory"
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, NULL
# 217 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 3
	goto_if_ge BattleSpire_EventScript_BoonMenu_2
# 220 "data/scripts/battle_spire.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 221 "data/scripts/battle_spire.pory"
	switch VAR_0x8004
# 222 "data/scripts/battle_spire.pory"
	case 0, BattleSpire_EventScript_BoonMenu_6
# 223 "data/scripts/battle_spire.pory"
	case 1, BattleSpire_EventScript_BoonMenu_7
# 224 "data/scripts/battle_spire.pory"
	case 2, BattleSpire_EventScript_BoonMenu_8
BattleSpire_EventScript_BoonMenu_4:
# 226 "data/scripts/battle_spire.pory"
	copyvar VAR_RESULT, VAR_0x8004
# 227 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_BuyBoon
# 228 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleSpire_EventScript_BoonMenu_10
# 232 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_8
BattleSpire_EventScript_BoonMenu_9:
# 234 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_BoonMenu
	return

BattleSpire_EventScript_BoonMenu_2:
	return

BattleSpire_EventScript_BoonMenu_6:
# 222 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_4
	goto BattleSpire_EventScript_BoonMenu_4

BattleSpire_EventScript_BoonMenu_7:
# 223 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_5
	goto BattleSpire_EventScript_BoonMenu_4

BattleSpire_EventScript_BoonMenu_8:
# 224 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_6
	goto BattleSpire_EventScript_BoonMenu_4

BattleSpire_EventScript_BoonMenu_10:
# 229 "data/scripts/battle_spire.pory"
	playse SE_SHOP
# 230 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_7
	goto BattleSpire_EventScript_BoonMenu_9


BattleSpire_EventScript_LobbyClimber::
# 240 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_LobbyClimber_Text_0, MSGBOX_NPC
	return


BattleSpire_EventScript_LobbyFan::
# 244 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_LobbyFan_Text_0, MSGBOX_NPC
	return


BattleSpire_EventScript_LobbyKid::
# 248 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_LobbyKid_Text_0, MSGBOX_NPC
	return


BattleSpire_EventScript_RulesBoard::
# 252 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RulesBoard_Text_0, MSGBOX_SIGN
# 253 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RulesBoard_Text_1, MSGBOX_SIGN
# 254 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RulesBoard_Text_2, MSGBOX_SIGN
	return


BattleSpire_EventScript_ClimberA::
# 262 "data/scripts/battle_spire.pory"
	lock
# 263 "data/scripts/battle_spire.pory"
	faceplayer
# 264 "data/scripts/battle_spire.pory"
	compare VAR_TEMP_2, 0
	goto_if_ne BattleSpire_EventScript_ClimberA_2
# 269 "data/scripts/battle_spire.pory"
	setvar VAR_0x8004, 0
# 270 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_ClimberBattle
	return

BattleSpire_EventScript_ClimberA_2:
# 265 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_ClimberA_Text_0
# 266 "data/scripts/battle_spire.pory"
	release
	end


BattleSpire_EventScript_ClimberB::
# 274 "data/scripts/battle_spire.pory"
	lock
# 275 "data/scripts/battle_spire.pory"
	faceplayer
# 276 "data/scripts/battle_spire.pory"
	compare VAR_TEMP_3, 0
	goto_if_ne BattleSpire_EventScript_ClimberB_2
# 281 "data/scripts/battle_spire.pory"
	setvar VAR_0x8004, 1
# 282 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_ClimberBattle
	return

BattleSpire_EventScript_ClimberB_2:
# 277 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_ClimberB_Text_0
# 278 "data/scripts/battle_spire.pory"
	release
	end


BattleSpire_EventScript_ClimberBattle::
# 286 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_PrepareClimberBattle
# 287 "data/scripts/battle_spire.pory"
	tower_getopponentintro 0
# 288 "data/scripts/battle_spire.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
# 289 "data/scripts/battle_spire.pory"
	closemessage
# 290 "data/scripts/battle_spire.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 291 "data/scripts/battle_spire.pory"
	waitstate
# 292 "data/scripts/battle_spire.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 293 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleSpire_EventScript_ClimberBattle_2
BattleSpire_EventScript_ClimberBattle_1:
# 296 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ClimberBeaten
# 297 "data/scripts/battle_spire.pory"
	releaseall
	end

BattleSpire_EventScript_ClimberBattle_2:
# 294 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_Lost
	goto BattleSpire_EventScript_ClimberBattle_1


BattleSpire_EventScript_Guide_Text_0:
# 12 "data/scripts/battle_spire.pory"
	.string "Welcome to the Battle Spire! Climb 100\n"
	.string "floors with three Pokémon. Beat the\l"
	.string "guard on each floor to open the stairs.$"

BattleSpire_EventScript_Guide_Text_1:
# 13 "data/scripts/battle_spire.pory"
	.string "Your Pokémon's HP and PP carry over\n"
	.string "between floors. Every tenth floor has a\l"
	.string "rest stop. The Spire Tycoon waits at\l"
	.string "the top.$"

BattleSpire_EventScript_Guide_Text_2:
# 14 "data/scripts/battle_spire.pory"
	.string "Each floor's puzzle sets its battle:\n"
	.string "hop bars bring Psychic Terrain, slide\l"
	.string "arrows a Tailwind for the guard, and\l"
	.string "warp pads Trick Room.$"

BattleSpire_EventScript_Guide_Text_3:
# 15 "data/scripts/battle_spire.pory"
	.string "The air thins as you climb. Above floors\n"
	.string "25, 50 and 75, hazards gather on your\l"
	.string "side and guards get faster. The guard\l"
	.string "tells you what to expect.$"

BattleSpire_EventScript_Guide_Text_4:
# 16 "data/scripts/battle_spire.pory"
	.string "Which level would you like to climb at?$"

BattleSpire_EventScript_Guide_Text_5:
# 26 "data/scripts/battle_spire.pory"
	.string "You need three different Pokémon that\n"
	.string "are allowed in the Spire, holding\l"
	.string "different items.$"

BattleSpire_EventScript_Guide_Text_6:
# 30 "data/scripts/battle_spire.pory"
	.string "Please choose the three Pokémon that\n"
	.string "will climb with you.$"

BattleSpire_EventScript_Guide_Text_7:
# 46 "data/scripts/battle_spire.pory"
	.string "Good luck on your climb!$"

BattleSpire_EventScript_GuideCancel_Text_0:
# 56 "data/scripts/battle_spire.pory"
	.string "We hope to see you climb soon.$"

BattleSpire_EventScript_Guard_Text_0:
# 79 "data/scripts/battle_spire.pory"
	.string "Floor {STR_VAR_1}. Nobody gets past\n"
	.string "me!$"

BattleSpire_EventScript_Guard_Text_1:
# 86 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_3}$"

BattleSpire_EventScript_Guard_Text_2:
# 89 "data/scripts/battle_spire.pory"
	.string "This floor's trial:\n{STR_VAR_2}.\pClear it for a Summit Token!$"

BattleSpire_EventScript_Guard_Text_3:
# 103 "data/scripts/battle_spire.pory"
	.string "Trial cleared! You earned a Summit\n"
	.string "Token. You have {STR_VAR_2}.$"

BattleSpire_EventScript_Guard_Text_4:
# 105 "data/scripts/battle_spire.pory"
	.string "You won, but the trial wasn't cleared.$"

BattleSpire_EventScript_Lost_Text_0:
# 118 "data/scripts/battle_spire.pory"
	.string "Your climb ends here, after\n"
	.string "{STR_VAR_1} floors.$"

BattleSpire_EventScript_RestNurse_Text_0:
# 142 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_1} floors climbed! Let me\n"
	.string "restore your Pokémon.$"

BattleSpire_EventScript_RestNurse_Text_1:
# 148 "data/scripts/battle_spire.pory"
	.string "Would you like to retire from the Spire\n"
	.string "here?$"

BattleSpire_EventScript_RestNurse_Text_2:
# 152 "data/scripts/battle_spire.pory"
	.string "The stairs are open. Good luck!$"

BattleSpire_EventScript_Tycoon_Text_0:
# 169 "data/scripts/battle_spire.pory"
	.string "So you made it to the top. If you're\n"
	.string "looking for a banker, you've come to the\l"
	.string "wrong Tycoon. I get that a lot.\p"
	.string "I am the Spire Tycoon, and this is as far\n"
	.string "as you go!$"

BattleSpire_EventScript_Tycoon_Text_1:
# 171 "data/scripts/battle_spire.pory"
	.string "So you made it to the top. I am the Spire\n"
	.string "Tycoon, and this is as far as you go!$"

BattleSpire_EventScript_Tycoon_Text_2:
# 184 "data/scripts/battle_spire.pory"
	.string "You've conquered the Spire again.\n"
	.string "There's nothing left to prove.$"

BattleSpire_EventScript_Tycoon_Text_3:
# 189 "data/scripts/battle_spire.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleSpire_EventScript_Tycoon_Text_4:
# 192 "data/scripts/battle_spire.pory"
	.string "Climb again any time. I'll be waiting.$"

BattleSpire_EventScript_BoonShop_Text_0:
# 204 "data/scripts/battle_spire.pory"
	.string "You have {STR_VAR_1} Summit Tokens.\n"
	.string "Boons last until the next Rest floor.$"

BattleSpire_EventScript_BoonMenu_Text_0:
# 210 "data/scripts/battle_spire.pory"
	.string "Which boon would you like?$"

BattleSpire_EventScript_BoonMenu_Text_1:
# 212 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_1}$"

BattleSpire_EventScript_BoonMenu_Text_2:
# 213 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_2}$"

BattleSpire_EventScript_BoonMenu_Text_3:
# 215 "data/scripts/battle_spire.pory"
	.string "Done$"

BattleSpire_EventScript_BoonMenu_Text_4:
# 222 "data/scripts/battle_spire.pory"
	.string "Mountain Air heals your team a quarter\n"
	.string "of their HP after every floor's battle.$"

BattleSpire_EventScript_BoonMenu_Text_5:
# 223 "data/scripts/battle_spire.pory"
	.string "Sure Footing keeps the thin air's rocks\n"
	.string "and spikes off your side.$"

BattleSpire_EventScript_BoonMenu_Text_6:
# 224 "data/scripts/battle_spire.pory"
	.string "Summit Focus starts your lead at +1\n"
	.string "Speed in every battle.$"

BattleSpire_EventScript_BoonMenu_Text_7:
# 230 "data/scripts/battle_spire.pory"
	.string "Done! It lasts until the next Rest\n"
	.string "floor.$"

BattleSpire_EventScript_BoonMenu_Text_8:
# 232 "data/scripts/battle_spire.pory"
	.string "You can't take that one.$"

BattleSpire_EventScript_LobbyClimber_Text_0:
# 240 "data/scripts/battle_spire.pory"
	.string "I made it past floor 50 once. The thin\n"
	.string "air up there hits harder than any guard.$"

BattleSpire_EventScript_LobbyFan_Text_0:
# 244 "data/scripts/battle_spire.pory"
	.string "Bring a Pokémon that can clear hazards.\n"
	.string "Stealth Rock starts piling up after\l"
	.string "floor 25.$"

BattleSpire_EventScript_LobbyKid_Text_0:
# 248 "data/scripts/battle_spire.pory"
	.string "They say the Spire Tycoon has never\n"
	.string "come down from the top!$"

BattleSpire_EventScript_RulesBoard_Text_0:
# 252 "data/scripts/battle_spire.pory"
	.string "BATTLE SPIRE: 100 floors, 3 Pokémon, HP\n"
	.string "and PP carry over. Rest stop every 10th\l"
	.string "floor.$"

BattleSpire_EventScript_RulesBoard_Text_1:
# 253 "data/scripts/battle_spire.pory"
	.string "Floor puzzles set the battle: hop bars\n"
	.string "= Psychic Terrain, slide arrows =\l"
	.string "guard's Tailwind, warp pads = Trick\l"
	.string "Room.$"

BattleSpire_EventScript_RulesBoard_Text_2:
# 254 "data/scripts/battle_spire.pory"
	.string "Altitude: above 25F stones on your\n"
	.string "side, above 50F faster guards, above\l"
	.string "75F spikes too. Clear trials for Summit\l"
	.string "Tokens.$"

BattleSpire_EventScript_ClimberA_Text_0:
# 265 "data/scripts/battle_spire.pory"
	.string "The guard by the stairs is tougher than\n"
	.string "me. Good luck.$"

BattleSpire_EventScript_ClimberB_Text_0:
# 277 "data/scripts/battle_spire.pory"
	.string "I'm catching my breath. The air's thin up\n"
	.string "here.$"
