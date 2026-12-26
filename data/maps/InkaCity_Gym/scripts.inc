InkaCity_Gym_MapScripts::
# 10 "data/maps/InkaCity_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_Gym_OnTransition
# 11 "data/maps/InkaCity_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, InkaCity_Gym_OnLoad
# 12 "data/maps/InkaCity_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, InkaCity_Gym_OnResume
	.byte 0


InkaCity_Gym_OnTransition::
# 17 "data/maps/InkaCity_Gym/scripts.pory"
	callnative InkaGym_Init
	end


InkaCity_Gym_OnLoad::
# 22 "data/maps/InkaCity_Gym/scripts.pory"
	callnative InkaGym_Paint
	end


InkaCity_Gym_OnResume::
# 27 "data/maps/InkaCity_Gym/scripts.pory"
	callnative InkaGym_SpawnCranes
	end


InkaCity_Gym_EventScript_Control0::
# 34 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 35 "data/maps/InkaCity_Gym/scripts.pory"
	setvar VAR_0x8004, 0
# 36 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_Press
	return


InkaCity_Gym_EventScript_Control1::
# 40 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 41 "data/maps/InkaCity_Gym/scripts.pory"
	setvar VAR_0x8004, 1
# 42 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_Press
	return


InkaCity_Gym_EventScript_Control2::
# 46 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 47 "data/maps/InkaCity_Gym/scripts.pory"
	setvar VAR_0x8004, 2
# 48 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_Press
	return


InkaCity_Gym_EventScript_Control3::
# 52 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 53 "data/maps/InkaCity_Gym/scripts.pory"
	setvar VAR_0x8004, 3
# 54 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_Press
	return


InkaCity_Gym_EventScript_Control4::
# 58 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 59 "data/maps/InkaCity_Gym/scripts.pory"
	setvar VAR_0x8004, 4
# 60 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_Press
	return


InkaCity_Gym_EventScript_Control5::
# 64 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 65 "data/maps/InkaCity_Gym/scripts.pory"
	setvar VAR_0x8004, 5
# 66 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_Press
	return


InkaCity_Gym_EventScript_Press::
# 71 "data/maps/InkaCity_Gym/scripts.pory"
	callnative InkaGym_Press
# 72 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne InkaCity_Gym_EventScript_Press_2
InkaCity_Gym_EventScript_Press_1:
# 86 "data/maps/InkaCity_Gym/scripts.pory"
	releaseall
	end

InkaCity_Gym_EventScript_Press_2:
# 73 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_eq InkaCity_Gym_EventScript_Press_5
InkaCity_Gym_EventScript_Press_4:
# 78 "data/maps/InkaCity_Gym/scripts.pory"
	callnative InkaGym_Animate
# 79 "data/maps/InkaCity_Gym/scripts.pory"
	waitstate
# 80 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_eq InkaCity_Gym_EventScript_Press_7
	goto InkaCity_Gym_EventScript_Press_1

InkaCity_Gym_EventScript_Press_5:
# 74 "data/maps/InkaCity_Gym/scripts.pory"
	special SpawnCameraObject
# 75 "data/maps/InkaCity_Gym/scripts.pory"
	applymovement LOCALID_CAMERA, gInkaGymPanThere
# 76 "data/maps/InkaCity_Gym/scripts.pory"
	waitmovement 0
	goto InkaCity_Gym_EventScript_Press_4

InkaCity_Gym_EventScript_Press_7:
# 81 "data/maps/InkaCity_Gym/scripts.pory"
	applymovement LOCALID_CAMERA, gInkaGymPanBack
# 82 "data/maps/InkaCity_Gym/scripts.pory"
	waitmovement 0
# 83 "data/maps/InkaCity_Gym/scripts.pory"
	special RemoveCameraObject
	goto InkaCity_Gym_EventScript_Press_1


InkaCity_Gym_EventScript_Ride::
# 92 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 93 "data/maps/InkaCity_Gym/scripts.pory"
	callnative InkaGym_Ride
# 94 "data/maps/InkaCity_Gym/scripts.pory"
	waitstate
