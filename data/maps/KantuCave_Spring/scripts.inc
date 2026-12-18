KantuCave_Spring_MapScripts::
# 5 "data/maps/KantuCave_Spring/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, KantuCave_Spring_MapScripts_MAP_SCRIPT_ON_LOAD
# 8 "data/maps/KantuCave_Spring/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, KantuCave_Spring_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

KantuCave_Spring_MapScripts_MAP_SCRIPT_ON_LOAD:
# 6 "data/maps/KantuCave_Spring/scripts.pory"
	callnative KantuCave_DrawHeaters
	return

KantuCave_Spring_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/KantuCave_Spring/scripts.pory"
	setflag FLAG_TEMP_KANTU_SPRING_HIDE_HELP
# 10 "data/maps/KantuCave_Spring/scripts.pory"
	goto_if_set FLAG_KANTU_COURTNEY_DEFEATED, KantuCave_Spring_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

KantuCave_Spring_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/KantuCave_Spring/scripts.pory"
	setvar VAR_TEMP_1, 1
	return


KantuCave_Spring_EventScript_Heater5::
# 17 "data/maps/KantuCave_Spring/scripts.pory"
	goto_if_set FLAG_KANTU_COURTNEY_DEFEATED, KantuCave_Spring_EventScript_Heater5_1
# 20 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Heater5_Text_1, MSGBOX_SIGN
	return

KantuCave_Spring_EventScript_Heater5_1:
# 18 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Heater5_Text_0, MSGBOX_SIGN
	return


KantuCave_Spring_EventScript_Courtney::
# 25 "data/maps/KantuCave_Spring/scripts.pory"
	lockall
# 26 "data/maps/KantuCave_Spring/scripts.pory"
	setvar VAR_TEMP_1, 1
# 27 "data/maps/KantuCave_Spring/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 28 "data/maps/KantuCave_Spring/scripts.pory"
	compare VAR_0x8004, 10
	goto_if_eq KantuCave_Spring_EventScript_Courtney_2
# 30 "data/maps/KantuCave_Spring/scripts.pory"
	compare VAR_0x8004, 12
	goto_if_eq KantuCave_Spring_EventScript_Courtney_3
# 33 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, KantuCave_Spring_EventScript_Courtney_Movement_2
KantuCave_Spring_EventScript_Courtney_1:
# 35 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement 0
# 36 "data/maps/KantuCave_Spring/scripts.pory"
	playbgm MUS_ENCOUNTER_AQUA, FALSE
# 37 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_0
# 38 "data/maps/KantuCave_Spring/scripts.pory"
	closemessage
# 39 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement LOCALID_SPRING_COURTNEY, KantuCave_Spring_EventScript_Courtney_Movement_3
# 40 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement 0
# 41 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_1
# 42 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_2
# 43 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_3
# 44 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_4
# 45 "data/maps/KantuCave_Spring/scripts.pory"
	callnative JuranCasino_GetState
# 46 "data/maps/KantuCave_Spring/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHELLY
	goto_if_ge KantuCave_Spring_EventScript_Courtney_8
# 49 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_6
KantuCave_Spring_EventScript_Courtney_7:
# 51 "data/maps/KantuCave_Spring/scripts.pory"
	callnative KantuCave_CountHeatersOff
# 52 "data/maps/KantuCave_Spring/scripts.pory"
	compare VAR_RESULT, 5
	goto_if_eq KantuCave_Spring_EventScript_Courtney_12
# 55 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_8
KantuCave_Spring_EventScript_Courtney_11:
# 57 "data/maps/KantuCave_Spring/scripts.pory"
	closemessage
# 58 "data/maps/KantuCave_Spring/scripts.pory"
	trainerbattle_no_intro TRAINER_COURTNEY_KANTU, KantuCave_Spring_EventScript_Courtney_Text_9
# 61 "data/maps/KantuCave_Spring/scripts.pory"
	clearflag FLAG_TEMP_KANTU_SPRING_HIDE_HELP
