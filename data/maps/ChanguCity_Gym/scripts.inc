ChanguCity_Gym_MapScripts::
	.byte 0


ChanguCity_Gym_OnLoad::
# 24 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_DrawFloor
	end


ChanguCity_Gym_EventScript_Reception::
# 31 "data/maps/ChanguCity_Gym/scripts.pory"
	lock
# 32 "data/maps/ChanguCity_Gym/scripts.pory"
	faceplayer
# 33 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_Gym_EventScript_Reception_2
# 38 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_ReadPasses
# 39 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguCity_Gym_EventScript_Reception_5
# 50 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Reception_Text_4, MSGBOX_YESNO
# 51 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq ChanguCity_Gym_EventScript_Reception_8
# 56 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Reception_Text_6
ChanguCity_Gym_EventScript_Reception_7:
# 58 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end

ChanguCity_Gym_EventScript_Reception_2:
# 34 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Reception_Text_0
# 35 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end

ChanguCity_Gym_EventScript_Reception_5:
# 40 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Reception_Text_1
# 41 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_Reset
# 42 "data/maps/ChanguCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 43 "data/maps/ChanguCity_Gym/scripts.pory"
	message ChanguCity_Gym_EventScript_Reception_Text_2
# 44 "data/maps/ChanguCity_Gym/scripts.pory"
	waitfanfare
# 45 "data/maps/ChanguCity_Gym/scripts.pory"
	waitmessage
# 46 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Reception_Text_3
# 47 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end

ChanguCity_Gym_EventScript_Reception_8:
# 52 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_Reset
# 53 "data/maps/ChanguCity_Gym/scripts.pory"
	playse SE_PIN
# 54 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Reception_Text_5
	goto ChanguCity_Gym_EventScript_Reception_7


ChanguCity_Gym_EventScript_Guide::
# 63 "data/maps/ChanguCity_Gym/scripts.pory"
	lock
# 64 "data/maps/ChanguCity_Gym/scripts.pory"
	faceplayer
# 65 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_Gym_EventScript_Guide_2
# 70 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Guide_Text_1
# 71 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end

ChanguCity_Gym_EventScript_Guide_2:
# 66 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Guide_Text_0
# 67 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end


ChanguCity_Gym_EventScript_Visitor::
# 76 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Visitor_Text_0, MSGBOX_NPC
	end


ChanguCity_Gym_EventScript_BoardLobby::
# 81 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_BoardLobby_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_Badge::
# 85 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_Gym_EventScript_Badge_1
# 88 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Badge_Text_1, MSGBOX_SIGN
	return

ChanguCity_Gym_EventScript_Badge_1:
# 86 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Badge_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_Desk5F::
# 95 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 0
# 96 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_PassDesk
	return


ChanguCity_Gym_EventScript_Desk4F::
# 100 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 1
# 101 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_PassDesk
	return


ChanguCity_Gym_EventScript_Desk3F::
# 105 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 2
# 106 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_PassDesk
	return


ChanguCity_Gym_EventScript_Desk2F::
# 110 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 3
# 111 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_PassDesk
	return


ChanguCity_Gym_EventScript_DeskDirector::
# 115 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 4
# 116 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_PassDesk
	return


ChanguCity_Gym_EventScript_PassDesk::
# 120 "data/maps/ChanguCity_Gym/scripts.pory"
	lockall
# 121 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_Gym_EventScript_PassDesk_2
# 126 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_ReadPasses
# 127 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguCity_Gym_EventScript_PassDesk_5
# 132 "data/maps/ChanguCity_Gym/scripts.pory"
	switch VAR_0x8004
# 133 "data/maps/ChanguCity_Gym/scripts.pory"
	case 3, ChanguCity_Gym_EventScript_PassDesk_9
# 135 "data/maps/ChanguCity_Gym/scripts.pory"
	case 2, ChanguCity_Gym_EventScript_PassDesk_10
# 137 "data/maps/ChanguCity_Gym/scripts.pory"
	case 1, ChanguCity_Gym_EventScript_PassDesk_11
# 139 "data/maps/ChanguCity_Gym/scripts.pory"
	case 0, ChanguCity_Gym_EventScript_PassDesk_12
# 141 "data/maps/ChanguCity_Gym/scripts.pory"
	case 4, ChanguCity_Gym_EventScript_PassDesk_13
ChanguCity_Gym_EventScript_PassDesk_7:
# 144 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_7, MSGBOX_YESNO
# 145 "data/maps/ChanguCity_Gym/scripts.pory"
	closemessage
# 146 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq ChanguCity_Gym_EventScript_PassDesk_15
ChanguCity_Gym_EventScript_PassDesk_14:
# 155 "data/maps/ChanguCity_Gym/scripts.pory"
	releaseall
	end

