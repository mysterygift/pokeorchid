PowerPlant_Basement_MapScripts::
# 5 "data/maps/PowerPlant_Basement/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PowerPlant_Basement_OnTransition
# 6 "data/maps/PowerPlant_Basement/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PowerPlant_OnLoad
	.byte 0


PowerPlant_Basement_OnTransition::
# 10 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_Init
# 11 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge PowerPlant_Basement_OnTransition_2
PowerPlant_Basement_OnTransition_1:
	end

PowerPlant_Basement_OnTransition_2:
# 12 "data/maps/PowerPlant_Basement/scripts.pory"
	savebgm MUS_ABANDONED_SHIP
	goto PowerPlant_Basement_OnTransition_1


PowerPlant_Basement_EventScript_Breaker::
# 20 "data/maps/PowerPlant_Basement/scripts.pory"
	lockall
# 21 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_ReadBreaker
# 22 "data/maps/PowerPlant_Basement/scripts.pory"
	switch VAR_RESULT
# 23 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BREAKER_LEAVE, PowerPlant_Basement_EventScript_Breaker_3
# 27 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BREAKER_CONNECT, PowerPlant_Basement_EventScript_Breaker_4
# 29 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BREAKER_CUT, PowerPlant_Basement_EventScript_Breaker_5
PowerPlant_Basement_EventScript_Breaker_1:
# 32 "data/maps/PowerPlant_Basement/scripts.pory"
	closemessage
# 33 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PowerPlant_Basement_EventScript_Breaker_7
# 37 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_SWITCH
# 38 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 12
# 39 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SHELLY
	goto_if_eq PowerPlant_Basement_EventScript_Breaker_10
PowerPlant_Basement_EventScript_Breaker_9:
# 42 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_ThrowBreaker
# 43 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_M_THUNDERBOLT2
# 44 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 30
# 45 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_ReadBreaker
# 46 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_RESULT, PLANT_BREAKER_CUT
	goto_if_eq PowerPlant_Basement_EventScript_Breaker_13
# 55 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_gt PowerPlant_Basement_EventScript_Breaker_20
PowerPlant_Basement_EventScript_Breaker_19:
# 58 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_gt PowerPlant_Basement_EventScript_Breaker_24
PowerPlant_Basement_EventScript_Breaker_12:
# 63 "data/maps/PowerPlant_Basement/scripts.pory"
	releaseall
	end

PowerPlant_Basement_EventScript_Breaker_3:
# 24 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Breaker_Text_0
# 25 "data/maps/PowerPlant_Basement/scripts.pory"
	releaseall
	end

PowerPlant_Basement_EventScript_Breaker_4:
# 28 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Breaker_Text_1, MSGBOX_YESNO
	goto PowerPlant_Basement_EventScript_Breaker_1

PowerPlant_Basement_EventScript_Breaker_5:
# 30 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Breaker_Text_2, MSGBOX_YESNO
	goto PowerPlant_Basement_EventScript_Breaker_1

PowerPlant_Basement_EventScript_Breaker_7:
# 34 "data/maps/PowerPlant_Basement/scripts.pory"
	releaseall
	end

PowerPlant_Basement_EventScript_Breaker_10:
# 40 "data/maps/PowerPlant_Basement/scripts.pory"
	goto PowerPlant_Basement_EventScript_Saved
	goto PowerPlant_Basement_EventScript_Breaker_9

PowerPlant_Basement_EventScript_Breaker_13:
# 47 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_gt PowerPlant_Basement_EventScript_Breaker_17
PowerPlant_Basement_EventScript_Breaker_16:
# 50 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_gt PowerPlant_Basement_EventScript_Breaker_22
	goto PowerPlant_Basement_EventScript_Breaker_12

PowerPlant_Basement_EventScript_Breaker_17:
# 48 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Breaker_Text_3
	goto PowerPlant_Basement_EventScript_Breaker_16

PowerPlant_Basement_EventScript_Breaker_20:
# 56 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Breaker_Text_5
	goto PowerPlant_Basement_EventScript_Breaker_19

