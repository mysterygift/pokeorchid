PinestampTown_MapScripts::
# 2 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 13 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD
# 19 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PinestampTown_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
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
# 11 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_DressUp
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GARDENER
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD:
# 14 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_3
PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 17 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpGrandTable
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 15 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpMarket
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_3:
# 14 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_2
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 20 "data/maps/PinestampTown/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, PinestampTown_EventScript_CalledToTheGate
# 21 "data/maps/PinestampTown/scripts.pory"
	map_script_2 VAR_TEMP_2, 2, PinestampTown_EventScript_Thanks
	.2byte 0


PinestampTown_EventScript_CheckMarket::
# 28 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 29 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
# 30 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_FESTIVAL
# 31 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckFestival
# 32 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_FESTIVAL_TODAY
	goto_if_eq PinestampTown_EventScript_CheckMarket_2
# 41 "data/maps/PinestampTown/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 42 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq PinestampTown_EventScript_CheckMarket_5
# 42 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_SAT
	goto_if_eq PinestampTown_EventScript_CheckMarket_5
PinestampTown_EventScript_CheckMarket_4:
	return

PinestampTown_EventScript_CheckMarket_2:
# 33 "data/maps/PinestampTown/scripts.pory"
	gettime
# 34 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 6
	goto_if_ge PinestampTown_EventScript_CheckMarket_10
PinestampTown_EventScript_CheckMarket_9:
	return

PinestampTown_EventScript_CheckMarket_5:
# 43 "data/maps/PinestampTown/scripts.pory"
	gettime
# 44 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 6
	goto_if_ge PinestampTown_EventScript_CheckMarket_13
	goto PinestampTown_EventScript_CheckMarket_4

PinestampTown_EventScript_CheckMarket_10:
# 35 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 36 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
# 37 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_FESTIVAL
	goto PinestampTown_EventScript_CheckMarket_9

PinestampTown_EventScript_CheckMarket_12:
# 45 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 46 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
	goto PinestampTown_EventScript_CheckMarket_4

PinestampTown_EventScript_CheckMarket_13:
# 44 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 20
	goto_if_lt PinestampTown_EventScript_CheckMarket_12
	goto PinestampTown_EventScript_CheckMarket_4


PinestampTown_EventScript_DressUp:
# 55 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_CUSTOMERS
# 56 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_FESTIVAL
# 57 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_THANKS
# 58 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_DressUp_2
# 61 "data/maps/PinestampTown/scripts.pory"
	setmaplayoutindex LAYOUT_PINESTAMP_TOWN_FESTIVAL
# 62 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 63 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckFestival
# 64 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_DressUp_5
# 68 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8006, VAR_0x8007
# 69 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, 16
	goto_if_ne PinestampTown_EventScript_DressUp_8
# 69 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8007, 13
	goto_if_ne PinestampTown_EventScript_DressUp_8
# 73 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 2
# 74 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_THANKS
# 75 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 76 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 77 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
	return

PinestampTown_EventScript_DressUp_2:
	return

PinestampTown_EventScript_DressUp_5:
# 65 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_FESTIVAL
	return

PinestampTown_EventScript_DressUp_8:
# 70 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 1
	return


PinestampTown_EventScript_TownSign::
# 82 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


PinestampTown_EventScript_Npc1::
# 86 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc2::
# 90 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc3::
# 94 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Gardener::
# 99 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Gardener_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Greengrocer::
# 105 "data/maps/PinestampTown/scripts.pory"
	lock
# 106 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 107 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 108 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Greengrocer_2
# 115 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Greengrocer_3
# 117 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Greengrocer_4
# 120 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 121 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_READY
	goto_if_eq PinestampTown_EventScript_Greengrocer_15
# 124 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_5
PinestampTown_EventScript_Greengrocer_1:
# 127 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 128 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Greengrocer_10
# 132 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_GREENGROCER
# 133 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 134 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetStake
# 135 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampTown_EventScript_Greengrocer_19
# 138 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_7
PinestampTown_EventScript_Greengrocer_18:
# 140 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 141 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_GREENGROCER
# 142 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 143 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Greengrocer_24
# 150 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Greengrocer_25
PinestampTown_EventScript_Greengrocer_22:
# 155 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_10
# 156 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_2:
# 109 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetOutsold
# 110 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Greengrocer_12
# 113 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_1
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_3:
# 116 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_2
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_4:
# 118 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_3
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_10:
# 129 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_12:
# 111 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_0
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_15:
# 122 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_4
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_19:
# 136 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_6
	goto PinestampTown_EventScript_Greengrocer_18

PinestampTown_EventScript_Greengrocer_24:
# 144 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 145 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Greengrocer_26
# 148 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Greengrocer_22

PinestampTown_EventScript_Greengrocer_25:
# 151 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 152 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_9
# 153 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SeedShop
	goto PinestampTown_EventScript_Greengrocer_22

PinestampTown_EventScript_Greengrocer_26:
# 146 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_8
	goto PinestampTown_EventScript_Greengrocer_22


PinestampTown_EventScript_Baker::
# 162 "data/maps/PinestampTown/scripts.pory"
	lock
# 163 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 164 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 165 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Baker_2
# 177 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BAKER
# 178 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 179 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 180 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 181 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 182 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_PERK_TOAST
# 183 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckTreat
# 184 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Baker_5
PinestampTown_EventScript_Baker_4:
# 189 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 190 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 191 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckGreeting
# 192 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 193 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_Baker_13
# 194 "data/maps/PinestampTown/scripts.pory"
	case 5, PinestampTown_EventScript_Baker_14
# 195 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_Baker_15
# 196 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Baker_16
# 197 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Baker_17
# 198 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_8
PinestampTown_EventScript_Baker_11:
# 200 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 201 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 202 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 203 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 204 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Baker_21
# 207 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Baker_22
PinestampTown_EventScript_Baker_19:
# 216 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 217 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_2:
# 166 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_Baker_8
# 169 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_1
PinestampTown_EventScript_Baker_7:
# 171 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 172 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
# 173 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 174 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_5:
# 185 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_3
# 186 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ITEM_KAYA_TOAST
# 187 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TakeTreat
	goto PinestampTown_EventScript_Baker_4

PinestampTown_EventScript_Baker_8:
# 167 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_7

PinestampTown_EventScript_Baker_13:
# 193 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_4
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_14:
# 194 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_5
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_15:
# 195 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_6
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_16:
# 196 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_17:
# 197 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_7
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_21:
# 205 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 206 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
	goto PinestampTown_EventScript_Baker_19

PinestampTown_EventScript_Baker_22:
# 208 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_BAKER
# 209 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 210 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Baker_23
# 213 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Baker_19

PinestampTown_EventScript_Baker_23:
# 211 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_9
	goto PinestampTown_EventScript_Baker_19


PinestampTown_EventScript_CheckGreeting:
# 224 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_CheckGreeting_2
PinestampTown_EventScript_CheckGreeting_1:
# 227 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 228 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_CheckGreeting_5
PinestampTown_EventScript_CheckGreeting_4:
# 231 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 232 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_CheckGreeting_9
PinestampTown_EventScript_CheckGreeting_7:
	return

PinestampTown_EventScript_CheckGreeting_2:
# 225 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 5
	goto PinestampTown_EventScript_CheckGreeting_1

PinestampTown_EventScript_CheckGreeting_5:
# 229 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 3
	goto PinestampTown_EventScript_CheckGreeting_4

PinestampTown_EventScript_CheckGreeting_8:
# 233 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 4
	goto PinestampTown_EventScript_CheckGreeting_7

PinestampTown_EventScript_CheckGreeting_9:
# 232 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_CheckGreeting_8
	goto PinestampTown_EventScript_CheckGreeting_7


	.align 2
# 238 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_Baker:
# 239 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_LOAF
# 240 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_KAYA_TOAST
	.2byte ITEM_NONE

PinestampTown_EventScript_HoneySeller::
# 245 "data/maps/PinestampTown/scripts.pory"
	lock
# 246 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 247 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 248 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_HoneySeller_2
# 260 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BEEKEEPER
# 261 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 262 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 263 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 264 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 265 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 266 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 267 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckGreeting
# 268 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 269 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_HoneySeller_6
# 270 "data/maps/PinestampTown/scripts.pory"
	case 5, PinestampTown_EventScript_HoneySeller_7
# 271 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_HoneySeller_8
# 272 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_HoneySeller_9
# 273 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_HoneySeller_10
# 274 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_7
PinestampTown_EventScript_HoneySeller_4:
# 276 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 277 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 278 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 279 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 280 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_HoneySeller_18
# 283 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_HoneySeller_19
PinestampTown_EventScript_HoneySeller_16:
# 292 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
# 293 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_2:
# 249 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_HoneySeller_13
# 255 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_2
PinestampTown_EventScript_HoneySeller_12:
# 257 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_6:
# 269 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_3
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_7:
# 270 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_4
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_8:
# 271 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_5
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_9:
# 272 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_0
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_10:
# 273 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_6
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_13:
# 250 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_0
# 251 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 252 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
# 253 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
	goto PinestampTown_EventScript_HoneySeller_12

PinestampTown_EventScript_HoneySeller_18:
# 281 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 282 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
	goto PinestampTown_EventScript_HoneySeller_16

PinestampTown_EventScript_HoneySeller_19:
# 284 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_HONEY
# 285 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 286 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_HoneySeller_20
# 289 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_HoneySeller_16

PinestampTown_EventScript_HoneySeller_20:
# 287 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_8
	goto PinestampTown_EventScript_HoneySeller_16


	.align 2
# 297 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_HoneySeller:
# 298 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_JAM
# 299 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_HONEY
	.2byte ITEM_NONE

PinestampTown_EventScript_Florist::
# 303 "data/maps/PinestampTown/scripts.pory"
	lock
# 304 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 305 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 306 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Florist_2
# 308 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Florist_3
# 311 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_2
PinestampTown_EventScript_Florist_1:
# 313 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 314 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_Florist_8
PinestampTown_EventScript_Florist_7:
# 343 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Florist_2:
# 307 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_0
	goto PinestampTown_EventScript_Florist_1

PinestampTown_EventScript_Florist_3:
# 309 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_1
	goto PinestampTown_EventScript_Florist_1

PinestampTown_EventScript_Florist_8:
# 315 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_3
# 316 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 317 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Florist_11
PinestampTown_EventScript_Florist_10:
# 320 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_5, 1
# 321 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_6, 2
# 322 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_7, 3
# 323 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 324 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 325 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Florist_15
# 327 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Florist_16
# 332 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_Florist_17
PinestampTown_EventScript_Florist_13:
# 341 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_10
	goto PinestampTown_EventScript_Florist_7

PinestampTown_EventScript_Florist_11:
# 318 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_4, 0
	goto PinestampTown_EventScript_Florist_10

PinestampTown_EventScript_Florist_15:
# 326 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ScoopGoldeen
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_16:
# 328 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SHOP_FLORIST
# 329 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 330 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_8
# 331 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_FurnitureShop
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_17:
# 333 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_FLORIST
# 334 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 335 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Florist_18
# 338 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_18:
# 336 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_9
	goto PinestampTown_EventScript_Florist_13


