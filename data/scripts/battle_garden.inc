BattleGarden_EventScript_Guide::
# 9 "data/scripts/battle_garden.pory"
	lock
# 10 "data/scripts/battle_garden.pory"
	faceplayer
# 11 "data/scripts/battle_garden.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_PIKE
# 12 "data/scripts/battle_garden.pory"
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES
# 13 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Guide_Text_0
# 14 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Guide_Text_1
# 15 "data/scripts/battle_garden.pory"
	message BattleGarden_EventScript_Guide_Text_2
# 16 "data/scripts/battle_garden.pory"
	waitmessage
# 17 "data/scripts/battle_garden.pory"
	multichoice 17, 6, MULTI_LEVEL_MODE, FALSE
# 18 "data/scripts/battle_garden.pory"
	switch VAR_RESULT
# 19 "data/scripts/battle_garden.pory"
	case FRONTIER_LVL_TENT, BattleGarden_EventScript_Guide_3
# 20 "data/scripts/battle_garden.pory"
	case MULTI_B_PRESSED, BattleGarden_EventScript_Guide_3
BattleGarden_EventScript_Guide_1:
# 23 "data/scripts/battle_garden.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, VAR_RESULT
# 24 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Guide_Text_3
# 25 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Guide_Text_4
# 26 "data/scripts/battle_garden.pory"
	closemessage
# 27 "data/scripts/battle_garden.pory"
	callnative RemoveFollowingPokemon
# 28 "data/scripts/battle_garden.pory"
	special SavePlayerParty
# 29 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_StartRun
# 30 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_MEADOW, 12, 20
# 31 "data/scripts/battle_garden.pory"
	waitstate
# 32 "data/scripts/battle_garden.pory"
	release
	end

BattleGarden_EventScript_Guide_3:
# 21 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_GuideCancel
	goto BattleGarden_EventScript_Guide_1


BattleGarden_EventScript_GuideCancel::
# 37 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_GuideCancel_Text_0
# 38 "data/scripts/battle_garden.pory"
	release
	end


BattleGarden_EventScript_GardenOnTransition::
# 45 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
	return


BattleGarden_EventScript_GardenSign::
# 49 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_GardenSign_Text_0, MSGBOX_SIGN
	return


BattleGarden_EventScript_Gardener::
# 53 "data/scripts/battle_garden.pory"
	lock
# 54 "data/scripts/battle_garden.pory"
	faceplayer
# 55 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetCatchStatus
# 56 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Gardener_Text_0, MSGBOX_YESNO
# 57 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_Gardener_2
BattleGarden_EventScript_Gardener_1:
# 60 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Gardener_Text_1
# 61 "data/scripts/battle_garden.pory"
	release
	end

BattleGarden_EventScript_Gardener_2:
# 58 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_CatchOver
	goto BattleGarden_EventScript_Gardener_1


# 65 "data/scripts/battle_garden.pory"
BattleGarden_Movement_StepUp:
# 66 "data/scripts/battle_garden.pory"
	walk_up
	step_end

# 69 "data/scripts/battle_garden.pory"
BattleGarden_Movement_StepDown:
# 70 "data/scripts/battle_garden.pory"
	walk_down
	step_end

BattleGarden_EventScript_BackToHall::
# 75 "data/scripts/battle_garden.pory"
	lockall
# 76 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_BackToHall_Text_0, MSGBOX_YESNO
# 77 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_BackToHall_2
BattleGarden_EventScript_BackToHall_1:
# 80 "data/scripts/battle_garden.pory"
	closemessage
# 81 "data/scripts/battle_garden.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleGarden_Movement_StepUp
# 82 "data/scripts/battle_garden.pory"
	waitmovement 0
# 83 "data/scripts/battle_garden.pory"
	releaseall
	end

BattleGarden_EventScript_BackToHall_2:
# 78 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	goto BattleGarden_EventScript_BackToHall_1


BattleGarden_EventScript_ToPavilion::
# 89 "data/scripts/battle_garden.pory"
	lockall
