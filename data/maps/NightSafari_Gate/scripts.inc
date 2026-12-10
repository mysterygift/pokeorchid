NightSafari_Gate_MapScripts::
# 2 "data/maps/NightSafari_Gate/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_Gate_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 10 "data/maps/NightSafari_Gate/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, NightSafari_Gate_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

NightSafari_Gate_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_Gate/scripts.pory"
	callnative NightSafari_RememberEntrance
# 4 "data/maps/NightSafari_Gate/scripts.pory"
	call_if_unset FLAG_NIGHT_SAFARI_BERRIES_PLANTED, NightSafari_EventScript_PlantBerries
# 5 "data/maps/NightSafari_Gate/scripts.pory"
	setvar VAR_TEMP_2, 0
# 6 "data/maps/NightSafari_Gate/scripts.pory"
	goto_if_set FLAG_SYS_SAFARI_MODE, NightSafari_Gate_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

NightSafari_Gate_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 7 "data/maps/NightSafari_Gate/scripts.pory"
	setvar VAR_TEMP_2, 1
	return

NightSafari_Gate_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 11 "data/maps/NightSafari_Gate/scripts.pory"
	map_script_2 VAR_SAFARI_ZONE_STATE, 1, NightSafari_Gate_EventScript_SafariOver
# 12 "data/maps/NightSafari_Gate/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, NightSafari_Gate_EventScript_LeavingEarly
# 13 "data/maps/NightSafari_Gate/scripts.pory"
	map_script_2 VAR_NIGHT_SAFARI_BUST, 2, NightSafari_Gate_EventScript_BustThanks
	.2byte 0


# 17 "data/maps/NightSafari_Gate/scripts.pory"
NightSafari_Gate_Movement_WalkOut:
# 18 "data/maps/NightSafari_Gate/scripts.pory"
	walk_up
# 19 "data/maps/NightSafari_Gate/scripts.pory"
	walk_right
# 19 "data/maps/NightSafari_Gate/scripts.pory"
	walk_right
# 19 "data/maps/NightSafari_Gate/scripts.pory"
	walk_right
# 19 "data/maps/NightSafari_Gate/scripts.pory"
	walk_right
# 19 "data/maps/NightSafari_Gate/scripts.pory"
	walk_right
# 19 "data/maps/NightSafari_Gate/scripts.pory"
	walk_right
# 19 "data/maps/NightSafari_Gate/scripts.pory"
	walk_right
	step_end

# 22 "data/maps/NightSafari_Gate/scripts.pory"
NightSafari_Gate_Movement_BackFromCounter:
# 23 "data/maps/NightSafari_Gate/scripts.pory"
	walk_right
	step_end

# 26 "data/maps/NightSafari_Gate/scripts.pory"
NightSafari_Gate_Movement_ToTrails:
# 27 "data/maps/NightSafari_Gate/scripts.pory"
	walk_left
# 27 "data/maps/NightSafari_Gate/scripts.pory"
	walk_left
# 27 "data/maps/NightSafari_Gate/scripts.pory"
	walk_left
# 27 "data/maps/NightSafari_Gate/scripts.pory"
	walk_left
# 27 "data/maps/NightSafari_Gate/scripts.pory"
	walk_left
# 28 "data/maps/NightSafari_Gate/scripts.pory"
	walk_down
	step_end

NightSafari_Gate_EventScript_SafariOver::
# 32 "data/maps/NightSafari_Gate/scripts.pory"
	lockall
# 33 "data/maps/NightSafari_Gate/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, NightSafari_Gate_Movement_WalkOut
# 34 "data/maps/NightSafari_Gate/scripts.pory"
	waitmovement 0
# 35 "data/maps/NightSafari_Gate/scripts.pory"
	setvar VAR_SAFARI_ZONE_STATE, 0
# 36 "data/maps/NightSafari_Gate/scripts.pory"
	setvar VAR_TEMP_2, 0
# 37 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_SafariOver_Text_0
# 38 "data/maps/NightSafari_Gate/scripts.pory"
	releaseall
	return


NightSafari_Gate_EventScript_LeavingEarly::
# 42 "data/maps/NightSafari_Gate/scripts.pory"
	lockall
# 43 "data/maps/NightSafari_Gate/scripts.pory"
	setvar VAR_TEMP_2, 0