# 95 "data/maps/InkaCity_Gym/scripts.pory"
	releaseall
	end


InkaCity_Gym_EventScript_Terminal1::
# 102 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 103 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_PC_LOGIN
# 104 "data/maps/InkaCity_Gym/scripts.pory"
	call InkaCity_Gym_EventScript_TerminalMenu
# 105 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InkaCity_Gym_EventScript_Terminal1_2
InkaCity_Gym_EventScript_Terminal1_1:
# 111 "data/maps/InkaCity_Gym/scripts.pory"
	releaseall
	end

InkaCity_Gym_EventScript_Terminal1_2:
# 106 "data/maps/InkaCity_Gym/scripts.pory"
	getplayerxy VAR_0x8006, VAR_0x8007
# 107 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_SWITCH
# 108 "data/maps/InkaCity_Gym/scripts.pory"
	warpsilent MAP_INKA_CITY_GYM, 255, VAR_0x8006, VAR_0x8007
# 109 "data/maps/InkaCity_Gym/scripts.pory"
	waitstate
	goto InkaCity_Gym_EventScript_Terminal1_1


InkaCity_Gym_EventScript_Terminal2::
# 116 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 117 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_PC_LOGIN
# 118 "data/maps/InkaCity_Gym/scripts.pory"
	call InkaCity_Gym_EventScript_TerminalMenu
# 119 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InkaCity_Gym_EventScript_Terminal2_2
InkaCity_Gym_EventScript_Terminal2_1:
# 125 "data/maps/InkaCity_Gym/scripts.pory"
	releaseall
	end

InkaCity_Gym_EventScript_Terminal2_2:
# 120 "data/maps/InkaCity_Gym/scripts.pory"
	getplayerxy VAR_0x8006, VAR_0x8007
# 121 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_SWITCH
# 122 "data/maps/InkaCity_Gym/scripts.pory"
	warpsilent MAP_INKA_CITY_GYM_HALL2, 255, VAR_0x8006, VAR_0x8007
# 123 "data/maps/InkaCity_Gym/scripts.pory"
	waitstate
	goto InkaCity_Gym_EventScript_Terminal2_1


InkaCity_Gym_EventScript_Terminal3::
# 130 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 131 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_PC_LOGIN
# 132 "data/maps/InkaCity_Gym/scripts.pory"
	call InkaCity_Gym_EventScript_TerminalMenu
# 133 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InkaCity_Gym_EventScript_Terminal3_2
InkaCity_Gym_EventScript_Terminal3_1:
# 139 "data/maps/InkaCity_Gym/scripts.pory"
	releaseall
	end

InkaCity_Gym_EventScript_Terminal3_2:
# 134 "data/maps/InkaCity_Gym/scripts.pory"
	getplayerxy VAR_0x8006, VAR_0x8007
# 135 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_SWITCH
# 136 "data/maps/InkaCity_Gym/scripts.pory"
	warpsilent MAP_INKA_CITY_GYM_HALL3, 255, VAR_0x8006, VAR_0x8007
# 137 "data/maps/InkaCity_Gym/scripts.pory"
	waitstate
	goto InkaCity_Gym_EventScript_Terminal3_1


InkaCity_Gym_EventScript_Terminal4::
# 144 "data/maps/InkaCity_Gym/scripts.pory"
	lockall
# 145 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_PC_LOGIN
# 146 "data/maps/InkaCity_Gym/scripts.pory"
	call InkaCity_Gym_EventScript_TerminalMenu
# 147 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq InkaCity_Gym_EventScript_Terminal4_2
InkaCity_Gym_EventScript_Terminal4_1:
# 153 "data/maps/InkaCity_Gym/scripts.pory"
	releaseall
	end

InkaCity_Gym_EventScript_Terminal4_2:
# 148 "data/maps/InkaCity_Gym/scripts.pory"
	getplayerxy VAR_0x8006, VAR_0x8007
