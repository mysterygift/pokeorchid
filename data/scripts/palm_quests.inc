PalmQuests_EventScript_Ring::
# 14 "data/scripts/palm_quests.pory"
	delay 20
# 15 "data/scripts/palm_quests.pory"
	playse SE_POKENAV_CALL
# 16 "data/scripts/palm_quests.pory"
	waitse
	return


PalmQuests_EventScript_Intro::
# 21 "data/scripts/palm_quests.pory"
	lockall
# 22 "data/scripts/palm_quests.pory"
	call PalmQuests_EventScript_Ring
# 23 "data/scripts/palm_quests.pory"
	switch VAR_0x8004
# 24 "data/scripts/palm_quests.pory"
	case PALM_QUEST_TUNNELS, PalmQuests_EventScript_Intro_3
# 26 "data/scripts/palm_quests.pory"
	case PALM_QUEST_POND, PalmQuests_EventScript_Intro_4
# 28 "data/scripts/palm_quests.pory"
	case PALM_QUEST_WARNING, PalmQuests_EventScript_Intro_5
# 30 "data/scripts/palm_quests.pory"
	case PALM_QUEST_FARM, PalmQuests_EventScript_Intro_6
# 32 "data/scripts/palm_quests.pory"
	case PALM_QUEST_SEA, PalmQuests_EventScript_Intro_7
# 34 "data/scripts/palm_quests.pory"
	case PALM_QUEST_LOOSE, PalmQuests_EventScript_Intro_8
PalmQuests_EventScript_Intro_1:
# 37 "data/scripts/palm_quests.pory"
	waitmessage
# 38 "data/scripts/palm_quests.pory"
	closemessage
# 39 "data/scripts/palm_quests.pory"
	special PalmQuests_SetIntroduced
# 40 "data/scripts/palm_quests.pory"
	compare VAR_0x8004, PALM_QUEST_POND
	goto_if_eq PalmQuests_EventScript_Intro_10
PalmQuests_EventScript_Intro_9:
# 44 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Intro_Text_0, MSGBOX_ROTOM
# 45 "data/scripts/palm_quests.pory"
	releaseall
	end

PalmQuests_EventScript_Intro_3:
# 25 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_IntroTunnels
	goto PalmQuests_EventScript_Intro_1

PalmQuests_EventScript_Intro_4:
# 27 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_IntroPond
	goto PalmQuests_EventScript_Intro_1

PalmQuests_EventScript_Intro_5:
# 29 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_IntroWarning
	goto PalmQuests_EventScript_Intro_1

PalmQuests_EventScript_Intro_6:
# 31 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_IntroFarm
	goto PalmQuests_EventScript_Intro_1

PalmQuests_EventScript_Intro_7:
# 33 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_IntroSea
	goto PalmQuests_EventScript_Intro_1

PalmQuests_EventScript_Intro_8:
# 35 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_IntroLoose
	goto PalmQuests_EventScript_Intro_1

PalmQuests_EventScript_Intro_10:
# 41 "data/scripts/palm_quests.pory"
	setvar VAR_0x8006, ITEM_KINGS_ROCK
# 42 "data/scripts/palm_quests.pory"
	call PalmQuests_EventScript_Parcel
	goto PalmQuests_EventScript_Intro_9


PalmQuests_EventScript_Finding::
# 50 "data/scripts/palm_quests.pory"
	lockall
# 51 "data/scripts/palm_quests.pory"
	call PalmQuests_EventScript_Ring
# 52 "data/scripts/palm_quests.pory"
	switch VAR_0x8004
# 53 "data/scripts/palm_quests.pory"
	case PALM_QUEST_TUNNELS, PalmQuests_EventScript_Finding_3
# 56 "data/scripts/palm_quests.pory"
	case PALM_QUEST_POND, PalmQuests_EventScript_Finding_4
# 59 "data/scripts/palm_quests.pory"
	case PALM_QUEST_WARNING, PalmQuests_EventScript_Finding_5
# 66 "data/scripts/palm_quests.pory"
	case PALM_QUEST_FARM, PalmQuests_EventScript_Finding_6
# 69 "data/scripts/palm_quests.pory"
	case PALM_QUEST_SEA, PalmQuests_EventScript_Finding_7
# 72 "data/scripts/palm_quests.pory"
	case PALM_QUEST_LOOSE, PalmQuests_EventScript_Finding_8
PalmQuests_EventScript_Finding_1:
# 76 "data/scripts/palm_quests.pory"
	waitmessage
# 77 "data/scripts/palm_quests.pory"
	closemessage
# 78 "data/scripts/palm_quests.pory"
	special PalmQuests_SetHeard
# 79 "data/scripts/palm_quests.pory"
	call PalmQuests_EventScript_Parcel
# 80 "data/scripts/palm_quests.pory"
	special PalmQuests_CountHeard
# 81 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, PALM_QUESTS_TO_SIGN
	goto_if_eq PalmQuests_EventScript_Finding_11
PalmQuests_EventScript_Finding_9:
# 87 "data/scripts/palm_quests.pory"
	releaseall
	end

PalmQuests_EventScript_Finding_3:
# 54 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_FindTunnels
# 55 "data/scripts/palm_quests.pory"
	setvar VAR_0x8006, ITEM_LEAF_STONE
	goto PalmQuests_EventScript_Finding_1

PalmQuests_EventScript_Finding_4:
# 57 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_FindPond
# 58 "data/scripts/palm_quests.pory"
	setvar VAR_0x8006, ITEM_PRISM_SCALE
	goto PalmQuests_EventScript_Finding_1

PalmQuests_EventScript_Finding_5:
# 60 "data/scripts/palm_quests.pory"
	compare VAR_POWER_PLANT_STORY, 2
	goto_if_ge PalmQuests_EventScript_Finding_15
# 63 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_FindWarning
PalmQuests_EventScript_Finding_14:
# 65 "data/scripts/palm_quests.pory"
	setvar VAR_0x8006, ITEM_SCOPE_LENS
	goto PalmQuests_EventScript_Finding_1

