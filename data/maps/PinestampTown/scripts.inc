PinestampTown_MapScripts::
# 2 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 14 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD
# 21 "data/maps/PinestampTown/scripts.pory"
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
	callnative Kitakami_PlaceInTown
# 12 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_DressUp
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GARDENER
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD:
# 15 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_3
PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 18 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpGrandTable
# 19 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpMochiStall
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 16 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpMarket
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_3:
# 15 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_2
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 22 "data/maps/PinestampTown/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, PinestampTown_EventScript_CalledToTheGate
# 23 "data/maps/PinestampTown/scripts.pory"
	map_script_2 VAR_TEMP_2, 2, PinestampTown_EventScript_Thanks
	.2byte 0


PinestampTown_EventScript_CheckMarket::
# 30 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 31 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
# 32 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_FESTIVAL
# 33 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckFestival
# 34 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_FESTIVAL_TODAY
	goto_if_eq PinestampTown_EventScript_CheckMarket_2
# 43 "data/maps/PinestampTown/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 44 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq PinestampTown_EventScript_CheckMarket_5
# 44 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_SAT
	goto_if_eq PinestampTown_EventScript_CheckMarket_5
PinestampTown_EventScript_CheckMarket_4:
	return

PinestampTown_EventScript_CheckMarket_2:
# 35 "data/maps/PinestampTown/scripts.pory"
	gettime
# 36 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 6
	goto_if_ge PinestampTown_EventScript_CheckMarket_10
PinestampTown_EventScript_CheckMarket_9:
	return

PinestampTown_EventScript_CheckMarket_5:
# 45 "data/maps/PinestampTown/scripts.pory"
	gettime
# 46 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 6
	goto_if_ge PinestampTown_EventScript_CheckMarket_13
	goto PinestampTown_EventScript_CheckMarket_4

PinestampTown_EventScript_CheckMarket_10:
# 37 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 38 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
# 39 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_FESTIVAL
	goto PinestampTown_EventScript_CheckMarket_9

PinestampTown_EventScript_CheckMarket_12:
# 47 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 48 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
	goto PinestampTown_EventScript_CheckMarket_4

PinestampTown_EventScript_CheckMarket_13:
# 46 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 20
	goto_if_lt PinestampTown_EventScript_CheckMarket_12
	goto PinestampTown_EventScript_CheckMarket_4


PinestampTown_EventScript_DressUp:
# 57 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_CUSTOMERS
# 58 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_FESTIVAL
# 59 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_THANKS
# 60 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_DressUp_2
# 63 "data/maps/PinestampTown/scripts.pory"
	setmaplayoutindex LAYOUT_PINESTAMP_TOWN_FESTIVAL
# 64 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 65 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckFestival
# 66 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_DressUp_5
# 71 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8006, VAR_0x8007
# 72 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, 16
	goto_if_ne PinestampTown_EventScript_DressUp_8
# 72 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8007, 13
	goto_if_ne PinestampTown_EventScript_DressUp_8
# 76 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 2
# 77 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_THANKS
# 78 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 79 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 80 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
	return

PinestampTown_EventScript_DressUp_2:
	return

PinestampTown_EventScript_DressUp_5:
# 67 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_FESTIVAL
# 68 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_3, 14, 19
	return

PinestampTown_EventScript_DressUp_8:
# 73 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 1
	return


PinestampTown_EventScript_TownSign::
# 85 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


PinestampTown_EventScript_Npc1::
# 89 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc2::
# 93 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc3::
# 97 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Gardener::
# 102 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Gardener_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Greengrocer::
# 108 "data/maps/PinestampTown/scripts.pory"
	lock
# 109 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 110 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 111 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Greengrocer_2
# 118 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Greengrocer_3
# 120 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Greengrocer_4
# 123 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 124 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_READY
	goto_if_eq PinestampTown_EventScript_Greengrocer_15
# 127 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_5
PinestampTown_EventScript_Greengrocer_1:
# 130 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 131 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Greengrocer_10
# 135 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_GREENGROCER
# 136 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 137 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetStake
# 138 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampTown_EventScript_Greengrocer_19
# 141 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_7
PinestampTown_EventScript_Greengrocer_18:
# 143 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 144 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_GREENGROCER
# 145 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 146 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Greengrocer_24
# 153 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Greengrocer_25
PinestampTown_EventScript_Greengrocer_22:
# 158 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_10
# 159 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_2:
# 112 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetOutsold
# 113 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Greengrocer_12
# 116 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_1
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_3:
# 119 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_2
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_4:
# 121 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_3
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_10:
# 132 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_12:
# 114 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_0
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_15:
# 125 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_4
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_19:
# 139 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_6
	goto PinestampTown_EventScript_Greengrocer_18

PinestampTown_EventScript_Greengrocer_24:
# 147 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 148 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Greengrocer_26
# 151 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Greengrocer_22

PinestampTown_EventScript_Greengrocer_25:
# 154 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 155 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_9
# 156 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SeedShop
	goto PinestampTown_EventScript_Greengrocer_22

PinestampTown_EventScript_Greengrocer_26:
# 149 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_8
	goto PinestampTown_EventScript_Greengrocer_22


PinestampTown_EventScript_Baker::
# 165 "data/maps/PinestampTown/scripts.pory"
	lock
# 166 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 167 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 168 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Baker_2
# 180 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BAKER
# 181 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 182 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 183 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 184 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 185 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_PERK_TOAST
# 186 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckTreat
# 187 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Baker_5
PinestampTown_EventScript_Baker_4:
# 192 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 193 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 194 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckGreeting
# 195 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 196 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_Baker_13
# 197 "data/maps/PinestampTown/scripts.pory"
	case 5, PinestampTown_EventScript_Baker_14
# 198 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_Baker_15
# 199 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Baker_16
# 200 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Baker_17
# 201 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_8
PinestampTown_EventScript_Baker_11:
# 203 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 204 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 205 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 206 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 207 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Baker_21
# 210 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Baker_22
PinestampTown_EventScript_Baker_19:
# 219 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 220 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_2:
# 169 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_Baker_8
# 172 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_1
PinestampTown_EventScript_Baker_7:
# 174 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 175 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
# 176 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 177 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_5:
# 188 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_3
# 189 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ITEM_KAYA_TOAST
# 190 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TakeTreat
	goto PinestampTown_EventScript_Baker_4

PinestampTown_EventScript_Baker_8:
# 170 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_7

PinestampTown_EventScript_Baker_13:
# 196 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_4
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_14:
# 197 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_5
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_15:
# 198 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_6
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_16:
# 199 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_17:
# 200 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_7
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_21:
# 208 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 209 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
	goto PinestampTown_EventScript_Baker_19

PinestampTown_EventScript_Baker_22:
# 211 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_BAKER
# 212 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 213 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Baker_23
# 216 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Baker_19

PinestampTown_EventScript_Baker_23:
# 214 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_9
	goto PinestampTown_EventScript_Baker_19


PinestampTown_EventScript_CheckGreeting:
# 227 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_CheckGreeting_2
PinestampTown_EventScript_CheckGreeting_1:
# 230 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 231 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_CheckGreeting_5
PinestampTown_EventScript_CheckGreeting_4:
# 234 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 235 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_CheckGreeting_9
PinestampTown_EventScript_CheckGreeting_7:
	return

PinestampTown_EventScript_CheckGreeting_2:
# 228 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 5
	goto PinestampTown_EventScript_CheckGreeting_1

PinestampTown_EventScript_CheckGreeting_5:
# 232 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 3
	goto PinestampTown_EventScript_CheckGreeting_4

PinestampTown_EventScript_CheckGreeting_8:
# 236 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 4
	goto PinestampTown_EventScript_CheckGreeting_7

PinestampTown_EventScript_CheckGreeting_9:
# 235 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_CheckGreeting_8
	goto PinestampTown_EventScript_CheckGreeting_7


	.align 2
# 241 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_Baker:
# 242 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_LOAF
# 243 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_KAYA_TOAST
	.2byte ITEM_NONE

PinestampTown_EventScript_HoneySeller::
# 248 "data/maps/PinestampTown/scripts.pory"
	lock
# 249 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 250 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 251 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_HoneySeller_2
# 263 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BEEKEEPER
# 264 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 265 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 266 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 267 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 268 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 269 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 270 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckGreeting
# 271 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 272 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_HoneySeller_6
# 273 "data/maps/PinestampTown/scripts.pory"
	case 5, PinestampTown_EventScript_HoneySeller_7
# 274 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_HoneySeller_8
# 275 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_HoneySeller_9
# 276 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_HoneySeller_10
# 277 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_7
PinestampTown_EventScript_HoneySeller_4:
# 279 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 280 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 281 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 282 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 283 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_HoneySeller_18
# 286 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_HoneySeller_19
PinestampTown_EventScript_HoneySeller_16:
# 295 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
# 296 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_2:
# 252 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_HoneySeller_13
# 258 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_2
PinestampTown_EventScript_HoneySeller_12:
# 260 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_6:
# 272 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_3
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_7:
# 273 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_4
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_8:
# 274 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_5
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_9:
# 275 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_0
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_10:
# 276 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_6
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_13:
# 253 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_0
# 254 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 255 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
# 256 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
	goto PinestampTown_EventScript_HoneySeller_12

PinestampTown_EventScript_HoneySeller_18:
# 284 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 285 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
	goto PinestampTown_EventScript_HoneySeller_16

PinestampTown_EventScript_HoneySeller_19:
# 287 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_HONEY
# 288 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 289 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_HoneySeller_20
# 292 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_HoneySeller_16

PinestampTown_EventScript_HoneySeller_20:
# 290 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_8
	goto PinestampTown_EventScript_HoneySeller_16


	.align 2
# 300 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_HoneySeller:
# 301 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_JAM
# 302 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_HONEY
	.2byte ITEM_NONE

PinestampTown_EventScript_Florist::
# 306 "data/maps/PinestampTown/scripts.pory"
	lock
# 307 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 308 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 309 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Florist_2
# 311 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Florist_3
# 314 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_2
PinestampTown_EventScript_Florist_1:
# 316 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 317 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_Florist_8
PinestampTown_EventScript_Florist_7:
# 346 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Florist_2:
# 310 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_0
	goto PinestampTown_EventScript_Florist_1

PinestampTown_EventScript_Florist_3:
# 312 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_1
	goto PinestampTown_EventScript_Florist_1

PinestampTown_EventScript_Florist_8:
# 318 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_3
# 319 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 320 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Florist_11
PinestampTown_EventScript_Florist_10:
# 323 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_5, 1
# 324 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_6, 2
# 325 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_7, 3
# 326 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 327 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 328 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Florist_15
# 330 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Florist_16
# 335 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_Florist_17
PinestampTown_EventScript_Florist_13:
# 344 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_10
	goto PinestampTown_EventScript_Florist_7

PinestampTown_EventScript_Florist_11:
# 321 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_4, 0
	goto PinestampTown_EventScript_Florist_10

PinestampTown_EventScript_Florist_15:
# 329 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ScoopGoldeen
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_16:
# 331 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SHOP_FLORIST
# 332 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 333 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_8
# 334 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_FurnitureShop
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_17:
# 336 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_FLORIST
# 337 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 338 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Florist_18
# 341 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_18:
# 339 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_9
	goto PinestampTown_EventScript_Florist_13


PinestampTown_EventScript_SatayGriller::
# 351 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_SatayGriller_2
# 355 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SatayGriller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_SatayGriller_2:
# 352 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SatayGriller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_CoconutSeller::
# 359 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_CoconutSeller_2
# 363 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CoconutSeller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_CoconutSeller_2:
# 360 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CoconutSeller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_KuehSeller::
# 367 "data/maps/PinestampTown/scripts.pory"
	lock
# 368 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 369 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 370 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_KuehSeller_2
# 372 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_KuehSeller_3
# 375 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_2
PinestampTown_EventScript_KuehSeller_1:
# 377 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 378 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_KuehSeller_8
PinestampTown_EventScript_KuehSeller_7:
# 394 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_KuehSeller_2:
# 371 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_0
	goto PinestampTown_EventScript_KuehSeller_1

PinestampTown_EventScript_KuehSeller_3:
# 373 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_1
	goto PinestampTown_EventScript_KuehSeller_1

PinestampTown_EventScript_KuehSeller_8:
# 379 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_KUEH
# 380 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 381 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_KuehSeller_Text_3
# 382 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 383 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_SELL
	goto_if_eq PinestampTown_EventScript_KuehSeller_11
PinestampTown_EventScript_KuehSeller_10:
# 392 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_5
	goto PinestampTown_EventScript_KuehSeller_7

PinestampTown_EventScript_KuehSeller_11:
# 384 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_KUEH
# 385 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 386 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_KuehSeller_13
# 389 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_KuehSeller_10

PinestampTown_EventScript_KuehSeller_13:
# 387 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_4
	goto PinestampTown_EventScript_KuehSeller_10


PinestampTown_EventScript_ShavedIceSeller::
# 399 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_ShavedIceSeller_2
# 403 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShavedIceSeller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_ShavedIceSeller_2:
# 400 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShavedIceSeller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_Shopper1::
# 408 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Shopper1_2
# 417 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper1_2:
# 409 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 410 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Shopper1_5
# 413 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_1, MSGBOX_NPC
PinestampTown_EventScript_Shopper1_4:
	end

PinestampTown_EventScript_Shopper1_5:
# 411 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_0, MSGBOX_NPC
	goto PinestampTown_EventScript_Shopper1_4


