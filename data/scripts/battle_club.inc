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
	msgbox BattleClub_EventScript_Guide_Text_2
# 15 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_3
# 16 "data/scripts/battle_club.pory"
	message BattleClub_EventScript_Guide_Text_4
# 17 "data/scripts/battle_club.pory"
	waitmessage
# 18 "data/scripts/battle_club.pory"
	multichoice 17, 6, MULTI_LEVEL_MODE, FALSE
# 19 "data/scripts/battle_club.pory"
	switch VAR_RESULT
# 20 "data/scripts/battle_club.pory"
	case FRONTIER_LVL_TENT, BattleClub_EventScript_Guide_3
# 21 "data/scripts/battle_club.pory"
	case MULTI_B_PRESSED, BattleClub_EventScript_Guide_3
BattleClub_EventScript_Guide_1:
# 24 "data/scripts/battle_club.pory"
	frontier_checkineligible
# 25 "data/scripts/battle_club.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq BattleClub_EventScript_Guide_5
BattleClub_EventScript_Guide_4:
# 29 "data/scripts/battle_club.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, VAR_RESULT
# 30 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_6
# 31 "data/scripts/battle_club.pory"
	fadescreen FADE_TO_BLACK
# 32 "data/scripts/battle_club.pory"
	callnative RemoveFollowingPokemon
# 33 "data/scripts/battle_club.pory"
	call BattleFrontier_EventScript_GetLvlMode
# 34 "data/scripts/battle_club.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 35 "data/scripts/battle_club.pory"
	setvar VAR_0x8005, FRONTIER_PARTY_SIZE
# 36 "data/scripts/battle_club.pory"
	special ChoosePartyForBattleFrontier
# 37 "data/scripts/battle_club.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleClub_EventScript_Guide_8
BattleClub_EventScript_Guide_7:
# 40 "data/scripts/battle_club.pory"
	frontier_set FRONTIER_DATA_SELECTED_MON_ORDER
# 41 "data/scripts/battle_club.pory"
	special SavePlayerParty
# 42 "data/scripts/battle_club.pory"
	setvar VAR_0x8004, FRONTIER_UTIL_FUNC_SET_PARTY_ORDER
# 43 "data/scripts/battle_club.pory"
	setvar VAR_0x8005, FRONTIER_PARTY_SIZE
# 44 "data/scripts/battle_club.pory"
	special CallFrontierUtilFunc
# 45 "data/scripts/battle_club.pory"
	callnative OrchidClub_StartRun
# 46 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_7
# 47 "data/scripts/battle_club.pory"
	closemessage
# 48 "data/scripts/battle_club.pory"
	warp MAP_BATTLE_CLUB_FLOOR, 6, 6
# 49 "data/scripts/battle_club.pory"
	waitstate
# 50 "data/scripts/battle_club.pory"
	release
	end

BattleClub_EventScript_Guide_3:
# 22 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_GuideCancel
	goto BattleClub_EventScript_Guide_1

BattleClub_EventScript_Guide_5:
# 26 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Guide_Text_5
# 27 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_GuideCancel
	goto BattleClub_EventScript_Guide_4

BattleClub_EventScript_Guide_8:
# 38 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_GuideCancel
	goto BattleClub_EventScript_Guide_7


BattleClub_EventScript_GuideCancel::
# 55 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_GuideCancel_Text_0
# 56 "data/scripts/battle_club.pory"
	release
	end


# 62 "data/scripts/battle_club.pory"
BattleClub_Movement_OpponentIn:
# 63 "data/scripts/battle_club.pory"
	walk_left
# 63 "data/scripts/battle_club.pory"
	walk_left
# 63 "data/scripts/battle_club.pory"
	walk_left
# 63 "data/scripts/battle_club.pory"
	walk_left
# 63 "data/scripts/battle_club.pory"
	walk_left
# 63 "data/scripts/battle_club.pory"
	walk_left
	step_end

# 66 "data/scripts/battle_club.pory"
BattleClub_Movement_OpponentOut:
# 67 "data/scripts/battle_club.pory"
	walk_right
# 67 "data/scripts/battle_club.pory"
	walk_right
# 67 "data/scripts/battle_club.pory"
	walk_right
# 67 "data/scripts/battle_club.pory"
	walk_right
# 67 "data/scripts/battle_club.pory"
	walk_right
# 67 "data/scripts/battle_club.pory"
	walk_right
	step_end

