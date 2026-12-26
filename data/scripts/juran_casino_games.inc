Casino_EventScript_NotYet:
# 6 "data/scripts/juran_casino_games.pory"
	callnative JuranCasino_GetState
# 7 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_lt Casino_EventScript_NotYet_2
	return

Casino_EventScript_NotYet_2:
# 8 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_NotYet_Text_0
# 9 "data/scripts/juran_casino_games.pory"
	releaseall
	end


Casino_EventScript_CheckCoinCase:
# 16 "data/scripts/juran_casino_games.pory"
	checkitem ITEM_COIN_CASE
# 17 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Casino_EventScript_CheckCoinCase_2
	return

Casino_EventScript_CheckCoinCase_2:
# 18 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_CheckCoinCase_Text_0
# 19 "data/scripts/juran_casino_games.pory"
	releaseall
	end


Casino_EventScript_Blackjack::
# 28 "data/scripts/juran_casino_games.pory"
	lockall
# 29 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_NotYet
# 30 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_CheckCoinCase
# 31 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_Blackjack_Text_0, MSGBOX_YESNO
# 32 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, YES
	goto_if_eq Casino_EventScript_Blackjack_2
# 35 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_Blackjack_Text_1
Casino_EventScript_Blackjack_1:
# 37 "data/scripts/juran_casino_games.pory"
	releaseall
	end

Casino_EventScript_Blackjack_2:
# 33 "data/scripts/juran_casino_games.pory"
	special PlayBlackjack
	goto Casino_EventScript_Blackjack_1


Casino_EventScript_LiarsDice::
# 42 "data/scripts/juran_casino_games.pory"
	lockall
# 43 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_NotYet
# 44 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_CheckCoinCase
# 45 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_LiarsDice_Text_0, MSGBOX_YESNO
# 46 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, YES
	goto_if_eq Casino_EventScript_LiarsDice_2
# 49 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_LiarsDice_Text_1
Casino_EventScript_LiarsDice_1:
# 51 "data/scripts/juran_casino_games.pory"
	releaseall
	end

Casino_EventScript_LiarsDice_2:
# 47 "data/scripts/juran_casino_games.pory"
	special PlayLiarsDice
	goto Casino_EventScript_LiarsDice_1


Casino_EventScript_Mei::
# 57 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_Mei_Text_0, MSGBOX_NPC
	return


Casino_EventScript_Rex::
# 61 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_Rex_Text_0, MSGBOX_NPC
	return


Casino_EventScript_LuckyWheel::
# 65 "data/scripts/juran_casino_games.pory"
	lockall
# 66 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_NotYet
# 67 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_CheckCoinCase
# 68 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_LuckyWheel_Text_0, MSGBOX_YESNO
# 69 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, YES
	goto_if_eq Casino_EventScript_LuckyWheel_2
# 72 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_LuckyWheel_Text_1
Casino_EventScript_LuckyWheel_1:
# 74 "data/scripts/juran_casino_games.pory"
	releaseall
	end

Casino_EventScript_LuckyWheel_2:
# 70 "data/scripts/juran_casino_games.pory"
	special PlayLuckyWheel
	goto Casino_EventScript_LuckyWheel_1


Casino_EventScript_CoinClerk::
# 86 "data/scripts/juran_casino_games.pory"
	lock
# 87 "data/scripts/juran_casino_games.pory"
	faceplayer
# 88 "data/scripts/juran_casino_games.pory"
	checkitem ITEM_COIN_CASE
# 89 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Casino_EventScript_CoinClerk_2
# 94 "data/scripts/juran_casino_games.pory"
	message Casino_EventScript_CoinClerk_Text_1
# 95 "data/scripts/juran_casino_games.pory"
	waitmessage
# 96 "data/scripts/juran_casino_games.pory"
	showmoneybox 0, 0
# 97 "data/scripts/juran_casino_games.pory"
	showcoinsbox 0, 5
# 98 "data/scripts/juran_casino_games.pory"
	checkcoins VAR_0x800A
# 99 "data/scripts/juran_casino_games.pory"
	multichoicedefault 15, 0, MULTI_GAME_CORNER_COINS, 0, FALSE
# 100 "data/scripts/juran_casino_games.pory"
	switch VAR_RESULT
# 101 "data/scripts/juran_casino_games.pory"
	case 0, Casino_EventScript_CoinClerk_6
# 105 "data/scripts/juran_casino_games.pory"
	case 1, Casino_EventScript_CoinClerk_7
# 110 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_CoinClerk_Text_2
# 111 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_HideBoxes
# 112 "data/scripts/juran_casino_games.pory"
	release
	end

Casino_EventScript_CoinClerk_2:
# 90 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_CoinClerk_Text_0
# 91 "data/scripts/juran_casino_games.pory"
	release
	end

