PinestampTown_MapScripts::
# 2 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/PinestampTown/scripts.pory"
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
	goto_if_eq PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 10 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckTycoon
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GARDENER
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD:
# 13 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_2
PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 16 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpGrandTable
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 14 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpMarket
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1


PinestampTown_EventScript_CheckMarket::
# 22 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 23 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
# 24 "data/maps/PinestampTown/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 25 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq PinestampTown_EventScript_CheckMarket_2
# 25 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_SAT
	goto_if_eq PinestampTown_EventScript_CheckMarket_2
PinestampTown_EventScript_CheckMarket_1:
	return

PinestampTown_EventScript_CheckMarket_2:
# 26 "data/maps/PinestampTown/scripts.pory"
	gettime
# 27 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 6
	goto_if_ge PinestampTown_EventScript_CheckMarket_7
	goto PinestampTown_EventScript_CheckMarket_1

PinestampTown_EventScript_CheckMarket_6:
# 28 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 29 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
	goto PinestampTown_EventScript_CheckMarket_1

PinestampTown_EventScript_CheckMarket_7:
# 27 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 20
	goto_if_lt PinestampTown_EventScript_CheckMarket_6
	goto PinestampTown_EventScript_CheckMarket_1


PinestampTown_EventScript_TownSign::
# 36 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


PinestampTown_EventScript_Npc1::
# 40 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc2::
# 44 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc3::
# 48 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Gardener::
# 53 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Gardener_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Greengrocer::
# 59 "data/maps/PinestampTown/scripts.pory"
	lock
# 60 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 61 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 62 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Greengrocer_2
# 69 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Greengrocer_3
# 72 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_3
PinestampTown_EventScript_Greengrocer_1:
# 74 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 75 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Greengrocer_8
# 79 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_GREENGROCER
# 80 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 81 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetStake
# 82 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampTown_EventScript_Greengrocer_14
# 85 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_5
PinestampTown_EventScript_Greengrocer_13:
# 87 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 88 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_GREENGROCER
# 89 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 90 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Greengrocer_19
# 97 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Greengrocer_20
PinestampTown_EventScript_Greengrocer_17:
# 102 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_8
# 103 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_2:
# 63 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetOutsold
# 64 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Greengrocer_10
# 67 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_1
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_3:
# 70 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_2
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_8:
# 76 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_10:
# 65 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_0
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_14:
# 83 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_4
	goto PinestampTown_EventScript_Greengrocer_13

PinestampTown_EventScript_Greengrocer_19:
# 91 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 92 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Greengrocer_21
# 95 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Greengrocer_17

PinestampTown_EventScript_Greengrocer_20:
# 98 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 99 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_7
# 100 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SeedShop
	goto PinestampTown_EventScript_Greengrocer_17

PinestampTown_EventScript_Greengrocer_21:
# 93 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_6
	goto PinestampTown_EventScript_Greengrocer_17


PinestampTown_EventScript_Baker::
# 109 "data/maps/PinestampTown/scripts.pory"
	lock
# 110 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 111 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 112 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Baker_2
# 124 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BAKER
# 125 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 126 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 127 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 128 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 129 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_PERK_TOAST
# 130 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckTreat
# 131 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Baker_5
PinestampTown_EventScript_Baker_4:
# 136 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 137 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 138 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckGreeting
# 139 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 140 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_Baker_13
# 141 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_Baker_14
# 142 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Baker_15
# 143 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Baker_16
# 144 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_7
PinestampTown_EventScript_Baker_11:
# 146 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 147 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 148 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 149 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 150 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Baker_20
# 153 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Baker_21
PinestampTown_EventScript_Baker_18:
# 162 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 163 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_2:
# 113 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_Baker_8
# 116 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_1
PinestampTown_EventScript_Baker_7:
# 118 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 119 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
# 120 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 121 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_5:
# 132 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_3
# 133 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ITEM_KAYA_TOAST
# 134 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TakeTreat
	goto PinestampTown_EventScript_Baker_4

PinestampTown_EventScript_Baker_8:
# 114 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_7

PinestampTown_EventScript_Baker_13:
# 140 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_4
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_14:
# 141 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_5
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_15:
# 142 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_16:
# 143 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_6
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_20:
# 151 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 152 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
	goto PinestampTown_EventScript_Baker_18

PinestampTown_EventScript_Baker_21:
# 154 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_BAKER
# 155 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 156 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Baker_22
# 159 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Baker_18

PinestampTown_EventScript_Baker_22:
# 157 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_8
	goto PinestampTown_EventScript_Baker_18


PinestampTown_EventScript_CheckGreeting:
# 169 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 170 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_CheckGreeting_2
PinestampTown_EventScript_CheckGreeting_1:
# 173 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 174 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_CheckGreeting_6
PinestampTown_EventScript_CheckGreeting_4:
	return

PinestampTown_EventScript_CheckGreeting_2:
# 171 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 3
	goto PinestampTown_EventScript_CheckGreeting_1

PinestampTown_EventScript_CheckGreeting_5:
# 175 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 4
	goto PinestampTown_EventScript_CheckGreeting_4

PinestampTown_EventScript_CheckGreeting_6:
# 174 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_CheckGreeting_5
	goto PinestampTown_EventScript_CheckGreeting_4


	.align 2
# 180 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_Baker:
# 181 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_LOAF
# 182 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_KAYA_TOAST
	.2byte ITEM_NONE

PinestampTown_EventScript_HoneySeller::
# 187 "data/maps/PinestampTown/scripts.pory"
	lock
# 188 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 189 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 190 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_HoneySeller_2
# 202 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BEEKEEPER
# 203 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 204 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 205 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 206 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 207 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 208 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 209 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckGreeting
# 210 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 211 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_HoneySeller_6
# 212 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_HoneySeller_7
# 213 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_HoneySeller_8
# 214 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_HoneySeller_9
# 215 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_6
PinestampTown_EventScript_HoneySeller_4:
# 217 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 218 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 219 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 220 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 221 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_HoneySeller_17
# 224 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_HoneySeller_18
PinestampTown_EventScript_HoneySeller_15:
# 233 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
# 234 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_2:
# 191 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_HoneySeller_12
# 197 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_2
PinestampTown_EventScript_HoneySeller_11:
# 199 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_6:
# 211 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_3
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_7:
# 212 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_4
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_8:
# 213 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_0
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_9:
# 214 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_5
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_12:
# 192 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_0
# 193 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 194 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
# 195 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
	goto PinestampTown_EventScript_HoneySeller_11