PowerPlant_Basement_EventScript_Breaker_22:
# 51 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_TRUCK_DOOR
# 52 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Breaker_Text_4
	goto PowerPlant_Basement_EventScript_Breaker_12

PowerPlant_Basement_EventScript_Breaker_24:
# 59 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_TRUCK_DOOR
# 60 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Breaker_Text_6
	goto PowerPlant_Basement_EventScript_Breaker_12


PowerPlant_Basement_EventScript_Block::
# 68 "data/maps/PowerPlant_Basement/scripts.pory"
	lockall
# 69 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_ReadBlock
# 70 "data/maps/PowerPlant_Basement/scripts.pory"
	switch VAR_RESULT
# 71 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BLOCK_ARC, PowerPlant_Basement_EventScript_Block_3
# 73 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BLOCK_ARC_OUT, PowerPlant_Basement_EventScript_Block_4
# 75 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BLOCK_DOOR_DOWN, PowerPlant_Basement_EventScript_Block_5
# 77 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BLOCK_DOOR_UP, PowerPlant_Basement_EventScript_Block_6
# 79 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BLOCK_WEDGED, PowerPlant_Basement_EventScript_Block_7
# 81 "data/maps/PowerPlant_Basement/scripts.pory"
	case PLANT_BLOCK_DEAD, PowerPlant_Basement_EventScript_Block_8
PowerPlant_Basement_EventScript_Block_1:
# 84 "data/maps/PowerPlant_Basement/scripts.pory"
	releaseall
	end

PowerPlant_Basement_EventScript_Block_3:
# 72 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Block_Text_0
	goto PowerPlant_Basement_EventScript_Block_1

PowerPlant_Basement_EventScript_Block_4:
# 74 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Block_Text_1
	goto PowerPlant_Basement_EventScript_Block_1

PowerPlant_Basement_EventScript_Block_5:
# 76 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Block_Text_2
	goto PowerPlant_Basement_EventScript_Block_1

PowerPlant_Basement_EventScript_Block_6:
# 78 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Block_Text_3
	goto PowerPlant_Basement_EventScript_Block_1

PowerPlant_Basement_EventScript_Block_7:
# 80 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Block_Text_4
	goto PowerPlant_Basement_EventScript_Block_1

PowerPlant_Basement_EventScript_Block_8:
# 82 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Block_Text_5
	goto PowerPlant_Basement_EventScript_Block_1


PowerPlant_Basement_EventScript_InkaBreaker::
# 89 "data/maps/PowerPlant_Basement/scripts.pory"
	lockall
# 90 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_SWITCH
# 91 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 20
# 92 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge PowerPlant_Basement_EventScript_InkaBreaker_2
# 95 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_InkaBreaker_Text_1
PowerPlant_Basement_EventScript_InkaBreaker_1:
# 97 "data/maps/PowerPlant_Basement/scripts.pory"
	releaseall
	end

PowerPlant_Basement_EventScript_InkaBreaker_2:
# 93 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_InkaBreaker_Text_0
	goto PowerPlant_Basement_EventScript_InkaBreaker_1


PowerPlant_Basement_EventScript_InkaCable::
# 102 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_InkaCable_Text_0, MSGBOX_SIGN
	return


PowerPlant_Basement_EventScript_Scientist::
# 108 "data/maps/PowerPlant_Basement/scripts.pory"
	lock
# 109 "data/maps/PowerPlant_Basement/scripts.pory"
	faceplayer
# 110 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SHELLY
	goto_if_ge PowerPlant_Basement_EventScript_Scientist_2
# 113 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_AreDoorsWedged
# 114 "data/maps/PowerPlant_Basement/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PowerPlant_Basement_EventScript_Scientist_5
# 116 "data/maps/PowerPlant_Basement/scripts.pory"
	goto_if_unset FLAG_TEMP_14, PowerPlant_Basement_EventScript_Scientist_6
# 121 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Scientist_Text_4
PowerPlant_Basement_EventScript_Scientist_1:
# 124 "data/maps/PowerPlant_Basement/scripts.pory"
	closemessage