Casino_EventScript_CoinClerk_4:
# 116 "data/scripts/juran_casino_games.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 117 "data/scripts/juran_casino_games.pory"
	compare VAR_0x800A, MAX_COINS
	goto_if_gt Casino_EventScript_CoinClerk_10
# 119 "data/scripts/juran_casino_games.pory"
	compare VAR_0x8009, FALSE
	goto_if_eq Casino_EventScript_CoinClerk_11
# 122 "data/scripts/juran_casino_games.pory"
	addcoins VAR_0x8008
# 123 "data/scripts/juran_casino_games.pory"
	compare VAR_0x8008, 50
	goto_if_eq Casino_EventScript_CoinClerk_16
# 126 "data/scripts/juran_casino_games.pory"
	removemoney 10000
Casino_EventScript_CoinClerk_15:
# 128 "data/scripts/juran_casino_games.pory"
	updatemoneybox
# 129 "data/scripts/juran_casino_games.pory"
	updatecoinsbox
# 130 "data/scripts/juran_casino_games.pory"
	playse SE_SHOP
# 131 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_CoinClerk_Text_5
Casino_EventScript_CoinClerk_9:
# 133 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_HideBoxes
# 134 "data/scripts/juran_casino_games.pory"
	release
	end

Casino_EventScript_CoinClerk_6:
# 102 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x8008, 50
# 103 "data/scripts/juran_casino_games.pory"
	addvar VAR_0x800A, 50
# 104 "data/scripts/juran_casino_games.pory"
	checkmoney 1000
	goto Casino_EventScript_CoinClerk_4

Casino_EventScript_CoinClerk_7:
# 106 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x8008, 500
# 107 "data/scripts/juran_casino_games.pory"
	addvar VAR_0x800A, 500
# 108 "data/scripts/juran_casino_games.pory"
	checkmoney 10000
	goto Casino_EventScript_CoinClerk_4

Casino_EventScript_CoinClerk_10:
# 118 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_CoinClerk_Text_3
	goto Casino_EventScript_CoinClerk_9

Casino_EventScript_CoinClerk_11:
# 120 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_CoinClerk_Text_4
	goto Casino_EventScript_CoinClerk_9

Casino_EventScript_CoinClerk_16:
# 124 "data/scripts/juran_casino_games.pory"
	removemoney 1000
	goto Casino_EventScript_CoinClerk_15


Casino_EventScript_HideBoxes:
# 139 "data/scripts/juran_casino_games.pory"
	closemessage
# 140 "data/scripts/juran_casino_games.pory"
	hidemoneybox
# 141 "data/scripts/juran_casino_games.pory"
	hidecoinsbox
	return


Casino_EventScript_PrizeClerk::
# 149 "data/scripts/juran_casino_games.pory"
	lock
# 150 "data/scripts/juran_casino_games.pory"
	faceplayer
# 151 "data/scripts/juran_casino_games.pory"
	checkitem ITEM_COIN_CASE
# 152 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Casino_EventScript_PrizeClerk_2
# 157 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_PrizeClerk_Text_1
# 158 "data/scripts/juran_casino_games.pory"
	checkitem ITEM_HM01
# 159 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Casino_EventScript_PrizeClerk_5
Casino_EventScript_PrizeClerk_4:
# 168 "data/scripts/juran_casino_games.pory"
	setvar VAR_RESULT, 0
Casino_EventScript_PrizeClerk_8:
# 169 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne Casino_EventScript_PrizeClerk_9
# 209 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_PrizeClerk_Text_2
# 210 "data/scripts/juran_casino_games.pory"
	closemessage
# 211 "data/scripts/juran_casino_games.pory"
	hidecoinsbox
# 212 "data/scripts/juran_casino_games.pory"
	release
	end

Casino_EventScript_PrizeClerk_2:
# 153 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_PrizeClerk_Text_0
# 154 "data/scripts/juran_casino_games.pory"
	release
	end

Casino_EventScript_PrizeClerk_5:
# 160 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_AskForCut
# 161 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, 0
	goto_if_ne Casino_EventScript_PrizeClerk_11
	goto Casino_EventScript_PrizeClerk_4

Casino_EventScript_PrizeClerk_9:
# 170 "data/scripts/juran_casino_games.pory"
	message Casino_EventScript_PrizeClerk_Text_3
# 171 "data/scripts/juran_casino_games.pory"
	waitmessage
# 172 "data/scripts/juran_casino_games.pory"
	showcoinsbox 0, 0
# 173 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_4, SPECIES_MR_MIME
# 174 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_5, SPECIES_KLEFKI
# 175 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_6, SPECIES_MORPEKO
# 176 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_7, SPECIES_TOGEPI
# 177 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_8, SPECIES_MUNCHLAX
# 178 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_9, SPECIES_EEVEE
# 179 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_10, SPECIES_PORYGON
# 180 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_11, SPECIES_DREEPY
# 181 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_PrizeClerk_Text_12, MULTI_B_PRESSED
# 182 "data/scripts/juran_casino_games.pory"
	dynmultistack 10, 0, FALSE, 6, FALSE, SPECIES_MR_MIME, DYN_MULTICHOICE_CB_SHOW_PKMN