PinestampTown_EventScript_SatayGriller::
# 348 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_SatayGriller_2
# 352 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SatayGriller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_SatayGriller_2:
# 349 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SatayGriller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_CoconutSeller::
# 356 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_CoconutSeller_2
# 360 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CoconutSeller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_CoconutSeller_2:
# 357 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CoconutSeller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_KuehSeller::
# 364 "data/maps/PinestampTown/scripts.pory"
	lock
# 365 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 366 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 367 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_KuehSeller_2
# 369 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_KuehSeller_3
# 372 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_2
PinestampTown_EventScript_KuehSeller_1:
# 374 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 375 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_KuehSeller_8
PinestampTown_EventScript_KuehSeller_7:
# 391 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_KuehSeller_2:
# 368 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_0
	goto PinestampTown_EventScript_KuehSeller_1

PinestampTown_EventScript_KuehSeller_3:
# 370 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_1
	goto PinestampTown_EventScript_KuehSeller_1

PinestampTown_EventScript_KuehSeller_8:
# 376 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_KUEH
# 377 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 378 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_KuehSeller_Text_3
# 379 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 380 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_SELL
	goto_if_eq PinestampTown_EventScript_KuehSeller_11
PinestampTown_EventScript_KuehSeller_10:
# 389 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_5
	goto PinestampTown_EventScript_KuehSeller_7

PinestampTown_EventScript_KuehSeller_11:
# 381 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_KUEH
# 382 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 383 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_KuehSeller_13
# 386 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_KuehSeller_10

PinestampTown_EventScript_KuehSeller_13:
# 384 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_4
	goto PinestampTown_EventScript_KuehSeller_10


PinestampTown_EventScript_ShavedIceSeller::
# 396 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_ShavedIceSeller_2
# 400 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShavedIceSeller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_ShavedIceSeller_2:
# 397 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShavedIceSeller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_Shopper1::
# 405 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Shopper1_2
# 414 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper1_2:
# 406 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 407 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Shopper1_5
# 410 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_1, MSGBOX_NPC
PinestampTown_EventScript_Shopper1_4:
	end

PinestampTown_EventScript_Shopper1_5:
# 408 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_0, MSGBOX_NPC
	goto PinestampTown_EventScript_Shopper1_4


PinestampTown_EventScript_Shopper2::
# 418 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Shopper2_2
# 427 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper2_2:
# 419 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 420 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Shopper2_5
# 423 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_1, MSGBOX_NPC
PinestampTown_EventScript_Shopper2_4:
	end

PinestampTown_EventScript_Shopper2_5:
# 421 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_0, MSGBOX_NPC
	goto PinestampTown_EventScript_Shopper2_4


PinestampTown_EventScript_Shopper3::
# 431 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Shopper3_2
# 435 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper3_2:
# 432 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_SurplusMat::
# 440 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_SurplusMat_2
PinestampTown_EventScript_SurplusMat_1:
	end

PinestampTown_EventScript_SurplusMat_2:
# 441 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SurplusMat_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_SurplusMat_1


PinestampTown_EventScript_PackedStall::
# 448 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_PackedStall_2
PinestampTown_EventScript_PackedStall_1:
	end

PinestampTown_EventScript_PackedStall_2:
# 449 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_PackedStall_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_PackedStall_1


PinestampTown_EventScript_CheckTycoon::
# 462 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_TYCOON
# 463 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE
# 464 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 465 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
# 466 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 467 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 468 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_CheckTycoon_2
# 471 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 472 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 473 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ComeToMarket
# 474 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 475 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_NONE
	goto_if_eq PinestampTown_EventScript_CheckTycoon_5
# 475 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OVER
	goto_if_eq PinestampTown_EventScript_CheckTycoon_5
# 479 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OFFER
	goto_if_eq PinestampTown_EventScript_CheckTycoon_10
# 486 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE
# 487 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 488 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_ne PinestampTown_EventScript_CheckTycoon_13
PinestampTown_EventScript_CheckTycoon_12:
# 492 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_GRIP_SHUT
	goto_if_ge PinestampTown_EventScript_CheckTycoon_19
PinestampTown_EventScript_CheckTycoon_18:
	return

PinestampTown_EventScript_CheckTycoon_2:
	return

PinestampTown_EventScript_CheckTycoon_5:
# 476 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
	return

PinestampTown_EventScript_CheckTycoon_10:
# 480 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_TYCOON
# 481 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_NONE
	goto_if_eq PinestampTown_EventScript_CheckTycoon_16
PinestampTown_EventScript_CheckTycoon_15:
	return

PinestampTown_EventScript_CheckTycoon_13:
# 489 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_1, 15, 17
# 490 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_2, 13, 17
	goto PinestampTown_EventScript_CheckTycoon_12

PinestampTown_EventScript_CheckTycoon_16:
# 482 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto PinestampTown_EventScript_CheckTycoon_15

PinestampTown_EventScript_CheckTycoon_19:
# 493 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
	goto PinestampTown_EventScript_CheckTycoon_18


PinestampTown_EventScript_SetUpGrandTable::
# 500 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 501 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_NONE
	goto_if_ne PinestampTown_EventScript_SetUpGrandTable_2
# 509 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_SetUpGrandTable_5
# 513 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 514 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_UNDERCUT
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
# 514 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
# 514 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
PinestampTown_EventScript_SetUpGrandTable_11:
	return

PinestampTown_EventScript_SetUpGrandTable_2:
# 502 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_SetUpGrandTable_8
# 505 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_PackUpGrandTable
PinestampTown_EventScript_SetUpGrandTable_7:
	return

PinestampTown_EventScript_SetUpGrandTable_5:
# 510 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_OpenGrandTable
	return

PinestampTown_EventScript_SetUpGrandTable_8:
# 503 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_OpenPlayersPitch
	goto PinestampTown_EventScript_SetUpGrandTable_7

PinestampTown_EventScript_SetUpGrandTable_12:
# 515 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_PackUpGrandTable
	goto PinestampTown_EventScript_SetUpGrandTable_11


PinestampTown_EventScript_OpenGrandTable:
# 521 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x370, FALSE
# 522 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x371, FALSE
# 523 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x372, FALSE
# 524 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x378, TRUE
# 525 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x379, TRUE
# 526 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x37A, TRUE
# 527 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x380, TRUE
# 528 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x381, FALSE
# 529 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x382, TRUE
# 530 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x388, TRUE
# 531 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x389, TRUE
# 532 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x38A, TRUE
	return


PinestampTown_EventScript_OpenPlayersPitch:
# 537 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x3D0, FALSE
# 538 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x3D1, FALSE
# 539 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x3D2, FALSE
# 540 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x3D8, TRUE
# 541 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x3D9, TRUE
# 542 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x3DA, TRUE
# 543 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x3E0, TRUE
# 544 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x3E1, FALSE
# 545 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x3E2, TRUE
# 546 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x3E8, TRUE
# 547 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x3E9, TRUE
# 548 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x3EA, TRUE
	return


PinestampTown_EventScript_PackUpGrandTable:
# 553 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x3A0, FALSE
# 554 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x3A1, FALSE
# 555 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x3A2, FALSE
# 556 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x3A8, TRUE
# 557 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x3A9, TRUE
# 558 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x3AA, TRUE
# 559 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x3B0, TRUE
# 560 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x3B1, TRUE
# 561 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x3B2, TRUE
# 562 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x3B8, TRUE
# 563 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x3B9, TRUE
# 564 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x3BA, TRUE
	return


PinestampTown_EventScript_MeetTycoon::
# 570 "data/maps/PinestampTown/scripts.pory"
	lockall
# 571 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 0
# 572 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 573 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, Common_Movement_ExclamationMark
# 574 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 575 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 576 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8008, VAR_0x8009
# 577 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 25
PinestampTown_EventScript_MeetTycoon_2:
# 578 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, VAR_0x8008
	goto_if_lt PinestampTown_EventScript_MeetTycoon_3
PinestampTown_EventScript_MeetTycoon_6:
# 583 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, VAR_0x8008
	goto_if_gt PinestampTown_EventScript_MeetTycoon_7
# 588 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_2
# 589 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 590 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
# 591 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 592 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_3
# 593 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 594 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_MeetTycoon_3:
# 579 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_0
# 580 "data/maps/PinestampTown/scripts.pory"
	waitmovement LOCALID_PINESTAMP_TYCOON
# 581 "data/maps/PinestampTown/scripts.pory"
	addvar VAR_0x8009, 1
	goto PinestampTown_EventScript_MeetTycoon_2

PinestampTown_EventScript_MeetTycoon_7:
# 584 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_1
# 585 "data/maps/PinestampTown/scripts.pory"
	waitmovement LOCALID_PINESTAMP_TYCOON
# 586 "data/maps/PinestampTown/scripts.pory"
	subvar VAR_0x8009, 1
	goto PinestampTown_EventScript_MeetTycoon_6


PinestampTown_EventScript_TycoonOnGreen::
# 599 "data/maps/PinestampTown/scripts.pory"
	lock
# 600 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 601 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 0
# 602 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 603 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_EventScript_TycoonOnGreen_2
# 606 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
PinestampTown_EventScript_TycoonOnGreen_1:
# 608 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonOnGreen_2:
# 604 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonOnGreen_Text_0
	goto PinestampTown_EventScript_TycoonOnGreen_1


PinestampTown_EventScript_Offer:
# 614 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 615 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_NONE
	goto_if_eq PinestampTown_EventScript_Offer_2
# 622 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_4
# 623 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_5, MSGBOX_YESNO
PinestampTown_EventScript_Offer_1:
# 625 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_Offer_6
# 631 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
# 632 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 633 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 634 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 635 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Offer_Text_7
# 636 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 637 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 638 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_8
	return

PinestampTown_EventScript_Offer_2:
# 616 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_0
# 617 "data/maps/PinestampTown/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_GRAND_TABLE
# 618 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_1
# 619 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_2
# 620 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_3, MSGBOX_YESNO
	goto PinestampTown_EventScript_Offer_1

PinestampTown_EventScript_Offer_6:
# 626 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_REFUSED
# 627 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 628 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_6
	return


PinestampTown_EventScript_Tycoon::
# 644 "data/maps/PinestampTown/scripts.pory"
	lock
# 645 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 646 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 647 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Tycoon_2
PinestampTown_EventScript_Tycoon_1:
# 650 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8005
# 651 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_CONTRACT_SIGNED, PinestampTown_EventScript_Tycoon_6
# 653 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_CONTRACT_ENDED, PinestampTown_EventScript_Tycoon_7
# 656 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
PinestampTown_EventScript_Tycoon_4:
# 658 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Tycoon_2:
# 648 "data/maps/PinestampTown/scripts.pory"
	goto PinestampTown_EventScript_TycoonShowdown
	goto PinestampTown_EventScript_Tycoon_1

PinestampTown_EventScript_Tycoon_6:
# 652 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_TycoonPartner
	goto PinestampTown_EventScript_Tycoon_4

PinestampTown_EventScript_Tycoon_7:
# 654 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Tycoon_Text_0
	goto PinestampTown_EventScript_Tycoon_4


