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
	lock
# 89 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 90 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Janine_2
# 99 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_2, MSGBOX_YESNO
# 100 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Janine_5
# 105 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_4
# 106 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 107 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_JANINE, ThreeIsland_Gym_Text_JanineDefeat
# 108 "data/maps/ThreeIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_BADGE03_GET
# 109 "data/maps/ThreeIsland_Gym/scripts.pory"
	settrainerflag TRAINER_TILDA
# 110 "data/maps/ThreeIsland_Gym/scripts.pory"
	settrainerflag TRAINER_BARNEY
# 111 "data/maps/ThreeIsland_Gym/scripts.pory"
	settrainerflag TRAINER_SHONA
# 112 "data/maps/ThreeIsland_Gym/scripts.pory"
	settrainerflag TRAINER_JIRO
# 113 "data/maps/ThreeIsland_Gym/scripts.pory"
	message ThreeIsland_Gym_EventScript_Janine_Text_5
# 114 "data/maps/ThreeIsland_Gym/scripts.pory"
	waitmessage
# 115 "data/maps/ThreeIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 116 "data/maps/ThreeIsland_Gym/scripts.pory"
	waitfanfare
# 117 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_6
# 118 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Janine_2:
# 91 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, ThreeIsland_Gym_EventScript_Janine_8
# 94 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_1
ThreeIsland_Gym_EventScript_Janine_7:
# 96 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Janine_5:
# 101 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 102 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Janine_8:
# 92 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_0
	goto ThreeIsland_Gym_EventScript_Janine_7


ThreeIsland_Gym_EventScript_Tilda::
# 129 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 130 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 131 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_TILDA
	goto_if 1, ThreeIsland_Gym_EventScript_Tilda_2
# 140 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_2, MSGBOX_YESNO
# 141 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Tilda_5
# 146 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_3
# 147 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_LASS
# 148 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_0x8004, LOCALID_THREE_ISLAND_GYM_TILDA
# 149 "data/maps/ThreeIsland_Gym/scripts.pory"
	call ThreeIsland_Gym_EventScript_Unmask
# 150 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_4
# 151 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 152 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_TILDA, ThreeIsland_Gym_Text_TildaDefeat
# 153 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_1
# 154 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Tilda_2:
# 132 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Tilda_8
# 135 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_1
ThreeIsland_Gym_EventScript_Tilda_7:
# 137 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Tilda_5:
# 142 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 143 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Tilda_8:
# 133 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Tilda_Text_0
	goto ThreeIsland_Gym_EventScript_Tilda_7


ThreeIsland_Gym_EventScript_Barney::
# 163 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 164 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 165 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_BARNEY
	goto_if 1, ThreeIsland_Gym_EventScript_Barney_2
# 174 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_2, MSGBOX_YESNO
# 175 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Barney_5
# 180 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_3
# 181 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_CAMPER
# 182 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_0x8004, LOCALID_THREE_ISLAND_GYM_BARNEY
# 183 "data/maps/ThreeIsland_Gym/scripts.pory"
	call ThreeIsland_Gym_EventScript_Unmask
# 184 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_4
# 185 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 186 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_BARNEY, ThreeIsland_Gym_Text_BarneyDefeat
# 187 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_1
# 188 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Barney_2:
# 166 "data/maps/ThreeIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, ThreeIsland_Gym_EventScript_Barney_8
# 169 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_1
ThreeIsland_Gym_EventScript_Barney_7:
# 171 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Barney_5:
# 176 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 177 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Barney_8:
# 167 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Barney_Text_0
	goto ThreeIsland_Gym_EventScript_Barney_7


ThreeIsland_Gym_EventScript_Shona::
# 197 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 198 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 199 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_SHONA
	goto_if 1, ThreeIsland_Gym_EventScript_Shona_2
# 204 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_1, MSGBOX_YESNO
# 205 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Shona_5
# 210 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_2
# 211 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_2, OBJ_EVENT_GFX_PICNICKER
# 212 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_0x8004, LOCALID_THREE_ISLAND_GYM_SHONA
# 213 "data/maps/ThreeIsland_Gym/scripts.pory"
	call ThreeIsland_Gym_EventScript_Unmask
# 214 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_3
# 215 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 216 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_SHONA, ThreeIsland_Gym_Text_ShonaDefeat
# 217 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_0
# 218 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Shona_2:
# 200 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Shona_Text_0
# 201 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Shona_5:
# 206 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 207 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end


ThreeIsland_Gym_EventScript_Jiro::
# 227 "data/maps/ThreeIsland_Gym/scripts.pory"
	lock
# 228 "data/maps/ThreeIsland_Gym/scripts.pory"
	faceplayer
# 229 "data/maps/ThreeIsland_Gym/scripts.pory"
	checktrainerflag TRAINER_JIRO
	goto_if 1, ThreeIsland_Gym_EventScript_Jiro_2
# 234 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_1, MSGBOX_YESNO
# 235 "data/maps/ThreeIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ThreeIsland_Gym_EventScript_Jiro_5
# 240 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_2
# 241 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_OBJ_GFX_ID_3, OBJ_EVENT_GFX_NINJA_BOY
# 242 "data/maps/ThreeIsland_Gym/scripts.pory"
	setvar VAR_0x8004, LOCALID_THREE_ISLAND_GYM_JIRO
# 243 "data/maps/ThreeIsland_Gym/scripts.pory"
	call ThreeIsland_Gym_EventScript_Unmask