PinestampTown_EventScript_Shopper2::
# 421 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Shopper2_2
# 430 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper2_2:
# 422 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 423 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Shopper2_5
# 426 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_1, MSGBOX_NPC
PinestampTown_EventScript_Shopper2_4:
	end

PinestampTown_EventScript_Shopper2_5:
# 424 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_0, MSGBOX_NPC
	goto PinestampTown_EventScript_Shopper2_4


PinestampTown_EventScript_Shopper3::
# 434 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Shopper3_2
# 438 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper3_2:
# 435 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_SurplusMat::
# 443 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_SurplusMat_2
PinestampTown_EventScript_SurplusMat_1:
	end

PinestampTown_EventScript_SurplusMat_2:
# 444 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SurplusMat_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_SurplusMat_1


PinestampTown_EventScript_PackedStall::
# 451 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_PackedStall_2
PinestampTown_EventScript_PackedStall_1:
	end

PinestampTown_EventScript_PackedStall_2:
# 452 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_PackedStall_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_PackedStall_1


PinestampTown_EventScript_CheckTycoon::
# 465 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_TYCOON
# 466 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE
# 467 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 468 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
# 469 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 470 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 471 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_CheckTycoon_2
# 474 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 475 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 476 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ComeToMarket
# 477 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 478 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_NONE
	goto_if_eq PinestampTown_EventScript_CheckTycoon_5
# 478 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OVER
	goto_if_eq PinestampTown_EventScript_CheckTycoon_5
# 482 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OFFER
	goto_if_eq PinestampTown_EventScript_CheckTycoon_10
# 489 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE
# 490 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 491 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_ne PinestampTown_EventScript_CheckTycoon_13
PinestampTown_EventScript_CheckTycoon_12:
# 495 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_GRIP_SHUT
	goto_if_ge PinestampTown_EventScript_CheckTycoon_19
PinestampTown_EventScript_CheckTycoon_18:
	return

PinestampTown_EventScript_CheckTycoon_2:
	return

PinestampTown_EventScript_CheckTycoon_5:
# 479 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
	return

PinestampTown_EventScript_CheckTycoon_10:
# 483 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_TYCOON
# 484 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_NONE
	goto_if_eq PinestampTown_EventScript_CheckTycoon_16
PinestampTown_EventScript_CheckTycoon_15:
	return

PinestampTown_EventScript_CheckTycoon_13:
# 492 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_1, 15, 17
# 493 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_2, 13, 17
	goto PinestampTown_EventScript_CheckTycoon_12

PinestampTown_EventScript_CheckTycoon_16:
# 485 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto PinestampTown_EventScript_CheckTycoon_15

PinestampTown_EventScript_CheckTycoon_19:
# 496 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
	goto PinestampTown_EventScript_CheckTycoon_18


PinestampTown_EventScript_SetUpGrandTable::
# 503 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 504 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_NONE
	goto_if_ne PinestampTown_EventScript_SetUpGrandTable_2
# 512 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_SetUpGrandTable_5
# 516 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 517 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_UNDERCUT
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
# 517 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
# 517 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
PinestampTown_EventScript_SetUpGrandTable_11:
	return

PinestampTown_EventScript_SetUpGrandTable_2:
# 505 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_SetUpGrandTable_8
# 508 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_PackUpGrandTable
PinestampTown_EventScript_SetUpGrandTable_7:
	return

PinestampTown_EventScript_SetUpGrandTable_5:
# 513 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_OpenGrandTable
	return

PinestampTown_EventScript_SetUpGrandTable_8:
# 506 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_OpenPlayersPitch
	goto PinestampTown_EventScript_SetUpGrandTable_7

PinestampTown_EventScript_SetUpGrandTable_12:
# 518 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_PackUpGrandTable
	goto PinestampTown_EventScript_SetUpGrandTable_11


PinestampTown_EventScript_OpenGrandTable:
# 524 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x370, FALSE
# 525 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x371, FALSE
# 526 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x372, FALSE
# 527 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x378, TRUE
# 528 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x379, TRUE
# 529 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x37A, TRUE
# 530 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x380, TRUE
# 531 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x381, FALSE
# 532 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x382, TRUE
# 533 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x388, TRUE
# 534 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x389, TRUE
# 535 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x38A, TRUE
	return


PinestampTown_EventScript_OpenPlayersPitch:
# 540 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x3D0, FALSE
# 541 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x3D1, FALSE
# 542 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x3D2, FALSE
# 543 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x3D8, TRUE
# 544 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x3D9, TRUE
# 545 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x3DA, TRUE
# 546 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x3E0, TRUE
# 547 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x3E1, FALSE
# 548 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x3E2, TRUE
# 549 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x3E8, TRUE
# 550 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x3E9, TRUE
# 551 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x3EA, TRUE
	return


PinestampTown_EventScript_PackUpGrandTable:
# 556 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x3A0, FALSE
# 557 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x3A1, FALSE
# 558 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x3A2, FALSE
# 559 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x3A8, TRUE
# 560 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x3A9, TRUE
# 561 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x3AA, TRUE
# 562 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x3B0, TRUE
# 563 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x3B1, TRUE
# 564 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x3B2, TRUE
# 565 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x3B8, TRUE
# 566 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x3B9, TRUE
# 567 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x3BA, TRUE
	return


PinestampTown_EventScript_MeetTycoon::
# 573 "data/maps/PinestampTown/scripts.pory"
	lockall
# 574 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 0
# 575 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 576 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, Common_Movement_ExclamationMark
# 577 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 578 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 579 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8008, VAR_0x8009
# 580 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 25
PinestampTown_EventScript_MeetTycoon_2:
# 581 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, VAR_0x8008
	goto_if_lt PinestampTown_EventScript_MeetTycoon_3
PinestampTown_EventScript_MeetTycoon_6:
# 586 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, VAR_0x8008
	goto_if_gt PinestampTown_EventScript_MeetTycoon_7
# 591 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_2
# 592 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 593 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
# 594 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 595 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_3
# 596 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 597 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_MeetTycoon_3:
# 582 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_0
# 583 "data/maps/PinestampTown/scripts.pory"
	waitmovement LOCALID_PINESTAMP_TYCOON
# 584 "data/maps/PinestampTown/scripts.pory"
	addvar VAR_0x8009, 1
	goto PinestampTown_EventScript_MeetTycoon_2

PinestampTown_EventScript_MeetTycoon_7:
# 587 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_1
# 588 "data/maps/PinestampTown/scripts.pory"
	waitmovement LOCALID_PINESTAMP_TYCOON
# 589 "data/maps/PinestampTown/scripts.pory"
	subvar VAR_0x8009, 1
	goto PinestampTown_EventScript_MeetTycoon_6


PinestampTown_EventScript_TycoonOnGreen::
# 602 "data/maps/PinestampTown/scripts.pory"
	lock
# 603 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 604 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 0
# 605 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 606 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_EventScript_TycoonOnGreen_2
# 609 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
PinestampTown_EventScript_TycoonOnGreen_1:
# 611 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonOnGreen_2:
# 607 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonOnGreen_Text_0
	goto PinestampTown_EventScript_TycoonOnGreen_1


PinestampTown_EventScript_Offer:
# 617 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 618 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_NONE
	goto_if_eq PinestampTown_EventScript_Offer_2
# 625 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_4
# 626 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_5, MSGBOX_YESNO
PinestampTown_EventScript_Offer_1:
# 628 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_Offer_6
# 634 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
# 635 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 636 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 637 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 638 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Offer_Text_7
# 639 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 640 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 641 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_8
	return

PinestampTown_EventScript_Offer_2:
# 619 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_0
# 620 "data/maps/PinestampTown/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_GRAND_TABLE
# 621 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_1
# 622 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_2
# 623 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_3, MSGBOX_YESNO
	goto PinestampTown_EventScript_Offer_1

PinestampTown_EventScript_Offer_6:
# 629 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_REFUSED
# 630 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 631 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_6
	return


PinestampTown_EventScript_Tycoon::
# 647 "data/maps/PinestampTown/scripts.pory"
	lock
# 648 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 649 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 650 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Tycoon_2
PinestampTown_EventScript_Tycoon_1:
# 653 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8005
# 654 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_CONTRACT_SIGNED, PinestampTown_EventScript_Tycoon_6
# 656 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_CONTRACT_ENDED, PinestampTown_EventScript_Tycoon_7
# 659 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
PinestampTown_EventScript_Tycoon_4:
# 661 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Tycoon_2:
# 651 "data/maps/PinestampTown/scripts.pory"
	goto PinestampTown_EventScript_TycoonShowdown
	goto PinestampTown_EventScript_Tycoon_1

PinestampTown_EventScript_Tycoon_6:
# 655 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_TycoonPartner
	goto PinestampTown_EventScript_Tycoon_4

PinestampTown_EventScript_Tycoon_7:
# 657 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Tycoon_Text_0
	goto PinestampTown_EventScript_Tycoon_4


PinestampTown_EventScript_TycoonPartner:
# 666 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckContract
# 667 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_TycoonPartner_2
# 670 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_1
PinestampTown_EventScript_TycoonPartner_1:
# 672 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 673 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckNextStep
# 674 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_2, 0
# 675 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_FIND_OUT
	goto_if_eq PinestampTown_EventScript_TycoonPartner_6
PinestampTown_EventScript_TycoonPartner_5:
# 678 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_4, 2
# 679 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_7, 3
# 680 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 681 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 682 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_TycoonPartner_10
# 691 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_TycoonPartner_11
# 693 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_TycoonPartner_12
# 709 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_11
PinestampTown_EventScript_TycoonPartner_8:
	return

PinestampTown_EventScript_TycoonPartner_2:
# 668 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_0
	goto PinestampTown_EventScript_TycoonPartner_1

PinestampTown_EventScript_TycoonPartner_6:
# 676 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_3, 1
	goto PinestampTown_EventScript_TycoonPartner_5

PinestampTown_EventScript_TycoonPartner_10:
# 683 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_TYCOON
# 684 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 685 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_TycoonPartner_14
# 688 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
# 689 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_6
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_11:
# 692 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Ledger
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_12:
# 694 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_7, MSGBOX_YESNO
# 695 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_TycoonPartner_17
# 706 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_10
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_14:
# 686 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_5
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_17:
# 696 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_ENDED
# 697 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 698 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 699 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_SCRATCH
# 700 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 701 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_8
# 702 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 703 "data/maps/PinestampTown/scripts.pory"
	waitbuttonpress
# 704 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_9
	goto PinestampTown_EventScript_TycoonPartner_8


PinestampTown_EventScript_Ledger:
# 716 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_0
# 717 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_1
# 718 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_2
# 719 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_3
# 720 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_EVIDENCE_TOLD
# 721 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_FindEvidence
# 722 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_4
	return


PinestampTown_EventScript_TycoonShowdown::
# 728 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetOutsold
# 729 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_2
# 735 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_1
# 736 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_2, MSGBOX_YESNO
# 737 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_5
# 742 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 743 "data/maps/PinestampTown/scripts.pory"
	trainerbattle_no_intro TRAINER_GRAND_TABLE, PinestampTown_Text_TycoonDefeat
# 744 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_4
# 745 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_5
# 746 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 747 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_BeatTycoon
# 748 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 749 "data/maps/PinestampTown/scripts.pory"
	playse SE_TRUCK_MOVE
# 750 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_TYCOON_STALL
# 751 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_GRAND_TABLE_HAND
# 752 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 753 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x1, FALSE
# 754 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x1, FALSE
# 755 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x1, FALSE
# 756 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x1, FALSE
# 757 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x1, FALSE
# 758 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x1, FALSE
# 759 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x1, FALSE
# 760 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x1, FALSE
# 761 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x1, FALSE
# 762 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x1, FALSE
# 763 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x1, FALSE
# 764 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x1, FALSE
# 765 "data/maps/PinestampTown/scripts.pory"
	special DrawWholeMapView
# 766 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_HIDE_KUEH, PinestampTown_EventScript_TycoonShowdown_8
PinestampTown_EventScript_TycoonShowdown_7:
# 769 "data/maps/PinestampTown/scripts.pory"
	delay 60
# 770 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 771 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 772 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonShowdown_Text_6
# 773 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 774 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 775 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_7
# 776 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_CARD_KEY
# 777 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_11
PinestampTown_EventScript_TycoonShowdown_10:
# 780 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_2:
# 730 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 731 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_0
# 732 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_5:
# 738 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_3
# 739 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_8:
# 767 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_KUEH_SELLER
	goto PinestampTown_EventScript_TycoonShowdown_7

PinestampTown_EventScript_TycoonShowdown_11:
# 778 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_8
	goto PinestampTown_EventScript_TycoonShowdown_10


PinestampTown_EventScript_GrandTableHand::
# 789 "data/maps/PinestampTown/scripts.pory"
	lock
# 790 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 791 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 792 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_GrandTableHand_2
# 794 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_EventScript_GrandTableHand_3
# 797 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_2
PinestampTown_EventScript_GrandTableHand_1:
# 799 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_GrandTableHand_2:
# 793 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_0
	goto PinestampTown_EventScript_GrandTableHand_1

PinestampTown_EventScript_GrandTableHand_3:
# 795 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_1
	goto PinestampTown_EventScript_GrandTableHand_1


PinestampTown_EventScript_GrandTable::
# 805 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 806 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_NONE
	goto_if_ne PinestampTown_EventScript_GrandTable_2
PinestampTown_EventScript_GrandTable_1:
# 809 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_GrandTable_5
# 813 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 814 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_UNDERCUT
	goto_if_eq PinestampTown_EventScript_GrandTable_8
