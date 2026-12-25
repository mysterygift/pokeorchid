NineIsland_Gym_MapScripts::
# 5 "data/maps/NineIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NineIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/NineIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, NineIsland_Gym_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

NineIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/NineIsland_Gym/scripts.pory"
	setflag FLAG_TEMP_12
# 7 "data/maps/NineIsland_Gym/scripts.pory"
	callnative SeviiQuietWalk_Reset
	return

NineIsland_Gym_MapScripts_MAP_SCRIPT_ON_RESUME:
# 10 "data/maps/NineIsland_Gym/scripts.pory"
	callnative SeviiQuietWalk_ShowBubbles
	return


NineIsland_Gym_EventScript_Seen::
# 16 "data/maps/NineIsland_Gym/scripts.pory"
	lockall
# 17 "data/maps/NineIsland_Gym/scripts.pory"
	playse SE_PIN
# 18 "data/maps/NineIsland_Gym/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
# 19 "data/maps/NineIsland_Gym/scripts.pory"
	waitmovement 0
# 20 "data/maps/NineIsland_Gym/scripts.pory"
	playmoncry VAR_0x8006, CRY_MODE_NORMAL
# 21 "data/maps/NineIsland_Gym/scripts.pory"
	waitmoncry
# 22 "data/maps/NineIsland_Gym/scripts.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8006
# 23 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Seen_Text_0
# 24 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 25 "data/maps/NineIsland_Gym/scripts.pory"
	warpsilent MAP_NINE_ISLAND_GYM, VAR_0x8004, VAR_0x8005
# 26 "data/maps/NineIsland_Gym/scripts.pory"
	waitstate
# 27 "data/maps/NineIsland_Gym/scripts.pory"
	releaseall
	end


NineIsland_Gym_EventScript_Sleeper::
# 32 "data/maps/NineIsland_Gym/scripts.pory"
	lock
# 33 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Sleeper_2
# 36 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Sleeper_Text_1
NineIsland_Gym_EventScript_Sleeper_1:
# 38 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_Sleeper_2:
# 34 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Sleeper_Text_0
	goto NineIsland_Gym_EventScript_Sleeper_1


NineIsland_Gym_EventScript_Guide::
# 43 "data/maps/NineIsland_Gym/scripts.pory"
	lock
# 44 "data/maps/NineIsland_Gym/scripts.pory"
	faceplayer
# 45 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Guide_2
# 48 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Guide_Text_1
NineIsland_Gym_EventScript_Guide_1:
# 50 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_Guide_2:
# 46 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Guide_Text_0
	goto NineIsland_Gym_EventScript_Guide_1


NineIsland_Gym_EventScript_Statue::
# 55 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Statue_1
# 58 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

NineIsland_Gym_EventScript_Statue_1:
# 56 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


NineIsland_Gym_EventScript_Counter::
# 63 "data/maps/NineIsland_Gym/scripts.pory"
	lockall
# 64 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Counter_2
# 67 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Counter_Text_1
NineIsland_Gym_EventScript_Counter_1:
# 69 "data/maps/NineIsland_Gym/scripts.pory"
	releaseall
	end

NineIsland_Gym_EventScript_Counter_2:
# 65 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Counter_Text_0
	goto NineIsland_Gym_EventScript_Counter_1


NineIsland_Gym_EventScript_Lance::
# 76 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, NineIsland_Gym_EventScript_Lance_3
NineIsland_Gym_EventScript_Lance_1:
# 79 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_LANCE, NineIsland_Gym_Text_Intro, NineIsland_Gym_Text_Defeat, NineIsland_Gym_EventScript_Defeated, NO_MUSIC
# 80 "data/maps/NineIsland_Gym/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_eq NineIsland_Gym_EventScript_Lance_8
NineIsland_Gym_EventScript_Lance_6:
# 84 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Lance_Text_1, MSGBOX_AUTOCLOSE
	end

NineIsland_Gym_EventScript_Lance_2:
# 77 "data/maps/NineIsland_Gym/scripts.pory"
	goto NineIsland_Gym_EventScript_LanceAfter
	goto NineIsland_Gym_EventScript_Lance_1

NineIsland_Gym_EventScript_Lance_3:
# 76 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Lance_2
	goto NineIsland_Gym_EventScript_Lance_1

NineIsland_Gym_EventScript_Lance_7:
# 81 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Lance_Text_0, MSGBOX_AUTOCLOSE
	end

