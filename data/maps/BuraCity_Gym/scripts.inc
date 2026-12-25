BuraCity_Gym_MapScripts::
	.byte 0


BuraCity_Gym_EventScript_Maria::
# 11 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_IS_CHAMPION, BuraCity_Gym_EventScript_Maria_3
BuraCity_Gym_EventScript_Maria_1:
# 14 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 15 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 16 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Maria_7
# 21 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Count
# 22 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_ne BuraCity_Gym_EventScript_Maria_10
# 27 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_1
BuraCity_Gym_EventScript_Maria_13:
# 29 "data/maps/BuraCity_Gym/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, BuraCity_Gym_EventScript_Maria_Text_2, BuraCity_Gym_EventScript_Maria_Text_3, BuraCity_Gym_EventScript_Maria_Text_4
# 30 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq BuraCity_Gym_EventScript_Maria_18
# 36 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq BuraCity_Gym_EventScript_Maria_19
# 39 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_6
# 40 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Maria_2:
# 12 "data/maps/BuraCity_Gym/scripts.pory"
	goto BuraCity_Gym_EventScript_Rematch
	goto BuraCity_Gym_EventScript_Maria_1

BuraCity_Gym_EventScript_Maria_3:
# 11 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Maria_2
	goto BuraCity_Gym_EventScript_Maria_1

BuraCity_Gym_EventScript_Maria_7:
# 17 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_Text_Post
# 18 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Maria_10:
# 23 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_0
# 24 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Maria_12:
# 44 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_7
# 45 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 46 "data/maps/BuraCity_Gym/scripts.pory"
	setflag FLAG_NO_WHITEOUT
# 47 "data/maps/BuraCity_Gym/scripts.pory"
	callnative RemoveFollowingPokemon
# 48 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_SwapIn
# 49 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MARIA, BuraCity_Gym_Text_Defeat
# 50 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_SwapOut
# 51 "data/maps/BuraCity_Gym/scripts.pory"
	clearflag FLAG_NO_WHITEOUT
# 52 "data/maps/BuraCity_Gym/scripts.pory"
	callnative UpdateFollowingPokemon
# 53 "data/maps/BuraCity_Gym/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 54 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_eq BuraCity_Gym_EventScript_Maria_16
BuraCity_Gym_EventScript_Maria_15:
# 57 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_8
# 58 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_9, MSGBOX_YESNO
# 59 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq BuraCity_Gym_EventScript_Maria_24
# 62 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_ReturnCats
# 63 "data/maps/BuraCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 64 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_Maria_Text_11
# 65 "data/maps/BuraCity_Gym/scripts.pory"
	waitfanfare
# 66 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 67 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_12
BuraCity_Gym_EventScript_Maria_23:
# 69 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Maria_16:
# 55 "data/maps/BuraCity_Gym/scripts.pory"
	goto BuraCity_Gym_EventScript_Defeated
	goto BuraCity_Gym_EventScript_Maria_15

BuraCity_Gym_EventScript_Maria_18:
# 31 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 32 "data/maps/BuraCity_Gym/scripts.pory"
	call BuraCity_Gym_EventScript_CheckCats
# 33 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 34 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 35 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_5
	goto BuraCity_Gym_EventScript_Maria_13

BuraCity_Gym_EventScript_Maria_19:
	goto BuraCity_Gym_EventScript_Maria_12

BuraCity_Gym_EventScript_Maria_24:
# 60 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_10
	goto BuraCity_Gym_EventScript_Maria_23


BuraCity_Gym_EventScript_Defeated::
# 74 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_ReturnCats
# 75 "data/maps/BuraCity_Gym/scripts.pory"
	setflag FLAG_BADGE03_GET
# 76 "data/maps/BuraCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 77 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_Defeated_Text_0
# 78 "data/maps/BuraCity_Gym/scripts.pory"
	waitfanfare
# 79 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 80 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Defeated_Text_1
# 81 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_Text_Post
# 82 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end


BuraCity_Gym_EventScript_CheckCats::
# 88 "data/maps/BuraCity_Gym/scripts.pory"
	fadescreen FADE_TO_BLACK
# 89 "data/maps/BuraCity_Gym/scripts.pory"
	callnative RemoveFollowingPokemon
# 90 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_SwapIn
# 91 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_ChooseOrder
# 92 "data/maps/BuraCity_Gym/scripts.pory"
	waitstate
# 93 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_SwapOut
# 94 "data/maps/BuraCity_Gym/scripts.pory"
	callnative UpdateFollowingPokemon
	return