ChanguCity_Gym_EventScript_PassDesk_2:
# 122 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_0
# 123 "data/maps/ChanguCity_Gym/scripts.pory"
	releaseall
	end

ChanguCity_Gym_EventScript_PassDesk_5:
# 128 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_1
# 129 "data/maps/ChanguCity_Gym/scripts.pory"
	releaseall
	end

ChanguCity_Gym_EventScript_PassDesk_9:
# 134 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_2
	goto ChanguCity_Gym_EventScript_PassDesk_7

ChanguCity_Gym_EventScript_PassDesk_10:
# 136 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_3
	goto ChanguCity_Gym_EventScript_PassDesk_7

ChanguCity_Gym_EventScript_PassDesk_11:
# 138 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_4
	goto ChanguCity_Gym_EventScript_PassDesk_7

ChanguCity_Gym_EventScript_PassDesk_12:
# 140 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_5
	goto ChanguCity_Gym_EventScript_PassDesk_7

ChanguCity_Gym_EventScript_PassDesk_13:
# 142 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_6
	goto ChanguCity_Gym_EventScript_PassDesk_7

ChanguCity_Gym_EventScript_PassDesk_15:
# 147 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_SwapPass
# 148 "data/maps/ChanguCity_Gym/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 149 "data/maps/ChanguCity_Gym/scripts.pory"
	playse SE_UNLOCK
# 150 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_8
# 151 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq ChanguCity_Gym_EventScript_PassDesk_17
	goto ChanguCity_Gym_EventScript_PassDesk_14

ChanguCity_Gym_EventScript_PassDesk_17:
# 152 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_PassDesk_Text_9
	goto ChanguCity_Gym_EventScript_PassDesk_14


ChanguCity_Gym_EventScript_BlueDoor::
# 162 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 2
# 163 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_Door
	return


ChanguCity_Gym_EventScript_YellowDoor::
# 167 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 3
# 168 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_Door
	return


ChanguCity_Gym_EventScript_RedDoor::
# 172 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 4
# 173 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_Door
	return


ChanguCity_Gym_EventScript_GreenDoor::
# 177 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 5
# 178 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_Door
	return


ChanguCity_Gym_EventScript_Door::
# 182 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_ReadDoor
# 183 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguCity_Gym_EventScript_Door_2
ChanguCity_Gym_EventScript_Door_1:
	end

ChanguCity_Gym_EventScript_Door_2:
# 184 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Door_Text_0, MSGBOX_SIGN
	goto ChanguCity_Gym_EventScript_Door_1


ChanguCity_Gym_EventScript_Lift::
# 192 "data/maps/ChanguCity_Gym/scripts.pory"
	lockall
# 193 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 3
# 194 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_ReadPasses
# 195 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguCity_Gym_EventScript_Lift_3
ChanguCity_Gym_EventScript_Lift_1:
# 200 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_Gym_EventScript_Lift_7
# 203 "data/maps/ChanguCity_Gym/scripts.pory"
	message ChanguCity_Gym_EventScript_Lift_Text_2
ChanguCity_Gym_EventScript_Lift_6:
# 205 "data/maps/ChanguCity_Gym/scripts.pory"
	waitmessage
# 206 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 6
# 207 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_LiftGoesTo
# 208 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_Gym_EventScript_Lift_11
ChanguCity_Gym_EventScript_Lift_10:
# 211 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 5
# 212 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_LiftGoesTo
# 213 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_Gym_EventScript_Lift_14
ChanguCity_Gym_EventScript_Lift_13:
# 216 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 4
# 217 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_LiftGoesTo
# 218 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_Gym_EventScript_Lift_17
ChanguCity_Gym_EventScript_Lift_16:
# 221 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 3
# 222 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_LiftGoesTo
# 223 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_Gym_EventScript_Lift_20
ChanguCity_Gym_EventScript_Lift_19:
# 226 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 2
# 227 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_LiftGoesTo
# 228 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_Gym_EventScript_Lift_23
ChanguCity_Gym_EventScript_Lift_22:
# 231 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 1
# 232 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_LiftGoesTo
# 233 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_Gym_EventScript_Lift_26
ChanguCity_Gym_EventScript_Lift_25:
# 236 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_unset FLAG_BADGE07_GET, ChanguCity_Gym_EventScript_Lift_29
ChanguCity_Gym_EventScript_Lift_28:
# 239 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultipush ChanguCity_Gym_EventScript_Lift_Text_10, 8
# 240 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultistack 0, 0, FALSE, 8, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 241 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, 7
	goto_if_eq ChanguCity_Gym_EventScript_Lift_32
ChanguCity_Gym_EventScript_Lift_31:
# 246 "data/maps/ChanguCity_Gym/scripts.pory"
	closemessage
# 247 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, 8
	goto_if_ge ChanguCity_Gym_EventScript_Lift_35
# 251 "data/maps/ChanguCity_Gym/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 252 "data/maps/ChanguCity_Gym/scripts.pory"
	playse SE_DING_DONG
