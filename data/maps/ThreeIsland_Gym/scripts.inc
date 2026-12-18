ThreeIsland_Gym_MapScripts::
# 6 "data/maps/ThreeIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_JANINE
# 8 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_JANINE
# 9 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_JANINE
# 10 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_JANINE
# 11 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_TILDA
	goto_if 1, ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 14 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_BARNEY
	goto_if 1, ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 17 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_SHONA
	goto_if 1, ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_8
ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 20 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_JIRO
	goto_if 1, ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_10
	return

ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 12 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LASS
	goto ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 15 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_CAMPER
	goto ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_4

ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_8:
# 18 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_PICNICKER
	goto ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_7

ThreeIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_10:
# 21 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_NINJA_BOY
	return


ThreeIsland_Gym_EventScript_Thorns::
# 27 "data/maps/ThreeIsland_Gym/scripts.pory"
	callnative SeviiBrambleGarden_Thorns
# 28 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ThreeIsland_Gym_EventScript_Thorns_2
ThreeIsland_Gym_EventScript_Thorns_1:
	end

ThreeIsland_Gym_EventScript_Thorns_2:
# 29 "data/maps/ThreeIsland_Gym/scripts.pory"
	lockall
# 30 "data/maps/ThreeIsland_Gym/scripts.pory"
	playse SE_M_POISON_POWDER
# 31 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Thorns_Text_0
# 32 "data/maps/ThreeIsland_Gym/scripts.pory"
	releaseall
	goto ThreeIsland_Gym_EventScript_Thorns_1


ThreeIsland_Gym_EventScript_Guide::
# 38 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 39 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 40 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Guide_2
# 43 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Guide_Text_1
ThreeIsland_Gym_EventScript_Guide_1:
# 45 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Guide_2:
# 41 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Guide_Text_0
	goto ThreeIsland_Gym_EventScript_Guide_1


ThreeIsland_Gym_EventScript_Statue::
# 50 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Statue_1
# 53 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

ThreeIsland_Gym_EventScript_Statue_1:
# 51 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


ThreeIsland_Gym_EventScript_Counter::
# 58 "data/maps/ThreeIsland_Gym/scripts.pory"
	lockall
# 59 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Counter_Text_0
# 60 "data/maps/ThreeIsland_Gym/scripts.pory"
	releaseall
	end


ThreeIsland_Gym_EventScript_BedR::
# 64 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_BedR_Text_0, MSGBOX_SIGN
	return


ThreeIsland_Gym_EventScript_BedP::
# 65 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_BedP_Text_0, MSGBOX_SIGN
	return


ThreeIsland_Gym_EventScript_BedB::
# 66 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_BedB_Text_0, MSGBOX_SIGN
	return


ThreeIsland_Gym_EventScript_BedW::
# 67 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_BedW_Text_0, MSGBOX_SIGN
	return


ThreeIsland_Gym_EventScript_BedY::
# 68 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_BedY_Text_0, MSGBOX_SIGN
	return


ThreeIsland_Gym_EventScript_Unmask::
# 72 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 73 "data/maps/ThreeIsland_Gym/scripts.pory"
	playse SE_M_SAND_ATTACK
# 74 "data/maps/ThreeIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 75 "data/maps/ThreeIsland_Gym/scripts.pory"
	removeobject VAR_0x8004
# 76 "data/maps/ThreeIsland_Gym/scripts.pory"
	addobject VAR_0x8004
# 77 "data/maps/ThreeIsland_Gym/scripts.pory"
	turnobject VAR_0x8004, DIR_SOUTH
# 78 "data/maps/ThreeIsland_Gym/scripts.pory"
	delay 16
# 79 "data/maps/ThreeIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 80 "data/maps/ThreeIsland_Gym/scripts.pory"
	applymovement VAR_0x8004, Common_Movement_FacePlayer
# 81 "data/maps/ThreeIsland_Gym/scripts.pory"
	waitmovement 0
	return


ThreeIsland_Gym_EventScript_Janine::
# 88 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, ThreeIsland_Gym_EventScript_Janine_3
ThreeIsland_Gym_EventScript_Janine_1:
# 91 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 92 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 93 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Janine_7
# 102 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_2, MSGBOX_YESNO
# 103 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Janine_10
# 108 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_4
# 109 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 110 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_JANINE, ThreeIsland_Gym_Text_JanineDefeat
# 111 "data/maps/ThreeIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_BADGE03_GET
# 112 "data/maps/ThreeIsland_Gym/scripts.pory"
	settrainerflag TRAINER_TILDA
# 113 "data/maps/ThreeIsland_Gym/scripts.pory"
	settrainerflag TRAINER_BARNEY
# 114 "data/maps/ThreeIsland_Gym/scripts.pory"
	settrainerflag TRAINER_SHONA
