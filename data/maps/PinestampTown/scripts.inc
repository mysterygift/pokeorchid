PinestampTown_MapScripts::
# 2 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_VISITED_PINESTAMP_TOWN
# 4 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckMarket
# 5 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_GARDENER
# 6 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 7 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GARDENER
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD:
# 12 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 13 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpMarket
	return


PinestampTown_EventScript_CheckMarket::
# 20 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 21 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
# 22 "data/maps/PinestampTown/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 23 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq PinestampTown_EventScript_CheckMarket_2
# 23 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_SAT
	goto_if_eq PinestampTown_EventScript_CheckMarket_2
PinestampTown_EventScript_CheckMarket_1:
	return

PinestampTown_EventScript_CheckMarket_2:
# 24 "data/maps/PinestampTown/scripts.pory"
	gettime
# 25 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 6
	goto_if_ge PinestampTown_EventScript_CheckMarket_7
	goto PinestampTown_EventScript_CheckMarket_1

PinestampTown_EventScript_CheckMarket_6:
# 26 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 27 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
	goto PinestampTown_EventScript_CheckMarket_1

PinestampTown_EventScript_CheckMarket_7:
# 25 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 20
	goto_if_lt PinestampTown_EventScript_CheckMarket_6
	goto PinestampTown_EventScript_CheckMarket_1


PinestampTown_EventScript_TownSign::
# 34 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


PinestampTown_EventScript_Npc1::
# 38 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc2::
# 42 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc3::
# 46 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Gardener::
# 51 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Gardener_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Greengrocer::
# 57 "data/maps/PinestampTown/scripts.pory"
	lock
# 58 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 59 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_0
# 60 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 61 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Greengrocer_2
# 65 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_GREENGROCER
# 66 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 67 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetStake
# 68 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampTown_EventScript_Greengrocer_5
# 71 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_2
PinestampTown_EventScript_Greengrocer_4:
# 73 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 74 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_GREENGROCER
# 75 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 76 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Greengrocer_10
# 83 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Greengrocer_11
PinestampTown_EventScript_Greengrocer_8:
# 88 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_5
# 89 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_2:
# 62 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_5:
# 69 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_1
	goto PinestampTown_EventScript_Greengrocer_4

PinestampTown_EventScript_Greengrocer_10:
# 77 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 78 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Greengrocer_12
# 81 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Greengrocer_8

PinestampTown_EventScript_Greengrocer_11:
# 84 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 85 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_4
# 86 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SeedShop
	goto PinestampTown_EventScript_Greengrocer_8

PinestampTown_EventScript_Greengrocer_12:
# 79 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_3
	goto PinestampTown_EventScript_Greengrocer_8


PinestampTown_EventScript_Baker::
# 95 "data/maps/PinestampTown/scripts.pory"
	lock
# 96 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 97 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 98 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Baker_2
# 110 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BAKER
# 111 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 112 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 113 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 114 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_PERK_TOAST
# 115 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckTreat
# 116 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Baker_5
PinestampTown_EventScript_Baker_4:
# 121 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 122 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 123 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 124 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Baker_13
# 125 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Baker_14
# 126 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_5
PinestampTown_EventScript_Baker_11:
# 128 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 129 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 130 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 131 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 132 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Baker_18
# 135 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Baker_19
PinestampTown_EventScript_Baker_16:
# 144 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 145 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_2:
# 99 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_Baker_8
# 102 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_1
PinestampTown_EventScript_Baker_7:
# 104 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 105 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
# 106 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 107 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_5:
# 117 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_3
# 118 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ITEM_KAYA_TOAST
# 119 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TakeTreat
	goto PinestampTown_EventScript_Baker_4

PinestampTown_EventScript_Baker_8:
# 100 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_7

PinestampTown_EventScript_Baker_13:
# 124 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_14:
# 125 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_4
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_18:
# 133 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 134 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
	goto PinestampTown_EventScript_Baker_16

PinestampTown_EventScript_Baker_19:
# 136 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_BAKER
# 137 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 138 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Baker_20
# 141 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Baker_16

PinestampTown_EventScript_Baker_20:
# 139 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_6
	goto PinestampTown_EventScript_Baker_16


	.align 2
# 149 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_Baker:
# 150 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_LOAF
# 151 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_KAYA_TOAST
	.2byte ITEM_NONE

PinestampTown_EventScript_HoneySeller::
# 156 "data/maps/PinestampTown/scripts.pory"
	lock