# 44 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_LeavingEarly_Text_0, MSGBOX_YESNO
# 45 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NightSafari_Gate_EventScript_LeavingEarly_2
NightSafari_Gate_EventScript_LeavingEarly_1:
# 51 "data/maps/NightSafari_Gate/scripts.pory"
	special ExitSafariMode
# 52 "data/maps/NightSafari_Gate/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, NightSafari_Gate_Movement_WalkOut
# 53 "data/maps/NightSafari_Gate/scripts.pory"
	waitmovement 0
# 54 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_SafariOver_Text_0
# 55 "data/maps/NightSafari_Gate/scripts.pory"
	releaseall
	return

NightSafari_Gate_EventScript_LeavingEarly_2:
# 46 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_LeavingEarly_Text_1
# 47 "data/maps/NightSafari_Gate/scripts.pory"
	closemessage
# 48 "data/maps/NightSafari_Gate/scripts.pory"
	warp MAP_NIGHT_SAFARI_PLAZA, 0
# 49 "data/maps/NightSafari_Gate/scripts.pory"
	waitstate
	goto NightSafari_Gate_EventScript_LeavingEarly_1


NightSafari_Gate_EventScript_BustThanks::
# 59 "data/maps/NightSafari_Gate/scripts.pory"
	lockall
# 60 "data/maps/NightSafari_Gate/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 61 "data/maps/NightSafari_Gate/scripts.pory"
	waitmovement 0
# 62 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_BustThanks_Text_0
# 63 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_BustThanks_Text_1
# 64 "data/maps/NightSafari_Gate/scripts.pory"
	setvar VAR_NIGHT_SAFARI_BUST, 3
# 65 "data/maps/NightSafari_Gate/scripts.pory"
	releaseall
	return


NightSafari_Gate_EventScript_CounterTrigger::
# 69 "data/maps/NightSafari_Gate/scripts.pory"
	gettimeofday
# 70 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_ne NightSafari_Gate_EventScript_CounterTrigger_2
# 73 "data/maps/NightSafari_Gate/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 74 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_RESULT, DIR_EAST
	goto_if_eq NightSafari_Gate_EventScript_CounterTrigger_5
# 77 "data/maps/NightSafari_Gate/scripts.pory"
	lockall
# 78 "data/maps/NightSafari_Gate/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 79 "data/maps/NightSafari_Gate/scripts.pory"
	waitmovement 0
# 80 "data/maps/NightSafari_Gate/scripts.pory"
	showmoneybox 0, 0
# 81 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_NIGHT_SAFARI_BUST, 3
	goto_if_ge NightSafari_Gate_EventScript_CounterTrigger_8
# 84 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_1
NightSafari_Gate_EventScript_CounterTrigger_7:
# 86 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_2, MSGBOX_YESNO
# 87 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NightSafari_Gate_EventScript_CounterTrigger_12
NightSafari_Gate_EventScript_CounterTrigger_11:
# 91 "data/maps/NightSafari_Gate/scripts.pory"
	getpartysize
# 92 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq NightSafari_Gate_EventScript_CounterTrigger_15
NightSafari_Gate_EventScript_CounterTrigger_14:
# 99 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_NIGHT_SAFARI_BUST, 3
	goto_if_ge NightSafari_Gate_EventScript_CounterTrigger_18
# 102 "data/maps/NightSafari_Gate/scripts.pory"
	checkmoney 500
# 103 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq NightSafari_Gate_EventScript_CounterTrigger_30
NightSafari_Gate_EventScript_CounterTrigger_29:
# 107 "data/maps/NightSafari_Gate/scripts.pory"
	playse SE_SHOP
# 108 "data/maps/NightSafari_Gate/scripts.pory"
	removemoney 500
# 109 "data/maps/NightSafari_Gate/scripts.pory"
	updatemoneybox
# 110 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_7
NightSafari_Gate_EventScript_CounterTrigger_17:
# 112 "data/maps/NightSafari_Gate/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 113 "data/maps/NightSafari_Gate/scripts.pory"
	message NightSafari_Gate_EventScript_CounterTrigger_Text_8
# 114 "data/maps/NightSafari_Gate/scripts.pory"
	waitfanfare
# 115 "data/maps/NightSafari_Gate/scripts.pory"
	hidemoneybox