# 125 "data/maps/PowerPlant_Basement/scripts.pory"
	call Common_EventScript_OutOfCenterPartyHeal
# 126 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Scientist_Text_5
# 127 "data/maps/PowerPlant_Basement/scripts.pory"
	release
	end

PowerPlant_Basement_EventScript_Scientist_2:
# 111 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Scientist_Text_0
	goto PowerPlant_Basement_EventScript_Scientist_1

PowerPlant_Basement_EventScript_Scientist_5:
# 115 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Scientist_Text_1
	goto PowerPlant_Basement_EventScript_Scientist_1

PowerPlant_Basement_EventScript_Scientist_6:
# 117 "data/maps/PowerPlant_Basement/scripts.pory"
	setflag FLAG_TEMP_14
# 118 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Scientist_Text_2
# 119 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Scientist_Text_3
	goto PowerPlant_Basement_EventScript_Scientist_1


PowerPlant_Basement_EventScript_LobbyGrunt::
# 134 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_2, PowerPlant_Basement_Text_LobbyIntro, PowerPlant_Basement_Text_LobbyDefeat
# 135 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_LobbyGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_ControlGrunt::
# 142 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_3, PowerPlant_Basement_Text_ControlIntro, PowerPlant_Basement_Text_ControlDefeat
# 143 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_ControlGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_GalleryWestGrunt::
# 150 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_4, PowerPlant_Basement_Text_GalleryWestIntro, PowerPlant_Basement_Text_GalleryWestDefeat
# 151 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_GalleryWestGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_GalleryEastGrunt::
# 158 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_5, PowerPlant_Basement_Text_GalleryEastIntro, PowerPlant_Basement_Text_GalleryEastDefeat
# 159 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_GalleryEastGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_TransformerGrunt::
# 166 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_6, PowerPlant_Basement_Text_TransformerIntro, PowerPlant_Basement_Text_TransformerDefeat
# 167 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_TransformerGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_SwitchgearGrunt::
# 174 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_7, PowerPlant_Basement_Text_SwitchgearIntro, PowerPlant_Basement_Text_SwitchgearDefeat
# 175 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_SwitchgearGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_BatteryGrunt::
# 182 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_8, PowerPlant_Basement_Text_BatteryIntro, PowerPlant_Basement_Text_BatteryDefeat
# 183 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_BatteryGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_PumpGrunt::
# 190 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_9, PowerPlant_Basement_Text_PumpIntro, PowerPlant_Basement_Text_PumpDefeat
# 191 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_PumpGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_StoresGrunt::
# 198 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_10, PowerPlant_Basement_Text_StoresIntro, PowerPlant_Basement_Text_StoresDefeat
# 199 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_StoresGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_StashGrunt::
# 206 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_11, PowerPlant_Basement_Text_StashIntro, PowerPlant_Basement_Text_StashDefeat
# 207 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_StashGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Basement_EventScript_TunnelGrunt::
# 214 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_TunnelGrunt_Text_0, MSGBOX_NPC
	return


PowerPlant_Basement_EventScript_ChamberGrunt::
# 218 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_ChamberGrunt_Text_0, MSGBOX_NPC
	return


PowerPlant_Basement_EventScript_Shelly::
	end


PowerPlant_Basement_EventScript_MeetShelly::
# 228 "data/maps/PowerPlant_Basement/scripts.pory"
	lockall
# 229 "data/maps/PowerPlant_Basement/scripts.pory"
	playbgm MUS_ENCOUNTER_AQUA, FALSE
# 230 "data/maps/PowerPlant_Basement/scripts.pory"
	applymovement LOCALID_PLAYER, PowerPlant_Basement_Movement_WalkUpToShelly
# 231 "data/maps/PowerPlant_Basement/scripts.pory"
	waitmovement 0
# 232 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 30
# 233 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_MeetShelly_Text_0
# 234 "data/maps/PowerPlant_Basement/scripts.pory"
	applymovement LOCALID_PLANT_BASEMENT_SHELLY, Common_Movement_WalkInPlaceFasterDown
