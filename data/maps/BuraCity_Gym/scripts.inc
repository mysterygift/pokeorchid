BuraCity_Gym_MapScripts::
	.byte 0


BuraCity_Gym_EventScript_Maria::
# 11 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 12 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 13 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Maria_2
# 18 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Count
# 19 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_ne BuraCity_Gym_EventScript_Maria_5
# 24 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_1
BuraCity_Gym_EventScript_Maria_8:
# 26 "data/maps/BuraCity_Gym/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, BuraCity_Gym_EventScript_Maria_Text_2, BuraCity_Gym_EventScript_Maria_Text_3, BuraCity_Gym_EventScript_Maria_Text_4
# 27 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq BuraCity_Gym_EventScript_Maria_13
# 33 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq BuraCity_Gym_EventScript_Maria_14
# 36 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_6
# 37 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Maria_2:
# 14 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_Text_Post
# 15 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Maria_5:
# 20 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_0
# 21 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Maria_7:
# 41 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_7
# 42 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 43 "data/maps/BuraCity_Gym/scripts.pory"
	setflag FLAG_NO_WHITEOUT
# 44 "data/maps/BuraCity_Gym/scripts.pory"
	callnative RemoveFollowingPokemon
# 45 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_SwapIn
# 46 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MARIA, BuraCity_Gym_Text_Defeat
# 47 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_SwapOut
# 48 "data/maps/BuraCity_Gym/scripts.pory"
	clearflag FLAG_NO_WHITEOUT
# 49 "data/maps/BuraCity_Gym/scripts.pory"
	callnative UpdateFollowingPokemon
# 50 "data/maps/BuraCity_Gym/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 51 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_eq BuraCity_Gym_EventScript_Maria_11
BuraCity_Gym_EventScript_Maria_10:
# 54 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_8
# 55 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_9, MSGBOX_YESNO
# 56 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq BuraCity_Gym_EventScript_Maria_19
# 59 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_ReturnCats
# 60 "data/maps/BuraCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 61 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_Maria_Text_11
# 62 "data/maps/BuraCity_Gym/scripts.pory"
	waitfanfare
# 63 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 64 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_12
BuraCity_Gym_EventScript_Maria_18:
# 66 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Maria_11:
# 52 "data/maps/BuraCity_Gym/scripts.pory"
	goto BuraCity_Gym_EventScript_Defeated
	goto BuraCity_Gym_EventScript_Maria_10

BuraCity_Gym_EventScript_Maria_13:
# 28 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 29 "data/maps/BuraCity_Gym/scripts.pory"
	call BuraCity_Gym_EventScript_CheckCats
# 30 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 31 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 32 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_5
	goto BuraCity_Gym_EventScript_Maria_8

BuraCity_Gym_EventScript_Maria_14:
	goto BuraCity_Gym_EventScript_Maria_7

BuraCity_Gym_EventScript_Maria_19:
# 57 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Maria_Text_10
	goto BuraCity_Gym_EventScript_Maria_18


BuraCity_Gym_EventScript_Defeated::
# 71 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_ReturnCats
# 72 "data/maps/BuraCity_Gym/scripts.pory"
	setflag FLAG_BADGE03_GET
# 73 "data/maps/BuraCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 74 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_Defeated_Text_0
# 75 "data/maps/BuraCity_Gym/scripts.pory"
	waitfanfare
# 76 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 77 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Defeated_Text_1
# 78 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_Text_Post
# 79 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end


BuraCity_Gym_EventScript_CheckCats::
# 85 "data/maps/BuraCity_Gym/scripts.pory"
	fadescreen FADE_TO_BLACK
# 86 "data/maps/BuraCity_Gym/scripts.pory"
	callnative RemoveFollowingPokemon
# 87 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_SwapIn
# 88 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_ChooseOrder
# 89 "data/maps/BuraCity_Gym/scripts.pory"
	waitstate
# 90 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_SwapOut
# 91 "data/maps/BuraCity_Gym/scripts.pory"
	callnative UpdateFollowingPokemon
	return


BuraCity_Gym_EventScript_Gachapon::
# 98 "data/maps/BuraCity_Gym/scripts.pory"
	lockall