# 116 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_9
# 117 "data/maps/NightSafari_Gate/scripts.pory"
	dynmultichoice 0, 0, TRUE, 5, 0, DYN_MULTICHOICE_CB_NONE, NightSafari_Text_TramRiverbank, NightSafari_Text_TramRainforest, NightSafari_Text_TramGrassland, NightSafari_Text_TramRidge, NightSafari_Text_TramWalk
# 118 "data/maps/NightSafari_Gate/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 119 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_10
# 120 "data/maps/NightSafari_Gate/scripts.pory"
	closemessage
# 121 "data/maps/NightSafari_Gate/scripts.pory"
	special EnterSafariMode
# 122 "data/maps/NightSafari_Gate/scripts.pory"
	setvar VAR_SAFARI_ZONE_STATE, 0
# 123 "data/maps/NightSafari_Gate/scripts.pory"
	switch VAR_0x8004
# 124 "data/maps/NightSafari_Gate/scripts.pory"
	case 0, NightSafari_Gate_EventScript_CounterTrigger_25
# 127 "data/maps/NightSafari_Gate/scripts.pory"
	case 1, NightSafari_Gate_EventScript_CounterTrigger_26
# 130 "data/maps/NightSafari_Gate/scripts.pory"
	case 2, NightSafari_Gate_EventScript_CounterTrigger_27
# 133 "data/maps/NightSafari_Gate/scripts.pory"
	case 3, NightSafari_Gate_EventScript_CounterTrigger_28
NightSafari_Gate_EventScript_CounterTrigger_23:
# 137 "data/maps/NightSafari_Gate/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, NightSafari_Gate_Movement_ToTrails
# 138 "data/maps/NightSafari_Gate/scripts.pory"
	waitmovement 0
# 139 "data/maps/NightSafari_Gate/scripts.pory"
	warp MAP_NIGHT_SAFARI_PLAZA, 0
# 140 "data/maps/NightSafari_Gate/scripts.pory"
	waitstate
	return

NightSafari_Gate_EventScript_CounterTrigger_2:
	end

NightSafari_Gate_EventScript_CounterTrigger_5:
	end

NightSafari_Gate_EventScript_CounterTrigger_8:
# 82 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_0
	goto NightSafari_Gate_EventScript_CounterTrigger_7

NightSafari_Gate_EventScript_CounterTrigger_12:
# 88 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_3
# 89 "data/maps/NightSafari_Gate/scripts.pory"
	goto NightSafari_Gate_EventScript_StepBack
	goto NightSafari_Gate_EventScript_CounterTrigger_11

NightSafari_Gate_EventScript_CounterTrigger_15:
# 93 "data/maps/NightSafari_Gate/scripts.pory"
	specialvar VAR_RESULT, ScriptCheckFreePokemonStorageSpace
# 94 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq NightSafari_Gate_EventScript_CounterTrigger_21
	goto NightSafari_Gate_EventScript_CounterTrigger_14

NightSafari_Gate_EventScript_CounterTrigger_18:
# 100 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_5
	goto NightSafari_Gate_EventScript_CounterTrigger_17

NightSafari_Gate_EventScript_CounterTrigger_21:
# 95 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_4
# 96 "data/maps/NightSafari_Gate/scripts.pory"
	goto NightSafari_Gate_EventScript_StepBack
	goto NightSafari_Gate_EventScript_CounterTrigger_14

NightSafari_Gate_EventScript_CounterTrigger_25:
# 125 "data/maps/NightSafari_Gate/scripts.pory"
	warp MAP_NIGHT_SAFARI_RIVERBANK_TRAIL, 29, 12
# 126 "data/maps/NightSafari_Gate/scripts.pory"
	waitstate
	goto NightSafari_Gate_EventScript_CounterTrigger_23

NightSafari_Gate_EventScript_CounterTrigger_26:
# 128 "data/maps/NightSafari_Gate/scripts.pory"
	warp MAP_NIGHT_SAFARI_RAINFOREST_TRAIL, 16, 26
# 129 "data/maps/NightSafari_Gate/scripts.pory"
	waitstate
	goto NightSafari_Gate_EventScript_CounterTrigger_23

NightSafari_Gate_EventScript_CounterTrigger_27:
# 131 "data/maps/NightSafari_Gate/scripts.pory"
	warp MAP_NIGHT_SAFARI_GRASSLAND_TRAIL, 6, 10
# 132 "data/maps/NightSafari_Gate/scripts.pory"
	waitstate
	goto NightSafari_Gate_EventScript_CounterTrigger_23