PalmQuests_EventScript_Finding_6:
# 67 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_FindFarm
# 68 "data/scripts/palm_quests.pory"
	setvar VAR_0x8006, ITEM_MIRACLE_SEED
	goto PalmQuests_EventScript_Finding_1

PalmQuests_EventScript_Finding_7:
# 70 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_FindSea
# 71 "data/scripts/palm_quests.pory"
	setvar VAR_0x8006, ITEM_MYSTIC_WATER
	goto PalmQuests_EventScript_Finding_1

PalmQuests_EventScript_Finding_8:
# 73 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_FindLoose
# 74 "data/scripts/palm_quests.pory"
	setvar VAR_0x8006, ITEM_ABILITY_CAPSULE
	goto PalmQuests_EventScript_Finding_1

PalmQuests_EventScript_Finding_10:
# 82 "data/scripts/palm_quests.pory"
	call PalmQuests_EventScript_Ring
# 83 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_Invite
# 84 "data/scripts/palm_quests.pory"
	waitmessage
# 85 "data/scripts/palm_quests.pory"
	closemessage
	goto PalmQuests_EventScript_Finding_9

PalmQuests_EventScript_Finding_11:
# 81 "data/scripts/palm_quests.pory"
	goto_if_unset FLAG_PALM_SIGNED, PalmQuests_EventScript_Finding_10
	goto PalmQuests_EventScript_Finding_9

PalmQuests_EventScript_Finding_15:
# 61 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_FindWarningAfterBang
	goto PalmQuests_EventScript_Finding_14


PalmQuests_EventScript_Parcel::
# 93 "data/scripts/palm_quests.pory"
	bufferitemname STR_VAR_2, VAR_0x8006
# 94 "data/scripts/palm_quests.pory"
	checkitemspace VAR_0x8006
# 95 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_Parcel_2
# 100 "data/scripts/palm_quests.pory"
	addpcitem VAR_0x8006
# 101 "data/scripts/palm_quests.pory"
	playfanfare MUS_OBTAIN_ITEM
# 102 "data/scripts/palm_quests.pory"
	message PalmQuests_EventScript_Parcel_Text_1
PalmQuests_EventScript_Parcel_1:
# 104 "data/scripts/palm_quests.pory"
	waitmessage
# 105 "data/scripts/palm_quests.pory"
	waitfanfare
# 106 "data/scripts/palm_quests.pory"
	waitbuttonpress
# 107 "data/scripts/palm_quests.pory"
	closemessage
	return

PalmQuests_EventScript_Parcel_2:
# 96 "data/scripts/palm_quests.pory"
	additem VAR_0x8006
# 97 "data/scripts/palm_quests.pory"
	playfanfare MUS_OBTAIN_ITEM
# 98 "data/scripts/palm_quests.pory"
	message PalmQuests_EventScript_Parcel_Text_0
	goto PalmQuests_EventScript_Parcel_1


PalmQuests_EventScript_SengCall::
# 112 "data/scripts/palm_quests.pory"
	lockall
# 113 "data/scripts/palm_quests.pory"
	call PalmQuests_EventScript_Ring
# 114 "data/scripts/palm_quests.pory"
	pokenavcall PalmQuests_Text_SengCall
# 115 "data/scripts/palm_quests.pory"
	waitmessage
# 116 "data/scripts/palm_quests.pory"
	closemessage
# 117 "data/scripts/palm_quests.pory"
	special PalmQuests_SetIntroduced
# 118 "data/scripts/palm_quests.pory"
	releaseall
	end


PalmQuests_EventScript_TunnelsStarted::
# 124 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_TUNNELS
# 125 "data/scripts/palm_quests.pory"
	special PalmQuests_SetIntroduced
	return


PalmQuests_EventScript_ReadyEvening::
# 193 "data/scripts/palm_quests.pory"
	compare VAR_TELOK_TOWN_STATE, 4
	goto_if_ge PalmQuests_EventScript_ReadyEvening_4
PalmQuests_EventScript_ReadyEvening_1:
	return

PalmQuests_EventScript_ReadyEvening_2:
# 194 "data/scripts/palm_quests.pory"
	special PalmQuests_CountHeard
# 195 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, PALM_QUESTS_TO_SIGN
	goto_if_ge PalmQuests_EventScript_ReadyEvening_8
	goto PalmQuests_EventScript_ReadyEvening_1

PalmQuests_EventScript_ReadyEvening_3:
# 193 "data/scripts/palm_quests.pory"
	goto_if_unset FLAG_TEMP_PETITION_HIDE_NOTABLE, PalmQuests_EventScript_ReadyEvening_2
	goto PalmQuests_EventScript_ReadyEvening_1

PalmQuests_EventScript_ReadyEvening_4:
# 193 "data/scripts/palm_quests.pory"
	goto_if_unset FLAG_PALM_SIGNED, PalmQuests_EventScript_ReadyEvening_3
	goto PalmQuests_EventScript_ReadyEvening_1

PalmQuests_EventScript_ReadyEvening_8:
# 196 "data/scripts/palm_quests.pory"
	setvar VAR_TEMP_3, 1
	goto PalmQuests_EventScript_ReadyEvening_1


PalmQuests_EventScript_Evening::
# 203 "data/scripts/palm_quests.pory"
	lockall
# 204 "data/scripts/palm_quests.pory"
	setvar VAR_TEMP_3, 0
# 205 "data/scripts/palm_quests.pory"
	playse SE_PIN
# 206 "data/scripts/palm_quests.pory"
	applymovement LOCALID_PALM_LABS_PROF, PalmQuests_EventScript_Evening_Movement_0
# 207 "data/scripts/palm_quests.pory"
	waitmovement 0
# 208 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_0
# 209 "data/scripts/palm_quests.pory"
	closemessage
# 210 "data/scripts/palm_quests.pory"
	fadescreen FADE_TO_BLACK