# 90 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_ToPavilion_Text_0, MSGBOX_YESNO
# 91 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_ToPavilion_2
BattleGarden_EventScript_ToPavilion_1:
# 94 "data/scripts/battle_garden.pory"
	closemessage
# 95 "data/scripts/battle_garden.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleGarden_Movement_StepDown
# 96 "data/scripts/battle_garden.pory"
	waitmovement 0
# 97 "data/scripts/battle_garden.pory"
	releaseall
	end

BattleGarden_EventScript_ToPavilion_2:
# 92 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_CatchOver
	goto BattleGarden_EventScript_ToPavilion_1


BattleGarden_EventScript_RetirePrompt::
# 103 "data/scripts/battle_garden.pory"
	lockall
# 104 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_RetirePrompt_Text_0, MSGBOX_YESNO
# 105 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_RetirePrompt_2
BattleGarden_EventScript_RetirePrompt_1:
# 108 "data/scripts/battle_garden.pory"
	releaseall
	end

BattleGarden_EventScript_RetirePrompt_2:
# 106 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_CatchOver
	goto BattleGarden_EventScript_RetirePrompt_1


BattleGarden_EventScript_CatchOver::
# 114 "data/scripts/battle_garden.pory"
	lockall
# 115 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_EndCatchPhase
# 116 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleGarden_EventScript_CatchOver_2
BattleGarden_EventScript_CatchOver_1:
# 120 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_CatchOver_Text_1
# 121 "data/scripts/battle_garden.pory"
	closemessage
# 122 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 123 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_PAVILION, 12, 12
# 124 "data/scripts/battle_garden.pory"
	waitstate
# 125 "data/scripts/battle_garden.pory"
	releaseall
	end

BattleGarden_EventScript_CatchOver_2:
# 117 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_CatchOver_Text_0
# 118 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	goto BattleGarden_EventScript_CatchOver_1


# 131 "data/scripts/battle_garden.pory"
BattleGarden_Movement_OpponentIn:
# 132 "data/scripts/battle_garden.pory"
	walk_down
# 132 "data/scripts/battle_garden.pory"
	walk_down
	step_end

# 135 "data/scripts/battle_garden.pory"
BattleGarden_Movement_OpponentOut:
# 136 "data/scripts/battle_garden.pory"
	walk_up
# 136 "data/scripts/battle_garden.pory"
	walk_up
	step_end

BattleGarden_EventScript_PavilionOnTransition::
# 140 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 141 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_2
	return


BattleGarden_EventScript_GardensShut::
# 145 "data/scripts/battle_garden.pory"
	lockall
# 146 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_GardensShut_Text_0
# 147 "data/scripts/battle_garden.pory"
	closemessage
# 148 "data/scripts/battle_garden.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleGarden_Movement_StepUp
# 149 "data/scripts/battle_garden.pory"
	waitmovement 0
# 150 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_Pavilion::
# 155 "data/scripts/battle_garden.pory"
	lockall
# 156 "data/scripts/battle_garden.pory"
	setvar VAR_TEMP_0, 1
# 157 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetBattleInSet
# 158 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, 6
	goto_if_ge BattleGarden_EventScript_Pavilion_2
# 162 "data/scripts/battle_garden.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
# 163 "data/scripts/battle_garden.pory"
	waitmovement 0
# 164 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_NextBattle
	return

BattleGarden_EventScript_Pavilion_2:
# 159 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_NextBattle::
# 168 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_PrepareBattle
# 169 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_0
# 170 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_1
# 171 "data/scripts/battle_garden.pory"
	closemessage
# 172 "data/scripts/battle_garden.pory"
	clearflag FLAG_TEMP_2
# 173 "data/scripts/battle_garden.pory"
	addobject LOCALID_GARDEN_OPPONENT
# 174 "data/scripts/battle_garden.pory"
	applymovement LOCALID_GARDEN_OPPONENT, BattleGarden_Movement_OpponentIn
# 175 "data/scripts/battle_garden.pory"
	waitmovement 0
