PowerPlant_MapScripts::
# 5 "data/maps/PowerPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PowerPlant_OnTransition
# 6 "data/maps/PowerPlant/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PowerPlant_OnLoad
	.byte 0


PowerPlant_OnTransition::
# 10 "data/maps/PowerPlant/scripts.pory"
	callnative PowerPlant_Init
	end


PowerPlant_OnLoad::
# 15 "data/maps/PowerPlant/scripts.pory"
	callnative PowerPlant_Paint
	end


PowerPlant_EventScript_TownSign::
# 20 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


PowerPlant_EventScript_StationDoor::
# 26 "data/maps/PowerPlant/scripts.pory"
	lockall
# 27 "data/maps/PowerPlant/scripts.pory"
	setvar VAR_0x8004, FALSE
# 28 "data/maps/PowerPlant/scripts.pory"
	callnative PowerPlant_ReadDoor
# 29 "data/maps/PowerPlant/scripts.pory"
	switch VAR_RESULT
# 30 "data/maps/PowerPlant/scripts.pory"
	case PLANT_DOOR_LOCKED, PowerPlant_EventScript_StationDoor_3
# 31 "data/maps/PowerPlant/scripts.pory"
	case PLANT_DOOR_NO_POWER, PowerPlant_EventScript_StationDoor_4
# 32 "data/maps/PowerPlant/scripts.pory"
	case PLANT_DOOR_OPEN, PowerPlant_EventScript_StationDoor_5
PowerPlant_EventScript_StationDoor_1:
# 34 "data/maps/PowerPlant/scripts.pory"
	releaseall
	end

PowerPlant_EventScript_StationDoor_3:
# 30 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_StationDoor_Text_0
	goto PowerPlant_EventScript_StationDoor_1

PowerPlant_EventScript_StationDoor_4:
# 31 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_StationDoor_Text_1
	goto PowerPlant_EventScript_StationDoor_1

PowerPlant_EventScript_StationDoor_5:
# 32 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_StationDoor_Text_2
	goto PowerPlant_EventScript_StationDoor_1


PowerPlant_EventScript_HallDoor::
# 40 "data/maps/PowerPlant/scripts.pory"
	lockall
# 41 "data/maps/PowerPlant/scripts.pory"
	setvar VAR_0x8004, TRUE
# 42 "data/maps/PowerPlant/scripts.pory"
	callnative PowerPlant_ReadDoor
# 43 "data/maps/PowerPlant/scripts.pory"
	switch VAR_RESULT
# 44 "data/maps/PowerPlant/scripts.pory"
	case PLANT_DOOR_LOCKED, PowerPlant_EventScript_HallDoor_3
# 45 "data/maps/PowerPlant/scripts.pory"
	case PLANT_DOOR_NO_POWER, PowerPlant_EventScript_HallDoor_4
# 46 "data/maps/PowerPlant/scripts.pory"
	case PLANT_DOOR_OPEN, PowerPlant_EventScript_HallDoor_5
PowerPlant_EventScript_HallDoor_1:
# 48 "data/maps/PowerPlant/scripts.pory"
	releaseall
	end

PowerPlant_EventScript_HallDoor_3:
# 44 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_HallDoor_Text_0
	goto PowerPlant_EventScript_HallDoor_1

PowerPlant_EventScript_HallDoor_4:
# 45 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_HallDoor_Text_1
	goto PowerPlant_EventScript_HallDoor_1

PowerPlant_EventScript_HallDoor_5:
# 46 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_HallDoor_Text_2
	goto PowerPlant_EventScript_HallDoor_1


PowerPlant_EventScript_Board::
# 53 "data/maps/PowerPlant/scripts.pory"
	lockall
# 54 "data/maps/PowerPlant/scripts.pory"
	callnative PowerPlant_ReadBoard
# 55 "data/maps/PowerPlant/scripts.pory"
	switch VAR_RESULT
# 56 "data/maps/PowerPlant/scripts.pory"
	case PLANT_BOARD_NOT_NEEDED, PowerPlant_EventScript_Board_3
# 60 "data/maps/PowerPlant/scripts.pory"
	case PLANT_BOARD_NO_POWER, PowerPlant_EventScript_Board_4
# 69 "data/maps/PowerPlant/scripts.pory"
	case PLANT_BOARD_SWITCH_ON, PowerPlant_EventScript_Board_5
# 71 "data/maps/PowerPlant/scripts.pory"
	case PLANT_BOARD_CUT, PowerPlant_EventScript_Board_6