# 211 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_1
# 212 "data/scripts/palm_quests.pory"
	closemessage
# 213 "data/scripts/palm_quests.pory"
	fadescreen FADE_FROM_BLACK
# 214 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_2
# 215 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_TUNNELS
# 216 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 217 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_Evening_2
PalmQuests_EventScript_Evening_1:
# 220 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_POND
# 221 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 222 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_Evening_5
PalmQuests_EventScript_Evening_4:
# 225 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_WARNING
# 226 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 227 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_Evening_8
PalmQuests_EventScript_Evening_7:
# 230 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_FARM
# 231 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 232 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_Evening_11
PalmQuests_EventScript_Evening_10:
# 235 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_SEA
# 236 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 237 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_Evening_14
PalmQuests_EventScript_Evening_13:
# 240 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_LOOSE
# 241 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 242 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_Evening_17
PalmQuests_EventScript_Evening_16:
# 245 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_9
# 246 "data/scripts/palm_quests.pory"
	playfanfare MUS_OBTAIN_ITEM
# 247 "data/scripts/palm_quests.pory"
	message PalmQuests_EventScript_Evening_Text_10
# 248 "data/scripts/palm_quests.pory"
	waitmessage
# 249 "data/scripts/palm_quests.pory"
	waitfanfare
# 250 "data/scripts/palm_quests.pory"
	waitbuttonpress
# 251 "data/scripts/palm_quests.pory"
	setflag FLAG_PALM_SIGNED
# 252 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_11
# 253 "data/scripts/palm_quests.pory"
	closemessage
# 254 "data/scripts/palm_quests.pory"
	releaseall
	end

PalmQuests_EventScript_Evening_2:
# 218 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_3
	goto PalmQuests_EventScript_Evening_1

PalmQuests_EventScript_Evening_5:
# 223 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_4
	goto PalmQuests_EventScript_Evening_4

PalmQuests_EventScript_Evening_8:
# 228 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_5
	goto PalmQuests_EventScript_Evening_7

PalmQuests_EventScript_Evening_11:
# 233 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_6
	goto PalmQuests_EventScript_Evening_10

PalmQuests_EventScript_Evening_14:
# 238 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_7
	goto PalmQuests_EventScript_Evening_13

PalmQuests_EventScript_Evening_17:
# 243 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Evening_Text_8
	goto PalmQuests_EventScript_Evening_16


PalmQuests_EventScript_Prof::
# 260 "data/scripts/palm_quests.pory"
	lock
# 261 "data/scripts/palm_quests.pory"
	faceplayer
# 262 "data/scripts/palm_quests.pory"
	goto_if_set FLAG_PALM_SIGNED, PalmQuests_EventScript_Prof_2
# 269 "data/scripts/palm_quests.pory"
	compare VAR_ORCHID_RESEARCH, 2
	goto_if_ge PalmQuests_EventScript_Prof_3
# 272 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Prof_Text_3
PalmQuests_EventScript_Prof_1:
# 274 "data/scripts/palm_quests.pory"
	closemessage
# 275 "data/scripts/palm_quests.pory"
	applymovement LOCALID_PALM_LABS_PROF, PalmQuests_EventScript_Prof_Movement_0
# 276 "data/scripts/palm_quests.pory"
	waitmovement 0
# 277 "data/scripts/palm_quests.pory"
	release
	return

PalmQuests_EventScript_Prof_2:
# 263 "data/scripts/palm_quests.pory"
	special PalmQuests_CountHeard
# 264 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, PALM_QUEST_COUNT
	goto_if_eq PalmQuests_EventScript_Prof_7
# 267 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Prof_Text_1
	goto PalmQuests_EventScript_Prof_1

PalmQuests_EventScript_Prof_3:
# 270 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Prof_Text_2
	goto PalmQuests_EventScript_Prof_1

PalmQuests_EventScript_Prof_7:
# 265 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Prof_Text_0
	goto PalmQuests_EventScript_Prof_1


PalmQuests_EventScript_FindingsWall::
# 284 "data/scripts/palm_quests.pory"
	special PalmQuests_CountHeard
# 285 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, 0
	goto_if_eq PalmQuests_EventScript_FindingsWall_2
# 289 "data/scripts/palm_quests.pory"
	lockall
# 290 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_FindingsWall_Text_1
# 291 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_TUNNELS
# 292 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 293 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_FindingsWall_5
PalmQuests_EventScript_FindingsWall_4:
# 296 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_POND
# 297 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 298 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_FindingsWall_8
PalmQuests_EventScript_FindingsWall_7:
# 301 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_WARNING
# 302 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 303 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_FindingsWall_11
PalmQuests_EventScript_FindingsWall_10:
# 306 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_FARM
# 307 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 308 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_FindingsWall_14
PalmQuests_EventScript_FindingsWall_13:
# 311 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_SEA
# 312 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 313 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_FindingsWall_17
PalmQuests_EventScript_FindingsWall_16:
# 316 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_LOOSE
# 317 "data/scripts/palm_quests.pory"
	special PalmQuests_IsHeard
# 318 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_FindingsWall_20
PalmQuests_EventScript_FindingsWall_19:
# 321 "data/scripts/palm_quests.pory"
	closemessage
# 322 "data/scripts/palm_quests.pory"
	releaseall
	end

PalmQuests_EventScript_FindingsWall_2:
# 286 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_FindingsWall_Text_0, MSGBOX_SIGN
	end

PalmQuests_EventScript_FindingsWall_5:
# 294 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_FindingsWall_Text_2
	goto PalmQuests_EventScript_FindingsWall_4

PalmQuests_EventScript_FindingsWall_8:
# 299 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_FindingsWall_Text_3
	goto PalmQuests_EventScript_FindingsWall_7

PalmQuests_EventScript_FindingsWall_11:
# 304 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_FindingsWall_Text_4
	goto PalmQuests_EventScript_FindingsWall_10