PinestampTown_EventScript_HoneySeller_17:
# 222 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 223 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
	goto PinestampTown_EventScript_HoneySeller_15

PinestampTown_EventScript_HoneySeller_18:
# 225 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_HONEY
# 226 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 227 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_HoneySeller_19
# 230 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_HoneySeller_15

PinestampTown_EventScript_HoneySeller_19:
# 228 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_7
	goto PinestampTown_EventScript_HoneySeller_15


	.align 2
# 238 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_HoneySeller:
# 239 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_JAM
# 240 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_HONEY
	.2byte ITEM_NONE

PinestampTown_EventScript_Florist::
# 244 "data/maps/PinestampTown/scripts.pory"
	lock
# 245 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 246 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 247 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Florist_2
# 250 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_1
PinestampTown_EventScript_Florist_1:
# 252 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 253 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_Florist_6
PinestampTown_EventScript_Florist_5:
# 274 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Florist_2:
# 248 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_0
	goto PinestampTown_EventScript_Florist_1

PinestampTown_EventScript_Florist_6:
# 254 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_2
# 255 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 256 "data/maps/PinestampTown/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampTown_EventScript_Florist_Text_3, PinestampTown_EventScript_Florist_Text_4, PinestampTown_EventScript_Florist_Text_5
# 257 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 258 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Florist_10
# 263 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Florist_11
PinestampTown_EventScript_Florist_8:
# 272 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_8
	goto PinestampTown_EventScript_Florist_5

PinestampTown_EventScript_Florist_10:
# 259 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SHOP_FLORIST
# 260 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 261 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_6
# 262 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_FurnitureShop
	goto PinestampTown_EventScript_Florist_8

PinestampTown_EventScript_Florist_11:
# 264 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_FLORIST
# 265 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 266 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Florist_12
# 269 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Florist_8

PinestampTown_EventScript_Florist_12:
# 267 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_7
	goto PinestampTown_EventScript_Florist_8


PinestampTown_EventScript_SatayGriller::
# 279 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SatayGriller_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_CoconutSeller::
# 283 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CoconutSeller_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_KuehSeller::
# 287 "data/maps/PinestampTown/scripts.pory"
	lock
# 288 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 289 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 290 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_KuehSeller_2
# 293 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_1
PinestampTown_EventScript_KuehSeller_1:
# 295 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 296 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_KuehSeller_6
PinestampTown_EventScript_KuehSeller_5:
# 312 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_KuehSeller_2:
# 291 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_0
	goto PinestampTown_EventScript_KuehSeller_1

PinestampTown_EventScript_KuehSeller_6:
# 297 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_KUEH
# 298 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 299 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_KuehSeller_Text_2
# 300 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 301 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_SELL
	goto_if_eq PinestampTown_EventScript_KuehSeller_9
PinestampTown_EventScript_KuehSeller_8:
# 310 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_4
	goto PinestampTown_EventScript_KuehSeller_5

PinestampTown_EventScript_KuehSeller_9:
# 302 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_KUEH
# 303 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 304 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_KuehSeller_11
# 307 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_KuehSeller_8

PinestampTown_EventScript_KuehSeller_11:
# 305 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_3
	goto PinestampTown_EventScript_KuehSeller_8


PinestampTown_EventScript_ShavedIceSeller::
# 317 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShavedIceSeller_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Shopper1::
# 322 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Shopper1_2
# 331 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper1_2:
# 323 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 324 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Shopper1_5
# 327 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_1, MSGBOX_NPC
PinestampTown_EventScript_Shopper1_4:
	end

PinestampTown_EventScript_Shopper1_5:
# 325 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_0, MSGBOX_NPC
	goto PinestampTown_EventScript_Shopper1_4


PinestampTown_EventScript_Shopper2::
# 335 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Shopper2_2
# 344 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper2_2:
# 336 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 337 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Shopper2_5
# 340 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_1, MSGBOX_NPC
PinestampTown_EventScript_Shopper2_4:
	end

PinestampTown_EventScript_Shopper2_5:
# 338 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_0, MSGBOX_NPC
	goto PinestampTown_EventScript_Shopper2_4


PinestampTown_EventScript_Shopper3::
# 348 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_SurplusMat::
# 353 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_SurplusMat_2
PinestampTown_EventScript_SurplusMat_1:
	end

PinestampTown_EventScript_SurplusMat_2:
# 354 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SurplusMat_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_SurplusMat_1


PinestampTown_EventScript_PackedStall::
# 361 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_PackedStall_2
PinestampTown_EventScript_PackedStall_1:
	end

PinestampTown_EventScript_PackedStall_2:
# 362 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_PackedStall_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_PackedStall_1


PinestampTown_EventScript_CheckTycoon::
# 375 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_TYCOON
# 376 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE
# 377 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 378 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
# 379 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 380 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_CheckTycoon_2
# 383 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 384 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ComeToMarket
# 385 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 386 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_NONE
	goto_if_eq PinestampTown_EventScript_CheckTycoon_5
# 386 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OVER
	goto_if_eq PinestampTown_EventScript_CheckTycoon_5
# 390 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OFFER
	goto_if_eq PinestampTown_EventScript_CheckTycoon_10
# 397 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE
# 398 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 399 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_ne PinestampTown_EventScript_CheckTycoon_13
PinestampTown_EventScript_CheckTycoon_12:
# 403 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_GRIP_SHUT
	goto_if_ge PinestampTown_EventScript_CheckTycoon_19
PinestampTown_EventScript_CheckTycoon_18:
	return

PinestampTown_EventScript_CheckTycoon_2:
	return

PinestampTown_EventScript_CheckTycoon_5:
# 387 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
	return

PinestampTown_EventScript_CheckTycoon_10:
# 391 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_TYCOON
# 392 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_NONE
	goto_if_eq PinestampTown_EventScript_CheckTycoon_16
PinestampTown_EventScript_CheckTycoon_15:
	return

PinestampTown_EventScript_CheckTycoon_13:
# 400 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_1, 15, 17
# 401 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_2, 13, 17
	goto PinestampTown_EventScript_CheckTycoon_12

PinestampTown_EventScript_CheckTycoon_16:
# 393 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto PinestampTown_EventScript_CheckTycoon_15

PinestampTown_EventScript_CheckTycoon_19:
# 404 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
	goto PinestampTown_EventScript_CheckTycoon_18


PinestampTown_EventScript_SetUpGrandTable::
# 411 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_SetUpGrandTable_2
# 415 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 416 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_UNDERCUT
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_5
# 416 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_5
# 416 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_5
PinestampTown_EventScript_SetUpGrandTable_4:
	return