# 157 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 158 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 159 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_HoneySeller_2
# 171 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BEEKEEPER
# 172 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 173 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 174 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 175 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 176 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 177 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 178 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_HoneySeller_6
# 179 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_HoneySeller_7
# 180 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_4
PinestampTown_EventScript_HoneySeller_4:
# 182 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 183 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 184 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 185 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 186 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_HoneySeller_15
# 189 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_HoneySeller_16
PinestampTown_EventScript_HoneySeller_13:
# 198 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
# 199 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_2:
# 160 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_HoneySeller_10
# 166 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_2
PinestampTown_EventScript_HoneySeller_9:
# 168 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_6:
# 178 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_0
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_7:
# 179 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_3
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_10:
# 161 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_0
# 162 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 163 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
# 164 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
	goto PinestampTown_EventScript_HoneySeller_9

PinestampTown_EventScript_HoneySeller_15:
# 187 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 188 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
	goto PinestampTown_EventScript_HoneySeller_13

PinestampTown_EventScript_HoneySeller_16:
# 190 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_HONEY
# 191 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 192 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_HoneySeller_17
# 195 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_HoneySeller_13

PinestampTown_EventScript_HoneySeller_17:
# 193 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_5
	goto PinestampTown_EventScript_HoneySeller_13


	.align 2
# 203 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_HoneySeller:
# 204 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_JAM
# 205 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_HONEY
	.2byte ITEM_NONE

PinestampTown_EventScript_Florist::
# 209 "data/maps/PinestampTown/scripts.pory"
	lock
# 210 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 211 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_0
# 212 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 213 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_Florist_2
PinestampTown_EventScript_Florist_1:
# 234 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Florist_2:
# 214 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_1
# 215 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 216 "data/maps/PinestampTown/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampTown_EventScript_Florist_Text_2, PinestampTown_EventScript_Florist_Text_3, PinestampTown_EventScript_Florist_Text_4
# 217 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 218 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Florist_6
# 223 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Florist_7
PinestampTown_EventScript_Florist_4:
# 232 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_7
	goto PinestampTown_EventScript_Florist_1

PinestampTown_EventScript_Florist_6:
# 219 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SHOP_FLORIST
# 220 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 221 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_5
# 222 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_FurnitureShop
	goto PinestampTown_EventScript_Florist_4

PinestampTown_EventScript_Florist_7:
# 224 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_FLORIST
# 225 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 226 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Florist_8
# 229 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Florist_4

PinestampTown_EventScript_Florist_8:
# 227 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_6
	goto PinestampTown_EventScript_Florist_4


PinestampTown_EventScript_SatayGriller::
# 239 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SatayGriller_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_CoconutSeller::
# 243 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CoconutSeller_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_KuehSeller::
# 247 "data/maps/PinestampTown/scripts.pory"
	lock
# 248 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 249 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_0
# 250 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 251 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_KuehSeller_2
PinestampTown_EventScript_KuehSeller_1:
# 267 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_KuehSeller_2:
# 252 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_KUEH
# 253 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 254 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_KuehSeller_Text_1
# 255 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 256 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_SELL
	goto_if_eq PinestampTown_EventScript_KuehSeller_5
PinestampTown_EventScript_KuehSeller_4:
# 265 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_3
	goto PinestampTown_EventScript_KuehSeller_1

PinestampTown_EventScript_KuehSeller_5:
# 257 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_KUEH
# 258 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 259 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_KuehSeller_7
# 262 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_KuehSeller_4

PinestampTown_EventScript_KuehSeller_7:
# 260 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_2
	goto PinestampTown_EventScript_KuehSeller_4


PinestampTown_EventScript_ShavedIceSeller::
# 272 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShavedIceSeller_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Shopper1::
# 276 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Shopper2::
# 280 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Shopper3::
# 284 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_SurplusMat::
# 289 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_SurplusMat_2
PinestampTown_EventScript_SurplusMat_1:
	end

PinestampTown_EventScript_SurplusMat_2:
# 290 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SurplusMat_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_SurplusMat_1


PinestampTown_EventScript_PackedStall::
# 297 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_PackedStall_2
PinestampTown_EventScript_PackedStall_1:
	end

PinestampTown_EventScript_PackedStall_2:
# 298 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_PackedStall_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_PackedStall_1


