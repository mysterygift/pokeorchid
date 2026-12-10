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
	closemessage
# 24 "data/scripts/battle_garden.pory"
	callnative RemoveFollowingPokemon
# 25 "data/scripts/battle_garden.pory"
	special SavePlayerParty
# 26 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_StartRun
# 27 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_FIELD, 14, 20
# 28 "data/scripts/battle_garden.pory"
	waitstate
# 29 "data/scripts/battle_garden.pory"
	release
	end

BattleGarden_EventScript_Guide_3:
# 19 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_GuideCancel
	goto BattleGarden_EventScript_Guide_1


BattleGarden_EventScript_GuideCancel::
# 34 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_GuideCancel_Text_0
# 35 "data/scripts/battle_garden.pory"
	release
	end


BattleGarden_EventScript_FieldOnTransition::
# 42 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
	return


BattleGarden_EventScript_FieldSign::
# 46 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_FieldSign_Text_0, MSGBOX_SIGN
	return


BattleGarden_EventScript_Gardener::
# 50 "data/scripts/battle_garden.pory"
	lock
# 51 "data/scripts/battle_garden.pory"
	faceplayer
# 52 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetCatchStatus
# 53 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Gardener_Text_0, MSGBOX_YESNO
# 54 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_Gardener_2
BattleGarden_EventScript_Gardener_1:
# 57 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Gardener_Text_1
# 58 "data/scripts/battle_garden.pory"
	release
	end

BattleGarden_EventScript_Gardener_2:
# 55 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_CatchOver
	goto BattleGarden_EventScript_Gardener_1


BattleGarden_EventScript_RetirePrompt::
# 64 "data/scripts/battle_garden.pory"
	lockall
# 65 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_RetirePrompt_Text_0, MSGBOX_YESNO
# 66 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_RetirePrompt_2
BattleGarden_EventScript_RetirePrompt_1:
# 69 "data/scripts/battle_garden.pory"
	releaseall
	end

BattleGarden_EventScript_RetirePrompt_2:
# 67 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_CatchOver
	goto BattleGarden_EventScript_RetirePrompt_1


BattleGarden_EventScript_CatchOver::
# 75 "data/scripts/battle_garden.pory"
	lockall
# 76 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_EndCatchPhase
# 77 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleGarden_EventScript_CatchOver_2
BattleGarden_EventScript_CatchOver_1:
# 81 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_CatchOver_Text_1
# 82 "data/scripts/battle_garden.pory"
	closemessage
# 83 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 84 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_COURT, 5, 5
# 85 "data/scripts/battle_garden.pory"
	waitstate
# 86 "data/scripts/battle_garden.pory"
	releaseall
	end

BattleGarden_EventScript_CatchOver_2:
# 78 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_CatchOver_Text_0
# 79 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	goto BattleGarden_EventScript_CatchOver_1


# 92 "data/scripts/battle_garden.pory"
BattleGarden_Movement_OpponentIn:
# 93 "data/scripts/battle_garden.pory"
	walk_down
# 93 "data/scripts/battle_garden.pory"
	walk_down
	step_end

# 96 "data/scripts/battle_garden.pory"
BattleGarden_Movement_OpponentOut:
# 97 "data/scripts/battle_garden.pory"
	walk_up
# 97 "data/scripts/battle_garden.pory"
	walk_up
	step_end

BattleGarden_EventScript_CourtOnTransition::
# 101 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 102 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_2
	return


BattleGarden_EventScript_Court::
# 106 "data/scripts/battle_garden.pory"
	lockall
# 107 "data/scripts/battle_garden.pory"
	setvar VAR_TEMP_0, 1
# 108 "data/scripts/battle_garden.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
# 109 "data/scripts/battle_garden.pory"
	waitmovement 0
# 110 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_NextBattle
	return


BattleGarden_EventScript_NextBattle::
# 114 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_PrepareBattle
# 115 "data/scripts/battle_garden.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 116 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_1, TRUE
	goto_if_eq BattleGarden_EventScript_NextBattle_2
# 119 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_1
BattleGarden_EventScript_NextBattle_1:
# 121 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_2
# 122 "data/scripts/battle_garden.pory"
	closemessage
# 123 "data/scripts/battle_garden.pory"
	clearflag FLAG_TEMP_2