# 99 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Gachapon_2
# 104 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Count
# 105 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_5
# 114 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_8
# 119 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_3
BuraCity_Gym_EventScript_Gachapon_14:
# 120 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_ne BuraCity_Gym_EventScript_Gachapon_15
# 130 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_18
# 133 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_6
BuraCity_Gym_EventScript_Gachapon_17:
# 135 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 136 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end

BuraCity_Gym_EventScript_Gachapon_2:
# 100 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_0
# 101 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end

BuraCity_Gym_EventScript_Gachapon_5:
# 106 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_1, MSGBOX_YESNO
# 107 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 108 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_11
BuraCity_Gym_EventScript_Gachapon_10:
# 111 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end

BuraCity_Gym_EventScript_Gachapon_8:
# 115 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_2
# 116 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end

BuraCity_Gym_EventScript_Gachapon_11:
# 109 "data/maps/BuraCity_Gym/scripts.pory"
	call BuraCity_Gym_EventScript_CheckCats
	goto BuraCity_Gym_EventScript_Gachapon_10

BuraCity_Gym_EventScript_Gachapon_15:
# 121 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_4, MSGBOX_YESNO
# 122 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BuraCity_Gym_EventScript_Gachapon_22
# 127 "data/maps/BuraCity_Gym/scripts.pory"
	call BuraCity_Gym_EventScript_Draw
# 128 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Count
	goto BuraCity_Gym_EventScript_Gachapon_14

BuraCity_Gym_EventScript_Gachapon_18:
# 131 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Gachapon_Text_5
	goto BuraCity_Gym_EventScript_Gachapon_17

BuraCity_Gym_EventScript_Gachapon_22:
# 123 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 124 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end


BuraCity_Gym_EventScript_Draw::
# 141 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Draw
# 142 "data/maps/BuraCity_Gym/scripts.pory"
	playse SE_VEND
# 143 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_Draw_Text_0
# 144 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 145 "data/maps/BuraCity_Gym/scripts.pory"
	waitse
# 146 "data/maps/BuraCity_Gym/scripts.pory"
	delay 20
# 147 "data/maps/BuraCity_Gym/scripts.pory"
	playse SE_BALL_OPEN
# 148 "data/maps/BuraCity_Gym/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 149 "data/maps/BuraCity_Gym/scripts.pory"
	playmoncry VAR_0x8006, 0
# 150 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_Draw_Text_1
# 151 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 152 "data/maps/BuraCity_Gym/scripts.pory"
	waitmoncry
# 153 "data/maps/BuraCity_Gym/scripts.pory"
	waitbuttonpress
# 154 "data/maps/BuraCity_Gym/scripts.pory"
	hidemonpic
	return


BuraCity_Gym_EventScript_GiveCoin::
# 162 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 163 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 164 "data/maps/BuraCity_Gym/scripts.pory"
	callnative BuraGym_Count
# 165 "data/maps/BuraCity_Gym/scripts.pory"
	addvar VAR_0x8005, VAR_0x8004
# 166 "data/maps/BuraCity_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 167 "data/maps/BuraCity_Gym/scripts.pory"
	message BuraCity_Gym_EventScript_GiveCoin_Text_0
# 168 "data/maps/BuraCity_Gym/scripts.pory"
	waitfanfare
# 169 "data/maps/BuraCity_Gym/scripts.pory"
	waitmessage
# 170 "data/maps/BuraCity_Gym/scripts.pory"
	compare VAR_0x8005, 6
	goto_if_eq BuraCity_Gym_EventScript_GiveCoin_2
# 173 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_GiveCoin_Text_2
BuraCity_Gym_EventScript_GiveCoin_1:
# 175 "data/maps/BuraCity_Gym/scripts.pory"
	closemessage
# 176 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_GiveCoin_2:
# 171 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_GiveCoin_Text_1
	goto BuraCity_Gym_EventScript_GiveCoin_1