PinestampTown_EventScript_SetUpMarket::
# 305 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 9, 0x300, TRUE
# 306 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 9, 0x301, TRUE
# 307 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 9, 0x302, TRUE
# 308 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 10, 0x308, TRUE
# 309 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 10, 0x309, TRUE
# 310 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 10, 0x30A, TRUE
# 311 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 14, 0x2A0, FALSE
# 312 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 14, 0x2A1, FALSE
# 313 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 14, 0x2A2, FALSE
# 314 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 14, 0x330, FALSE
# 315 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 14, 0x331, FALSE
# 316 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 14, 0x332, FALSE
# 317 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 14, 0x310, FALSE
# 318 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 14, 0x311, FALSE
# 319 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 14, 0x312, FALSE
# 320 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 14, 0x350, FALSE
# 321 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 14, 0x351, FALSE
# 322 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 14, 0x352, FALSE
# 323 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 15, 0x2A8, TRUE
# 324 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 15, 0x2A9, TRUE
# 325 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 15, 0x2AA, TRUE
# 326 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 15, 0x338, TRUE
# 327 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 15, 0x339, TRUE
# 328 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 15, 0x33A, TRUE
# 329 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 15, 0x318, TRUE
# 330 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 15, 0x319, TRUE
# 331 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 15, 0x31A, TRUE
# 332 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 15, 0x358, TRUE
# 333 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 15, 0x359, TRUE
# 334 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 15, 0x35A, TRUE
# 335 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 16, 0x2B0, TRUE
# 336 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 16, 0x2B1, FALSE
# 337 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 16, 0x2B2, TRUE
# 338 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 16, 0x340, TRUE
# 339 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 16, 0x341, FALSE
# 340 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 16, 0x342, TRUE
# 341 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 16, 0x320, TRUE
# 342 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 16, 0x321, FALSE
# 343 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 16, 0x322, TRUE
# 344 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 16, 0x360, TRUE
# 345 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 16, 0x361, FALSE
# 346 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 16, 0x362, TRUE
# 347 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 17, 0x2B8, TRUE
# 348 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 17, 0x2B9, TRUE
# 349 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 17, 0x2BA, TRUE
# 350 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 17, 0x348, TRUE
# 351 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 17, 0x349, TRUE
# 352 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 17, 0x34A, TRUE
# 353 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 17, 0x328, TRUE
# 354 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 17, 0x329, TRUE
# 355 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 17, 0x32A, TRUE
# 356 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 17, 0x368, TRUE
# 357 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 17, 0x369, TRUE
# 358 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 17, 0x36A, TRUE
# 359 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 21, 0x2C0, FALSE
# 360 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 21, 0x2C1, FALSE
# 361 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 21, 0x2C2, FALSE
# 362 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 21, 0x2E0, FALSE
# 363 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 21, 0x2E1, FALSE
# 364 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 21, 0x2E2, FALSE
# 365 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 22, 0x2C8, TRUE
# 366 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 22, 0x2C9, TRUE
# 367 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 22, 0x2CA, TRUE
# 368 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 22, 0x296, FALSE
# 369 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 22, 0x297, FALSE
# 370 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 22, 0x2E6, FALSE
# 371 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 22, 0x2E7, FALSE
# 372 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 22, 0x2E8, TRUE
# 373 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 22, 0x2E9, TRUE
# 374 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 22, 0x2EA, TRUE
# 375 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 23, 0x2D0, TRUE
# 376 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 23, 0x2D1, FALSE
# 377 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 23, 0x2D2, TRUE
# 378 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 23, 0x29E, FALSE
# 379 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 23, 0x29F, FALSE
# 380 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 23, 0x2EE, FALSE
# 381 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 23, 0x2EF, FALSE
# 382 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 23, 0x2F0, TRUE
# 383 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 23, 0x2F1, FALSE
# 384 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 23, 0x2F2, TRUE
# 385 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 24, 0x2D8, TRUE
# 386 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 24, 0x2D9, TRUE
# 387 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 24, 0x2DA, TRUE
# 388 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 24, 0x2A6, TRUE
# 389 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 24, 0x2A7, TRUE
# 390 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 24, 0x2F6, TRUE
# 391 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 24, 0x2F7, TRUE
# 392 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 24, 0x2F8, TRUE
# 393 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 24, 0x2F9, TRUE
# 394 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 24, 0x2FA, TRUE
	return


PinestampTown_EventScript_TownSign_Text_0:
# 34 "data/maps/PinestampTown/scripts.pory"
	.string "Pinestamp Town\n"
	.string "“A quiet town among the pines.”$"

PinestampTown_EventScript_Npc1_Text_0:
# 38 "data/maps/PinestampTown/scripts.pory"
	.string "The pine trees keep Pinestamp cool,\n"
	.string "even in the dry season.$"

