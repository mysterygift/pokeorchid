BattleGarden_EventScript_Guide::
# 7 "data/scripts/battle_garden.pory"
	lock
# 8 "data/scripts/battle_garden.pory"
	faceplayer
# 9 "data/scripts/battle_garden.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PIKE
# 10 "data/scripts/battle_garden.pory"
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES
# 11 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Guide_Text_0
# 12 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Guide_Text_1
# 13 "data/scripts/battle_garden.pory"
	message BattleGarden_EventScript_Guide_Text_2
# 14 "data/scripts/battle_garden.pory"
	waitmessage
# 15 "data/scripts/battle_garden.pory"
	multichoice 17, 6, MULTI_LEVEL_MODE, FALSE
# 16 "data/scripts/battle_garden.pory"
	switch VAR_RESULT
# 17 "data/scripts/battle_garden.pory"
	case FRONTIER_LVL_TENT, BattleGarden_EventScript_Guide_3
# 18 "data/scripts/battle_garden.pory"
	case MULTI_B_PRESSED, BattleGarden_EventScript_Guide_3
BattleGarden_EventScript_Guide_1:
# 21 "data/scripts/battle_garden.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, VAR_RESULT
# 22 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Guide_Text_3
# 23 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Guide_Text_4
# 24 "data/scripts/battle_garden.pory"
	closemessage
# 25 "data/scripts/battle_garden.pory"
	callnative RemoveFollowingPokemon
# 26 "data/scripts/battle_garden.pory"
	special SavePlayerParty
# 27 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_StartRun
# 28 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_FIELD, 14, 20
# 29 "data/scripts/battle_garden.pory"
	waitstate
# 30 "data/scripts/battle_garden.pory"
	release
	end

BattleGarden_EventScript_Guide_3:
# 19 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_GuideCancel
	goto BattleGarden_EventScript_Guide_1


BattleGarden_EventScript_GuideCancel::
# 35 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_GuideCancel_Text_0
# 36 "data/scripts/battle_garden.pory"
	release
	end


BattleGarden_EventScript_FieldOnTransition::
# 43 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
	return


BattleGarden_EventScript_FieldSign::
# 47 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_FieldSign_Text_0, MSGBOX_SIGN
	return


BattleGarden_EventScript_Gardener::
# 51 "data/scripts/battle_garden.pory"
	lock
# 52 "data/scripts/battle_garden.pory"
	faceplayer
# 53 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetCatchStatus
# 54 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Gardener_Text_0, MSGBOX_YESNO
# 55 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_Gardener_2
BattleGarden_EventScript_Gardener_1:
# 58 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Gardener_Text_1
# 59 "data/scripts/battle_garden.pory"
	release
	end

BattleGarden_EventScript_Gardener_2:
# 56 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_CatchOver
	goto BattleGarden_EventScript_Gardener_1


BattleGarden_EventScript_RetirePrompt::
# 65 "data/scripts/battle_garden.pory"
	lockall
# 66 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_RetirePrompt_Text_0, MSGBOX_YESNO
# 67 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_RetirePrompt_2
BattleGarden_EventScript_RetirePrompt_1:
# 70 "data/scripts/battle_garden.pory"
	releaseall
	end

BattleGarden_EventScript_RetirePrompt_2:
# 68 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_CatchOver
	goto BattleGarden_EventScript_RetirePrompt_1


BattleGarden_EventScript_CatchOver::
# 76 "data/scripts/battle_garden.pory"
	lockall
# 77 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_EndCatchPhase
# 78 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleGarden_EventScript_CatchOver_2
BattleGarden_EventScript_CatchOver_1:
# 82 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_CatchOver_Text_1
# 83 "data/scripts/battle_garden.pory"
	closemessage
# 84 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 85 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_COURT, 5, 5
# 86 "data/scripts/battle_garden.pory"
	waitstate
# 87 "data/scripts/battle_garden.pory"
	releaseall
	end

BattleGarden_EventScript_CatchOver_2:
# 79 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_CatchOver_Text_0
# 80 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	goto BattleGarden_EventScript_CatchOver_1


# 93 "data/scripts/battle_garden.pory"
BattleGarden_Movement_OpponentIn:
# 94 "data/scripts/battle_garden.pory"
	walk_down
# 94 "data/scripts/battle_garden.pory"
	walk_down
	step_end

# 97 "data/scripts/battle_garden.pory"
BattleGarden_Movement_OpponentOut:
# 98 "data/scripts/battle_garden.pory"
	walk_up
# 98 "data/scripts/battle_garden.pory"
	walk_up
	step_end

BattleGarden_EventScript_CourtOnTransition::
# 102 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 103 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_2
	return


BattleGarden_EventScript_Court::
# 107 "data/scripts/battle_garden.pory"
	lockall
# 108 "data/scripts/battle_garden.pory"
	setvar VAR_TEMP_0, 1
# 109 "data/scripts/battle_garden.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
# 110 "data/scripts/battle_garden.pory"
	waitmovement 0