PinestampTown_EventScript_TycoonPartner:
# 663 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckContract
# 664 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_TycoonPartner_2
# 667 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_1
PinestampTown_EventScript_TycoonPartner_1:
# 669 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 670 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckNextStep
# 671 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_2, 0
# 672 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_FIND_OUT
	goto_if_eq PinestampTown_EventScript_TycoonPartner_6
PinestampTown_EventScript_TycoonPartner_5:
# 675 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_4, 2
# 676 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_7, 3
# 677 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 678 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 679 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_TycoonPartner_10
# 688 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_TycoonPartner_11
# 690 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_TycoonPartner_12
# 706 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_11
PinestampTown_EventScript_TycoonPartner_8:
	return

PinestampTown_EventScript_TycoonPartner_2:
# 665 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_0
	goto PinestampTown_EventScript_TycoonPartner_1

PinestampTown_EventScript_TycoonPartner_6:
# 673 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_3, 1
	goto PinestampTown_EventScript_TycoonPartner_5

PinestampTown_EventScript_TycoonPartner_10:
# 680 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_TYCOON
# 681 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 682 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_TycoonPartner_14
# 685 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
# 686 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_6
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_11:
# 689 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Ledger
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_12:
# 691 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_7, MSGBOX_YESNO
# 692 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_TycoonPartner_17
# 703 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_10
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_14:
# 683 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_5
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_17:
# 693 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_ENDED
# 694 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 695 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 696 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_SCRATCH
# 697 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 698 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_8
# 699 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 700 "data/maps/PinestampTown/scripts.pory"
	waitbuttonpress
# 701 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_9
	goto PinestampTown_EventScript_TycoonPartner_8


PinestampTown_EventScript_Ledger:
# 713 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_0
# 714 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_1
# 715 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_2
# 716 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_3
# 717 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_EVIDENCE_TOLD
# 718 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_FindEvidence
# 719 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_4
	return


PinestampTown_EventScript_TycoonShowdown::
# 725 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetOutsold
# 726 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_2
# 732 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_1
# 733 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_2, MSGBOX_YESNO
# 734 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_5
# 739 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 740 "data/maps/PinestampTown/scripts.pory"
	trainerbattle_no_intro TRAINER_GRAND_TABLE, PinestampTown_Text_TycoonDefeat
# 741 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_4
# 742 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_5
# 743 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 744 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_BeatTycoon
# 745 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 746 "data/maps/PinestampTown/scripts.pory"
	playse SE_TRUCK_MOVE
# 747 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_TYCOON_STALL
# 748 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_GRAND_TABLE_HAND
# 749 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 750 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x1, FALSE
# 751 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x1, FALSE
# 752 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x1, FALSE
# 753 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x1, FALSE
# 754 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x1, FALSE
# 755 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x1, FALSE
# 756 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x1, FALSE
# 757 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x1, FALSE
# 758 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x1, FALSE
# 759 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x1, FALSE
# 760 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x1, FALSE
# 761 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x1, FALSE
# 762 "data/maps/PinestampTown/scripts.pory"
	special DrawWholeMapView
# 763 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_HIDE_KUEH, PinestampTown_EventScript_TycoonShowdown_8
PinestampTown_EventScript_TycoonShowdown_7:
# 766 "data/maps/PinestampTown/scripts.pory"
	delay 60
# 767 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 768 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 769 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonShowdown_Text_6
# 770 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 771 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 772 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_7
# 773 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_CARD_KEY
# 774 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_11
PinestampTown_EventScript_TycoonShowdown_10:
# 777 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_2:
# 727 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 728 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_0
# 729 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_5:
# 735 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_3
# 736 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_8:
# 764 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_KUEH_SELLER
	goto PinestampTown_EventScript_TycoonShowdown_7

PinestampTown_EventScript_TycoonShowdown_11:
# 775 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_8
	goto PinestampTown_EventScript_TycoonShowdown_10


PinestampTown_EventScript_GrandTableHand::
# 786 "data/maps/PinestampTown/scripts.pory"
	lock
# 787 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 788 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 789 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_GrandTableHand_2
# 791 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_EventScript_GrandTableHand_3
# 794 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_2
PinestampTown_EventScript_GrandTableHand_1:
# 796 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_GrandTableHand_2:
# 790 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_0
	goto PinestampTown_EventScript_GrandTableHand_1

PinestampTown_EventScript_GrandTableHand_3:
# 792 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_1
	goto PinestampTown_EventScript_GrandTableHand_1


PinestampTown_EventScript_GrandTable::
# 802 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 803 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_NONE
	goto_if_ne PinestampTown_EventScript_GrandTable_2
PinestampTown_EventScript_GrandTable_1:
# 806 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_GrandTable_5
# 810 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 811 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_UNDERCUT
	goto_if_eq PinestampTown_EventScript_GrandTable_8
# 811 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_GrandTable_8
# 811 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_GrandTable_8
PinestampTown_EventScript_GrandTable_7:
	end

PinestampTown_EventScript_GrandTable_2:
# 804 "data/maps/PinestampTown/scripts.pory"
	goto PinestampTown_EventScript_Pitch
	goto PinestampTown_EventScript_GrandTable_1

PinestampTown_EventScript_GrandTable_5:
# 807 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTable_Text_0, MSGBOX_SIGN
	end

PinestampTown_EventScript_GrandTable_8:
# 812 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTable_Text_1, MSGBOX_SIGN
	goto PinestampTown_EventScript_GrandTable_7


PinestampTown_EventScript_KuehCart::
# 819 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_KuehCart_3
PinestampTown_EventScript_KuehCart_1:
	end

PinestampTown_EventScript_KuehCart_2:
# 820 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehCart_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_KuehCart_1

PinestampTown_EventScript_KuehCart_3:
# 819 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_HIDE_KUEH, PinestampTown_EventScript_KuehCart_2
	goto PinestampTown_EventScript_KuehCart_1


PinestampTown_EventScript_Pitch:
# 831 "data/maps/PinestampTown/scripts.pory"
	lockall
# 832 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_Pitch_2
# 837 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 838 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_PITCH_DONE, PinestampTown_EventScript_Pitch_6
# 842 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_PITCH_EMPTY, PinestampTown_EventScript_Pitch_7
# 847 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_3, MSGBOX_YESNO
# 848 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 849 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_Pitch_9
# 853 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SCREEN_PITCH
# 854 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 855 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenScreen
# 856 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 857 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_Pitch_12
# 862 "data/maps/PinestampTown/scripts.pory"
	hidefollower 0
# 863 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8000, VAR_0x8001
# 864 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 13
	goto_if_eq PinestampTown_EventScript_Pitch_15
# 866 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 15
	goto_if_eq PinestampTown_EventScript_Pitch_16
PinestampTown_EventScript_Pitch_14:
# 869 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 870 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 871 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_1
# 872 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_2
# 873 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_3
# 874 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenPitch
# 875 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ShowTakings
# 876 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 877 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8008, 0
# 878 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 0
# 879 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, 0
# 880 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_1
# 881 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 0
# 882 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 883 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_20
PinestampTown_EventScript_Pitch_19:
# 889 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_2
# 890 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 1
# 891 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 892 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_23
PinestampTown_EventScript_Pitch_22:
# 898 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_3
# 899 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 2
# 900 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 901 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_26
PinestampTown_EventScript_Pitch_25:
PinestampTown_EventScript_Pitch_29:
# 906 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8008, 0
	goto_if_ne PinestampTown_EventScript_Pitch_30
PinestampTown_EventScript_Pitch_28:
# 925 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTakings
# 926 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_33
# 929 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_7
PinestampTown_EventScript_Pitch_32:
# 931 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 932 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 933 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HideTakings
# 934 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_1
# 935 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_2
# 936 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_3
# 937 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ClosePitch
# 938 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Pitch_40
PinestampTown_EventScript_Pitch_39:
# 943 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_3
# 944 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
# 945 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 946 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_2:
# 833 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_0
# 834 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_6:
# 839 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_1
# 840 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_7:
# 843 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_2
# 844 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_9:
# 850 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_12:
# 858 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_15:
# 865 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampTown_EventScript_Pitch_Movement_0
	goto PinestampTown_EventScript_Pitch_14

PinestampTown_EventScript_Pitch_16:
# 867 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampTown_EventScript_Pitch_Movement_1
	goto PinestampTown_EventScript_Pitch_14

PinestampTown_EventScript_Pitch_20:
# 884 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_1
# 885 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_1, PinestampTown_Movement_ToTheCounter
# 886 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8008, LOCALID_PINESTAMP_CUSTOMER_1
# 887 "data/maps/PinestampTown/scripts.pory"
	delay 48
	goto PinestampTown_EventScript_Pitch_19

PinestampTown_EventScript_Pitch_23:
# 893 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_2
# 894 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_2, PinestampTown_Movement_SecondInTheQueue
# 895 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, LOCALID_PINESTAMP_CUSTOMER_2
# 896 "data/maps/PinestampTown/scripts.pory"
	delay 48
	goto PinestampTown_EventScript_Pitch_22

PinestampTown_EventScript_Pitch_26:
# 902 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_3
# 903 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_3, PinestampTown_Movement_ThirdInTheQueue
# 904 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, LOCALID_PINESTAMP_CUSTOMER_3
	goto PinestampTown_EventScript_Pitch_25

PinestampTown_EventScript_Pitch_30:
# 907 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8008
# 908 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPackUp
# 909 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_37
PinestampTown_EventScript_Pitch_36:
# 916 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HearCustomer
# 917 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_SHOPPER_NONE
	goto_if_eq PinestampTown_EventScript_Pitch_43
# 922 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ServeCustomer
# 923 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_MoveUp
	goto PinestampTown_EventScript_Pitch_29

PinestampTown_EventScript_Pitch_33:
# 927 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_6
	goto PinestampTown_EventScript_Pitch_32

PinestampTown_EventScript_Pitch_37:
# 910 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_4, MSGBOX_YESNO
# 911 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 912 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_Pitch_45
	goto PinestampTown_EventScript_Pitch_36

PinestampTown_EventScript_Pitch_40:
# 939 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_1
# 940 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_2
# 941 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
	goto PinestampTown_EventScript_Pitch_39

PinestampTown_EventScript_Pitch_43:
# 918 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_5
# 919 "data/maps/PinestampTown/scripts.pory"
	closemessage
	goto PinestampTown_EventScript_Pitch_28

PinestampTown_EventScript_Pitch_45:
	goto PinestampTown_EventScript_Pitch_28


PinestampTown_EventScript_ServeCustomer:
# 952 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, TRUE
# 953 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 954 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOPPER_BUYS, PinestampTown_EventScript_ServeCustomer_3
# 966 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOPPER_HAGGLES, PinestampTown_EventScript_ServeCustomer_4
# 979 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, FALSE
# 980 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 981 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_ServeCustomer_19
# 982 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_ServeCustomer_20
# 983 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_ServeCustomer_21
# 984 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_12
PinestampTown_EventScript_ServeCustomer_1:
# 987 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 988 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_ServeCustomer_7
PinestampTown_EventScript_ServeCustomer_6:
# 991 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ServeCustomer
# 992 "data/maps/PinestampTown/scripts.pory"
	waitbuttonpress
# 993 "data/maps/PinestampTown/scripts.pory"
	closemessage
	return