# 149 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_SWITCH
# 150 "data/maps/InkaCity_Gym/scripts.pory"
	warpsilent MAP_INKA_CITY_GYM_HALL4, 255, VAR_0x8006, VAR_0x8007
# 151 "data/maps/InkaCity_Gym/scripts.pory"
	waitstate
	goto InkaCity_Gym_EventScript_Terminal4_1


InkaCity_Gym_EventScript_TerminalMenu::
# 159 "data/maps/InkaCity_Gym/scripts.pory"
	message InkaCity_Gym_EventScript_TerminalMenu_Text_0
# 160 "data/maps/InkaCity_Gym/scripts.pory"
	waitmessage
# 161 "data/maps/InkaCity_Gym/scripts.pory"
	callnative InkaGym_ReadHall
# 162 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_eq InkaCity_Gym_EventScript_TerminalMenu_3
InkaCity_Gym_EventScript_TerminalMenu_1:
# 170 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_eq InkaCity_Gym_EventScript_TerminalMenu_7
# 173 "data/maps/InkaCity_Gym/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, InkaCity_Gym_EventScript_TerminalMenu_Text_1, InkaCity_Gym_EventScript_TerminalMenu_Text_4, InkaCity_Gym_EventScript_TerminalMenu_Text_2
InkaCity_Gym_EventScript_TerminalMenu_6:
# 175 "data/maps/InkaCity_Gym/scripts.pory"
	closemessage
# 176 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq InkaCity_Gym_EventScript_TerminalMenu_14
	return

InkaCity_Gym_EventScript_TerminalMenu_2:
# 163 "data/maps/InkaCity_Gym/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, InkaCity_Gym_EventScript_TerminalMenu_Text_1, InkaCity_Gym_EventScript_TerminalMenu_Text_2
# 164 "data/maps/InkaCity_Gym/scripts.pory"
	closemessage
# 165 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne InkaCity_Gym_EventScript_TerminalMenu_11
InkaCity_Gym_EventScript_TerminalMenu_10:
	return

InkaCity_Gym_EventScript_TerminalMenu_3:
# 162 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_INKA_GYM_HALL, 1
	goto_if_le InkaCity_Gym_EventScript_TerminalMenu_2
	goto InkaCity_Gym_EventScript_TerminalMenu_1

InkaCity_Gym_EventScript_TerminalMenu_7:
# 171 "data/maps/InkaCity_Gym/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, InkaCity_Gym_EventScript_TerminalMenu_Text_1, InkaCity_Gym_EventScript_TerminalMenu_Text_3, InkaCity_Gym_EventScript_TerminalMenu_Text_2
	goto InkaCity_Gym_EventScript_TerminalMenu_6

InkaCity_Gym_EventScript_TerminalMenu_11:
# 166 "data/maps/InkaCity_Gym/scripts.pory"
	setvar VAR_RESULT, 2
	goto InkaCity_Gym_EventScript_TerminalMenu_10

InkaCity_Gym_EventScript_TerminalMenu_14:
# 177 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_ELEVATOR
# 178 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_ne InkaCity_Gym_EventScript_TerminalMenu_17
InkaCity_Gym_EventScript_TerminalMenu_16:
# 181 "data/maps/InkaCity_Gym/scripts.pory"
	switch VAR_INKA_GYM_HALL
# 182 "data/maps/InkaCity_Gym/scripts.pory"
	case 2, InkaCity_Gym_EventScript_TerminalMenu_21
# 183 "data/maps/InkaCity_Gym/scripts.pory"
	case 3, InkaCity_Gym_EventScript_TerminalMenu_22
# 184 "data/maps/InkaCity_Gym/scripts.pory"
	warpsilent MAP_INKA_CITY_GYM_HALL4, 255, 14, 24
InkaCity_Gym_EventScript_TerminalMenu_19:
# 186 "data/maps/InkaCity_Gym/scripts.pory"
	waitstate
	end

InkaCity_Gym_EventScript_TerminalMenu_17:
# 179 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_LiftToEntrance
	goto InkaCity_Gym_EventScript_TerminalMenu_16

