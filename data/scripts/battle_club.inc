BattleClub_EventScript_Guide::
# 8 "data/scripts/battle_club.pory"
	lock
# 9 "data/scripts/battle_club.pory"
	faceplayer
# 10 "data/scripts/battle_club.pory"
	setvar VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_ARENA
# 11 "data/scripts/battle_club.pory"
	setvar VAR_FRONTIER_BATTLE_MODE, FRONTIER_MODE_SINGLES
# 12 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_0
# 13 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_1
# 14 "data/scripts/battle_club.pory"
	message BattleClub_EventScript_Guide_Text_2
# 15 "data/scripts/battle_club.pory"
	waitmessage
# 16 "data/scripts/battle_club.pory"
	multichoice 17, 6, MULTI_LEVEL_MODE, FALSE
# 17 "data/scripts/battle_club.pory"
	switch VAR_RESULT
# 18 "data/scripts/battle_club.pory"
	case FRONTIER_LVL_TENT, BattleClub_EventScript_Guide_3
# 19 "data/scripts/battle_club.pory"
	case MULTI_B_PRESSED, BattleClub_EventScript_Guide_3
BattleClub_EventScript_Guide_1:
# 22 "data/scripts/battle_club.pory"
	frontier_checkineligible
# 23 "data/scripts/battle_club.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq BattleClub_EventScript_Guide_5
BattleClub_EventScript_Guide_4:
# 27 "data/scripts/battle_club.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, VAR_RESULT
# 28 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_4
# 29 "data/scripts/battle_club.pory"
	fadescreen FADE_TO_BLACK
# 30 "data/scripts/battle_club.pory"
	callnative RemoveFollowingPokemon
# 31 "data/scripts/battle_club.pory"
	call BattleFrontier_EventScript_GetLvlMode
# 32 "data/scripts/battle_club.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 33 "data/scripts/battle_club.pory"
	setvar VAR_0x8005, FRONTIER_PARTY_SIZE
# 34 "data/scripts/battle_club.pory"
	special ChoosePartyForBattleFrontier
# 35 "data/scripts/battle_club.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleClub_EventScript_Guide_8
BattleClub_EventScript_Guide_7:
# 38 "data/scripts/battle_club.pory"
	frontier_set FRONTIER_DATA_SELECTED_MON_ORDER
# 39 "data/scripts/battle_club.pory"
	special SavePlayerParty
# 40 "data/scripts/battle_club.pory"
	setvar VAR_0x8004, FRONTIER_UTIL_FUNC_SET_PARTY_ORDER
# 41 "data/scripts/battle_club.pory"
	setvar VAR_0x8005, FRONTIER_PARTY_SIZE
# 42 "data/scripts/battle_club.pory"
	special CallFrontierUtilFunc
# 43 "data/scripts/battle_club.pory"
	callnative OrchidClub_StartRun
# 44 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_5
# 45 "data/scripts/battle_club.pory"
	closemessage
# 46 "data/scripts/battle_club.pory"
	warp MAP_BATTLE_CLUB_FLOOR, 6, 6
# 47 "data/scripts/battle_club.pory"
	waitstate
# 48 "data/scripts/battle_club.pory"
	release
	end

BattleClub_EventScript_Guide_3:
# 20 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_GuideCancel
	goto BattleClub_EventScript_Guide_1

BattleClub_EventScript_Guide_5:
# 24 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_3
# 25 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_GuideCancel
	goto BattleClub_EventScript_Guide_4

BattleClub_EventScript_Guide_8:
# 36 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_GuideCancel
	goto BattleClub_EventScript_Guide_7


BattleClub_EventScript_GuideCancel::
# 53 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_GuideCancel_Text_0
# 54 "data/scripts/battle_club.pory"
	release
	end


# 60 "data/scripts/battle_club.pory"
BattleClub_Movement_OpponentIn:
# 61 "data/scripts/battle_club.pory"
	walk_left
# 61 "data/scripts/battle_club.pory"
	walk_left
# 61 "data/scripts/battle_club.pory"
	walk_left
# 61 "data/scripts/battle_club.pory"
	walk_left
# 61 "data/scripts/battle_club.pory"
	walk_left
# 61 "data/scripts/battle_club.pory"
	walk_left
	step_end

# 64 "data/scripts/battle_club.pory"
BattleClub_Movement_OpponentOut:
# 65 "data/scripts/battle_club.pory"
	walk_right
# 65 "data/scripts/battle_club.pory"
	walk_right
# 65 "data/scripts/battle_club.pory"
	walk_right
# 65 "data/scripts/battle_club.pory"
	walk_right
# 65 "data/scripts/battle_club.pory"
	walk_right
# 65 "data/scripts/battle_club.pory"
	walk_right
	step_end

# 68 "data/scripts/battle_club.pory"
BattleClub_Movement_DjScratch:
# 69 "data/scripts/battle_club.pory"
	walk_in_place_faster_left
# 70 "data/scripts/battle_club.pory"
	walk_in_place_faster_right