# 253 "data/maps/ChanguCity_Gym/scripts.pory"
	waitse
# 254 "data/maps/ChanguCity_Gym/scripts.pory"
	hidefollower
# 255 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_OpenLift
# 256 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_Gym_EventScript_Lift_38
# 263 "data/maps/ChanguCity_Gym/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguCity_Gym_EventScript_Lift_Movement_1
# 264 "data/maps/ChanguCity_Gym/scripts.pory"
	waitmovement 0
ChanguCity_Gym_EventScript_Lift_37:
# 266 "data/maps/ChanguCity_Gym/scripts.pory"
	playse SE_ELEVATOR
# 267 "data/maps/ChanguCity_Gym/scripts.pory"
	switch VAR_0x8007
# 268 "data/maps/ChanguCity_Gym/scripts.pory"
	case 1, ChanguCity_Gym_EventScript_Lift_43
# 270 "data/maps/ChanguCity_Gym/scripts.pory"
	case 2, ChanguCity_Gym_EventScript_Lift_44
# 272 "data/maps/ChanguCity_Gym/scripts.pory"
	case 3, ChanguCity_Gym_EventScript_Lift_45
# 274 "data/maps/ChanguCity_Gym/scripts.pory"
	case 4, ChanguCity_Gym_EventScript_Lift_46
# 276 "data/maps/ChanguCity_Gym/scripts.pory"
	case 5, ChanguCity_Gym_EventScript_Lift_47
# 278 "data/maps/ChanguCity_Gym/scripts.pory"
	case 6, ChanguCity_Gym_EventScript_Lift_48
ChanguCity_Gym_EventScript_Lift_41:
# 281 "data/maps/ChanguCity_Gym/scripts.pory"
	waitstate
# 282 "data/maps/ChanguCity_Gym/scripts.pory"
	releaseall
	end

ChanguCity_Gym_EventScript_Lift_2:
# 196 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Lift_Text_0
# 197 "data/maps/ChanguCity_Gym/scripts.pory"
	releaseall
	end

ChanguCity_Gym_EventScript_Lift_3:
# 195 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_unset FLAG_BADGE07_GET, ChanguCity_Gym_EventScript_Lift_2
	goto ChanguCity_Gym_EventScript_Lift_1

ChanguCity_Gym_EventScript_Lift_7:
# 201 "data/maps/ChanguCity_Gym/scripts.pory"
	message ChanguCity_Gym_EventScript_Lift_Text_1
	goto ChanguCity_Gym_EventScript_Lift_6

ChanguCity_Gym_EventScript_Lift_11:
# 209 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultipush ChanguCity_Gym_EventScript_Lift_Text_3, 6
	goto ChanguCity_Gym_EventScript_Lift_10

ChanguCity_Gym_EventScript_Lift_14:
# 214 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultipush ChanguCity_Gym_EventScript_Lift_Text_4, 5
	goto ChanguCity_Gym_EventScript_Lift_13

ChanguCity_Gym_EventScript_Lift_17:
# 219 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultipush ChanguCity_Gym_EventScript_Lift_Text_5, 4
	goto ChanguCity_Gym_EventScript_Lift_16

ChanguCity_Gym_EventScript_Lift_20:
# 224 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultipush ChanguCity_Gym_EventScript_Lift_Text_6, 3
	goto ChanguCity_Gym_EventScript_Lift_19

ChanguCity_Gym_EventScript_Lift_23:
# 229 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultipush ChanguCity_Gym_EventScript_Lift_Text_7, 2
	goto ChanguCity_Gym_EventScript_Lift_22

ChanguCity_Gym_EventScript_Lift_26:
# 234 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultipush ChanguCity_Gym_EventScript_Lift_Text_8, 1
	goto ChanguCity_Gym_EventScript_Lift_25

ChanguCity_Gym_EventScript_Lift_29:
# 237 "data/maps/ChanguCity_Gym/scripts.pory"
	dynmultipush ChanguCity_Gym_EventScript_Lift_Text_9, 7
	goto ChanguCity_Gym_EventScript_Lift_28

ChanguCity_Gym_EventScript_Lift_32:
# 242 "data/maps/ChanguCity_Gym/scripts.pory"
	callnative ChanguGym_WriteRegister
# 243 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox gStringVar4
# 244 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_Lift
	goto ChanguCity_Gym_EventScript_Lift_31

ChanguCity_Gym_EventScript_Lift_35:
# 248 "data/maps/ChanguCity_Gym/scripts.pory"
	releaseall
	end

ChanguCity_Gym_EventScript_Lift_38:
# 257 "data/maps/ChanguCity_Gym/scripts.pory"
	playse SE_SLIDING_DOOR
# 258 "data/maps/ChanguCity_Gym/scripts.pory"
	delay 12