PinestampTown_EventScript_Npc2_Text_0:
# 42 "data/maps/PinestampTown/scripts.pory"
	.string "Bug Pokémon love pine sap. Check the\n"
	.string "trees around town for a surprise!$"

PinestampTown_EventScript_Npc3_Text_0:
# 46 "data/maps/PinestampTown/scripts.pory"
	.string "Most Trainers pass straight through on\n"
	.string "their way somewhere else. Stop and\l"
	.string "smell the pines, I say.$"

PinestampTown_EventScript_Gardener_Text_0:
# 51 "data/maps/PinestampTown/scripts.pory"
	.string "Look at these poor flowers. What they\n"
	.string "need is a bit of mulch, but nobody in\l"
	.string "Pinestamp sells any!\p"
	.string "I've heard there's someone selling it\n"
	.string "over near Changu City. I bet it'd do\l"
	.string "wonders for your crops, too.$"

PinestampTown_EventScript_Greengrocer_Text_0:
# 59 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Everything\n"
	.string "on this stall grew right here in\l"
	.string "Pinestamp.$"

PinestampTown_EventScript_Greengrocer_Text_1:
# 69 "data/maps/PinestampTown/scripts.pory"
	.string "You've got a bed at the allotments,\n"
	.string "haven't you? What can I do for you?$"

PinestampTown_EventScript_Greengrocer_Text_2:
# 71 "data/maps/PinestampTown/scripts.pory"
	.string "Good to see you, partner! What'll it be?$"

PinestampTown_EventScript_Greengrocer_Text_3:
# 79 "data/maps/PinestampTown/scripts.pory"
	.string "I'll take nearly anything you can grow,\n"
	.string "and veg boxes too. But your farm\l"
	.string "store's got nothing for me today.$"

PinestampTown_EventScript_Greengrocer_Text_4:
# 85 "data/maps/PinestampTown/scripts.pory"
	.string "I sell them in packs of six. Which would\n"
	.string "you like?$"

PinestampTown_EventScript_Greengrocer_Text_5:
# 88 "data/maps/PinestampTown/scripts.pory"
	.string "See you next market day!$"

PinestampTown_EventScript_Baker_Text_0:
# 100 "data/maps/PinestampTown/scripts.pory"
	.string "Bread, still warm! I've been baking since\n"
	.string "four this morning.$"

PinestampTown_EventScript_Baker_Text_1:
# 102 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Bakery! The\n"
	.string "ovens came at last, so it's fresh bread\l"
	.string "every day now.$"

PinestampTown_EventScript_Baker_Text_2:
# 106 "data/maps/PinestampTown/scripts.pory"
	.string "Mind the crumbs!$"

PinestampTown_EventScript_Baker_Text_3:
# 117 "data/maps/PinestampTown/scripts.pory"
	.string "There you are! I kept some toast back\n"
	.string "for you.$"

PinestampTown_EventScript_Baker_Text_4:
# 125 "data/maps/PinestampTown/scripts.pory"
	.string "Two new ovens, and I've already run out\n"
	.string "of flour. If you ever grow wheat or\l"
	.string "pumpkins, keep some for me.$"

PinestampTown_EventScript_Baker_Text_5:
# 126 "data/maps/PinestampTown/scripts.pory"
	.string "I've got the bread and I've got the\n"
	.string "customers. What I haven't got is enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Baker_Text_6:
# 139 "data/maps/PinestampTown/scripts.pory"
	.string "Wheat, flour, pumpkins, or anything\n"
	.string "you've baked yourself. Bring them to me!\l"
	.string "I pay better than the greengrocer.$"

PinestampTown_EventScript_HoneySeller_Text_0:
# 161 "data/maps/PinestampTown/scripts.pory"
	.string "The jam is my own recipe, dear. The\n"
	.string "honey is all Combee's work.$"

PinestampTown_EventScript_HoneySeller_Text_1:
# 164 "data/maps/PinestampTown/scripts.pory"
	.string "Take care, dear.$"

PinestampTown_EventScript_HoneySeller_Text_2:
# 166 "data/maps/PinestampTown/scripts.pory"
	.string "My Combee like to stretch their wings\n"
	.string "on the green. Come and see my stall on\l"
	.string "market day, dear.$"

PinestampTown_EventScript_HoneySeller_Text_3:
# 179 "data/maps/PinestampTown/scripts.pory"
	.string "Combee know every flower in town, dear.\n"
	.string "They speak very highly of your beds.$"