PinestampTown_EventScript_ServeCustomer_3:
# 955 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 956 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_ServeCustomer_10
# 957 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_ServeCustomer_11
# 958 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_ServeCustomer_12
# 964 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_4
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_4:
# 967 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_lt PinestampTown_EventScript_ServeCustomer_15
# 970 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ServeCustomer_Text_6, MSGBOX_YESNO
PinestampTown_EventScript_ServeCustomer_14:
# 972 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ServeCustomer_26
# 975 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, FALSE
# 976 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_8
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_7:
# 989 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
	goto PinestampTown_EventScript_ServeCustomer_6

PinestampTown_EventScript_ServeCustomer_10:
# 956 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_0
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_11:
# 957 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_1
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_12:
# 959 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_ServeCustomer_23
# 962 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_3
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_15:
# 968 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ServeCustomer_Text_5, MSGBOX_YESNO
	goto PinestampTown_EventScript_ServeCustomer_14

PinestampTown_EventScript_ServeCustomer_19:
# 981 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_9
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_20:
# 982 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_10
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_21:
# 983 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_11
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_23:
# 960 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_2
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_26:
# 973 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_7
	goto PinestampTown_EventScript_ServeCustomer_1


PinestampTown_EventScript_MoveUp:
# 999 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8008, PinestampTown_Movement_LeaveTheCounter
# 1000 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8008
# 1001 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8009
# 1002 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_0x800A
# 1003 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, 0
# 1004 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8008, 0
	goto_if_ne PinestampTown_EventScript_MoveUp_2
PinestampTown_EventScript_MoveUp_1:
# 1009 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, 0
	goto_if_ne PinestampTown_EventScript_MoveUp_5
PinestampTown_EventScript_MoveUp_4:
# 1013 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8004
# 1014 "data/maps/PinestampTown/scripts.pory"
	removeobject VAR_0x8004
# 1015 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 2
# 1016 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 1017 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_MoveUp_8
PinestampTown_EventScript_MoveUp_7:
	return

PinestampTown_EventScript_MoveUp_2:
# 1005 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8008
# 1006 "data/maps/PinestampTown/scripts.pory"
	delay 8
# 1007 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8008, PinestampTown_Movement_FromSecondToFirst
	goto PinestampTown_EventScript_MoveUp_1

PinestampTown_EventScript_MoveUp_5:
# 1010 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8009
# 1011 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8009, PinestampTown_Movement_FromThirdToSecond
	goto PinestampTown_EventScript_MoveUp_4

PinestampTown_EventScript_MoveUp_8:
# 1018 "data/maps/PinestampTown/scripts.pory"
	addobject VAR_0x8004
# 1019 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8004, PinestampTown_Movement_ThirdInTheQueue
# 1020 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x800A, VAR_0x8004
	goto PinestampTown_EventScript_MoveUp_7


# 1026 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_ToTheCounter:
# 1027 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1027 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1027 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1027 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1027 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1027 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1028 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1028 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1028 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1029 "data/maps/PinestampTown/scripts.pory"
	face_up
	step_end

# 1032 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_SecondInTheQueue:
# 1033 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1033 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1033 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1033 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1033 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1033 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1034 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1035 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1038 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_ThirdInTheQueue:
# 1039 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1039 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1039 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1039 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1039 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1039 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1040 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1043 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_FromThirdToSecond:
# 1044 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1045 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1048 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_FromSecondToFirst:
# 1049 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1049 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1050 "data/maps/PinestampTown/scripts.pory"
	face_up
	step_end

# 1053 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_LeaveTheCounter:
# 1054 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1054 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1054 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1054 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1054 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1054 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
	step_end

PinestampTown_EventScript_CalledToTheGate::
# 1063 "data/maps/PinestampTown/scripts.pory"
	lockall
# 1064 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 0
# 1065 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 1066 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
# 1067 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1068 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CalledToTheGate_Text_0
# 1069 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1070 "data/maps/PinestampTown/scripts.pory"
	hidefollower
# 1071 "data/maps/PinestampTown/scripts.pory"
	warp MAP_PINESTAMP_TOWN, 16, 13
# 1072 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1073 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end


PinestampTown_EventScript_Thanks::
# 1078 "data/maps/PinestampTown/scripts.pory"
	lockall
# 1079 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 0
# 1080 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 1081 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1082 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 1083 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_0
# 1084 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_BAKER, Common_Movement_WalkInPlaceFasterDown
# 1085 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1086 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_1
# 1087 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_BEEKEEPER, Common_Movement_WalkInPlaceFasterLeft
# 1088 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1089 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_2
# 1090 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_COLLECTOR, PinestampTown_EventScript_Thanks_Movement_0
# 1091 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1092 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_3
# 1093 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_SENG, Common_Movement_WalkInPlaceFasterDown
# 1094 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1095 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_4
# 1096 "data/maps/PinestampTown/scripts.pory"
	givedecoration DECOR_GOLD_SHIELD
# 1097 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1098 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampTown_EventScript_Thanks_2
PinestampTown_EventScript_Thanks_1:
# 1101 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HoldFestival
# 1102 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_6
# 1103 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_7
# 1104 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1105 "data/maps/PinestampTown/scripts.pory"
	warp MAP_PINESTAMP_TOWN, 16, 13
# 1106 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1107 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Thanks_2:
# 1099 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_5
	goto PinestampTown_EventScript_Thanks_1


PinestampTown_EventScript_ShowJudge::
# 1113 "data/maps/PinestampTown/scripts.pory"
	lock
# 1114 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 1115 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_IsShieldOwed
# 1116 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_ShowJudge_2
PinestampTown_EventScript_ShowJudge_1:
# 1125 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetShow
# 1126 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1127 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_COUNT, PinestampTown_EventScript_ShowJudge_6
# 1131 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_GROWN, PinestampTown_EventScript_ShowJudge_7
# 1133 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_COOKED, PinestampTown_EventScript_ShowJudge_8
# 1136 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_5
PinestampTown_EventScript_ShowJudge_4:
# 1138 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_6, MSGBOX_YESNO
# 1139 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1140 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_ShowJudge_13
# 1145 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SCREEN_SHOW
# 1146 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1147 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenScreen
# 1148 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1149 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GOOD_NONE
	goto_if_eq PinestampTown_EventScript_ShowJudge_16
# 1154 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1155 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_JudgeShow
# 1156 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1157 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_8
# 1158 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1159 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 1160 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
# 1161 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1162 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 1163 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_ROSETTE_FIRST, PinestampTown_EventScript_ShowJudge_20
# 1167 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_ROSETTE_SECOND, PinestampTown_EventScript_ShowJudge_21
# 1172 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1173 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_11
# 1174 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
PinestampTown_EventScript_ShowJudge_18:
# 1176 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1177 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
# 1178 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_12
# 1179 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_2:
# 1117 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_0
# 1118 "data/maps/PinestampTown/scripts.pory"
	givedecoration DECOR_GOLD_SHIELD
# 1119 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1120 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HoldFestival
# 1121 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampTown_EventScript_ShowJudge_10
	goto PinestampTown_EventScript_ShowJudge_1

PinestampTown_EventScript_ShowJudge_6:
# 1128 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_2
# 1129 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_7:
# 1132 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_3
	goto PinestampTown_EventScript_ShowJudge_4

PinestampTown_EventScript_ShowJudge_8:
# 1134 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_4
	goto PinestampTown_EventScript_ShowJudge_4

PinestampTown_EventScript_ShowJudge_10:
# 1122 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_1
	goto PinestampTown_EventScript_ShowJudge_1

PinestampTown_EventScript_ShowJudge_13:
# 1141 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_7
# 1142 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_16:
# 1150 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_7
# 1151 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_20:
# 1164 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 1165 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_9
# 1166 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
	goto PinestampTown_EventScript_ShowJudge_18

PinestampTown_EventScript_ShowJudge_21:
# 1168 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1169 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_10
# 1170 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
	goto PinestampTown_EventScript_ShowJudge_18


PinestampTown_EventScript_ScoopGoldeen:
# 1185 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 1186 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_0, MSGBOX_YESNO
PinestampTown_EventScript_ScoopGoldeen_2:
# 1187 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ScoopGoldeen_3
PinestampTown_EventScript_ScoopGoldeen_1:
# 1199 "data/maps/PinestampTown/scripts.pory"
	hidemoneybox
	return

PinestampTown_EventScript_ScoopGoldeen_3:
# 1188 "data/maps/PinestampTown/scripts.pory"
	checkmoney ALLOTMENT_SCOOP_PRICE
# 1189 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_ScoopGoldeen_6
# 1193 "data/maps/PinestampTown/scripts.pory"
	removemoney ALLOTMENT_SCOOP_PRICE
# 1194 "data/maps/PinestampTown/scripts.pory"
	updatemoneybox
# 1195 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
# 1196 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ScoopOnce
# 1197 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_2, MSGBOX_YESNO
	goto PinestampTown_EventScript_ScoopGoldeen_2

PinestampTown_EventScript_ScoopGoldeen_6:
# 1190 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_1
	goto PinestampTown_EventScript_ScoopGoldeen_1


PinestampTown_EventScript_ScoopOnce:
# 1204 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 0
# 1205 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_RESULT, YES
PinestampTown_EventScript_ScoopOnce_2:
# 1206 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ScoopOnce_3
PinestampTown_EventScript_ScoopOnce_1:
# 1224 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_StopScooping
# 1225 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1226 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SCOOP_BEST, PinestampTown_EventScript_ScoopOnce_7
# 1233 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SCOOP_GOOD, PinestampTown_EventScript_ScoopOnce_8
# 1238 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_6
# 1239 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_FRESH_WATER
# 1240 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_NoRoomForPrize
PinestampTown_EventScript_ScoopOnce_5:
	return

PinestampTown_EventScript_ScoopOnce_3:
# 1207 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ScoopOnce_Text_0
# 1208 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1209 "data/maps/PinestampTown/scripts.pory"
	delay 30
# 1210 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Scoop
# 1211 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_ScoopOnce_11
# 1216 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_BUBBLE
# 1217 "data/maps/PinestampTown/scripts.pory"
	addvar VAR_0x8005, 1
# 1218 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, 5
	goto_if_eq PinestampTown_EventScript_ScoopOnce_14
# 1221 "data/maps/PinestampTown/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8005
# 1222 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_2, MSGBOX_YESNO
	goto PinestampTown_EventScript_ScoopOnce_2

PinestampTown_EventScript_ScoopOnce_7:
# 1227 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 1228 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ScoopOnce_Text_3
# 1229 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1230 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1231 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_4
# 1232 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_WinGoldeen
	goto PinestampTown_EventScript_ScoopOnce_5

PinestampTown_EventScript_ScoopOnce_8:
# 1234 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_5
# 1235 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_NET_BALL
# 1236 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_NoRoomForPrize
	goto PinestampTown_EventScript_ScoopOnce_5

PinestampTown_EventScript_ScoopOnce_11:
# 1212 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_SCRATCH
# 1213 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_1
	return

PinestampTown_EventScript_ScoopOnce_14:
	goto PinestampTown_EventScript_ScoopOnce_1


PinestampTown_EventScript_NoRoomForPrize:
# 1246 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_NoRoomForPrize_2
PinestampTown_EventScript_NoRoomForPrize_1:
	return