PowerPlant_EventScript_Board_1:
# 74 "data/maps/PowerPlant/scripts.pory"
	closemessage
# 75 "data/maps/PowerPlant/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PowerPlant_EventScript_Board_8
PowerPlant_EventScript_Board_7:
# 82 "data/maps/PowerPlant/scripts.pory"
	releaseall
	end

PowerPlant_EventScript_Board_3:
# 57 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Board_Text_0
# 58 "data/maps/PowerPlant/scripts.pory"
	releaseall
	end

PowerPlant_EventScript_Board_4:
# 61 "data/maps/PowerPlant/scripts.pory"
	playse SE_FAILURE
# 62 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Board_Text_1
# 63 "data/maps/PowerPlant/scripts.pory"
	callnative PowerPlant_ListUsers
# 64 "data/maps/PowerPlant/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_gt PowerPlant_EventScript_Board_11
PowerPlant_EventScript_Board_10:
# 67 "data/maps/PowerPlant/scripts.pory"
	releaseall
	end

PowerPlant_EventScript_Board_5:
# 70 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Board_Text_3, MSGBOX_YESNO
	goto PowerPlant_EventScript_Board_1

PowerPlant_EventScript_Board_6:
# 72 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Board_Text_4, MSGBOX_YESNO
	goto PowerPlant_EventScript_Board_1

PowerPlant_EventScript_Board_8:
# 76 "data/maps/PowerPlant/scripts.pory"
	playse SE_SWITCH
# 77 "data/maps/PowerPlant/scripts.pory"
	delay 12
# 78 "data/maps/PowerPlant/scripts.pory"
	callnative PowerPlant_Flip
# 79 "data/maps/PowerPlant/scripts.pory"
	playse SE_TRUCK_DOOR
# 80 "data/maps/PowerPlant/scripts.pory"
	delay 20
	goto PowerPlant_EventScript_Board_7

PowerPlant_EventScript_Board_11:
# 65 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Board_Text_2
	goto PowerPlant_EventScript_Board_10


PowerPlant_EventScript_Turbine::
# 87 "data/maps/PowerPlant/scripts.pory"
	lockall
# 88 "data/maps/PowerPlant/scripts.pory"
	callnative PowerPlant_StartTurbine
# 89 "data/maps/PowerPlant/scripts.pory"
	switch VAR_RESULT
# 90 "data/maps/PowerPlant/scripts.pory"
	case PLANT_TURBINE_CALM, PowerPlant_EventScript_Turbine_3
# 92 "data/maps/PowerPlant/scripts.pory"
	case PLANT_TURBINE_TURNING, PowerPlant_EventScript_Turbine_4
# 94 "data/maps/PowerPlant/scripts.pory"
	case PLANT_TURBINE_STARTED, PowerPlant_EventScript_Turbine_5
PowerPlant_EventScript_Turbine_1:
# 100 "data/maps/PowerPlant/scripts.pory"
	releaseall
	end

PowerPlant_EventScript_Turbine_3:
# 91 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Turbine_Text_0
	goto PowerPlant_EventScript_Turbine_1

PowerPlant_EventScript_Turbine_4:
# 93 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Turbine_Text_1
	goto PowerPlant_EventScript_Turbine_1

PowerPlant_EventScript_Turbine_5:
# 95 "data/maps/PowerPlant/scripts.pory"
	playse SE_SWITCH
# 96 "data/maps/PowerPlant/scripts.pory"
	delay 16
# 97 "data/maps/PowerPlant/scripts.pory"
	playse SE_M_GUST
# 98 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Turbine_Text_2
	goto PowerPlant_EventScript_Turbine_1


PowerPlant_EventScript_Transformer::
# 105 "data/maps/PowerPlant/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_lt PowerPlant_EventScript_Transformer_1
# 108 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Transformer_Text_1, MSGBOX_SIGN
	return

PowerPlant_EventScript_Transformer_1:
# 106 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Transformer_Text_0, MSGBOX_SIGN
	return


PowerPlant_EventScript_MoExplains::
# 115 "data/maps/PowerPlant/scripts.pory"
	lockall
# 116 "data/maps/PowerPlant/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
# 117 "data/maps/PowerPlant/scripts.pory"
	playse SE_PIN
# 118 "data/maps/PowerPlant/scripts.pory"
	applymovement LOCALID_POWER_PLANT_MO, Common_Movement_ExclamationMark