BuraCity_Gym_EventScript_Gachapon::
# 101 "data/maps/BuraCity_Gym/scripts.pory"
	lockall
# 102 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Gachapon_2
# 107 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Count
# 108 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_5
# 117 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_8
# 122 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_3
BuraCity_Gym_EventScript_Gachapon_14:
# 123 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_ne BuraCity_Gym_EventScript_Gachapon_15
# 133 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_18
# 136 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_6
BuraCity_Gym_EventScript_Gachapon_17:
# 138 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 139 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end

BuraCity_Gym_EventScript_Gachapon_2:
# 103 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_0
# 104 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end

BuraCity_Gym_EventScript_Gachapon_5:
# 109 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_1, MSGBOX_YESNO
# 110 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 111 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_11
BuraCity_Gym_EventScript_Gachapon_10:
# 114 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end

BuraCity_Gym_EventScript_Gachapon_8:
# 118 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_2
# 119 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end

BuraCity_Gym_EventScript_Gachapon_11:
# 112 "data/maps/BuraCity_Gym/scripts.pory"
	call BuraCity_Gym_EventScript_CheckCats
	goto BuraCity_Gym_EventScript_Gachapon_10

BuraCity_Gym_EventScript_Gachapon_15:
# 124 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_4, MSGBOX_YESNO
# 125 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_22
# 130 "data/maps/BuraCity_Gym/scripts.pory"
	call BuraCity_Gym_EventScript_Draw
# 131 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Count
	goto BuraCity_Gym_EventScript_Gachapon_14

BuraCity_Gym_EventScript_Gachapon_18:
# 134 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_5
	goto BuraCity_Gym_EventScript_Gachapon_17

BuraCity_Gym_EventScript_Gachapon_22:
# 126 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 127 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end


BuraCity_Gym_EventScript_Draw::
# 144 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Draw
# 145 "data/maps/BuraCity_Gym/scripts.pory"
	playse SE_VEND
# 146 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_Draw_Text_0
# 147 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 148 "data/maps/BuraCity_Gym/scripts.pory"
	waitse
# 149 "data/maps/BuraCity_Gym/scripts.pory"
	delay 20
# 150 "data/maps/BuraCity_Gym/scripts.pory"
	playse SE_BALL_OPEN
# 151 "data/maps/BuraCity_Gym/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 152 "data/maps/BuraCity_Gym/scripts.pory"
	playmoncry VAR_0x8006, 0
# 153 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_Draw_Text_1
# 154 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 155 "data/maps/BuraCity_Gym/scripts.pory"
	waitmoncry
# 156 "data/maps/BuraCity_Gym/scripts.pory"
	waitbuttonpress
# 157 "data/maps/BuraCity_Gym/scripts.pory"
	hidemonpic
	return


BuraCity_Gym_EventScript_GiveCoin::
# 165 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 166 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 167 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Count
# 168 "data/maps/BuraCity_Gym/scripts.pory"
	addvar VAR_0x8005, VAR_0x8004
# 169 "data/maps/BuraCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 170 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_GiveCoin_Text_0
# 171 "data/maps/BuraCity_Gym/scripts.pory"
	waitfanfare
# 172 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 173 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_eq BuraCity_Gym_EventScript_GiveCoin_2
# 176 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_GiveCoin_Text_2
BuraCity_Gym_EventScript_GiveCoin_1:
# 178 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 179 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_GiveCoin_2:
# 174 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_GiveCoin_Text_1
	goto BuraCity_Gym_EventScript_GiveCoin_1


BuraCity_Gym_EventScript_SiewLing::
# 184 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_SIEW_LING, BuraCity_Gym_Text_SiewLingIntro, BuraCity_Gym_Text_SiewLingDefeat, BuraCity_Gym_EventScript_GiveCoin
# 185 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_SiewLing_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Rohani::
# 190 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_ROHANI, BuraCity_Gym_Text_RohaniIntro, BuraCity_Gym_Text_RohaniDefeat, BuraCity_Gym_EventScript_GiveCoin
# 191 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Rohani_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Devi::
# 196 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_DEVI, BuraCity_Gym_Text_DeviIntro, BuraCity_Gym_Text_DeviDefeat, BuraCity_Gym_EventScript_GiveCoin
# 197 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Devi_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_GeokLan::
# 202 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_GEOK_LAN, BuraCity_Gym_Text_GeokLanIntro, BuraCity_Gym_Text_GeokLanDefeat, BuraCity_Gym_EventScript_GiveCoin
# 203 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_GeokLan_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Farah::
# 208 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_FARAH, BuraCity_Gym_Text_FarahIntro, BuraCity_Gym_Text_FarahDefeat, BuraCity_Gym_EventScript_GiveCoin
# 209 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Farah_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Meena::
# 214 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_MEENA, BuraCity_Gym_Text_MeenaIntro, BuraCity_Gym_Text_MeenaDefeat, BuraCity_Gym_EventScript_GiveCoin
# 215 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Meena_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Guide::
# 222 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 223 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 224 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Guide_2
# 227 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Guide_Text_1
BuraCity_Gym_EventScript_Guide_1:
# 229 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Guide_2:
# 225 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Guide_Text_0
	goto BuraCity_Gym_EventScript_Guide_1