NineIsland_Gym_EventScript_Lance_8:
# 80 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_unset FLAG_SEVII_CELIO_QUAKE, NineIsland_Gym_EventScript_Lance_7
	goto NineIsland_Gym_EventScript_Lance_6


NineIsland_Gym_EventScript_Defeated::
# 89 "data/maps/NineIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_BADGE08_GET
# 90 "data/maps/NineIsland_Gym/scripts.pory"
	settrainerflag TRAINER_GARRICK
# 91 "data/maps/NineIsland_Gym/scripts.pory"
	settrainerflag TRAINER_WYN
# 92 "data/maps/NineIsland_Gym/scripts.pory"
	message NineIsland_Gym_EventScript_Defeated_Text_0
# 93 "data/maps/NineIsland_Gym/scripts.pory"
	waitmessage
# 94 "data/maps/NineIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 95 "data/maps/NineIsland_Gym/scripts.pory"
	waitfanfare
# 96 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_1
# 97 "data/maps/NineIsland_Gym/scripts.pory"
	giveitem ITEM_LIFE_ORB
# 98 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 99 "data/maps/NineIsland_Gym/scripts.pory"
	delay 30
# 100 "data/maps/NineIsland_Gym/scripts.pory"
	playse SE_M_EARTHQUAKE
# 101 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8004, 2
# 102 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8005, 2
# 103 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8006, 20
# 104 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8007, 6
# 105 "data/maps/NineIsland_Gym/scripts.pory"
	special ShakeCamera
# 106 "data/maps/NineIsland_Gym/scripts.pory"
	waitstate
# 107 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_2
# 108 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 109 "data/maps/NineIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 110 "data/maps/NineIsland_Gym/scripts.pory"
	playse SE_M_ROCK_THROW
# 111 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_3
# 112 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 113 "data/maps/NineIsland_Gym/scripts.pory"
	delay 40
# 114 "data/maps/NineIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 115 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_SEVII_STORY, SEVII_STORY_QUAKE
# 116 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_4, MSGBOX_YESNO
# 117 "data/maps/NineIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NineIsland_Gym_EventScript_Defeated_2
# 122 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 123 "data/maps/NineIsland_Gym/scripts.pory"
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
# 124 "data/maps/NineIsland_Gym/scripts.pory"
	waitmoncry
# 125 "data/maps/NineIsland_Gym/scripts.pory"
	warp MAP_ONE_ISLAND, 0
# 126 "data/maps/NineIsland_Gym/scripts.pory"
	waitstate
# 127 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_Defeated_2:
# 118 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_5
# 119 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end


NineIsland_Gym_EventScript_Garrick::
# 142 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_GARRICK, NineIsland_Gym_Text_GarrickIntro, NineIsland_Gym_Text_GarrickDefeat
# 143 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Garrick_Text_0, MSGBOX_AUTOCLOSE
	end


NineIsland_Gym_EventScript_Wyn::
# 156 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_WYN, NineIsland_Gym_Text_WynIntro, NineIsland_Gym_Text_WynDefeat
# 157 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Wyn_Text_0, MSGBOX_AUTOCLOSE
	end


NineIsland_Gym_EventScript_LanceAfter::
# 174 "data/maps/NineIsland_Gym/scripts.pory"
	lock
# 175 "data/maps/NineIsland_Gym/scripts.pory"
	faceplayer
# 176 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_LanceAfter_Text_0, MSGBOX_YESNO
# 177 "data/maps/NineIsland_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq NineIsland_Gym_EventScript_LanceAfter_2
NineIsland_Gym_EventScript_LanceAfter_1:
# 185 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_DAILY_LANCE, NineIsland_Gym_EventScript_LanceAfter_5
# 190 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_LanceAfter_Text_3, MSGBOX_YESNO
# 191 "data/maps/NineIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NineIsland_Gym_EventScript_LanceAfter_11
# 196 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_LanceAfter_Text_5
# 197 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 198 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_LANCE_2, NineIsland_Gym_Text_RematchDefeat
# 199 "data/maps/NineIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_DAILY_LANCE
# 200 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_LanceAfter_Text_6
# 201 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_LanceAfter_2:
# 178 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_DAILY_CUP, NineIsland_Gym_EventScript_LanceAfter_8
# 183 "data/maps/NineIsland_Gym/scripts.pory"
	goto NineIsland_Gym_EventScript_Cup
	goto NineIsland_Gym_EventScript_LanceAfter_1