# 235 "data/maps/PowerPlant_Basement/scripts.pory"
	waitmovement 0
# 236 "data/maps/PowerPlant_Basement/scripts.pory"
	applymovement LOCALID_PLANT_BASEMENT_SHELLY, Common_Movement_ExclamationMark
# 237 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_PIN
# 238 "data/maps/PowerPlant_Basement/scripts.pory"
	waitmovement 0
# 239 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 30
# 240 "data/maps/PowerPlant_Basement/scripts.pory"
	goto_if_set FLAG_NIGHT_SAFARI_BUST_DONE, PowerPlant_Basement_EventScript_MeetShelly_2
# 243 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_MeetShelly_Text_2
PowerPlant_Basement_EventScript_MeetShelly_1:
# 245 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_MeetShelly_Text_3
# 246 "data/maps/PowerPlant_Basement/scripts.pory"
	trainerbattle_no_intro TRAINER_POWER_PLANT_SHELLY, PowerPlant_Basement_Text_ShellyDefeat
# 247 "data/maps/PowerPlant_Basement/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_SHELLY
# 248 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_Repaint
# 249 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_TRUCK_DOOR
# 250 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 40
# 251 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_MeetShelly_Text_4
# 252 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_MeetShelly_Text_5
# 253 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_MeetShelly_Text_6
# 254 "data/maps/PowerPlant_Basement/scripts.pory"
	closemessage
# 255 "data/maps/PowerPlant_Basement/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 256 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_EXIT
# 257 "data/maps/PowerPlant_Basement/scripts.pory"
	setflag FLAG_TEMP_12
# 258 "data/maps/PowerPlant_Basement/scripts.pory"
	removeobject LOCALID_PLANT_BASEMENT_SHELLY
# 259 "data/maps/PowerPlant_Basement/scripts.pory"
	removeobject LOCALID_PLANT_BASEMENT_GRUNT_1
# 260 "data/maps/PowerPlant_Basement/scripts.pory"
	removeobject LOCALID_PLANT_BASEMENT_GRUNT_2
# 261 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 40
# 262 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_EXIT
# 263 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 40
# 264 "data/maps/PowerPlant_Basement/scripts.pory"
	fadedefaultbgm
# 265 "data/maps/PowerPlant_Basement/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 266 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_MeetShelly_Text_7
# 267 "data/maps/PowerPlant_Basement/scripts.pory"
	releaseall
	end

PowerPlant_Basement_EventScript_MeetShelly_2:
# 241 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_MeetShelly_Text_1
	goto PowerPlant_Basement_EventScript_MeetShelly_1


PowerPlant_Basement_EventScript_Saved::
# 275 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_ThrowBreaker
# 276 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_M_THUNDERBOLT2
# 277 "data/maps/PowerPlant_Basement/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 278 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_HideSprites
# 279 "data/maps/PowerPlant_Basement/scripts.pory"
	setvar VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
# 280 "data/maps/PowerPlant_Basement/scripts.pory"
	setflag FLAG_POWER_PLANT_SAVED
# 281 "data/maps/PowerPlant_Basement/scripts.pory"
	settrainstation TRAIN_STATION_INKA_CITY, TRAIN_ACCESS_OPEN
# 282 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_Repaint
# 283 "data/maps/PowerPlant_Basement/scripts.pory"
	fadeoutbgm 0
# 284 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 30
# 285 "data/maps/PowerPlant_Basement/scripts.pory"
	callnative PowerPlant_ShowSprites
# 286 "data/maps/PowerPlant_Basement/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 287 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_ELEVATOR
# 288 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 60
# 289 "data/maps/PowerPlant_Basement/scripts.pory"
	playbgm MUS_ABANDONED_SHIP, TRUE
# 290 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Saved_Text_0
# 291 "data/maps/PowerPlant_Basement/scripts.pory"
	closemessage
# 292 "data/maps/PowerPlant_Basement/scripts.pory"
	clearflag FLAG_TEMP_13
# 293 "data/maps/PowerPlant_Basement/scripts.pory"
	addobject LOCALID_PLANT_BASEMENT_MO