# 259 "data/maps/ChanguCity_Gym/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguCity_Gym_EventScript_Lift_Movement_0
# 260 "data/maps/ChanguCity_Gym/scripts.pory"
	waitmovement 0
# 261 "data/maps/ChanguCity_Gym/scripts.pory"
	delay 12
	goto ChanguCity_Gym_EventScript_Lift_37

ChanguCity_Gym_EventScript_Lift_43:
# 269 "data/maps/ChanguCity_Gym/scripts.pory"
	warpsilent MAP_CHANGU_CITY_GYM, 3, 2
	goto ChanguCity_Gym_EventScript_Lift_41

ChanguCity_Gym_EventScript_Lift_44:
# 271 "data/maps/ChanguCity_Gym/scripts.pory"
	warpsilent MAP_CHANGU_CITY_GYM_2F, 4, 2
	goto ChanguCity_Gym_EventScript_Lift_41

ChanguCity_Gym_EventScript_Lift_45:
# 273 "data/maps/ChanguCity_Gym/scripts.pory"
	warpsilent MAP_CHANGU_CITY_GYM_3F, 7, 2
	goto ChanguCity_Gym_EventScript_Lift_41

ChanguCity_Gym_EventScript_Lift_46:
# 275 "data/maps/ChanguCity_Gym/scripts.pory"
	warpsilent MAP_CHANGU_CITY_GYM_4F, 12, 2
	goto ChanguCity_Gym_EventScript_Lift_41

ChanguCity_Gym_EventScript_Lift_47:
# 277 "data/maps/ChanguCity_Gym/scripts.pory"
	warpsilent MAP_CHANGU_CITY_GYM_5F, 5, 2
	goto ChanguCity_Gym_EventScript_Lift_41

ChanguCity_Gym_EventScript_Lift_48:
# 279 "data/maps/ChanguCity_Gym/scripts.pory"
	warpsilent MAP_CHANGU_CITY_GYM_6F, 11, 3
	goto ChanguCity_Gym_EventScript_Lift_41


ChanguCity_Gym_EventScript_Larry::
# 289 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_set FLAG_IS_CHAMPION, ChanguCity_Gym_EventScript_Larry_3
ChanguCity_Gym_EventScript_Larry_1:
# 292 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_LARRY, ChanguCity_Gym_Text_Intro, ChanguCity_Gym_Text_Defeat, ChanguCity_Gym_EventScript_Defeated, NO_MUSIC
# 293 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_Text_Post, MSGBOX_AUTOCLOSE
	end

ChanguCity_Gym_EventScript_Larry_2:
# 290 "data/maps/ChanguCity_Gym/scripts.pory"
	goto ChanguCity_Gym_EventScript_Rematch
	goto ChanguCity_Gym_EventScript_Larry_1

ChanguCity_Gym_EventScript_Larry_3:
# 289 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_Gym_EventScript_Larry_2
	goto ChanguCity_Gym_EventScript_Larry_1


ChanguCity_Gym_EventScript_Defeated::
# 298 "data/maps/ChanguCity_Gym/scripts.pory"
	setflag FLAG_BADGE07_GET
# 299 "data/maps/ChanguCity_Gym/scripts.pory"
	settrainerflag TRAINER_JIA_WEI
# 300 "data/maps/ChanguCity_Gym/scripts.pory"
	settrainerflag TRAINER_RAJAN
# 301 "data/maps/ChanguCity_Gym/scripts.pory"
	settrainerflag TRAINER_ZHEN_YU
# 302 "data/maps/ChanguCity_Gym/scripts.pory"
	settrainerflag TRAINER_SYAFIQ
# 303 "data/maps/ChanguCity_Gym/scripts.pory"
	settrainerflag TRAINER_XIN_YI
# 304 "data/maps/ChanguCity_Gym/scripts.pory"
	settrainerflag TRAINER_SURESH
# 305 "data/maps/ChanguCity_Gym/scripts.pory"
	settrainerflag TRAINER_WEE_KIAT
# 306 "data/maps/ChanguCity_Gym/scripts.pory"
	settrainerflag TRAINER_BOON_HUAT
# 307 "data/maps/ChanguCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 308 "data/maps/ChanguCity_Gym/scripts.pory"
	message ChanguCity_Gym_EventScript_Defeated_Text_0
# 309 "data/maps/ChanguCity_Gym/scripts.pory"
	waitfanfare
# 310 "data/maps/ChanguCity_Gym/scripts.pory"
	waitmessage
# 311 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Defeated_Text_1
# 312 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Defeated_Text_2
# 313 "data/maps/ChanguCity_Gym/scripts.pory"
	setvar VAR_0x8004, 4
# 314 "data/maps/ChanguCity_Gym/scripts.pory"
	call Common_EventScript_StampPermit
# 315 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_Text_Post
# 316 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end