PinestampTown_EventScript_NoRoomForPrize_2:
# 1247 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_NoRoomForPrize_Text_0
	goto PinestampTown_EventScript_NoRoomForPrize_1


PinestampTown_EventScript_WinGoldeen:
# 1253 "data/maps/PinestampTown/scripts.pory"
	givemon SPECIES_GOLDEEN, 20
# 1254 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1255 "data/maps/PinestampTown/scripts.pory"
	case MON_GIVEN_TO_PARTY, PinestampTown_EventScript_WinGoldeen_3
# 1260 "data/maps/PinestampTown/scripts.pory"
	case MON_GIVEN_TO_PC, PinestampTown_EventScript_WinGoldeen_4
# 1266 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_WinGoldeen_Text_2
PinestampTown_EventScript_WinGoldeen_1:
	return

PinestampTown_EventScript_WinGoldeen_3:
# 1256 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1257 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_WinGoldeen_Text_0
# 1258 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1259 "data/maps/PinestampTown/scripts.pory"
	waitmessage
	goto PinestampTown_EventScript_WinGoldeen_1

PinestampTown_EventScript_WinGoldeen_4:
# 1261 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1262 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_WinGoldeen_Text_1
# 1263 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1264 "data/maps/PinestampTown/scripts.pory"
	waitmessage
	goto PinestampTown_EventScript_WinGoldeen_1


PinestampTown_EventScript_SetUpMarket::
# 1275 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 9, 0x300, TRUE
# 1276 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 9, 0x301, TRUE
# 1277 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 9, 0x302, TRUE
# 1278 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 10, 0x308, TRUE
# 1279 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 10, 0x309, TRUE
# 1280 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 10, 0x30A, TRUE
# 1281 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 14, 0x2A0, FALSE
# 1282 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 14, 0x2A1, FALSE
# 1283 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 14, 0x2A2, FALSE
# 1284 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 14, 0x330, FALSE
# 1285 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 14, 0x331, FALSE
# 1286 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 14, 0x332, FALSE
# 1287 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 14, 0x310, FALSE
# 1288 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 14, 0x311, FALSE
# 1289 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 14, 0x312, FALSE
# 1290 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 14, 0x350, FALSE
# 1291 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 14, 0x351, FALSE
# 1292 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 14, 0x352, FALSE
# 1293 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 15, 0x2A8, TRUE
# 1294 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 15, 0x2A9, TRUE
# 1295 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 15, 0x2AA, TRUE
# 1296 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 15, 0x338, TRUE
# 1297 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 15, 0x339, TRUE
# 1298 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 15, 0x33A, TRUE
# 1299 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 15, 0x318, TRUE
# 1300 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 15, 0x319, TRUE
# 1301 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 15, 0x31A, TRUE
# 1302 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 15, 0x358, TRUE
# 1303 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 15, 0x359, TRUE
# 1304 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 15, 0x35A, TRUE
# 1305 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 16, 0x2B0, TRUE
# 1306 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 16, 0x2B1, FALSE
# 1307 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 16, 0x2B2, TRUE
# 1308 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 16, 0x340, TRUE
# 1309 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 16, 0x341, FALSE
# 1310 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 16, 0x342, TRUE
# 1311 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 16, 0x320, TRUE
# 1312 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 16, 0x321, FALSE
# 1313 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 16, 0x322, TRUE
# 1314 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 16, 0x360, TRUE
# 1315 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 16, 0x361, FALSE
# 1316 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 16, 0x362, TRUE
# 1317 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 17, 0x2B8, TRUE
# 1318 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 17, 0x2B9, TRUE
# 1319 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 17, 0x2BA, TRUE
# 1320 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 17, 0x348, TRUE
# 1321 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 17, 0x349, TRUE
# 1322 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 17, 0x34A, TRUE
# 1323 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 17, 0x328, TRUE
# 1324 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 17, 0x329, TRUE
# 1325 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 17, 0x32A, TRUE
# 1326 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 17, 0x368, TRUE
# 1327 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 17, 0x369, TRUE
# 1328 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 17, 0x36A, TRUE
# 1329 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 21, 0x2C0, FALSE
# 1330 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 21, 0x2C1, FALSE
# 1331 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 21, 0x2C2, FALSE
# 1332 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 21, 0x2E0, FALSE
# 1333 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 21, 0x2E1, FALSE
# 1334 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 21, 0x2E2, FALSE
# 1335 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 22, 0x2C8, TRUE
# 1336 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 22, 0x2C9, TRUE
# 1337 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 22, 0x2CA, TRUE
# 1338 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 22, 0x296, FALSE
# 1339 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 22, 0x297, FALSE
# 1340 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 22, 0x2E6, FALSE
# 1341 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 22, 0x2E7, FALSE
# 1342 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 22, 0x2E8, TRUE
# 1343 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 22, 0x2E9, TRUE
# 1344 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 22, 0x2EA, TRUE
# 1345 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 23, 0x2D0, TRUE
# 1346 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 23, 0x2D1, FALSE
# 1347 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 23, 0x2D2, TRUE
# 1348 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 23, 0x29E, FALSE
# 1349 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 23, 0x29F, FALSE
# 1350 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 23, 0x2EE, FALSE
# 1351 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 23, 0x2EF, FALSE
# 1352 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 23, 0x2F0, TRUE
# 1353 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 23, 0x2F1, FALSE
# 1354 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 23, 0x2F2, TRUE
# 1355 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 24, 0x2D8, TRUE
# 1356 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 24, 0x2D9, TRUE
# 1357 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 24, 0x2DA, TRUE
# 1358 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 24, 0x2A6, TRUE
# 1359 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 24, 0x2A7, TRUE
# 1360 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 24, 0x2F6, TRUE
# 1361 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 24, 0x2F7, TRUE
# 1362 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 24, 0x2F8, TRUE
# 1363 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 24, 0x2F9, TRUE
# 1364 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 24, 0x2FA, TRUE
	return


# 579 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_0:
# 579 "data/maps/PinestampTown/scripts.pory"
	walk_right
	step_end

# 584 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_1:
# 584 "data/maps/PinestampTown/scripts.pory"
	walk_left
	step_end

# 588 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_2:
# 588 "data/maps/PinestampTown/scripts.pory"
	walk_up
	step_end

# 592 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_3:
# 592 "data/maps/PinestampTown/scripts.pory"
	walk_down
	step_end

# 865 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Pitch_Movement_0:
# 865 "data/maps/PinestampTown/scripts.pory"
	walk_fast_right
	step_end

# 867 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Pitch_Movement_1:
# 867 "data/maps/PinestampTown/scripts.pory"
	walk_fast_left
	step_end

# 1090 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Thanks_Movement_0:
# 1090 "data/maps/PinestampTown/scripts.pory"
	jump_in_place_right
# 1090 "data/maps/PinestampTown/scripts.pory"
	jump_in_place_right
	step_end

PinestampTown_EventScript_TownSign_Text_0:
# 82 "data/maps/PinestampTown/scripts.pory"
	.string "Pinestamp Town\n"
	.string "“A quiet town among the pines.”$"

PinestampTown_EventScript_Npc1_Text_0:
# 86 "data/maps/PinestampTown/scripts.pory"
	.string "The pine trees keep Pinestamp cool,\n"
	.string "even in the dry season.$"

PinestampTown_EventScript_Npc2_Text_0:
# 90 "data/maps/PinestampTown/scripts.pory"
	.string "Bug Pokémon love pine sap. Check the\n"
	.string "trees around town for a surprise!$"

PinestampTown_EventScript_Npc3_Text_0:
# 94 "data/maps/PinestampTown/scripts.pory"
	.string "Most Trainers pass straight through on\n"
	.string "their way somewhere else. Stop and\l"
	.string "smell the pines, I say.$"

PinestampTown_EventScript_Gardener_Text_0:
# 99 "data/maps/PinestampTown/scripts.pory"
	.string "Look at these poor flowers. What they\n"
	.string "need is a bit of mulch, but nobody in\l"
	.string "Pinestamp sells any!\p"
	.string "I've heard there's someone selling it\n"
	.string "over near Changu City. I bet it'd do\l"
	.string "wonders for your crops, too.$"

PinestampTown_EventScript_Greengrocer_Text_0:
# 111 "data/maps/PinestampTown/scripts.pory"
	.string "We did it! One big stall, and not a thing\n"
	.string "left on his that anybody wants. Go and\l"
	.string "tell him so!$"

PinestampTown_EventScript_Greengrocer_Text_1:
# 113 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Co-op! Every\n"
	.string "stall on the green, all in it together.\p"
	.string "Sold today: {STR_VAR_1}\n"
	.string "Needed: {STR_VAR_2}$"

PinestampTown_EventScript_Greengrocer_Text_2:
# 116 "data/maps/PinestampTown/scripts.pory"
	.string "Happy harvest! Pak choi, tomatoes,\n"
	.string "carrots! There's a lantern over every\l"
	.string "one of them.$"

PinestampTown_EventScript_Greengrocer_Text_3:
# 118 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Anybody?\n"
	.string "They've all gone across the lane. He's\l"
	.string "asking half what I am.$"

PinestampTown_EventScript_Greengrocer_Text_4:
# 122 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! And if you\n"
	.string "want to try selling your own, that pitch\l"
	.string "across the lane is yours now. We all\l"
	.string "agreed.$"

PinestampTown_EventScript_Greengrocer_Text_5:
# 124 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Everything\n"
	.string "on this stall grew right here in\l"
	.string "Pinestamp.$"

PinestampTown_EventScript_Greengrocer_Text_6:
# 136 "data/maps/PinestampTown/scripts.pory"
	.string "You've got a bed at the allotments,\n"
	.string "haven't you? What can I do for you?$"

PinestampTown_EventScript_Greengrocer_Text_7:
# 138 "data/maps/PinestampTown/scripts.pory"
	.string "Good to see you, partner! What'll it be?$"

PinestampTown_EventScript_Greengrocer_Text_8:
# 146 "data/maps/PinestampTown/scripts.pory"
	.string "I'll take nearly anything you can grow,\n"
	.string "and veg boxes too. But your farm\l"
	.string "store's got nothing for me today.$"

PinestampTown_EventScript_Greengrocer_Text_9:
# 152 "data/maps/PinestampTown/scripts.pory"
	.string "I sell them in packs of six. Which would\n"
	.string "you like?$"

PinestampTown_EventScript_Greengrocer_Text_10:
# 155 "data/maps/PinestampTown/scripts.pory"
	.string "See you next market day!$"

PinestampTown_EventScript_Baker_Text_0:
# 167 "data/maps/PinestampTown/scripts.pory"
	.string "Bread, still warm! I've been baking since\n"
	.string "four this morning.$"

PinestampTown_EventScript_Baker_Text_1:
# 169 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Bakery! The\n"
	.string "ovens came at last, so it's fresh bread\l"
	.string "every day now.$"

PinestampTown_EventScript_Baker_Text_2:
# 173 "data/maps/PinestampTown/scripts.pory"
	.string "Mind the crumbs!$"

PinestampTown_EventScript_Baker_Text_3:
# 185 "data/maps/PinestampTown/scripts.pory"
	.string "There you are! I kept some toast back\n"
	.string "for you.$"