# 119 "data/maps/PowerPlant/scripts.pory"
	waitmovement 0
# 120 "data/maps/PowerPlant/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 121 "data/maps/PowerPlant/scripts.pory"
	switch VAR_0x8004
# 122 "data/maps/PowerPlant/scripts.pory"
	case 41, PowerPlant_EventScript_MoExplains_3
# 123 "data/maps/PowerPlant/scripts.pory"
	case 42, PowerPlant_EventScript_MoExplains_4
# 124 "data/maps/PowerPlant/scripts.pory"
	applymovement LOCALID_POWER_PLANT_MO, PowerPlant_Movement_MoToNearSide
PowerPlant_EventScript_MoExplains_1:
# 126 "data/maps/PowerPlant/scripts.pory"
	waitmovement 0
# 127 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_MoExplains_Text_0
# 128 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_MoExplains_Text_1
# 129 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_MoExplains_Text_2
# 130 "data/maps/PowerPlant/scripts.pory"
	closemessage
# 131 "data/maps/PowerPlant/scripts.pory"
	applymovement LOCALID_POWER_PLANT_MO, PowerPlant_Movement_MoGoes
# 132 "data/maps/PowerPlant/scripts.pory"
	waitmovement 0
# 133 "data/maps/PowerPlant/scripts.pory"
	removeobject LOCALID_POWER_PLANT_MO
# 134 "data/maps/PowerPlant/scripts.pory"
	setflag FLAG_TEMP_13
# 135 "data/maps/PowerPlant/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_MO_SPOKEN
# 136 "data/maps/PowerPlant/scripts.pory"
	releaseall
	end

PowerPlant_EventScript_MoExplains_3:
# 122 "data/maps/PowerPlant/scripts.pory"
	applymovement LOCALID_POWER_PLANT_MO, PowerPlant_Movement_MoToFarSide
	goto PowerPlant_EventScript_MoExplains_1

PowerPlant_EventScript_MoExplains_4:
# 123 "data/maps/PowerPlant/scripts.pory"
	applymovement LOCALID_POWER_PLANT_MO, PowerPlant_Movement_MoToMiddle
	goto PowerPlant_EventScript_MoExplains_1


PowerPlant_EventScript_Mo::
# 141 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Mo_Text_0, MSGBOX_NPC
	return


# 144 "data/maps/PowerPlant/scripts.pory"
PowerPlant_Movement_MoToFarSide:
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 144 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
	step_end

# 145 "data/maps/PowerPlant/scripts.pory"
PowerPlant_Movement_MoToMiddle:
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 145 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
	step_end

# 146 "data/maps/PowerPlant/scripts.pory"
PowerPlant_Movement_MoToNearSide:
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_left
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
# 146 "data/maps/PowerPlant/scripts.pory"
	walk_fast_up
	step_end

# 147 "data/maps/PowerPlant/scripts.pory"
PowerPlant_Movement_MoGoes:
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_down
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_down
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_down
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_down
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
# 147 "data/maps/PowerPlant/scripts.pory"
	walk_fast_right
	step_end

PowerPlant_EventScript_Npc1::
# 152 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


PowerPlant_EventScript_Npc2::
# 156 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


PowerPlant_EventScript_QuayWorker::
# 160 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_QuayWorker_Text_0, MSGBOX_NPC
	return


PowerPlant_EventScript_SwitchyardWorker::
# 164 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_SwitchyardWorker_Text_0, MSGBOX_NPC
	return


PowerPlant_EventScript_BeachMan::
# 168 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_BeachMan_Text_0, MSGBOX_NPC
	return


PowerPlant_EventScript_Raju::
# 174 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_RAJU, PowerPlant_Text_RajuIntro, PowerPlant_Text_RajuDefeat
# 175 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Raju_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Mervyn::
# 182 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_MERVYN, PowerPlant_Text_MervynIntro, PowerPlant_Text_MervynDefeat
# 183 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Mervyn_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Bala::
# 190 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_BALA, PowerPlant_Text_BalaIntro, PowerPlant_Text_BalaDefeat
# 191 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Bala_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Zack::
# 198 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_ZACK, PowerPlant_Text_ZackIntro, PowerPlant_Text_ZackDefeat
# 199 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Zack_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Aloysius::
# 206 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_ALOYSIUS, PowerPlant_Text_AloysiusIntro, PowerPlant_Text_AloysiusDefeat
# 207 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Aloysius_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Sabri::
# 214 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_SABRI, PowerPlant_Text_SabriIntro, PowerPlant_Text_SabriDefeat
# 215 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Sabri_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Goh::
# 222 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_GOH, PowerPlant_Text_GohIntro, PowerPlant_Text_GohDefeat
# 223 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Goh_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Murali::
# 230 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_MURALI, PowerPlant_Text_MuraliIntro, PowerPlant_Text_MuraliDefeat
# 231 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Murali_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Hakim::
# 238 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_HAKIM, PowerPlant_Text_HakimIntro, PowerPlant_Text_HakimDefeat
# 239 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Hakim_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_Cuthbert::
# 246 "data/maps/PowerPlant/scripts.pory"
	trainerbattle_single TRAINER_CUTHBERT, PowerPlant_Text_CuthbertIntro, PowerPlant_Text_CuthbertDefeat