InkaCity_Gym_EventScript_TerminalMenu_21:
# 182 "data/maps/InkaCity_Gym/scripts.pory"
	warpsilent MAP_INKA_CITY_GYM_HALL2, 255, 10, 20
	goto InkaCity_Gym_EventScript_TerminalMenu_19

InkaCity_Gym_EventScript_TerminalMenu_22:
# 183 "data/maps/InkaCity_Gym/scripts.pory"
	warpsilent MAP_INKA_CITY_GYM_HALL3, 255, 10, 20
	goto InkaCity_Gym_EventScript_TerminalMenu_19


InkaCity_Gym_EventScript_LiftToEntrance::
# 193 "data/maps/InkaCity_Gym/scripts.pory"
	warpsilent MAP_INKA_CITY_GYM, 255, 2, 20
# 194 "data/maps/InkaCity_Gym/scripts.pory"
	waitstate
	end


InkaCity_Gym_EventScript_Leader::
# 201 "data/maps/InkaCity_Gym/scripts.pory"
	goto_if_set FLAG_IS_CHAMPION, InkaCity_Gym_EventScript_Leader_3
InkaCity_Gym_EventScript_Leader_1:
# 204 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_FREA, InkaCity_Gym_Text_Intro, InkaCity_Gym_Text_Defeat, InkaCity_Gym_EventScript_Defeated, NO_MUSIC
# 205 "data/maps/InkaCity_Gym/scripts.pory"
	lock
# 206 "data/maps/InkaCity_Gym/scripts.pory"
	faceplayer
# 207 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_Text_Post
# 208 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_WayDown
	return

InkaCity_Gym_EventScript_Leader_2:
# 202 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_Rematch
	goto InkaCity_Gym_EventScript_Leader_1

InkaCity_Gym_EventScript_Leader_3:
# 201 "data/maps/InkaCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, InkaCity_Gym_EventScript_Leader_2
	goto InkaCity_Gym_EventScript_Leader_1


InkaCity_Gym_EventScript_Defeated::
# 212 "data/maps/InkaCity_Gym/scripts.pory"
	setflag FLAG_BADGE08_GET
# 213 "data/maps/InkaCity_Gym/scripts.pory"
	settrainerflag TRAINER_KOK_LEONG
# 214 "data/maps/InkaCity_Gym/scripts.pory"
	settrainerflag TRAINER_ANAND
# 215 "data/maps/InkaCity_Gym/scripts.pory"
	settrainerflag TRAINER_TERENCE
# 216 "data/maps/InkaCity_Gym/scripts.pory"
	settrainerflag TRAINER_ISKANDAR
# 217 "data/maps/InkaCity_Gym/scripts.pory"
	settrainerflag TRAINER_MUTHU
# 218 "data/maps/InkaCity_Gym/scripts.pory"
	settrainerflag TRAINER_YONG_SHENG
# 219 "data/maps/InkaCity_Gym/scripts.pory"
	settrainerflag TRAINER_FARID
# 220 "data/maps/InkaCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 221 "data/maps/InkaCity_Gym/scripts.pory"
	message InkaCity_Gym_EventScript_Defeated_Text_0
# 222 "data/maps/InkaCity_Gym/scripts.pory"
	waitfanfare
# 223 "data/maps/InkaCity_Gym/scripts.pory"
	waitmessage
# 224 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_Text_Post
# 225 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_WayDown
	return


InkaCity_Gym_EventScript_WayDown::
# 229 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_WayDown_Text_0, MSGBOX_YESNO
# 230 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq InkaCity_Gym_EventScript_WayDown_2
InkaCity_Gym_EventScript_WayDown_1:
# 235 "data/maps/InkaCity_Gym/scripts.pory"
	release
	end

InkaCity_Gym_EventScript_WayDown_2:
# 231 "data/maps/InkaCity_Gym/scripts.pory"
	closemessage
# 232 "data/maps/InkaCity_Gym/scripts.pory"
	playse SE_ELEVATOR
# 233 "data/maps/InkaCity_Gym/scripts.pory"
	goto InkaCity_Gym_EventScript_LiftToEntrance
	goto InkaCity_Gym_EventScript_WayDown_1