# 814 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_GrandTable_8
# 814 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_GrandTable_8
PinestampTown_EventScript_GrandTable_7:
	end

PinestampTown_EventScript_GrandTable_2:
# 807 "data/maps/PinestampTown/scripts.pory"
	goto PinestampTown_EventScript_Pitch
	goto PinestampTown_EventScript_GrandTable_1

PinestampTown_EventScript_GrandTable_5:
# 810 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTable_Text_0, MSGBOX_SIGN
	end

PinestampTown_EventScript_GrandTable_8:
# 815 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTable_Text_1, MSGBOX_SIGN
	goto PinestampTown_EventScript_GrandTable_7


PinestampTown_EventScript_KuehCart::
# 822 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_KuehCart_3
PinestampTown_EventScript_KuehCart_1:
	end

PinestampTown_EventScript_KuehCart_2:
# 823 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehCart_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_KuehCart_1

PinestampTown_EventScript_KuehCart_3:
# 822 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_HIDE_KUEH, PinestampTown_EventScript_KuehCart_2
	goto PinestampTown_EventScript_KuehCart_1


PinestampTown_EventScript_Pitch:
# 834 "data/maps/PinestampTown/scripts.pory"
	lockall
# 835 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_Pitch_2
# 840 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 841 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_PITCH_DONE, PinestampTown_EventScript_Pitch_6
# 845 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_PITCH_EMPTY, PinestampTown_EventScript_Pitch_7
# 850 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_3, MSGBOX_YESNO
# 851 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 852 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_Pitch_9
# 856 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SCREEN_PITCH
# 857 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 858 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenScreen
# 859 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 860 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_Pitch_12
# 865 "data/maps/PinestampTown/scripts.pory"
	hidefollower 0
# 866 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8000, VAR_0x8001
# 867 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 13
	goto_if_eq PinestampTown_EventScript_Pitch_15
# 869 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 15
	goto_if_eq PinestampTown_EventScript_Pitch_16
PinestampTown_EventScript_Pitch_14:
# 872 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 873 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 874 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_1
# 875 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_2
# 876 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_3
# 877 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenPitch
# 878 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ShowTakings
# 879 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 880 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8008, 0
# 881 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 0
# 882 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, 0
# 883 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_1
# 884 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 0
# 885 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 886 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_20
PinestampTown_EventScript_Pitch_19:
# 892 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_2
# 893 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 1
# 894 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 895 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_23
PinestampTown_EventScript_Pitch_22:
# 901 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_3
# 902 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 2
# 903 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 904 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_26
PinestampTown_EventScript_Pitch_25:
PinestampTown_EventScript_Pitch_29:
# 909 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8008, 0
	goto_if_ne PinestampTown_EventScript_Pitch_30
PinestampTown_EventScript_Pitch_28:
# 928 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTakings
# 929 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_33
# 932 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_7
PinestampTown_EventScript_Pitch_32:
# 934 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 935 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 936 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HideTakings
# 937 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_1
# 938 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_2
# 939 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_3
# 940 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ClosePitch
# 941 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Pitch_40
PinestampTown_EventScript_Pitch_39:
# 946 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_3
# 947 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
# 948 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 949 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_2:
# 836 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_0
# 837 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_6:
# 842 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_1
# 843 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_7:
# 846 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_2
# 847 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_9:
# 853 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_12:
# 861 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_15:
# 868 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampTown_EventScript_Pitch_Movement_0
	goto PinestampTown_EventScript_Pitch_14

PinestampTown_EventScript_Pitch_16:
# 870 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampTown_EventScript_Pitch_Movement_1
	goto PinestampTown_EventScript_Pitch_14

PinestampTown_EventScript_Pitch_20:
# 887 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_1
# 888 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_1, PinestampTown_Movement_ToTheCounter
# 889 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8008, LOCALID_PINESTAMP_CUSTOMER_1
# 890 "data/maps/PinestampTown/scripts.pory"
	delay 48
	goto PinestampTown_EventScript_Pitch_19

PinestampTown_EventScript_Pitch_23:
# 896 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_2
# 897 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_2, PinestampTown_Movement_SecondInTheQueue
# 898 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, LOCALID_PINESTAMP_CUSTOMER_2
# 899 "data/maps/PinestampTown/scripts.pory"
	delay 48
	goto PinestampTown_EventScript_Pitch_22

PinestampTown_EventScript_Pitch_26:
# 905 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_3
# 906 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_3, PinestampTown_Movement_ThirdInTheQueue
# 907 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, LOCALID_PINESTAMP_CUSTOMER_3
	goto PinestampTown_EventScript_Pitch_25

PinestampTown_EventScript_Pitch_30:
# 910 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8008
# 911 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPackUp
# 912 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_37
PinestampTown_EventScript_Pitch_36:
# 919 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HearCustomer
# 920 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_SHOPPER_NONE
	goto_if_eq PinestampTown_EventScript_Pitch_43
# 925 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ServeCustomer
# 926 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_MoveUp
	goto PinestampTown_EventScript_Pitch_29

PinestampTown_EventScript_Pitch_33:
# 930 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_6
	goto PinestampTown_EventScript_Pitch_32

PinestampTown_EventScript_Pitch_37:
# 913 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_4, MSGBOX_YESNO
# 914 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 915 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_Pitch_45
	goto PinestampTown_EventScript_Pitch_36

PinestampTown_EventScript_Pitch_40:
# 942 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_1
# 943 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_2
# 944 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
	goto PinestampTown_EventScript_Pitch_39

PinestampTown_EventScript_Pitch_43:
# 921 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_5
# 922 "data/maps/PinestampTown/scripts.pory"
	closemessage
	goto PinestampTown_EventScript_Pitch_28

PinestampTown_EventScript_Pitch_45:
	goto PinestampTown_EventScript_Pitch_28


PinestampTown_EventScript_ServeCustomer:
# 955 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, TRUE
# 956 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 957 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOPPER_BUYS, PinestampTown_EventScript_ServeCustomer_3
# 969 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOPPER_HAGGLES, PinestampTown_EventScript_ServeCustomer_4
# 982 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, FALSE
# 983 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 984 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_ServeCustomer_19
# 985 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_ServeCustomer_20
# 986 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_ServeCustomer_21
# 987 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_12
PinestampTown_EventScript_ServeCustomer_1:
# 990 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 991 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_ServeCustomer_7
PinestampTown_EventScript_ServeCustomer_6:
# 994 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ServeCustomer
# 995 "data/maps/PinestampTown/scripts.pory"
	waitbuttonpress
# 996 "data/maps/PinestampTown/scripts.pory"
	closemessage
	return

PinestampTown_EventScript_ServeCustomer_3:
# 958 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 959 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_ServeCustomer_10
# 960 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_ServeCustomer_11
# 961 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_ServeCustomer_12
# 967 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_4
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_4:
# 970 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_lt PinestampTown_EventScript_ServeCustomer_15
# 973 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ServeCustomer_Text_6, MSGBOX_YESNO
PinestampTown_EventScript_ServeCustomer_14:
# 975 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ServeCustomer_26
# 978 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, FALSE
# 979 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_8
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_7:
# 992 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
	goto PinestampTown_EventScript_ServeCustomer_6

PinestampTown_EventScript_ServeCustomer_10:
# 959 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_0
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_11:
# 960 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_1
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_12:
# 962 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_ServeCustomer_23
# 965 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_3
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_15:
# 971 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ServeCustomer_Text_5, MSGBOX_YESNO
	goto PinestampTown_EventScript_ServeCustomer_14

PinestampTown_EventScript_ServeCustomer_19:
# 984 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_9
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_20:
# 985 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_10
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_21:
# 986 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_11
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_23:
# 963 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_2
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_26:
# 976 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_7
	goto PinestampTown_EventScript_ServeCustomer_1


PinestampTown_EventScript_MoveUp:
# 1002 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8008, PinestampTown_Movement_LeaveTheCounter
# 1003 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8008
# 1004 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8009
# 1005 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_0x800A
# 1006 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, 0
# 1007 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8008, 0
	goto_if_ne PinestampTown_EventScript_MoveUp_2
PinestampTown_EventScript_MoveUp_1:
# 1012 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, 0
	goto_if_ne PinestampTown_EventScript_MoveUp_5
PinestampTown_EventScript_MoveUp_4:
# 1016 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8004
# 1017 "data/maps/PinestampTown/scripts.pory"
	removeobject VAR_0x8004
# 1018 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 2
# 1019 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 1020 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_MoveUp_8
PinestampTown_EventScript_MoveUp_7:
	return

PinestampTown_EventScript_MoveUp_2:
# 1008 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8008
# 1009 "data/maps/PinestampTown/scripts.pory"
	delay 8
# 1010 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8008, PinestampTown_Movement_FromSecondToFirst
	goto PinestampTown_EventScript_MoveUp_1

PinestampTown_EventScript_MoveUp_5:
# 1013 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8009
# 1014 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8009, PinestampTown_Movement_FromThirdToSecond
	goto PinestampTown_EventScript_MoveUp_4

PinestampTown_EventScript_MoveUp_8:
# 1021 "data/maps/PinestampTown/scripts.pory"
	addobject VAR_0x8004
# 1022 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8004, PinestampTown_Movement_ThirdInTheQueue
# 1023 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x800A, VAR_0x8004
	goto PinestampTown_EventScript_MoveUp_7


# 1029 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_ToTheCounter:
# 1030 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1030 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1030 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1030 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1030 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1030 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1031 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1031 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1031 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1032 "data/maps/PinestampTown/scripts.pory"
	face_up
	step_end

# 1035 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_SecondInTheQueue:
# 1036 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1036 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1036 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1036 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1036 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1036 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1037 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1038 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1041 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_ThirdInTheQueue:
# 1042 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1042 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1042 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1042 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1042 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1042 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1043 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1046 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_FromThirdToSecond:
# 1047 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1048 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1051 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_FromSecondToFirst:
# 1052 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1052 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1053 "data/maps/PinestampTown/scripts.pory"
	face_up
	step_end

# 1056 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_LeaveTheCounter:
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
	step_end

PinestampTown_EventScript_CalledToTheGate::
# 1066 "data/maps/PinestampTown/scripts.pory"
	lockall
# 1067 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 0
# 1068 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 1069 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
# 1070 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1071 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CalledToTheGate_Text_0
# 1072 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1073 "data/maps/PinestampTown/scripts.pory"
	hidefollower
# 1074 "data/maps/PinestampTown/scripts.pory"
	warp MAP_PINESTAMP_TOWN, 16, 13
# 1075 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1076 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end


PinestampTown_EventScript_Thanks::
# 1081 "data/maps/PinestampTown/scripts.pory"
	lockall
# 1082 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 0
# 1083 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 1084 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1085 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 1086 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_0
# 1087 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_BAKER, Common_Movement_WalkInPlaceFasterDown
# 1088 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1089 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_1
# 1090 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_BEEKEEPER, Common_Movement_WalkInPlaceFasterLeft
# 1091 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1092 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_2
# 1093 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_COLLECTOR, PinestampTown_EventScript_Thanks_Movement_0
# 1094 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1095 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_3
# 1096 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_SENG, Common_Movement_WalkInPlaceFasterDown
# 1097 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1098 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_4
# 1099 "data/maps/PinestampTown/scripts.pory"
	givedecoration DECOR_GOLD_SHIELD
# 1100 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1101 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampTown_EventScript_Thanks_2
PinestampTown_EventScript_Thanks_1:
# 1104 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HoldFestival
# 1105 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_6
# 1106 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_7
# 1107 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1108 "data/maps/PinestampTown/scripts.pory"
	warp MAP_PINESTAMP_TOWN, 16, 13
# 1109 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1110 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Thanks_2:
# 1102 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_5
	goto PinestampTown_EventScript_Thanks_1


PinestampTown_EventScript_ShowJudge::
# 1116 "data/maps/PinestampTown/scripts.pory"
	lock
# 1117 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 1118 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_IsShieldOwed
# 1119 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_ShowJudge_2
PinestampTown_EventScript_ShowJudge_1:
# 1128 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetShow
# 1129 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1130 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_COUNT, PinestampTown_EventScript_ShowJudge_6
# 1134 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_GROWN, PinestampTown_EventScript_ShowJudge_7
# 1136 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_COOKED, PinestampTown_EventScript_ShowJudge_8
# 1139 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_5
PinestampTown_EventScript_ShowJudge_4:
# 1141 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_6, MSGBOX_YESNO
# 1142 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1143 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_ShowJudge_13
# 1148 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SCREEN_SHOW
# 1149 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1150 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenScreen
# 1151 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1152 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GOOD_NONE
	goto_if_eq PinestampTown_EventScript_ShowJudge_16
# 1157 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1158 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_JudgeShow
# 1159 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1160 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_8
# 1161 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1162 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 1163 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
# 1164 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1165 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 1166 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_ROSETTE_FIRST, PinestampTown_EventScript_ShowJudge_20
# 1170 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_ROSETTE_SECOND, PinestampTown_EventScript_ShowJudge_21
# 1175 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1176 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_11
# 1177 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
PinestampTown_EventScript_ShowJudge_18:
# 1179 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1180 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
# 1181 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_12
# 1182 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_2:
# 1120 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_0
# 1121 "data/maps/PinestampTown/scripts.pory"
	givedecoration DECOR_GOLD_SHIELD
# 1122 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1123 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HoldFestival
# 1124 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampTown_EventScript_ShowJudge_10
	goto PinestampTown_EventScript_ShowJudge_1