BuraCity_Gym_EventScript_SiewLing::
# 181 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_SIEW_LING, BuraCity_Gym_Text_SiewLingIntro, BuraCity_Gym_Text_SiewLingDefeat, BuraCity_Gym_EventScript_GiveCoin
# 182 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_SiewLing_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Rohani::
# 187 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_ROHANI, BuraCity_Gym_Text_RohaniIntro, BuraCity_Gym_Text_RohaniDefeat, BuraCity_Gym_EventScript_GiveCoin
# 188 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Rohani_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Devi::
# 193 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_DEVI, BuraCity_Gym_Text_DeviIntro, BuraCity_Gym_Text_DeviDefeat, BuraCity_Gym_EventScript_GiveCoin
# 194 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Devi_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_GeokLan::
# 199 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_GEOK_LAN, BuraCity_Gym_Text_GeokLanIntro, BuraCity_Gym_Text_GeokLanDefeat, BuraCity_Gym_EventScript_GiveCoin
# 200 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_GeokLan_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Farah::
# 205 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_FARAH, BuraCity_Gym_Text_FarahIntro, BuraCity_Gym_Text_FarahDefeat, BuraCity_Gym_EventScript_GiveCoin
# 206 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Farah_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Meena::
# 211 "data/maps/BuraCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_MEENA, BuraCity_Gym_Text_MeenaIntro, BuraCity_Gym_Text_MeenaDefeat, BuraCity_Gym_EventScript_GiveCoin
# 212 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Meena_Text_0, MSGBOX_AUTOCLOSE
	end


BuraCity_Gym_EventScript_Guide::
# 219 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 220 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 221 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Guide_2
# 224 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Guide_Text_1
BuraCity_Gym_EventScript_Guide_1:
# 226 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end

BuraCity_Gym_EventScript_Guide_2:
# 222 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Guide_Text_0
	goto BuraCity_Gym_EventScript_Guide_1


BuraCity_Gym_EventScript_Purugly::
# 231 "data/maps/BuraCity_Gym/scripts.pory"
	lockall
# 232 "data/maps/BuraCity_Gym/scripts.pory"
	playmoncry SPECIES_PURUGLY, 0
# 233 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Purugly_Text_0
# 234 "data/maps/BuraCity_Gym/scripts.pory"
	waitmoncry
# 235 "data/maps/BuraCity_Gym/scripts.pory"
	releaseall
	end


BuraCity_Gym_EventScript_Liepard::
# 240 "data/maps/BuraCity_Gym/scripts.pory"
	lock
# 241 "data/maps/BuraCity_Gym/scripts.pory"
	faceplayer
# 242 "data/maps/BuraCity_Gym/scripts.pory"
	playmoncry SPECIES_LIEPARD, 0
# 243 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Liepard_Text_0
# 244 "data/maps/BuraCity_Gym/scripts.pory"
	waitmoncry
# 245 "data/maps/BuraCity_Gym/scripts.pory"
	release
	end


BuraCity_Gym_EventScript_Plaque::
# 250 "data/maps/BuraCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, BuraCity_Gym_EventScript_Plaque_1
# 253 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Plaque_Text_1, MSGBOX_SIGN
	return

BuraCity_Gym_EventScript_Plaque_1:
# 251 "data/maps/BuraCity_Gym/scripts.pory"
	msgbox BuraCity_Gym_EventScript_Plaque_Text_0, MSGBOX_SIGN
	return


BuraCity_Gym_EventScript_Maria_Text_0:
# 20 "data/maps/BuraCity_Gym/scripts.pory"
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
# 24 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Oh, what a lovely handful of cats\n"
	.string "you've got! I only just got back from\l"
	.string "Juran, so I'm feeling lucky.\p"
	.string "Your six against my six. Ready?$"

BuraCity_Gym_EventScript_Maria_Text_2:
# 26 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Let's battle!$"

BuraCity_Gym_EventScript_Maria_Text_3:
# 26 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Check my cats$"

BuraCity_Gym_EventScript_Maria_Text_4:
# 26 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Not yet$"

BuraCity_Gym_EventScript_Maria_Text_5:
# 32 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: All settled in? Ready when you\n"
	.string "are, dear.$"

BuraCity_Gym_EventScript_Maria_Text_6:
# 36 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Take your time. The cats do.$"

BuraCity_Gym_EventScript_Maria_Text_7:
# 41 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Don't mind the costumes, my\n"
	.string "darlings love dressing up!$"