# 247 "data/maps/PowerPlant/scripts.pory"
	msgbox PowerPlant_EventScript_Cuthbert_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_EventScript_TownSign_Text_0:
# 20 "data/maps/PowerPlant/scripts.pory"
	.string "Power Plant\n"
	.string "“Senoko City Wind Power Plant.”$"

PowerPlant_EventScript_StationDoor_Text_0:
# 30 "data/maps/PowerPlant/scripts.pory"
	.string "SWITCHING STATION\n"
	.string "Staff only. The door is locked.$"

PowerPlant_EventScript_StationDoor_Text_1:
# 31 "data/maps/PowerPlant/scripts.pory"
	.string "SWITCHING STATION\n"
	.string "The door has no power.$"

PowerPlant_EventScript_StationDoor_Text_2:
# 32 "data/maps/PowerPlant/scripts.pory"
	.string "SWITCHING STATION\n"
	.string "The door is open.$"

PowerPlant_EventScript_HallDoor_Text_0:
# 44 "data/maps/PowerPlant/scripts.pory"
	.string "GENERATING HALL\n"
	.string "Staff only. The door is locked.$"

PowerPlant_EventScript_HallDoor_Text_1:
# 45 "data/maps/PowerPlant/scripts.pory"
	.string "GENERATING HALL\n"
	.string "The door has no power.$"

PowerPlant_EventScript_HallDoor_Text_2:
# 46 "data/maps/PowerPlant/scripts.pory"
	.string "GENERATING HALL\n"
	.string "The door has power. (The Hall isn't built\l"
	.string "yet.)$"

PowerPlant_EventScript_Board_Text_0:
# 57 "data/maps/PowerPlant/scripts.pory"
	.string "It's a power board. Its light is a steady\n"
	.string "blue.$"

PowerPlant_EventScript_Board_Text_1:
# 62 "data/maps/PowerPlant/scripts.pory"
	.string "{STR_VAR_3}\nThe {STR_VAR_1} needs {STR_VAR_2} MW.$"

PowerPlant_EventScript_Board_Text_2:
# 65 "data/maps/PowerPlant/scripts.pory"
	.string "Using power now:\n{STR_VAR_1}.$"

PowerPlant_EventScript_Board_Text_3:
# 70 "data/maps/PowerPlant/scripts.pory"
	.string "{STR_VAR_3}\nPower the {STR_VAR_1}? ({STR_VAR_2} MW)$"

PowerPlant_EventScript_Board_Text_4:
# 72 "data/maps/PowerPlant/scripts.pory"
	.string "{STR_VAR_3}\nCut the {STR_VAR_1}'s {STR_VAR_2} MW?$"

PowerPlant_EventScript_Turbine_Text_0:
# 91 "data/maps/PowerPlant/scripts.pory"
	.string "The turbine is turning.\nIt makes {STR_VAR_1} MW.$"

PowerPlant_EventScript_Turbine_Text_1:
# 93 "data/maps/PowerPlant/scripts.pory"
	.string "The turbine is turning well.\nIt adds {STR_VAR_1} MW to the grid.$"

PowerPlant_EventScript_Turbine_Text_2:
# 98 "data/maps/PowerPlant/scripts.pory"
	.string "The brake is off.\nThe turbine adds {STR_VAR_1} MW to the grid!$"

PowerPlant_EventScript_Transformer_Text_0:
# 106 "data/maps/PowerPlant/scripts.pory"
	.string "The transformer hums.$"

PowerPlant_EventScript_Transformer_Text_1:
# 108 "data/maps/PowerPlant/scripts.pory"
	.string "It's burnt right through.$"