InkaCity_Gym_EventScript_Guide::
# 254 "data/maps/InkaCity_Gym/scripts.pory"
	lock
# 255 "data/maps/InkaCity_Gym/scripts.pory"
	faceplayer
# 256 "data/maps/InkaCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, InkaCity_Gym_EventScript_Guide_2
# 261 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Guide_Text_1
# 262 "data/maps/InkaCity_Gym/scripts.pory"
	release
	end

InkaCity_Gym_EventScript_Guide_2:
# 257 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Guide_Text_0
# 258 "data/maps/InkaCity_Gym/scripts.pory"
	release
	end


InkaCity_Gym_EventScript_KokLeong::
# 269 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_KOK_LEONG, InkaCity_Gym_Text_KokLeongIntro, InkaCity_Gym_Text_KokLeongDefeat
# 270 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_KokLeong_Text_0, MSGBOX_AUTOCLOSE
	end


InkaCity_Gym_EventScript_Anand::
# 283 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_ANAND, InkaCity_Gym_Text_AnandIntro, InkaCity_Gym_Text_AnandDefeat
# 284 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Anand_Text_0, MSGBOX_AUTOCLOSE
	end


InkaCity_Gym_EventScript_Terence::
# 297 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_TERENCE, InkaCity_Gym_Text_TerenceIntro, InkaCity_Gym_Text_TerenceDefeat
# 298 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Terence_Text_0, MSGBOX_AUTOCLOSE
	end


InkaCity_Gym_EventScript_Iskandar::
# 311 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_ISKANDAR, InkaCity_Gym_Text_IskandarIntro, InkaCity_Gym_Text_IskandarDefeat
# 312 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Iskandar_Text_0, MSGBOX_AUTOCLOSE
	end


InkaCity_Gym_EventScript_Muthu::
# 325 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_MUTHU, InkaCity_Gym_Text_MuthuIntro, InkaCity_Gym_Text_MuthuDefeat
# 326 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Muthu_Text_0, MSGBOX_AUTOCLOSE
	end


InkaCity_Gym_EventScript_YongSheng::
# 339 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_YONG_SHENG, InkaCity_Gym_Text_YongShengIntro, InkaCity_Gym_Text_YongShengDefeat
# 340 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_YongSheng_Text_0, MSGBOX_AUTOCLOSE
	end


InkaCity_Gym_EventScript_Farid::
# 353 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_FARID, InkaCity_Gym_Text_FaridIntro, InkaCity_Gym_Text_FaridDefeat
# 354 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Farid_Text_0, MSGBOX_AUTOCLOSE
	end


InkaCity_Gym_EventScript_Rematch::
# 369 "data/maps/InkaCity_Gym/scripts.pory"
	lock
# 370 "data/maps/InkaCity_Gym/scripts.pory"
	faceplayer
# 371 "data/maps/InkaCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_FREA, InkaCity_Gym_EventScript_Rematch_2
# 376 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 377 "data/maps/InkaCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq InkaCity_Gym_EventScript_Rematch_5
# 382 "data/maps/InkaCity_Gym/scripts.pory"
	closemessage
# 383 "data/maps/InkaCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_FREA_2, InkaCity_Gym_Text_RematchDefeat
# 384 "data/maps/InkaCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_FREA
# 385 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Rematch_Text_3
# 386 "data/maps/InkaCity_Gym/scripts.pory"
	release
	end

InkaCity_Gym_EventScript_Rematch_2:
# 372 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Rematch_Text_0
# 373 "data/maps/InkaCity_Gym/scripts.pory"
	release
	end

InkaCity_Gym_EventScript_Rematch_5:
# 378 "data/maps/InkaCity_Gym/scripts.pory"
	msgbox InkaCity_Gym_EventScript_Rematch_Text_2
# 379 "data/maps/InkaCity_Gym/scripts.pory"
	release
	end