# 183 "data/scripts/juran_casino_games.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 184 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x8009, 25
# 185 "data/scripts/juran_casino_games.pory"
	switch VAR_0x8008
# 186 "data/scripts/juran_casino_games.pory"
	case SPECIES_MR_MIME, Casino_EventScript_PrizeClerk_15
# 187 "data/scripts/juran_casino_games.pory"
	case SPECIES_KLEFKI, Casino_EventScript_PrizeClerk_16
# 188 "data/scripts/juran_casino_games.pory"
	case SPECIES_MORPEKO, Casino_EventScript_PrizeClerk_17
# 189 "data/scripts/juran_casino_games.pory"
	case SPECIES_TOGEPI, Casino_EventScript_PrizeClerk_18
# 192 "data/scripts/juran_casino_games.pory"
	case SPECIES_MUNCHLAX, Casino_EventScript_PrizeClerk_19
# 195 "data/scripts/juran_casino_games.pory"
	case SPECIES_EEVEE, Casino_EventScript_PrizeClerk_20
# 198 "data/scripts/juran_casino_games.pory"
	case SPECIES_PORYGON, Casino_EventScript_PrizeClerk_21
# 199 "data/scripts/juran_casino_games.pory"
	case SPECIES_DREEPY, Casino_EventScript_PrizeClerk_22
# 202 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x8008, MULTI_B_PRESSED
Casino_EventScript_PrizeClerk_13:
# 204 "data/scripts/juran_casino_games.pory"
	compare VAR_0x8008, MULTI_B_PRESSED
	goto_if_ne Casino_EventScript_PrizeClerk_25
Casino_EventScript_PrizeClerk_24:
# 207 "data/scripts/juran_casino_games.pory"
	copyvar VAR_RESULT, VAR_0x8008
	goto Casino_EventScript_PrizeClerk_8

Casino_EventScript_PrizeClerk_11:
# 162 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_PrizeClerk_Text_2
# 163 "data/scripts/juran_casino_games.pory"
	closemessage
# 164 "data/scripts/juran_casino_games.pory"
	release
	end

Casino_EventScript_PrizeClerk_15:
# 186 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x800A, 1000
	goto Casino_EventScript_PrizeClerk_13

Casino_EventScript_PrizeClerk_16:
# 187 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x800A, 1500
	goto Casino_EventScript_PrizeClerk_13

Casino_EventScript_PrizeClerk_17:
# 188 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x800A, 2000
	goto Casino_EventScript_PrizeClerk_13

Casino_EventScript_PrizeClerk_18:
# 190 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x8009, 10
# 191 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x800A, 3000
	goto Casino_EventScript_PrizeClerk_13

Casino_EventScript_PrizeClerk_19:
# 193 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x8009, 20
# 194 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x800A, 4000
	goto Casino_EventScript_PrizeClerk_13

Casino_EventScript_PrizeClerk_20:
# 196 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x8009, 20
# 197 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x800A, 5000
	goto Casino_EventScript_PrizeClerk_13

Casino_EventScript_PrizeClerk_21:
# 198 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x800A, 6500
	goto Casino_EventScript_PrizeClerk_13

Casino_EventScript_PrizeClerk_22:
# 200 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x8009, 30
# 201 "data/scripts/juran_casino_games.pory"
	setvar VAR_0x800A, 9999
	goto Casino_EventScript_PrizeClerk_13

Casino_EventScript_PrizeClerk_25:
# 205 "data/scripts/juran_casino_games.pory"
	call Casino_EventScript_OfferPrize
	goto Casino_EventScript_PrizeClerk_24


Casino_EventScript_AskForCut:
# 221 "data/scripts/juran_casino_games.pory"
	message Casino_EventScript_AskForCut_Text_0
# 222 "data/scripts/juran_casino_games.pory"
	waitmessage
# 223 "data/scripts/juran_casino_games.pory"
	showcoinsbox 0, 0
# 224 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_AskForCut_Text_1, 0
# 225 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_AskForCut_Text_2, 1
# 226 "data/scripts/juran_casino_games.pory"
	dynmultipush Casino_EventScript_AskForCut_Text_3, MULTI_B_PRESSED
# 227 "data/scripts/juran_casino_games.pory"
	dynmultistack 10, 0, FALSE, 3, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 228 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, 1
	goto_if_ne Casino_EventScript_AskForCut_2
# 232 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_AskForCut_Text_4, MSGBOX_YESNO
# 233 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, YES
	goto_if_eq Casino_EventScript_AskForCut_5