# 71 "data/scripts/battle_club.pory"
	walk_in_place_faster_left
# 72 "data/scripts/battle_club.pory"
	walk_in_place_faster_right
# 73 "data/scripts/battle_club.pory"
	face_down
	step_end

BattleClub_EventScript_FloorOnTransition::
# 77 "data/scripts/battle_club.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 78 "data/scripts/battle_club.pory"
	setflag FLAG_TEMP_2
	return


BattleClub_EventScript_Night::
# 82 "data/scripts/battle_club.pory"
	lockall
# 83 "data/scripts/battle_club.pory"
	setvar VAR_TEMP_0, 1
# 84 "data/scripts/battle_club.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
# 85 "data/scripts/battle_club.pory"
	waitmovement 0
# 86 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Night_Text_0
# 87 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NextBattle
	return


BattleClub_EventScript_NextBattle::
# 91 "data/scripts/battle_club.pory"
	callnative OrchidClub_PrepareBattle
# 92 "data/scripts/battle_club.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 93 "data/scripts/battle_club.pory"
	compare VAR_TEMP_1, TRUE
	goto_if_eq BattleClub_EventScript_NextBattle_2
# 96 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_1
BattleClub_EventScript_NextBattle_1:
# 98 "data/scripts/battle_club.pory"
	callnative OrchidClub_SpinVibe
# 99 "data/scripts/battle_club.pory"
	applymovement LOCALID_CLUB_DJ, BattleClub_Movement_DjScratch
# 100 "data/scripts/battle_club.pory"
	waitmovement 0
# 101 "data/scripts/battle_club.pory"
	playse SE_APPLAUSE
# 102 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_2
# 103 "data/scripts/battle_club.pory"
	msgbox gStringVar2, MSGBOX_DEFAULT
# 104 "data/scripts/battle_club.pory"
	closemessage
# 105 "data/scripts/battle_club.pory"
	clearflag FLAG_TEMP_2
# 106 "data/scripts/battle_club.pory"
	addobject LOCALID_CLUB_OPPONENT
# 107 "data/scripts/battle_club.pory"
	applymovement LOCALID_CLUB_OPPONENT, BattleClub_Movement_OpponentIn
# 108 "data/scripts/battle_club.pory"
	waitmovement 0
# 109 "data/scripts/battle_club.pory"
	setobjectxyperm LOCALID_CLUB_OPPONENT, 9, 6
# 110 "data/scripts/battle_club.pory"
	compare VAR_TEMP_1, TRUE
	goto_if_eq BattleClub_EventScript_NextBattle_6
# 113 "data/scripts/battle_club.pory"
	tower_getopponentintro 0
# 114 "data/scripts/battle_club.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
BattleClub_EventScript_NextBattle_5:
# 116 "data/scripts/battle_club.pory"
	closemessage
# 117 "data/scripts/battle_club.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 118 "data/scripts/battle_club.pory"
	waitstate
# 119 "data/scripts/battle_club.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 120 "data/scripts/battle_club.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleClub_EventScript_NextBattle_10
BattleClub_EventScript_NextBattle_9:
# 123 "data/scripts/battle_club.pory"
	callnative OrchidClub_WinBattle
# 124 "data/scripts/battle_club.pory"
	copyvar VAR_TEMP_2, VAR_RESULT
# 125 "data/scripts/battle_club.pory"
	applymovement LOCALID_CLUB_OPPONENT, BattleClub_Movement_OpponentOut
# 126 "data/scripts/battle_club.pory"
	waitmovement 0
# 127 "data/scripts/battle_club.pory"
	removeobject LOCALID_CLUB_OPPONENT
# 128 "data/scripts/battle_club.pory"
	setobjectxyperm LOCALID_CLUB_OPPONENT, 15, 6
# 129 "data/scripts/battle_club.pory"
	special HealPlayerParty
# 130 "data/scripts/battle_club.pory"
	compare VAR_TEMP_2, 2
	goto_if_eq BattleClub_EventScript_NextBattle_13
BattleClub_EventScript_NextBattle_12:
# 139 "data/scripts/battle_club.pory"
	compare VAR_TEMP_2, 1
	goto_if_eq BattleClub_EventScript_NextBattle_16
BattleClub_EventScript_NextBattle_15:
# 142 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NextBattle
	return

BattleClub_EventScript_NextBattle_2:
# 94 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_0
	goto BattleClub_EventScript_NextBattle_1

BattleClub_EventScript_NextBattle_6:
# 111 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_3
	goto BattleClub_EventScript_NextBattle_5

BattleClub_EventScript_NextBattle_10:
# 121 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_Lost
	goto BattleClub_EventScript_NextBattle_9

BattleClub_EventScript_NextBattle_13:
# 131 "data/scripts/battle_club.pory"
	callnative OrchidFacility_BufferStamp
# 132 "data/scripts/battle_club.pory"
	frontier_givesymbol
# 133 "data/scripts/battle_club.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 134 "data/scripts/battle_club.pory"
	message BattleClub_EventScript_NextBattle_Text_4