PinestampTown_EventScript_Baker_Text_4:
# 193 "data/maps/PinestampTown/scripts.pory"
	.string "He's made me an offer for the bakery.\n"
	.string "It's a lot of money. I said I'd think\l"
	.string "about it, and I haven't slept since.$"

PinestampTown_EventScript_Baker_Text_5:
# 194 "data/maps/PinestampTown/scripts.pory"
	.string "Zigzagoon, Pikachu, Meowth! I've been\n"
	.string "painting masks since Monday. The\l"
	.string "bread's under the counter, if you want\l"
	.string "some.$"

PinestampTown_EventScript_Baker_Text_6:
# 195 "data/maps/PinestampTown/scripts.pory"
	.string "Co-op bread, still warm! I've never sold\n"
	.string "so much in one morning!$"

PinestampTown_EventScript_Baker_Text_7:
# 197 "data/maps/PinestampTown/scripts.pory"
	.string "Two new ovens, and I've already run out\n"
	.string "of flour. If you ever grow wheat or\l"
	.string "pumpkins, keep some for me.$"

PinestampTown_EventScript_Baker_Text_8:
# 198 "data/maps/PinestampTown/scripts.pory"
	.string "I've got the bread and I've got the\n"
	.string "customers. What I haven't got is enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Baker_Text_9:
# 211 "data/maps/PinestampTown/scripts.pory"
	.string "Wheat, flour, pumpkins, or anything\n"
	.string "you've baked yourself. Bring them to me!\l"
	.string "I pay better than the greengrocer.$"

PinestampTown_EventScript_HoneySeller_Text_0:
# 250 "data/maps/PinestampTown/scripts.pory"
	.string "The jam is my own recipe, dear. The\n"
	.string "honey is all Combee's work.$"

PinestampTown_EventScript_HoneySeller_Text_1:
# 253 "data/maps/PinestampTown/scripts.pory"
	.string "Take care, dear.$"

PinestampTown_EventScript_HoneySeller_Text_2:
# 255 "data/maps/PinestampTown/scripts.pory"
	.string "My Combee like to stretch their wings\n"
	.string "on the green. Come and see my stall on\l"
	.string "market day, dear.$"

PinestampTown_EventScript_HoneySeller_Text_3:
# 269 "data/maps/PinestampTown/scripts.pory"
	.string "He says my stall would look lovely in a\n"
	.string "museum, dear. Such nice manners. I\l"
	.string "nearly threw a jar at him.$"

PinestampTown_EventScript_HoneySeller_Text_4:
# 270 "data/maps/PinestampTown/scripts.pory"
	.string "Candyfloss, dear! It's only sugar and\n"
	.string "air, but the Combee are furious about\l"
	.string "it. I've still got the honey.$"

PinestampTown_EventScript_HoneySeller_Text_5:
# 271 "data/maps/PinestampTown/scripts.pory"
	.string "It's all one stall today, dear! I've sold\n"
	.string "two loaves and a kueh, and I don't even\l"
	.string "bake.$"

PinestampTown_EventScript_HoneySeller_Text_6:
# 273 "data/maps/PinestampTown/scripts.pory"
	.string "Combee know every flower in town, dear.\n"
	.string "They speak very highly of your beds.$"

PinestampTown_EventScript_HoneySeller_Text_7:
# 274 "data/maps/PinestampTown/scripts.pory"
	.string "All day with honey, and do you know what\n"
	.string "I want for my tea? A good sharp pickle.$"

PinestampTown_EventScript_HoneySeller_Text_8:
# 287 "data/maps/PinestampTown/scripts.pory"
	.string "I need strawberries, dear, or jam if\n"
	.string "you've made some. And I'm very fond of\l"
	.string "pickles.$"

PinestampTown_EventScript_Florist_Text_0:
# 307 "data/maps/PinestampTown/scripts.pory"
	.string "It's Goldeen instead of geraniums\n"
	.string "today! They're much harder to arrange.$"

PinestampTown_EventScript_Florist_Text_1:
# 309 "data/maps/PinestampTown/scripts.pory"
	.string "I've tied a flower to every bag the\n"
	.string "Co-op's sold today. I've nearly run out\l"
	.string "of flowers!$"

PinestampTown_EventScript_Florist_Text_2:
# 311 "data/maps/PinestampTown/scripts.pory"
	.string "I pick them before sunrise, while\n"
	.string "they're still cool. That way they last\l"
	.string "all week.$"

PinestampTown_EventScript_Florist_Text_3:
# 315 "data/maps/PinestampTown/scripts.pory"
	.string "I've got plants in pots today, too. They\n"
	.string "like it indoors. What'll it be?$"

PinestampTown_EventScript_Florist_Text_4:
# 318 "data/maps/PinestampTown/scripts.pory"
	.string "Scoop Goldeen$"

PinestampTown_EventScript_Florist_Text_5:
# 320 "data/maps/PinestampTown/scripts.pory"
	.string "Buy plants$"

PinestampTown_EventScript_Florist_Text_6:
# 321 "data/maps/PinestampTown/scripts.pory"
	.string "Sell produce$"

PinestampTown_EventScript_Florist_Text_7:
# 322 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing$"

PinestampTown_EventScript_Florist_Text_8:
# 330 "data/maps/PinestampTown/scripts.pory"
	.string "Pick one you'd like to wake up to!$"

PinestampTown_EventScript_Florist_Text_9:
# 336 "data/maps/PinestampTown/scripts.pory"
	.string "Do you grow wheat? I could use some\n"
	.string "straw, and I can never find enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Florist_Text_10:
# 341 "data/maps/PinestampTown/scripts.pory"
	.string "Thanks for stopping by!$"

PinestampTown_EventScript_SatayGriller_Text_0:
# 349 "data/maps/PinestampTown/scripts.pory"
	.string "Festival satay! It's the same as the\n"
	.string "other satay, but there's a lantern over\l"
	.string "it, so it's two sticks for your trouble.$"

PinestampTown_EventScript_SatayGriller_Text_1:
# 352 "data/maps/PinestampTown/scripts.pory"
	.string "The secret is in the peanut sauce. No, I\n"
	.string "won't tell you what it is!$"

PinestampTown_EventScript_CoconutSeller_Text_0:
# 357 "data/maps/PinestampTown/scripts.pory"
	.string "I've been here since six this morning\n"
	.string "and I'm staying until midnight. I've had\l"
	.string "eleven coconuts.$"

PinestampTown_EventScript_CoconutSeller_Text_1:
# 360 "data/maps/PinestampTown/scripts.pory"
	.string "Fresh coconut! Fresh sugarcane juice!\n"
	.string "Nothing beats it in the dry season.$"

PinestampTown_EventScript_KuehSeller_Text_0:
# 368 "data/maps/PinestampTown/scripts.pory"
	.string "Co-op kueh, in every colour!\n"
	.string "Grandmother says it's about time we all\l"
	.string "got organised.$"

PinestampTown_EventScript_KuehSeller_Text_1:
# 370 "data/maps/PinestampTown/scripts.pory"
	.string "Festival kueh! Grandmother's allowed me\n"
	.string "one new colour. She's calling it a trial.$"

PinestampTown_EventScript_KuehSeller_Text_2:
# 372 "data/maps/PinestampTown/scripts.pory"
	.string "Kueh in every colour! It's my\n"
	.string "grandmother's recipe, so I'm not allowed\l"
	.string "to change a thing.$"

PinestampTown_EventScript_KuehSeller_Text_3:
# 378 "data/maps/PinestampTown/scripts.pory"
	.string "What can I do for you?$"

PinestampTown_EventScript_KuehSeller_Text_4:
# 384 "data/maps/PinestampTown/scripts.pory"
	.string "She was strict about the sweetcorn and\n"
	.string "the pumpkin, too. They have to be local.\l"
	.string "Do you grow any?$"

PinestampTown_EventScript_KuehSeller_Text_5:
# 389 "data/maps/PinestampTown/scripts.pory"
	.string "Grandmother says hello!$"

PinestampTown_EventScript_ShavedIceSeller_Text_0:
# 397 "data/maps/PinestampTown/scripts.pory"
	.string "Shaved ice! I've put edible glitter on\n"
	.string "it. I've put it on me as well, by\l"
	.string "accident.$"

PinestampTown_EventScript_ShavedIceSeller_Text_1:
# 400 "data/maps/PinestampTown/scripts.pory"
	.string "Shaved ice! Eat it quickly. In this heat,\n"
	.string "it's a race!$"

PinestampTown_EventScript_Shopper1_Text_0:
# 408 "data/maps/PinestampTown/scripts.pory"
	.string "Who needs that other stall? I've bought\n"
	.string "one of everything from the Co-op, and\l"
	.string "I'm going round again!$"

PinestampTown_EventScript_Shopper1_Text_1:
# 410 "data/maps/PinestampTown/scripts.pory"
	.string "Two cabbages for the price of half a\n"
	.string "cabbage! I don't know how they do it. I\l"
	.string "haven't asked.$"

PinestampTown_EventScript_Shopper1_Text_2:
# 414 "data/maps/PinestampTown/scripts.pory"
	.string "I came for the satay. Then I smelled the\n"
	.string "bread. Now I can't decide!$"

PinestampTown_EventScript_Shopper2_Text_0:
# 421 "data/maps/PinestampTown/scripts.pory"
	.string "I bought a carrot over there last time.\n"
	.string "It didn't taste of anything! I'm\l"
	.string "sticking to the Co-op.$"

PinestampTown_EventScript_Shopper2_Text_1:
# 423 "data/maps/PinestampTown/scripts.pory"
	.string "It's all so cheap! And it's local. It says\n"
	.string "so on the box, look.$"

PinestampTown_EventScript_Shopper2_Text_2:
# 427 "data/maps/PinestampTown/scripts.pory"
	.string "I come up from Changu City every market\n"
	.string "day. You can't get jam like this at a\l"
	.string "Poké Mart.$"

PinestampTown_EventScript_Shopper3_Text_0:
# 432 "data/maps/PinestampTown/scripts.pory"
	.string "Open until midnight, and lanterns all\n"
	.string "round the green! I'm staying until\l"
	.string "somebody sweeps me up.$"

PinestampTown_EventScript_Shopper3_Text_1:
# 435 "data/maps/PinestampTown/scripts.pory"
	.string "Wednesdays and Saturdays, six in the\n"
	.string "morning until eight at night. I haven't\l"
	.string "missed a market in years.$"

PinestampTown_EventScript_SurplusMat_Text_0:
# 441 "data/maps/PinestampTown/scripts.pory"
	.string "“Allotment surplus. Pay what you like.”\p"
	.string "Somebody's been and bought nearly all\n"
	.string "of it already.$"

PinestampTown_EventScript_PackedStall_Text_0:
# 449 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Market days: Wednesday and Saturday,\n"
	.string "6 AM to 8 PM”$"

PinestampTown_EventScript_TycoonOnGreen_Text_0:
# 604 "data/maps/PinestampTown/scripts.pory"
	.string "I've got my eye on that pitch across\n"
	.string "the lane. Next market day, partner!\l"
	.string "Bring everything you can carry.$"

