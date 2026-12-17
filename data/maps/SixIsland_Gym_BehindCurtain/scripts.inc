SixIsland_Gym_BehindCurtain_MapScripts::
# 4 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 7 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_LOAD
# 15 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
# 18 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	call SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere
	return

SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_LOAD:
# 8 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	callnative SeviiSilkCurtains_GetRoom
# 9 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 10 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setvar VAR_0x8005, 4
# 11 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setvar VAR_0x8006, 0
# 12 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	callnative SeviiSilkCurtains_Draw
	return

SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 16 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	map_script_2 VAR_TEMP_8, 0, SixIsland_Gym_EventScript_TurnNorth
	.2byte 0

SixIsland_Gym_BehindCurtain_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 19 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SixIsland_Gym_BehindCurtain_EventScript_Scene
	.2byte 0


SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere::
# 24 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setflag FLAG_TEMP_11
# 25 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setflag FLAG_TEMP_12
# 26 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setflag FLAG_TEMP_13
# 27 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setflag FLAG_TEMP_14
# 28 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setflag FLAG_TEMP_15
# 29 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setflag FLAG_TEMP_16
# 30 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	callnative SeviiSilkCurtains_GetRoom
# 31 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_2
SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_1:
# 34 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	switch VAR_RESULT
# 35 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case SILK_CURTAIN_BATTLE, SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_6
# 43 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case SILK_CURTAIN_PAIR, SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_7
# 45 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case SILK_CURTAIN_POWDER, SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_8
# 47 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case SILK_CURTAIN_REST, SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_9
SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_4:
	return

SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_2:
# 32 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_1

SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_6:
# 36 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_10
# 38 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8004, 1
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_11
# 41 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	clearflag FLAG_TEMP_13
	goto SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_4

SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_7:
# 44 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	clearflag FLAG_TEMP_14
	goto SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_4

SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_8:
# 46 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	clearflag FLAG_TEMP_15
	goto SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_4

SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_9:
# 48 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	clearflag FLAG_TEMP_16
	goto SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_4

SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_10:
# 37 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	clearflag FLAG_TEMP_11
	goto SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_4

SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_11:
# 39 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	clearflag FLAG_TEMP_12
	goto SixIsland_Gym_BehindCurtain_EventScript_WhoIsHere_4


SixIsland_Gym_BehindCurtain_EventScript_Scene::
# 54 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	lockall
# 55 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setvar VAR_TEMP_1, 2
# 56 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	applymovement LOCALID_PLAYER, SixIsland_Gym_BehindCurtain_EventScript_Scene_Movement_0
# 57 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	waitmovement 0
# 58 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	callnative SeviiSilkCurtains_GetRoom
# 59 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	switch VAR_RESULT
# 60 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case SILK_CURTAIN_BATTLE, SixIsland_Gym_BehindCurtain_EventScript_Scene_3
# 74 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case SILK_CURTAIN_PAIR, SixIsland_Gym_BehindCurtain_EventScript_Scene_4
# 84 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case SILK_CURTAIN_POWDER, SixIsland_Gym_BehindCurtain_EventScript_Scene_5
# 86 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case SILK_CURTAIN_REST, SixIsland_Gym_BehindCurtain_EventScript_Scene_6
# 91 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Scene_16
# 93 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8004, 1
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Scene_17
# 96 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_14
SixIsland_Gym_BehindCurtain_EventScript_Scene_1:
# 99 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	closemessage
# 100 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	callnative SeviiSilkCurtains_Done
# 101 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	setvar VAR_0x8005, 4
# 102 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	call SixIsland_Gym_EventScript_DrawBack
# 103 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	releaseall
	end

SixIsland_Gym_BehindCurtain_EventScript_Scene_3:
# 61 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Scene_8
# 65 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8004, 1
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Scene_9
# 70 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_4
# 71 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	closemessage
# 72 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	trainerbattle_no_intro TRAINER_THADDEUS, SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_5
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1