NineIsland_Gym_EventScript_LanceAfter_5:
# 186 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_LanceAfter_Text_2
# 187 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_LanceAfter_8:
# 179 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_LanceAfter_Text_1
# 180 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_LanceAfter_11:
# 192 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_LanceAfter_Text_4
# 193 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end


NineIsland_Gym_EventScript_Cup::
# 210 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_0, MSGBOX_YESNO
# 211 "data/maps/NineIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NineIsland_Gym_EventScript_Cup_2
# 216 "data/maps/NineIsland_Gym/scripts.pory"
	callnative SeviiCup_Draw
# 217 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_2
# 218 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 219 "data/maps/NineIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 220 "data/maps/NineIsland_Gym/scripts.pory"
	removeobject LOCALID_NINE_ISLAND_GYM_LANCE
# 221 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8004, 0
NineIsland_Gym_EventScript_Cup_5:
# 222 "data/maps/NineIsland_Gym/scripts.pory"
	compare VAR_0x8004, 4
	goto_if_lt NineIsland_Gym_EventScript_Cup_6
# 263 "data/maps/NineIsland_Gym/scripts.pory"
	addobject LOCALID_NINE_ISLAND_GYM_LANCE
# 264 "data/maps/NineIsland_Gym/scripts.pory"
	applymovement LOCALID_NINE_ISLAND_GYM_LANCE, NineIsland_Gym_Movement_FacePlayer
# 265 "data/maps/NineIsland_Gym/scripts.pory"
	waitmovement 0
# 266 "data/maps/NineIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 267 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_10
# 268 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 269 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_LANCE_2, NineIsland_Gym_Text_CupLance
# 270 "data/maps/NineIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_DAILY_CUP
# 271 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_unset FLAG_SEVII_CUP_WON, NineIsland_Gym_EventScript_Cup_9
# 276 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_12
# 277 "data/maps/NineIsland_Gym/scripts.pory"
	giveitem ITEM_BOTTLE_CAP
NineIsland_Gym_EventScript_Cup_8:
# 279 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_13
# 280 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_Cup_2:
# 212 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_1
# 213 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_Cup_6:
# 223 "data/maps/NineIsland_Gym/scripts.pory"
	callnative SeviiCup_Get
# 224 "data/maps/NineIsland_Gym/scripts.pory"
	clearflag FLAG_TEMP_12
# 225 "data/maps/NineIsland_Gym/scripts.pory"
	addobject LOCALID_NAVEL_CUP_LEADER
# 226 "data/maps/NineIsland_Gym/scripts.pory"
	applymovement LOCALID_NAVEL_CUP_LEADER, NineIsland_Gym_Movement_FacePlayer
# 227 "data/maps/NineIsland_Gym/scripts.pory"
	waitmovement 0
# 228 "data/maps/NineIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 229 "data/maps/NineIsland_Gym/scripts.pory"
	switch VAR_RESULT
# 230 "data/maps/NineIsland_Gym/scripts.pory"
	case 0, NineIsland_Gym_EventScript_Cup_14
# 234 "data/maps/NineIsland_Gym/scripts.pory"
	case 1, NineIsland_Gym_EventScript_Cup_15
# 238 "data/maps/NineIsland_Gym/scripts.pory"
	case 2, NineIsland_Gym_EventScript_Cup_16
# 242 "data/maps/NineIsland_Gym/scripts.pory"
	case 3, NineIsland_Gym_EventScript_Cup_17
# 246 "data/maps/NineIsland_Gym/scripts.pory"
	case 4, NineIsland_Gym_EventScript_Cup_18
# 250 "data/maps/NineIsland_Gym/scripts.pory"
	case 5, NineIsland_Gym_EventScript_Cup_19
# 254 "data/maps/NineIsland_Gym/scripts.pory"
	case 6, NineIsland_Gym_EventScript_Cup_20
NineIsland_Gym_EventScript_Cup_12:
# 259 "data/maps/NineIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 260 "data/maps/NineIsland_Gym/scripts.pory"
	removeobject LOCALID_NAVEL_CUP_LEADER
# 261 "data/maps/NineIsland_Gym/scripts.pory"
	addvar VAR_0x8004, 1
	goto NineIsland_Gym_EventScript_Cup_5

NineIsland_Gym_EventScript_Cup_9:
# 272 "data/maps/NineIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_CUP_WON
# 273 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_11
# 274 "data/maps/NineIsland_Gym/scripts.pory"
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto NineIsland_Gym_EventScript_Cup_8