PowerPlant_EventScript_MoExplains_Text_0:
# 127 "data/maps/PowerPlant/scripts.pory"
	.string "Mo: You came! Good. That transformer\n"
	.string "didn't fail. Somebody made it.\p"
	.string "Every turbine has stopped, and every\n"
	.string "gate has shut. You beat my Gym, so you\l"
	.string "know how this goes.$"

PowerPlant_EventScript_MoExplains_Text_1:
# 128 "data/maps/PowerPlant/scripts.pory"
	.string "Mo: Let the brake off a turbine and it\n"
	.string "feeds the grid. Then share that out at\l"
	.string "the boards. A thing works while it has\l"
	.string "power, and no longer.\p"
	.string "The Generating Hall needs 4 MW.$"

PowerPlant_EventScript_MoExplains_Text_2:
# 129 "data/maps/PowerPlant/scripts.pory"
	.string "Mo: I'm going over the fence. My knees\n"
	.string "can do that once, so you'll have to do it\l"
	.string "the proper way. See you at the Hall!$"

PowerPlant_EventScript_Mo_Text_0:
# 141 "data/maps/PowerPlant/scripts.pory"
	.string "Mo: Not like this. Come round by the\n"
	.string "path.$"

PowerPlant_EventScript_Npc1_Text_0:
# 152 "data/maps/PowerPlant/scripts.pory"
	.string "The turbines feed straight into Mo's\n"
	.string "grid. When the wind drops, his Electric\l"
	.string "Pokémon pick up the slack.$"

PowerPlant_EventScript_Npc2_Text_0:
# 156 "data/maps/PowerPlant/scripts.pory"
	.string "Voltorb keep rolling in from the hills.\n"
	.string "We think the hum of the generators\l"
	.string "attracts them.$"

PowerPlant_EventScript_QuayWorker_Text_0:
# 160 "data/maps/PowerPlant/scripts.pory"
	.string "Blades, bolts, cable drums. It all comes\n"
	.string "in by sea and leaves from this quay.$"

PowerPlant_EventScript_SwitchyardWorker_Text_0:
# 164 "data/maps/PowerPlant/scripts.pory"
	.string "Every light in Tosa goes through this\n"
	.string "yard. Please don't lean on anything\l"
	.string "that buzzes.$"

PowerPlant_EventScript_BeachMan_Text_0:
# 168 "data/maps/PowerPlant/scripts.pory"
	.string "It's the only bit of beach here. I come\n"
	.string "to watch the turbines go round.$"

PowerPlant_EventScript_Raju_Text_0:
# 175 "data/maps/PowerPlant/scripts.pory"
	.string "See the turbine by the road? Let its\n"
	.string "brake off and you'll have 1 MW.\p"
	.string "That's enough for one gate, and only\n"
	.string "one.$"

PowerPlant_EventScript_Mervyn_Text_0:
# 183 "data/maps/PowerPlant/scripts.pory"
	.string "The turbine behind the basin has\n"
	.string "stopped too. The only way to it is over\l"
	.string "the beams.\p"
	.string "Go slowly. The water's cold.$"

PowerPlant_EventScript_Bala_Text_0:
# 191 "data/maps/PowerPlant/scripts.pory"
	.string "The boards are Mo's design. A gate\n"
	.string "stays open while its board has power,\l"
	.string "and shuts when you cut it.\p"
	.string "You get every megawatt back.$"

PowerPlant_EventScript_Zack_Text_0:
# 199 "data/maps/PowerPlant/scripts.pory"
	.string "That big one's worth 2 MW. Start it up,\n"
	.string "would you? My album needs the hum.$"

PowerPlant_EventScript_Aloysius_Text_0:
# 207 "data/maps/PowerPlant/scripts.pory"
	.string "The Pachirisu were all chattering\n"
	.string "before the bang. I should have\l"
	.string "listened.$"

PowerPlant_EventScript_Sabri_Text_0:
# 215 "data/maps/PowerPlant/scripts.pory"
	.string "There's a turbine at the end of the\n"
	.string "mole, out along a beam. 1 MW.\p"
	.string "The wind's strong out there. Lean into\n"
	.string "it.$"

PowerPlant_EventScript_Goh_Text_0:
# 223 "data/maps/PowerPlant/scripts.pory"
	.string "Something in the Generating Hall is\n"
	.string "drawing power it shouldn't.\p"
	.string "The Switching Station door needs 2 MW.\n"
	.string "Cut a gate behind you if you're short.$"