# 62 "data/maps/KantuCave_Spring/scripts.pory"
	addobject LOCALID_SPRING_MERU
# 63 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement LOCALID_SPRING_MERU, KantuCave_Spring_EventScript_Courtney_Movement_4
# 64 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement 0
# 65 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, KantuCave_Spring_EventScript_Courtney_Movement_3
# 66 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement 0
# 67 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_10
# 68 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, KantuCave_Spring_EventScript_Courtney_Movement_2
# 69 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement 0
# 70 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_11
# 71 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_12
# 72 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_13
# 73 "data/maps/KantuCave_Spring/scripts.pory"
	closemessage
# 76 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, KantuCave_Spring_EventScript_Courtney_Movement_5
# 77 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement 0
# 78 "data/maps/KantuCave_Spring/scripts.pory"
	playse SE_M_ICY_WIND
# 79 "data/maps/KantuCave_Spring/scripts.pory"
	callnative KantuCave_PutOutLight
# 80 "data/maps/KantuCave_Spring/scripts.pory"
	waitse
# 81 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_14
# 82 "data/maps/KantuCave_Spring/scripts.pory"
	closemessage
# 83 "data/maps/KantuCave_Spring/scripts.pory"
	delay 30
# 84 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement LOCALID_SPRING_COURTNEY, KantuCave_Spring_EventScript_Courtney_Movement_6
# 85 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, KantuCave_Spring_EventScript_Courtney_Movement_7
# 86 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement 0
# 87 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_15
# 88 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_16
# 89 "data/maps/KantuCave_Spring/scripts.pory"
	closemessage
# 92 "data/maps/KantuCave_Spring/scripts.pory"
	addobject LOCALID_SPRING_RANGER_M
# 93 "data/maps/KantuCave_Spring/scripts.pory"
	addobject LOCALID_SPRING_RANGER_F
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement LOCALID_SPRING_RANGER_M, KantuCave_Spring_EventScript_Courtney_Movement_8
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement LOCALID_SPRING_RANGER_F, KantuCave_Spring_EventScript_Courtney_Movement_9
# 96 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement LOCALID_SPRING_RANGER_M
# 97 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement LOCALID_SPRING_RANGER_F
# 98 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement LOCALID_SPRING_COURTNEY, KantuCave_Spring_EventScript_Courtney_Movement_3
# 99 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement LOCALID_SPRING_MERU, KantuCave_Spring_EventScript_Courtney_Movement_10
# 100 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement LOCALID_SPRING_MERU
# 101 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_17
# 102 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_18
# 103 "data/maps/KantuCave_Spring/scripts.pory"
	closemessage
# 104 "data/maps/KantuCave_Spring/scripts.pory"
	delay 60
# 105 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement LOCALID_SPRING_COURTNEY, KantuCave_Spring_EventScript_Courtney_Movement_6
# 106 "data/maps/KantuCave_Spring/scripts.pory"
	waitmovement 0
# 107 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_19
# 108 "data/maps/KantuCave_Spring/scripts.pory"
	closemessage
# 109 "data/maps/KantuCave_Spring/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 110 "data/maps/KantuCave_Spring/scripts.pory"
	removeobject LOCALID_SPRING_COURTNEY
# 111 "data/maps/KantuCave_Spring/scripts.pory"
	removeobject LOCALID_SPRING_MERU
# 112 "data/maps/KantuCave_Spring/scripts.pory"
	removeobject LOCALID_SPRING_RANGER_M
# 113 "data/maps/KantuCave_Spring/scripts.pory"
	removeobject LOCALID_SPRING_RANGER_F
# 114 "data/maps/KantuCave_Spring/scripts.pory"
	setflag FLAG_TEMP_KANTU_SPRING_HIDE_HELP
# 115 "data/maps/KantuCave_Spring/scripts.pory"
	setflag FLAG_KANTU_COURTNEY_DEFEATED