Casino_EventScript_AskForCut_4:
# 249 "data/scripts/juran_casino_games.pory"
	hidecoinsbox
# 250 "data/scripts/juran_casino_games.pory"
	setvar VAR_RESULT, 1
	return

Casino_EventScript_AskForCut_2:
# 229 "data/scripts/juran_casino_games.pory"
	hidecoinsbox
	return

Casino_EventScript_AskForCut_5:
# 234 "data/scripts/juran_casino_games.pory"
	checkcoins VAR_RESULT
# 235 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, 1000
	goto_if_lt Casino_EventScript_AskForCut_7
# 238 "data/scripts/juran_casino_games.pory"
	giveitem ITEM_HM01
# 239 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Casino_EventScript_AskForCut_10
# 242 "data/scripts/juran_casino_games.pory"
	removecoins 1000
# 243 "data/scripts/juran_casino_games.pory"
	updatecoinsbox
# 244 "data/scripts/juran_casino_games.pory"
	playse SE_SHOP
# 245 "data/scripts/juran_casino_games.pory"
	waitse
	goto Casino_EventScript_AskForCut_4

Casino_EventScript_AskForCut_7:
# 236 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_AskForCut_Text_5
	goto Casino_EventScript_AskForCut_4

Casino_EventScript_AskForCut_10:
# 240 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_AskForCut_Text_6
	goto Casino_EventScript_AskForCut_4


Casino_EventScript_OfferPrize:
# 255 "data/scripts/juran_casino_games.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8008
# 256 "data/scripts/juran_casino_games.pory"
	buffernumberstring STR_VAR_2, VAR_0x8009
# 257 "data/scripts/juran_casino_games.pory"
	buffernumberstring STR_VAR_3, VAR_0x800A
# 258 "data/scripts/juran_casino_games.pory"
	showmonpic VAR_0x8008, 10, 3
# 259 "data/scripts/juran_casino_games.pory"
	playmoncry VAR_0x8008, CRY_MODE_NORMAL
# 260 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_OfferPrize_Text_0, MSGBOX_YESNO
# 261 "data/scripts/juran_casino_games.pory"
	hidemonpic
# 262 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, NO
	goto_if_eq Casino_EventScript_OfferPrize_2
# 265 "data/scripts/juran_casino_games.pory"
	checkcoins VAR_RESULT
# 266 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, VAR_0x800A
	goto_if_lt Casino_EventScript_OfferPrize_5
# 271 "data/scripts/juran_casino_games.pory"
	givemon VAR_0x8008, VAR_0x8009
# 272 "data/scripts/juran_casino_games.pory"
	copyvar VAR_0x800B, VAR_RESULT
# 273 "data/scripts/juran_casino_games.pory"
	compare VAR_0x800B, MON_CANT_GIVE
	goto_if_eq Casino_EventScript_OfferPrize_8
# 277 "data/scripts/juran_casino_games.pory"
	removecoins VAR_0x800A
# 278 "data/scripts/juran_casino_games.pory"
	updatecoinsbox
# 279 "data/scripts/juran_casino_games.pory"
	playse SE_SHOP
# 280 "data/scripts/juran_casino_games.pory"
	waitse
# 281 "data/scripts/juran_casino_games.pory"
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8008
# 282 "data/scripts/juran_casino_games.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8008
# 283 "data/scripts/juran_casino_games.pory"
	playfanfare MUS_OBTAIN_ITEM
# 284 "data/scripts/juran_casino_games.pory"
	message Casino_EventScript_OfferPrize_Text_1
# 285 "data/scripts/juran_casino_games.pory"
	waitmessage
# 286 "data/scripts/juran_casino_games.pory"
	waitfanfare
# 287 "data/scripts/juran_casino_games.pory"
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
# 288 "data/scripts/juran_casino_games.pory"
	closemessage
# 289 "data/scripts/juran_casino_games.pory"
	hidecoinsbox
# 290 "data/scripts/juran_casino_games.pory"
	compare VAR_0x800B, MON_GIVEN_TO_PARTY
	goto_if_eq Casino_EventScript_OfferPrize_11
# 297 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, YES
	goto_if_eq Casino_EventScript_OfferPrize_17
Casino_EventScript_OfferPrize_16:
# 300 "data/scripts/juran_casino_games.pory"
	call Common_EventScript_TransferredToPC
Casino_EventScript_OfferPrize_10:
	return

Casino_EventScript_OfferPrize_2:
	return

Casino_EventScript_OfferPrize_5:
# 267 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_AskForCut_Text_5
	return

Casino_EventScript_OfferPrize_8:
# 274 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_AskForCut_Text_6
	return

Casino_EventScript_OfferPrize_11:
# 291 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, YES
	goto_if_eq Casino_EventScript_OfferPrize_14
	goto Casino_EventScript_OfferPrize_10