PalmQuests_EventScript_FindingsWall_14:
# 309 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_FindingsWall_Text_5
	goto PalmQuests_EventScript_FindingsWall_13

PalmQuests_EventScript_FindingsWall_17:
# 314 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_FindingsWall_Text_6
	goto PalmQuests_EventScript_FindingsWall_16

PalmQuests_EventScript_FindingsWall_20:
# 319 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_FindingsWall_Text_7
	goto PalmQuests_EventScript_FindingsWall_19


PalmQuests_EventScript_ReadyDock::
# 329 "data/scripts/palm_quests.pory"
	special PalmQuests_IsBackFromTiksi
# 330 "data/scripts/palm_quests.pory"
	goto_if_set FLAG_PALM_MET_OFF_BOAT, PalmQuests_EventScript_ReadyDock_2
# 330 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PalmQuests_EventScript_ReadyDock_2
# 333 "data/scripts/palm_quests.pory"
	setvar VAR_TEMP_4, 1
PalmQuests_EventScript_ReadyDock_1:
	return

PalmQuests_EventScript_ReadyDock_2:
# 331 "data/scripts/palm_quests.pory"
	setflag FLAG_TEMP_4
	goto PalmQuests_EventScript_ReadyDock_1


PalmQuests_EventScript_Dock::
# 339 "data/scripts/palm_quests.pory"
	lockall
# 340 "data/scripts/palm_quests.pory"
	setvar VAR_TEMP_4, 0
# 341 "data/scripts/palm_quests.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 342 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Dock_Text_0
# 343 "data/scripts/palm_quests.pory"
	closemessage
# 344 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 345 "data/scripts/palm_quests.pory"
	removeobject LOCALID_WAVEBREAK_PALM
# 346 "data/scripts/palm_quests.pory"
	setflag FLAG_PALM_MET_OFF_BOAT
# 347 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 348 "data/scripts/palm_quests.pory"
	releaseall
	end


PalmQuests_EventScript_PlaceAbsol::
# 357 "data/scripts/palm_quests.pory"
	gettimeofday
# 358 "data/scripts/palm_quests.pory"
	getcaughtmon SPECIES_ABSOL
# 359 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_PlaceAbsol_2
# 359 "data/scripts/palm_quests.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_ne PalmQuests_EventScript_PlaceAbsol_2
# 359 "data/scripts/palm_quests.pory"
	goto_if_unset FLAG_BADGE04_GET, PalmQuests_EventScript_PlaceAbsol_2
PalmQuests_EventScript_PlaceAbsol_1:
	return

PalmQuests_EventScript_PlaceAbsol_2:
# 360 "data/scripts/palm_quests.pory"
	setflag FLAG_TEMP_1
	goto PalmQuests_EventScript_PlaceAbsol_1


PalmQuests_EventScript_Absol::
# 366 "data/scripts/palm_quests.pory"
	lock
# 367 "data/scripts/palm_quests.pory"
	faceplayer
# 368 "data/scripts/palm_quests.pory"
	playmoncry SPECIES_ABSOL, CRY_MODE_ENCOUNTER
# 369 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Absol_Text_0
# 370 "data/scripts/palm_quests.pory"
	waitmoncry
# 371 "data/scripts/palm_quests.pory"
	closemessage
# 372 "data/scripts/palm_quests.pory"
	setwildbattle SPECIES_ABSOL, 30
# 373 "data/scripts/palm_quests.pory"
	dowildbattle
# 374 "data/scripts/palm_quests.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 375 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq PalmQuests_EventScript_Absol_2
# 377 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_eq PalmQuests_EventScript_Absol_3
# 377 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, B_OUTCOME_RAN
	goto_if_eq PalmQuests_EventScript_Absol_3
# 377 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, B_OUTCOME_MON_FLED
	goto_if_eq PalmQuests_EventScript_Absol_3
PalmQuests_EventScript_Absol_1:
# 383 "data/scripts/palm_quests.pory"
	release
	return

PalmQuests_EventScript_Absol_2:
# 376 "data/scripts/palm_quests.pory"
	removeobject VAR_LAST_TALKED
	goto PalmQuests_EventScript_Absol_1

PalmQuests_EventScript_Absol_3:
# 378 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 379 "data/scripts/palm_quests.pory"
	removeobject VAR_LAST_TALKED
# 380 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 381 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Absol_Text_1
	goto PalmQuests_EventScript_Absol_1


PalmQuests_EventScript_PlaceStunfisk::
# 388 "data/scripts/palm_quests.pory"
	getcaughtmon SPECIES_STUNFISK_GALAR
# 389 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_PlaceStunfisk_2
# 389 "data/scripts/palm_quests.pory"
	goto_if_unset FLAG_CHANGU_TOWER_MATT_DEFEATED, PalmQuests_EventScript_PlaceStunfisk_2
PalmQuests_EventScript_PlaceStunfisk_1:
	return

PalmQuests_EventScript_PlaceStunfisk_2:
# 390 "data/scripts/palm_quests.pory"
	setflag FLAG_TEMP_1
	goto PalmQuests_EventScript_PlaceStunfisk_1


PalmQuests_EventScript_Stunfisk::
# 396 "data/scripts/palm_quests.pory"
	lock
# 397 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Stunfisk_Text_0
# 398 "data/scripts/palm_quests.pory"
	playmoncry SPECIES_STUNFISK_GALAR, CRY_MODE_ENCOUNTER
# 399 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Stunfisk_Text_1
# 400 "data/scripts/palm_quests.pory"
	waitmoncry
# 401 "data/scripts/palm_quests.pory"
	closemessage
# 402 "data/scripts/palm_quests.pory"
	setwildbattle SPECIES_STUNFISK_GALAR, 42
# 403 "data/scripts/palm_quests.pory"
	dowildbattle