# 176 "data/scripts/battle_garden.pory"
	setobjectxyperm LOCALID_GARDEN_OPPONENT, 12, 10
# 177 "data/scripts/battle_garden.pory"
	tower_getopponentintro 0
# 178 "data/scripts/battle_garden.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
# 179 "data/scripts/battle_garden.pory"
	closemessage
# 180 "data/scripts/battle_garden.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 181 "data/scripts/battle_garden.pory"
	waitstate
# 182 "data/scripts/battle_garden.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 183 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleGarden_EventScript_NextBattle_2
BattleGarden_EventScript_NextBattle_1:
# 186 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_WinBattle
# 187 "data/scripts/battle_garden.pory"
	call BattleGarden_EventScript_Bloomed
# 188 "data/scripts/battle_garden.pory"
	applymovement LOCALID_GARDEN_OPPONENT, BattleGarden_Movement_OpponentOut
# 189 "data/scripts/battle_garden.pory"
	waitmovement 0
# 190 "data/scripts/battle_garden.pory"
	removeobject LOCALID_GARDEN_OPPONENT
# 191 "data/scripts/battle_garden.pory"
	setobjectxyperm LOCALID_GARDEN_OPPONENT, 12, 8
# 192 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 193 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetBattleInSet
# 194 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, 6
	goto_if_ge BattleGarden_EventScript_NextBattle_5
# 200 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_NextBattle
	return

BattleGarden_EventScript_NextBattle_2:
# 184 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Lost
	goto BattleGarden_EventScript_NextBattle_1

BattleGarden_EventScript_NextBattle_5:
# 195 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_NextBattle_Text_2
# 196 "data/scripts/battle_garden.pory"
	closemessage
# 197 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_Bloomed::
# 204 "data/scripts/battle_garden.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq BattleGarden_EventScript_Bloomed_2
BattleGarden_EventScript_Bloomed_1:
	return

BattleGarden_EventScript_Bloomed_2:
# 205 "data/scripts/battle_garden.pory"
	playfanfare MUS_LEVEL_UP
# 206 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Bloomed_Text_0
# 207 "data/scripts/battle_garden.pory"
	waitfanfare
	goto BattleGarden_EventScript_Bloomed_1


BattleGarden_EventScript_GlasshouseOnTransition::
# 215 "data/scripts/battle_garden.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 216 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_PrepareBattle
	return


BattleGarden_EventScript_Glasshouse::
# 220 "data/scripts/battle_garden.pory"
	lock
# 221 "data/scripts/battle_garden.pory"
	faceplayer
# 222 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_PrepareBattle
# 223 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleGarden_EventScript_Glasshouse_2
# 226 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Glasshouse_Text_1
# 227 "data/scripts/battle_garden.pory"
	tower_getopponentintro 0
# 228 "data/scripts/battle_garden.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
BattleGarden_EventScript_Glasshouse_1:
# 230 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Glasshouse_Text_2
# 231 "data/scripts/battle_garden.pory"
	closemessage
# 232 "data/scripts/battle_garden.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 233 "data/scripts/battle_garden.pory"
	waitstate
# 234 "data/scripts/battle_garden.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 235 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleGarden_EventScript_Glasshouse_6
BattleGarden_EventScript_Glasshouse_5:
# 238 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_WinBattle
# 239 "data/scripts/battle_garden.pory"
	copyvar VAR_TEMP_2, VAR_RESULT
# 240 "data/scripts/battle_garden.pory"
	call BattleGarden_EventScript_Bloomed
# 241 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 242 "data/scripts/battle_garden.pory"
	compare VAR_TEMP_2, 2
	goto_if_eq BattleGarden_EventScript_Glasshouse_9
BattleGarden_EventScript_Glasshouse_8:
# 250 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_SetOver
	return

BattleGarden_EventScript_Glasshouse_2:
# 224 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Glasshouse_Text_0
	goto BattleGarden_EventScript_Glasshouse_1