PinestampTown_EventScript_SetUpGrandTable_2:
# 412 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_OpenGrandTable
	return

PinestampTown_EventScript_SetUpGrandTable_5:
# 417 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_PackUpGrandTable
	goto PinestampTown_EventScript_SetUpGrandTable_4


PinestampTown_EventScript_OpenGrandTable:
# 423 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x370, FALSE
# 424 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x371, FALSE
# 425 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x372, FALSE
# 426 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x378, TRUE
# 427 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x379, TRUE
# 428 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x37A, TRUE
# 429 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x380, TRUE
# 430 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x381, FALSE
# 431 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x382, TRUE
# 432 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x388, TRUE
# 433 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x389, TRUE
# 434 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x38A, TRUE
	return


PinestampTown_EventScript_PackUpGrandTable:
# 439 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x3A0, FALSE
# 440 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x3A1, FALSE
# 441 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x3A2, FALSE
# 442 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x3A8, TRUE
# 443 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x3A9, TRUE
# 444 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x3AA, TRUE
# 445 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x3B0, TRUE
# 446 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x3B1, TRUE
# 447 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x3B2, TRUE
# 448 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x3B8, TRUE
# 449 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x3B9, TRUE
# 450 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x3BA, TRUE
	return


PinestampTown_EventScript_MeetTycoon::
# 456 "data/maps/PinestampTown/scripts.pory"
	lockall
# 457 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 0
# 458 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 459 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, Common_Movement_ExclamationMark
# 460 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 461 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 462 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8008, VAR_0x8009
# 463 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 25
PinestampTown_EventScript_MeetTycoon_2:
# 464 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, VAR_0x8008
	goto_if_lt PinestampTown_EventScript_MeetTycoon_3
PinestampTown_EventScript_MeetTycoon_6:
# 469 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, VAR_0x8008
	goto_if_gt PinestampTown_EventScript_MeetTycoon_7
# 474 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_2
# 475 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 476 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
# 477 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 478 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_3
# 479 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 480 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_MeetTycoon_3:
# 465 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_0
# 466 "data/maps/PinestampTown/scripts.pory"
	waitmovement LOCALID_PINESTAMP_TYCOON
# 467 "data/maps/PinestampTown/scripts.pory"
	addvar VAR_0x8009, 1
	goto PinestampTown_EventScript_MeetTycoon_2

PinestampTown_EventScript_MeetTycoon_7:
# 470 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_1
# 471 "data/maps/PinestampTown/scripts.pory"
	waitmovement LOCALID_PINESTAMP_TYCOON
# 472 "data/maps/PinestampTown/scripts.pory"
	subvar VAR_0x8009, 1
	goto PinestampTown_EventScript_MeetTycoon_6


PinestampTown_EventScript_TycoonOnGreen::
# 485 "data/maps/PinestampTown/scripts.pory"
	lock
# 486 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 487 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 0
# 488 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 489 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_EventScript_TycoonOnGreen_2
# 492 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
PinestampTown_EventScript_TycoonOnGreen_1:
# 494 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonOnGreen_2:
# 490 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonOnGreen_Text_0
	goto PinestampTown_EventScript_TycoonOnGreen_1


PinestampTown_EventScript_Offer:
# 500 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 501 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_NONE
	goto_if_eq PinestampTown_EventScript_Offer_2
# 508 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_4
# 509 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_5, MSGBOX_YESNO
PinestampTown_EventScript_Offer_1:
# 511 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_Offer_6
# 517 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
# 518 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 519 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 520 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 521 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Offer_Text_7
# 522 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 523 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 524 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_8
	return

PinestampTown_EventScript_Offer_2:
# 502 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_0
# 503 "data/maps/PinestampTown/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_GRAND_TABLE
# 504 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_1
# 505 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_2
# 506 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_3, MSGBOX_YESNO
	goto PinestampTown_EventScript_Offer_1

PinestampTown_EventScript_Offer_6:
# 512 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_REFUSED
# 513 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 514 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_6
	return


PinestampTown_EventScript_Tycoon::
# 530 "data/maps/PinestampTown/scripts.pory"
	lock
# 531 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 532 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 533 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Tycoon_2
PinestampTown_EventScript_Tycoon_1:
# 536 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8005
# 537 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_CONTRACT_SIGNED, PinestampTown_EventScript_Tycoon_6
# 539 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_CONTRACT_ENDED, PinestampTown_EventScript_Tycoon_7
# 542 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
PinestampTown_EventScript_Tycoon_4:
# 544 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Tycoon_2:
# 534 "data/maps/PinestampTown/scripts.pory"
	goto PinestampTown_EventScript_TycoonShowdown
	goto PinestampTown_EventScript_Tycoon_1

PinestampTown_EventScript_Tycoon_6:
# 538 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_TycoonPartner
	goto PinestampTown_EventScript_Tycoon_4

PinestampTown_EventScript_Tycoon_7:
# 540 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Tycoon_Text_0
	goto PinestampTown_EventScript_Tycoon_4


PinestampTown_EventScript_TycoonPartner:
# 549 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckContract
# 550 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_TycoonPartner_2
# 553 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_1
PinestampTown_EventScript_TycoonPartner_1:
# 555 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 556 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckNextStep
# 557 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_2, 0
# 558 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_FIND_OUT
	goto_if_eq PinestampTown_EventScript_TycoonPartner_6
PinestampTown_EventScript_TycoonPartner_5:
# 561 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_4, 2
# 562 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_5, 3
# 563 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 564 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 565 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_TycoonPartner_10
# 574 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_TycoonPartner_11
# 576 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_TycoonPartner_12
# 592 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_11
PinestampTown_EventScript_TycoonPartner_8:
	return

PinestampTown_EventScript_TycoonPartner_2:
# 551 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_0
	goto PinestampTown_EventScript_TycoonPartner_1

PinestampTown_EventScript_TycoonPartner_6:
# 559 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_3, 1
	goto PinestampTown_EventScript_TycoonPartner_5

PinestampTown_EventScript_TycoonPartner_10:
# 566 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_TYCOON
# 567 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 568 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_TycoonPartner_14
# 571 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
# 572 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_6
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_11:
# 575 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Ledger
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_12:
# 577 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_7, MSGBOX_YESNO
# 578 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_TycoonPartner_17
# 589 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_10
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_14:
# 569 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_5
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_17:
# 579 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_ENDED
# 580 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 581 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 582 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_SCRATCH
# 583 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 584 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_8
# 585 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 586 "data/maps/PinestampTown/scripts.pory"
	waitbuttonpress