# 404 "data/scripts/palm_quests.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 405 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq PalmQuests_EventScript_Stunfisk_2
# 407 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_eq PalmQuests_EventScript_Stunfisk_3
# 407 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, B_OUTCOME_RAN
	goto_if_eq PalmQuests_EventScript_Stunfisk_3
# 407 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, B_OUTCOME_MON_FLED
	goto_if_eq PalmQuests_EventScript_Stunfisk_3
PalmQuests_EventScript_Stunfisk_1:
# 413 "data/scripts/palm_quests.pory"
	release
	return

PalmQuests_EventScript_Stunfisk_2:
# 406 "data/scripts/palm_quests.pory"
	removeobject VAR_LAST_TALKED
	goto PalmQuests_EventScript_Stunfisk_1

PalmQuests_EventScript_Stunfisk_3:
# 408 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 409 "data/scripts/palm_quests.pory"
	removeobject VAR_LAST_TALKED
# 410 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 411 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_Stunfisk_Text_2
	goto PalmQuests_EventScript_Stunfisk_1


PalmQuests_EventScript_PlaceHollowRanger::
# 421 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_POND
# 422 "data/scripts/palm_quests.pory"
	special PalmQuests_CornerOpen
# 423 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_PlaceHollowRanger_2
PalmQuests_EventScript_PlaceHollowRanger_1:
	return

PalmQuests_EventScript_PlaceHollowRanger_2:
# 424 "data/scripts/palm_quests.pory"
	setobjectxyperm LOCALID_NTR_HOLLOW_RANGER, 18, 91
# 425 "data/scripts/palm_quests.pory"
	setobjectmovementtype LOCALID_NTR_HOLLOW_RANGER, MOVEMENT_TYPE_FACE_DOWN
	goto PalmQuests_EventScript_PlaceHollowRanger_1


PalmQuests_EventScript_PlaceMeadowRanger::
# 431 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_FARM
# 432 "data/scripts/palm_quests.pory"
	special PalmQuests_CornerOpen
# 433 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PalmQuests_EventScript_PlaceMeadowRanger_2
PalmQuests_EventScript_PlaceMeadowRanger_1:
	end

PalmQuests_EventScript_PlaceMeadowRanger_2:
# 434 "data/scripts/palm_quests.pory"
	setobjectxyperm LOCALID_SOUTH_TOSA_MEADOW_RANGER, 48, 43
# 435 "data/scripts/palm_quests.pory"
	setobjectmovementtype LOCALID_SOUTH_TOSA_MEADOW_RANGER, MOVEMENT_TYPE_FACE_DOWN
	goto PalmQuests_EventScript_PlaceMeadowRanger_1


PalmQuests_EventScript_HollowRanger::
# 441 "data/scripts/palm_quests.pory"
	lock
# 442 "data/scripts/palm_quests.pory"
	faceplayer
# 443 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_POND
# 444 "data/scripts/palm_quests.pory"
	special PalmQuests_CornerOpen
# 445 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PalmQuests_EventScript_HollowRanger_2
# 450 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_HollowRanger_Text_1
# 451 "data/scripts/palm_quests.pory"
	getobjectxy LOCALID_NTR_HOLLOW_RANGER, CURRENT_POSITION, VAR_0x8005, VAR_0x8006
# 452 "data/scripts/palm_quests.pory"
	compare VAR_0x8005, 17
	goto_if_eq PalmQuests_EventScript_HollowRanger_6
PalmQuests_EventScript_HollowRanger_4:
# 460 "data/scripts/palm_quests.pory"
	release
	end

PalmQuests_EventScript_HollowRanger_2:
# 446 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_HollowRanger_Text_0
# 447 "data/scripts/palm_quests.pory"
	release
	end

PalmQuests_EventScript_HollowRanger_5:
# 453 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 454 "data/scripts/palm_quests.pory"
	setobjectxyperm LOCALID_NTR_HOLLOW_RANGER, 18, 91
# 455 "data/scripts/palm_quests.pory"
	setobjectxy LOCALID_NTR_HOLLOW_RANGER, 18, 91
# 456 "data/scripts/palm_quests.pory"
	turnobject LOCALID_NTR_HOLLOW_RANGER, DIR_SOUTH
# 457 "data/scripts/palm_quests.pory"
	setobjectmovementtype LOCALID_NTR_HOLLOW_RANGER, MOVEMENT_TYPE_FACE_DOWN
# 458 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
	goto PalmQuests_EventScript_HollowRanger_4

PalmQuests_EventScript_HollowRanger_6:
# 452 "data/scripts/palm_quests.pory"
	compare VAR_0x8006, 92
	goto_if_eq PalmQuests_EventScript_HollowRanger_5
	goto PalmQuests_EventScript_HollowRanger_4


PalmQuests_EventScript_MeadowRanger::
# 465 "data/scripts/palm_quests.pory"
	lock
# 466 "data/scripts/palm_quests.pory"
	faceplayer
# 467 "data/scripts/palm_quests.pory"
	setvar VAR_0x8004, PALM_QUEST_FARM
# 468 "data/scripts/palm_quests.pory"
	special PalmQuests_CornerOpen
# 469 "data/scripts/palm_quests.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PalmQuests_EventScript_MeadowRanger_2
# 474 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_MeadowRanger_Text_1
# 475 "data/scripts/palm_quests.pory"
	getobjectxy LOCALID_SOUTH_TOSA_MEADOW_RANGER, CURRENT_POSITION, VAR_0x8005, VAR_0x8006
# 476 "data/scripts/palm_quests.pory"
	compare VAR_0x8005, 47
	goto_if_eq PalmQuests_EventScript_MeadowRanger_6
PalmQuests_EventScript_MeadowRanger_4:
# 484 "data/scripts/palm_quests.pory"
	release
	end

PalmQuests_EventScript_MeadowRanger_2:
# 470 "data/scripts/palm_quests.pory"
	msgbox PalmQuests_EventScript_MeadowRanger_Text_0
# 471 "data/scripts/palm_quests.pory"
	release
	end