ChanguCity_Gym_EventScript_LarryDesk::
# 321 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_LarryDesk_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_Board2F_1::
# 339 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Board2F_1_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_Board2F_2::
# 343 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Board2F_2_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_Board3F_1::
# 347 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Board3F_1_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_Board3F_2::
# 351 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Board3F_2_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_Board4F::
# 355 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Board4F_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_Board5F::
# 359 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Board5F_Text_0, MSGBOX_SIGN
	return


ChanguCity_Gym_EventScript_JiaWei::
# 365 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_JIA_WEI, ChanguCity_Gym_Text_JiaWeiIntro, ChanguCity_Gym_Text_JiaWeiDefeat
# 366 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_JiaWei_Text_0, MSGBOX_AUTOCLOSE
	end


ChanguCity_Gym_EventScript_Rajan::
# 379 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_RAJAN, ChanguCity_Gym_Text_RajanIntro, ChanguCity_Gym_Text_RajanDefeat
# 380 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Rajan_Text_0, MSGBOX_AUTOCLOSE
	end


ChanguCity_Gym_EventScript_ZhenYu::
# 393 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_ZHEN_YU, ChanguCity_Gym_Text_ZhenYuIntro, ChanguCity_Gym_Text_ZhenYuDefeat
# 394 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_ZhenYu_Text_0, MSGBOX_AUTOCLOSE
	end


ChanguCity_Gym_EventScript_Syafiq::
# 407 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_SYAFIQ, ChanguCity_Gym_Text_SyafiqIntro, ChanguCity_Gym_Text_SyafiqDefeat
# 408 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Syafiq_Text_0, MSGBOX_AUTOCLOSE
	end


ChanguCity_Gym_EventScript_XinYi::
# 421 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_XIN_YI, ChanguCity_Gym_Text_XinYiIntro, ChanguCity_Gym_Text_XinYiDefeat
# 422 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_XinYi_Text_0, MSGBOX_AUTOCLOSE
	end


ChanguCity_Gym_EventScript_Suresh::
# 435 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_SURESH, ChanguCity_Gym_Text_SureshIntro, ChanguCity_Gym_Text_SureshDefeat
# 436 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Suresh_Text_0, MSGBOX_AUTOCLOSE
	end


ChanguCity_Gym_EventScript_WeeKiat::
# 449 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_WEE_KIAT, ChanguCity_Gym_Text_WeeKiatIntro, ChanguCity_Gym_Text_WeeKiatDefeat
# 450 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_WeeKiat_Text_0, MSGBOX_AUTOCLOSE
	end


ChanguCity_Gym_EventScript_BoonHuat::
# 463 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_BOON_HUAT, ChanguCity_Gym_Text_BoonHuatIntro, ChanguCity_Gym_Text_BoonHuatDefeat
# 464 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_BoonHuat_Text_0, MSGBOX_AUTOCLOSE
	end


ChanguCity_Gym_EventScript_Rematch::
# 479 "data/maps/ChanguCity_Gym/scripts.pory"
	lock
# 480 "data/maps/ChanguCity_Gym/scripts.pory"
	faceplayer
# 481 "data/maps/ChanguCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_LARRY, ChanguCity_Gym_EventScript_Rematch_2
# 486 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 487 "data/maps/ChanguCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguCity_Gym_EventScript_Rematch_5
# 492 "data/maps/ChanguCity_Gym/scripts.pory"
	closemessage
# 493 "data/maps/ChanguCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_LARRY_2, ChanguCity_Gym_Text_RematchDefeat
# 494 "data/maps/ChanguCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_LARRY
# 495 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Rematch_Text_3
# 496 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end

ChanguCity_Gym_EventScript_Rematch_2:
# 482 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Rematch_Text_0
# 483 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end

ChanguCity_Gym_EventScript_Rematch_5:
# 488 "data/maps/ChanguCity_Gym/scripts.pory"
	msgbox ChanguCity_Gym_EventScript_Rematch_Text_2
# 489 "data/maps/ChanguCity_Gym/scripts.pory"
	release
	end


# 259 "data/maps/ChanguCity_Gym/scripts.pory"
ChanguCity_Gym_EventScript_Lift_Movement_0:
# 259 "data/maps/ChanguCity_Gym/scripts.pory"
	walk_up
# 259 "data/maps/ChanguCity_Gym/scripts.pory"
	face_down
	step_end

# 263 "data/maps/ChanguCity_Gym/scripts.pory"
ChanguCity_Gym_EventScript_Lift_Movement_1:
# 263 "data/maps/ChanguCity_Gym/scripts.pory"
	face_down
	step_end

ChanguCity_Gym_EventScript_Reception_Text_0:
# 34 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Reception: You beat Larry? He went\n"
	.string "straight out for lunch. That's how we\l"
	.string "know he's impressed.\p"
	.string "All the doors are open, and the lift will\n"
	.string "take you to any floor.$"