# 124 "data/scripts/battle_garden.pory"
	addobject LOCALID_GARDEN_OPPONENT
# 125 "data/scripts/battle_garden.pory"
	applymovement LOCALID_GARDEN_OPPONENT, BattleGarden_Movement_OpponentIn
# 126 "data/scripts/battle_garden.pory"
	waitmovement 0
# 127 "data/scripts/battle_garden.pory"
	setobjectxyperm LOCALID_GARDEN_OPPONENT, 5, 3
# 128 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_1, TRUE
	goto_if_eq BattleGarden_EventScript_NextBattle_6
# 131 "data/scripts/battle_garden.pory"
	tower_getopponentintro 0
# 132 "data/scripts/battle_garden.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
BattleGarden_EventScript_NextBattle_5:
# 134 "data/scripts/battle_garden.pory"
	closemessage
# 135 "data/scripts/battle_garden.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 136 "data/scripts/battle_garden.pory"
	waitstate
# 137 "data/scripts/battle_garden.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 138 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleGarden_EventScript_NextBattle_10
BattleGarden_EventScript_NextBattle_9:
# 141 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_WinBattle
# 142 "data/scripts/battle_garden.pory"
	copyvar VAR_TEMP_2, VAR_RESULT
# 143 "data/scripts/battle_garden.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq BattleGarden_EventScript_NextBattle_13
BattleGarden_EventScript_NextBattle_12:
# 148 "data/scripts/battle_garden.pory"
	applymovement LOCALID_GARDEN_OPPONENT, BattleGarden_Movement_OpponentOut
# 149 "data/scripts/battle_garden.pory"
	waitmovement 0
# 150 "data/scripts/battle_garden.pory"
	removeobject LOCALID_GARDEN_OPPONENT
# 151 "data/scripts/battle_garden.pory"
	setobjectxyperm LOCALID_GARDEN_OPPONENT, 5, 1
# 152 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 153 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_2, 2
	goto_if_eq BattleGarden_EventScript_NextBattle_16
BattleGarden_EventScript_NextBattle_15:
# 162 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_2, 1
	goto_if_eq BattleGarden_EventScript_NextBattle_19
BattleGarden_EventScript_NextBattle_18:
# 165 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_NextBattle
	return

BattleGarden_EventScript_NextBattle_2:
# 117 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_0
	goto BattleGarden_EventScript_NextBattle_1

BattleGarden_EventScript_NextBattle_6:
# 129 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_3
	goto BattleGarden_EventScript_NextBattle_5

BattleGarden_EventScript_NextBattle_10:
# 139 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Lost
	goto BattleGarden_EventScript_NextBattle_9

BattleGarden_EventScript_NextBattle_13:
# 144 "data/scripts/battle_garden.pory"
	playfanfare MUS_LEVEL_UP
# 145 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_4
# 146 "data/scripts/battle_garden.pory"
	waitfanfare
	goto BattleGarden_EventScript_NextBattle_12

BattleGarden_EventScript_NextBattle_16:
# 154 "data/scripts/battle_garden.pory"
	callnative OrchidFacility_BufferStamp
# 155 "data/scripts/battle_garden.pory"
	frontier_givesymbol
# 156 "data/scripts/battle_garden.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 157 "data/scripts/battle_garden.pory"
	message BattleGarden_EventScript_NextBattle_Text_5
# 158 "data/scripts/battle_garden.pory"
	waitmessage
# 159 "data/scripts/battle_garden.pory"
	waitfanfare
# 160 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_SetOver
	goto BattleGarden_EventScript_NextBattle_15

BattleGarden_EventScript_NextBattle_19:
# 163 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_SetOver
	goto BattleGarden_EventScript_NextBattle_18


BattleGarden_EventScript_SetOver::
# 169 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetSets
# 170 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_SetOver_Text_0, MSGBOX_YESNO
# 171 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_SetOver_2
# 180 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	return

BattleGarden_EventScript_SetOver_2:
# 172 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_StartCatchPhase
# 173 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_SetOver_Text_1
# 174 "data/scripts/battle_garden.pory"
	closemessage
# 175 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_FIELD, 14, 20
# 176 "data/scripts/battle_garden.pory"
	waitstate