# 116 "data/maps/KantuCave_Spring/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuCave_Spring_EventScript_Courtney_16
KantuCave_Spring_EventScript_Courtney_15:
# 119 "data/maps/KantuCave_Spring/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 120 "data/maps/KantuCave_Spring/scripts.pory"
	releaseall
	return

KantuCave_Spring_EventScript_Courtney_2:
# 29 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, KantuCave_Spring_EventScript_Courtney_Movement_0
	goto KantuCave_Spring_EventScript_Courtney_1

KantuCave_Spring_EventScript_Courtney_3:
# 31 "data/maps/KantuCave_Spring/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, KantuCave_Spring_EventScript_Courtney_Movement_1
	goto KantuCave_Spring_EventScript_Courtney_1

KantuCave_Spring_EventScript_Courtney_8:
# 47 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_5
	goto KantuCave_Spring_EventScript_Courtney_7

KantuCave_Spring_EventScript_Courtney_12:
# 53 "data/maps/KantuCave_Spring/scripts.pory"
	msgbox KantuCave_Spring_EventScript_Courtney_Text_7
	goto KantuCave_Spring_EventScript_Courtney_11

KantuCave_Spring_EventScript_Courtney_16:
# 117 "data/maps/KantuCave_Spring/scripts.pory"
	setvar VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto KantuCave_Spring_EventScript_Courtney_15


# 29 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_0:
# 29 "data/maps/KantuCave_Spring/scripts.pory"
	walk_right
# 29 "data/maps/KantuCave_Spring/scripts.pory"
	face_up
	step_end

# 31 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_1:
# 31 "data/maps/KantuCave_Spring/scripts.pory"
	walk_left
# 31 "data/maps/KantuCave_Spring/scripts.pory"
	face_up
	step_end

# 33 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_2:
# 33 "data/maps/KantuCave_Spring/scripts.pory"
	face_up
	step_end

# 39 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_3:
# 39 "data/maps/KantuCave_Spring/scripts.pory"
	face_down
	step_end

# 63 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_4:
# 63 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 63 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 63 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 63 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 63 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 63 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 63 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
	step_end

# 76 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_5:
# 76 "data/maps/KantuCave_Spring/scripts.pory"
	walk_right
# 76 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 76 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 76 "data/maps/KantuCave_Spring/scripts.pory"
	walk_right
# 76 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 76 "data/maps/KantuCave_Spring/scripts.pory"
	face_up
	step_end

# 84 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_6:
# 84 "data/maps/KantuCave_Spring/scripts.pory"
	face_right
	step_end

# 85 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_7:
# 85 "data/maps/KantuCave_Spring/scripts.pory"
	face_left
	step_end

# 94 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_8:
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_left
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 94 "data/maps/KantuCave_Spring/scripts.pory"
	face_right
	step_end

# 95 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_9:
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	delay_16
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	delay_16
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	delay_16
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	delay_16
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_left
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_right
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_right
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 95 "data/maps/KantuCave_Spring/scripts.pory"
	face_left
	step_end

# 99 "data/maps/KantuCave_Spring/scripts.pory"
KantuCave_Spring_EventScript_Courtney_Movement_10:
# 99 "data/maps/KantuCave_Spring/scripts.pory"
	walk_up
# 99 "data/maps/KantuCave_Spring/scripts.pory"
	face_up
	step_end

KantuCave_Spring_EventScript_Heater5_Text_0:
# 18 "data/maps/KantuCave_Spring/scripts.pory"
	.string "The heater is cold. Somebody has taken\n"
	.string "its fuel away.$"

KantuCave_Spring_EventScript_Heater5_Text_1:
# 20 "data/maps/KantuCave_Spring/scripts.pory"
	.string "The heater is roaring, and the ice above\n"
	.string "it drips without a pause.$"

KantuCave_Spring_EventScript_Courtney_Text_0:
# 37 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: You are late, but I allowed\n"
	.string "for that.$"