NineIsland_Gym_EventScript_Cup_14:
# 231 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_3
# 232 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 233 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_CELIO_2, NineIsland_Gym_Text_CupCelio
	goto NineIsland_Gym_EventScript_Cup_12

NineIsland_Gym_EventScript_Cup_15:
# 235 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_4
# 236 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 237 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_LOSTELLE_2, NineIsland_Gym_Text_CupLostelle
	goto NineIsland_Gym_EventScript_Cup_12

NineIsland_Gym_EventScript_Cup_16:
# 239 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_5
# 240 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 241 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_JANINE_2, NineIsland_Gym_Text_CupJanine
	goto NineIsland_Gym_EventScript_Cup_12

NineIsland_Gym_EventScript_Cup_17:
# 243 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_6
# 244 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 245 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_LORELEI_2, NineIsland_Gym_Text_CupLorelei
	goto NineIsland_Gym_EventScript_Cup_12

NineIsland_Gym_EventScript_Cup_18:
# 247 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_7
# 248 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 249 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MORTY_2, NineIsland_Gym_Text_CupMorty
	goto NineIsland_Gym_EventScript_Cup_12

NineIsland_Gym_EventScript_Cup_19:
# 251 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_8
# 252 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 253 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_LUCY_2, NineIsland_Gym_Text_CupLucy
	goto NineIsland_Gym_EventScript_Cup_12

NineIsland_Gym_EventScript_Cup_20:
# 255 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Cup_Text_9
# 256 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 257 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_CRAG_2, NineIsland_Gym_Text_CupCrag
	goto NineIsland_Gym_EventScript_Cup_12


# 284 "data/maps/NineIsland_Gym/scripts.pory"
NineIsland_Gym_Movement_FacePlayer:
# 285 "data/maps/NineIsland_Gym/scripts.pory"
	face_player
	step_end

NineIsland_Gym_EventScript_Seen_Text_0:
# 23 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The {STR_VAR_1} has seen\n"
	.string "{PLAYER}! It nudged {PLAYER} all\l"
	.string "the way back to the stairs, quite\l"
	.string "gently.$"

NineIsland_Gym_EventScript_Sleeper_Text_0:
# 34 "data/maps/NineIsland_Gym/scripts.pory"
	.string "It opened one eye, saw who it was and\n"
	.string "closed it again.$"

NineIsland_Gym_EventScript_Sleeper_Text_1:
# 36 "data/maps/NineIsland_Gym/scripts.pory"
	.string "It's fast asleep. Every breath is a puff\n"
	.string "of warm air.$"

NineIsland_Gym_EventScript_Guide_Text_0:
# 46 "data/maps/NineIsland_Gym/scripts.pory"
	.string "You walked the whole hall, and then you\n"
	.string "beat Lance. The dragons will be talking\l"
	.string "about it for weeks.\p"
	.string "Well. Snoring about it.$"

NineIsland_Gym_EventScript_Guide_Text_1:
# 48 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Hey, Champion! Lance's dragons are\n"
	.string "guarding the hall for him. They won't\l"
	.string "hurt a soul.\p"
	.string "Before you go up the first stairs,\n"
	.string "watch them for a little while. They're\l"
	.string "creatures of habit, like Lance.$"

NineIsland_Gym_EventScript_Statue_Text_0:
# 56 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Nine Island Pokémon Gym\p"
	.string "Lance's certified Trainers:\n"
	.string "{PLAYER}$"

NineIsland_Gym_EventScript_Statue_Text_1:
# 58 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Nine Island Pokémon Gym\p"
	.string "Lance's certified Trainers:\n"
	.string "None yet.$"

NineIsland_Gym_EventScript_Counter_Text_0:
# 65 "data/maps/NineIsland_Gym/scripts.pory"
	.string "It's a Grand Table counter. The glass\n"
	.string "over the dial has cracked right across,\l"
	.string "and the needle's bent against the stop.$"

NineIsland_Gym_EventScript_Counter_Text_1:
# 67 "data/maps/NineIsland_Gym/scripts.pory"
	.string "It's a Grand Table counter. Its needle\n"
	.string "trembles, a long way into the red. Lance\l"
	.string "has hung his cape over it.$"

NineIsland_Gym_EventScript_Lance_Text_0:
# 81 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Go to One Island. Celio's machine is the\n"
	.string "heart of all this, and something has\l"
	.string "torn it out.$"