BattleGarden_EventScript_Glasshouse_6:
# 236 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Lost
	goto BattleGarden_EventScript_Glasshouse_5

BattleGarden_EventScript_Glasshouse_9:
# 243 "data/scripts/battle_garden.pory"
	callnative OrchidFacility_BufferStamp
# 244 "data/scripts/battle_garden.pory"
	frontier_givesymbol
# 245 "data/scripts/battle_garden.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 246 "data/scripts/battle_garden.pory"
	message BattleGarden_EventScript_Glasshouse_Text_3
# 247 "data/scripts/battle_garden.pory"
	waitmessage
# 248 "data/scripts/battle_garden.pory"
	waitfanfare
	goto BattleGarden_EventScript_Glasshouse_8


BattleGarden_EventScript_SetOver::
# 254 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetSets
# 255 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_SetOver_Text_0, MSGBOX_YESNO
# 256 "data/scripts/battle_garden.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleGarden_EventScript_SetOver_2
# 265 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	return

BattleGarden_EventScript_SetOver_2:
# 257 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_StartCatchPhase
# 258 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_SetOver_Text_1
# 259 "data/scripts/battle_garden.pory"
	closemessage
# 260 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_GARDEN_MEADOW, 12, 20
# 261 "data/scripts/battle_garden.pory"
	waitstate
# 262 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_Lost::
# 269 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_GetSets
# 270 "data/scripts/battle_garden.pory"
	msgbox BattleGarden_EventScript_Lost_Text_0
# 271 "data/scripts/battle_garden.pory"
	goto BattleGarden_EventScript_Leave
	return


BattleGarden_EventScript_Leave::
# 275 "data/scripts/battle_garden.pory"
	closemessage
# 276 "data/scripts/battle_garden.pory"
	callnative OrchidGarden_EndRun
# 277 "data/scripts/battle_garden.pory"
	special LoadPlayerParty
# 278 "data/scripts/battle_garden.pory"
	special HealPlayerParty
# 279 "data/scripts/battle_garden.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY, 5, 7
# 280 "data/scripts/battle_garden.pory"
	waitstate
# 281 "data/scripts/battle_garden.pory"
	releaseall
	end


BattleGarden_EventScript_Guide_Text_0:
# 13 "data/scripts/battle_garden.pory"
	.string "Welcome to the Battle Garden! Here you\n"
	.string "leave your Pokémon with us and catch a\l"
	.string "brand-new team with Park Balls.$"

BattleGarden_EventScript_Guide_Text_1:
# 14 "data/scripts/battle_garden.pory"
	.string "Walk on through our gardens and catch\n"
	.string "as you go. Then take whatever you\l"
	.string "caught to the pavilion and face seven\l"
	.string "elite trainers in a row.$"

BattleGarden_EventScript_Guide_Text_2:
# 15 "data/scripts/battle_garden.pory"
	.string "Which level would you like to take on?$"

BattleGarden_EventScript_Guide_Text_3:
# 24 "data/scripts/battle_garden.pory"
	.string "We'll take good care of your Pokémon.\n"
	.string "Here are 15 Park Balls, and you have 400\l"
	.string "steps.$"

BattleGarden_EventScript_Guide_Text_4:
# 25 "data/scripts/battle_garden.pory"
	.string "Park Balls catch far better than Safari\n"
	.string "Balls. Get closer and the catch gets\l"
	.string "surer, but they may run. Happy hunting!$"

BattleGarden_EventScript_GuideCancel_Text_0:
# 37 "data/scripts/battle_garden.pory"
	.string "The garden will be in bloom whenever\n"
	.string "you're ready.$"

BattleGarden_EventScript_GardenSign_Text_0:
# 49 "data/scripts/battle_garden.pory"
	.string "BATTLE GARDEN\n"
	.string "The rarer blooms grow farther in.$"

BattleGarden_EventScript_Gardener_Text_0:
# 56 "data/scripts/battle_garden.pory"
	.string "You've caught {STR_VAR_1} so far,\n"
	.string "with {STR_VAR_2} Park Balls left. Are\l"
	.string "you finished catching?$"