# 587 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_9
	goto PinestampTown_EventScript_TycoonPartner_8


PinestampTown_EventScript_Ledger:
# 599 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_0
# 600 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_1
# 601 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_2
# 602 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_3
# 603 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_EVIDENCE_TOLD
# 604 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_FindEvidence
# 605 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_4
	return


PinestampTown_EventScript_TycoonShowdown::
# 611 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetOutsold
# 612 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_2
# 618 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_1
# 619 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_2, MSGBOX_YESNO
# 620 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_5
# 625 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 626 "data/maps/PinestampTown/scripts.pory"
	trainerbattle_no_intro TRAINER_GRAND_TABLE, PinestampTown_Text_TycoonDefeat
# 627 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_4
# 628 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_5
# 629 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 630 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_BeatTycoon
# 631 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 632 "data/maps/PinestampTown/scripts.pory"
	playse SE_TRUCK_MOVE
# 633 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_TYCOON_STALL
# 634 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_GRAND_TABLE_HAND
# 635 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 636 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x1, FALSE
# 637 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x1, FALSE
# 638 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x1, FALSE
# 639 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x1, FALSE
# 640 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x1, FALSE
# 641 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x1, FALSE
# 642 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x1, FALSE
# 643 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x1, FALSE
# 644 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x1, FALSE
# 645 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x1, FALSE
# 646 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x1, FALSE
# 647 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x1, FALSE
# 648 "data/maps/PinestampTown/scripts.pory"
	special DrawWholeMapView
# 649 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_HIDE_KUEH, PinestampTown_EventScript_TycoonShowdown_8
PinestampTown_EventScript_TycoonShowdown_7:
# 652 "data/maps/PinestampTown/scripts.pory"
	delay 60
# 653 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 654 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 655 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonShowdown_Text_6
# 656 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 657 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 658 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_7
# 659 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_CARD_KEY
# 660 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_11
PinestampTown_EventScript_TycoonShowdown_10:
# 663 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_2:
# 613 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 614 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_0
# 615 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_5:
# 621 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_3
# 622 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_8:
# 650 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_KUEH_SELLER
	goto PinestampTown_EventScript_TycoonShowdown_7

PinestampTown_EventScript_TycoonShowdown_11:
# 661 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_8
	goto PinestampTown_EventScript_TycoonShowdown_10


PinestampTown_EventScript_GrandTableHand::
# 672 "data/maps/PinestampTown/scripts.pory"
	lock
# 673 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 674 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 675 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_GrandTableHand_2
# 677 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_EventScript_GrandTableHand_3
# 680 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_2
PinestampTown_EventScript_GrandTableHand_1:
# 682 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_GrandTableHand_2:
# 676 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_0
	goto PinestampTown_EventScript_GrandTableHand_1

PinestampTown_EventScript_GrandTableHand_3:
# 678 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_1
	goto PinestampTown_EventScript_GrandTableHand_1


PinestampTown_EventScript_GrandTable::
# 688 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_GrandTable_2
# 692 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 693 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_UNDERCUT
	goto_if_eq PinestampTown_EventScript_GrandTable_5
# 693 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_GrandTable_5
# 693 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_GrandTable_5
PinestampTown_EventScript_GrandTable_4:
	end

PinestampTown_EventScript_GrandTable_2:
# 689 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTable_Text_0, MSGBOX_SIGN
	end

PinestampTown_EventScript_GrandTable_5:
# 694 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTable_Text_1, MSGBOX_SIGN
	goto PinestampTown_EventScript_GrandTable_4


PinestampTown_EventScript_KuehCart::
# 701 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_KuehCart_3
PinestampTown_EventScript_KuehCart_1:
	end

PinestampTown_EventScript_KuehCart_2:
# 702 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehCart_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_KuehCart_1

PinestampTown_EventScript_KuehCart_3:
# 701 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_HIDE_KUEH, PinestampTown_EventScript_KuehCart_2
	goto PinestampTown_EventScript_KuehCart_1


PinestampTown_EventScript_SetUpMarket::
# 711 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 9, 0x300, TRUE
# 712 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 9, 0x301, TRUE
# 713 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 9, 0x302, TRUE
# 714 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 10, 0x308, TRUE
# 715 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 10, 0x309, TRUE
# 716 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 10, 0x30A, TRUE
# 717 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 14, 0x2A0, FALSE
# 718 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 14, 0x2A1, FALSE
# 719 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 14, 0x2A2, FALSE
# 720 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 14, 0x330, FALSE
# 721 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 14, 0x331, FALSE
# 722 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 14, 0x332, FALSE
# 723 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 14, 0x310, FALSE
# 724 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 14, 0x311, FALSE
# 725 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 14, 0x312, FALSE
# 726 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 14, 0x350, FALSE
# 727 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 14, 0x351, FALSE
# 728 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 14, 0x352, FALSE
# 729 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 15, 0x2A8, TRUE
# 730 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 15, 0x2A9, TRUE
# 731 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 15, 0x2AA, TRUE
# 732 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 15, 0x338, TRUE
# 733 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 15, 0x339, TRUE
# 734 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 15, 0x33A, TRUE
# 735 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 15, 0x318, TRUE
# 736 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 15, 0x319, TRUE
# 737 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 15, 0x31A, TRUE
# 738 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 15, 0x358, TRUE
# 739 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 15, 0x359, TRUE
# 740 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 15, 0x35A, TRUE
# 741 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 16, 0x2B0, TRUE
# 742 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 16, 0x2B1, FALSE
# 743 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 16, 0x2B2, TRUE
# 744 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 16, 0x340, TRUE
# 745 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 16, 0x341, FALSE
# 746 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 16, 0x342, TRUE
# 747 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 16, 0x320, TRUE
# 748 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 16, 0x321, FALSE
# 749 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 16, 0x322, TRUE
# 750 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 16, 0x360, TRUE
# 751 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 16, 0x361, FALSE
# 752 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 16, 0x362, TRUE
# 753 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 17, 0x2B8, TRUE
# 754 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 17, 0x2B9, TRUE
# 755 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 17, 0x2BA, TRUE
# 756 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 17, 0x348, TRUE
# 757 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 17, 0x349, TRUE
# 758 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 17, 0x34A, TRUE
# 759 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 17, 0x328, TRUE
# 760 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 17, 0x329, TRUE
# 761 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 17, 0x32A, TRUE
# 762 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 17, 0x368, TRUE
# 763 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 17, 0x369, TRUE
# 764 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 17, 0x36A, TRUE
# 765 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 21, 0x2C0, FALSE
# 766 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 21, 0x2C1, FALSE
# 767 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 21, 0x2C2, FALSE
# 768 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 21, 0x2E0, FALSE
# 769 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 21, 0x2E1, FALSE
# 770 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 21, 0x2E2, FALSE
# 771 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 22, 0x2C8, TRUE
# 772 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 22, 0x2C9, TRUE
# 773 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 22, 0x2CA, TRUE
# 774 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 22, 0x296, FALSE
# 775 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 22, 0x297, FALSE
# 776 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 22, 0x2E6, FALSE
# 777 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 22, 0x2E7, FALSE
# 778 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 22, 0x2E8, TRUE
# 779 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 22, 0x2E9, TRUE
# 780 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 22, 0x2EA, TRUE
# 781 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 23, 0x2D0, TRUE
# 782 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 23, 0x2D1, FALSE
# 783 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 23, 0x2D2, TRUE
# 784 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 23, 0x29E, FALSE
# 785 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 23, 0x29F, FALSE
# 786 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 23, 0x2EE, FALSE
# 787 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 23, 0x2EF, FALSE
# 788 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 23, 0x2F0, TRUE
# 789 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 23, 0x2F1, FALSE
# 790 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 23, 0x2F2, TRUE
# 791 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 24, 0x2D8, TRUE
# 792 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 24, 0x2D9, TRUE
# 793 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 24, 0x2DA, TRUE
# 794 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 24, 0x2A6, TRUE
# 795 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 24, 0x2A7, TRUE
# 796 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 24, 0x2F6, TRUE
# 797 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 24, 0x2F7, TRUE
# 798 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 24, 0x2F8, TRUE
# 799 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 24, 0x2F9, TRUE
# 800 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 24, 0x2FA, TRUE
	return