PalmQuests_EventScript_MeadowRanger_5:
# 477 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 478 "data/scripts/palm_quests.pory"
	setobjectxyperm LOCALID_SOUTH_TOSA_MEADOW_RANGER, 48, 43
# 479 "data/scripts/palm_quests.pory"
	setobjectxy LOCALID_SOUTH_TOSA_MEADOW_RANGER, 48, 43
# 480 "data/scripts/palm_quests.pory"
	turnobject LOCALID_SOUTH_TOSA_MEADOW_RANGER, DIR_SOUTH
# 481 "data/scripts/palm_quests.pory"
	setobjectmovementtype LOCALID_SOUTH_TOSA_MEADOW_RANGER, MOVEMENT_TYPE_FACE_DOWN
# 482 "data/scripts/palm_quests.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
	goto PalmQuests_EventScript_MeadowRanger_4

PalmQuests_EventScript_MeadowRanger_6:
# 476 "data/scripts/palm_quests.pory"
	compare VAR_0x8006, 44
	goto_if_eq PalmQuests_EventScript_MeadowRanger_5
	goto PalmQuests_EventScript_MeadowRanger_4


# 206 "data/scripts/palm_quests.pory"
PalmQuests_EventScript_Evening_Movement_0:
# 206 "data/scripts/palm_quests.pory"
	emote_exclamation_mark
# 206 "data/scripts/palm_quests.pory"
	face_down
	step_end

# 275 "data/scripts/palm_quests.pory"
PalmQuests_EventScript_Prof_Movement_0:
# 275 "data/scripts/palm_quests.pory"
	face_right
	step_end

PalmQuests_EventScript_Intro_Text_0:
# 44 "data/scripts/palm_quests.pory"
	.string "Bzzt! Palm's new question is in QUESTS,\n"
	.string "under Research!$"

PalmQuests_EventScript_Parcel_Text_0:
# 98 "data/scripts/palm_quests.pory"
	.string "Palm's parcel came: {STR_VAR_2}!\n"
	.string "It's in your Bag.$"

PalmQuests_EventScript_Parcel_Text_1:
# 102 "data/scripts/palm_quests.pory"
	.string "Palm's parcel came: {STR_VAR_2}!\n"
	.string "Your Bag was full, so it's in your PC.$"

PalmQuests_EventScript_Evening_Text_0:
# 208 "data/scripts/palm_quests.pory"
	.string "PALM: {PLAYER}! You came. Everyone's\n"
	.string "staying late tonight to hear what you\l"
	.string "found.$"

PalmQuests_EventScript_Evening_Text_1:
# 211 "data/scripts/palm_quests.pory"
	.string "That evening, the lab fills up. Somebody\n"
	.string "brings a pot of tea.$"

PalmQuests_EventScript_Evening_Text_2:
# 214 "data/scripts/palm_quests.pory"
	.string "PALM: Right. Here's what {PLAYER}\n"
	.string "found for us.$"

PalmQuests_EventScript_Evening_Text_3:
# 218 "data/scripts/palm_quests.pory"
	.string "PALM: The Railway Tunnels: stowaways\n"
	.string "from the ships, and visitors' Pokémon\l"
	.string "gone wild.$"

PalmQuests_EventScript_Evening_Text_4:
# 223 "data/scripts/palm_quests.pory"
	.string "PALM: The pond: a King's Rock changed a\n"
	.string "Poliwhirl. Something in it, and Professor\l"
	.string "Elm is curious too.$"

PalmQuests_EventScript_Evening_Text_5:
# 228 "data/scripts/palm_quests.pory"
	.string "PALM: Route 309: an Absol, a very long\n"
	.string "way from Hoenn.$"

PalmQuests_EventScript_Evening_Text_6:
# 233 "data/scripts/palm_quests.pory"
	.string "PALM: Pinestamp: Pokémon that work\n"
	.string "beside people, and find the wild harder\l"
	.string "for it.$"

PalmQuests_EventScript_Evening_Text_7:
# 238 "data/scripts/palm_quests.pory"
	.string "PALM: Route 312: far fewer Corsola\n"
	.string "than five years ago.$"

PalmQuests_EventScript_Evening_Text_8:
# 243 "data/scripts/palm_quests.pory"
	.string "PALM: The Damp Path: a banned\n"
	.string "Stunfisk, brought into Tosa on purpose.$"

PalmQuests_EventScript_Evening_Text_9:
# 245 "data/scripts/palm_quests.pory"
	.string "PALM: Tosa is changing faster than any\n"
	.string "of us thought. Now we can show people.\p"
	.string "And the League wants my name on your\n"
	.string "papers. With pleasure!$"

PalmQuests_EventScript_Evening_Text_10:
# 247 "data/scripts/palm_quests.pory"
	.string "Professor Palm signed {PLAYER}'s\n"
	.string "League papers!$"

PalmQuests_EventScript_Evening_Text_11:
# 252 "data/scripts/palm_quests.pory"
	.string "PALM: Off you go, Champion-to-be. And\n"
	.string "if you finish the others, do ring. I'll\l"
	.string "still want to hear!$"

PalmQuests_EventScript_Prof_Text_0:
# 265 "data/scripts/palm_quests.pory"
	.string "PALM: All six! I keep reading them back.\n"
	.string "Thank you, {PLAYER}.$"

PalmQuests_EventScript_Prof_Text_1:
# 267 "data/scripts/palm_quests.pory"
	.string "PALM: Your papers are signed, so the\n"
	.string "League's waiting. Do ring if you find\l"
	.string "anything else!$"

PalmQuests_EventScript_Prof_Text_2:
# 270 "data/scripts/palm_quests.pory"
	.string "PALM: Answer four of my questions, and\n"
	.string "I'll sign your papers for the League.\l"
	.string "They're under Research in QUESTS.$"

PalmQuests_EventScript_Prof_Text_3:
# 272 "data/scripts/palm_quests.pory"
	.string "I've got to get back to work,\n"
	.string "{PLAYER}. My assistant can answer\l"
	.string "any questions you have!$"