Casino_EventScript_OfferPrize_14:
# 292 "data/scripts/juran_casino_games.pory"
	call Common_EventScript_GetGiftMonPartySlot
# 293 "data/scripts/juran_casino_games.pory"
	call Common_EventScript_NameReceivedPartyMon
# 294 "data/scripts/juran_casino_games.pory"
	lock
	goto Casino_EventScript_OfferPrize_10

Casino_EventScript_OfferPrize_17:
# 298 "data/scripts/juran_casino_games.pory"
	call Common_EventScript_NameReceivedBoxMon
	goto Casino_EventScript_OfferPrize_16


Casino_EventScript_SetOldMan::
# 309 "data/scripts/juran_casino_games.pory"
	setflag FLAG_TEMP_4
# 310 "data/scripts/juran_casino_games.pory"
	setvar VAR_TEMP_4, 0
# 311 "data/scripts/juran_casino_games.pory"
	goto_if_set FLAG_RECEIVED_COIN_CASE, Casino_EventScript_SetOldMan_2
# 314 "data/scripts/juran_casino_games.pory"
	callnative JuranCasino_GetState
# 315 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_lt Casino_EventScript_SetOldMan_5
# 318 "data/scripts/juran_casino_games.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 319 "data/scripts/juran_casino_games.pory"
	compare VAR_0x8005, 16
	goto_if_lt Casino_EventScript_SetOldMan_8
# 322 "data/scripts/juran_casino_games.pory"
	clearflag FLAG_TEMP_4
# 323 "data/scripts/juran_casino_games.pory"
	setvar VAR_TEMP_4, 1
# 324 "data/scripts/juran_casino_games.pory"
	compare VAR_0x8004, 8
	goto_if_lt Casino_EventScript_SetOldMan_11
# 327 "data/scripts/juran_casino_games.pory"
	compare VAR_0x8004, 13
	goto_if_eq Casino_EventScript_SetOldMan_12
# 330 "data/scripts/juran_casino_games.pory"
	setobjectxyperm LOCALID_JURAN_CASINO_OLD_MAN, 14, 11
Casino_EventScript_SetOldMan_10:
	return

Casino_EventScript_SetOldMan_2:
	return

Casino_EventScript_SetOldMan_5:
	return

Casino_EventScript_SetOldMan_8:
	return

Casino_EventScript_SetOldMan_11:
# 325 "data/scripts/juran_casino_games.pory"
	setobjectxyperm LOCALID_JURAN_CASINO_OLD_MAN, 10, 16
# 326 "data/scripts/juran_casino_games.pory"
	setobjectmovementtype LOCALID_JURAN_CASINO_OLD_MAN, MOVEMENT_TYPE_FACE_LEFT
	goto Casino_EventScript_SetOldMan_10

Casino_EventScript_SetOldMan_12:
# 328 "data/scripts/juran_casino_games.pory"
	setobjectxyperm LOCALID_JURAN_CASINO_OLD_MAN, 13, 11
	goto Casino_EventScript_SetOldMan_10


Casino_EventScript_OldManScene::
# 336 "data/scripts/juran_casino_games.pory"
	lockall
# 337 "data/scripts/juran_casino_games.pory"
	setvar VAR_TEMP_4, 0
# 338 "data/scripts/juran_casino_games.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 339 "data/scripts/juran_casino_games.pory"
	compare VAR_0x8004, 8
	goto_if_lt Casino_EventScript_OldManScene_2
# 348 "data/scripts/juran_casino_games.pory"
	applymovement LOCALID_JURAN_CASINO_OLD_MAN, Casino_Movement_OldManDown
Casino_EventScript_OldManScene_1:
# 350 "data/scripts/juran_casino_games.pory"
	waitmovement 0
# 351 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_OldManScene_Text_0
# 352 "data/scripts/juran_casino_games.pory"
	checkitem ITEM_COIN_CASE
# 353 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Casino_EventScript_OldManScene_6
# 362 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_OldManScene_Text_3
# 363 "data/scripts/juran_casino_games.pory"
	setflag FLAG_RECEIVED_COIN_CASE
Casino_EventScript_OldManScene_5:
# 365 "data/scripts/juran_casino_games.pory"
	closemessage
# 366 "data/scripts/juran_casino_games.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 367 "data/scripts/juran_casino_games.pory"
	switch VAR_0x8004
# 368 "data/scripts/juran_casino_games.pory"
	case 13, Casino_EventScript_OldManScene_15
# 369 "data/scripts/juran_casino_games.pory"
	case 14, Casino_EventScript_OldManScene_16
# 370 "data/scripts/juran_casino_games.pory"
	case 4, Casino_EventScript_OldManScene_17
# 371 "data/scripts/juran_casino_games.pory"
	applymovement LOCALID_JURAN_CASINO_OLD_MAN, Casino_Movement_OldManOutRight