NineIsland_Gym_EventScript_Lance_Text_1:
# 84 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The dragons have taken to you. I saw it\n"
	.string "on the walk up. Not one of them meant it\l"
	.string "when it sent you back.$"

NineIsland_Gym_EventScript_Defeated_Text_0:
# 92 "data/maps/NineIsland_Gym/scripts.pory"
	.string "{PLAYER} received the Apex Badge\n"
	.string "from Lance!$"

NineIsland_Gym_EventScript_Defeated_Text_1:
# 96 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The Apex Badge. The very top of the\n"
	.string "Rock, and the end of the League.\p"
	.string "You've earned this too. It's what I\n"
	.string "carry when I don't intend to lose. I'll\l"
	.string "find another.$"

NineIsland_Gym_EventScript_Defeated_Text_2:
# 107 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The floor shook. Every dragon in the\n"
	.string "hall is awake!$"

NineIsland_Gym_EventScript_Defeated_Text_3:
# 111 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Then the lamps went out.$"

NineIsland_Gym_EventScript_Defeated_Text_4:
# 116 "data/maps/NineIsland_Gym/scripts.pory"
	.string "That was no earthquake. Look at the\n"
	.string "counter. Its glass broke the moment our\l"
	.string "battle ended.\p"
	.string "I've been watching those boxes for a\n"
	.string "week. They aren't counting visitors.\l"
	.string "They're drinking every battle in.\p"
	.string "And my Dragonite says One Island has\n"
	.string "gone dark. Every light, from the harbour\l"
	.string "to the Net Center.\p"
	.string "Celio's machine is there. I'd stake the\n"
	.string "Badge on it. Dragonite can carry you, if\l"
	.string "you'll go now.$"

NineIsland_Gym_EventScript_Defeated_Text_5:
# 118 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Then the ferry. But don't wait for the\n"
	.string "wind.$"

NineIsland_Gym_EventScript_Garrick_Text_0:
# 143 "data/maps/NineIsland_Gym/scripts.pory"
	.string "They don't mind the stairs, you know.\n"
	.string "You're quite safe on those.$"

NineIsland_Gym_EventScript_Wyn_Text_0:
# 157 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Lance raised half of them from eggs. He\n"
	.string "knows when each one turns over in its\l"
	.string "sleep. I'm still learning.$"

NineIsland_Gym_EventScript_LanceAfter_Text_0:
# 176 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The Navel Cup's open. Four of the\n"
	.string "Leaders, one after another, and no rest\l"
	.string "between. Then me.\p"
	.string "Will you take it on?$"

NineIsland_Gym_EventScript_LanceAfter_Text_1:
# 179 "data/maps/NineIsland_Gym/scripts.pory"
	.string "You've won it today already. The\n"
	.string "Leaders have gone home to rest, and\l"
	.string "they've earned it. Tomorrow.$"

NineIsland_Gym_EventScript_LanceAfter_Text_2:
# 186 "data/maps/NineIsland_Gym/scripts.pory"
	.string "We've battled today. The dragons are\n"
	.string "tired, and so am I. Tomorrow.$"

NineIsland_Gym_EventScript_LanceAfter_Text_3:
# 190 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Just the two of us, then. A battle, with\n"
	.string "nothing riding on it but pride?$"

NineIsland_Gym_EventScript_LanceAfter_Text_4:
# 192 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Another day. The dragons will keep.$"

NineIsland_Gym_EventScript_LanceAfter_Text_5:
# 196 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Then come on! Everything you've got!$"

NineIsland_Gym_EventScript_LanceAfter_Text_6:
# 200 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Tomorrow, if you want another. The\n"
	.string "dragons will be waiting.$"

NineIsland_Gym_EventScript_Cup_Text_0:
# 210 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Four Leaders, drawn by lot. Never the\n"
	.string "same four twice running.\p"
	.string "You may use what's in your Bag, but\n"
	.string "nobody will heal your team between\l"
	.string "battles. Lose once, and it's over for\l"
	.string "today's try.\p"
	.string "Ready?$"

NineIsland_Gym_EventScript_Cup_Text_1:
# 212 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Take your time. The Cup isn't going\n"
	.string "anywhere.$"

NineIsland_Gym_EventScript_Cup_Text_2:
# 217 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Then I'll call the first of them.$"

NineIsland_Gym_EventScript_Cup_Text_3:
# 231 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Celio: Sorry, Lance asked me along! I'm\n"
	.string "the first one through the door, I think.\l"
	.string "Or the second. Shall we?$"