# 115 "data/maps/ThreeIsland_Gym/scripts.pory"
	settrainerflag TRAINER_JIRO
# 116 "data/maps/ThreeIsland_Gym/scripts.pory"
	message ThreeIsland_Gym_EventScript_Janine_Text_5
# 117 "data/maps/ThreeIsland_Gym/scripts.pory"
	waitmessage
# 118 "data/maps/ThreeIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 119 "data/maps/ThreeIsland_Gym/scripts.pory"
	waitfanfare
# 120 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_6
# 121 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Janine_2:
# 89 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto ThreeIsland_Gym_EventScript_Rematch
	goto ThreeIsland_Gym_EventScript_Janine_1

ThreeIsland_Gym_EventScript_Janine_3:
# 88 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Janine_2
	goto ThreeIsland_Gym_EventScript_Janine_1

ThreeIsland_Gym_EventScript_Janine_7:
# 94 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, ThreeIsland_Gym_EventScript_Janine_13
# 97 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_1
ThreeIsland_Gym_EventScript_Janine_12:
# 99 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Janine_10:
# 104 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 105 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Janine_13:
# 95 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_0
	goto ThreeIsland_Gym_EventScript_Janine_12


ThreeIsland_Gym_EventScript_Tilda::
# 132 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 133 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 134 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_TILDA
	goto_if 1, ThreeIsland_Gym_EventScript_Tilda_2
# 143 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_2, MSGBOX_YESNO
# 144 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Tilda_5
# 149 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_3
# 150 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LASS
# 151 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_0x8004, LOCALID_THREE_ISLAND_GYM_TILDA
# 152 "data/maps/ThreeIsland_Gym/scripts.pory"
	call ThreeIsland_Gym_EventScript_Unmask
# 153 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_4
# 154 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 155 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_TILDA, ThreeIsland_Gym_Text_TildaDefeat
# 156 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_1
# 157 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Tilda_2:
# 135 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Tilda_8
# 138 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_1
ThreeIsland_Gym_EventScript_Tilda_7:
# 140 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Tilda_5:
# 145 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 146 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Tilda_8:
# 136 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_0
	goto ThreeIsland_Gym_EventScript_Tilda_7


ThreeIsland_Gym_EventScript_Barney::
# 166 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 167 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 168 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_BARNEY
	goto_if 1, ThreeIsland_Gym_EventScript_Barney_2
# 177 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_2, MSGBOX_YESNO
# 178 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Barney_5
# 183 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_3
# 184 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_CAMPER
# 185 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_0x8004, LOCALID_THREE_ISLAND_GYM_BARNEY
# 186 "data/maps/ThreeIsland_Gym/scripts.pory"
	call ThreeIsland_Gym_EventScript_Unmask
# 187 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_4
# 188 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 189 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_BARNEY, ThreeIsland_Gym_Text_BarneyDefeat
# 190 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_1
# 191 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Barney_2:
# 169 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Barney_8
# 172 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_1
ThreeIsland_Gym_EventScript_Barney_7:
# 174 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Barney_5:
# 179 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 180 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Barney_8:
# 170 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_0
	goto ThreeIsland_Gym_EventScript_Barney_7


ThreeIsland_Gym_EventScript_Shona::
# 200 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 201 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 202 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_SHONA
	goto_if 1, ThreeIsland_Gym_EventScript_Shona_2
# 207 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_1, MSGBOX_YESNO
# 208 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Shona_5
# 213 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_2
# 214 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_PICNICKER
# 215 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_0x8004, LOCALID_THREE_ISLAND_GYM_SHONA
# 216 "data/maps/ThreeIsland_Gym/scripts.pory"
	call ThreeIsland_Gym_EventScript_Unmask
# 217 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_3
# 218 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 219 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_SHONA, ThreeIsland_Gym_Text_ShonaDefeat
# 220 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_0
# 221 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Shona_2:
# 203 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_0
# 204 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Shona_5:
# 209 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 210 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end


ThreeIsland_Gym_EventScript_Jiro::
# 230 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 231 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 232 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_JIRO
	goto_if 1, ThreeIsland_Gym_EventScript_Jiro_2
# 237 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_1, MSGBOX_YESNO
# 238 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Jiro_5
# 243 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_2
# 244 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_NINJA_BOY
# 245 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_0x8004, LOCALID_THREE_ISLAND_GYM_JIRO
# 246 "data/maps/ThreeIsland_Gym/scripts.pory"
	call ThreeIsland_Gym_EventScript_Unmask
# 247 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_3
# 248 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 249 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_JIRO, ThreeIsland_Gym_Text_JiroDefeat
# 250 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_0
# 251 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Jiro_2:
# 233 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_0
# 234 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Jiro_5:
# 239 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 240 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end