PinestampTown_EventScript_ShowJudge_6:
# 1131 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_2
# 1132 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_7:
# 1135 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_3
	goto PinestampTown_EventScript_ShowJudge_4

PinestampTown_EventScript_ShowJudge_8:
# 1137 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_4
	goto PinestampTown_EventScript_ShowJudge_4

PinestampTown_EventScript_ShowJudge_10:
# 1125 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_1
	goto PinestampTown_EventScript_ShowJudge_1

PinestampTown_EventScript_ShowJudge_13:
# 1144 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_7
# 1145 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_16:
# 1153 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_7
# 1154 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_20:
# 1167 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 1168 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_9
# 1169 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
	goto PinestampTown_EventScript_ShowJudge_18

PinestampTown_EventScript_ShowJudge_21:
# 1171 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1172 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_10
# 1173 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
	goto PinestampTown_EventScript_ShowJudge_18


PinestampTown_EventScript_ScoopGoldeen:
# 1188 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 1189 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_0, MSGBOX_YESNO
PinestampTown_EventScript_ScoopGoldeen_2:
# 1190 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ScoopGoldeen_3
PinestampTown_EventScript_ScoopGoldeen_1:
# 1202 "data/maps/PinestampTown/scripts.pory"
	hidemoneybox
	return

PinestampTown_EventScript_ScoopGoldeen_3:
# 1191 "data/maps/PinestampTown/scripts.pory"
	checkmoney ALLOTMENT_SCOOP_PRICE
# 1192 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_ScoopGoldeen_6
# 1196 "data/maps/PinestampTown/scripts.pory"
	removemoney ALLOTMENT_SCOOP_PRICE
# 1197 "data/maps/PinestampTown/scripts.pory"
	updatemoneybox
# 1198 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
# 1199 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ScoopOnce
# 1200 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_2, MSGBOX_YESNO
	goto PinestampTown_EventScript_ScoopGoldeen_2

PinestampTown_EventScript_ScoopGoldeen_6:
# 1193 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_1
	goto PinestampTown_EventScript_ScoopGoldeen_1


PinestampTown_EventScript_ScoopOnce:
# 1207 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 0
# 1208 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_RESULT, YES
PinestampTown_EventScript_ScoopOnce_2:
# 1209 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ScoopOnce_3
PinestampTown_EventScript_ScoopOnce_1:
# 1227 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_StopScooping
# 1228 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1229 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SCOOP_BEST, PinestampTown_EventScript_ScoopOnce_7
# 1236 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SCOOP_GOOD, PinestampTown_EventScript_ScoopOnce_8
# 1241 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_6
# 1242 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_FRESH_WATER
# 1243 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_NoRoomForPrize
PinestampTown_EventScript_ScoopOnce_5:
	return

PinestampTown_EventScript_ScoopOnce_3:
# 1210 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ScoopOnce_Text_0
# 1211 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1212 "data/maps/PinestampTown/scripts.pory"
	delay 30
# 1213 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Scoop
# 1214 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_ScoopOnce_11
# 1219 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_BUBBLE
# 1220 "data/maps/PinestampTown/scripts.pory"
	addvar VAR_0x8005, 1
# 1221 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, 5
	goto_if_eq PinestampTown_EventScript_ScoopOnce_14
# 1224 "data/maps/PinestampTown/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8005
# 1225 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_2, MSGBOX_YESNO
	goto PinestampTown_EventScript_ScoopOnce_2

PinestampTown_EventScript_ScoopOnce_7:
# 1230 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 1231 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ScoopOnce_Text_3
# 1232 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1233 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1234 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_4
# 1235 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_WinGoldeen
	goto PinestampTown_EventScript_ScoopOnce_5

PinestampTown_EventScript_ScoopOnce_8:
# 1237 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_5
# 1238 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_NET_BALL
# 1239 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_NoRoomForPrize
	goto PinestampTown_EventScript_ScoopOnce_5

PinestampTown_EventScript_ScoopOnce_11:
# 1215 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_SCRATCH
# 1216 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_1
	return

PinestampTown_EventScript_ScoopOnce_14:
	goto PinestampTown_EventScript_ScoopOnce_1


PinestampTown_EventScript_NoRoomForPrize:
# 1249 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_NoRoomForPrize_2
PinestampTown_EventScript_NoRoomForPrize_1:
	return

PinestampTown_EventScript_NoRoomForPrize_2:
# 1250 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_NoRoomForPrize_Text_0
	goto PinestampTown_EventScript_NoRoomForPrize_1


PinestampTown_EventScript_WinGoldeen:
# 1256 "data/maps/PinestampTown/scripts.pory"
	givemon SPECIES_GOLDEEN, 20
# 1257 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1258 "data/maps/PinestampTown/scripts.pory"
	case MON_GIVEN_TO_PARTY, PinestampTown_EventScript_WinGoldeen_3
# 1263 "data/maps/PinestampTown/scripts.pory"
	case MON_GIVEN_TO_PC, PinestampTown_EventScript_WinGoldeen_4
# 1269 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_WinGoldeen_Text_2
PinestampTown_EventScript_WinGoldeen_1:
	return

PinestampTown_EventScript_WinGoldeen_3:
# 1259 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1260 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_WinGoldeen_Text_0
# 1261 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1262 "data/maps/PinestampTown/scripts.pory"
	waitmessage
	goto PinestampTown_EventScript_WinGoldeen_1

PinestampTown_EventScript_WinGoldeen_4:
# 1264 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1265 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_WinGoldeen_Text_1
# 1266 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1267 "data/maps/PinestampTown/scripts.pory"
	waitmessage
	goto PinestampTown_EventScript_WinGoldeen_1


PinestampTown_EventScript_SetUpMochiStall:
# 1280 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_HIDE_CARMINE, PinestampTown_EventScript_SetUpMochiStall_2
# 1295 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetStory
# 1296 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_MET
	goto_if_ge PinestampTown_EventScript_SetUpMochiStall_6
PinestampTown_EventScript_SetUpMochiStall_4:
	return

PinestampTown_EventScript_SetUpMochiStall_2:
# 1281 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 16, 0x3D3, FALSE
# 1282 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 16, 0x3D4, FALSE
# 1283 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 16, 0x3D5, FALSE
# 1284 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 17, 0x3DB, TRUE
# 1285 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 17, 0x3DC, TRUE
# 1286 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 17, 0x3DD, TRUE
# 1287 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 18, 0x3E3, TRUE
# 1288 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 18, 0x3E4, FALSE
# 1289 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 18, 0x3E5, TRUE
# 1290 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 19, 0x3EB, TRUE
# 1291 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 19, 0x3EC, TRUE
# 1292 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 19, 0x3ED, TRUE
	return

PinestampTown_EventScript_SetUpMochiStall_5:
# 1297 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 16, 0x3A0, FALSE
# 1298 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 16, 0x3A1, FALSE
# 1299 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 16, 0x3A2, FALSE
# 1300 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 17, 0x3A8, TRUE
# 1301 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 17, 0x3A9, TRUE
# 1302 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 17, 0x3AA, TRUE
# 1303 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 18, 0x3B0, TRUE
# 1304 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 18, 0x3B1, TRUE
# 1305 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 18, 0x3B2, TRUE
# 1306 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 19, 0x3B8, TRUE
# 1307 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 19, 0x3B9, TRUE
# 1308 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 19, 0x3BA, TRUE
	goto PinestampTown_EventScript_SetUpMochiStall_4

PinestampTown_EventScript_SetUpMochiStall_6:
# 1296 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_SetUpMochiStall_5
	goto PinestampTown_EventScript_SetUpMochiStall_4


PinestampTown_EventScript_Carmine::
# 1314 "data/maps/PinestampTown/scripts.pory"
	lock
# 1315 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 1316 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_CheckFreeMochi
# 1317 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Carmine_2
# 1320 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CarmineSaysHello
# 1321 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetStory
# 1322 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_MET
	goto_if_eq PinestampTown_EventScript_Carmine_9
PinestampTown_EventScript_Carmine_1:
# 1327 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Carmine_Text_0
# 1328 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1329 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CarminesMenu
PinestampTown_EventScript_Carmine_6:
# 1330 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_lt PinestampTown_EventScript_Carmine_7
# 1342 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Carmine_Text_3
# 1343 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Carmine_2:
# 1318 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_FirstMochi
	goto PinestampTown_EventScript_Carmine_1

PinestampTown_EventScript_Carmine_7:
# 1331 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Carmine_12
# 1334 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Carmine_Text_1
# 1335 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1336 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Carmine
PinestampTown_EventScript_Carmine_11:
# 1338 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Carmine_Text_2
# 1339 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1340 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CarminesMenu
	goto PinestampTown_EventScript_Carmine_6

PinestampTown_EventScript_Carmine_9:
# 1323 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetTale
# 1324 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CarminesTale
	goto PinestampTown_EventScript_Carmine_1

PinestampTown_EventScript_Carmine_12:
# 1332 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SwapRice
	goto PinestampTown_EventScript_Carmine_11


PinestampTown_EventScript_CarminesMenu:
# 1348 "data/maps/PinestampTown/scripts.pory"
	dynmultichoice 12, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampTown_EventScript_CarminesMenu_Text_0, PinestampTown_EventScript_CarminesMenu_Text_1, PinestampTown_EventScript_CarminesMenu_Text_2
	return


	.align 2
# 1352 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_Carmine:
# 1353 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FRESH_START_MOCHI
	.2byte ITEM_NONE

PinestampTown_EventScript_FirstMochi:
# 1358 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_0
# 1359 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_1
# 1360 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_2
# 1361 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_FirstMochi_Text_3
# 1362 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1363 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_PushMochi
# 1364 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1365 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampTown_EventScript_FirstMochi_2
# 1369 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1370 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_TakeFreeMochi
# 1371 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_FirstMochi_5
# 1375 "data/maps/PinestampTown/scripts.pory"
	giveitem VAR_0x8005
# 1376 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_6
	return

PinestampTown_EventScript_FirstMochi_2:
# 1366 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_4
	return

PinestampTown_EventScript_FirstMochi_5:
# 1372 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_5
	return


PinestampTown_EventScript_CarmineSaysHello:
# 1381 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8007, LOCALID_PINESTAMP_PURPLE_MOCHI
# 1382 "data/maps/PinestampTown/scripts.pory"
	call Kitakami_EventScript_Talk
# 1383 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_CarmineSaysHello_2
# 1386 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_CarmineSaysHello_5
# 1390 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_CarmineSaysHello_8
# 1394 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetStory
# 1395 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_CAUGHT
	goto_if_eq PinestampTown_EventScript_CarmineSaysHello_11
# 1398 "data/maps/PinestampTown/scripts.pory"
	random 3
PinestampTown_EventScript_CarmineSaysHello_10:
# 1400 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1401 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_CarmineSaysHello_16
# 1402 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_CarmineSaysHello_17
# 1403 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_CarmineSaysHello_18
# 1404 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_5
PinestampTown_EventScript_CarmineSaysHello_14:
	return

PinestampTown_EventScript_CarmineSaysHello_2:
	return

PinestampTown_EventScript_CarmineSaysHello_5:
# 1387 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_0
	return

PinestampTown_EventScript_CarmineSaysHello_8:
# 1391 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_1
	return

PinestampTown_EventScript_CarmineSaysHello_11:
# 1396 "data/maps/PinestampTown/scripts.pory"
	random 4
	goto PinestampTown_EventScript_CarmineSaysHello_10

PinestampTown_EventScript_CarmineSaysHello_16:
# 1401 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_2
	goto PinestampTown_EventScript_CarmineSaysHello_14

PinestampTown_EventScript_CarmineSaysHello_17:
# 1402 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_3
	goto PinestampTown_EventScript_CarmineSaysHello_14

PinestampTown_EventScript_CarmineSaysHello_18:
# 1403 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_4
	goto PinestampTown_EventScript_CarmineSaysHello_14


PinestampTown_EventScript_CarminesTale:
# 1411 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1412 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_CarminesTale_3
# 1415 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_CarminesTale_4
# 1418 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_CarminesTale_5
# 1421 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_CarminesTale_6
# 1424 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_CarminesTale_7
PinestampTown_EventScript_CarminesTale_1:
	return

PinestampTown_EventScript_CarminesTale_3:
# 1413 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_0
# 1414 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_1
	goto PinestampTown_EventScript_CarminesTale_1

PinestampTown_EventScript_CarminesTale_4:
# 1416 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_2
# 1417 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_3
	goto PinestampTown_EventScript_CarminesTale_1

PinestampTown_EventScript_CarminesTale_5:
# 1419 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_4
# 1420 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_5
	goto PinestampTown_EventScript_CarminesTale_1

PinestampTown_EventScript_CarminesTale_6:
# 1422 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_6
# 1423 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_7
	goto PinestampTown_EventScript_CarminesTale_1

PinestampTown_EventScript_CarminesTale_7:
# 1425 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_8
# 1426 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_9
	goto PinestampTown_EventScript_CarminesTale_1


PinestampTown_EventScript_SwapRice:
# 1432 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_CheckMochi
PinestampTown_EventScript_SwapRice_2:
# 1433 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_MOCHI_READY
	goto_if_eq PinestampTown_EventScript_SwapRice_3
# 1463 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_MOCHI_GONE
	goto_if_eq PinestampTown_EventScript_SwapRice_6
# 1471 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_5
# 1472 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetTip
# 1473 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_TIP_BARN
	goto_if_eq PinestampTown_EventScript_SwapRice_12
PinestampTown_EventScript_SwapRice_11:
	return