SixIsland_Gym_BehindCurtain_EventScript_Scene_4:
# 75 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_6
# 76 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	special HasEnoughMonsForDoubleBattle
# 77 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Scene_13
# 82 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_9
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1

SixIsland_Gym_BehindCurtain_EventScript_Scene_5:
# 85 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	call SixIsland_Gym_BehindCurtain_EventScript_Powder
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1

SixIsland_Gym_BehindCurtain_EventScript_Scene_6:
# 87 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_10
# 88 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	call SixIsland_Gym_BehindCurtain_EventScript_Pour
# 89 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_11
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1

SixIsland_Gym_BehindCurtain_EventScript_Scene_8:
# 62 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_0
# 63 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	closemessage
# 64 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	trainerbattle_no_intro TRAINER_HOLLIS, SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_1
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1

SixIsland_Gym_BehindCurtain_EventScript_Scene_9:
# 66 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_2
# 67 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	closemessage
# 68 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	trainerbattle_no_intro TRAINER_CICELY, SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_3
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1

SixIsland_Gym_BehindCurtain_EventScript_Scene_13:
# 78 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_7
# 79 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	closemessage
# 80 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	trainerbattle_no_intro TRAINER_UNA_AND_KIT, SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_8
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1

SixIsland_Gym_BehindCurtain_EventScript_Scene_16:
# 92 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_12
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1

SixIsland_Gym_BehindCurtain_EventScript_Scene_17:
# 94 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_13
	goto SixIsland_Gym_BehindCurtain_EventScript_Scene_1


SixIsland_Gym_BehindCurtain_EventScript_Powder::
# 108 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	playmoncry SPECIES_BUTTERFREE, CRY_MODE_NORMAL
# 109 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_0
# 110 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	waitmoncry
# 111 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	closemessage
# 112 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	playse SE_M_POISON_POWDER
# 113 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	fadescreen FADE_TO_WHITE
# 114 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	delay 20
# 115 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 116 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	callnative SeviiSilkCurtains_Powder
# 117 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Powder_2
# 121 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	switch VAR_0x8004
# 122 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case 0, SixIsland_Gym_BehindCurtain_EventScript_Powder_6
# 124 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	case 1, SixIsland_Gym_BehindCurtain_EventScript_Powder_7
# 127 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_4
SixIsland_Gym_BehindCurtain_EventScript_Powder_4:
# 129 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Powder_10
# 131 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_RESULT, 3
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Powder_11
SixIsland_Gym_BehindCurtain_EventScript_Powder_9:
	return

SixIsland_Gym_BehindCurtain_EventScript_Powder_2:
# 118 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_1
	return

SixIsland_Gym_BehindCurtain_EventScript_Powder_6:
# 123 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_2
	goto SixIsland_Gym_BehindCurtain_EventScript_Powder_4

SixIsland_Gym_BehindCurtain_EventScript_Powder_7:
# 125 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_3
	goto SixIsland_Gym_BehindCurtain_EventScript_Powder_4

SixIsland_Gym_BehindCurtain_EventScript_Powder_10:
# 130 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_5
	goto SixIsland_Gym_BehindCurtain_EventScript_Powder_9

SixIsland_Gym_BehindCurtain_EventScript_Powder_11:
# 132 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_6
	goto SixIsland_Gym_BehindCurtain_EventScript_Powder_9


SixIsland_Gym_BehindCurtain_EventScript_Pour::
# 138 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	closemessage
# 139 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 140 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	playfanfare MUS_HEAL
# 141 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	waitfanfare
# 142 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	special HealPlayerParty
# 143 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 144 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Pour_Text_0
	return


SixIsland_Gym_BehindCurtain_EventScript_Curtain::
# 149 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	callnative SeviiSilkCurtains_GetRoom
# 150 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Curtain_2
SixIsland_Gym_BehindCurtain_EventScript_Curtain_1:
	end