# 465 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_0:
# 465 "data/maps/PinestampTown/scripts.pory"
	walk_right
	step_end

# 470 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_1:
# 470 "data/maps/PinestampTown/scripts.pory"
	walk_left
	step_end

# 474 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_2:
# 474 "data/maps/PinestampTown/scripts.pory"
	walk_up
	step_end

# 478 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_3:
# 478 "data/maps/PinestampTown/scripts.pory"
	walk_down
	step_end

PinestampTown_EventScript_TownSign_Text_0:
# 36 "data/maps/PinestampTown/scripts.pory"
	.string "Pinestamp Town\n"
	.string "“A quiet town among the pines.”$"

PinestampTown_EventScript_Npc1_Text_0:
# 40 "data/maps/PinestampTown/scripts.pory"
	.string "The pine trees keep Pinestamp cool,\n"
	.string "even in the dry season.$"

PinestampTown_EventScript_Npc2_Text_0:
# 44 "data/maps/PinestampTown/scripts.pory"
	.string "Bug Pokémon love pine sap. Check the\n"
	.string "trees around town for a surprise!$"

PinestampTown_EventScript_Npc3_Text_0:
# 48 "data/maps/PinestampTown/scripts.pory"
	.string "Most Trainers pass straight through on\n"
	.string "their way somewhere else. Stop and\l"
	.string "smell the pines, I say.$"

PinestampTown_EventScript_Gardener_Text_0:
# 53 "data/maps/PinestampTown/scripts.pory"
	.string "Look at these poor flowers. What they\n"
	.string "need is a bit of mulch, but nobody in\l"
	.string "Pinestamp sells any!\p"
	.string "I've heard there's someone selling it\n"
	.string "over near Changu City. I bet it'd do\l"
	.string "wonders for your crops, too.$"

PinestampTown_EventScript_Greengrocer_Text_0:
# 65 "data/maps/PinestampTown/scripts.pory"
	.string "We did it! One big stall, and not a thing\n"
	.string "left on his that anybody wants. Go and\l"
	.string "tell him so!$"

PinestampTown_EventScript_Greengrocer_Text_1:
# 67 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Co-op! Every\n"
	.string "stall on the green, all in it together.\p"
	.string "Sold today: {STR_VAR_1}\n"
	.string "Needed: {STR_VAR_2}$"

PinestampTown_EventScript_Greengrocer_Text_2:
# 70 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Anybody?\n"
	.string "They've all gone across the lane. He's\l"
	.string "asking half what I am.$"

PinestampTown_EventScript_Greengrocer_Text_3:
# 72 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Everything\n"
	.string "on this stall grew right here in\l"
	.string "Pinestamp.$"

PinestampTown_EventScript_Greengrocer_Text_4:
# 83 "data/maps/PinestampTown/scripts.pory"
	.string "You've got a bed at the allotments,\n"
	.string "haven't you? What can I do for you?$"

PinestampTown_EventScript_Greengrocer_Text_5:
# 85 "data/maps/PinestampTown/scripts.pory"
	.string "Good to see you, partner! What'll it be?$"

PinestampTown_EventScript_Greengrocer_Text_6:
# 93 "data/maps/PinestampTown/scripts.pory"
	.string "I'll take nearly anything you can grow,\n"
	.string "and veg boxes too. But your farm\l"
	.string "store's got nothing for me today.$"

PinestampTown_EventScript_Greengrocer_Text_7:
# 99 "data/maps/PinestampTown/scripts.pory"
	.string "I sell them in packs of six. Which would\n"
	.string "you like?$"

PinestampTown_EventScript_Greengrocer_Text_8:
# 102 "data/maps/PinestampTown/scripts.pory"
	.string "See you next market day!$"

PinestampTown_EventScript_Baker_Text_0:
# 114 "data/maps/PinestampTown/scripts.pory"
	.string "Bread, still warm! I've been baking since\n"
	.string "four this morning.$"

PinestampTown_EventScript_Baker_Text_1:
# 116 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Bakery! The\n"
	.string "ovens came at last, so it's fresh bread\l"
	.string "every day now.$"

PinestampTown_EventScript_Baker_Text_2:
# 120 "data/maps/PinestampTown/scripts.pory"
	.string "Mind the crumbs!$"

PinestampTown_EventScript_Baker_Text_3:
# 132 "data/maps/PinestampTown/scripts.pory"
	.string "There you are! I kept some toast back\n"
	.string "for you.$"

PinestampTown_EventScript_Baker_Text_4:
# 140 "data/maps/PinestampTown/scripts.pory"
	.string "He's made me an offer for the bakery.\n"
	.string "It's a lot of money. I said I'd think\l"
	.string "about it, and I haven't slept since.$"