Casino_EventScript_OldManScene_13:
# 373 "data/scripts/juran_casino_games.pory"
	waitmovement 0
# 374 "data/scripts/juran_casino_games.pory"
	playse SE_EXIT
# 375 "data/scripts/juran_casino_games.pory"
	removeobject LOCALID_JURAN_CASINO_OLD_MAN
# 376 "data/scripts/juran_casino_games.pory"
	delay 20
# 377 "data/scripts/juran_casino_games.pory"
	releaseall
	end

Casino_EventScript_OldManScene_2:
# 341 "data/scripts/juran_casino_games.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
# 342 "data/scripts/juran_casino_games.pory"
	switch VAR_0x8004
# 343 "data/scripts/juran_casino_games.pory"
	case 2, Casino_EventScript_OldManScene_10
# 344 "data/scripts/juran_casino_games.pory"
	case 3, Casino_EventScript_OldManScene_11
# 345 "data/scripts/juran_casino_games.pory"
	applymovement LOCALID_JURAN_CASINO_OLD_MAN, Casino_Movement_OldManLeft6
	goto Casino_EventScript_OldManScene_1

Casino_EventScript_OldManScene_6:
# 354 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_OldManScene_Text_1
# 355 "data/scripts/juran_casino_games.pory"
	giveitem ITEM_COIN_CASE
# 356 "data/scripts/juran_casino_games.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq Casino_EventScript_OldManScene_19
# 359 "data/scripts/juran_casino_games.pory"
	msgbox Casino_EventScript_OldManScene_Text_2
	goto Casino_EventScript_OldManScene_5

Casino_EventScript_OldManScene_10:
# 343 "data/scripts/juran_casino_games.pory"
	applymovement LOCALID_JURAN_CASINO_OLD_MAN, Casino_Movement_OldManLeft8
	goto Casino_EventScript_OldManScene_1

Casino_EventScript_OldManScene_11:
# 344 "data/scripts/juran_casino_games.pory"
	applymovement LOCALID_JURAN_CASINO_OLD_MAN, Casino_Movement_OldManLeft7
	goto Casino_EventScript_OldManScene_1

Casino_EventScript_OldManScene_15:
# 368 "data/scripts/juran_casino_games.pory"
	applymovement LOCALID_JURAN_CASINO_OLD_MAN, Casino_Movement_OldManOutRight
	goto Casino_EventScript_OldManScene_13

Casino_EventScript_OldManScene_16:
# 369 "data/scripts/juran_casino_games.pory"
	applymovement LOCALID_JURAN_CASINO_OLD_MAN, Casino_Movement_OldManOutLeft
	goto Casino_EventScript_OldManScene_13

Casino_EventScript_OldManScene_17:
# 370 "data/scripts/juran_casino_games.pory"
	applymovement LOCALID_JURAN_CASINO_OLD_MAN, Casino_Movement_OldManOutLeft
	goto Casino_EventScript_OldManScene_13

Casino_EventScript_OldManScene_19:
# 357 "data/scripts/juran_casino_games.pory"
	setflag FLAG_RECEIVED_COIN_CASE
	goto Casino_EventScript_OldManScene_5


# 381 "data/scripts/juran_casino_games.pory"
Casino_Movement_OldManDown:
# 382 "data/scripts/juran_casino_games.pory"
	walk_down
# 382 "data/scripts/juran_casino_games.pory"
	walk_down
# 382 "data/scripts/juran_casino_games.pory"
	walk_down
# 382 "data/scripts/juran_casino_games.pory"
	walk_down
# 382 "data/scripts/juran_casino_games.pory"
	walk_down
	step_end

# 385 "data/scripts/juran_casino_games.pory"
Casino_Movement_OldManLeft8:
# 386 "data/scripts/juran_casino_games.pory"
	walk_left
# 386 "data/scripts/juran_casino_games.pory"
	walk_left
# 386 "data/scripts/juran_casino_games.pory"
	walk_left
# 386 "data/scripts/juran_casino_games.pory"
	walk_left
# 386 "data/scripts/juran_casino_games.pory"
	walk_left
# 386 "data/scripts/juran_casino_games.pory"
	walk_left
# 386 "data/scripts/juran_casino_games.pory"
	walk_left
# 386 "data/scripts/juran_casino_games.pory"
	walk_left
# 387 "data/scripts/juran_casino_games.pory"
	walk_in_place_faster_down
	step_end

# 390 "data/scripts/juran_casino_games.pory"
Casino_Movement_OldManLeft7:
# 391 "data/scripts/juran_casino_games.pory"
	walk_left
# 391 "data/scripts/juran_casino_games.pory"
	walk_left
# 391 "data/scripts/juran_casino_games.pory"
	walk_left
# 391 "data/scripts/juran_casino_games.pory"
	walk_left