# 111 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_NextBattle
	return


BattleGarden_EventScript_NextBattle::
# 115 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_PrepareBattle
# 116 "data/scripts/battle_garden.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 117 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_1, TRUE
	goto_if_eq BattleGarden_EventScript_NextBattle_2
# 120 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_1
BattleGarden_EventScript_NextBattle_1:
# 122 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_2
# 123 "data/scripts/battle_garden.pory"
	closemessage
# 124 "data/scripts/battle_garden.pory"
	clearflag FLAG_TEMP_2
# 125 "data/scripts/battle_garden.pory"
	addobject LOCALID_GARDEN_OPPONENT
# 126 "data/scripts/battle_garden.pory"
	applymovement LOCALID_GARDEN_OPPONENT, BattleGarden_Movement_OpponentIn
# 127 "data/scripts/battle_garden.pory"
	waitmovement 0
# 128 "data/scripts/battle_garden.pory"
	setobjectxyperm LOCALID_GARDEN_OPPONENT, 5, 3
# 129 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_1, TRUE
	goto_if_eq BattleGarden_EventScript_NextBattle_6
# 132 "data/scripts/battle_garden.pory"
	tower_getopponentintro 0
# 133 "data/scripts/battle_garden.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
BattleGarden_EventScript_NextBattle_5:
# 135 "data/scripts/battle_garden.pory"
	closemessage
# 136 "data/scripts/battle_garden.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 137 "data/scripts/battle_garden.pory"
	waitstate
# 138 "data/scripts/battle_garden.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 139 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleGarden_EventScript_NextBattle_10
BattleGarden_EventScript_NextBattle_9:
# 142 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_WinBattle
# 143 "data/scripts/battle_garden.pory"
	copyvar VAR_TEMP_2, VAR_RESULT
# 144 "data/scripts/battle_garden.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq BattleGarden_EventScript_NextBattle_13
BattleGarden_EventScript_NextBattle_12:
# 149 "data/scripts/battle_garden.pory"
	applymovement LOCALID_GARDEN_OPPONENT, BattleGarden_Movement_OpponentOut
# 150 "data/scripts/battle_garden.pory"
	waitmovement 0
# 151 "data/scripts/battle_garden.pory"
	removeobject LOCALID_GARDEN_OPPONENT
# 152 "data/scripts/battle_garden.pory"
	setobjectxyperm LOCALID_GARDEN_OPPONENT, 5, 1
# 153 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 154 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_2, 2
	goto_if_eq BattleGarden_EventScript_NextBattle_16
BattleGarden_EventScript_NextBattle_15:
# 163 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_2, 1
	goto_if_eq BattleGarden_EventScript_NextBattle_19
BattleGarden_EventScript_NextBattle_18:
# 166 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_NextBattle
	return

BattleGarden_EventScript_NextBattle_2:
# 118 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_0
	goto BattleGarden_EventScript_NextBattle_1

BattleGarden_EventScript_NextBattle_6:
# 130 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_3
	goto BattleGarden_EventScript_NextBattle_5

BattleGarden_EventScript_NextBattle_10:
# 140 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Lost
	goto BattleGarden_EventScript_NextBattle_9

BattleGarden_EventScript_NextBattle_13:
# 145 "data/scripts/battle_garden.pory"
	playfanfare MUS_LEVEL_UP
# 146 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_4
# 147 "data/scripts/battle_garden.pory"
	waitfanfare
	goto BattleGarden_EventScript_NextBattle_12

BattleGarden_EventScript_NextBattle_16:
# 155 "data/scripts/battle_garden.pory"
	callnative OrchidFacility_BufferStamp
# 156 "data/scripts/battle_garden.pory"
	frontier_givesymbol
# 157 "data/scripts/battle_garden.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 158 "data/scripts/battle_garden.pory"
	message BattleGarden_EventScript_NextBattle_Text_5
# 159 "data/scripts/battle_garden.pory"
	waitmessage
# 160 "data/scripts/battle_garden.pory"
	waitfanfare
# 161 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_SetOver
	goto BattleGarden_EventScript_NextBattle_15

BattleGarden_EventScript_NextBattle_19:
# 164 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_SetOver
	goto BattleGarden_EventScript_NextBattle_18


BattleGarden_EventScript_SetOver::
# 170 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetSets
# 171 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_SetOver_Text_0, MSGBOX_YESNO
# 172 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_SetOver_2
# 181 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	return

BattleGarden_EventScript_SetOver_2:
# 173 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_StartCatchPhase
# 174 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_SetOver_Text_1
# 175 "data/scripts/battle_garden.pory"
	closemessage
# 176 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_FIELD, 14, 20
# 177 "data/scripts/battle_garden.pory"
	waitstate
# 178 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_Lost::
# 185 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetSets
# 186 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Lost_Text_0
# 187 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	return


BattleGarden_EventScript_Leave::
# 191 "data/scripts/battle_garden.pory"
	closemessage