PalmQuests_EventScript_FindingsWall_Text_0:
# 286 "data/scripts/palm_quests.pory"
	.string "A long stretch of bare wall. A card says\n"
	.string "it's kept for Professor Palm.$"

PalmQuests_EventScript_FindingsWall_Text_1:
# 290 "data/scripts/palm_quests.pory"
	.string "Professor Palm's findings are pinned\n"
	.string "along the wall.$"

PalmQuests_EventScript_FindingsWall_Text_2:
# 294 "data/scripts/palm_quests.pory"
	.string "“Under the city. Many tunnel Pokémon\n"
	.string "stowed away on ships, or came with\l"
	.string "visitors and bred with Tosa's own.”$"

PalmQuests_EventScript_FindingsWall_Text_3:
# 299 "data/scripts/palm_quests.pory"
	.string "“The quiet pond. Tosa's Pokémon react\n"
	.string "to a strange energy in items like the\l"
	.string "King's Rock. Professor Elm is studying\l"
	.string "it.”$"

PalmQuests_EventScript_FindingsWall_Text_4:
# 304 "data/scripts/palm_quests.pory"
	.string "“The warning. An Absol on Route 309, far\n"
	.string "from Hoenn. In Hoenn, Absol are an omen\l"
	.string "of disaster.”$"

PalmQuests_EventScript_FindingsWall_Text_5:
# 309 "data/scripts/palm_quests.pory"
	.string "“The farm. Pokémon have learnt to work\n"
	.string "closely with people, and it has made the\l"
	.string "wild harder for them.”$"

PalmQuests_EventScript_FindingsWall_Text_6:
# 314 "data/scripts/palm_quests.pory"
	.string "“Out at sea. Far fewer Corsola on Route\n"
	.string "312 than in the survey of five years\l"
	.string "ago.”$"

PalmQuests_EventScript_FindingsWall_Text_7:
# 319 "data/scripts/palm_quests.pory"
	.string "“Let loose. A Galarian Stunfisk, a\n"
	.string "banned species, brought into Tosa on\l"
	.string "purpose.”$"

PalmQuests_EventScript_Dock_Text_0:
# 342 "data/scripts/palm_quests.pory"
	.string "PALM: {PLAYER}! I hoped I'd catch you\n"
	.string "off the boat. How was Tiksi? You look\l"
	.string "frozen!\p"
	.string "While you were away, I hung our findings\n"
	.string "on a wall in the Kantu Falls visitor\l"
	.string "centre. People stop and read them, you\l"
	.string "know.\p"
	.string "Go and have a look sometime. And bring\n"
	.string "me back a story or two.$"

PalmQuests_EventScript_Absol_Text_0:
# 369 "data/scripts/palm_quests.pory"
	.string "Absol: Shaa!$"

PalmQuests_EventScript_Absol_Text_1:
# 381 "data/scripts/palm_quests.pory"
	.string "The Absol slipped away into the dark. It\n"
	.string "may come back another night.$"

PalmQuests_EventScript_Stunfisk_Text_0:
# 397 "data/scripts/palm_quests.pory"
	.string "Something flat and rusty is lying in the\n"
	.string "mud...$"

PalmQuests_EventScript_Stunfisk_Text_1:
# 399 "data/scripts/palm_quests.pory"
	.string "It's a Stunfisk! It snapped at you!$"

PalmQuests_EventScript_Stunfisk_Text_2:
# 411 "data/scripts/palm_quests.pory"
	.string "The Stunfisk wriggled off into the mud.\n"
	.string "It won't go far.$"

PalmQuests_EventScript_HollowRanger_Text_0:
# 446 "data/scripts/palm_quests.pory"
	.string "This hollow's shut for now. We think its\n"
	.string "pond is sick.\p"
	.string "Professor Palm's been looking into the\n"
	.string "frogs. If they're well, we'll open it.$"

PalmQuests_EventScript_HollowRanger_Text_1:
# 450 "data/scripts/palm_quests.pory"
	.string "The frogs are singing in there again, so\n"
	.string "the hollow's open.\p"
	.string "There are Pokémon in it you won't find\n"
	.string "anywhere else in Tosa.$"

PalmQuests_EventScript_MeadowRanger_Text_0:
# 470 "data/scripts/palm_quests.pory"
	.string "We'd like to let farm Pokémon go in this\n"
	.string "meadow.\p"
	.string "But can they manage in the wild?\n"
	.string "Professor Palm's finding out.$"

PalmQuests_EventScript_MeadowRanger_Text_1:
# 474 "data/scripts/palm_quests.pory"
	.string "The meadow's open! The Wooloo we let go\n"
	.string "are doing fine, as long as nobody\l"
	.string "chases them.$"

PalmQuests_Text_IntroTunnels::
# 129 "data/scripts/palm_quests.pory"
	.string "PALM: {PLAYER}, it's Palm.\n"
	.string "There are Pokémon down in the\l"
	.string "Railway Tunnels that I can't\l"
	.string "explain.\p"
	.string "Could you catch one of each\n"
	.string "kind for me?$"

PalmQuests_Text_IntroPond::
# 133 "data/scripts/palm_quests.pory"
	.string "PALM: {PLAYER}! The Rangers\n"
	.string "tell me you can go into the\l"
	.string "North Tosa Reserve now.\p"
	.string "I'm sending you a King's Rock. I\n"
	.string "have a hunch a Poliwhirl would\l"
	.string "like it. I'd love to see a\l"
	.string "Politoed!$"

PalmQuests_Text_IntroWarning::
# 137 "data/scripts/palm_quests.pory"
	.string "PALM: {PLAYER}, a strange one.\n"
	.string "A hiker swears she saw an Absol\l"
	.string "on Route 309, after dark.\p"
	.string "Absol don't live in Tosa. Could\n"
	.string "you catch it for me?$"