ChanguCity_Gym_EventScript_Reception_Text_1:
# 40 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Reception: Welcome to Changu City Gym!\n"
	.string "Do you have an appointment? No? Nobody\l"
	.string "ever does.\p"
	.string "Please wear this at all times.$"

ChanguCity_Gym_EventScript_Reception_Text_2:
# 43 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "{PLAYER} put on the Visitor Pass!$"

ChanguCity_Gym_EventScript_Reception_Text_3:
# 46 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Reception: It's good for the lift to 2F.\n"
	.string "Larry's on 6F, and for that you'll need\l"
	.string "the Director's Pass.\p"
	.string "One person, one pass. That's the rule.\n"
	.string "The desks upstairs will swap them for\l"
	.string "you.$"

ChanguCity_Gym_EventScript_Reception_Text_4:
# 50 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Reception: You're wearing the\n"
	.string "{STR_VAR_1} Pass.\p"
	.string "In a muddle? I can call every pass back\n"
	.string "to its own desk and give you a fresh\l"
	.string "Visitor Pass. Shall I?$"

ChanguCity_Gym_EventScript_Reception_Text_5:
# 54 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Reception: All done. Everything's back\n"
	.string "where it was this morning, and you're a\l"
	.string "visitor again.$"

ChanguCity_Gym_EventScript_Reception_Text_6:
# 56 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Reception: No problem. Mind the lift\n"
	.string "doors.$"

ChanguCity_Gym_EventScript_Guide_Text_0:
# 66 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "You beat Larry, and all that paperwork\n"
	.string "too! I'd give you a promotion if I could.$"

ChanguCity_Gym_EventScript_Guide_Text_1:
# 70 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Hey, Challenger! Larry's office is on 6F.\n"
	.string "The lift only stops where your pass\l"
	.string "allows, and only the Director's Pass\l"
	.string "goes that high.\p"
	.string "You can wear one pass at a time. The\n"
	.string "desks upstairs will swap the pass lying\l"
	.string "there for yours.\p"
	.string "Doors open for the colour you're\n"
	.string "wearing. Here's the trick, though. A\l"
	.string "pass lying on a desk opens the doors of\l"
	.string "its colour on that floor too!\p"
	.string "So think about where you leave each\n"
	.string "one. The register by the lift tells you\l"
	.string "where they all are.\p"
	.string "Larry uses Normal types, so Fighting\n"
	.string "moves are your best bet. And if it all\l"
	.string "goes wrong, Reception can start you\l"
	.string "again.$"

ChanguCity_Gym_EventScript_Visitor_Text_0:
# 76 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "I came in to ask about a parking ticket.\n"
	.string "That was Tuesday.\p"
	.string "They keep giving me a different pass.\n"
	.string "I've decided to sit down.$"

ChanguCity_Gym_EventScript_BoardLobby_Text_0:
# 81 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "CHANGU CITY GYM\n"
	.string "1F Reception\p"
	.string "2F Admissions\n"
	.string "3F IT\p"
	.string "4F Accounts\n"
	.string "5F Management\p"
	.string "6F Larry$"

ChanguCity_Gym_EventScript_Badge_Text_0:
# 86 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Changu City Pokémon Gym\p"
	.string "Larry's certified Trainers:\n"
	.string "{PLAYER}$"

ChanguCity_Gym_EventScript_Badge_Text_1:
# 88 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Changu City Pokémon Gym\p"
	.string "Larry's certified Trainers:\n"
	.string "None yet.$"

ChanguCity_Gym_EventScript_PassDesk_Text_0:
# 122 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "You're the one who beat Larry! He's had\n"
	.string "all the doors left open since. He says it\l"
	.string "saves everyone a walk.$"

ChanguCity_Gym_EventScript_PassDesk_Text_1:
# 128 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "You're not wearing a pass! Please see\n"
	.string "Reception on 1F.$"

ChanguCity_Gym_EventScript_PassDesk_Text_2:
# 134 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Admissions: One pass in, one pass out. I\n"
	.string "don't make the rules, I laminate them.$"

ChanguCity_Gym_EventScript_PassDesk_Text_3:
# 136 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "IT Support: Have you tried taking your\n"
	.string "pass off and putting it on again?$"

ChanguCity_Gym_EventScript_PassDesk_Text_4:
# 138 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Accounts: Every pass has to balance.\n"
	.string "Give me one, take one.$"

ChanguCity_Gym_EventScript_PassDesk_Text_5:
# 140 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Management: Let's circle back on that\n"
	.string "pass of yours, shall we?$"

ChanguCity_Gym_EventScript_PassDesk_Text_6:
# 142 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Larry's Secretary: How did you get in\n"
	.string "here? I didn't think anybody could.$"