PinestampTown_EventScript_SwapRice_3:
# 1434 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_SwapRice_Text_0
# 1435 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1436 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_PushMochi
# 1437 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1438 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampTown_EventScript_SwapRice_9
# 1441 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1442 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_SwapRice_Text_1
# 1443 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1444 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_PushAmounts
# 1446 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, MULTI_B_PRESSED, DYN_MULTICHOICE_CB_NONE
# 1447 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampTown_EventScript_SwapRice_18
PinestampTown_EventScript_SwapRice_17:
# 1461 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_CheckMochi
	goto PinestampTown_EventScript_SwapRice_2

PinestampTown_EventScript_SwapRice_6:
# 1464 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_3
# 1465 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetTip
# 1466 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_TIP_TERRACES
	goto_if_eq PinestampTown_EventScript_SwapRice_15
PinestampTown_EventScript_SwapRice_14:
	return

PinestampTown_EventScript_SwapRice_9:
	return

PinestampTown_EventScript_SwapRice_12:
# 1474 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_6
	goto PinestampTown_EventScript_SwapRice_11

PinestampTown_EventScript_SwapRice_15:
# 1467 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_4
	goto PinestampTown_EventScript_SwapRice_14

PinestampTown_EventScript_SwapRice_18:
# 1448 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1449 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_SwapRice
# 1450 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_SwapRice_20
# 1458 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_2
	goto PinestampTown_EventScript_SwapRice_17

PinestampTown_EventScript_SwapRice_20:
# 1451 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1452 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_VITAL_THROW2
# 1453 "data/maps/PinestampTown/scripts.pory"
	delay 24
# 1454 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_VITAL_THROW2
# 1455 "data/maps/PinestampTown/scripts.pory"
	delay 24
# 1456 "data/maps/PinestampTown/scripts.pory"
	giveitem VAR_0x8005, VAR_0x8006
	goto PinestampTown_EventScript_SwapRice_17


PinestampTown_EventScript_SetUpMarket::
# 1483 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 9, 0x300, TRUE
# 1484 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 9, 0x301, TRUE
# 1485 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 9, 0x302, TRUE
# 1486 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 10, 0x308, TRUE
# 1487 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 10, 0x309, TRUE
# 1488 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 10, 0x30A, TRUE
# 1489 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 14, 0x2A0, FALSE
# 1490 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 14, 0x2A1, FALSE
# 1491 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 14, 0x2A2, FALSE
# 1492 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 14, 0x330, FALSE
# 1493 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 14, 0x331, FALSE
# 1494 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 14, 0x332, FALSE
# 1495 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 14, 0x310, FALSE
# 1496 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 14, 0x311, FALSE
# 1497 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 14, 0x312, FALSE
# 1498 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 14, 0x350, FALSE
# 1499 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 14, 0x351, FALSE
# 1500 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 14, 0x352, FALSE
# 1501 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 15, 0x2A8, TRUE
# 1502 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 15, 0x2A9, TRUE
# 1503 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 15, 0x2AA, TRUE
# 1504 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 15, 0x338, TRUE
# 1505 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 15, 0x339, TRUE
# 1506 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 15, 0x33A, TRUE
# 1507 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 15, 0x318, TRUE
# 1508 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 15, 0x319, TRUE
# 1509 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 15, 0x31A, TRUE
# 1510 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 15, 0x358, TRUE
# 1511 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 15, 0x359, TRUE
# 1512 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 15, 0x35A, TRUE
# 1513 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 16, 0x2B0, TRUE
# 1514 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 16, 0x2B1, FALSE
# 1515 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 16, 0x2B2, TRUE
# 1516 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 16, 0x340, TRUE
# 1517 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 16, 0x341, FALSE
# 1518 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 16, 0x342, TRUE
# 1519 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 16, 0x320, TRUE
# 1520 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 16, 0x321, FALSE
# 1521 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 16, 0x322, TRUE
# 1522 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 16, 0x360, TRUE
# 1523 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 16, 0x361, FALSE
# 1524 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 16, 0x362, TRUE
# 1525 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 17, 0x2B8, TRUE
# 1526 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 17, 0x2B9, TRUE
# 1527 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 17, 0x2BA, TRUE
# 1528 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 17, 0x348, TRUE
# 1529 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 17, 0x349, TRUE
# 1530 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 17, 0x34A, TRUE
# 1531 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 17, 0x328, TRUE
# 1532 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 17, 0x329, TRUE
# 1533 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 17, 0x32A, TRUE
# 1534 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 17, 0x368, TRUE
# 1535 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 17, 0x369, TRUE
# 1536 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 17, 0x36A, TRUE
# 1537 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 21, 0x2C0, FALSE
# 1538 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 21, 0x2C1, FALSE
# 1539 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 21, 0x2C2, FALSE
# 1540 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 21, 0x2E0, FALSE
# 1541 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 21, 0x2E1, FALSE
# 1542 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 21, 0x2E2, FALSE
# 1543 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 22, 0x2C8, TRUE
# 1544 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 22, 0x2C9, TRUE
# 1545 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 22, 0x2CA, TRUE
# 1546 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 22, 0x296, FALSE
# 1547 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 22, 0x297, FALSE
# 1548 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 22, 0x2E6, FALSE
# 1549 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 22, 0x2E7, FALSE
# 1550 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 22, 0x2E8, TRUE
# 1551 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 22, 0x2E9, TRUE
# 1552 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 22, 0x2EA, TRUE
# 1553 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 23, 0x2D0, TRUE
# 1554 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 23, 0x2D1, FALSE
# 1555 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 23, 0x2D2, TRUE
# 1556 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 23, 0x29E, FALSE
# 1557 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 23, 0x29F, FALSE
# 1558 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 23, 0x2EE, FALSE
# 1559 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 23, 0x2EF, FALSE
# 1560 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 23, 0x2F0, TRUE
# 1561 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 23, 0x2F1, FALSE
# 1562 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 23, 0x2F2, TRUE
# 1563 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 24, 0x2D8, TRUE
# 1564 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 24, 0x2D9, TRUE
# 1565 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 24, 0x2DA, TRUE
# 1566 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 24, 0x2A6, TRUE
# 1567 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 24, 0x2A7, TRUE
# 1568 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 24, 0x2F6, TRUE
# 1569 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 24, 0x2F7, TRUE
# 1570 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 24, 0x2F8, TRUE
# 1571 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 24, 0x2F9, TRUE
# 1572 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 24, 0x2FA, TRUE
	return


# 582 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_0:
# 582 "data/maps/PinestampTown/scripts.pory"
	walk_right
	step_end

# 587 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_1:
# 587 "data/maps/PinestampTown/scripts.pory"
	walk_left
	step_end

# 591 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_2:
# 591 "data/maps/PinestampTown/scripts.pory"
	walk_up
	step_end

# 595 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_3:
# 595 "data/maps/PinestampTown/scripts.pory"
	walk_down
	step_end

# 868 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Pitch_Movement_0:
# 868 "data/maps/PinestampTown/scripts.pory"
	walk_fast_right
	step_end

# 870 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Pitch_Movement_1:
# 870 "data/maps/PinestampTown/scripts.pory"
	walk_fast_left
	step_end

# 1093 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Thanks_Movement_0:
# 1093 "data/maps/PinestampTown/scripts.pory"
	jump_in_place_right
# 1093 "data/maps/PinestampTown/scripts.pory"
	jump_in_place_right
	step_end

PinestampTown_EventScript_TownSign_Text_0:
# 85 "data/maps/PinestampTown/scripts.pory"
	.string "Pinestamp Town\n"
	.string "“A quiet town among the pines.”$"

PinestampTown_EventScript_Npc1_Text_0:
# 89 "data/maps/PinestampTown/scripts.pory"
	.string "The pine trees keep Pinestamp cool,\n"
	.string "even in the dry season.$"

PinestampTown_EventScript_Npc2_Text_0:
# 93 "data/maps/PinestampTown/scripts.pory"
	.string "Bug Pokémon love pine sap. Check the\n"
	.string "trees around town for a surprise!$"

PinestampTown_EventScript_Npc3_Text_0:
# 97 "data/maps/PinestampTown/scripts.pory"
	.string "Most Trainers pass straight through on\n"
	.string "their way somewhere else. Stop and\l"
	.string "smell the pines, I say.$"

PinestampTown_EventScript_Gardener_Text_0:
# 102 "data/maps/PinestampTown/scripts.pory"
	.string "Look at these poor flowers. What they\n"
	.string "need is a bit of mulch, but nobody in\l"
	.string "Pinestamp sells any!\p"
	.string "I've heard there's someone selling it\n"
	.string "over near Changu City. I bet it'd do\l"
	.string "wonders for your crops, too.$"

PinestampTown_EventScript_Greengrocer_Text_0:
# 114 "data/maps/PinestampTown/scripts.pory"
	.string "We did it! One big stall, and not a thing\n"
	.string "left on his that anybody wants. Go and\l"
	.string "tell him so!$"

PinestampTown_EventScript_Greengrocer_Text_1:
# 116 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Co-op! Every\n"
	.string "stall on the green, all in it together.\p"
	.string "Sold today: {STR_VAR_1}\n"
	.string "Needed: {STR_VAR_2}$"

PinestampTown_EventScript_Greengrocer_Text_2:
# 119 "data/maps/PinestampTown/scripts.pory"
	.string "Happy harvest! Pak choi, tomatoes,\n"
	.string "carrots! There's a lantern over every\l"
	.string "one of them.$"

PinestampTown_EventScript_Greengrocer_Text_3:
# 121 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Anybody?\n"
	.string "They've all gone across the lane. He's\l"
	.string "asking half what I am.$"

PinestampTown_EventScript_Greengrocer_Text_4:
# 125 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! And if you\n"
	.string "want to try selling your own, that pitch\l"
	.string "across the lane is yours now. We all\l"
	.string "agreed.$"

PinestampTown_EventScript_Greengrocer_Text_5:
# 127 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Everything\n"
	.string "on this stall grew right here in\l"
	.string "Pinestamp.$"

PinestampTown_EventScript_Greengrocer_Text_6:
# 139 "data/maps/PinestampTown/scripts.pory"
	.string "You've got a bed at the allotments,\n"
	.string "haven't you? What can I do for you?$"

PinestampTown_EventScript_Greengrocer_Text_7:
# 141 "data/maps/PinestampTown/scripts.pory"
	.string "Good to see you, partner! What'll it be?$"

PinestampTown_EventScript_Greengrocer_Text_8:
# 149 "data/maps/PinestampTown/scripts.pory"
	.string "I'll take nearly anything you can grow,\n"
	.string "and veg boxes too. But your farm\l"
	.string "store's got nothing for me today.$"

PinestampTown_EventScript_Greengrocer_Text_9:
# 155 "data/maps/PinestampTown/scripts.pory"
	.string "I sell them in packs of six. Which would\n"
	.string "you like?$"

PinestampTown_EventScript_Greengrocer_Text_10:
# 158 "data/maps/PinestampTown/scripts.pory"
	.string "See you next market day!$"

PinestampTown_EventScript_Baker_Text_0:
# 170 "data/maps/PinestampTown/scripts.pory"
	.string "Bread, still warm! I've been baking since\n"
	.string "four this morning.$"

PinestampTown_EventScript_Baker_Text_1:
# 172 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Bakery! The\n"
	.string "ovens came at last, so it's fresh bread\l"
	.string "every day now.$"

PinestampTown_EventScript_Baker_Text_2:
# 176 "data/maps/PinestampTown/scripts.pory"
	.string "Mind the crumbs!$"

PinestampTown_EventScript_Baker_Text_3:
# 188 "data/maps/PinestampTown/scripts.pory"
	.string "There you are! I kept some toast back\n"
	.string "for you.$"

PinestampTown_EventScript_Baker_Text_4:
# 196 "data/maps/PinestampTown/scripts.pory"
	.string "He's made me an offer for the bakery.\n"
	.string "It's a lot of money. I said I'd think\l"
	.string "about it, and I haven't slept since.$"

PinestampTown_EventScript_Baker_Text_5:
# 197 "data/maps/PinestampTown/scripts.pory"
	.string "Zigzagoon, Pikachu, Meowth! I've been\n"
	.string "painting masks since Monday. The\l"
	.string "bread's under the counter, if you want\l"
	.string "some.$"

PinestampTown_EventScript_Baker_Text_6:
# 198 "data/maps/PinestampTown/scripts.pory"
	.string "Co-op bread, still warm! I've never sold\n"
	.string "so much in one morning!$"

PinestampTown_EventScript_Baker_Text_7:
# 200 "data/maps/PinestampTown/scripts.pory"
	.string "Two new ovens, and I've already run out\n"
	.string "of flour. If you ever grow wheat or\l"
	.string "pumpkins, keep some for me.$"

PinestampTown_EventScript_Baker_Text_8:
# 201 "data/maps/PinestampTown/scripts.pory"
	.string "I've got the bread and I've got the\n"
	.string "customers. What I haven't got is enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Baker_Text_9:
# 214 "data/maps/PinestampTown/scripts.pory"
	.string "Wheat, flour, pumpkins, or anything\n"
	.string "you've baked yourself. Bring them to me!\l"
	.string "I pay better than the greengrocer.$"

PinestampTown_EventScript_HoneySeller_Text_0:
# 253 "data/maps/PinestampTown/scripts.pory"
	.string "The jam is my own recipe, dear. The\n"
	.string "honey is all Combee's work.$"

PinestampTown_EventScript_HoneySeller_Text_1:
# 256 "data/maps/PinestampTown/scripts.pory"
	.string "Take care, dear.$"