ThreeIsland_Gym_EventScript_Rematch::
# 262 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 263 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 264 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_DAILY_JANINE, ThreeIsland_Gym_EventScript_Rematch_2
# 269 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 270 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Rematch_5
# 275 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Rematch_Text_3
# 276 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 277 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_JANINE_2, ThreeIsland_Gym_Text_RematchDefeat
# 278 "data/maps/ThreeIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_DAILY_JANINE
# 279 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Rematch_Text_4
# 280 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Rematch_2:
# 265 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Rematch_Text_0
# 266 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Rematch_5:
# 271 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Rematch_Text_2
# 272 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end


ThreeIsland_Gym_EventScript_Thorns_Text_0:
# 31 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "{PLAYER} pushed through the thorns.\n"
	.string "They're poisonous!$"

ThreeIsland_Gym_EventScript_Guide_Text_0:
# 41 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "You found Janine! I've worked here for\n"
	.string "months and I still say good morning to\l"
	.string "the wrong one.$"

ThreeIsland_Gym_EventScript_Guide_Text_1:
# 43 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Hey, Champion! Welcome to Three\n"
	.string "Island's Gym!\p"
	.string "There are five Janines in there, one by\n"
	.string "each bed of flowers. Four of them are\l"
	.string "her pupils, dressed up.\p"
	.string "Janine's rule is this. Exactly two of the\n"
	.string "five will tell you the truth. The other\l"
	.string "three will fib, and she might be one of\l"
	.string "those!\p"
	.string "Hear all five before you choose. If you\n"
	.string "pick a pupil, you'll have to battle them.\p"
	.string "And mind the brambles. You can push\n"
	.string "through them, and it's quicker, but\l"
	.string "they'll poison your team.\p"
	.string "Janine uses Poison-type Pokémon.\n"
	.string "Ground and Psychic moves will do nicely!$"

ThreeIsland_Gym_EventScript_Statue_Text_0:
# 51 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Three Island Pokémon Gym\p"
	.string "Janine's certified Trainers:\n"
	.string "{PLAYER}$"

ThreeIsland_Gym_EventScript_Statue_Text_1:
# 53 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Three Island Pokémon Gym\p"
	.string "Janine's certified Trainers:\n"
	.string "None yet.$"

ThreeIsland_Gym_EventScript_Counter_Text_0:
# 59 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "It's a box with a dial, with a pot plant\n"
	.string "put in front of it. Somebody doesn't\l"
	.string "like looking at it.\p"
	.string "A little plate says “With the\n"
	.string "compliments of Grand Table”.$"

ThreeIsland_Gym_EventScript_BedR_Text_0:
# 64 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Red flowers, all cut to the same height.$"

ThreeIsland_Gym_EventScript_BedP_Text_0:
# 65 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Purple flowers, all cut to the same\n"
	.string "height.$"

ThreeIsland_Gym_EventScript_BedB_Text_0:
# 66 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Blue flowers, all cut to the same height.$"

ThreeIsland_Gym_EventScript_BedW_Text_0:
# 67 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "White flowers, all cut to the same\n"
	.string "height.$"

ThreeIsland_Gym_EventScript_BedY_Text_0:
# 68 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Yellow flowers, all cut to the same\n"
	.string "height.$"

ThreeIsland_Gym_EventScript_Janine_Text_0:
# 95 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "You have Lorelei's Badge too. Good. Did\n"
	.string "you drop any litter in the cave? No.\l"
	.string "Then you did well.$"

ThreeIsland_Gym_EventScript_Janine_Text_1:
# 97 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I asked about the crates at the\n"
	.string "harbour. Nobody signs for them. They go\l"
	.string "to Five Island at night, and they come\l"
	.string "back empty.\p"
	.string "I shall keep watching. Go on to Four\n"
	.string "Island, and take a coat.$"

ThreeIsland_Gym_EventScript_Janine_Text_2:
# 102 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The real Janine stands by the purple\n"
	.string "flowers.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Janine_Text_3:
# 104 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Then hear the others.$"

ThreeIsland_Gym_EventScript_Janine_Text_4:
# 108 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "…\p"
	.string "You are right. I lied to you, and you\n"
	.string "were not taken in.\p"
	.string "I am Janine. This is my Gym. It is not my\n"
	.string "father's, and it is nothing like my\l"
	.string "father's. Please do not mention my\l"
	.string "father.\p"
	.string "Now you've found me, I have nowhere\n"
	.string "left to hide. Let us begin!$"

ThreeIsland_Gym_EventScript_Janine_Text_5:
# 116 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "{PLAYER} received the Bramble Badge\n"
	.string "from Janine!$"

