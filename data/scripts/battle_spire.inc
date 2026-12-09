BattleSpire_EventScript_Guide::
# 7 "data/scripts/battle_spire.pory"
	lock
# 8 "data/scripts/battle_spire.pory"
	faceplayer
# 9 "data/scripts/battle_spire.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER
# 10 "data/scripts/battle_spire.pory"
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES
# 11 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_0
# 12 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_1
# 13 "data/scripts/battle_spire.pory"
	message BattleSpire_EventScript_Guide_Text_2
# 14 "data/scripts/battle_spire.pory"
	waitmessage
# 15 "data/scripts/battle_spire.pory"
	multichoice 17, 6, MULTI_LEVEL_MODE, FALSE
# 16 "data/scripts/battle_spire.pory"
	switch VAR_RESULT
# 17 "data/scripts/battle_spire.pory"
	case FRONTIER_LVL_TENT, BattleSpire_EventScript_Guide_3
# 18 "data/scripts/battle_spire.pory"
	case MULTI_B_PRESSED, BattleSpire_EventScript_Guide_3
BattleSpire_EventScript_Guide_1:
# 21 "data/scripts/battle_spire.pory"
	frontier_checkineligible
# 22 "data/scripts/battle_spire.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq BattleSpire_EventScript_Guide_5
BattleSpire_EventScript_Guide_4:
# 26 "data/scripts/battle_spire.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, VAR_RESULT
# 27 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_4
# 28 "data/scripts/battle_spire.pory"
	fadescreen FADE_TO_BLACK
# 29 "data/scripts/battle_spire.pory"
	callnative RemoveFollowingPokemon
# 30 "data/scripts/battle_spire.pory"
	call BattleFrontier_EventScript_GetLvlMode
# 31 "data/scripts/battle_spire.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 32 "data/scripts/battle_spire.pory"
	setvar VAR_0x8005, FRONTIER_PARTY_SIZE
# 33 "data/scripts/battle_spire.pory"
	special ChoosePartyForBattleFrontier
# 34 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleSpire_EventScript_Guide_8
BattleSpire_EventScript_Guide_7:
# 37 "data/scripts/battle_spire.pory"
	frontier_set FRONTIER_DATA_SELECTED_MON_ORDER
# 38 "data/scripts/battle_spire.pory"
	special SavePlayerParty
# 39 "data/scripts/battle_spire.pory"
	setvar VAR_0x8004, FRONTIER_UTIL_FUNC_SET_PARTY_ORDER
# 40 "data/scripts/battle_spire.pory"
	setvar VAR_0x8005, FRONTIER_PARTY_SIZE
# 41 "data/scripts/battle_spire.pory"
	special CallFrontierUtilFunc
# 42 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_StartRun
# 43 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_5
# 44 "data/scripts/battle_spire.pory"
	closemessage
# 45 "data/scripts/battle_spire.pory"
	playse SE_WARP_IN
# 46 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_WarpToCurrentFloor
# 47 "data/scripts/battle_spire.pory"
	waitstate
# 48 "data/scripts/battle_spire.pory"
	release
	end

BattleSpire_EventScript_Guide_3:
# 19 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_GuideCancel
	goto BattleSpire_EventScript_Guide_1

BattleSpire_EventScript_Guide_5:
# 23 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guide_Text_3
# 24 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_GuideCancel
	goto BattleSpire_EventScript_Guide_4

BattleSpire_EventScript_Guide_8:
# 35 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_GuideCancel
	goto BattleSpire_EventScript_Guide_7


BattleSpire_EventScript_GuideCancel::
# 53 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_GuideCancel_Text_0
# 54 "data/scripts/battle_spire.pory"
	release
	end


BattleSpire_EventScript_FloorOnTransition::
# 61 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 62 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_EnterFloor
# 63 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleSpire_EventScript_FloorOnTransition_1
	return

BattleSpire_EventScript_FloorOnTransition_1:
# 64 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_1
	return


