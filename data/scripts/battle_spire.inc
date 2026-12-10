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
	compare VAR_0x8005, TRUE
	goto_if_eq BattleSpire_EventScript_Guard_2
BattleSpire_EventScript_Guard_1:
# 80 "data/scripts/battle_spire.pory"
	tower_getopponentintro 0
# 81 "data/scripts/battle_spire.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
# 82 "data/scripts/battle_spire.pory"
	closemessage
# 83 "data/scripts/battle_spire.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 84 "data/scripts/battle_spire.pory"
	waitstate
# 85 "data/scripts/battle_spire.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 86 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleSpire_EventScript_Guard_5
BattleSpire_EventScript_Guard_4:
# 89 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ScoreTrial
# 90 "data/scripts/battle_spire.pory"
	compare VAR_0x8005, 1
	goto_if_eq BattleSpire_EventScript_Guard_8
# 93 "data/scripts/battle_spire.pory"
	compare VAR_0x8005, 2
	goto_if_eq BattleSpire_EventScript_Guard_9
BattleSpire_EventScript_Guard_7:
# 96 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ClearFloor
# 97 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_1
# 98 "data/scripts/battle_spire.pory"
	fadescreenspeed FADE_TO_BLACK, 4
# 99 "data/scripts/battle_spire.pory"
	removeobject VAR_LAST_TALKED
# 100 "data/scripts/battle_spire.pory"
	fadescreenspeed FADE_FROM_BLACK, 4
# 101 "data/scripts/battle_spire.pory"
	release
	end

BattleSpire_EventScript_Guard_2:
# 78 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_1
	goto BattleSpire_EventScript_Guard_1

BattleSpire_EventScript_Guard_5:
# 87 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_Lost
	goto BattleSpire_EventScript_Guard_4

BattleSpire_EventScript_Guard_8:
# 91 "data/scripts/battle_spire.pory"
	playse SE_SUCCESS
# 92 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_2
	goto BattleSpire_EventScript_Guard_7

BattleSpire_EventScript_Guard_9:
# 94 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Guard_Text_3
	goto BattleSpire_EventScript_Guard_7


BattleSpire_EventScript_Lost::
# 106 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_GetFloorsCleared
# 107 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Lost_Text_0
# 108 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	return


BattleSpire_EventScript_LeaveSpire::
# 112 "data/scripts/battle_spire.pory"
	special LoadPlayerParty
# 113 "data/scripts/battle_spire.pory"
	special HealPlayerParty
# 114 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_EndRun
# 115 "data/scripts/battle_spire.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 6, 7
# 116 "data/scripts/battle_spire.pory"
	waitstate
	end


BattleSpire_EventScript_RestOnTransition::
# 123 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 124 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_EnterRestFloor
	return


BattleSpire_EventScript_RestNurse::
# 128 "data/scripts/battle_spire.pory"
	lock
# 129 "data/scripts/battle_spire.pory"
	faceplayer
# 130 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_GetFloorsCleared
# 131 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_0
# 132 "data/scripts/battle_spire.pory"
	closemessage
# 133 "data/scripts/battle_spire.pory"
	special HealPlayerParty
# 134 "data/scripts/battle_spire.pory"
	playfanfare MUS_HEAL
# 135 "data/scripts/battle_spire.pory"
	waitfanfare
# 136 "data/scripts/battle_spire.pory"
	call BattleSpire_EventScript_BoonShop
# 137 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_1, MSGBOX_YESNO
# 138 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleSpire_EventScript_RestNurse_2
BattleSpire_EventScript_RestNurse_1:
# 141 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_RestNurse_Text_2
# 142 "data/scripts/battle_spire.pory"
	release
	end

BattleSpire_EventScript_RestNurse_2:
# 139 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	goto BattleSpire_EventScript_RestNurse_1


BattleSpire_EventScript_TopOnTransition::
# 149 "data/scripts/battle_spire.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 150 "data/scripts/battle_spire.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_TOWER
# 151 "data/scripts/battle_spire.pory"
	frontier_setbrainobj
	return


BattleSpire_EventScript_Tycoon::
# 155 "data/scripts/battle_spire.pory"
	lock
# 156 "data/scripts/battle_spire.pory"
	faceplayer