KantuCave_Spring_EventScript_Courtney_Text_1:
# 41 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: This ice is older than every\n"
	.string "town in Tosa, and today it melts.\p"
	.string "Courtney: It will all go down at once,\n"
	.string "and it will take the site with it.\p"
	.string "Courtney: It will take the wells, and\n"
	.string "the roads, and everybody on them.$"

KantuCave_Spring_EventScript_Courtney_Text_2:
# 42 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: The Pokémon were here first.\n"
	.string "I am only giving them the room back.\p"
	.string "Courtney: Shelly calls it clearing the\n"
	.string "coast, and I promised her my half.$"

KantuCave_Spring_EventScript_Courtney_Text_3:
# 43 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: You are wondering why I would\n"
	.string "do all this for Shelly.\p"
	.string "Courtney: Team Magma was defeated\n"
	.string "years ago, and the others went home.\p"
	.string "Courtney: I had no home to go to. I\n"
	.string "found a boiler, and I looked after it.$"

KantuCave_Spring_EventScript_Courtney_Text_4:
# 44 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: Shelly had been my enemy for\n"
	.string "years, and she came and found me.\p"
	.string "Courtney: She brought me soup. Then\n"
	.string "she asked me to come to Tosa with her.$"

KantuCave_Spring_EventScript_Courtney_Text_5:
# 47 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: She has left the team now. I\n"
	.string "told her I had one thing to finish.$"

KantuCave_Spring_EventScript_Courtney_Text_6:
# 49 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: She still rings me every night\n"
	.string "to ask if I have eaten.$"

KantuCave_Spring_EventScript_Courtney_Text_7:
# 53 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: You have turned off five of\n"
	.string "my heaters. You may try for the sixth.$"

KantuCave_Spring_EventScript_Courtney_Text_8:
# 55 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: You have been turning my\n"
	.string "heaters off. You may try for this one.$"

KantuCave_Spring_EventScript_Courtney_Text_9:
# 58 "data/maps/KantuCave_Spring/scripts.pory"
	.string "That was not in the plan.$"

KantuCave_Spring_EventScript_Courtney_Text_10:
# 67 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Meru: There are Lotad in those pools,\n"
	.string "and Marill. Where do they go?$"

KantuCave_Spring_EventScript_Courtney_Text_11:
# 70 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: They float.$"

KantuCave_Spring_EventScript_Courtney_Text_12:
# 71 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Meru: They float down a cliff?$"

KantuCave_Spring_EventScript_Courtney_Text_13:
# 72 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: I did not have a column for\n"
	.string "that.\p"
	.string "Courtney: I should have had a column.$"

KantuCave_Spring_EventScript_Courtney_Text_14:
# 81 "data/maps/KantuCave_Spring/scripts.pory"
	.string "{PLAYER} turned off the heater.$"

KantuCave_Spring_EventScript_Courtney_Text_15:
# 87 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: You are looking for a second\n"
	.string "boiler, but there isn't one this time.\p"
	.string "Courtney: I kept this gauge from the\n"
	.string "sea plant. I was going to show Shelly.$"

KantuCave_Spring_EventScript_Courtney_Text_16:
# 88 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: Please tell her that I kept\n"
	.string "my promise for as long as I could.$"

KantuCave_Spring_EventScript_Courtney_Text_17:
# 101 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Meru: It's cold up here, isn't it? You\n"
	.string "can warm up by walking.$"

KantuCave_Spring_EventScript_Courtney_Text_18:
# 102 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: May I stay for one minute? I\n"
	.string "would like to see it reach zero.$"

KantuCave_Spring_EventScript_Courtney_Text_19:
# 107 "data/maps/KantuCave_Spring/scripts.pory"
	.string "Courtney: Matt is on a ship. The papers\n"
	.string "are in Unit 2, at the Industrial Park.\p"
	.string "Courtney: I don't mind telling you. Matt\n"
	.string "has never once brought me soup.$"