# 70 "data/scripts/battle_club.pory"
BattleClub_Movement_DjScratch:
# 71 "data/scripts/battle_club.pory"
	walk_in_place_faster_left
# 72 "data/scripts/battle_club.pory"
	walk_in_place_faster_right
# 73 "data/scripts/battle_club.pory"
	walk_in_place_faster_left
# 74 "data/scripts/battle_club.pory"
	walk_in_place_faster_right
# 75 "data/scripts/battle_club.pory"
	face_down
	step_end

BattleClub_EventScript_FloorOnTransition::
# 79 "data/scripts/battle_club.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 80 "data/scripts/battle_club.pory"
	setflag FLAG_TEMP_2
	return


BattleClub_EventScript_Night::
# 84 "data/scripts/battle_club.pory"
	lockall
# 85 "data/scripts/battle_club.pory"
	setvar VAR_TEMP_0, 1
# 86 "data/scripts/battle_club.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
# 87 "data/scripts/battle_club.pory"
	waitmovement 0
# 88 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Night_Text_0
# 89 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NextBattle
	return


BattleClub_EventScript_NextBattle::
# 93 "data/scripts/battle_club.pory"
	callnative OrchidClub_PrepareBattle
# 94 "data/scripts/battle_club.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 95 "data/scripts/battle_club.pory"
	compare VAR_TEMP_1, TRUE
	goto_if_eq BattleClub_EventScript_NextBattle_2
# 98 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_1
BattleClub_EventScript_NextBattle_1:
# 100 "data/scripts/battle_club.pory"
	callnative OrchidClub_SpinVibe
# 101 "data/scripts/battle_club.pory"
	copyvar VAR_TEMP_3, VAR_0x8005
# 102 "data/scripts/battle_club.pory"
	applymovement LOCALID_CLUB_DJ, BattleClub_Movement_DjScratch
# 103 "data/scripts/battle_club.pory"
	waitmovement 0
# 104 "data/scripts/battle_club.pory"
	playse SE_APPLAUSE
# 105 "data/scripts/battle_club.pory"
	compare VAR_TEMP_3, TRUE
	goto_if_eq BattleClub_EventScript_NextBattle_6
# 108 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_3
BattleClub_EventScript_NextBattle_5:
# 110 "data/scripts/battle_club.pory"
	msgbox gStringVar2, MSGBOX_DEFAULT
# 111 "data/scripts/battle_club.pory"
	callnative OrchidClub_BufferTrack
# 112 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_4
# 113 "data/scripts/battle_club.pory"
	closemessage
# 114 "data/scripts/battle_club.pory"
	clearflag FLAG_TEMP_2
# 115 "data/scripts/battle_club.pory"
	addobject LOCALID_CLUB_OPPONENT
# 116 "data/scripts/battle_club.pory"
	applymovement LOCALID_CLUB_OPPONENT, BattleClub_Movement_OpponentIn
# 117 "data/scripts/battle_club.pory"
	waitmovement 0
# 118 "data/scripts/battle_club.pory"
	setobjectxyperm LOCALID_CLUB_OPPONENT, 9, 6
# 119 "data/scripts/battle_club.pory"
	compare VAR_TEMP_1, TRUE
	goto_if_eq BattleClub_EventScript_NextBattle_10
# 122 "data/scripts/battle_club.pory"
	tower_getopponentintro 0
# 123 "data/scripts/battle_club.pory"
	msgbox gStringVar4, MSGBOX_DEFAULT
BattleClub_EventScript_NextBattle_9:
# 125 "data/scripts/battle_club.pory"
	closemessage
# 126 "data/scripts/battle_club.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 127 "data/scripts/battle_club.pory"
	waitstate
# 128 "data/scripts/battle_club.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 129 "data/scripts/battle_club.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleClub_EventScript_NextBattle_14
BattleClub_EventScript_NextBattle_13:
# 132 "data/scripts/battle_club.pory"
	callnative OrchidClub_WinBattle
# 133 "data/scripts/battle_club.pory"
	copyvar VAR_TEMP_2, VAR_RESULT
# 134 "data/scripts/battle_club.pory"
	buffernumberstring STR_VAR_1, VAR_0x8005
# 135 "data/scripts/battle_club.pory"
	compare VAR_0x8005, 6
	goto_if_ge BattleClub_EventScript_NextBattle_17