# 294 "data/maps/PowerPlant_Basement/scripts.pory"
	applymovement LOCALID_PLANT_BASEMENT_MO, PowerPlant_Basement_Movement_MoRunsIn
# 295 "data/maps/PowerPlant_Basement/scripts.pory"
	waitmovement 0
# 296 "data/maps/PowerPlant_Basement/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 297 "data/maps/PowerPlant_Basement/scripts.pory"
	waitmovement 0
# 298 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Saved_Text_1
# 299 "data/maps/PowerPlant_Basement/scripts.pory"
	applymovement LOCALID_PLANT_BASEMENT_MO, PowerPlant_Basement_Movement_MoLooksAtInka
# 300 "data/maps/PowerPlant_Basement/scripts.pory"
	waitmovement 0
# 301 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 30
# 302 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Saved_Text_2
# 303 "data/maps/PowerPlant_Basement/scripts.pory"
	closemessage
# 304 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_PIN
# 305 "data/maps/PowerPlant_Basement/scripts.pory"
	applymovement LOCALID_PLANT_BASEMENT_MO, Common_Movement_WalkInPlaceFasterLeft
# 306 "data/maps/PowerPlant_Basement/scripts.pory"
	waitmovement 0
# 307 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Saved_Text_3
# 308 "data/maps/PowerPlant_Basement/scripts.pory"
	msgbox PowerPlant_Basement_EventScript_Saved_Text_4
# 309 "data/maps/PowerPlant_Basement/scripts.pory"
	closemessage
# 310 "data/maps/PowerPlant_Basement/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 311 "data/maps/PowerPlant_Basement/scripts.pory"
	playse SE_ELEVATOR
# 312 "data/maps/PowerPlant_Basement/scripts.pory"
	delay 60
# 313 "data/maps/PowerPlant_Basement/scripts.pory"
	setflag FLAG_TEMP_13
# 314 "data/maps/PowerPlant_Basement/scripts.pory"
	warpsilent MAP_POWER_PLANT, 69, 15
# 315 "data/maps/PowerPlant_Basement/scripts.pory"
	waitstate
# 316 "data/maps/PowerPlant_Basement/scripts.pory"
	releaseall
	end


PowerPlant_Basement_EventScript_Mo::
	end


# 324 "data/maps/PowerPlant_Basement/scripts.pory"
PowerPlant_Basement_Movement_WalkUpToShelly:
# 325 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_up
# 325 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_up
# 325 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_up
# 325 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_up
# 325 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_up
# 325 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_up
# 325 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_up
	step_end

# 328 "data/maps/PowerPlant_Basement/scripts.pory"
PowerPlant_Basement_Movement_MoRunsIn:
# 329 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_fast_up
# 329 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_fast_up
# 329 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_fast_up
# 329 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_fast_up
# 329 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_fast_up
# 329 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_fast_up
# 330 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_fast_left
# 330 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_fast_left
	step_end

# 333 "data/maps/PowerPlant_Basement/scripts.pory"
PowerPlant_Basement_Movement_MoLooksAtInka:
# 334 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_right
# 334 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_right
# 335 "data/maps/PowerPlant_Basement/scripts.pory"
	walk_in_place_faster_up
	step_end

PowerPlant_Basement_EventScript_Breaker_Text_0:
# 24 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "The line to {STR_VAR_1} is live.\nBest leave it alone.$"

PowerPlant_Basement_EventScript_Breaker_Text_1:
# 28 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "{STR_VAR_3}\nSend {STR_VAR_2} MW to\l{STR_VAR_1}?$"

PowerPlant_Basement_EventScript_Breaker_Text_2:
# 30 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "{STR_VAR_3}\nTake {STR_VAR_2} MW back from\l{STR_VAR_1}?$"

PowerPlant_Basement_EventScript_Breaker_Text_3:
# 48 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Somewhere, an arc sputters and goes\n"
	.string "out.$"

PowerPlant_Basement_EventScript_Breaker_Text_4:
# 52 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Somewhere, a blast door drops.$"