ChanguCity_Gym_EventScript_PassDesk_Text_7:
# 144 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Around your neck: {STR_VAR_1}\n"
	.string "On the desk: {STR_VAR_2}\p"
	.string "Swap the passes?$"

ChanguCity_Gym_EventScript_PassDesk_Text_8:
# 150 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "{PLAYER} put on the {STR_VAR_1}\n"
	.string "Pass, and left the {STR_VAR_2} Pass\l"
	.string "on the desk.$"

ChanguCity_Gym_EventScript_PassDesk_Text_9:
# 152 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "While it lies there, the {STR_VAR_3}\n"
	.string "doors on this floor will stay open.$"

ChanguCity_Gym_EventScript_Door_Text_0:
# 184 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "It's locked, and the lamps over it glow\n"
	.string "{STR_VAR_3}.\p"
	.string "It opens for the {STR_VAR_1} Pass,\n"
	.string "worn by you or lying on a desk on this\l"
	.string "floor.$"

ChanguCity_Gym_EventScript_Lift_Text_0:
# 196 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "The panel blinks at you.\p"
	.string "“NO PASS. PLEASE SEE RECEPTION.”$"

ChanguCity_Gym_EventScript_Lift_Text_1:
# 201 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Which floor?$"

ChanguCity_Gym_EventScript_Lift_Text_2:
# 203 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "{STR_VAR_1} Pass: accepted.\n"
	.string "Which floor?$"

ChanguCity_Gym_EventScript_Lift_Text_3:
# 209 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "6F  Larry$"

ChanguCity_Gym_EventScript_Lift_Text_4:
# 214 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "5F  Management$"

ChanguCity_Gym_EventScript_Lift_Text_5:
# 219 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "4F  Accounts$"

ChanguCity_Gym_EventScript_Lift_Text_6:
# 224 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "3F  IT$"

ChanguCity_Gym_EventScript_Lift_Text_7:
# 229 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "2F  Admissions$"

ChanguCity_Gym_EventScript_Lift_Text_8:
# 234 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "1F  Reception$"

ChanguCity_Gym_EventScript_Lift_Text_9:
# 237 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Pass register$"

ChanguCity_Gym_EventScript_Lift_Text_10:
# 239 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Exit$"

ChanguCity_Gym_EventScript_Defeated_Text_0:
# 308 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "{PLAYER} received the Plain Badge!$"

ChanguCity_Gym_EventScript_Defeated_Text_1:
# 311 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Larry: I'll have the doors left open and\n"
	.string "the lift unlocked. It's less work for\l"
	.string "everybody.$"

ChanguCity_Gym_EventScript_Defeated_Text_2:
# 312 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Larry: That Badge lets your Pokémon\n"
	.string "use Waterfall outside of battle, too.\p"
	.string "I've never needed to.$"

ChanguCity_Gym_EventScript_LarryDesk_Text_0:
# 321 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Three reports, all finished early, and a\n"
	.string "takeaway menu with one dish circled.$"

ChanguCity_Gym_EventScript_Board2F_1_Text_0:
# 339 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "ADMISSIONS NOTICE\p"
	.string "Staff leaving a pass on a desk should\n"
	.string "know that it opens every door of its\l"
	.string "colour on this floor.\p"
	.string "This is a feature.$"

ChanguCity_Gym_EventScript_Board2F_2_Text_0:
# 343 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "LOST PROPERTY\p"
	.string "One umbrella, one lunch box, one\n"
	.string "Director's Pass (claimed).$"

ChanguCity_Gym_EventScript_Board3F_1_Text_0:
# 347 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "IT NOTICE\p"
	.string "The stairs are two red doors away from\n"
	.string "the lift. Yes, we know. Your ticket is\l"
	.string "number 4,016 in the queue.$"

ChanguCity_Gym_EventScript_Board3F_2_Text_0:
# 351 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "IT NOTICE\p"
	.string "The red door won't close while the Red\n"
	.string "Pass is on this desk. It's not broken.\l"
	.string "Please stop reporting it.$"

ChanguCity_Gym_EventScript_Board4F_Text_0:
# 355 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "ACCOUNTS NOTICE\p"
	.string "The way to the back stairs is through\n"
	.string "the yellow doors. Claims for shoe\l"
	.string "leather will not be accepted.$"

ChanguCity_Gym_EventScript_Board5F_Text_0:
# 359 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "MANAGEMENT NOTICE\p"
	.string "This floor is for Blue Pass holders.\n"
	.string "Everyone else should ask a Blue Pass to\l"
	.string "wait here for them.$"

ChanguCity_Gym_EventScript_JiaWei_Text_0:
# 366 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Jia Wei: I'm only here for two years. I\n"
	.string "count the days on the back of my pass.$"

ChanguCity_Gym_EventScript_Rajan_Text_0:
# 380 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Rajan: The Director's Pass is just up\n"
	.string "there. Getting it out again is the other\l"
	.string "half of the job.$"