NightSafari_Gate_EventScript_CounterTrigger_28:
# 134 "data/maps/NightSafari_Gate/scripts.pory"
	warp MAP_NIGHT_SAFARI_RIDGE_TRAIL, 4, 14
# 135 "data/maps/NightSafari_Gate/scripts.pory"
	waitstate
	goto NightSafari_Gate_EventScript_CounterTrigger_23

NightSafari_Gate_EventScript_CounterTrigger_30:
# 104 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_CounterTrigger_Text_6
# 105 "data/maps/NightSafari_Gate/scripts.pory"
	goto NightSafari_Gate_EventScript_StepBack
	goto NightSafari_Gate_EventScript_CounterTrigger_29


NightSafari_Gate_EventScript_StepBack::
# 144 "data/maps/NightSafari_Gate/scripts.pory"
	closemessage
# 145 "data/maps/NightSafari_Gate/scripts.pory"
	hidemoneybox
# 146 "data/maps/NightSafari_Gate/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, NightSafari_Gate_Movement_BackFromCounter
# 147 "data/maps/NightSafari_Gate/scripts.pory"
	waitmovement 0
# 148 "data/maps/NightSafari_Gate/scripts.pory"
	releaseall
	return


NightSafari_Gate_EventScript_Attendant::
# 152 "data/maps/NightSafari_Gate/scripts.pory"
	lock
# 153 "data/maps/NightSafari_Gate/scripts.pory"
	faceplayer
# 154 "data/maps/NightSafari_Gate/scripts.pory"
	gettimeofday
# 155 "data/maps/NightSafari_Gate/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq NightSafari_Gate_EventScript_Attendant_2
# 158 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_Attendant_Text_1
NightSafari_Gate_EventScript_Attendant_1:
# 160 "data/maps/NightSafari_Gate/scripts.pory"
	release
	return

NightSafari_Gate_EventScript_Attendant_2:
# 156 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_Attendant_Text_0
	goto NightSafari_Gate_EventScript_Attendant_1


NightSafari_Gate_EventScript_Guide::
# 164 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_Guide_Text_0, MSGBOX_NPC
	return


NightSafari_Gate_EventScript_Tourist::
# 168 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_Tourist_Text_0, MSGBOX_NPC
	return


NightSafari_Gate_EventScript_GiftShop::
# 172 "data/maps/NightSafari_Gate/scripts.pory"
	lock
# 173 "data/maps/NightSafari_Gate/scripts.pory"
	faceplayer
# 174 "data/maps/NightSafari_Gate/scripts.pory"
	message NightSafari_Gate_EventScript_GiftShop_Text_0
# 175 "data/maps/NightSafari_Gate/scripts.pory"
	waitmessage
# 176 "data/maps/NightSafari_Gate/scripts.pory"
	pokemart NightSafari_Gate_Mart
# 177 "data/maps/NightSafari_Gate/scripts.pory"
	msgbox NightSafari_Gate_EventScript_GiftShop_Text_1
# 178 "data/maps/NightSafari_Gate/scripts.pory"
	release
	return


	.align 2
# 181 "data/maps/NightSafari_Gate/scripts.pory"
NightSafari_Gate_Mart:
# 182 "data/maps/NightSafari_Gate/scripts.pory"
	.2byte ITEM_DUSK_BALL
# 183 "data/maps/NightSafari_Gate/scripts.pory"
	.2byte ITEM_MOON_BALL
# 184 "data/maps/NightSafari_Gate/scripts.pory"
	.2byte ITEM_LURE
# 185 "data/maps/NightSafari_Gate/scripts.pory"
	.2byte ITEM_MOOMOO_MILK
	.2byte ITEM_NONE

NightSafari_Gate_EventScript_SafariOver_Text_0:
# 37 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Thanks for visiting the Night Safari! We\n"
	.string "hope you saw something wonderful.$"

NightSafari_Gate_EventScript_LeavingEarly_Text_0:
# 44 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Leaving already? If you go out now,\n"
	.string "your Night Safari will end.$"

NightSafari_Gate_EventScript_LeavingEarly_Text_1:
# 46 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Enjoy the rest of your night!$"

NightSafari_Gate_EventScript_BustThanks_Text_0:
# 62 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Thank you, {PLAYER}. The rangers say\n"
	.string "every Pokémon from that grove will get\l"
	.string "the care it needs.$"