# 192 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_EndRun
# 193 "data/scripts/battle_garden.pory"
	special LoadPlayerParty
# 194 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 195 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY, 5, 7
# 196 "data/scripts/battle_garden.pory"
	waitstate
# 197 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_Guide_Text_0:
# 11 "data/scripts/battle_garden.pory"
	.string "Welcome to the Battle Garden! Here you\n"
	.string "leave your Pokémon with us and catch a\l"
	.string "brand-new team with Park Balls.$"

BattleGarden_EventScript_Guide_Text_1:
# 12 "data/scripts/battle_garden.pory"
	.string "Then you take whatever you caught\n"
	.string "onto the court and face seven elite\l"
	.string "trainers in a row.$"

BattleGarden_EventScript_Guide_Text_2:
# 13 "data/scripts/battle_garden.pory"
	.string "Which level would you like to take on?$"

BattleGarden_EventScript_Guide_Text_3:
# 22 "data/scripts/battle_garden.pory"
	.string "We'll take good care of your Pokémon.\n"
	.string "Here are 15 Park Balls, and you have 400\l"
	.string "steps.$"

BattleGarden_EventScript_Guide_Text_4:
# 23 "data/scripts/battle_garden.pory"
	.string "Park Balls catch far better than Safari\n"
	.string "Balls. Get closer and the catch gets\l"
	.string "surer, but they may run. Happy hunting!$"

BattleGarden_EventScript_GuideCancel_Text_0:
# 35 "data/scripts/battle_garden.pory"
	.string "The garden will be in bloom whenever\n"
	.string "you're ready.$"

BattleGarden_EventScript_FieldSign_Text_0:
# 47 "data/scripts/battle_garden.pory"
	.string "BATTLE GARDEN\n"
	.string "Outer beds: common blooms. Past the\l"
	.string "hedge: rare blooms.$"

BattleGarden_EventScript_Gardener_Text_0:
# 54 "data/scripts/battle_garden.pory"
	.string "You've caught {STR_VAR_1} so far,\n"
	.string "with {STR_VAR_2} Park Balls left. Are\l"
	.string "you finished catching?$"

BattleGarden_EventScript_Gardener_Text_1:
# 58 "data/scripts/battle_garden.pory"
	.string "Take your time. The rarest blooms grow\n"
	.string "past the hedge.$"

BattleGarden_EventScript_RetirePrompt_Text_0:
# 66 "data/scripts/battle_garden.pory"
	.string "Stop catching and head to the court?$"

BattleGarden_EventScript_CatchOver_Text_0:
# 79 "data/scripts/battle_garden.pory"
	.string "Catching's over, and you didn't catch a\n"
	.string "thing... With no team, the garden\l"
	.string "challenge ends here.$"

BattleGarden_EventScript_CatchOver_Text_1:
# 82 "data/scripts/battle_garden.pory"
	.string "Catching's over! You caught\n"
	.string "{STR_VAR_1}. Let's see how they do\l"
	.string "on the court!$"

BattleGarden_EventScript_NextBattle_Text_0:
# 118 "data/scripts/battle_garden.pory"
	.string "The Head Gardener steps onto the\n"
	.string "court!$"

BattleGarden_EventScript_NextBattle_Text_1:
# 120 "data/scripts/battle_garden.pory"
	.string "Set {STR_VAR_2}, battle\n"
	.string "{STR_VAR_1} of 7!$"

BattleGarden_EventScript_NextBattle_Text_2:
# 122 "data/scripts/battle_garden.pory"
	.string "The court is in {STR_VAR_3}.\n"
	.string "In-season types hit harder, and the\l"
	.string "seasons turn every two turns!$"

BattleGarden_EventScript_NextBattle_Text_3:
# 130 "data/scripts/battle_garden.pory"
	.string "Linden: Wild-caught and still standing?\n"
	.string "I've led Rangers in two regions, and\l"
	.string "that's rare.\p"
	.string "Let's see how they do against partners\n"
	.string "I've raised myself!$"

BattleGarden_EventScript_NextBattle_Text_4:
# 146 "data/scripts/battle_garden.pory"
	.string "{STR_VAR_3}$"

BattleGarden_EventScript_NextBattle_Text_5:
# 158 "data/scripts/battle_garden.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleGarden_EventScript_SetOver_Text_0:
# 171 "data/scripts/battle_garden.pory"
	.string "Set cleared! Sets in a row:\n"
	.string "{STR_VAR_1}. Catch a fresh team and\l"
	.string "keep going?$"

BattleGarden_EventScript_SetOver_Text_1:
# 174 "data/scripts/battle_garden.pory"
	.string "Your team goes back to the wild. Here\n"
	.string "are 15 new Park Balls!$"

BattleGarden_EventScript_Lost_Text_0:
# 186 "data/scripts/battle_garden.pory"
	.string "Your garden challenge is over. Sets\n"
	.string "cleared: {STR_VAR_1}.$"