ChanguCity_Gym_EventScript_ZhenYu_Text_0:
# 394 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Zhen Yu: You can come down here\n"
	.string "without wearing Red, you know. Just\l"
	.string "leave it on our desk.$"

ChanguCity_Gym_EventScript_Syafiq_Text_0:
# 408 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Syafiq: I've guarded this sofa since\n"
	.string "March. It's never once tried to escape.$"

ChanguCity_Gym_EventScript_XinYi_Text_0:
# 422 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Xin Yi: I do our posts. Larry's lunch\n"
	.string "photo got nine thousand likes. He\l"
	.string "doesn't know.$"

ChanguCity_Gym_EventScript_Suresh_Text_0:
# 436 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Suresh: The stairs at the back go down\n"
	.string "to 3F, on the far side from the lift.$"

ChanguCity_Gym_EventScript_WeeKiat_Text_0:
# 450 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Wee Kiat: Up here twice in one day?\n"
	.string "You're working harder than I am.$"

ChanguCity_Gym_EventScript_BoonHuat_Text_0:
# 464 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Boon Huat: There's nothing on this side\n"
	.string "of the floor but me and the coffee.\l"
	.string "That's why I like it.$"

ChanguCity_Gym_EventScript_Rematch_Text_0:
# 482 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "One battle a day. That's normal. Come\n"
	.string "back tomorrow.$"

ChanguCity_Gym_EventScript_Rematch_Text_1:
# 486 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Larry: Oh. You again. The League says I\n"
	.string "have to offer you a rematch. So.\l"
	.string "Rematch?$"

ChanguCity_Gym_EventScript_Rematch_Text_2:
# 488 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Good. I'll get back to my nap.$"

ChanguCity_Gym_EventScript_Rematch_Text_3:
# 495 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Tomorrow, if you must. I'll be here.\n"
	.string "Unfortunately.$"

ChanguCity_Gym_Text_Intro::
# 324 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Larry: I'm Larry. Paldea's Champion sent\n"
	.string "me here to build bridges with the Tosa\l"
	.string "League.\p"
	.string "Normal battle, normal Pokémon. Let's get\n"
	.string "this over with.$"

ChanguCity_Gym_Text_Defeat::
# 328 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "…Well. That's that, then.$"

ChanguCity_Gym_Text_Post::
# 332 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Larry: I'd like to go home and have a\n"
	.string "nap now. That's normal, isn't it?$"

ChanguCity_Gym_Text_JiaWeiIntro::
# 370 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Halt! Pass, please! Oh, it's the right\n"
	.string "one. Can we battle anyway?$"

ChanguCity_Gym_Text_JiaWeiDefeat::
# 374 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Sir! Yes, sir! I lost, sir!$"

ChanguCity_Gym_Text_RajanIntro::
# 384 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "I retired from this office ten years\n"
	.string "ago. I still can't find the way out.$"

ChanguCity_Gym_Text_RajanDefeat::
# 388 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Splendid. I haven't had that much fun\n"
	.string "since the last audit.$"

ChanguCity_Gym_Text_ZhenYuIntro::
# 398 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Don't touch the servers! Don't look at\n"
	.string "the servers! Don't breathe near the\l"
	.string "servers!$"

ChanguCity_Gym_Text_ZhenYuDefeat::
# 402 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Fatal error.$"

ChanguCity_Gym_Text_SyafiqIntro::
# 412 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "You came in the back way? Nobody comes\n"
	.string "in the back way!$"

ChanguCity_Gym_Text_SyafiqDefeat::
# 416 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "I'll have to write a report about this.$"

ChanguCity_Gym_Text_XinYiIntro::
# 426 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "A challenger in Accounts! Hold still,\n"
	.string "this is going straight on our story!$"

ChanguCity_Gym_Text_XinYiDefeat::
# 430 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Okay, I'm cropping that bit out.$"

ChanguCity_Gym_Text_SureshIntro::
# 440 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Have you got five minutes? It's never\n"
	.string "five minutes.$"

ChanguCity_Gym_Text_SureshDefeat::
# 444 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Let's take this offline.$"

ChanguCity_Gym_Text_WeeKiatIntro::
# 454 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Who let you onto the Management floor?\n"
	.string "Never mind. Show me your numbers!$"

ChanguCity_Gym_Text_WeeKiatDefeat::
# 458 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "Those are very good numbers.$"

ChanguCity_Gym_Text_BoonHuatIntro::
# 468 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "I teach the managers to breathe. In…\n"
	.string "and out… and battle!$"

ChanguCity_Gym_Text_BoonHuatDefeat::
# 472 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "And… relax.$"

ChanguCity_Gym_Text_RematchDefeat::
# 500 "data/maps/ChanguCity_Gym/scripts.pory"
	.string "…Well. That's that, then. Again.$"