NineIsland_Gym_EventScript_Cup_Text_4:
# 235 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Lostelle: Surprise! No, you knew.\n"
	.string "Everyone knows. Let's begin.$"

NineIsland_Gym_EventScript_Cup_Text_5:
# 239 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Janine: Lance called. I came. Begin.$"

NineIsland_Gym_EventScript_Cup_Text_6:
# 243 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Lorelei: Lance asked me to come. I don't\n"
	.string "usually do what I'm asked. Shall we?$"

NineIsland_Gym_EventScript_Cup_Text_7:
# 247 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Morty: Hello. I came the long way, over\n"
	.string "the water. Shall we?$"

NineIsland_Gym_EventScript_Cup_Text_8:
# 251 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Lucy: …Lance asked.$"

NineIsland_Gym_EventScript_Cup_Text_9:
# 255 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Crag: Lance said four of us. I said I'd\n"
	.string "come. I walked. Ready?$"

NineIsland_Gym_EventScript_Cup_Text_10:
# 267 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Lance: Four down. Your team's tired, and\n"
	.string "so are you. Good. That's when we find\l"
	.string "out what a Trainer is.\p"
	.string "Dragons!$"

NineIsland_Gym_EventScript_Cup_Text_11:
# 273 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The first Navel Cup anybody's won. The\n"
	.string "Leaders asked me to give you this, from\l"
	.string "all eight of us.$"

NineIsland_Gym_EventScript_Cup_Text_12:
# 276 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Again. The Leaders will want a word with\n"
	.string "their teams. Here, for your trouble.$"

NineIsland_Gym_EventScript_Cup_Text_13:
# 279 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Come back tomorrow, and the lot will\n"
	.string "draw four more.$"

NineIsland_Gym_Text_Intro::
# 131 "data/maps/NineIsland_Gym/scripts.pory"
	.string "You walked the whole hall. Some of them\n"
	.string "must have seen you. I'd guess more than\l"
	.string "once.\p"
	.string "And you came anyway. Good.\p"
	.string "I came to Nine Island to see the nests,\n"
	.string "and stayed to guard them. The village\l"
	.string "made me its Leader. I let them.\p"
	.string "I'm Lance. A Trainer of dragons, and the\n"
	.string "last Gym in the Sevii League.\p"
	.string "Show me the Trainer who beat Tosa!$"

NineIsland_Gym_Text_Defeat::
# 135 "data/maps/NineIsland_Gym/scripts.pory"
	.string "That's how it should be. Dragons are\n"
	.string "proud, and so am I. You've beaten both.$"

NineIsland_Gym_Text_GarrickIntro::
# 147 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Psst! Keep your voice down. We'll battle\n"
	.string "quietly.$"

NineIsland_Gym_Text_GarrickDefeat::
# 151 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Quietly beaten.$"

NineIsland_Gym_Text_WynIntro::
# 161 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Every one of them has seen me at least\n"
	.string "twice today. They like me really.$"

NineIsland_Gym_Text_WynDefeat::
# 165 "data/maps/NineIsland_Gym/scripts.pory"
	.string "I'll be sent back down for that.$"

NineIsland_Gym_Text_RematchDefeat::
# 205 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The dragons saw that. They'll talk\n"
	.string "about it for weeks.$"

NineIsland_Gym_Text_CupLance::
# 288 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The Cup is yours. That's how it should\n"
	.string "be.$"

NineIsland_Gym_Text_CupCelio::
# 292 "data/maps/NineIsland_Gym/scripts.pory"
	.string "That's me out. Good luck with the rest.\n"
	.string "Lance has been stretching.$"

NineIsland_Gym_Text_CupLostelle::
# 296 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Off you go. Mind the next one. That's a\n"
	.string "real hint.$"

NineIsland_Gym_Text_CupJanine::
# 300 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Go on. And don't drop anything on the\n"
	.string "stairs.$"

NineIsland_Gym_Text_CupLorelei::
# 304 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Well done. Don't tell anyone I said so.$"

NineIsland_Gym_Text_CupMorty::
# 308 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Good luck with the others. They're all\n"
	.string "here, you know. Even the ones you can't\l"
	.string "see.$"

NineIsland_Gym_Text_CupLucy::
# 312 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Go.$"

NineIsland_Gym_Text_CupCrag::
# 316 "data/maps/NineIsland_Gym/scripts.pory"
	.string "On you go. Watch the step. There's\n"
	.string "always a step.$"