PowerPlant_EventScript_Murali_Text_0:
# 231 "data/maps/PowerPlant/scripts.pory"
	.string "The Yard gate is north of here. It needs\n"
	.string "2 MW, and the Hall door needs 4.\p"
	.string "The big turbine on the headland will\n"
	.string "help.$"

PowerPlant_EventScript_Hakim_Text_0:
# 239 "data/maps/PowerPlant/scripts.pory"
	.string "Get this one turning and I can plug in\n"
	.string "again. It's 2 MW. I only need a bit.$"

PowerPlant_EventScript_Cuthbert_Text_0:
# 247 "data/maps/PowerPlant/scripts.pory"
	.string "I only came to photograph the\n"
	.string "transformers. Yard 3 is the best one.$"

PowerPlant_Text_RajuIntro::
# 178 "data/maps/PowerPlant/scripts.pory"
	.string "Stop there! Somebody walked in here\n"
	.string "dressed as a contractor, and now half\l"
	.string "the plant's on fire!$"

PowerPlant_Text_RajuDefeat::
# 179 "data/maps/PowerPlant/scripts.pory"
	.string "All right. You don't battle like a\n"
	.string "saboteur.$"

PowerPlant_Text_MervynIntro::
# 186 "data/maps/PowerPlant/scripts.pory"
	.string "I've counted everyone on this shift\n"
	.string "twice. You weren't on it!$"

PowerPlant_Text_MervynDefeat::
# 187 "data/maps/PowerPlant/scripts.pory"
	.string "You're with Mo? You could have opened\n"
	.string "with that.$"

PowerPlant_Text_BalaIntro::
# 194 "data/maps/PowerPlant/scripts.pory"
	.string "Contractor? Show me your pass!$"

PowerPlant_Text_BalaDefeat::
# 195 "data/maps/PowerPlant/scripts.pory"
	.string "No pass, but good manners.$"

PowerPlant_Text_ZackIntro::
# 202 "data/maps/PowerPlant/scripts.pory"
	.string "I was recording the turbines. Then the\n"
	.string "bang! Then nothing! Now there's you!$"

PowerPlant_Text_ZackDefeat::
# 203 "data/maps/PowerPlant/scripts.pory"
	.string "Great solo. Shame about the silence.$"

PowerPlant_Text_AloysiusIntro::
# 210 "data/maps/PowerPlant/scripts.pory"
	.string "I collect Pokémon that like the weather\n"
	.string "here. Care to see?$"

PowerPlant_Text_AloysiusDefeat::
# 211 "data/maps/PowerPlant/scripts.pory"
	.string "Oh, a change in the wind.$"

PowerPlant_Text_SabriIntro::
# 218 "data/maps/PowerPlant/scripts.pory"
	.string "Nobody goes near that mole. The last\n"
	.string "people who did had wire cutters!$"

PowerPlant_Text_SabriDefeat::
# 219 "data/maps/PowerPlant/scripts.pory"
	.string "You've got no wire cutters. Sorry.$"

PowerPlant_Text_GohIntro::
# 226 "data/maps/PowerPlant/scripts.pory"
	.string "My instruments say the load is climbing.\n"
	.string "With everything switched off! Explain\l"
	.string "that!$"

PowerPlant_Text_GohDefeat::
# 227 "data/maps/PowerPlant/scripts.pory"
	.string "You can't explain it either. Right.$"

PowerPlant_Text_MuraliIntro::
# 234 "data/maps/PowerPlant/scripts.pory"
	.string "This yard's live! Who let you through?$"

PowerPlant_Text_MuraliDefeat::
# 235 "data/maps/PowerPlant/scripts.pory"
	.string "The Station let you through? Then it's\n"
	.string "working. Good.$"

PowerPlant_Text_HakimIntro::
# 242 "data/maps/PowerPlant/scripts.pory"
	.string "No power, no amp. No amp, no gig. So I'm\n"
	.string "battling!$"

PowerPlant_Text_HakimDefeat::
# 243 "data/maps/PowerPlant/scripts.pory"
	.string "Unplugged!$"

PowerPlant_Text_CuthbertIntro::
# 250 "data/maps/PowerPlant/scripts.pory"
	.string "A matched pair! Positive and negative!\n"
	.string "Do have a look.$"

PowerPlant_Text_CuthbertDefeat::
# 251 "data/maps/PowerPlant/scripts.pory"
	.string "Neutral, I suppose.$"