PowerPlant_Basement_EventScript_Breaker_Text_5:
# 56 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Somewhere, an arc crackles into life.$"

PowerPlant_Basement_EventScript_Breaker_Text_6:
# 60 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Somewhere, a blast door grinds up.$"

PowerPlant_Basement_EventScript_Block_Text_0:
# 72 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "{STR_VAR_3}\nThe arc jumps at {STR_VAR_1} MW or more.$"

PowerPlant_Basement_EventScript_Block_Text_1:
# 74 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "{STR_VAR_3}\nThe posts are quiet. An arc jumps here\lat {STR_VAR_1} MW or more.$"

PowerPlant_Basement_EventScript_Block_Text_2:
# 76 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "{STR_VAR_3}\nThe blast door needs {STR_VAR_1} MW or\lmore to stay up.$"

PowerPlant_Basement_EventScript_Block_Text_3:
# 78 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "{STR_VAR_3}\nThe blast door stays up at {STR_VAR_1} MW\lor more.$"

PowerPlant_Basement_EventScript_Block_Text_4:
# 80 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Somebody has wedged the blast door\n"
	.string "open with an office chair.$"

PowerPlant_Basement_EventScript_Block_Text_5:
# 82 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "It has no power, and it isn't in the way.$"

PowerPlant_Basement_EventScript_InkaBreaker_Text_0:
# 93 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "INKA CITY\n"
	.string "The breaker clicks, and nothing\l"
	.string "happens.$"

PowerPlant_Basement_EventScript_InkaBreaker_Text_1:
# 95 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "INKA CITY\n"
	.string "The breaker clicks, and nothing\l"
	.string "happens.\p"
	.string "The cable behind it has been cut.$"

PowerPlant_Basement_EventScript_InkaCable_Text_0:
# 102 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "It's the cable to Inka City. Somebody\n"
	.string "has cut right through it.$"

PowerPlant_Basement_EventScript_Scientist_Text_0:
# 111 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Scientist: It's stopped humming. I'd\n"
	.string "got so used to it that my ears are\l"
	.string "ringing.\p"
	.string "Let me see to your Pokémon. It's the\n"
	.string "least I can do.$"

PowerPlant_Basement_EventScript_Scientist_Text_1:
# 115 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Scientist: You were so close! I've been\n"
	.string "round and wedged the blast doors open\l"
	.string "with the office chairs. They'll stay up\l"
	.string "now.\p"
	.string "Give me your Pokémon a minute.$"

PowerPlant_Basement_EventScript_Scientist_Text_2:
# 118 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Scientist: They locked me in here with\n"
	.string "the lockers and the kettle! And then\l"
	.string "they forgot to lock it.\p"
	.string "The generator's making 15 MW, and it's\n"
	.string "got nowhere to go. They cut off every\l"
	.string "town on purpose. If it keeps building\l"
	.string "up, this whole place goes.\p"
	.string "There's a breaker for each line. Put the\n"
	.string "towns back on, and it'll have somewhere\l"
	.string "to go.$"

PowerPlant_Basement_EventScript_Scientist_Text_3:
# 119 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Scientist: An arc only jumps when\n"
	.string "there's power to spare, so send some\l"
	.string "away and it dies. The blast doors are\l"
	.string "the other way round. They need it to\l"
	.string "stay up.\p"
	.string "Let me patch up your Pokémon.$"

PowerPlant_Basement_EventScript_Scientist_Text_4:
# 121 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Scientist: Back again? Good. Sit down,\n"
	.string "I'll see to your Pokémon.$"

PowerPlant_Basement_EventScript_Scientist_Text_5:
# 126 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Scientist: There. Come back as often as\n"
	.string "you like.$"

PowerPlant_Basement_EventScript_LobbyGrunt_Text_0:
# 135 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "There's a man in the crew room who knows\n"
	.string "how all this works. I was meant to be\l"
	.string "watching him.$"

PowerPlant_Basement_EventScript_ControlGrunt_Text_0:
# 143 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "That breaker's for Timah and Faber. I\n"
	.string "threw it myself. I've got an aunt in\l"
	.string "Faber.$"