ThreeIsland_Gym_EventScript_Janine_Text_6:
# 120 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "It has thorns. Pin it on with care.\p"
	.string "My father would say that a true ninja is\n"
	.string "never found. I've thought about that,\l"
	.string "and I believe he's wrong. If nobody\l"
	.string "finds you, you're only a person on their\l"
	.string "own in a hedge.\p"
	.string "The counter's needle moved when we\n"
	.string "battled. It was not counting visitors.\l"
	.string "I've turned it to face the wall.\p"
	.string "Lorelei, on Four Island, is next. Thank\n"
	.string "you for the battle.$"

ThreeIsland_Gym_EventScript_Tilda_Text_0:
# 136 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I stood by the purple ones and told the\n"
	.string "truth all day. Do you know how hard it is\l"
	.string "to look shifty while you're being\l"
	.string "honest?$"

ThreeIsland_Gym_EventScript_Tilda_Text_1:
# 138 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "What I said about the white flowers was\n"
	.string "true, honestly! I'm one of the two.$"

ThreeIsland_Gym_EventScript_Tilda_Text_2:
# 143 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Janine does not stand by the white\n"
	.string "flowers.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Tilda_Text_3:
# 149 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Hee hee! Wrong!$"

ThreeIsland_Gym_EventScript_Tilda_Text_4:
# 153 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The wig itches something awful. Shall we\n"
	.string "battle while I've got it off?$"

ThreeIsland_Gym_EventScript_Barney_Text_0:
# 170 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I told people that Janine was a liar, in\n"
	.string "front of Janine. She said it was my best\l"
	.string "work.$"

ThreeIsland_Gym_EventScript_Barney_Text_1:
# 172 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I wasn't fibbing, you know. Janine made\n"
	.string "something up for today, and she's very\l"
	.string "pleased with it.$"

ThreeIsland_Gym_EventScript_Barney_Text_2:
# 177 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Whatever the real Janine tells you\n"
	.string "today is a lie.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Barney_Text_3:
# 183 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Got you!$"

ThreeIsland_Gym_EventScript_Barney_Text_4:
# 187 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I practised her walk for a week!\n"
	.string "Nobody's asked me to walk yet. Anyway,\l"
	.string "battle time!$"

ThreeIsland_Gym_EventScript_Shona_Text_0:
# 203 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Mine was a whopper. Forget the purple\n"
	.string "and the yellow!\p"
	.string "White's my favourite, so I don't mind\n"
	.string "standing here. You should see it when\l"
	.string "the moths come.$"

ThreeIsland_Gym_EventScript_Shona_Text_1:
# 207 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The real Janine is by the purple\n"
	.string "flowers, or else by the yellow.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Shona_Text_2:
# 213 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Oh, you were so sure, too!$"

ThreeIsland_Gym_EventScript_Shona_Text_3:
# 217 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I only came in to look at the garden,\n"
	.string "and Janine said I had the right sort of\l"
	.string "chin. Come on, then!$"

ThreeIsland_Gym_EventScript_Jiro_Text_0:
# 233 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The one by the blue flowers never lied\n"
	.string "to you. That was me!\p"
	.string "I stand on a box. Nobody ever looks\n"
	.string "down.$"

ThreeIsland_Gym_EventScript_Jiro_Text_1:
# 237 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The one by the blue flowers is lying to\n"
	.string "you.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Jiro_Text_2:
# 243 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Ha! Fooled you!$"

ThreeIsland_Gym_EventScript_Jiro_Text_3:
# 247 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I came all the way from Fuchsia to be a\n"
	.string "ninja! On guard!$"

ThreeIsland_Gym_EventScript_Rematch_Text_0:
# 265 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Once a day is enough. Rest your team.\n"
	.string "Come back tomorrow.$"

ThreeIsland_Gym_EventScript_Rematch_Text_1:
# 269 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "A rematch. Good. My team has trained\n"
	.string "every day since you left. Have yours?$"

ThreeIsland_Gym_EventScript_Rematch_Text_2:
# 271 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Then train. I'll be here.$"

ThreeIsland_Gym_EventScript_Rematch_Text_3:
# 275 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "No tricks this time. Only poison.$"

ThreeIsland_Gym_EventScript_Rematch_Text_4:
# 279 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Tomorrow, then. Bring the same nerve.$"

ThreeIsland_Gym_Text_JanineDefeat::
# 125 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Found, and then beaten. A thorough job.$"

ThreeIsland_Gym_Text_TildaDefeat::
# 161 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Oh! I'd have done better in the costume.$"

ThreeIsland_Gym_Text_BarneyDefeat::
# 195 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Well, I looked the part!$"

ThreeIsland_Gym_Text_ShonaDefeat::
# 225 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Nipped in the bud!$"

ThreeIsland_Gym_Text_JiroDefeat::
# 255 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I fell off my box!$"

ThreeIsland_Gym_Text_RematchDefeat::
# 284 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Clean and quick. I've nothing to say\n"
	.string "against it.$"