InkaCity_Gym_EventScript_TerminalMenu_Text_0:
# 159 "data/maps/InkaCity_Gym/scripts.pory"
	.string "YARD TERMINAL\n"
	.string "What would you like to do?$"

InkaCity_Gym_EventScript_TerminalMenu_Text_1:
# 163 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Reset this hall$"

InkaCity_Gym_EventScript_TerminalMenu_Text_2:
# 163 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Cancel$"

InkaCity_Gym_EventScript_TerminalMenu_Text_3:
# 171 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Lift: furthest hall$"

InkaCity_Gym_EventScript_TerminalMenu_Text_4:
# 173 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Lift: entrance$"

InkaCity_Gym_EventScript_Defeated_Text_0:
# 221 "data/maps/InkaCity_Gym/scripts.pory"
	.string "{PLAYER} received the Frost Badge!$"

InkaCity_Gym_EventScript_WayDown_Text_0:
# 229 "data/maps/InkaCity_Gym/scripts.pory"
	.string "The lift behind me goes straight down\n"
	.string "to the entrance. Shall I send you down?$"

InkaCity_Gym_EventScript_Guide_Text_0:
# 257 "data/maps/InkaCity_Gym/scripts.pory"
	.string "That's the eighth Badge! And you did it\n"
	.string "without dropping a single container. I\l"
	.string "was counting.$"

InkaCity_Gym_EventScript_Guide_Text_1:
# 261 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Hey, Challenger! Frea, who uses\n"
	.string "Ice-type Pokémon, runs this yard. She's\l"
	.string "at the top of the fourth hall.\p"
	.string "Stand at a control and press A. The\n"
	.string "machine moves to its next position, and\l"
	.string "after the last one it goes back to the\l"
	.string "first.\p"
	.string "If it buzzes, something's in the way. It\n"
	.string "might be you!\p"
	.string "You can walk on top of the containers,\n"
	.string "and under the ones hanging from a\l"
	.string "crane. The blue ones are slippery, and\l"
	.string "they freeze any pool they touch.\p"
	.string "In a muddle? The terminal by the door\n"
	.string "puts a hall back as it was. It runs the\l"
	.string "lift too, so if you have to leave, you\l"
	.string "can ride back to the furthest hall\l"
	.string "you've reached.\p"
	.string "Fire, Fighting, Rock and Steel moves all\n"
	.string "hit Ice types hard. Wrap up warm!$"

InkaCity_Gym_EventScript_KokLeong_Text_0:
# 270 "data/maps/InkaCity_Gym/scripts.pory"
	.string "One crane, a few positions, round and\n"
	.string "round. Watch where the load goes and\l"
	.string "half the job's done.$"

InkaCity_Gym_EventScript_Anand_Text_0:
# 284 "data/maps/InkaCity_Gym/scripts.pory"
	.string "The blue containers are refrigerated.\n"
	.string "Set one down beside a coolant pool and\l"
	.string "the whole pool freezes over.$"

InkaCity_Gym_EventScript_Terence_Text_0:
# 298 "data/maps/InkaCity_Gym/scripts.pory"
	.string "A platform leaves the moment you step\n"
	.string "on, and it goes the way its arrow points.\l"
	.string "Check the arrow first.$"

InkaCity_Gym_EventScript_Iskandar_Text_0:
# 312 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Going round in circles? Those\n"
	.string "containers stack, you know. I've seen\l"
	.string "one make a decent bridge.$"

InkaCity_Gym_EventScript_Muthu_Text_0:
# 326 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Frea checks every hall herself at the\n"
	.string "end of the day. She's never once got\l"
	.string "stuck. It's a bit scary.$"

InkaCity_Gym_EventScript_YongSheng_Text_0:
# 340 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Stuck? Work backwards. Look at where\n"
	.string "Frea's standing, and ask what would\l"
	.string "have to be beneath your feet.$"

InkaCity_Gym_EventScript_Farid_Text_0:
# 354 "data/maps/InkaCity_Gym/scripts.pory"
	.string "She's at the top on the far left. She's\n"
	.string "already seen you. She sees everything\l"
	.string "from up there.$"