# 157 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_0
# 158 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_PrepareFloorBattle
# 159 "data/scripts/battle_spire.pory"
	closemessage
# 160 "data/scripts/battle_spire.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 161 "data/scripts/battle_spire.pory"
	waitstate
# 162 "data/scripts/battle_spire.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 163 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleSpire_EventScript_Tycoon_2
BattleSpire_EventScript_Tycoon_1:
# 166 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_ClearFloor
# 167 "data/scripts/battle_spire.pory"
	frontier_getsymbols
# 168 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 2
	goto_if_eq BattleSpire_EventScript_Tycoon_5
# 171 "data/scripts/battle_spire.pory"
	callnative OrchidFacility_BufferStamp
# 172 "data/scripts/battle_spire.pory"
	frontier_givesymbol
# 173 "data/scripts/battle_spire.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 174 "data/scripts/battle_spire.pory"
	message BattleSpire_EventScript_Tycoon_Text_2
# 175 "data/scripts/battle_spire.pory"
	waitmessage
# 176 "data/scripts/battle_spire.pory"
	waitfanfare
# 177 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_3
BattleSpire_EventScript_Tycoon_4:
# 179 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_LeaveSpire
	return

BattleSpire_EventScript_Tycoon_2:
# 164 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_Lost
	goto BattleSpire_EventScript_Tycoon_1

BattleSpire_EventScript_Tycoon_5:
# 169 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_Tycoon_Text_1
	goto BattleSpire_EventScript_Tycoon_4


BattleSpire_EventScript_BoonShop::
# 184 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_BufferBoons
# 185 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleSpire_EventScript_BoonShop_2
# 188 "data/scripts/battle_spire.pory"
	buffernumberstring STR_VAR_1, VAR_RESULT
# 189 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonShop_Text_0
# 190 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_BoonMenu
	return

BattleSpire_EventScript_BoonShop_2:
	return


BattleSpire_EventScript_BoonMenu::
# 194 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_BufferBoons
# 195 "data/scripts/battle_spire.pory"
	message BattleSpire_EventScript_BoonMenu_Text_0
# 196 "data/scripts/battle_spire.pory"
	waitmessage
# 197 "data/scripts/battle_spire.pory"
	dynmultipush BattleSpire_EventScript_BoonMenu_Text_1, 0
# 198 "data/scripts/battle_spire.pory"
	dynmultipush BattleSpire_EventScript_BoonMenu_Text_2, 1
# 199 "data/scripts/battle_spire.pory"
	dynmultipush BattleSpire_EventScript_BoonMenu_Text_3, 2
# 200 "data/scripts/battle_spire.pory"
	dynmultipush BattleSpire_EventScript_BoonMenu_Text_4, 3
# 201 "data/scripts/battle_spire.pory"
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, NULL
# 202 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, 3
	goto_if_ge BattleSpire_EventScript_BoonMenu_2
# 205 "data/scripts/battle_spire.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 206 "data/scripts/battle_spire.pory"
	switch VAR_0x8004
# 207 "data/scripts/battle_spire.pory"
	case 0, BattleSpire_EventScript_BoonMenu_6
# 208 "data/scripts/battle_spire.pory"
	case 1, BattleSpire_EventScript_BoonMenu_7
# 209 "data/scripts/battle_spire.pory"
	case 2, BattleSpire_EventScript_BoonMenu_8
BattleSpire_EventScript_BoonMenu_4:
# 211 "data/scripts/battle_spire.pory"
	copyvar VAR_RESULT, VAR_0x8004
# 212 "data/scripts/battle_spire.pory"
	callnative OrchidSpire_BuyBoon
# 213 "data/scripts/battle_spire.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleSpire_EventScript_BoonMenu_10
# 217 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_9
BattleSpire_EventScript_BoonMenu_9:
# 219 "data/scripts/battle_spire.pory"
	goto BattleSpire_EventScript_BoonMenu
	return

BattleSpire_EventScript_BoonMenu_2:
	return

BattleSpire_EventScript_BoonMenu_6:
# 207 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_5
	goto BattleSpire_EventScript_BoonMenu_4

BattleSpire_EventScript_BoonMenu_7:
# 208 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_6
	goto BattleSpire_EventScript_BoonMenu_4