# 139 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_7
BattleClub_EventScript_NextBattle_16:
# 141 "data/scripts/battle_club.pory"
	applymovement LOCALID_CLUB_OPPONENT, BattleClub_Movement_OpponentOut
# 142 "data/scripts/battle_club.pory"
	waitmovement 0
# 143 "data/scripts/battle_club.pory"
	removeobject LOCALID_CLUB_OPPONENT
# 144 "data/scripts/battle_club.pory"
	setobjectxyperm LOCALID_CLUB_OPPONENT, 15, 6
# 145 "data/scripts/battle_club.pory"
	special HealPlayerParty
# 146 "data/scripts/battle_club.pory"
	compare VAR_TEMP_2, 2
	goto_if_eq BattleClub_EventScript_NextBattle_21
BattleClub_EventScript_NextBattle_20:
# 155 "data/scripts/battle_club.pory"
	compare VAR_TEMP_2, 1
	goto_if_eq BattleClub_EventScript_NextBattle_24
BattleClub_EventScript_NextBattle_23:
# 158 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NextBattle
	return

BattleClub_EventScript_NextBattle_2:
# 96 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_0
	goto BattleClub_EventScript_NextBattle_1

BattleClub_EventScript_NextBattle_6:
# 106 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_2
	goto BattleClub_EventScript_NextBattle_5

BattleClub_EventScript_NextBattle_10:
# 120 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_5
	goto BattleClub_EventScript_NextBattle_9

BattleClub_EventScript_NextBattle_14:
# 130 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_Lost
	goto BattleClub_EventScript_NextBattle_13

BattleClub_EventScript_NextBattle_17:
# 136 "data/scripts/battle_club.pory"
	playse SE_APPLAUSE
# 137 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NextBattle_Text_6
	goto BattleClub_EventScript_NextBattle_16

BattleClub_EventScript_NextBattle_21:
# 147 "data/scripts/battle_club.pory"
	callnative OrchidFacility_BufferStamp
# 148 "data/scripts/battle_club.pory"
	frontier_givesymbol
# 149 "data/scripts/battle_club.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 150 "data/scripts/battle_club.pory"
	message BattleClub_EventScript_NextBattle_Text_8
# 151 "data/scripts/battle_club.pory"
	waitmessage
# 152 "data/scripts/battle_club.pory"
	waitfanfare
# 153 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NightOver
	goto BattleClub_EventScript_NextBattle_20

BattleClub_EventScript_NextBattle_24:
# 156 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NightOver
	goto BattleClub_EventScript_NextBattle_23


BattleClub_EventScript_NightOver::
# 162 "data/scripts/battle_club.pory"
	callnative OrchidClub_GetStreak
# 163 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NightOver_Text_0, MSGBOX_YESNO
# 164 "data/scripts/battle_club.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleClub_EventScript_NightOver_2
BattleClub_EventScript_NightOver_1:
# 168 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_Leave
	return

BattleClub_EventScript_NightOver_2:
# 165 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_NightOver_Text_1
# 166 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_NextBattle
	goto BattleClub_EventScript_NightOver_1


BattleClub_EventScript_Lost::
# 172 "data/scripts/battle_club.pory"
	callnative OrchidClub_GetStreak
# 173 "data/scripts/battle_club.pory"
	msgbox BattleClub_EventScript_Lost_Text_0
# 174 "data/scripts/battle_club.pory"
	goto BattleClub_EventScript_Leave
	return


BattleClub_EventScript_Leave::
# 178 "data/scripts/battle_club.pory"
	closemessage
# 179 "data/scripts/battle_club.pory"
	special LoadPlayerParty
# 180 "data/scripts/battle_club.pory"
	special HealPlayerParty
# 181 "data/scripts/battle_club.pory"
	callnative OrchidClub_EndRun
# 182 "data/scripts/battle_club.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY, 7, 9
# 183 "data/scripts/battle_club.pory"
	waitstate
# 184 "data/scripts/battle_club.pory"
	releaseall
	end


BattleClub_EventScript_Guide_Text_0:
# 12 "data/scripts/battle_club.pory"
	.string "Welcome to the Battle Club! Bring three\n"
	.string "Pokémon and battle seven trainers a\l"
	.string "night, from nine till three.$"

BattleClub_EventScript_Guide_Text_1:
# 13 "data/scripts/battle_club.pory"
	.string "Only music Pokémon get in: singers,\n"
	.string "dancers and anything with a voice.\l"
	.string "Nobody here is Soundproof!$"