# 177 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_Lost::
# 184 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetSets
# 185 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Lost_Text_0
# 186 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	return


BattleGarden_EventScript_Leave::
# 190 "data/scripts/battle_garden.pory"
	closemessage
# 191 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_EndRun
# 192 "data/scripts/battle_garden.pory"
	special LoadPlayerParty
# 193 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 194 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY, 5, 7
# 195 "data/scripts/battle_garden.pory"
	waitstate
# 196 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_Guide_Text_0:
# 11 "data/scripts/battle_garden.pory"
	.string "Welcome to the Battle Garden! Here you\n"
	.string "leave your Pokémon with us and catch a\l"
	.string "brand-new team with Safari Balls.$"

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
	.string "Here are 15 Safari Balls. You have 400\l"
	.string "steps. Happy hunting!$"

BattleGarden_EventScript_GuideCancel_Text_0:
# 34 "data/scripts/battle_garden.pory"
	.string "The garden will be in bloom whenever\n"
	.string "you're ready.$"

BattleGarden_EventScript_FieldSign_Text_0:
# 46 "data/scripts/battle_garden.pory"
	.string "BATTLE GARDEN\n"
	.string "Outer beds: common blooms. Past the\l"
	.string "hedge: rare blooms.$"

BattleGarden_EventScript_Gardener_Text_0:
# 53 "data/scripts/battle_garden.pory"
	.string "You've caught {STR_VAR_1} so far,\n"
	.string "with {STR_VAR_2} Safari Balls left.\l"
	.string "Are you finished catching?$"

BattleGarden_EventScript_Gardener_Text_1:
# 57 "data/scripts/battle_garden.pory"
	.string "Take your time. The rarest blooms grow\n"
	.string "past the hedge.$"

BattleGarden_EventScript_RetirePrompt_Text_0:
# 65 "data/scripts/battle_garden.pory"
	.string "Stop catching and head to the court?$"

BattleGarden_EventScript_CatchOver_Text_0:
# 78 "data/scripts/battle_garden.pory"
	.string "Catching's over, and you didn't catch a\n"
	.string "thing... With no team, the garden\l"
	.string "challenge ends here.$"

BattleGarden_EventScript_CatchOver_Text_1:
# 81 "data/scripts/battle_garden.pory"
	.string "Catching's over! You caught\n"
	.string "{STR_VAR_1}. Let's see how they do\l"
	.string "on the court!$"

BattleGarden_EventScript_NextBattle_Text_0:
# 117 "data/scripts/battle_garden.pory"
	.string "The Head Gardener steps onto the\n"
	.string "court!$"

BattleGarden_EventScript_NextBattle_Text_1:
# 119 "data/scripts/battle_garden.pory"
	.string "Set {STR_VAR_2}, battle\n"
	.string "{STR_VAR_1} of 7!$"

BattleGarden_EventScript_NextBattle_Text_2:
# 121 "data/scripts/battle_garden.pory"
	.string "The court is in {STR_VAR_3}.\n"
	.string "In-season types hit harder, and the\l"
	.string "seasons turn every two turns!$"

BattleGarden_EventScript_NextBattle_Text_3:
# 129 "data/scripts/battle_garden.pory"
	.string "Head Gardener: Wild-caught and still\n"
	.string "standing? Then let me show you a team\l"
	.string "that was grown with care!$"

BattleGarden_EventScript_NextBattle_Text_4:
# 145 "data/scripts/battle_garden.pory"
	.string "{STR_VAR_3}$"

BattleGarden_EventScript_NextBattle_Text_5:
# 157 "data/scripts/battle_garden.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleGarden_EventScript_SetOver_Text_0:
# 170 "data/scripts/battle_garden.pory"
	.string "Set cleared! Sets in a row:\n"
	.string "{STR_VAR_1}. Catch a fresh team and\l"
	.string "keep going?$"

BattleGarden_EventScript_SetOver_Text_1:
# 173 "data/scripts/battle_garden.pory"
	.string "Your team goes back to the wild. Here\n"
	.string "are 15 new Safari Balls!$"

BattleGarden_EventScript_Lost_Text_0:
# 185 "data/scripts/battle_garden.pory"
	.string "Your garden challenge is over. Sets\n"
	.string "cleared: {STR_VAR_1}.$"