SixIsland_Gym_BehindCurtain_EventScript_Curtain_2:
# 151 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Curtain_Text_0, MSGBOX_SIGN
	goto SixIsland_Gym_BehindCurtain_EventScript_Curtain_1


SixIsland_Gym_BehindCurtain_EventScript_Through::
# 158 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	lockall
# 159 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	callnative SeviiSilkCurtains_Next
# 160 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Through_2
# 163 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	warp MAP_SIX_ISLAND_GYM_HALL, 6, 9
SixIsland_Gym_BehindCurtain_EventScript_Through_1:
# 165 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	waitstate
# 166 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	releaseall
	end

SixIsland_Gym_BehindCurtain_EventScript_Through_2:
# 161 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	warp MAP_SIX_ISLAND_GYM_STAGE, 5, 11
	goto SixIsland_Gym_BehindCurtain_EventScript_Through_1


SixIsland_Gym_BehindCurtain_EventScript_Hollis::
# 171 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Hollis_Text_0, MSGBOX_NPC
	return


SixIsland_Gym_BehindCurtain_EventScript_Cicely::
# 175 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Cicely_Text_0, MSGBOX_NPC
	return


SixIsland_Gym_BehindCurtain_EventScript_Thaddeus::
# 179 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Thaddeus_Text_0, MSGBOX_NPC
	return


SixIsland_Gym_BehindCurtain_EventScript_Pair::
# 183 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Pair_Text_0, MSGBOX_NPC
	return


SixIsland_Gym_BehindCurtain_EventScript_Butterfree::
# 187 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	lock
# 188 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	faceplayer
# 189 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	playmoncry SPECIES_BUTTERFREE, CRY_MODE_NORMAL
# 190 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Butterfree_Text_0
# 191 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	waitmoncry
# 192 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	release
	end


SixIsland_Gym_BehindCurtain_EventScript_Tea::
# 197 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	lock
# 198 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	faceplayer
# 199 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Tea_Text_0, MSGBOX_YESNO
# 200 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq SixIsland_Gym_BehindCurtain_EventScript_Tea_2
# 203 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	msgbox SixIsland_Gym_BehindCurtain_EventScript_Tea_Text_1
SixIsland_Gym_BehindCurtain_EventScript_Tea_1:
# 205 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	release
	end

SixIsland_Gym_BehindCurtain_EventScript_Tea_2:
# 201 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	call SixIsland_Gym_BehindCurtain_EventScript_Pour
	goto SixIsland_Gym_BehindCurtain_EventScript_Tea_1


# 56 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
SixIsland_Gym_BehindCurtain_EventScript_Scene_Movement_0:
# 56 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	walk_up
# 56 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	walk_up
	step_end

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_0:
# 62 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Ah! I've been stood here since\n"
	.string "breakfast, waiting for somebody to pick\l"
	.string "this one. I know the weave of that\l"
	.string "curtain by heart.\p"
	.string "I'm Hollis. I'm a battle!$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_1:
# 64 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Unravelled!$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_2:
# 66 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "I spun half of these curtains myself.\n"
	.string "Well, my Pokémon did. I held the bobbin.\p"
	.string "I'm Cicely, and I'm afraid it's a battle\n"
	.string "in here.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_3:
# 68 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "I've dropped a stitch.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_4:
# 70 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Good day. You find me behind the last\n"
	.string "set of curtains, which Lucy tells me is\l"
	.string "an honour.\p"
	.string "Thaddeus. You've come a long way\n"
	.string "through a great deal of silk. One more\l"
	.string "battle, I think.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_5:
# 72 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Splendid. Quite splendid.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_6:
# 75 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Surprise! We're two at once. Kit wanted\n"
	.string "to jump out, but there's nothing to jump\l"
	.string "out from.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_7:
# 78 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Una's the fast one. I'm the one who\n"
	.string "holds the light.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_8:
# 80 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Una: Lights out!\n"
	.string "Kit: We went out together, though.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_9:
# 82 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Oh, have you only the one Pokémon up\n"
	.string "and about? Then it wouldn't be two at\l"
	.string "once. It'd be two against one, and\l"
	.string "that's just rude. Through you go.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_10:
# 87 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "There you are, dear. Sit. There's tea,\n"
	.string "and it's just the right side of too hot.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_11:
# 89 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Lucy says I'm the cruellest thing in the\n"
	.string "whole Gym. People sit down, and then\l"
	.string "they don't want to get up.$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_12:
# 92 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "There's nothing here. There's a card on\n"
	.string "the floor, in very small handwriting.\p"
	.string "“Nothing.”$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_13:
# 94 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "There's nothing here. There's a card on\n"
	.string "the floor, in very small handwriting.\p"
	.string "“Still nothing. Lucy”$"

SixIsland_Gym_BehindCurtain_EventScript_Scene_Text_14:
# 96 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "There's nothing here. There's a card on\n"
	.string "the floor, in very small handwriting.\p"
	.string "“You looked under the card. Everybody\n"
	.string "does.”\p"
	.string "There's nothing under the card.$"

SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_0:
# 109 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "A Butterfree is hovering over the rug.\n"
	.string "It looks at {PLAYER}, apologises with\l"
	.string "its whole face, and beats its wings.$"

SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_1:
# 118 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "The powder settles on everything, and\n"
	.string "none of your Pokémon minds in the\l"
	.string "slightest. The Butterfree looks\l"
	.string "relieved.$"

SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_2:
# 123 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "It's Stun Spore! {STR_VAR_1} was\n"
	.string "paralysed!$"

SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_3:
# 125 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "It's Poison Powder! {STR_VAR_1} was\n"
	.string "poisoned!$"

SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_4:
# 127 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "It's Sleep Powder! {STR_VAR_1} fell\n"
	.string "asleep!$"

SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_5:
# 130 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "It drifted on, and got one more of your\n"
	.string "Pokémon.$"

SixIsland_Gym_BehindCurtain_EventScript_Powder_Text_6:
# 132 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "It drifted on, and got two more of your\n"
	.string "Pokémon.$"

SixIsland_Gym_BehindCurtain_EventScript_Pour_Text_0:
# 144 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Everyone had a cup of tea. Your Pokémon\n"
	.string "are in perfect health!$"

SixIsland_Gym_BehindCurtain_EventScript_Curtain_Text_0:
# 151 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "It's a silk curtain. It won't be drawn\n"
	.string "back just yet.$"

SixIsland_Gym_BehindCurtain_EventScript_Hollis_Text_0:
# 171 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Go on through. I'll stay here. Somebody\n"
	.string "else might pick this one! It's been\l"
	.string "known. Once.$"

SixIsland_Gym_BehindCurtain_EventScript_Cicely_Text_0:
# 175 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Lucy never says which curtain she'd\n"
	.string "have picked. I've asked. She said,\l"
	.string "“Yes.”$"

SixIsland_Gym_BehindCurtain_EventScript_Thaddeus_Text_0:
# 179 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "The next one's hers. Do bow. She won't,\n"
	.string "but she'll notice.$"

SixIsland_Gym_BehindCurtain_EventScript_Pair_Text_0:
# 183 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "We met behind this curtain. Not\n"
	.string "romantic, you'd think. But there were a\l"
	.string "Volbeat and an Illumise in here, and it\l"
	.string "was very well lit.$"

SixIsland_Gym_BehindCurtain_EventScript_Butterfree_Text_0:
# 190 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "The Butterfree folds its wings very\n"
	.string "carefully, so as not to spill any more.$"

SixIsland_Gym_BehindCurtain_EventScript_Tea_Text_0:
# 199 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Another cup, dear?$"

SixIsland_Gym_BehindCurtain_EventScript_Tea_Text_1:
# 203 "data/maps/SixIsland_Gym_BehindCurtain/scripts.pory"
	.string "Very wise. You'd never leave.$"