# 135 "data/scripts/battle_club.pory"
	waitmessage
# 136 "data/scripts/battle_club.pory"
	waitfanfare
# 137 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NightOver
	goto BattleClub_EventScript_NextBattle_12

BattleClub_EventScript_NextBattle_16:
# 140 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NightOver
	goto BattleClub_EventScript_NextBattle_15


BattleClub_EventScript_NightOver::
# 146 "data/scripts/battle_club.pory"
	callnative OrchidClub_GetStreak
# 147 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NightOver_Text_0, MSGBOX_YESNO
# 148 "data/scripts/battle_club.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleClub_EventScript_NightOver_2
BattleClub_EventScript_NightOver_1:
# 152 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_Leave
	return

BattleClub_EventScript_NightOver_2:
# 149 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NightOver_Text_1
# 150 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NextBattle
	goto BattleClub_EventScript_NightOver_1


BattleClub_EventScript_Lost::
# 156 "data/scripts/battle_club.pory"
	callnative OrchidClub_GetStreak
# 157 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Lost_Text_0
# 158 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_Leave
	return


BattleClub_EventScript_Leave::
# 162 "data/scripts/battle_club.pory"
	closemessage
# 163 "data/scripts/battle_club.pory"
	special LoadPlayerParty
# 164 "data/scripts/battle_club.pory"
	special HealPlayerParty
# 165 "data/scripts/battle_club.pory"
	callnative OrchidClub_EndRun
# 166 "data/scripts/battle_club.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY, 7, 9
# 167 "data/scripts/battle_club.pory"
	waitstate
# 168 "data/scripts/battle_club.pory"
	releaseall
	end


BattleClub_EventScript_Guide_Text_0:
# 12 "data/scripts/battle_club.pory"
	.string "Welcome to the Battle Club! Bring three\n"
	.string "Pokémon and battle seven trainers a\l"
	.string "night, from nine till three.$"

BattleClub_EventScript_Guide_Text_1:
# 13 "data/scripts/battle_club.pory"
	.string "Before every battle our DJ spins a\n"
	.string "track that shakes up the floor. The\l"
	.string "later it gets, the wilder the music!$"

BattleClub_EventScript_Guide_Text_2:
# 14 "data/scripts/battle_club.pory"
	.string "Which level would you like to dance at?$"

BattleClub_EventScript_Guide_Text_3:
# 24 "data/scripts/battle_club.pory"
	.string "You need three different Pokémon that\n"
	.string "are allowed in the Club, holding\l"
	.string "different items.$"

BattleClub_EventScript_Guide_Text_4:
# 28 "data/scripts/battle_club.pory"
	.string "Please choose the three Pokémon that\n"
	.string "will battle with you tonight.$"

BattleClub_EventScript_Guide_Text_5:
# 44 "data/scripts/battle_club.pory"
	.string "The doors are open. Enjoy your night!$"

BattleClub_EventScript_GuideCancel_Text_0:
# 53 "data/scripts/battle_club.pory"
	.string "Come back when you're ready to dance.$"

BattleClub_EventScript_Night_Text_0:
# 86 "data/scripts/battle_club.pory"
	.string "DJ: Welcome to the floor! Seven battles\n"
	.string "tonight, and every track changes the\l"
	.string "game. Let's go!$"

BattleClub_EventScript_NextBattle_Text_0:
# 94 "data/scripts/battle_club.pory"
	.string "DJ: It's {STR_VAR_1}! Make some\n"
	.string "noise for tonight's Headliner!$"

BattleClub_EventScript_NextBattle_Text_1:
# 96 "data/scripts/battle_club.pory"
	.string "DJ: It's {STR_VAR_1}! Battle\n"
	.string "{STR_VAR_2} of the night!$"

BattleClub_EventScript_NextBattle_Text_2:
# 102 "data/scripts/battle_club.pory"
	.string "Now spinning: {STR_VAR_3}!$"

BattleClub_EventScript_NextBattle_Text_3:
# 111 "data/scripts/battle_club.pory"
	.string "Headliner: You've lasted this long?\n"
	.string "Then let's see if you can keep up with\l"
	.string "the main act!$"

BattleClub_EventScript_NextBattle_Text_4:
# 134 "data/scripts/battle_club.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleClub_EventScript_NightOver_Text_0:
# 147 "data/scripts/battle_club.pory"
	.string "DJ: That's last call! Wins in a row:\n"
	.string "{STR_VAR_1}. We open again tomorrow\l"
	.string "night. Keep dancing?$"

BattleClub_EventScript_NightOver_Text_1:
# 149 "data/scripts/battle_club.pory"
	.string "DJ: The sun comes up, the sun goes\n"
	.string "down, and the doors open again. Welcome\l"
	.string "back!$"

BattleClub_EventScript_Lost_Text_0:
# 157 "data/scripts/battle_club.pory"
	.string "DJ: That's the end of your night! Wins\n"
	.string "in a row: {STR_VAR_1}. Come back and\l"
	.string "dance again soon!$"