NightSafari_Gate_EventScript_BustThanks_Text_1:
# 63 "data/maps/NightSafari_Gate/scripts.pory"
	.string "As thanks from all of us, the Night\n"
	.string "Safari is free for you from now on. Come\l"
	.string "back any night you like!$"

NightSafari_Gate_EventScript_CounterTrigger_Text_0:
# 82 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Good evening, {PLAYER}! Entry is free\n"
	.string "for you, as thanks for saving those\l"
	.string "Pokémon.$"

NightSafari_Gate_EventScript_CounterTrigger_Text_1:
# 84 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Good evening! The Night Safari is open\n"
	.string "until dawn. It's ¥500 for 30 Safari Balls\l"
	.string "and 500 steps.$"

NightSafari_Gate_EventScript_CounterTrigger_Text_2:
# 86 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Would you like to go in?$"

NightSafari_Gate_EventScript_CounterTrigger_Text_3:
# 88 "data/maps/NightSafari_Gate/scripts.pory"
	.string "No problem. The trails are just as lovely\n"
	.string "in the daytime.$"

NightSafari_Gate_EventScript_CounterTrigger_Text_4:
# 95 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Your party and your PC Boxes are both\n"
	.string "full. Please make some room first.$"

NightSafari_Gate_EventScript_CounterTrigger_Text_5:
# 100 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Here are your Safari Balls. Enjoy the\n"
	.string "night!$"

NightSafari_Gate_EventScript_CounterTrigger_Text_6:
# 104 "data/maps/NightSafari_Gate/scripts.pory"
	.string "I'm sorry, you don't have enough money.\n"
	.string "Entry is ¥500.$"

NightSafari_Gate_EventScript_CounterTrigger_Text_7:
# 110 "data/maps/NightSafari_Gate/scripts.pory"
	.string "That's ¥500, thank you! Here are your\n"
	.string "Safari Balls.$"

NightSafari_Gate_EventScript_CounterTrigger_Text_8:
# 113 "data/maps/NightSafari_Gate/scripts.pory"
	.string "{PLAYER} received 30 Safari Balls.$"

NightSafari_Gate_EventScript_CounterTrigger_Text_9:
# 116 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Our tram can drop you at any trail.\n"
	.string "Where would you like to start?$"

NightSafari_Gate_EventScript_CounterTrigger_Text_10:
# 119 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Enjoy the night! Keep your voice down\n"
	.string "and your eyes open.$"

NightSafari_Gate_EventScript_Attendant_Text_0:
# 156 "data/maps/NightSafari_Gate/scripts.pory"
	.string "The Night Safari is open until dawn.\n"
	.string "Step up to the counter if you'd like to\l"
	.string "go in.$"

NightSafari_Gate_EventScript_Attendant_Text_1:
# 158 "data/maps/NightSafari_Gate/scripts.pory"
	.string "The trails are free to wander by day.\n"
	.string "The Night Safari opens at 8 PM.$"

NightSafari_Gate_EventScript_Guide_Text_0:
# 164 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Safari Pokémon won't battle, so throw a\n"
	.string "Safari Ball while they're calm. Every\l"
	.string "step counts, so pick a trail and stick\l"
	.string "to it.$"

NightSafari_Gate_EventScript_Tourist_Text_0:
# 168 "data/maps/NightSafari_Gate/scripts.pory"
	.string "I came for the night tour and fell\n"
	.string "asleep on the train. Is it tonight or\l"
	.string "tomorrow now?$"

NightSafari_Gate_EventScript_GiftShop_Text_0:
# 174 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Welcome to the gift shop! Dusk Balls\n"
	.string "work wonders after dark.$"

NightSafari_Gate_EventScript_GiftShop_Text_1:
# 177 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Come again!$"

NightSafari_Text_TramRiverbank::
# 188 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Riverbank Trail$"

NightSafari_Text_TramRainforest::
# 189 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Rainforest Trail$"

NightSafari_Text_TramGrassland::
# 190 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Grassland Trail$"

NightSafari_Text_TramRidge::
# 191 "data/maps/NightSafari_Gate/scripts.pory"
	.string "Ridge Trail$"

NightSafari_Text_TramWalk::
# 192 "data/maps/NightSafari_Gate/scripts.pory"
	.string "I'll walk$"