# 391 "data/scripts/juran_casino_games.pory"
	walk_left
# 391 "data/scripts/juran_casino_games.pory"
	walk_left
# 391 "data/scripts/juran_casino_games.pory"
	walk_left
# 392 "data/scripts/juran_casino_games.pory"
	walk_in_place_faster_down
	step_end

# 395 "data/scripts/juran_casino_games.pory"
Casino_Movement_OldManLeft6:
# 396 "data/scripts/juran_casino_games.pory"
	walk_left
# 396 "data/scripts/juran_casino_games.pory"
	walk_left
# 396 "data/scripts/juran_casino_games.pory"
	walk_left
# 396 "data/scripts/juran_casino_games.pory"
	walk_left
# 396 "data/scripts/juran_casino_games.pory"
	walk_left
# 396 "data/scripts/juran_casino_games.pory"
	walk_left
# 397 "data/scripts/juran_casino_games.pory"
	walk_in_place_faster_down
	step_end

# 401 "data/scripts/juran_casino_games.pory"
Casino_Movement_OldManOutRight:
# 402 "data/scripts/juran_casino_games.pory"
	walk_right
# 403 "data/scripts/juran_casino_games.pory"
	walk_down
	step_end

# 406 "data/scripts/juran_casino_games.pory"
Casino_Movement_OldManOutLeft:
# 407 "data/scripts/juran_casino_games.pory"
	walk_left
# 408 "data/scripts/juran_casino_games.pory"
	walk_down
	step_end

Casino_EventScript_NotYet_Text_0:
# 8 "data/scripts/juran_casino_games.pory"
	.string "The tables are all taken, by people who\n"
	.string "can't seem to lose.$"

Casino_EventScript_CheckCoinCase_Text_0:
# 18 "data/scripts/juran_casino_games.pory"
	.string "You can't play without a Coin Case.$"

Casino_EventScript_Blackjack_Text_0:
# 31 "data/scripts/juran_casino_games.pory"
	.string "Blackjack! Get nearer to 21 than I do,\n"
	.string "but not over it. Care to sit down?$"

Casino_EventScript_Blackjack_Text_1:
# 35 "data/scripts/juran_casino_games.pory"
	.string "The cards will be here when you are.$"

Casino_EventScript_LiarsDice_Text_0:
# 45 "data/scripts/juran_casino_games.pory"
	.string "Liar's dice! Shake your cup, say what\n"
	.string "you like, and don't get caught.\p"
	.string "The last one in takes the pot. Ready?$"

Casino_EventScript_LiarsDice_Text_1:
# 49 "data/scripts/juran_casino_games.pory"
	.string "An honest answer! You'd never have\n"
	.string "lasted.$"

Casino_EventScript_Mei_Text_0:
# 57 "data/scripts/juran_casino_games.pory"
	.string "Mei: I only say what I can nearly see. If\n"
	.string "I bid high, dear, believe me.$"

Casino_EventScript_Rex_Text_0:
# 61 "data/scripts/juran_casino_games.pory"
	.string "Rex: Me, bluff? Never! Well, hardly ever.\n"
	.string "All right, most of the time.$"

Casino_EventScript_LuckyWheel_Text_0:
# 68 "data/scripts/juran_casino_games.pory"
	.string "The lucky wheel! Up to six times your\n"
	.string "coins on one spin!\p"
	.string "Or a Voltorb, and nothing at all. Will you\n"
	.string "try it?$"

Casino_EventScript_LuckyWheel_Text_1:
# 72 "data/scripts/juran_casino_games.pory"
	.string "It isn't going anywhere. Well, round and\n"
	.string "round.$"

Casino_EventScript_CoinClerk_Text_0:
# 90 "data/scripts/juran_casino_games.pory"
	.string "Coins are sold at this window. But\n"
	.string "you've nothing to keep them in! You'll\l"
	.string "need a Coin Case.$"

Casino_EventScript_CoinClerk_Text_1:
# 94 "data/scripts/juran_casino_games.pory"
	.string "Coins are sold at this window. How many\n"
	.string "would you like?$"

Casino_EventScript_CoinClerk_Text_2:
# 110 "data/scripts/juran_casino_games.pory"
	.string "Another time, then. Good luck!$"

Casino_EventScript_CoinClerk_Text_3:
# 118 "data/scripts/juran_casino_games.pory"
	.string "Your Coin Case won't hold that many\n"
	.string "more!$"

Casino_EventScript_CoinClerk_Text_4:
# 120 "data/scripts/juran_casino_games.pory"
	.string "You haven't enough money for that\n"
	.string "many, I'm afraid.$"

Casino_EventScript_CoinClerk_Text_5:
# 131 "data/scripts/juran_casino_games.pory"
	.string "Here are your coins. Good luck!$"