# 244 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_3
# 245 "data/maps/ThreeIsland_Gym/scripts.pory"
	closemessage
# 246 "data/maps/ThreeIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_JIRO, ThreeIsland_Gym_Text_JiroDefeat
# 247 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_0
# 248 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Jiro_2:
# 230 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Jiro_Text_0
# 231 "data/maps/ThreeIsland_Gym/scripts.pory"
	release
	end

ThreeIsland_Gym_EventScript_Jiro_5:
# 236 "data/maps/ThreeIsland_Gym/scripts.pory"
	msgbox ThreeIsland_Gym_EventScript_Janine_Text_3
# 237 "data/maps/ThreeIsland_Gym/scripts.pory"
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
# 92 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "You have Lorelei's Badge too. Good. Did\n"
	.string "you drop any litter in the cave? No.\l"
	.string "Then you did well.$"

ThreeIsland_Gym_EventScript_Janine_Text_1:
# 94 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I asked about the crates at the\n"
	.string "harbour. Nobody signs for them. They go\l"
	.string "to Five Island at night, and they come\l"
	.string "back empty.\p"
	.string "I shall keep watching. Go on to Four\n"
	.string "Island, and take a coat.$"

ThreeIsland_Gym_EventScript_Janine_Text_2:
# 99 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The real Janine stands by the purple\n"
	.string "flowers.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Janine_Text_3:
# 101 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Then hear the others.$"

ThreeIsland_Gym_EventScript_Janine_Text_4:
# 105 "data/maps/ThreeIsland_Gym/scripts.pory"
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
# 113 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "{PLAYER} received the Bramble Badge\n"
	.string "from Janine!$"

ThreeIsland_Gym_EventScript_Janine_Text_6:
# 117 "data/maps/ThreeIsland_Gym/scripts.pory"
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
# 133 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I stood by the purple ones and told the\n"
	.string "truth all day. Do you know how hard it is\l"
	.string "to look shifty while you're being\l"
	.string "honest?$"

ThreeIsland_Gym_EventScript_Tilda_Text_1:
# 135 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "What I said about the white flowers was\n"
	.string "true, honestly! I'm one of the two.$"

ThreeIsland_Gym_EventScript_Tilda_Text_2:
# 140 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Janine does not stand by the white\n"
	.string "flowers.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Tilda_Text_3:
# 146 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Hee hee! Wrong!$"

ThreeIsland_Gym_EventScript_Tilda_Text_4:
# 150 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The wig itches something awful. Shall we\n"
	.string "battle while I've got it off?$"

ThreeIsland_Gym_EventScript_Barney_Text_0:
# 167 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I told people that Janine was a liar, in\n"
	.string "front of Janine. She said it was my best\l"
	.string "work.$"

ThreeIsland_Gym_EventScript_Barney_Text_1:
# 169 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I wasn't fibbing, you know. Janine made\n"
	.string "something up for today, and she's very\l"
	.string "pleased with it.$"

ThreeIsland_Gym_EventScript_Barney_Text_2:
# 174 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Whatever the real Janine tells you\n"
	.string "today is a lie.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Barney_Text_3:
# 180 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Got you!$"

ThreeIsland_Gym_EventScript_Barney_Text_4:
# 184 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I practised her walk for a week!\n"
	.string "Nobody's asked me to walk yet. Anyway,\l"
	.string "battle time!$"

ThreeIsland_Gym_EventScript_Shona_Text_0:
# 200 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Mine was a whopper. Forget the purple\n"
	.string "and the yellow!\p"
	.string "White's my favourite, so I don't mind\n"
	.string "standing here. You should see it when\l"
	.string "the moths come.$"

ThreeIsland_Gym_EventScript_Shona_Text_1:
# 204 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The real Janine is by the purple\n"
	.string "flowers, or else by the yellow.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Shona_Text_2:
# 210 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Oh, you were so sure, too!$"

ThreeIsland_Gym_EventScript_Shona_Text_3:
# 214 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I only came in to look at the garden,\n"
	.string "and Janine said I had the right sort of\l"
	.string "chin. Come on, then!$"

ThreeIsland_Gym_EventScript_Jiro_Text_0:
# 230 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The one by the blue flowers never lied\n"
	.string "to you. That was me!\p"
	.string "I stand on a box. Nobody ever looks\n"
	.string "down.$"

ThreeIsland_Gym_EventScript_Jiro_Text_1:
# 234 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "The one by the blue flowers is lying to\n"
	.string "you.\p"
	.string "Is it me you choose?$"

ThreeIsland_Gym_EventScript_Jiro_Text_2:
# 240 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Ha! Fooled you!$"

ThreeIsland_Gym_EventScript_Jiro_Text_3:
# 244 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I came all the way from Fuchsia to be a\n"
	.string "ninja! On guard!$"

ThreeIsland_Gym_Text_JanineDefeat::
# 122 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Found, and then beaten. A thorough job.$"

ThreeIsland_Gym_Text_TildaDefeat::
# 158 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Oh! I'd have done better in the costume.$"

ThreeIsland_Gym_Text_BarneyDefeat::
# 192 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Well, I looked the part!$"

ThreeIsland_Gym_Text_ShonaDefeat::
# 222 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "Nipped in the bud!$"

ThreeIsland_Gym_Text_JiroDefeat::
# 252 "data/maps/ThreeIsland_Gym/scripts.pory"
	.string "I fell off my box!$"