PinestampTown_EventScript_Baker_Text_5:
# 141 "data/maps/PinestampTown/scripts.pory"
	.string "Co-op bread, still warm! I've never sold\n"
	.string "so much in one morning!$"

PinestampTown_EventScript_Baker_Text_6:
# 143 "data/maps/PinestampTown/scripts.pory"
	.string "Two new ovens, and I've already run out\n"
	.string "of flour. If you ever grow wheat or\l"
	.string "pumpkins, keep some for me.$"

PinestampTown_EventScript_Baker_Text_7:
# 144 "data/maps/PinestampTown/scripts.pory"
	.string "I've got the bread and I've got the\n"
	.string "customers. What I haven't got is enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Baker_Text_8:
# 157 "data/maps/PinestampTown/scripts.pory"
	.string "Wheat, flour, pumpkins, or anything\n"
	.string "you've baked yourself. Bring them to me!\l"
	.string "I pay better than the greengrocer.$"

PinestampTown_EventScript_HoneySeller_Text_0:
# 192 "data/maps/PinestampTown/scripts.pory"
	.string "The jam is my own recipe, dear. The\n"
	.string "honey is all Combee's work.$"

PinestampTown_EventScript_HoneySeller_Text_1:
# 195 "data/maps/PinestampTown/scripts.pory"
	.string "Take care, dear.$"

PinestampTown_EventScript_HoneySeller_Text_2:
# 197 "data/maps/PinestampTown/scripts.pory"
	.string "My Combee like to stretch their wings\n"
	.string "on the green. Come and see my stall on\l"
	.string "market day, dear.$"

PinestampTown_EventScript_HoneySeller_Text_3:
# 211 "data/maps/PinestampTown/scripts.pory"
	.string "He says my stall would look lovely in a\n"
	.string "museum, dear. Such nice manners. I\l"
	.string "nearly threw a jar at him.$"

PinestampTown_EventScript_HoneySeller_Text_4:
# 212 "data/maps/PinestampTown/scripts.pory"
	.string "It's all one stall today, dear! I've sold\n"
	.string "two loaves and a kueh, and I don't even\l"
	.string "bake.$"

PinestampTown_EventScript_HoneySeller_Text_5:
# 214 "data/maps/PinestampTown/scripts.pory"
	.string "Combee know every flower in town, dear.\n"
	.string "They speak very highly of your beds.$"

PinestampTown_EventScript_HoneySeller_Text_6:
# 215 "data/maps/PinestampTown/scripts.pory"
	.string "All day with honey, and do you know what\n"
	.string "I want for my tea? A good sharp pickle.$"

PinestampTown_EventScript_HoneySeller_Text_7:
# 228 "data/maps/PinestampTown/scripts.pory"
	.string "I need strawberries, dear, or jam if\n"
	.string "you've made some. And I'm very fond of\l"
	.string "pickles.$"

PinestampTown_EventScript_Florist_Text_0:
# 248 "data/maps/PinestampTown/scripts.pory"
	.string "I've tied a flower to every bag the\n"
	.string "Co-op's sold today. I've nearly run out\l"
	.string "of flowers!$"

PinestampTown_EventScript_Florist_Text_1:
# 250 "data/maps/PinestampTown/scripts.pory"
	.string "I pick them before sunrise, while\n"
	.string "they're still cool. That way they last\l"
	.string "all week.$"

PinestampTown_EventScript_Florist_Text_2:
# 254 "data/maps/PinestampTown/scripts.pory"
	.string "I've got plants in pots today, too. They\n"
	.string "like it indoors. What'll it be?$"

PinestampTown_EventScript_Florist_Text_3:
# 256 "data/maps/PinestampTown/scripts.pory"
	.string "Buy plants$"

PinestampTown_EventScript_Florist_Text_4:
# 256 "data/maps/PinestampTown/scripts.pory"
	.string "Sell produce$"

PinestampTown_EventScript_Florist_Text_5:
# 256 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing$"

PinestampTown_EventScript_Florist_Text_6:
# 261 "data/maps/PinestampTown/scripts.pory"
	.string "Pick one you'd like to wake up to!$"

PinestampTown_EventScript_Florist_Text_7:
# 267 "data/maps/PinestampTown/scripts.pory"
	.string "Do you grow wheat? I could use some\n"
	.string "straw, and I can never find enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Florist_Text_8:
# 272 "data/maps/PinestampTown/scripts.pory"
	.string "Thanks for stopping by!$"

PinestampTown_EventScript_SatayGriller_Text_0:
# 279 "data/maps/PinestampTown/scripts.pory"
	.string "The secret is in the peanut sauce. No, I\n"
	.string "won't tell you what it is!$"

PinestampTown_EventScript_CoconutSeller_Text_0:
# 283 "data/maps/PinestampTown/scripts.pory"
	.string "Fresh coconut! Fresh sugarcane juice!\n"
	.string "Nothing beats it in the dry season.$"

PinestampTown_EventScript_KuehSeller_Text_0:
# 291 "data/maps/PinestampTown/scripts.pory"
	.string "Co-op kueh, in every colour!\n"
	.string "Grandmother says it's about time we all\l"
	.string "got organised.$"

PinestampTown_EventScript_KuehSeller_Text_1:
# 293 "data/maps/PinestampTown/scripts.pory"
	.string "Kueh in every colour! It's my\n"
	.string "grandmother's recipe, so I'm not allowed\l"
	.string "to change a thing.$"

PinestampTown_EventScript_KuehSeller_Text_2:
# 299 "data/maps/PinestampTown/scripts.pory"
	.string "What can I do for you?$"

PinestampTown_EventScript_KuehSeller_Text_3:
# 305 "data/maps/PinestampTown/scripts.pory"
	.string "She was strict about the sweetcorn and\n"
	.string "the pumpkin, too. They have to be local.\l"
	.string "Do you grow any?$"

PinestampTown_EventScript_KuehSeller_Text_4:
# 310 "data/maps/PinestampTown/scripts.pory"
	.string "Grandmother says hello!$"

PinestampTown_EventScript_ShavedIceSeller_Text_0:
# 317 "data/maps/PinestampTown/scripts.pory"
	.string "Shaved ice! Eat it quickly. In this heat,\n"
	.string "it's a race!$"

PinestampTown_EventScript_Shopper1_Text_0:
# 325 "data/maps/PinestampTown/scripts.pory"
	.string "Who needs that other stall? I've bought\n"
	.string "one of everything from the Co-op, and\l"
	.string "I'm going round again!$"