BattleClub_EventScript_Guide_Text_2:
# 14 "data/scripts/battle_club.pory"
	.string "Every track has a beat. On LOUD turns,\n"
	.string "sound moves and big hits are louder. On\l"
	.string "quiet turns they fall flat, but status\l"
	.string "moves slip in first.$"

BattleClub_EventScript_Guide_Text_3:
# 15 "data/scripts/battle_club.pory"
	.string "When the beat DROPS, everything hits\n"
	.string "harder! Play on the beat to win the\l"
	.string "crowd, and the DJ will play your request.$"

BattleClub_EventScript_Guide_Text_4:
# 16 "data/scripts/battle_club.pory"
	.string "Which level would you like to dance at?$"

BattleClub_EventScript_Guide_Text_5:
# 26 "data/scripts/battle_club.pory"
	.string "You need three different music\n"
	.string "Pokémon, holding different items.\l"
	.string "Singers, dancers and noisy Pokémon\l"
	.string "only!$"

BattleClub_EventScript_Guide_Text_6:
# 30 "data/scripts/battle_club.pory"
	.string "Please choose the three Pokémon that\n"
	.string "will battle with you tonight.$"

BattleClub_EventScript_Guide_Text_7:
# 46 "data/scripts/battle_club.pory"
	.string "The doors are open. Enjoy your night!$"

BattleClub_EventScript_GuideCancel_Text_0:
# 55 "data/scripts/battle_club.pory"
	.string "Come back when you're ready to dance.$"

BattleClub_EventScript_Night_Text_0:
# 88 "data/scripts/battle_club.pory"
	.string "DJ: Welcome to the floor! Seven battles\n"
	.string "tonight, and every track changes the\l"
	.string "game. Let's go!$"

BattleClub_EventScript_NextBattle_Text_0:
# 96 "data/scripts/battle_club.pory"
	.string "DJ: It's {STR_VAR_1}! Make some\n"
	.string "noise for tonight's Headliner!$"

BattleClub_EventScript_NextBattle_Text_1:
# 98 "data/scripts/battle_club.pory"
	.string "DJ: It's {STR_VAR_1}! Battle\n"
	.string "{STR_VAR_2} of the night!$"

BattleClub_EventScript_NextBattle_Text_2:
# 106 "data/scripts/battle_club.pory"
	.string "DJ: The crowd's been shouting for this\n"
	.string "one. By request: {STR_VAR_3}!$"

BattleClub_EventScript_NextBattle_Text_3:
# 108 "data/scripts/battle_club.pory"
	.string "Now spinning: {STR_VAR_3}!$"

BattleClub_EventScript_NextBattle_Text_4:
# 112 "data/scripts/battle_club.pory"
	.string "DJ: The beat goes {STR_VAR_1}, and\n"
	.string "round again!$"

BattleClub_EventScript_NextBattle_Text_5:
# 120 "data/scripts/battle_club.pory"
	.string "Headliner: You've lasted this long?\n"
	.string "Then let's see if you can keep up with\l"
	.string "the main act!$"

BattleClub_EventScript_NextBattle_Text_6:
# 137 "data/scripts/battle_club.pory"
	.string "Groove {STR_VAR_1}! The crowd loves\n"
	.string "you. They'll be shouting for your\l"
	.string "request next!$"

BattleClub_EventScript_NextBattle_Text_7:
# 139 "data/scripts/battle_club.pory"
	.string "Groove {STR_VAR_1}. Hit the beat to\n"
	.string "get the crowd going!$"

BattleClub_EventScript_NextBattle_Text_8:
# 150 "data/scripts/battle_club.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleClub_EventScript_NightOver_Text_0:
# 163 "data/scripts/battle_club.pory"
	.string "DJ: That's last call! Wins in a row:\n"
	.string "{STR_VAR_1}. We open again tomorrow\l"
	.string "night. Keep dancing?$"

BattleClub_EventScript_NightOver_Text_1:
# 165 "data/scripts/battle_club.pory"
	.string "DJ: The sun comes up, the sun goes\n"
	.string "down, and the doors open again. Welcome\l"
	.string "back!$"

BattleClub_EventScript_Lost_Text_0:
# 173 "data/scripts/battle_club.pory"
	.string "DJ: That's the end of your night! Wins\n"
	.string "in a row: {STR_VAR_1}. Come back and\l"
	.string "dance again soon!$"