InkaCity_Gym_EventScript_Rematch_Text_0:
# 372 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Today's slot is taken. Come back\n"
	.string "tomorrow. On time.$"

InkaCity_Gym_EventScript_Rematch_Text_1:
# 376 "data/maps/InkaCity_Gym/scripts.pory"
	.string "You're back on my list, Champion. I have\n"
	.string "one slot free today. Shall I book you\l"
	.string "in?$"

InkaCity_Gym_EventScript_Rematch_Text_2:
# 378 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Noted. I'll pencil you in for another\n"
	.string "day.$"

InkaCity_Gym_EventScript_Rematch_Text_3:
# 385 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Same slot tomorrow, then. Don't be late.$"

InkaCity_Gym_Text_Intro::
# 239 "data/maps/InkaCity_Gym/scripts.pory"
	.string "I was sent a whole shipful of water, and\n"
	.string "I'm told that was you.\p"
	.string "The pools are full again, and you're\n"
	.string "next on my list. Shall we begin?$"

InkaCity_Gym_Text_Defeat::
# 243 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Hm. I'll have to note that down.$"

InkaCity_Gym_Text_Post::
# 247 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Keep cool and stay organised. That's all\n"
	.string "there is to it.$"

InkaCity_Gym_Text_KokLeongIntro::
# 274 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Those cranes do what I tell them, and I\n"
	.string "don't tell them twice. You, though, you\l"
	.string "need telling!$"

InkaCity_Gym_Text_KokLeongDefeat::
# 278 "data/maps/InkaCity_Gym/scripts.pory"
	.string "All right, all right. I'll sign for that.$"

InkaCity_Gym_Text_AnandIntro::
# 288 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Minus twenty-five in here, and you came\n"
	.string "in short sleeves? Let's see how your\l"
	.string "Pokémon handle it!$"

InkaCity_Gym_Text_AnandDefeat::
# 292 "data/maps/InkaCity_Gym/scripts.pory"
	.string "A most unexpected result. I'll have to\n"
	.string "run that again.$"

InkaCity_Gym_Text_TerenceIntro::
# 302 "data/maps/InkaCity_Gym/scripts.pory"
	.string "I'm only here to audit the platforms.\n"
	.string "But I never say no to a battle!$"

InkaCity_Gym_Text_TerenceDefeat::
# 306 "data/maps/InkaCity_Gym/scripts.pory"
	.string "I'll put that down as a loss, then.$"

InkaCity_Gym_Text_IskandarIntro::
# 316 "data/maps/InkaCity_Gym/scripts.pory"
	.string "I used to load ships. The sea moves\n"
	.string "about less than this place does!$"

InkaCity_Gym_Text_IskandarDefeat::
# 320 "data/maps/InkaCity_Gym/scripts.pory"
	.string "That went overboard fast.$"

InkaCity_Gym_Text_MuthuIntro::
# 330 "data/maps/InkaCity_Gym/scripts.pory"
	.string "You got all the way up here? Then you've\n"
	.string "earned a break. I mean a battle!$"

InkaCity_Gym_Text_MuthuDefeat::
# 334 "data/maps/InkaCity_Gym/scripts.pory"
	.string "And I was meant to be on my tea break.$"

InkaCity_Gym_Text_YongShengIntro::
# 344 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Four cranes, one belt, one platform. And\n"
	.string "now, one extra battle!$"

InkaCity_Gym_Text_YongShengDefeat::
# 348 "data/maps/InkaCity_Gym/scripts.pory"
	.string "I hadn't planned for that.$"

InkaCity_Gym_Text_FaridIntro::
# 358 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Frea's schedule says nobody reaches\n"
	.string "her today. I'd hate to make her change\l"
	.string "it!$"

InkaCity_Gym_Text_FaridDefeat::
# 362 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Then I suppose I'll change the\n"
	.string "schedule.$"

InkaCity_Gym_Text_RematchDefeat::
# 390 "data/maps/InkaCity_Gym/scripts.pory"
	.string "Hm. That's two entries in the losses\n"
	.string "column.$"