BuraCity_Gym_EventScript_Purugly::
# 234 "data/maps/BuraCity_Gym/scripts.pory"
	lockall
# 235 "data/maps/BuraCity_Gym/scripts.pory"
	playmoncry SPECIES_PURUGLY, 0
# 236 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Purugly_Text_0
# 237 "data/maps/BuraCity_Gym/scripts.pory"
	waitmoncry
# 238 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end


BuraCity_Gym_EventScript_Liepard::
# 243 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 244 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 245 "data/maps/BuraCity_Gym/scripts.pory"
	playmoncry SPECIES_LIEPARD, 0
# 246 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Liepard_Text_0
# 247 "data/maps/BuraCity_Gym/scripts.pory"
	waitmoncry
# 248 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end


BuraCity_Gym_EventScript_Plaque::
# 253 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Plaque_1
# 256 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Plaque_Text_1, MSGBOX_SIGN
	return

BuraCity_Gym_EventScript_Plaque_1:
# 254 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Plaque_Text_0, MSGBOX_SIGN
	return


BuraCity_Gym_EventScript_Rematch::
# 319 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 320 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 321 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_MARIA, BuraCity_Gym_EventScript_Rematch_2
# 326 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 327 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BuraCity_Gym_EventScript_Rematch_5
# 332 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 333 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MARIA_2, BuraCity_Gym_Text_RematchDefeat
# 334 "data/maps/BuraCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_MARIA
# 335 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Rematch_Text_3
# 336 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Rematch_2:
# 322 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Rematch_Text_0
# 323 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Rematch_5:
# 328 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Rematch_Text_2
# 329 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end


BuraCity_Gym_EventScript_Maria_Text_0:
# 23 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Hello, dear! Welcome to my cat\n"
	.string "tower. I'm Maria.\p"
	.string "In here it's cats against cats, so your\n"
	.string "own Pokémon can have a rest.\p"
	.string "My six friends each have a Purrchi-coin\n"
	.string "for you, if you can beat them. Feed the\l"
	.string "coins to the gachapon downstairs and\l"
	.string "you'll get six cats.\p"
	.string "Come and see me when you've got all six!$"

BuraCity_Gym_EventScript_Maria_Text_1:
# 27 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Oh, what a lovely handful of cats\n"
	.string "you've got! I only just got back from\l"
	.string "Juran, so I'm feeling lucky.\p"
	.string "Your six against my six. Ready?$"

BuraCity_Gym_EventScript_Maria_Text_2:
# 29 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Let's battle!$"

BuraCity_Gym_EventScript_Maria_Text_3:
# 29 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Check my cats$"

BuraCity_Gym_EventScript_Maria_Text_4:
# 29 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Not yet$"

BuraCity_Gym_EventScript_Maria_Text_5:
# 35 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: All settled in? Ready when you\n"
	.string "are, dear.$"

BuraCity_Gym_EventScript_Maria_Text_6:
# 39 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Take your time. The cats do.$"

BuraCity_Gym_EventScript_Maria_Text_7:
# 44 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Don't mind the costumes, my\n"
	.string "darlings love dressing up!$"

BuraCity_Gym_EventScript_Maria_Text_8:
# 57 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Aiyah, so close! Come, let the\n"
	.string "cats catch their breath. Your own\l"
	.string "Pokémon didn't even notice.\p"
	.string "Want to keep the same six? If not, I'll\n"
	.string "pop them back in the machine and you\l"
	.string "can have your coins again.$"

BuraCity_Gym_EventScript_Maria_Text_9:
# 58 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Keep the same six cats?$"

BuraCity_Gym_EventScript_Maria_Text_10:
# 60 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: That's loyalty! They'll be waiting\n"
	.string "for you. Talk to me when you're ready.$"