BattleGarden_EventScript_Gardener_Text_1:
# 60 "data/scripts/battle_garden.pory"
	.string "Take your time. The rarest blooms grow\n"
	.string "in the gardens farther in.$"

BattleGarden_EventScript_BackToHall_Text_0:
# 76 "data/scripts/battle_garden.pory"
	.string "Head back to the hall? That ends your\n"
	.string "challenge.$"

BattleGarden_EventScript_ToPavilion_Text_0:
# 90 "data/scripts/battle_garden.pory"
	.string "The pavilion's through here. Once you go\n"
	.string "through, catching's over. Go on?$"

BattleGarden_EventScript_RetirePrompt_Text_0:
# 104 "data/scripts/battle_garden.pory"
	.string "Stop catching and head to the pavilion?$"

BattleGarden_EventScript_CatchOver_Text_0:
# 117 "data/scripts/battle_garden.pory"
	.string "Catching's over, and you didn't catch a\n"
	.string "thing... With no team, the garden\l"
	.string "challenge ends here.$"

BattleGarden_EventScript_CatchOver_Text_1:
# 120 "data/scripts/battle_garden.pory"
	.string "Catching's over! You caught\n"
	.string "{STR_VAR_1}. Let's see how they do\l"
	.string "at the pavilion!$"

BattleGarden_EventScript_GardensShut_Text_0:
# 146 "data/scripts/battle_garden.pory"
	.string "The gardens behind are closed now. The\n"
	.string "glasshouse is the other way.$"

BattleGarden_EventScript_NextBattle_Text_0:
# 169 "data/scripts/battle_garden.pory"
	.string "Set {STR_VAR_2}, battle\n"
	.string "{STR_VAR_1} of 7!$"

BattleGarden_EventScript_NextBattle_Text_1:
# 170 "data/scripts/battle_garden.pory"
	.string "The garden is in {STR_VAR_3}.\n"
	.string "In-season types hit harder, and the\l"
	.string "seasons turn every two turns!$"

BattleGarden_EventScript_NextBattle_Text_2:
# 195 "data/scripts/battle_garden.pory"
	.string "Six wins! The last battle of the set is\n"
	.string "waiting in the glasshouse.$"

BattleGarden_EventScript_Bloomed_Text_0:
# 206 "data/scripts/battle_garden.pory"
	.string "{STR_VAR_3}$"

BattleGarden_EventScript_Glasshouse_Text_0:
# 224 "data/scripts/battle_garden.pory"
	.string "Linden: Wild-caught and still standing?\n"
	.string "I've led Rangers in two regions, and\l"
	.string "that's rare.\p"
	.string "Let's see how they do against partners\n"
	.string "I've raised myself!$"

BattleGarden_EventScript_Glasshouse_Text_1:
# 226 "data/scripts/battle_garden.pory"
	.string "Set {STR_VAR_2}, battle 7 of 7!$"

BattleGarden_EventScript_Glasshouse_Text_2:
# 230 "data/scripts/battle_garden.pory"
	.string "The glasshouse is in {STR_VAR_3}.\n"
	.string "In-season types hit harder, and the\l"
	.string "seasons turn every two turns!$"

BattleGarden_EventScript_Glasshouse_Text_3:
# 246 "data/scripts/battle_garden.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleGarden_EventScript_SetOver_Text_0:
# 255 "data/scripts/battle_garden.pory"
	.string "Set cleared! Sets in a row:\n"
	.string "{STR_VAR_1}. Catch a fresh team and\l"
	.string "keep going?$"

BattleGarden_EventScript_SetOver_Text_1:
# 258 "data/scripts/battle_garden.pory"
	.string "Your team goes back to the wild. Here\n"
	.string "are 15 new Park Balls!$"

BattleGarden_EventScript_Lost_Text_0:
# 270 "data/scripts/battle_garden.pory"
	.string "Your garden challenge is over. Sets\n"
	.string "cleared: {STR_VAR_1}.$"