Casino_EventScript_PrizeClerk_Text_0:
# 153 "data/scripts/juran_casino_games.pory"
	.string "Prizes are at this window, for anybody\n"
	.string "with the coins. Come back when you've a\l"
	.string "Coin Case.$"

Casino_EventScript_PrizeClerk_Text_1:
# 157 "data/scripts/juran_casino_games.pory"
	.string "Prizes are at this window! Every one of\n"
	.string "them has been well looked after, and is\l"
	.string "hoping for somebody to go home with.$"

Casino_EventScript_PrizeClerk_Text_2:
# 162 "data/scripts/juran_casino_games.pory"
	.string "Good luck on the floor!$"

Casino_EventScript_PrizeClerk_Text_3:
# 170 "data/scripts/juran_casino_games.pory"
	.string "Who would you like to meet?$"

Casino_EventScript_PrizeClerk_Text_4:
# 173 "data/scripts/juran_casino_games.pory"
	.string "Mr. Mime{CLEAR_TO 53}1,000$"

Casino_EventScript_PrizeClerk_Text_5:
# 174 "data/scripts/juran_casino_games.pory"
	.string "Klefki{CLEAR_TO 53}1,500$"

Casino_EventScript_PrizeClerk_Text_6:
# 175 "data/scripts/juran_casino_games.pory"
	.string "Morpeko{CLEAR_TO 53}2,000$"

Casino_EventScript_PrizeClerk_Text_7:
# 176 "data/scripts/juran_casino_games.pory"
	.string "Togepi{CLEAR_TO 53}3,000$"

Casino_EventScript_PrizeClerk_Text_8:
# 177 "data/scripts/juran_casino_games.pory"
	.string "Munchlax{CLEAR_TO 53}4,000$"

Casino_EventScript_PrizeClerk_Text_9:
# 178 "data/scripts/juran_casino_games.pory"
	.string "Eevee{CLEAR_TO 53}5,000$"

Casino_EventScript_PrizeClerk_Text_10:
# 179 "data/scripts/juran_casino_games.pory"
	.string "Porygon{CLEAR_TO 53}6,500$"

Casino_EventScript_PrizeClerk_Text_11:
# 180 "data/scripts/juran_casino_games.pory"
	.string "Dreepy{CLEAR_TO 53}9,999$"

Casino_EventScript_PrizeClerk_Text_12:
# 181 "data/scripts/juran_casino_games.pory"
	.string "Nobody today$"

Casino_EventScript_AskForCut_Text_0:
# 221 "data/scripts/juran_casino_games.pory"
	.string "What would you like?$"

Casino_EventScript_AskForCut_Text_1:
# 224 "data/scripts/juran_casino_games.pory"
	.string "A Pokémon$"

Casino_EventScript_AskForCut_Text_2:
# 225 "data/scripts/juran_casino_games.pory"
	.string "HM01 Cut{CLEAR_TO 53}1,000$"

Casino_EventScript_AskForCut_Text_3:
# 226 "data/scripts/juran_casino_games.pory"
	.string "Nothing today$"

Casino_EventScript_AskForCut_Text_4:
# 232 "data/scripts/juran_casino_games.pory"
	.string "HM01, Cut. It'll teach Cut as often as\n"
	.string "you like. That's 1,000 coins. Shall I\l"
	.string "fetch it?$"

Casino_EventScript_AskForCut_Text_5:
# 236 "data/scripts/juran_casino_games.pory"
	.string "You haven't enough coins for that one.\n"
	.string "Not yet!$"

Casino_EventScript_AskForCut_Text_6:
# 240 "data/scripts/juran_casino_games.pory"
	.string "You've no room for it, I'm afraid. It'll be\n"
	.string "here when you have.$"

Casino_EventScript_OfferPrize_Text_0:
# 260 "data/scripts/juran_casino_games.pory"
	.string "{STR_VAR_1}, at Level {STR_VAR_2}. That's\n{STR_VAR_3} coins. Shall I fetch it?$"

Casino_EventScript_OfferPrize_Text_1:
# 284 "data/scripts/juran_casino_games.pory"
	.string "{PLAYER} received {STR_VAR_1}!$"

Casino_EventScript_OldManScene_Text_0:
# 351 "data/scripts/juran_casino_games.pory"
	.string "Blast…can't believe I've lost it all.$"

Casino_EventScript_OldManScene_Text_1:
# 354 "data/scripts/juran_casino_games.pory"
	.string "I won't be needing this coin case\n"
	.string "anymore, here take it.$"

Casino_EventScript_OldManScene_Text_2:
# 359 "data/scripts/juran_casino_games.pory"
	.string "No room for it? Bah! Not even a giveaway\n"
	.string "goes right today.$"

Casino_EventScript_OldManScene_Text_3:
# 362 "data/scripts/juran_casino_games.pory"
	.string "You've got a coin case already? Then\n"
	.string "you'll be out here next. Hmph.$"