BattleSpire_EventScript_BoonMenu_8:
# 209 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_7
	goto BattleSpire_EventScript_BoonMenu_4

BattleSpire_EventScript_BoonMenu_10:
# 214 "data/scripts/battle_spire.pory"
	playse SE_SHOP
# 215 "data/scripts/battle_spire.pory"
	msgbox BattleSpire_EventScript_BoonMenu_Text_8
	goto BattleSpire_EventScript_BoonMenu_9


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

BattleSpire_EventScript_Guard_Text_1:
# 78 "data/scripts/battle_spire.pory"
	.string "This floor's trial: {STR_VAR_2}.\n"
	.string "Clear it for a Summit Token!$"

BattleSpire_EventScript_Guard_Text_2:
# 92 "data/scripts/battle_spire.pory"
	.string "Trial cleared! You earned a Summit\n"
	.string "Token. You have {STR_VAR_2}.$"

BattleSpire_EventScript_Guard_Text_3:
# 94 "data/scripts/battle_spire.pory"
	.string "You won, but the trial wasn't cleared.$"

BattleSpire_EventScript_Lost_Text_0:
# 107 "data/scripts/battle_spire.pory"
	.string "Your climb ends here, after\n"
	.string "{STR_VAR_1} floors.$"

BattleSpire_EventScript_RestNurse_Text_0:
# 131 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_1} floors climbed! Let me\n"
	.string "restore your Pokémon.$"

BattleSpire_EventScript_RestNurse_Text_1:
# 137 "data/scripts/battle_spire.pory"
	.string "Would you like to retire from the Spire\n"
	.string "here?$"

BattleSpire_EventScript_RestNurse_Text_2:
# 141 "data/scripts/battle_spire.pory"
	.string "The stairs are open. Good luck!$"

BattleSpire_EventScript_Tycoon_Text_0:
# 157 "data/scripts/battle_spire.pory"
	.string "So you made it to the top. I am the Spire\n"
	.string "Tycoon, and this is as far as you go!$"

BattleSpire_EventScript_Tycoon_Text_1:
# 169 "data/scripts/battle_spire.pory"
	.string "You've conquered the Spire again.\n"
	.string "There's nothing left to prove.$"

BattleSpire_EventScript_Tycoon_Text_2:
# 174 "data/scripts/battle_spire.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleSpire_EventScript_Tycoon_Text_3:
# 177 "data/scripts/battle_spire.pory"
	.string "Climb again any time. I'll be waiting.$"

BattleSpire_EventScript_BoonShop_Text_0:
# 189 "data/scripts/battle_spire.pory"
	.string "You have {STR_VAR_1} Summit Tokens.\n"
	.string "Boons last until the next Rest floor.$"

BattleSpire_EventScript_BoonMenu_Text_0:
# 195 "data/scripts/battle_spire.pory"
	.string "Which boon would you like?$"

BattleSpire_EventScript_BoonMenu_Text_1:
# 197 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_1}$"

BattleSpire_EventScript_BoonMenu_Text_2:
# 198 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_2}$"

BattleSpire_EventScript_BoonMenu_Text_3:
# 199 "data/scripts/battle_spire.pory"
	.string "{STR_VAR_3}$"

BattleSpire_EventScript_BoonMenu_Text_4:
# 200 "data/scripts/battle_spire.pory"
	.string "Done$"

BattleSpire_EventScript_BoonMenu_Text_5:
# 207 "data/scripts/battle_spire.pory"
	.string "Mountain Air heals your team a quarter\n"
	.string "of their HP after every floor's battle.$"

BattleSpire_EventScript_BoonMenu_Text_6:
# 208 "data/scripts/battle_spire.pory"
	.string "Sure Footing keeps the thin air's rocks\n"
	.string "and spikes off your side.$"

BattleSpire_EventScript_BoonMenu_Text_7:
# 209 "data/scripts/battle_spire.pory"
	.string "Summit Focus starts your lead at +1\n"
	.string "Speed in every battle.$"

BattleSpire_EventScript_BoonMenu_Text_8:
# 215 "data/scripts/battle_spire.pory"
	.string "Done! It lasts until the next Rest\n"
	.string "floor.$"

BattleSpire_EventScript_BoonMenu_Text_9:
# 217 "data/scripts/battle_spire.pory"
	.string "You can't take that one.$"