PinestampTown_EventScript_HoneySeller_Text_2:
# 258 "data/maps/PinestampTown/scripts.pory"
	.string "My Combee like to stretch their wings\n"
	.string "on the green. Come and see my stall on\l"
	.string "market day, dear.$"

PinestampTown_EventScript_HoneySeller_Text_3:
# 272 "data/maps/PinestampTown/scripts.pory"
	.string "He says my stall would look lovely in a\n"
	.string "museum, dear. Such nice manners. I\l"
	.string "nearly threw a jar at him.$"

PinestampTown_EventScript_HoneySeller_Text_4:
# 273 "data/maps/PinestampTown/scripts.pory"
	.string "Candyfloss, dear! It's only sugar and\n"
	.string "air, but the Combee are furious about\l"
	.string "it. I've still got the honey.$"

PinestampTown_EventScript_HoneySeller_Text_5:
# 274 "data/maps/PinestampTown/scripts.pory"
	.string "It's all one stall today, dear! I've sold\n"
	.string "two loaves and a kueh, and I don't even\l"
	.string "bake.$"

PinestampTown_EventScript_HoneySeller_Text_6:
# 276 "data/maps/PinestampTown/scripts.pory"
	.string "Combee know every flower in town, dear.\n"
	.string "They speak very highly of your beds.$"

PinestampTown_EventScript_HoneySeller_Text_7:
# 277 "data/maps/PinestampTown/scripts.pory"
	.string "All day with honey, and do you know what\n"
	.string "I want for my tea? A good sharp pickle.$"

PinestampTown_EventScript_HoneySeller_Text_8:
# 290 "data/maps/PinestampTown/scripts.pory"
	.string "I need strawberries, dear, or jam if\n"
	.string "you've made some. And I'm very fond of\l"
	.string "pickles.$"

PinestampTown_EventScript_Florist_Text_0:
# 310 "data/maps/PinestampTown/scripts.pory"
	.string "It's Goldeen instead of geraniums\n"
	.string "today! They're much harder to arrange.$"

PinestampTown_EventScript_Florist_Text_1:
# 312 "data/maps/PinestampTown/scripts.pory"
	.string "I've tied a flower to every bag the\n"
	.string "Co-op's sold today. I've nearly run out\l"
	.string "of flowers!$"

PinestampTown_EventScript_Florist_Text_2:
# 314 "data/maps/PinestampTown/scripts.pory"
	.string "I pick them before sunrise, while\n"
	.string "they're still cool. That way they last\l"
	.string "all week.$"

PinestampTown_EventScript_Florist_Text_3:
# 318 "data/maps/PinestampTown/scripts.pory"
	.string "I've got plants in pots today, too. They\n"
	.string "like it indoors. What'll it be?$"

PinestampTown_EventScript_Florist_Text_4:
# 321 "data/maps/PinestampTown/scripts.pory"
	.string "Scoop Goldeen$"

PinestampTown_EventScript_Florist_Text_5:
# 323 "data/maps/PinestampTown/scripts.pory"
	.string "Buy plants$"

PinestampTown_EventScript_Florist_Text_6:
# 324 "data/maps/PinestampTown/scripts.pory"
	.string "Sell produce$"

PinestampTown_EventScript_Florist_Text_7:
# 325 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing$"

PinestampTown_EventScript_Florist_Text_8:
# 333 "data/maps/PinestampTown/scripts.pory"
	.string "Pick one you'd like to wake up to!$"

PinestampTown_EventScript_Florist_Text_9:
# 339 "data/maps/PinestampTown/scripts.pory"
	.string "Do you grow wheat? I could use some\n"
	.string "straw, and I can never find enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Florist_Text_10:
# 344 "data/maps/PinestampTown/scripts.pory"
	.string "Thanks for stopping by!$"

PinestampTown_EventScript_SatayGriller_Text_0:
# 352 "data/maps/PinestampTown/scripts.pory"
	.string "Festival satay! It's the same as the\n"
	.string "other satay, but there's a lantern over\l"
	.string "it, so it's two sticks for your trouble.$"

PinestampTown_EventScript_SatayGriller_Text_1:
# 355 "data/maps/PinestampTown/scripts.pory"
	.string "The secret is in the peanut sauce. No, I\n"
	.string "won't tell you what it is!$"

PinestampTown_EventScript_CoconutSeller_Text_0:
# 360 "data/maps/PinestampTown/scripts.pory"
	.string "I've been here since six this morning\n"
	.string "and I'm staying until midnight. I've had\l"
	.string "eleven coconuts.$"

PinestampTown_EventScript_CoconutSeller_Text_1:
# 363 "data/maps/PinestampTown/scripts.pory"
	.string "Fresh coconut! Fresh sugarcane juice!\n"
	.string "Nothing beats it in the dry season.$"

PinestampTown_EventScript_KuehSeller_Text_0:
# 371 "data/maps/PinestampTown/scripts.pory"
	.string "Co-op kueh, in every colour!\n"
	.string "Grandmother says it's about time we all\l"
	.string "got organised.$"

PinestampTown_EventScript_KuehSeller_Text_1:
# 373 "data/maps/PinestampTown/scripts.pory"
	.string "Festival kueh! Grandmother's allowed me\n"
	.string "one new colour. She's calling it a trial.$"

PinestampTown_EventScript_KuehSeller_Text_2:
# 375 "data/maps/PinestampTown/scripts.pory"
	.string "Kueh in every colour! It's my\n"
	.string "grandmother's recipe, so I'm not allowed\l"
	.string "to change a thing.$"

PinestampTown_EventScript_KuehSeller_Text_3:
# 381 "data/maps/PinestampTown/scripts.pory"
	.string "What can I do for you?$"

PinestampTown_EventScript_KuehSeller_Text_4:
# 387 "data/maps/PinestampTown/scripts.pory"
	.string "She was strict about the sweetcorn and\n"
	.string "the pumpkin, too. They have to be local.\l"
	.string "Do you grow any?$"

PinestampTown_EventScript_KuehSeller_Text_5:
# 392 "data/maps/PinestampTown/scripts.pory"
	.string "Grandmother says hello!$"

PinestampTown_EventScript_ShavedIceSeller_Text_0:
# 400 "data/maps/PinestampTown/scripts.pory"
	.string "Shaved ice! I've put edible glitter on\n"
	.string "it. I've put it on me as well, by\l"
	.string "accident.$"

PinestampTown_EventScript_ShavedIceSeller_Text_1:
# 403 "data/maps/PinestampTown/scripts.pory"
	.string "Shaved ice! Eat it quickly. In this heat,\n"
	.string "it's a race!$"

PinestampTown_EventScript_Shopper1_Text_0:
# 411 "data/maps/PinestampTown/scripts.pory"
	.string "Who needs that other stall? I've bought\n"
	.string "one of everything from the Co-op, and\l"
	.string "I'm going round again!$"

PinestampTown_EventScript_Shopper1_Text_1:
# 413 "data/maps/PinestampTown/scripts.pory"
	.string "Two cabbages for the price of half a\n"
	.string "cabbage! I don't know how they do it. I\l"
	.string "haven't asked.$"

PinestampTown_EventScript_Shopper1_Text_2:
# 417 "data/maps/PinestampTown/scripts.pory"
	.string "I came for the satay. Then I smelled the\n"
	.string "bread. Now I can't decide!$"

PinestampTown_EventScript_Shopper2_Text_0:
# 424 "data/maps/PinestampTown/scripts.pory"
	.string "I bought a carrot over there last time.\n"
	.string "It didn't taste of anything! I'm\l"
	.string "sticking to the Co-op.$"

PinestampTown_EventScript_Shopper2_Text_1:
# 426 "data/maps/PinestampTown/scripts.pory"
	.string "It's all so cheap! And it's local. It says\n"
	.string "so on the box, look.$"

PinestampTown_EventScript_Shopper2_Text_2:
# 430 "data/maps/PinestampTown/scripts.pory"
	.string "I come up from Changu City every market\n"
	.string "day. You can't get jam like this at a\l"
	.string "Poké Mart.$"

PinestampTown_EventScript_Shopper3_Text_0:
# 435 "data/maps/PinestampTown/scripts.pory"
	.string "Open until midnight, and lanterns all\n"
	.string "round the green! I'm staying until\l"
	.string "somebody sweeps me up.$"

PinestampTown_EventScript_Shopper3_Text_1:
# 438 "data/maps/PinestampTown/scripts.pory"
	.string "Wednesdays and Saturdays, six in the\n"
	.string "morning until eight at night. I haven't\l"
	.string "missed a market in years.$"

PinestampTown_EventScript_SurplusMat_Text_0:
# 444 "data/maps/PinestampTown/scripts.pory"
	.string "“Allotment surplus. Pay what you like.”\p"
	.string "Somebody's been and bought nearly all\n"
	.string "of it already.$"

PinestampTown_EventScript_PackedStall_Text_0:
# 452 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Market days: Wednesday and Saturday,\n"
	.string "6 AM to 8 PM”$"

PinestampTown_EventScript_TycoonOnGreen_Text_0:
# 607 "data/maps/PinestampTown/scripts.pory"
	.string "I've got my eye on that pitch across\n"
	.string "the lane. Next market day, partner!\l"
	.string "Bring everything you can carry.$"

PinestampTown_EventScript_Offer_Text_0:
# 619 "data/maps/PinestampTown/scripts.pory"
	.string "So you're the one who grows all this!\n"
	.string "Carrots with the mud still on them.\l"
	.string "People in Juran City would pay extra for\l"
	.string "that mud.$"

PinestampTown_EventScript_Offer_Text_1:
# 621 "data/maps/PinestampTown/scripts.pory"
	.string "The name's {STR_VAR_1}.\n"
	.string "Tycoon {STR_VAR_1}, they call me.\p"
	.string "They're very kind. I'm in hotels, mostly.\p"
	.string "This is my new venture. Grand Table!\n"
	.string "“From our field to your table.” All it\l"
	.string "needs is a field.$"

PinestampTown_EventScript_Offer_Text_2:
# 622 "data/maps/PinestampTown/scripts.pory"
	.string "So here's my offer. I'll buy up to 30 of\n"
	.string "any crop you grow, at every market, for\l"
	.string "a quarter more than full price.\p"
	.string "It doesn't matter what the stalls say\n"
	.string "they've had enough of. I never have\l"
	.string "enough.$"

PinestampTown_EventScript_Offer_Text_3:
# 623 "data/maps/PinestampTown/scripts.pory"
	.string "It's all in the contract. There's a little\n"
	.string "small print, but there always is! Don't\l"
	.string "trouble yourself with it.\p"
	.string "What do you say? Partners?$"

PinestampTown_EventScript_Offer_Text_4:
# 625 "data/maps/PinestampTown/scripts.pory"
	.string "Changed your mind? Nobody's counting!\n"
	.string "The offer stands. Up to 30 of any crop,\l"
	.string "at every market, and a quarter more\l"
	.string "than full price.$"

PinestampTown_EventScript_Offer_Text_5:
# 626 "data/maps/PinestampTown/scripts.pory"
	.string "So, what do you say? Partners?$"

PinestampTown_EventScript_Offer_Text_6:
# 631 "data/maps/PinestampTown/scripts.pory"
	.string "Not today? Quite right. Never sign\n"
	.string "anything on an empty stomach.\p"
	.string "I'll ask you again. I'm a very patient\n"
	.string "man.$"

PinestampTown_EventScript_Offer_Text_7:
# 638 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} signed the contract with\n"
	.string "Grand Table.$"

PinestampTown_EventScript_Offer_Text_8:
# 641 "data/maps/PinestampTown/scripts.pory"
	.string "Splendid! Keep the pen. You'll find we\n"
	.string "look after our growers.$"

PinestampTown_EventScript_Tycoon_Text_0:
# 657 "data/maps/PinestampTown/scripts.pory"
	.string "No hard feelings about the contract! I\n"
	.string "never hold a grudge. They don't pay\l"
	.string "anything.$"

PinestampTown_EventScript_TycoonPartner_Text_0:
# 668 "data/maps/PinestampTown/scripts.pory"
	.string "There's my favourite grower! What have\n"
	.string "you got for me today?$"

PinestampTown_EventScript_TycoonPartner_Text_1:
# 670 "data/maps/PinestampTown/scripts.pory"
	.string "Ah, partner. The price has come down a\n"
	.string "little, I'm afraid. A fifth under the\l"
	.string "market. It's all there on page four, in\l"
	.string "the small print.$"

PinestampTown_EventScript_TycoonPartner_Text_2:
# 674 "data/maps/PinestampTown/scripts.pory"
	.string "Sell crops$"

PinestampTown_EventScript_TycoonPartner_Text_3:
# 676 "data/maps/PinestampTown/scripts.pory"
	.string "Look at the ledger$"

PinestampTown_EventScript_TycoonPartner_Text_4:
# 678 "data/maps/PinestampTown/scripts.pory"
	.string "End the contract$"

PinestampTown_EventScript_TycoonPartner_Text_5:
# 686 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing left in that store of yours? I\n"
	.string "take crops, fresh from the ground, up\l"
	.string "to 30 of each. Do grow faster!$"

PinestampTown_EventScript_TycoonPartner_Text_6:
# 689 "data/maps/PinestampTown/scripts.pory"
	.string "A pleasure, as always.$"

PinestampTown_EventScript_TycoonPartner_Text_7:
# 694 "data/maps/PinestampTown/scripts.pory"
	.string "End it? My dear partner! Who else is\n"
	.string "going to pay you for all those carrots?\p"
	.string "You're quite sure?$"