PinestampTown_EventScript_Offer_Text_0:
# 616 "data/maps/PinestampTown/scripts.pory"
	.string "So you're the one who grows all this!\n"
	.string "Carrots with the mud still on them.\l"
	.string "People in Juran City would pay extra for\l"
	.string "that mud.$"

PinestampTown_EventScript_Offer_Text_1:
# 618 "data/maps/PinestampTown/scripts.pory"
	.string "The name's {STR_VAR_1}.\n"
	.string "Tycoon {STR_VAR_1}, they call me.\p"
	.string "They're very kind. I'm in hotels, mostly.\p"
	.string "This is my new venture. Grand Table!\n"
	.string "“From our field to your table.” All it\l"
	.string "needs is a field.$"

PinestampTown_EventScript_Offer_Text_2:
# 619 "data/maps/PinestampTown/scripts.pory"
	.string "So here's my offer. I'll buy up to 30 of\n"
	.string "any crop you grow, at every market, for\l"
	.string "a quarter more than full price.\p"
	.string "It doesn't matter what the stalls say\n"
	.string "they've had enough of. I never have\l"
	.string "enough.$"

PinestampTown_EventScript_Offer_Text_3:
# 620 "data/maps/PinestampTown/scripts.pory"
	.string "It's all in the contract. There's a little\n"
	.string "small print, but there always is! Don't\l"
	.string "trouble yourself with it.\p"
	.string "What do you say? Partners?$"

PinestampTown_EventScript_Offer_Text_4:
# 622 "data/maps/PinestampTown/scripts.pory"
	.string "Changed your mind? Nobody's counting!\n"
	.string "The offer stands. Up to 30 of any crop,\l"
	.string "at every market, and a quarter more\l"
	.string "than full price.$"

PinestampTown_EventScript_Offer_Text_5:
# 623 "data/maps/PinestampTown/scripts.pory"
	.string "So, what do you say? Partners?$"

PinestampTown_EventScript_Offer_Text_6:
# 628 "data/maps/PinestampTown/scripts.pory"
	.string "Not today? Quite right. Never sign\n"
	.string "anything on an empty stomach.\p"
	.string "I'll ask you again. I'm a very patient\n"
	.string "man.$"

PinestampTown_EventScript_Offer_Text_7:
# 635 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} signed the contract with\n"
	.string "Grand Table.$"

PinestampTown_EventScript_Offer_Text_8:
# 638 "data/maps/PinestampTown/scripts.pory"
	.string "Splendid! Keep the pen. You'll find we\n"
	.string "look after our growers.$"

PinestampTown_EventScript_Tycoon_Text_0:
# 654 "data/maps/PinestampTown/scripts.pory"
	.string "No hard feelings about the contract! I\n"
	.string "never hold a grudge. They don't pay\l"
	.string "anything.$"

PinestampTown_EventScript_TycoonPartner_Text_0:
# 665 "data/maps/PinestampTown/scripts.pory"
	.string "There's my favourite grower! What have\n"
	.string "you got for me today?$"

PinestampTown_EventScript_TycoonPartner_Text_1:
# 667 "data/maps/PinestampTown/scripts.pory"
	.string "Ah, partner. The price has come down a\n"
	.string "little, I'm afraid. A fifth under the\l"
	.string "market. It's all there on page four, in\l"
	.string "the small print.$"

PinestampTown_EventScript_TycoonPartner_Text_2:
# 671 "data/maps/PinestampTown/scripts.pory"
	.string "Sell crops$"

PinestampTown_EventScript_TycoonPartner_Text_3:
# 673 "data/maps/PinestampTown/scripts.pory"
	.string "Look at the ledger$"

PinestampTown_EventScript_TycoonPartner_Text_4:
# 675 "data/maps/PinestampTown/scripts.pory"
	.string "End the contract$"

PinestampTown_EventScript_TycoonPartner_Text_5:
# 683 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing left in that store of yours? I\n"
	.string "take crops, fresh from the ground, up\l"
	.string "to 30 of each. Do grow faster!$"

PinestampTown_EventScript_TycoonPartner_Text_6:
# 686 "data/maps/PinestampTown/scripts.pory"
	.string "A pleasure, as always.$"

PinestampTown_EventScript_TycoonPartner_Text_7:
# 691 "data/maps/PinestampTown/scripts.pory"
	.string "End it? My dear partner! Who else is\n"
	.string "going to pay you for all those carrots?\p"
	.string "You're quite sure?$"

PinestampTown_EventScript_TycoonPartner_Text_8:
# 698 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} tore up the contract!$"

PinestampTown_EventScript_TycoonPartner_Text_9:
# 701 "data/maps/PinestampTown/scripts.pory"
	.string "Well! That was only a copy, but I do take\n"
	.string "the point.\p"
	.string "It's a small town, you know. I wonder\n"
	.string "whether they'll have you back.$"

PinestampTown_EventScript_TycoonPartner_Text_10:
# 703 "data/maps/PinestampTown/scripts.pory"
	.string "I thought so. You've a head for\n"
	.string "business.$"

PinestampTown_EventScript_TycoonPartner_Text_11:
# 706 "data/maps/PinestampTown/scripts.pory"
	.string "Any time. My door's always open. It's a\n"
	.string "stall, you see.$"

PinestampTown_EventScript_Ledger_Text_0:
# 713 "data/maps/PinestampTown/scripts.pory"
	.string "The tycoon turns round to shake a\n"
	.string "customer's hand. The ledger's lying open\l"
	.string "next to the pumpkins.$"

PinestampTown_EventScript_Ledger_Text_1:
# 714 "data/maps/PinestampTown/scripts.pory"
	.string "“Carrots, 900. Cabbages, 600. In by air.\n"
	.string "Collect from Changu Airport, crates by\l"
	.string "the trucks.”$"

PinestampTown_EventScript_Ledger_Text_2:
# 715 "data/maps/PinestampTown/scripts.pory"
	.string "“Labels, GROWN IN PINESTAMP: 5,000.\n"
	.string "To go on before the van leaves.”$"

PinestampTown_EventScript_Ledger_Text_3:
# 716 "data/maps/PinestampTown/scripts.pory"
	.string "“Paid to T., for loading and for hands.”\p"
	.string "“Paid to farms in Pinestamp, not\n"
	.string "counting {PLAYER}: ¥0.”$"

PinestampTown_EventScript_Ledger_Text_4:
# 719 "data/maps/PinestampTown/scripts.pory"
	.string "Admiring my handwriting? Everybody\n"
	.string "does.$"

PinestampTown_EventScript_TycoonShowdown_Text_0:
# 728 "data/maps/PinestampTown/scripts.pory"
	.string "A co-op! All the little stalls in one big\n"
	.string "one. How charming.\p"
	.string "I give it until lunchtime. I've been\n"
	.string "doing this for a very long time.$"

PinestampTown_EventScript_TycoonShowdown_Text_1:
# 732 "data/maps/PinestampTown/scripts.pory"
	.string "Not one carrot since ten o'clock. Not\n"
	.string "one! Do you know how long it is since\l"
	.string "anybody outsold me at my own table?$"

PinestampTown_EventScript_TycoonShowdown_Text_2:
# 733 "data/maps/PinestampTown/scripts.pory"
	.string "Let's settle this like business people.\n"
	.string "One battle. If I win, your little Co-op\l"
	.string "packs up and goes home.\p"
	.string "If you win, I do. That's fair, isn't it?\n"
	.string "I'm always fair.$"

PinestampTown_EventScript_TycoonShowdown_Text_3:
# 735 "data/maps/PinestampTown/scripts.pory"
	.string "Take your time. It isn't as if I've got\n"
	.string "any customers.$"

PinestampTown_EventScript_TycoonShowdown_Text_4:
# 741 "data/maps/PinestampTown/scripts.pory"
	.string "Well, well. You drive a hard bargain, and\n"
	.string "you don't even charge for it.\p"
	.string "It's a pretty little town. You're\n"
	.string "welcome to it.$"

PinestampTown_EventScript_TycoonShowdown_Text_5:
# 742 "data/maps/PinestampTown/scripts.pory"
	.string "I've got a hotel to open, and there are\n"
	.string "much bigger tables than this one. Do\l"
	.string "look me up, if you're ever in Juran City.\p"
	.string "I never forget a face that's cost me\n"
	.string "money.$"

PinestampTown_EventScript_TycoonShowdown_Text_6:
# 769 "data/maps/PinestampTown/scripts.pory"
	.string "Grand Table has packed up and gone!$"

PinestampTown_EventScript_TycoonShowdown_Text_7:
# 772 "data/maps/PinestampTown/scripts.pory"
	.string "There's something in the grass, where\n"
	.string "the tycoon was standing.$"

PinestampTown_EventScript_TycoonShowdown_Text_8:
# 775 "data/maps/PinestampTown/scripts.pory"
	.string "“Grand Juran Hotel & Casino.”\n"
	.string "But the sign in Juran City says it\l"
	.string "hasn't opened yet…$"

PinestampTown_EventScript_GrandTableHand_Text_0:
# 790 "data/maps/PinestampTown/scripts.pory"
	.string "Nobody's bought anything for an hour.\n"
	.string "Can I go home now? This apron itches.$"

PinestampTown_EventScript_GrandTableHand_Text_1:
# 792 "data/maps/PinestampTown/scripts.pory"
	.string "You're the one who grows things, right?\n"
	.string "Out of the ground? Huh.\p"
	.string "Talk to the boss if you're selling. I\n"
	.string "only do the stacking.$"

PinestampTown_EventScript_GrandTableHand_Text_2:
# 794 "data/maps/PinestampTown/scripts.pory"
	.string "Grand Table. From our field to your\n"
	.string "table.\p"
	.string "What field? The, er, big one. With the\n"
	.string "plants in it.$"

PinestampTown_EventScript_GrandTable_Text_0:
# 807 "data/maps/PinestampTown/scripts.pory"
	.string "“Grown in Pinestamp”, says the stamp on\n"
	.string "every box. It's all half the price of\l"
	.string "anything on the green.$"

PinestampTown_EventScript_GrandTable_Text_1:
# 812 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Grand Table. From our field to your\n"
	.string "table.”$"

PinestampTown_EventScript_KuehCart_Text_0:
# 820 "data/maps/PinestampTown/scripts.pory"
	.string "“No kueh today. Nobody was buying, so\n"
	.string "we've stayed at home. Grandmother\l"
	.string "sends her love.”$"

PinestampTown_EventScript_Pitch_Text_0:
# 833 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“This pitch is {PLAYER}'s. With love\n"
	.string "from everybody on the green.”$"

PinestampTown_EventScript_Pitch_Text_1:
# 839 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch. Everybody's been already,\n"
	.string "and they all went home with something\l"
	.string "to think about.$"

PinestampTown_EventScript_Pitch_Text_2:
# 843 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch, on the village green. There's\n"
	.string "nothing in the farm store to put on it.$"

PinestampTown_EventScript_Pitch_Text_3:
# 847 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch, on the village green.\n"
	.string "Open up for the day?$"

PinestampTown_EventScript_Pitch_Text_4:
# 910 "data/maps/PinestampTown/scripts.pory"
	.string "Pack up early?$"

PinestampTown_EventScript_Pitch_Text_5:
# 918 "data/maps/PinestampTown/scripts.pory"
	.string "Sold out already? I'll come earlier next\n"
	.string "time!$"