PinestampTown_EventScript_Shopper1_Text_1:
# 327 "data/maps/PinestampTown/scripts.pory"
	.string "Two cabbages for the price of half a\n"
	.string "cabbage! I don't know how they do it. I\l"
	.string "haven't asked.$"

PinestampTown_EventScript_Shopper1_Text_2:
# 331 "data/maps/PinestampTown/scripts.pory"
	.string "I came for the satay. Then I smelled the\n"
	.string "bread. Now I can't decide!$"

PinestampTown_EventScript_Shopper2_Text_0:
# 338 "data/maps/PinestampTown/scripts.pory"
	.string "I bought a carrot over there last time.\n"
	.string "It didn't taste of anything! I'm\l"
	.string "sticking to the Co-op.$"

PinestampTown_EventScript_Shopper2_Text_1:
# 340 "data/maps/PinestampTown/scripts.pory"
	.string "It's all so cheap! And it's local. It says\n"
	.string "so on the box, look.$"

PinestampTown_EventScript_Shopper2_Text_2:
# 344 "data/maps/PinestampTown/scripts.pory"
	.string "I come up from Changu City every market\n"
	.string "day. You can't get jam like this at a\l"
	.string "Poké Mart.$"

PinestampTown_EventScript_Shopper3_Text_0:
# 348 "data/maps/PinestampTown/scripts.pory"
	.string "Wednesdays and Saturdays, six in the\n"
	.string "morning until eight at night. I haven't\l"
	.string "missed a market in years.$"

PinestampTown_EventScript_SurplusMat_Text_0:
# 354 "data/maps/PinestampTown/scripts.pory"
	.string "“Allotment surplus. Pay what you like.”\p"
	.string "Somebody's been and bought nearly all\n"
	.string "of it already.$"

PinestampTown_EventScript_PackedStall_Text_0:
# 362 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Market days: Wednesday and Saturday,\n"
	.string "6 AM to 8 PM”$"

PinestampTown_EventScript_TycoonOnGreen_Text_0:
# 490 "data/maps/PinestampTown/scripts.pory"
	.string "I've got my eye on that pitch across\n"
	.string "the lane. Next market day, partner!\l"
	.string "Bring everything you can carry.$"

PinestampTown_EventScript_Offer_Text_0:
# 502 "data/maps/PinestampTown/scripts.pory"
	.string "So you're the one who grows all this!\n"
	.string "Carrots with the mud still on them.\l"
	.string "People in Juran City would pay extra for\l"
	.string "that mud.$"

PinestampTown_EventScript_Offer_Text_1:
# 504 "data/maps/PinestampTown/scripts.pory"
	.string "The name's {STR_VAR_1}.\n"
	.string "Tycoon {STR_VAR_1}, they call me.\p"
	.string "They're very kind. I'm in hotels, mostly.\p"
	.string "This is my new venture. Grand Table!\n"
	.string "“From our field to your table.” All it\l"
	.string "needs is a field.$"

PinestampTown_EventScript_Offer_Text_2:
# 505 "data/maps/PinestampTown/scripts.pory"
	.string "So here's my offer. I'll buy up to 30 of\n"
	.string "any crop you grow, at every market, for\l"
	.string "a quarter more than full price.\p"
	.string "It doesn't matter what the stalls say\n"
	.string "they've had enough of. I never have\l"
	.string "enough.$"

PinestampTown_EventScript_Offer_Text_3:
# 506 "data/maps/PinestampTown/scripts.pory"
	.string "It's all in the contract. There's a little\n"
	.string "small print, but there always is! Don't\l"
	.string "trouble yourself with it.\p"
	.string "What do you say? Partners?$"

PinestampTown_EventScript_Offer_Text_4:
# 508 "data/maps/PinestampTown/scripts.pory"
	.string "Changed your mind? Nobody's counting!\n"
	.string "The offer stands. Up to 30 of any crop,\l"
	.string "at every market, and a quarter more\l"
	.string "than full price.$"

PinestampTown_EventScript_Offer_Text_5:
# 509 "data/maps/PinestampTown/scripts.pory"
	.string "So, what do you say? Partners?$"

PinestampTown_EventScript_Offer_Text_6:
# 514 "data/maps/PinestampTown/scripts.pory"
	.string "Not today? Quite right. Never sign\n"
	.string "anything on an empty stomach.\p"
	.string "I'll ask you again. I'm a very patient\n"
	.string "man.$"

PinestampTown_EventScript_Offer_Text_7:
# 521 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} signed the contract with\n"
	.string "Grand Table.$"

PinestampTown_EventScript_Offer_Text_8:
# 524 "data/maps/PinestampTown/scripts.pory"
	.string "Splendid! Keep the pen. You'll find we\n"
	.string "look after our growers.$"

PinestampTown_EventScript_Tycoon_Text_0:
# 540 "data/maps/PinestampTown/scripts.pory"
	.string "No hard feelings about the contract! I\n"
	.string "never hold a grudge. They don't pay\l"
	.string "anything.$"

PinestampTown_EventScript_TycoonPartner_Text_0:
# 551 "data/maps/PinestampTown/scripts.pory"
	.string "There's my favourite grower! What have\n"
	.string "you got for me today?$"

PinestampTown_EventScript_TycoonPartner_Text_1:
# 553 "data/maps/PinestampTown/scripts.pory"
	.string "Ah, partner. The price has come down a\n"
	.string "little, I'm afraid. A fifth under the\l"
	.string "market. It's all there on page four, in\l"
	.string "the small print.$"

PinestampTown_EventScript_TycoonPartner_Text_2:
# 557 "data/maps/PinestampTown/scripts.pory"
	.string "Sell crops$"

PinestampTown_EventScript_TycoonPartner_Text_3:
# 559 "data/maps/PinestampTown/scripts.pory"
	.string "Look at the ledger$"

PinestampTown_EventScript_TycoonPartner_Text_4:
# 561 "data/maps/PinestampTown/scripts.pory"
	.string "End the contract$"

PinestampTown_EventScript_TycoonPartner_Text_5:
# 569 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing left in that store of yours? I\n"
	.string "take crops, fresh from the ground, up\l"
	.string "to 30 of each. Do grow faster!$"

PinestampTown_EventScript_TycoonPartner_Text_6:
# 572 "data/maps/PinestampTown/scripts.pory"
	.string "A pleasure, as always.$"