PowerPlant_Basement_EventScript_GalleryWestGrunt_Text_0:
# 151 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "See the cables on the wall? Red's\n"
	.string "backing up. Blue's going somewhere.$"

PowerPlant_Basement_EventScript_GalleryEastGrunt_Text_0:
# 159 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "The blast doors drop when the power\n"
	.string "gets low. One of them nearly had my foot\l"
	.string "off.$"

PowerPlant_Basement_EventScript_TransformerGrunt_Text_0:
# 167 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "One of these burst this morning,\n"
	.string "outside. You could hear it from the sea.$"

PowerPlant_Basement_EventScript_SwitchgearGrunt_Text_0:
# 175 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "That's the line to Changu and Bura. If\n"
	.string "you throw it, mind the doors behind you.$"

PowerPlant_Basement_EventScript_BatteryGrunt_Text_0:
# 183 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Sometimes you've got to cut a town off\n"
	.string "again to get where you're going. That's\l"
	.string "what I'd do, anyway.$"

PowerPlant_Basement_EventScript_PumpGrunt_Text_0:
# 191 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "That tank's the cooling water. It's the\n"
	.string "only thing down here that's still cold.$"

PowerPlant_Basement_EventScript_StoresGrunt_Text_0:
# 199 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "The tunnel goes under the generator.\n"
	.string "Shelly's up at the other end, listening\l"
	.string "to it.$"

PowerPlant_Basement_EventScript_StashGrunt_Text_0:
# 207 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "It's only helmets and passes. How do\n"
	.string "you think we got in?$"

PowerPlant_Basement_EventScript_TunnelGrunt_Text_0:
# 214 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "The floor's shaking. Can you feel that?\n"
	.string "I'm leaving as soon as I've finished\l"
	.string "being scared.$"

PowerPlant_Basement_EventScript_ChamberGrunt_Text_0:
# 218 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Don't look at me. Look at her.$"

PowerPlant_Basement_EventScript_MeetShelly_Text_0:
# 233 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Shelly: Hear that? It's nearly ready.$"

PowerPlant_Basement_EventScript_MeetShelly_Text_1:
# 241 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Shelly: You again. First my crates, and\n"
	.string "now this.\p"
	.string "Feel that hum? That's every light in\n"
	.string "Tosa, with no way out.$"

PowerPlant_Basement_EventScript_MeetShelly_Text_2:
# 243 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Shelly: You're not one of the\n"
	.string "contractors. I'd remember.\p"
	.string "Feel that hum? That's every light in\n"
	.string "Tosa, with no way out.$"

PowerPlant_Basement_EventScript_MeetShelly_Text_3:
# 245 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Shelly: People don't leave a place\n"
	.string "because you ask them. They leave when\l"
	.string "the taps stop and the lights go out.\p"
	.string "And then the sea can have it back.\p"
	.string "You've been putting my lights on again.\n"
	.string "I'd like you to stop.$"

PowerPlant_Basement_EventScript_MeetShelly_Text_4:
# 251 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Every gate in the basement drops at\n"
	.string "once.$"

PowerPlant_Basement_EventScript_MeetShelly_Text_5:
# 252 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Shelly: Did you think this was all of it?\p"
	.string "This was the half with the lights.$"

PowerPlant_Basement_EventScript_MeetShelly_Text_6:
# 253 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Shelly: Everybody out! Leave the drills!$"

PowerPlant_Basement_EventScript_MeetShelly_Text_7:
# 266 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "The generator is still humming.\n"
	.string "SENOKO CITY's breaker is on the left.$"

PowerPlant_Basement_EventScript_Saved_Text_0:
# 290 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "The hum sinks, and sinks, and stops.\n"
	.string "Every line is live but one.$"

PowerPlant_Basement_EventScript_Saved_Text_1:
# 298 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Mo: The lights are on upstairs! I ran\n"
	.string "the whole way. Let me look at you. You're\l"
	.string "in one piece? Good.\p"
	.string "Everyone's back. Tosa Port, Pinestamp,\n"
	.string "Changu...$"