PinestampTown_EventScript_Pitch_Text_6:
# 927 "data/maps/PinestampTown/scripts.pory"
	.string "That's everybody for today!\n"
	.string "{PLAYER} packed up the pitch.$"

PinestampTown_EventScript_Pitch_Text_7:
# 929 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} packed up the pitch.$"

PinestampTown_EventScript_ServeCustomer_Text_0:
# 956 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! All your own work?\n"
	.string "I'll have {STR_VAR_2}, please.$"

PinestampTown_EventScript_ServeCustomer_Text_1:
# 957 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! That's what I came for.\n"
	.string "Make it {STR_VAR_2}!$"

PinestampTown_EventScript_ServeCustomer_Text_2:
# 960 "data/maps/PinestampTown/scripts.pory"
	.string "I came for the lanterns, but…\n"
	.string "{STR_VAR_1}! I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_3:
# 962 "data/maps/PinestampTown/scripts.pory"
	.string "They told me to come here for these.\n"
	.string "{STR_VAR_1}, please! I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_4:
# 964 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3}? That seems fair to\n"
	.string "me.\n"
	.string "{STR_VAR_1}, please. I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_5:
# 968 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! It's a bit dear, though.\n"
	.string "I'd take {STR_VAR_2}, if you'll do\l"
	.string "¥{STR_VAR_3}?$"

PinestampTown_EventScript_ServeCustomer_Text_6:
# 970 "data/maps/PinestampTown/scripts.pory"
	.string "Hmm, {STR_VAR_1}. If I have\n"
	.string "{STR_VAR_2},\n"
	.string "would ¥{STR_VAR_3} do?$"

PinestampTown_EventScript_ServeCustomer_Text_7:
# 973 "data/maps/PinestampTown/scripts.pory"
	.string "You're very kind. I'll tell all my friends!$"

PinestampTown_EventScript_ServeCustomer_Text_8:
# 976 "data/maps/PinestampTown/scripts.pory"
	.string "No? Well, it was worth asking.$"

PinestampTown_EventScript_ServeCustomer_Text_9:
# 981 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3} for {STR_VAR_1}?\n"
	.string "I'd better ask at home first.$"

PinestampTown_EventScript_ServeCustomer_Text_10:
# 982 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! Oh, but I've just\n"
	.string "eaten.\n"
	.string "Never mind.$"

PinestampTown_EventScript_ServeCustomer_Text_11:
# 983 "data/maps/PinestampTown/scripts.pory"
	.string "I'll have another look round, and I\n"
	.string "might come back. I probably won't.$"

PinestampTown_EventScript_ServeCustomer_Text_12:
# 984 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3}? My purse says no. It's\n"
	.string "a very strict purse.$"

PinestampTown_EventScript_CalledToTheGate_Text_0:
# 1068 "data/maps/PinestampTown/scripts.pory"
	.string "The whole green's covered in lanterns\n"
	.string "and bunting!\p"
	.string "Somebody's calling. “{PLAYER}! There\n"
	.string "you are! Over here, by the gate!”$"

PinestampTown_EventScript_Thanks_Text_0:
# 1083 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER}! You took your time. We've\n"
	.string "been standing here since breakfast,\l"
	.string "trying to look surprised.\p"
	.string "It's the harvest festival! We haven't\n"
	.string "had one of these in twenty years.$"

PinestampTown_EventScript_Thanks_Text_1:
# 1086 "data/maps/PinestampTown/scripts.pory"
	.string "There was never anything to celebrate.\n"
	.string "There was one carrot in the\l"
	.string "greengrocer's, and everybody was being\l"
	.string "polite about it.$"

PinestampTown_EventScript_Thanks_Text_2:
# 1089 "data/maps/PinestampTown/scripts.pory"
	.string "Then you came along, dear. And now\n"
	.string "there isn't a stall on the green you\l"
	.string "haven't had a hand in.$"

PinestampTown_EventScript_Thanks_Text_3:
# 1092 "data/maps/PinestampTown/scripts.pory"
	.string "AND you got rid of that tycoon! His\n"
	.string "stamps weren't even real!$"

PinestampTown_EventScript_Thanks_Text_4:
# 1095 "data/maps/PinestampTown/scripts.pory"
	.string "What they're trying to say is thank you.\n"
	.string "So here. We all put something in for it,\l"
	.string "and the carver did the polishing.$"

PinestampTown_EventScript_Thanks_Text_5:
# 1099 "data/maps/PinestampTown/scripts.pory"
	.string "It's a Gold Shield, only you've no room\n"
	.string "left for it at home! I'll leave it with\l"
	.string "the judge. Ask about it on the green\l"
	.string "when you've made some space.$"

PinestampTown_EventScript_Thanks_Text_6:
# 1102 "data/maps/PinestampTown/scripts.pory"
	.string "Hang it up somewhere it'll catch the\n"
	.string "sun.\p"
	.string "Now go on! There are Goldeen to scoop,\n"
	.string "and masks, and a Harvest Show to enter.\l"
	.string "And that pitch of yours is still open, if\l"
	.string "you can't stop working for five minutes.$"

PinestampTown_EventScript_Thanks_Text_7:
# 1103 "data/maps/PinestampTown/scripts.pory"
	.string "I've got to get back. Somebody's got to\n"
	.string "mind the allotments!$"

PinestampTown_EventScript_ShowJudge_Text_0:
# 1117 "data/maps/PinestampTown/scripts.pory"
	.string "Seng left your shield with me. I've been\n"
	.string "giving it a rub with my sleeve.$"

PinestampTown_EventScript_ShowJudge_Text_1:
# 1122 "data/maps/PinestampTown/scripts.pory"
	.string "Still no room for it? I'll hang on to it,\n"
	.string "then. It suits me.$"

PinestampTown_EventScript_ShowJudge_Text_2:
# 1128 "data/maps/PinestampTown/scripts.pory"
	.string "One entry each, I'm afraid! Otherwise\n"
	.string "we'd be here until Sunday. Enjoy the\l"
	.string "lanterns.$"

PinestampTown_EventScript_ShowJudge_Text_3:
# 1132 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, because I'm the oldest and\l"
	.string "nobody dares to argue.\p"
	.string "This time it's for anything home-grown.\n"
	.string "The grander it is, the better its\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_4:
# 1134 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, because I'm the oldest and I\l"
	.string "get to eat it all.\p"
	.string "This time it's for anything home-made.\n"
	.string "The grander it is, the better its\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_5:
# 1136 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, and I've brought my own spoon.\p"
	.string "This time it's for jams and pickles. The\n"
	.string "grander they are, the better their\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_6:
# 1138 "data/maps/PinestampTown/scripts.pory"
	.string "Have you got something to enter? We\n"
	.string "keep what's entered, mind. That's how we\l"
	.string "know it's good.$"

PinestampTown_EventScript_ShowJudge_Text_7:
# 1141 "data/maps/PinestampTown/scripts.pory"
	.string "The table's here until midnight.$"

PinestampTown_EventScript_ShowJudge_Text_8:
# 1157 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! Let me see. Hold it up\n"
	.string "to the light. Mm. Mm-hm.$"

PinestampTown_EventScript_ShowJudge_Text_9:
# 1165 "data/maps/PinestampTown/scripts.pory"
	.string "First prize in the Harvest Show goes to\n"
	.string "{PLAYER}'s {STR_VAR_1}!$"

PinestampTown_EventScript_ShowJudge_Text_10:
# 1169 "data/maps/PinestampTown/scripts.pory"
	.string "Second prize! It would have been first,\n"
	.string "if I hadn't entered my own.$"

PinestampTown_EventScript_ShowJudge_Text_11:
# 1173 "data/maps/PinestampTown/scripts.pory"
	.string "Third prize! There's no shame in it.\n"
	.string "There were four entries.$"

PinestampTown_EventScript_ShowJudge_Text_12:
# 1178 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} won ¥{STR_VAR_2}!$"

PinestampTown_EventScript_ScoopGoldeen_Text_0:
# 1186 "data/maps/PinestampTown/scripts.pory"
	.string "Goldeen scooping! It's ¥300 a go. The\n"
	.string "net's only paper, so it gets weaker\l"
	.string "every time.\p"
	.string "Scoop one, keep three, or be very brave\n"
	.string "and get five, and you take a Goldeen\l"
	.string "home! Tear it, and they all go back.\l"
	.string "Fancy a try?$"

PinestampTown_EventScript_ScoopGoldeen_Text_1:
# 1190 "data/maps/PinestampTown/scripts.pory"
	.string "Oh, you haven't got enough on you.\n"
	.string "They'll still be here later!$"

PinestampTown_EventScript_ScoopGoldeen_Text_2:
# 1197 "data/maps/PinestampTown/scripts.pory"
	.string "Another go?$"

PinestampTown_EventScript_ScoopOnce_Text_0:
# 1207 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} slid the net into the water…$"

PinestampTown_EventScript_ScoopOnce_Text_1:
# 1213 "data/maps/PinestampTown/scripts.pory"
	.string "The net tore! The Goldeen plopped back\n"
	.string "in, and they all look very pleased with\l"
	.string "themselves.$"

PinestampTown_EventScript_ScoopOnce_Text_2:
# 1222 "data/maps/PinestampTown/scripts.pory"
	.string "Got one! In the bowl: {STR_VAR_1}\n"
	.string "Keep going?$"

PinestampTown_EventScript_ScoopOnce_Text_3:
# 1228 "data/maps/PinestampTown/scripts.pory"
	.string "FIVE! I've never seen anybody get five!\n"
	.string "The net's nothing but a hoop!$"

PinestampTown_EventScript_ScoopOnce_Text_4:
# 1231 "data/maps/PinestampTown/scripts.pory"
	.string "Go on, pick one. This one likes you. Look\n"
	.string "after it!$"

PinestampTown_EventScript_ScoopOnce_Text_5:
# 1234 "data/maps/PinestampTown/scripts.pory"
	.string "Very neat! You've got steady hands.\n"
	.string "Here, this is for you.$"

PinestampTown_EventScript_ScoopOnce_Text_6:
# 1238 "data/maps/PinestampTown/scripts.pory"
	.string "Stopping while you're ahead? Very wise.\n"
	.string "Here, have something cold.$"

PinestampTown_EventScript_NoRoomForPrize_Text_0:
# 1247 "data/maps/PinestampTown/scripts.pory"
	.string "Oh, your Bag's full! Never mind. It was a\n"
	.string "lovely bit of scooping.$"

PinestampTown_EventScript_WinGoldeen_Text_0:
# 1257 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} took the Goldeen home in a\n"
	.string "Poké Ball!$"

PinestampTown_EventScript_WinGoldeen_Text_1:
# 1262 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER}'s party is full, so the\n"
	.string "Goldeen was sent to the PC!$"

PinestampTown_EventScript_WinGoldeen_Text_2:
# 1266 "data/maps/PinestampTown/scripts.pory"
	.string "You've nowhere to put it! It's gone back\n"
	.string "in with its friends.$"

PinestampTown_Text_TycoonDefeat::
# 781 "data/maps/PinestampTown/scripts.pory"
	.string "Dear me. That wasn't in the forecast.$"