PinestampTown_EventScript_TycoonPartner_Text_7:
# 577 "data/maps/PinestampTown/scripts.pory"
	.string "End it? My dear partner! Who else is\n"
	.string "going to pay you for all those carrots?\p"
	.string "You're quite sure?$"

PinestampTown_EventScript_TycoonPartner_Text_8:
# 584 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} tore up the contract!$"

PinestampTown_EventScript_TycoonPartner_Text_9:
# 587 "data/maps/PinestampTown/scripts.pory"
	.string "Well! That was only a copy, but I do take\n"
	.string "the point.\p"
	.string "It's a small town, you know. I wonder\n"
	.string "whether they'll have you back.$"

PinestampTown_EventScript_TycoonPartner_Text_10:
# 589 "data/maps/PinestampTown/scripts.pory"
	.string "I thought so. You've a head for\n"
	.string "business.$"

PinestampTown_EventScript_TycoonPartner_Text_11:
# 592 "data/maps/PinestampTown/scripts.pory"
	.string "Any time. My door's always open. It's a\n"
	.string "stall, you see.$"

PinestampTown_EventScript_Ledger_Text_0:
# 599 "data/maps/PinestampTown/scripts.pory"
	.string "The tycoon turns round to shake a\n"
	.string "customer's hand. The ledger's lying open\l"
	.string "next to the pumpkins.$"

PinestampTown_EventScript_Ledger_Text_1:
# 600 "data/maps/PinestampTown/scripts.pory"
	.string "“Carrots, 900. Cabbages, 600. In by air.\n"
	.string "Collect from Changu Airport, crates by\l"
	.string "the trucks.”$"

PinestampTown_EventScript_Ledger_Text_2:
# 601 "data/maps/PinestampTown/scripts.pory"
	.string "“Labels, GROWN IN PINESTAMP: 5,000.\n"
	.string "To go on before the van leaves.”$"

PinestampTown_EventScript_Ledger_Text_3:
# 602 "data/maps/PinestampTown/scripts.pory"
	.string "“Paid to T., for loading and for hands.”\p"
	.string "“Paid to farms in Pinestamp, not\n"
	.string "counting {PLAYER}: ¥0.”$"

PinestampTown_EventScript_Ledger_Text_4:
# 605 "data/maps/PinestampTown/scripts.pory"
	.string "Admiring my handwriting? Everybody\n"
	.string "does.$"

PinestampTown_EventScript_TycoonShowdown_Text_0:
# 614 "data/maps/PinestampTown/scripts.pory"
	.string "A co-op! All the little stalls in one big\n"
	.string "one. How charming.\p"
	.string "I give it until lunchtime. I've been\n"
	.string "doing this for a very long time.$"

PinestampTown_EventScript_TycoonShowdown_Text_1:
# 618 "data/maps/PinestampTown/scripts.pory"
	.string "Not one carrot since ten o'clock. Not\n"
	.string "one! Do you know how long it is since\l"
	.string "anybody outsold me at my own table?$"

PinestampTown_EventScript_TycoonShowdown_Text_2:
# 619 "data/maps/PinestampTown/scripts.pory"
	.string "Let's settle this like business people.\n"
	.string "One battle. If I win, your little Co-op\l"
	.string "packs up and goes home.\p"
	.string "If you win, I do. That's fair, isn't it?\n"
	.string "I'm always fair.$"

PinestampTown_EventScript_TycoonShowdown_Text_3:
# 621 "data/maps/PinestampTown/scripts.pory"
	.string "Take your time. It isn't as if I've got\n"
	.string "any customers.$"

PinestampTown_EventScript_TycoonShowdown_Text_4:
# 627 "data/maps/PinestampTown/scripts.pory"
	.string "Well, well. You drive a hard bargain, and\n"
	.string "you don't even charge for it.\p"
	.string "It's a pretty little town. You're\n"
	.string "welcome to it.$"

PinestampTown_EventScript_TycoonShowdown_Text_5:
# 628 "data/maps/PinestampTown/scripts.pory"
	.string "I've got a hotel to open, and there are\n"
	.string "much bigger tables than this one. Do\l"
	.string "look me up, if you're ever in Juran City.\p"
	.string "I never forget a face that's cost me\n"
	.string "money.$"

PinestampTown_EventScript_TycoonShowdown_Text_6:
# 655 "data/maps/PinestampTown/scripts.pory"
	.string "Grand Table has packed up and gone!$"

PinestampTown_EventScript_TycoonShowdown_Text_7:
# 658 "data/maps/PinestampTown/scripts.pory"
	.string "There's something in the grass, where\n"
	.string "the tycoon was standing.$"

PinestampTown_EventScript_TycoonShowdown_Text_8:
# 661 "data/maps/PinestampTown/scripts.pory"
	.string "“Grand Juran Hotel & Casino.”\n"
	.string "But the sign in Juran City says it\l"
	.string "hasn't opened yet…$"

PinestampTown_EventScript_GrandTableHand_Text_0:
# 676 "data/maps/PinestampTown/scripts.pory"
	.string "Nobody's bought anything for an hour.\n"
	.string "Can I go home now? This apron itches.$"

PinestampTown_EventScript_GrandTableHand_Text_1:
# 678 "data/maps/PinestampTown/scripts.pory"
	.string "You're the one who grows things, right?\n"
	.string "Out of the ground? Huh.\p"
	.string "Talk to the boss if you're selling. I\n"
	.string "only do the stacking.$"

PinestampTown_EventScript_GrandTableHand_Text_2:
# 680 "data/maps/PinestampTown/scripts.pory"
	.string "Grand Table. From our field to your\n"
	.string "table.\p"
	.string "What field? The, er, big one. With the\n"
	.string "plants in it.$"

PinestampTown_EventScript_GrandTable_Text_0:
# 689 "data/maps/PinestampTown/scripts.pory"
	.string "“Grown in Pinestamp”, says the stamp on\n"
	.string "every box. It's all half the price of\l"
	.string "anything on the green.$"

PinestampTown_EventScript_GrandTable_Text_1:
# 694 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Grand Table. From our field to your\n"
	.string "table.”$"

PinestampTown_EventScript_KuehCart_Text_0:
# 702 "data/maps/PinestampTown/scripts.pory"
	.string "“No kueh today. Nobody was buying, so\n"
	.string "we've stayed at home. Grandmother\l"
	.string "sends her love.”$"

PinestampTown_Text_TycoonDefeat::
# 667 "data/maps/PinestampTown/scripts.pory"
	.string "Dear me. That wasn't in the forecast.$"