BuraCity_Gym_EventScript_Maria_Text_11:
# 64 "data/maps/BuraCity_Gym/scripts.pory"
	.string "{PLAYER} got six Purrchi-coins back!$"

BuraCity_Gym_EventScript_Maria_Text_12:
# 67 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Off they go! Better luck with the\n"
	.string "gachapon this time, dear.$"

BuraCity_Gym_EventScript_Defeated_Text_0:
# 77 "data/maps/BuraCity_Gym/scripts.pory"
	.string "{PLAYER} received the Bell Badge!$"

BuraCity_Gym_EventScript_Defeated_Text_1:
# 80 "data/maps/BuraCity_Gym/scripts.pory"
	.string "The six cats climbed back into the\n"
	.string "gachapon, and your own Pokémon are\l"
	.string "back with you.$"

BuraCity_Gym_EventScript_Gachapon_Text_0:
# 103 "data/maps/BuraCity_Gym/scripts.pory"
	.string "The capsules are all snoring. Maria's\n"
	.string "cats have earned their rest.$"

BuraCity_Gym_EventScript_Gachapon_Text_1:
# 109 "data/maps/BuraCity_Gym/scripts.pory"
	.string "You've drawn all six cats. Maria's\n"
	.string "waiting at the top of the tower!\p"
	.string "Take a look at them?$"

BuraCity_Gym_EventScript_Gachapon_Text_2:
# 118 "data/maps/BuraCity_Gym/scripts.pory"
	.string "A gachapon full of cats! “One\n"
	.string "Purrchi-coin, one cat.”\p"
	.string "You don't have any Purrchi-coins.$"

BuraCity_Gym_EventScript_Gachapon_Text_3:
# 122 "data/maps/BuraCity_Gym/scripts.pory"
	.string "A gachapon full of cats! “One\n"
	.string "Purrchi-coin, one cat.”$"

BuraCity_Gym_EventScript_Gachapon_Text_4:
# 124 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Purrchi-coins: {STR_VAR_1}\n"
	.string "Put one in the machine?$"

BuraCity_Gym_EventScript_Gachapon_Text_5:
# 134 "data/maps/BuraCity_Gym/scripts.pory"
	.string "That makes six! Your cats are ready for\n"
	.string "Maria.$"

BuraCity_Gym_EventScript_Gachapon_Text_6:
# 136 "data/maps/BuraCity_Gym/scripts.pory"
	.string "That was your last Purrchi-coin. There\n"
	.string "must be more Poké Fans about.$"

BuraCity_Gym_EventScript_Draw_Text_0:
# 146 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Clunk… Rattle, rattle…$"

BuraCity_Gym_EventScript_Draw_Text_1:
# 153 "data/maps/BuraCity_Gym/scripts.pory"
	.string "{STR_VAR_1} popped out of the\n"
	.string "capsule, holding {STR_VAR_2}!$"

BuraCity_Gym_EventScript_GiveCoin_Text_0:
# 170 "data/maps/BuraCity_Gym/scripts.pory"
	.string "{PLAYER} received a Purrchi-coin!$"

BuraCity_Gym_EventScript_GiveCoin_Text_1:
# 174 "data/maps/BuraCity_Gym/scripts.pory"
	.string "That's all six! The gachapon's on the\n"
	.string "pink level, beside the big cat tree.$"

BuraCity_Gym_EventScript_GiveCoin_Text_2:
# 176 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Purrchi-coins in hand: {STR_VAR_1}$"

BuraCity_Gym_EventScript_SiewLing_Text_0:
# 185 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Siew Ling: Mind the wool. Somebody's\n"
	.string "Skitty has been at it again.$"

BuraCity_Gym_EventScript_Rohani_Text_0:
# 191 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Rohani: Those berries are for the cats,\n"
	.string "okay? No picking.$"

BuraCity_Gym_EventScript_Devi_Text_0:
# 197 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Devi: The tunnel takes you to the other\n"
	.string "side. Crawl if you must!$"

BuraCity_Gym_EventScript_GeokLan_Text_0:
# 203 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Geok Lan: Up the stairs for the\n"
	.string "gachapon. I always get a Glameow.$"

BuraCity_Gym_EventScript_Farah_Text_0:
# 209 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Farah: Shake the machine all you like, it\n"
	.string "won't help.$"

BuraCity_Gym_EventScript_Meena_Text_0:
# 215 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Meena: Maria's just up there in the cat\n"
	.string "bed. Yes, the bed.$"