BuraCity_Gym_EventScript_Maria_Text_8:
# 54 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Aiyah, so close! Come, let the\n"
	.string "cats catch their breath. Your own\l"
	.string "Pokémon didn't even notice.\p"
	.string "Want to keep the same six? If not, I'll\n"
	.string "pop them back in the machine and you\l"
	.string "can have your coins again.$"

BuraCity_Gym_EventScript_Maria_Text_9:
# 55 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Keep the same six cats?$"

BuraCity_Gym_EventScript_Maria_Text_10:
# 57 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: That's loyalty! They'll be waiting\n"
	.string "for you. Talk to me when you're ready.$"

BuraCity_Gym_EventScript_Maria_Text_11:
# 61 "data/maps/BuraCity_Gym/scripts.pory"
	.string "{PLAYER} got six Purrchi-coins back!$"

BuraCity_Gym_EventScript_Maria_Text_12:
# 64 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Off they go! Better luck with the\n"
	.string "gachapon this time, dear.$"

BuraCity_Gym_EventScript_Defeated_Text_0:
# 74 "data/maps/BuraCity_Gym/scripts.pory"
	.string "{PLAYER} received the Maria Gym\n"
	.string "Badge!$"

BuraCity_Gym_EventScript_Defeated_Text_1:
# 77 "data/maps/BuraCity_Gym/scripts.pory"
	.string "The six cats climbed back into the\n"
	.string "gachapon, and your own Pokémon are\l"
	.string "back with you.$"

BuraCity_Gym_EventScript_Gachapon_Text_0:
# 100 "data/maps/BuraCity_Gym/scripts.pory"
	.string "The capsules are all snoring. Maria's\n"
	.string "cats have earned their rest.$"

BuraCity_Gym_EventScript_Gachapon_Text_1:
# 106 "data/maps/BuraCity_Gym/scripts.pory"
	.string "You've drawn all six cats. Maria's\n"
	.string "waiting at the top of the tower!\p"
	.string "Take a look at them?$"

BuraCity_Gym_EventScript_Gachapon_Text_2:
# 115 "data/maps/BuraCity_Gym/scripts.pory"
	.string "A gachapon full of cats! “One\n"
	.string "Purrchi-coin, one cat.”\p"
	.string "You don't have any Purrchi-coins.$"

BuraCity_Gym_EventScript_Gachapon_Text_3:
# 119 "data/maps/BuraCity_Gym/scripts.pory"
	.string "A gachapon full of cats! “One\n"
	.string "Purrchi-coin, one cat.”$"

BuraCity_Gym_EventScript_Gachapon_Text_4:
# 121 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Purrchi-coins: {STR_VAR_1}\n"
	.string "Put one in the machine?$"

BuraCity_Gym_EventScript_Gachapon_Text_5:
# 131 "data/maps/BuraCity_Gym/scripts.pory"
	.string "That makes six! Your cats are ready for\n"
	.string "Maria.$"

BuraCity_Gym_EventScript_Gachapon_Text_6:
# 133 "data/maps/BuraCity_Gym/scripts.pory"
	.string "That was your last Purrchi-coin. There\n"
	.string "must be more Poké Fans about.$"

BuraCity_Gym_EventScript_Draw_Text_0:
# 143 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Clunk… Rattle, rattle…$"

BuraCity_Gym_EventScript_Draw_Text_1:
# 150 "data/maps/BuraCity_Gym/scripts.pory"
	.string "{STR_VAR_1} popped out of the\n"
	.string "capsule, holding {STR_VAR_2}!$"

BuraCity_Gym_EventScript_GiveCoin_Text_0:
# 167 "data/maps/BuraCity_Gym/scripts.pory"
	.string "{PLAYER} received a Purrchi-coin!$"

BuraCity_Gym_EventScript_GiveCoin_Text_1:
# 171 "data/maps/BuraCity_Gym/scripts.pory"
	.string "That's all six! The gachapon's on the\n"
	.string "pink level, beside the big cat tree.$"

BuraCity_Gym_EventScript_GiveCoin_Text_2:
# 173 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Purrchi-coins in hand: {STR_VAR_1}$"