PalmQuests_Text_IntroFarm::
# 141 "data/scripts/palm_quests.pory"
	.string "PALM: {PLAYER}, it's Palm. The\n"
	.string "farmers in Pinestamp Town have\l"
	.string "Pokémon working beside them.\p"
	.string "If you ever grow a crop or raise\n"
	.string "a Pokémon there, I'd love to\l"
	.string "hear about it.$"

PalmQuests_Text_IntroSea::
# 145 "data/scripts/palm_quests.pory"
	.string "PALM: You can Surf now? Then\n"
	.string "I've a favour to ask. Five years\l"
	.string "ago I counted everything in the\l"
	.string "sea on Route 312.\p"
	.string "Could you catch what you meet\n"
	.string "out there, by day and by night?\l"
	.string "I'd like to compare.$"

PalmQuests_Text_IntroLoose::
# 149 "data/scripts/palm_quests.pory"
	.string "PALM: {PLAYER}, a Ranger rang\n"
	.string "me, very upset. She saw a flat,\l"
	.string "rusty fish on the Damp Path.\p"
	.string "If she's right, it's a Galarian\n"
	.string "Stunfisk. It shouldn't be\l"
	.string "anywhere near Tosa. Could you\l"
	.string "catch it?$"

PalmQuests_Text_FindTunnels::
# 153 "data/scripts/palm_quests.pory"
	.string "PALM: All four! Not one of them\n"
	.string "belongs in Tosa.\p"
	.string "I think many stowed away on\n"
	.string "ships. Others came with\l"
	.string "visitors, and their Pokémon bred\l"
	.string "with Tosa's own.\p"
	.string "Tosa Rail are putting fans and\n"
	.string "clean lamps in the tunnels, I\l"
	.string "hear. And an old man in Tosa Port\l"
	.string "collects what comes off the\l"
	.string "boats. He'd enjoy a chat.$"

PalmQuests_Text_FindPond::
# 157 "data/scripts/palm_quests.pory"
	.string "PALM: A Politoed! Poliwhirl only\n"
	.string "change like that with a King's\l"
	.string "Rock, you know.\p"
	.string "Tosa's Pokémon seem to react to\n"
	.string "a strange energy hidden in\l"
	.string "items like it. It needs more\l"
	.string "study than I can give it.\p"
	.string "I'm writing to my colleague\n"
	.string "Professor Elm at Johto\l"
	.string "University tonight. And the\l"
	.string "Moongrove fishers say\l"
	.string "something lovely hides in the\l"
	.string "marsh. This might help.\p"
	.string "Oh, and the Rangers say the\n"
	.string "frogs' hollow off the Reserve\l"
	.string "path is open again.$"

PalmQuests_Text_FindWarning::
# 161 "data/scripts/palm_quests.pory"
	.string "PALM: An Absol. So the hiker was\n"
	.string "right.\p"
	.string "In Hoenn they're known as an\n"
	.string "omen of strife and disaster. Why\l"
	.string "come all this way to Tosa?\p"
	.string "I don't like it, {PLAYER}. Keep\n"
	.string "your eyes open.$"

PalmQuests_Text_FindWarningAfterBang::
# 165 "data/scripts/palm_quests.pory"
	.string "PALM: An Absol. So the hiker was\n"
	.string "right.\p"
	.string "In Hoenn they're known as an\n"
	.string "omen of strife and disaster. Why\l"
	.string "come all this way to Tosa?\p"
	.string "And so soon before the Power\n"
	.string "Plant... I don't like it,\l"
	.string "{PLAYER}.$"

PalmQuests_Text_FindFarm::
# 169 "data/scripts/palm_quests.pory"
	.string "PALM: Seng tells me your farm's\n"
	.string "coming along! How did the\l"
	.string "Pokémon take to it?\p"
	.string "They've learnt to work so\n"
	.string "closely with people. It's lovely\l"
	.string "to see, but it's made life in the\l"
	.string "wild harder for them.\p"
	.string "The Rangers want to try letting\n"
	.string "some go in a meadow in the South\l"
	.string "Reserve. Now they know what to\l"
	.string "watch for, they're opening it.$"

PalmQuests_Text_FindSea::
# 173 "data/scripts/palm_quests.pory"
	.string "PALM: Every one of them? Let me\n"
	.string "find my old survey...\p"
	.string "Five years ago there were\n"
	.string "Corsola all along that route,\l"
	.string "and you didn't meet a single one.\p"
	.string "I'm very worried, {PLAYER}.\n"
	.string "There's a diver on the Pokétopia\l"
	.string "Coast Road who knows the reefs.\l"
	.string "Ask him what he's seen.$"

PalmQuests_Text_FindLoose::
# 177 "data/scripts/palm_quests.pory"
	.string "PALM: A Galarian Stunfisk, in\n"
	.string "Tosa. I can't see how it got\l"
	.string "here.\p"
	.string "It's been a banned species\n"
	.string "since it was found in Galar.\l"
	.string "Nobody brings one in by\l"
	.string "accident.\p"
	.string "Somebody let it loose on\n"
	.string "purpose. I'll tell the Rangers.\l"
	.string "Thank you, {PLAYER}.$"

PalmQuests_Text_Invite::
# 181 "data/scripts/palm_quests.pory"
	.string "PALM: That makes four,\n"
	.string "{PLAYER}! Come to the lab in\l"
	.string "Telok Town.\p"
	.string "We'll read the findings out one\n"
	.string "evening, and I'll sign your\l"
	.string "papers for the League.$"

PalmQuests_Text_SengCall::
# 185 "data/scripts/palm_quests.pory"
	.string "PALM: {PLAYER}, it's Palm. Do\n"
	.string "you have a farm yet? An old\l"
	.string "friend of mine, Uncle Seng,\l"
	.string "keeps the allotments in\l"
	.string "Pinestamp Town.\p"
	.string "He counts Pokémon for my\n"
	.string "research, and he could do with a\l"
	.string "hand. Do go and meet him.$"