BuraCity_Gym_EventScript_Guide_Text_0:
# 225 "data/maps/BuraCity_Gym/scripts.pory"
	.string "You beat Maria with borrowed cats! Now\n"
	.string "that's a Trainer.$"

BuraCity_Gym_EventScript_Guide_Text_1:
# 227 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Hey, Challenger! Mind your head,\n"
	.string "everything in here is built for giant\l"
	.string "cats.\p"
	.string "Maria won't fight your own Pokémon.\n"
	.string "Beat her six Poké Fans and each one\l"
	.string "pays you a Purrchi-coin.\p"
	.string "Spend the coins at the gachapon, and\n"
	.string "the six cats that pop out are your team\l"
	.string "against Maria!\p"
	.string "Lose, and you can try again or draw six\n"
	.string "new cats. It costs you nothing.$"

BuraCity_Gym_EventScript_Purugly_Text_0:
# 236 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Purugly fills the whole doorway. It's\n"
	.string "not moving for anyone.$"

BuraCity_Gym_EventScript_Liepard_Text_0:
# 246 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Liepard: Prrrow…$"

BuraCity_Gym_EventScript_Plaque_Text_0:
# 254 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Bura City Pokémon Gym\p"
	.string "Maria's certified Trainers:\n"
	.string "{PLAYER}$"

BuraCity_Gym_EventScript_Plaque_Text_1:
# 256 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Bura City Pokémon Gym\p"
	.string "Maria's certified Trainers:\n"
	.string "None yet.$"

BuraCity_Gym_EventScript_Rematch_Text_0:
# 322 "data/maps/BuraCity_Gym/scripts.pory"
	.string "The cats are having their nap, dear.\n"
	.string "Come back tomorrow.$"

BuraCity_Gym_EventScript_Rematch_Text_1:
# 326 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Hello again, dear! No gachapon\n"
	.string "today. My kitties want to meet your own\l"
	.string "Pokémon. Shall we?$"

BuraCity_Gym_EventScript_Rematch_Text_2:
# 328 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Take your time, dear. The cats do.$"

BuraCity_Gym_EventScript_Rematch_Text_3:
# 335 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Come back tomorrow, dear. I'm feeling\n"
	.string "lucky. I always am.$"

BuraCity_Gym_Text_Defeat::
# 260 "data/maps/BuraCity_Gym/scripts.pory"
	.string "My poor kitties! Let's call it a draw and\n"
	.string "go for noodles?$"

BuraCity_Gym_Text_Post::
# 264 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Win some, lose some. That's what I\n"
	.string "always say at the tables!$"

BuraCity_Gym_Text_SiewLingIntro::
# 268 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Shoes off before you climb! Actually,\n"
	.string "never mind. Battle first!$"

BuraCity_Gym_Text_SiewLingDefeat::
# 272 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Aiyoh, so fierce! Here, you've earned it.$"

BuraCity_Gym_Text_RohaniIntro::
# 276 "data/maps/BuraCity_Gym/scripts.pory"
	.string "My cats have just had lunch. They're\n"
	.string "full of energy!$"

BuraCity_Gym_Text_RohaniDefeat::
# 280 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Full of sleep, more like.$"

BuraCity_Gym_Text_DeviIntro::
# 284 "data/maps/BuraCity_Gym/scripts.pory"
	.string "You're heading for the tunnel? Not\n"
	.string "before you've met my two!$"

BuraCity_Gym_Text_DeviDefeat::
# 288 "data/maps/BuraCity_Gym/scripts.pory"
	.string "They only wanted a cuddle anyway.$"

BuraCity_Gym_Text_GeokLanIntro::
# 292 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Out of the tunnel and straight into a\n"
	.string "battle. Surprise!$"

BuraCity_Gym_Text_GeokLanDefeat::
# 296 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Wah, you didn't even blink!$"

BuraCity_Gym_Text_FarahIntro::
# 300 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Looking for the gachapon? You'll need\n"
	.string "coins, and I've got one.$"

BuraCity_Gym_Text_FarahDefeat::
# 304 "data/maps/BuraCity_Gym/scripts.pory"
	.string "My big softie! All right, a coin's a coin.$"

BuraCity_Gym_Text_MeenaIntro::
# 308 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria's up these stairs, but nobody\n"
	.string "gets past my kittens!$"

BuraCity_Gym_Text_MeenaDefeat::
# 312 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Oh, they let you past. Traitors.$"

BuraCity_Gym_Text_RematchDefeat::
# 340 "data/maps/BuraCity_Gym/scripts.pory"
	.string "My poor kitties! Noodles are on me\n"
	.string "again, then.$"