PowerPlant_Basement_EventScript_Saved_Text_2:
# 302 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Mo: Everyone but Inka. They've cut the\n"
	.string "cable, so I've put Inka on the spare,\l"
	.string "and the power just vanishes. Something\l"
	.string "at their end is eating it.$"

PowerPlant_Basement_EventScript_Saved_Text_3:
# 307 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Mo: Hang on, that's my phone.\p"
	.string "Hello? Slow down. Say that again?\p"
	.string "It's the Desalination Plant. Nobody's\n"
	.string "answering there, and the steam's been\l"
	.string "going up all morning.\p"
	.string "Frea's shut herself in the cold store\n"
	.string "with every Ice type she's got, to keep\l"
	.string "the region's food from spoiling.$"

PowerPlant_Basement_EventScript_Saved_Text_4:
# 308 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Mo: I can't leave this half wired. You'll\n"
	.string "have to go.\p"
	.string "The trains are running again, so take\n"
	.string "one to Inka City. The plant's along the\l"
	.string "coast, east of there. I'll call Haru, and\l"
	.string "he'll meet you.\p"
	.string "Come on, I know a quicker way up.$"

PowerPlant_Basement_Text_LobbyIntro::
# 138 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "That lift was off! How did you turn the\n"
	.string "lift on?$"

PowerPlant_Basement_Text_LobbyDefeat::
# 139 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Off. It was definitely off.$"

PowerPlant_Basement_Text_ControlIntro::
# 146 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "All these lights mean something. Don't\n"
	.string "touch them, and I won't have to find out\l"
	.string "what!$"

PowerPlant_Basement_Text_ControlDefeat::
# 147 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Now they're all flashing.$"

PowerPlant_Basement_Text_GalleryWestIntro::
# 154 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "My hair's been standing up for two\n"
	.string "hours. I'm in no mood for you!$"

PowerPlant_Basement_Text_GalleryWestDefeat::
# 155 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "It's still standing up.$"

PowerPlant_Basement_Text_GalleryEastIntro::
# 162 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "This is the way to the switchgear. It's\n"
	.string "the way for us, not for you!$"

PowerPlant_Basement_Text_GalleryEastDefeat::
# 163 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Fine. It's the way for you.$"

PowerPlant_Basement_Text_TransformerIntro::
# 170 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Don't lean on anything. Really, don't.\n"
	.string "I'll battle you standing right here.$"

PowerPlant_Basement_Text_TransformerDefeat::
# 171 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "I leaned on something.$"

PowerPlant_Basement_Text_SwitchgearIntro::
# 178 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Shelly said nobody would get this far.\n"
	.string "She's going to be so annoyed with me.$"

PowerPlant_Basement_Text_SwitchgearDefeat::
# 179 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "So annoyed.$"

PowerPlant_Basement_Text_BatteryIntro::
# 186 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "They told me it'd be a quick job. In and\n"
	.string "out. That was yesterday!$"

PowerPlant_Basement_Text_BatteryDefeat::
# 187 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Can I go home now?$"

PowerPlant_Basement_Text_PumpIntro::
# 194 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "You can hear the pipes knocking.\n"
	.string "They've been at it since noon. Let's\l"
	.string "make some noise of our own!$"

PowerPlant_Basement_Text_PumpDefeat::
# 195 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "The pipes won that one.$"

PowerPlant_Basement_Text_StoresIntro::
# 202 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "I'm counting the fuses, so that nobody\n"
	.string "can put things right. You've made me\l"
	.string "lose my place!$"

PowerPlant_Basement_Text_StoresDefeat::
# 203 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "One. Two...$"

PowerPlant_Basement_Text_StashIntro::
# 210 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Everything in this room is ours! Nearly\n"
	.string "everything. Some of it.$"

PowerPlant_Basement_Text_StashDefeat::
# 211 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "All right, none of it.$"

PowerPlant_Basement_Text_ShellyDefeat::
# 270 "data/maps/PowerPlant_Basement/scripts.pory"
	.string "Fine. You've got good hands. It was\n"
	.string "already ringing when you walked in.$"