BattleSpire_EventScript_PadOut::
# 69 "data/scripts/battle_spire.pory"
	playse SE_WARP_IN
	return


BattleSpire_EventScript_Guard::
# 73 "data/scripts/battle_spire.pory"
	lock
# 74 "data/scripts/battle_spire.pory"
	faceplayer
# 75 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_PrepareFloorBattle
# 76 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_0
# 77 "data/scripts/battle_spire.pory"
	tower_getopponentintro 0
# 78 "data/scripts/battle_spire.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
# 79 "data/scripts/battle_spire.pory"
	closemessage
# 80 "data/scripts/battle_spire.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 81 "data/scripts/battle_spire.pory"
	waitstate
# 82 "data/scripts/battle_spire.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 83 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleSpire_EventScript_Guard_2
BattleSpire_EventScript_Guard_1:
# 86 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ClearFloor
# 87 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_1
# 88 "data/scripts/battle_spire.pory"
	fadescreenspeed FADE_TO_BLACK, 4
# 89 "data/scripts/battle_spire.pory"
	removeobject VAR_LAST_TALKED
# 90 "data/scripts/battle_spire.pory"
	fadescreenspeed FADE_FROM_BLACK, 4
# 91 "data/scripts/battle_spire.pory"
	release
	end

BattleSpire_EventScript_Guard_2:
# 84 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_Lost
	goto BattleSpire_EventScript_Guard_1


BattleSpire_EventScript_Lost::
# 96 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_GetFloorsCleared
# 97 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Lost_Text_0
# 98 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	return


BattleSpire_EventScript_LeaveSpire::
# 102 "data/scripts/battle_spire.pory"
	special LoadPlayerParty
# 103 "data/scripts/battle_spire.pory"
	special HealPlayerParty
# 104 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_EndRun
# 105 "data/scripts/battle_spire.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 6, 7
# 106 "data/scripts/battle_spire.pory"
	waitstate
	end


BattleSpire_EventScript_RestOnTransition::
# 113 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 114 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_EnterRestFloor
	return


BattleSpire_EventScript_RestNurse::
# 118 "data/scripts/battle_spire.pory"
	lock
# 119 "data/scripts/battle_spire.pory"
	faceplayer
# 120 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_GetFloorsCleared
# 121 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_0
# 122 "data/scripts/battle_spire.pory"
	closemessage
# 123 "data/scripts/battle_spire.pory"
	special HealPlayerParty
# 124 "data/scripts/battle_spire.pory"
	playfanfare MUS_HEAL
# 125 "data/scripts/battle_spire.pory"
	waitfanfare
# 126 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_1, MSGBOX_YESNO
# 127 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleSpire_EventScript_RestNurse_2
BattleSpire_EventScript_RestNurse_1:
# 130 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_2
# 131 "data/scripts/battle_spire.pory"
	release
	end

BattleSpire_EventScript_RestNurse_2:
# 128 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	goto BattleSpire_EventScript_RestNurse_1


BattleSpire_EventScript_TopOnTransition::
# 138 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 139 "data/scripts/battle_spire.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER
# 140 "data/scripts/battle_spire.pory"
	frontier_setbrainobj
	return


BattleSpire_EventScript_Tycoon::
# 144 "data/scripts/battle_spire.pory"
	lock
# 145 "data/scripts/battle_spire.pory"
	faceplayer
# 146 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_0
# 147 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_PrepareFloorBattle
# 148 "data/scripts/battle_spire.pory"
	closemessage
# 149 "data/scripts/battle_spire.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 150 "data/scripts/battle_spire.pory"
	waitstate
# 151 "data/scripts/battle_spire.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 152 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleSpire_EventScript_Tycoon_2
BattleSpire_EventScript_Tycoon_1:
# 155 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ClearFloor
# 156 "data/scripts/battle_spire.pory"
	frontier_getsymbols
# 157 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 2
	goto_if_eq BattleSpire_EventScript_Tycoon_5