PinestampTown_EventScript_TycoonPartner_Text_8:
# 701 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} tore up the contract!$"

PinestampTown_EventScript_TycoonPartner_Text_9:
# 704 "data/maps/PinestampTown/scripts.pory"
	.string "Well! That was only a copy, but I do take\n"
	.string "the point.\p"
	.string "It's a small town, you know. I wonder\n"
	.string "whether they'll have you back.$"

PinestampTown_EventScript_TycoonPartner_Text_10:
# 706 "data/maps/PinestampTown/scripts.pory"
	.string "I thought so. You've a head for\n"
	.string "business.$"

PinestampTown_EventScript_TycoonPartner_Text_11:
# 709 "data/maps/PinestampTown/scripts.pory"
	.string "Any time. My door's always open. It's a\n"
	.string "stall, you see.$"

PinestampTown_EventScript_Ledger_Text_0:
# 716 "data/maps/PinestampTown/scripts.pory"
	.string "The tycoon turns round to shake a\n"
	.string "customer's hand. The ledger's lying open\l"
	.string "next to the pumpkins.$"

PinestampTown_EventScript_Ledger_Text_1:
# 717 "data/maps/PinestampTown/scripts.pory"
	.string "“Carrots, 900. Cabbages, 600. In by air.\n"
	.string "Collect from Changu Airport, crates by\l"
	.string "the trucks.”$"

PinestampTown_EventScript_Ledger_Text_2:
# 718 "data/maps/PinestampTown/scripts.pory"
	.string "“Labels, GROWN IN PINESTAMP: 5,000.\n"
	.string "To go on before the van leaves.”$"

PinestampTown_EventScript_Ledger_Text_3:
# 719 "data/maps/PinestampTown/scripts.pory"
	.string "“Paid to T., for loading and for hands.”\p"
	.string "“Paid to farms in Pinestamp, not\n"
	.string "counting {PLAYER}: ¥0.”$"

PinestampTown_EventScript_Ledger_Text_4:
# 722 "data/maps/PinestampTown/scripts.pory"
	.string "Admiring my handwriting? Everybody\n"
	.string "does.$"

PinestampTown_EventScript_TycoonShowdown_Text_0:
# 731 "data/maps/PinestampTown/scripts.pory"
	.string "A co-op! All the little stalls in one big\n"
	.string "one. How charming.\p"
	.string "I give it until lunchtime. I've been\n"
	.string "doing this for a very long time.$"

PinestampTown_EventScript_TycoonShowdown_Text_1:
# 735 "data/maps/PinestampTown/scripts.pory"
	.string "Not one carrot since ten o'clock. Not\n"
	.string "one! Do you know how long it is since\l"
	.string "anybody outsold me at my own table?$"

PinestampTown_EventScript_TycoonShowdown_Text_2:
# 736 "data/maps/PinestampTown/scripts.pory"
	.string "Let's settle this like business people.\n"
	.string "One battle. If I win, your little Co-op\l"
	.string "packs up and goes home.\p"
	.string "If you win, I do. That's fair, isn't it?\n"
	.string "I'm always fair.$"

PinestampTown_EventScript_TycoonShowdown_Text_3:
# 738 "data/maps/PinestampTown/scripts.pory"
	.string "Take your time. It isn't as if I've got\n"
	.string "any customers.$"

PinestampTown_EventScript_TycoonShowdown_Text_4:
# 744 "data/maps/PinestampTown/scripts.pory"
	.string "Well, well. You drive a hard bargain, and\n"
	.string "you don't even charge for it.\p"
	.string "It's a pretty little town. You're\n"
	.string "welcome to it.$"

PinestampTown_EventScript_TycoonShowdown_Text_5:
# 745 "data/maps/PinestampTown/scripts.pory"
	.string "I've got a hotel to open, and there are\n"
	.string "much bigger tables than this one. Do\l"
	.string "look me up, if you're ever in Juran City.\p"
	.string "I never forget a face that's cost me\n"
	.string "money.$"

PinestampTown_EventScript_TycoonShowdown_Text_6:
# 772 "data/maps/PinestampTown/scripts.pory"
	.string "Grand Table has packed up and gone!$"

PinestampTown_EventScript_TycoonShowdown_Text_7:
# 775 "data/maps/PinestampTown/scripts.pory"
	.string "There's something in the grass, where\n"
	.string "the tycoon was standing.$"

PinestampTown_EventScript_TycoonShowdown_Text_8:
# 778 "data/maps/PinestampTown/scripts.pory"
	.string "“Grand Juran Hotel & Casino.”\n"
	.string "But the sign in Juran City says it\l"
	.string "hasn't opened yet…$"

PinestampTown_EventScript_GrandTableHand_Text_0:
# 793 "data/maps/PinestampTown/scripts.pory"
	.string "Nobody's bought anything for an hour.\n"
	.string "Can I go home now? This apron itches.$"

PinestampTown_EventScript_GrandTableHand_Text_1:
# 795 "data/maps/PinestampTown/scripts.pory"
	.string "You're the one who grows things, right?\n"
	.string "Out of the ground? Huh.\p"
	.string "Talk to the boss if you're selling. I\n"
	.string "only do the stacking.$"

PinestampTown_EventScript_GrandTableHand_Text_2:
# 797 "data/maps/PinestampTown/scripts.pory"
	.string "Grand Table. From our field to your\n"
	.string "table.\p"
	.string "What field? The, er, big one. With the\n"
	.string "plants in it.$"

PinestampTown_EventScript_GrandTable_Text_0:
# 810 "data/maps/PinestampTown/scripts.pory"
	.string "“Grown in Pinestamp”, says the stamp on\n"
	.string "every box. It's all half the price of\l"
	.string "anything on the green.$"

PinestampTown_EventScript_GrandTable_Text_1:
# 815 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Grand Table. From our field to your\n"
	.string "table.”$"

PinestampTown_EventScript_KuehCart_Text_0:
# 823 "data/maps/PinestampTown/scripts.pory"
	.string "“No kueh today. Nobody was buying, so\n"
	.string "we've stayed at home. Grandmother\l"
	.string "sends her love.”$"

PinestampTown_EventScript_Pitch_Text_0:
# 836 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“This pitch is {PLAYER}'s. With love\n"
	.string "from everybody on the green.”$"

PinestampTown_EventScript_Pitch_Text_1:
# 842 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch. Everybody's been already,\n"
	.string "and they all went home with something\l"
	.string "to think about.$"

PinestampTown_EventScript_Pitch_Text_2:
# 846 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch, on the village green. There's\n"
	.string "nothing in the farm store to put on it.$"

PinestampTown_EventScript_Pitch_Text_3:
# 850 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch, on the village green.\n"
	.string "Open up for the day?$"

PinestampTown_EventScript_Pitch_Text_4:
# 913 "data/maps/PinestampTown/scripts.pory"
	.string "Pack up early?$"

PinestampTown_EventScript_Pitch_Text_5:
# 921 "data/maps/PinestampTown/scripts.pory"
	.string "Sold out already? I'll come earlier next\n"
	.string "time!$"

PinestampTown_EventScript_Pitch_Text_6:
# 930 "data/maps/PinestampTown/scripts.pory"
	.string "That's everybody for today!\n"
	.string "{PLAYER} packed up the pitch.$"

PinestampTown_EventScript_Pitch_Text_7:
# 932 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} packed up the pitch.$"

PinestampTown_EventScript_ServeCustomer_Text_0:
# 959 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! All your own work?\n"
	.string "I'll have {STR_VAR_2}, please.$"

PinestampTown_EventScript_ServeCustomer_Text_1:
# 960 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! That's what I came for.\n"
	.string "Make it {STR_VAR_2}!$"

PinestampTown_EventScript_ServeCustomer_Text_2:
# 963 "data/maps/PinestampTown/scripts.pory"
	.string "I came for the lanterns, but…\n"
	.string "{STR_VAR_1}! I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_3:
# 965 "data/maps/PinestampTown/scripts.pory"
	.string "They told me to come here for these.\n"
	.string "{STR_VAR_1}, please! I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_4:
# 967 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3}? That seems fair to\n"
	.string "me.\n"
	.string "{STR_VAR_1}, please. I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_5:
# 971 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! It's a bit dear, though.\n"
	.string "I'd take {STR_VAR_2}, if you'll do\l"
	.string "¥{STR_VAR_3}?$"

PinestampTown_EventScript_ServeCustomer_Text_6:
# 973 "data/maps/PinestampTown/scripts.pory"
	.string "Hmm, {STR_VAR_1}. If I have\n"
	.string "{STR_VAR_2},\n"
	.string "would ¥{STR_VAR_3} do?$"

PinestampTown_EventScript_ServeCustomer_Text_7:
# 976 "data/maps/PinestampTown/scripts.pory"
	.string "You're very kind. I'll tell all my friends!$"

PinestampTown_EventScript_ServeCustomer_Text_8:
# 979 "data/maps/PinestampTown/scripts.pory"
	.string "No? Well, it was worth asking.$"

PinestampTown_EventScript_ServeCustomer_Text_9:
# 984 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3} for {STR_VAR_1}?\n"
	.string "I'd better ask at home first.$"

PinestampTown_EventScript_ServeCustomer_Text_10:
# 985 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! Oh, but I've just\n"
	.string "eaten.\n"
	.string "Never mind.$"

PinestampTown_EventScript_ServeCustomer_Text_11:
# 986 "data/maps/PinestampTown/scripts.pory"
	.string "I'll have another look round, and I\n"
	.string "might come back. I probably won't.$"

PinestampTown_EventScript_ServeCustomer_Text_12:
# 987 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3}? My purse says no. It's\n"
	.string "a very strict purse.$"

PinestampTown_EventScript_CalledToTheGate_Text_0:
# 1071 "data/maps/PinestampTown/scripts.pory"
	.string "The whole green's covered in lanterns\n"
	.string "and bunting!\p"
	.string "Somebody's calling. “{PLAYER}! There\n"
	.string "you are! Over here, by the gate!”$"

PinestampTown_EventScript_Thanks_Text_0:
# 1086 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER}! You took your time. We've\n"
	.string "been standing here since breakfast,\l"
	.string "trying to look surprised.\p"
	.string "It's the harvest festival! We haven't\n"
	.string "had one of these in twenty years.$"

PinestampTown_EventScript_Thanks_Text_1:
# 1089 "data/maps/PinestampTown/scripts.pory"
	.string "There was never anything to celebrate.\n"
	.string "There was one carrot in the\l"
	.string "greengrocer's, and everybody was being\l"
	.string "polite about it.$"

PinestampTown_EventScript_Thanks_Text_2:
# 1092 "data/maps/PinestampTown/scripts.pory"
	.string "Then you came along, dear. And now\n"
	.string "there isn't a stall on the green you\l"
	.string "haven't had a hand in.$"

PinestampTown_EventScript_Thanks_Text_3:
# 1095 "data/maps/PinestampTown/scripts.pory"
	.string "AND you got rid of that tycoon! His\n"
	.string "stamps weren't even real!$"

PinestampTown_EventScript_Thanks_Text_4:
# 1098 "data/maps/PinestampTown/scripts.pory"
	.string "What they're trying to say is thank you.\n"
	.string "So here. We all put something in for it,\l"
	.string "and the carver did the polishing.$"

PinestampTown_EventScript_Thanks_Text_5:
# 1102 "data/maps/PinestampTown/scripts.pory"
	.string "It's a Gold Shield, only you've no room\n"
	.string "left for it at home! I'll leave it with\l"
	.string "the judge. Ask about it on the green\l"
	.string "when you've made some space.$"

PinestampTown_EventScript_Thanks_Text_6:
# 1105 "data/maps/PinestampTown/scripts.pory"
	.string "Hang it up somewhere it'll catch the\n"
	.string "sun.\p"
	.string "Now go on! There are Goldeen to scoop,\n"
	.string "and masks, and a Harvest Show to enter.\l"
	.string "And that pitch of yours is still open, if\l"
	.string "you can't stop working for five minutes.$"

PinestampTown_EventScript_Thanks_Text_7:
# 1106 "data/maps/PinestampTown/scripts.pory"
	.string "I've got to get back. Somebody's got to\n"
	.string "mind the allotments!$"

PinestampTown_EventScript_ShowJudge_Text_0:
# 1120 "data/maps/PinestampTown/scripts.pory"
	.string "Seng left your shield with me. I've been\n"
	.string "giving it a rub with my sleeve.$"

PinestampTown_EventScript_ShowJudge_Text_1:
# 1125 "data/maps/PinestampTown/scripts.pory"
	.string "Still no room for it? I'll hang on to it,\n"
	.string "then. It suits me.$"

PinestampTown_EventScript_ShowJudge_Text_2:
# 1131 "data/maps/PinestampTown/scripts.pory"
	.string "One entry each, I'm afraid! Otherwise\n"
	.string "we'd be here until Sunday. Enjoy the\l"
	.string "lanterns.$"

PinestampTown_EventScript_ShowJudge_Text_3:
# 1135 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, because I'm the oldest and\l"
	.string "nobody dares to argue.\p"
	.string "This time it's for anything home-grown.\n"
	.string "The grander it is, the better its\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_4:
# 1137 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, because I'm the oldest and I\l"
	.string "get to eat it all.\p"
	.string "This time it's for anything home-made.\n"
	.string "The grander it is, the better its\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_5:
# 1139 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, and I've brought my own spoon.\p"
	.string "This time it's for jams and pickles. The\n"
	.string "grander they are, the better their\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_6:
# 1141 "data/maps/PinestampTown/scripts.pory"
	.string "Have you got something to enter? We\n"
	.string "keep what's entered, mind. That's how we\l"
	.string "know it's good.$"

PinestampTown_EventScript_ShowJudge_Text_7:
# 1144 "data/maps/PinestampTown/scripts.pory"
	.string "The table's here until midnight.$"

PinestampTown_EventScript_ShowJudge_Text_8:
# 1160 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! Let me see. Hold it up\n"
	.string "to the light. Mm. Mm-hm.$"

PinestampTown_EventScript_ShowJudge_Text_9:
# 1168 "data/maps/PinestampTown/scripts.pory"
	.string "First prize in the Harvest Show goes to\n"
	.string "{PLAYER}'s {STR_VAR_1}!$"

PinestampTown_EventScript_ShowJudge_Text_10:
# 1172 "data/maps/PinestampTown/scripts.pory"
	.string "Second prize! It would have been first,\n"
	.string "if I hadn't entered my own.$"

PinestampTown_EventScript_ShowJudge_Text_11:
# 1176 "data/maps/PinestampTown/scripts.pory"
	.string "Third prize! There's no shame in it.\n"
	.string "There were four entries.$"

PinestampTown_EventScript_ShowJudge_Text_12:
# 1181 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} won ¥{STR_VAR_2}!$"

PinestampTown_EventScript_ScoopGoldeen_Text_0:
# 1189 "data/maps/PinestampTown/scripts.pory"
	.string "Goldeen scooping! It's ¥300 a go. The\n"
	.string "net's only paper, so it gets weaker\l"
	.string "every time.\p"
	.string "Scoop one, keep three, or be very brave\n"
	.string "and get five, and you take a Goldeen\l"
	.string "home! Tear it, and they all go back.\l"
	.string "Fancy a try?$"

PinestampTown_EventScript_ScoopGoldeen_Text_1:
# 1193 "data/maps/PinestampTown/scripts.pory"
	.string "Oh, you haven't got enough on you.\n"
	.string "They'll still be here later!$"

PinestampTown_EventScript_ScoopGoldeen_Text_2:
# 1200 "data/maps/PinestampTown/scripts.pory"
	.string "Another go?$"

PinestampTown_EventScript_ScoopOnce_Text_0:
# 1210 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} slid the net into the water…$"

PinestampTown_EventScript_ScoopOnce_Text_1:
# 1216 "data/maps/PinestampTown/scripts.pory"
	.string "The net tore! The Goldeen plopped back\n"
	.string "in, and they all look very pleased with\l"
	.string "themselves.$"

PinestampTown_EventScript_ScoopOnce_Text_2:
# 1225 "data/maps/PinestampTown/scripts.pory"
	.string "Got one! In the bowl: {STR_VAR_1}\n"
	.string "Keep going?$"

PinestampTown_EventScript_ScoopOnce_Text_3:
# 1231 "data/maps/PinestampTown/scripts.pory"
	.string "FIVE! I've never seen anybody get five!\n"
	.string "The net's nothing but a hoop!$"

PinestampTown_EventScript_ScoopOnce_Text_4:
# 1234 "data/maps/PinestampTown/scripts.pory"
	.string "Go on, pick one. This one likes you. Look\n"
	.string "after it!$"

PinestampTown_EventScript_ScoopOnce_Text_5:
# 1237 "data/maps/PinestampTown/scripts.pory"
	.string "Very neat! You've got steady hands.\n"
	.string "Here, this is for you.$"

PinestampTown_EventScript_ScoopOnce_Text_6:
# 1241 "data/maps/PinestampTown/scripts.pory"
	.string "Stopping while you're ahead? Very wise.\n"
	.string "Here, have something cold.$"

PinestampTown_EventScript_NoRoomForPrize_Text_0:
# 1250 "data/maps/PinestampTown/scripts.pory"
	.string "Oh, your Bag's full! Never mind. It was a\n"
	.string "lovely bit of scooping.$"

PinestampTown_EventScript_WinGoldeen_Text_0:
# 1260 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} took the Goldeen home in a\n"
	.string "Poké Ball!$"

PinestampTown_EventScript_WinGoldeen_Text_1:
# 1265 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER}'s party is full, so the\n"
	.string "Goldeen was sent to the PC!$"

PinestampTown_EventScript_WinGoldeen_Text_2:
# 1269 "data/maps/PinestampTown/scripts.pory"
	.string "You've nowhere to put it! It's gone back\n"
	.string "in with its friends.$"

PinestampTown_EventScript_Carmine_Text_0:
# 1327 "data/maps/PinestampTown/scripts.pory"
	.string "So, what do you want?$"

PinestampTown_EventScript_Carmine_Text_1:
# 1334 "data/maps/PinestampTown/scripts.pory"
	.string "They make a Pokémon forget all its\n"
	.string "training, so that you can start again.\l"
	.string "¥300, because they take me ages.$"

PinestampTown_EventScript_Carmine_Text_2:
# 1338 "data/maps/PinestampTown/scripts.pory"
	.string "Anything else?$"

PinestampTown_EventScript_Carmine_Text_3:
# 1342 "data/maps/PinestampTown/scripts.pory"
	.string "Go on, then. Off you go. I've got rice to\n"
	.string "hit.$"

PinestampTown_EventScript_CarminesMenu_Text_0:
# 1348 "data/maps/PinestampTown/scripts.pory"
	.string "Swap some rice$"

PinestampTown_EventScript_CarminesMenu_Text_1:
# 1348 "data/maps/PinestampTown/scripts.pory"
	.string "Fresh-Start Mochi$"

PinestampTown_EventScript_CarminesMenu_Text_2:
# 1348 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing today$"

PinestampTown_EventScript_FirstMochi_Text_0:
# 1358 "data/maps/PinestampTown/scripts.pory"
	.string "Don't say anything. This is my second\n"
	.string "mortar.$"

PinestampTown_EventScript_FirstMochi_Text_1:
# 1359 "data/maps/PinestampTown/scripts.pory"
	.string "You bring the rice, and I do the hitting.\n"
	.string "It's four bundles to a mochi, and you\l"
	.string "pick what it's good for.\p"
	.string "Give one to a Pokémon and it'll get a bit\n"
	.string "stronger, like it does from battling.$"

PinestampTown_EventScript_FirstMochi_Text_2:
# 1360 "data/maps/PinestampTown/scripts.pory"
	.string "The first one's free. I need somebody\n"
	.string "to tell me they aren't awful.$"

PinestampTown_EventScript_FirstMochi_Text_3:
# 1361 "data/maps/PinestampTown/scripts.pory"
	.string "Which sort do you want?$"

PinestampTown_EventScript_FirstMochi_Text_4:
# 1366 "data/maps/PinestampTown/scripts.pory"
	.string "You don't want it? Fine. It'll be here\n"
	.string "when you change your mind.$"

PinestampTown_EventScript_FirstMochi_Text_5:
# 1372 "data/maps/PinestampTown/scripts.pory"
	.string "Your Bag's full! Go and sort it out, and\n"
	.string "I'll keep this one for you.$"

PinestampTown_EventScript_FirstMochi_Text_6:
# 1376 "data/maps/PinestampTown/scripts.pory"
	.string "Well? …Don't tell me yet. Let a Pokémon\n"
	.string "try it first.$"

PinestampTown_EventScript_CarmineSaysHello_Text_0:
# 1387 "data/maps/PinestampTown/scripts.pory"
	.string "A whole festival, for vegetables! We've\n"
	.string "got one at home as well, with masks and\l"
	.string "lanterns and far too many people.\p"
	.string "…This one's all right, actually.$"

PinestampTown_EventScript_CarmineSaysHello_Text_1:
# 1391 "data/maps/PinestampTown/scripts.pory"
	.string "That man with the enormous stall\n"
	.string "offered to buy me out. I've only got one\l"
	.string "mortar!\p"
	.string "I told him where he could put it.$"

PinestampTown_EventScript_CarmineSaysHello_Text_2:
# 1401 "data/maps/PinestampTown/scripts.pory"
	.string "There aren't any purple ones today. I\n"
	.string "look every morning.\p"
	.string "…It's a habit. Leave me alone.$"

PinestampTown_EventScript_CarmineSaysHello_Text_3:
# 1402 "data/maps/PinestampTown/scripts.pory"
	.string "Oh, it's you. Good. I was running out of\n"
	.string "people to shout at.$"

PinestampTown_EventScript_CarmineSaysHello_Text_4:
# 1403 "data/maps/PinestampTown/scripts.pory"
	.string "I've only hit my thumb once this\n"
	.string "morning. I'm getting better at this.$"

PinestampTown_EventScript_CarmineSaysHello_Text_5:
# 1404 "data/maps/PinestampTown/scripts.pory"
	.string "You're late! …All right, you aren't. But\n"
	.string "you could have been.$"

PinestampTown_EventScript_CarminesTale_Text_0:
# 1413 "data/maps/PinestampTown/scripts.pory"
	.string "There are three statues up the hill at\n"
	.string "home. Okidogi, Munkidori and\l"
	.string "Fezandipiti. Everybody calls them the\l"
	.string "Loyal Three.\p"
	.string "They saved the whole town, hundreds of\n"
	.string "years ago. They're heroes. There's a\l"
	.string "shrine and everything.$"

PinestampTown_EventScript_CarminesTale_Text_1:
# 1414 "data/maps/PinestampTown/scripts.pory"
	.string "…It's complicated.$"

PinestampTown_EventScript_CarminesTale_Text_2:
# 1416 "data/maps/PinestampTown/scripts.pory"
	.string "There's an old story about a couple who\n"
	.string "found a Pokémon, no bigger than a\l"
	.string "peach, and took it in.\p"
	.string "It loved them so much that it only\n"
	.string "wanted to bring them presents. So they\l"
	.string "asked for more, and it brought them\l"
	.string "more.$"

PinestampTown_EventScript_CarminesTale_Text_3:
# 1417 "data/maps/PinestampTown/scripts.pory"
	.string "Nobody will tell you how it ends. They\n"
	.string "just go quiet and put the kettle on.$"

PinestampTown_EventScript_CarminesTale_Text_4:
# 1419 "data/maps/PinestampTown/scripts.pory"
	.string "Here's some advice, and it's free. Never\n"
	.string "accept mochi from somebody you don't\l"
	.string "know.$"

PinestampTown_EventScript_CarminesTale_Text_5:
# 1420 "data/maps/PinestampTown/scripts.pory"
	.string "Yes, I do know what I'm doing for a\n"
	.string "living! You can watch me make mine.\p"
	.string "But if you ever see a purple one, don't\n"
	.string "eat it. Come and find me.$"

PinestampTown_EventScript_CarminesTale_Text_6:
# 1422 "data/maps/PinestampTown/scripts.pory"
	.string "Everybody in Mossui Town knows the\n"
	.string "same dance. The old people know it, and\l"
	.string "the babies know it.\p"
	.string "And not one of them can remember who\n"
	.string "taught them.$"

PinestampTown_EventScript_CarminesTale_Text_7:
# 1423 "data/maps/PinestampTown/scripts.pory"
	.string "No, I won't show you. Stop asking.$"

PinestampTown_EventScript_CarminesTale_Text_8:
# 1425 "data/maps/PinestampTown/scripts.pory"
	.string "Does your spring always run that clear?\n"
	.string "I mean right at the top, where it comes\l"
	.string "out of the rock.$"

PinestampTown_EventScript_CarminesTale_Text_9:
# 1426 "data/maps/PinestampTown/scripts.pory"
	.string "I'm only asking. But if it ever changes\n"
	.string "colour, or starts to smell sweet, I'd\l"
	.string "want to know.\p"
	.string "…It's the sort of thing tourists like.$"

PinestampTown_EventScript_SwapRice_Text_0:
# 1434 "data/maps/PinestampTown/scripts.pory"
	.string "Rice in store: {STR_VAR_2}\n"
	.string "Mochi left today: {STR_VAR_1}$"

PinestampTown_EventScript_SwapRice_Text_1:
# 1442 "data/maps/PinestampTown/scripts.pory"
	.string "How many do you want?$"

PinestampTown_EventScript_SwapRice_Text_2:
# 1458 "data/maps/PinestampTown/scripts.pory"
	.string "You haven't got room in your Bag for\n"
	.string "those! I'm not making them twice.$"

PinestampTown_EventScript_SwapRice_Text_3:
# 1464 "data/maps/PinestampTown/scripts.pory"
	.string "That's the lot. My arms have stopped\n"
	.string "working. Come back next market.$"

PinestampTown_EventScript_SwapRice_Text_4:
# 1467 "data/maps/PinestampTown/scripts.pory"
	.string "If you want more, grow more. There's a\n"
	.string "terrace up there doing nothing.$"

PinestampTown_EventScript_SwapRice_Text_5:
# 1471 "data/maps/PinestampTown/scripts.pory"
	.string "It's four bundles to a mochi, and you\n"
	.string "haven't got four. I can't pound thin air.\p"
	.string "Rice in your store: {STR_VAR_2}$"

PinestampTown_EventScript_SwapRice_Text_6:
# 1474 "data/maps/PinestampTown/scripts.pory"
	.string "I could have made you more, you know.\n"
	.string "But that store of yours only holds\l"
	.string "{STR_VAR_1} bundles. Build yourself\l"
	.string "a proper barn!$"

PinestampTown_Text_TycoonDefeat::
# 784 "data/maps/PinestampTown/scripts.pory"
	.string "Dear me. That wasn't in the forecast.$"