BuraCity_Gym_EventScript_SiewLing_Text_0:
# 182 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Siew Ling: Mind the wool. Somebody's\n"
	.string "Skitty has been at it again.$"

BuraCity_Gym_EventScript_Rohani_Text_0:
# 188 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Rohani: Those berries are for the cats,\n"
	.string "okay? No picking.$"

BuraCity_Gym_EventScript_Devi_Text_0:
# 194 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Devi: The tunnel takes you to the other\n"
	.string "side. Crawl if you must!$"

BuraCity_Gym_EventScript_GeokLan_Text_0:
# 200 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Geok Lan: Up the stairs for the\n"
	.string "gachapon. I always get a Glameow.$"

BuraCity_Gym_EventScript_Farah_Text_0:
# 206 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Farah: Shake the machine all you like, it\n"
	.string "won't help.$"

BuraCity_Gym_EventScript_Meena_Text_0:
# 212 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Meena: Maria's just up there in the cat\n"
	.string "bed. Yes, the bed.$"

BuraCity_Gym_EventScript_Guide_Text_0:
# 222 "data/maps/BuraCity_Gym/scripts.pory"
	.string "You beat Maria with borrowed cats! Now\n"
	.string "that's a Trainer.$"

BuraCity_Gym_EventScript_Guide_Text_1:
# 224 "data/maps/BuraCity_Gym/scripts.pory"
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
# 233 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Purugly fills the whole doorway. It's\n"
	.string "not moving for anyone.$"

BuraCity_Gym_EventScript_Liepard_Text_0:
# 243 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Liepard: Prrrow…$"

BuraCity_Gym_EventScript_Plaque_Text_0:
# 251 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Bura City Pokémon Gym\p"
	.string "Maria's certified Trainers:\n"
	.string "{PLAYER}$"

BuraCity_Gym_EventScript_Plaque_Text_1:
# 253 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Bura City Pokémon Gym\p"
	.string "Maria's certified Trainers:\n"
	.string "None yet.$"

BuraCity_Gym_Text_Defeat::
# 257 "data/maps/BuraCity_Gym/scripts.pory"
	.string "My poor kitties! Let's call it a draw and\n"
	.string "go for noodles?$"

BuraCity_Gym_Text_Post::
# 261 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria: Win some, lose some. That's what I\n"
	.string "always say at the tables!$"

BuraCity_Gym_Text_SiewLingIntro::
# 265 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Shoes off before you climb! Actually,\n"
	.string "never mind. Battle first!$"

BuraCity_Gym_Text_SiewLingDefeat::
# 269 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Aiyoh, so fierce! Here, you've earned it.$"

BuraCity_Gym_Text_RohaniIntro::
# 273 "data/maps/BuraCity_Gym/scripts.pory"
	.string "My cats have just had lunch. They're\n"
	.string "full of energy!$"

BuraCity_Gym_Text_RohaniDefeat::
# 277 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Full of sleep, more like.$"

BuraCity_Gym_Text_DeviIntro::
# 281 "data/maps/BuraCity_Gym/scripts.pory"
	.string "You're heading for the tunnel? Not\n"
	.string "before you've met my two!$"

BuraCity_Gym_Text_DeviDefeat::
# 285 "data/maps/BuraCity_Gym/scripts.pory"
	.string "They only wanted a cuddle anyway.$"

BuraCity_Gym_Text_GeokLanIntro::
# 289 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Out of the tunnel and straight into a\n"
	.string "battle. Surprise!$"

BuraCity_Gym_Text_GeokLanDefeat::
# 293 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Wah, you didn't even blink!$"

BuraCity_Gym_Text_FarahIntro::
# 297 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Looking for the gachapon? You'll need\n"
	.string "coins, and I've got one.$"

BuraCity_Gym_Text_FarahDefeat::
# 301 "data/maps/BuraCity_Gym/scripts.pory"
	.string "My big softie! All right, a coin's a coin.$"

BuraCity_Gym_Text_MeenaIntro::
# 305 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Maria's up these stairs, but nobody\n"
	.string "gets past my kittens!$"

BuraCity_Gym_Text_MeenaDefeat::
# 309 "data/maps/BuraCity_Gym/scripts.pory"
	.string "Oh, they let you past. Traitors.$"