# 160 "data/scripts/battle_spire.pory"
	callnative OrchidFacility_BufferStamp
# 161 "data/scripts/battle_spire.pory"
	frontier_givesymbol
# 162 "data/scripts/battle_spire.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 163 "data/scripts/battle_spire.pory"
	message BattleSpire_EventScript_Tycoon_Text_2
# 164 "data/scripts/battle_spire.pory"
	waitmessage
# 165 "data/scripts/battle_spire.pory"
	waitfanfare
# 166 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_3
BattleSpire_EventScript_Tycoon_4:
# 168 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	return

BattleSpire_EventScript_Tycoon_2:
# 153 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_Lost
	goto BattleSpire_EventScript_Tycoon_1

BattleSpire_EventScript_Tycoon_5:
# 158 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_1
	goto BattleSpire_EventScript_Tycoon_4


BattleSpire_EventScript_Guide_Text_0:
# 11 "data/scripts/battle_spire.pory"
	.string "Welcome to the Battle Spire! Climb 100\n"
	.string "floors with three Pokémon. Beat the\l"
	.string "guard on each floor to open the stairs.$"

BattleSpire_EventScript_Guide_Text_1:
# 12 "data/scripts/battle_spire.pory"
	.string "Your Pokémon's HP and PP carry over\n"
	.string "between floors. Every tenth floor has a\l"
	.string "rest stop. The Spire Tycoon waits at\l"
	.string "the top.$"

BattleSpire_EventScript_Guide_Text_2:
# 13 "data/scripts/battle_spire.pory"
	.string "Which level would you like to climb at?$"

BattleSpire_EventScript_Guide_Text_3:
# 23 "data/scripts/battle_spire.pory"
	.string "You need three different Pokémon that\n"
	.string "are allowed in the Spire, holding\l"
	.string "different items.$"

BattleSpire_EventScript_Guide_Text_4:
# 27 "data/scripts/battle_spire.pory"
	.string "Please choose the three Pokémon that\n"
	.string "will climb with you.$"

BattleSpire_EventScript_Guide_Text_5:
# 43 "data/scripts/battle_spire.pory"
	.string "Good luck on your climb!$"

BattleSpire_EventScript_GuideCancel_Text_0:
# 53 "data/scripts/battle_spire.pory"
	.string "We hope to see you climb soon.$"

BattleSpire_EventScript_Guard_Text_0:
# 76 "data/scripts/battle_spire.pory"
	.string "Floor {STR_VAR_1}. Nobody gets past\n"
	.string "me!$"

BattleSpire_EventScript_Lost_Text_0:
# 97 "data/scripts/battle_spire.pory"
	.string "Your climb ends here, after\n"
	.string "{STR_VAR_1} floors.$"

BattleSpire_EventScript_RestNurse_Text_0:
# 121 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_1} floors climbed! Let me\n"
	.string "restore your Pokémon.$"

BattleSpire_EventScript_RestNurse_Text_1:
# 126 "data/scripts/battle_spire.pory"
	.string "Would you like to retire from the Spire\n"
	.string "here?$"

BattleSpire_EventScript_RestNurse_Text_2:
# 130 "data/scripts/battle_spire.pory"
	.string "The stairs are open. Good luck!$"

BattleSpire_EventScript_Tycoon_Text_0:
# 146 "data/scripts/battle_spire.pory"
	.string "So you made it to the top. I am the Spire\n"
	.string "Tycoon, and this is as far as you go!$"

BattleSpire_EventScript_Tycoon_Text_1:
# 158 "data/scripts/battle_spire.pory"
	.string "You've conquered the Spire again.\n"
	.string "There's nothing left to prove.$"

BattleSpire_EventScript_Tycoon_Text_2:
# 163 "data/scripts/battle_spire.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleSpire_EventScript_Tycoon_Text_3:
# 166 "data/scripts/battle_spire.pory"
	.string "Climb again any time. I'll be waiting.$"