PinestampTown_EventScript_HoneySeller_Text_4:
# 180 "data/maps/PinestampTown/scripts.pory"
	.string "All day with honey, and do you know what\n"
	.string "I want for my tea? A good sharp pickle.$"

PinestampTown_EventScript_HoneySeller_Text_5:
# 193 "data/maps/PinestampTown/scripts.pory"
	.string "I need strawberries, dear, or jam if\n"
	.string "you've made some. And I'm very fond of\l"
	.string "pickles.$"

PinestampTown_EventScript_Florist_Text_0:
# 211 "data/maps/PinestampTown/scripts.pory"
	.string "I pick them before sunrise, while\n"
	.string "they're still cool. That way they last\l"
	.string "all week.$"

PinestampTown_EventScript_Florist_Text_1:
# 214 "data/maps/PinestampTown/scripts.pory"
	.string "I've got plants in pots today, too. They\n"
	.string "like it indoors. What'll it be?$"

PinestampTown_EventScript_Florist_Text_2:
# 216 "data/maps/PinestampTown/scripts.pory"
	.string "Buy plants$"

PinestampTown_EventScript_Florist_Text_3:
# 216 "data/maps/PinestampTown/scripts.pory"
	.string "Sell produce$"

PinestampTown_EventScript_Florist_Text_4:
# 216 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing$"

PinestampTown_EventScript_Florist_Text_5:
# 221 "data/maps/PinestampTown/scripts.pory"
	.string "Pick one you'd like to wake up to!$"

PinestampTown_EventScript_Florist_Text_6:
# 227 "data/maps/PinestampTown/scripts.pory"
	.string "Do you grow wheat? I could use some\n"
	.string "straw, and I can never find enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Florist_Text_7:
# 232 "data/maps/PinestampTown/scripts.pory"
	.string "Thanks for stopping by!$"

PinestampTown_EventScript_SatayGriller_Text_0:
# 239 "data/maps/PinestampTown/scripts.pory"
	.string "The secret is in the peanut sauce. No, I\n"
	.string "won't tell you what it is!$"

PinestampTown_EventScript_CoconutSeller_Text_0:
# 243 "data/maps/PinestampTown/scripts.pory"
	.string "Fresh coconut! Fresh sugarcane juice!\n"
	.string "Nothing beats it in the dry season.$"

PinestampTown_EventScript_KuehSeller_Text_0:
# 249 "data/maps/PinestampTown/scripts.pory"
	.string "Kueh in every colour! It's my\n"
	.string "grandmother's recipe, so I'm not allowed\l"
	.string "to change a thing.$"

PinestampTown_EventScript_KuehSeller_Text_1:
# 254 "data/maps/PinestampTown/scripts.pory"
	.string "What can I do for you?$"

PinestampTown_EventScript_KuehSeller_Text_2:
# 260 "data/maps/PinestampTown/scripts.pory"
	.string "She was strict about the sweetcorn and\n"
	.string "the pumpkin, too. They have to be local.\l"
	.string "Do you grow any?$"

PinestampTown_EventScript_KuehSeller_Text_3:
# 265 "data/maps/PinestampTown/scripts.pory"
	.string "Grandmother says hello!$"

PinestampTown_EventScript_ShavedIceSeller_Text_0:
# 272 "data/maps/PinestampTown/scripts.pory"
	.string "Shaved ice! Eat it quickly. In this heat,\n"
	.string "it's a race!$"

PinestampTown_EventScript_Shopper1_Text_0:
# 276 "data/maps/PinestampTown/scripts.pory"
	.string "I came for the satay. Then I smelled the\n"
	.string "bread. Now I can't decide!$"

PinestampTown_EventScript_Shopper2_Text_0:
# 280 "data/maps/PinestampTown/scripts.pory"
	.string "I come up from Changu City every market\n"
	.string "day. You can't get jam like this at a\l"
	.string "Poké Mart.$"

PinestampTown_EventScript_Shopper3_Text_0:
# 284 "data/maps/PinestampTown/scripts.pory"
	.string "Wednesdays and Saturdays, six in the\n"
	.string "morning until eight at night. I haven't\l"
	.string "missed a market in years.$"

PinestampTown_EventScript_SurplusMat_Text_0:
# 290 "data/maps/PinestampTown/scripts.pory"
	.string "“Allotment surplus. Pay what you like.”\p"
	.string "Somebody's been and bought nearly all\n"
	.string "of it already.$"

PinestampTown_EventScript_PackedStall_Text_0:
# 298 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Market days: Wednesday and Saturday,\n"
	.string "6 AM to 8 PM”$"
