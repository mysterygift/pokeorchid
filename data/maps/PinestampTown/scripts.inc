PinestampTown_MapScripts::
# 2 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 16 "data/maps/PinestampTown/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD
# 24 "data/maps/PinestampTown/scripts.pory"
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
# 13 "data/maps/PinestampTown/scripts.pory"
	callnative Ranch_HandsLeaveTown
# 14 "data/maps/PinestampTown/scripts.pory"
	callnative RanchTown_PlacePeople
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GARDENER
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD:
# 17 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_3
PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 20 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpGrandTable
# 21 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpMochiStall
# 22 "data/maps/PinestampTown/scripts.pory"
	callnative RanchTown_DrawTown
	return

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 18 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SetUpMarket
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_3:
# 17 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_2
	goto PinestampTown_MapScripts_MAP_SCRIPT_ON_LOAD_1

PinestampTown_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 25 "data/maps/PinestampTown/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, PinestampTown_EventScript_CalledToTheGate
# 26 "data/maps/PinestampTown/scripts.pory"
	map_script_2 VAR_TEMP_2, 2, PinestampTown_EventScript_Thanks
	.2byte 0


PinestampTown_EventScript_CheckMarket::
# 33 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 34 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
# 35 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_FESTIVAL
# 36 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckFestival
# 37 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_FESTIVAL_TODAY
	goto_if_eq PinestampTown_EventScript_CheckMarket_2
# 46 "data/maps/PinestampTown/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 47 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq PinestampTown_EventScript_CheckMarket_5
# 47 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, WEEKDAY_SAT
	goto_if_eq PinestampTown_EventScript_CheckMarket_5
PinestampTown_EventScript_CheckMarket_4:
	return

PinestampTown_EventScript_CheckMarket_2:
# 38 "data/maps/PinestampTown/scripts.pory"
	gettime
# 39 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 6
	goto_if_ge PinestampTown_EventScript_CheckMarket_10
PinestampTown_EventScript_CheckMarket_9:
	return

PinestampTown_EventScript_CheckMarket_5:
# 48 "data/maps/PinestampTown/scripts.pory"
	gettime
# 49 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 6
	goto_if_ge PinestampTown_EventScript_CheckMarket_12
	goto PinestampTown_EventScript_CheckMarket_4

PinestampTown_EventScript_CheckMarket_10:
# 40 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 41 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
# 42 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_FESTIVAL
	goto PinestampTown_EventScript_CheckMarket_9

PinestampTown_EventScript_CheckMarket_12:
# 50 "data/maps/PinestampTown/scripts.pory"
	callnative RanchTown_CheckClosing
# 51 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_CheckMarket_14
	goto PinestampTown_EventScript_CheckMarket_4

PinestampTown_EventScript_CheckMarket_14:
# 52 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 53 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_MARKET_OPEN
	goto PinestampTown_EventScript_CheckMarket_4


PinestampTown_EventScript_DressUp:
# 63 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_CUSTOMERS
# 64 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_FESTIVAL
# 65 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_THANKS
# 66 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_DressUp_2
# 69 "data/maps/PinestampTown/scripts.pory"
	setmaplayoutindex LAYOUT_PINESTAMP_TOWN_FESTIVAL
# 70 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 71 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckFestival
# 72 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_DressUp_5
# 77 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8006, VAR_0x8007
# 78 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, 16
	goto_if_ne PinestampTown_EventScript_DressUp_8
# 78 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8007, 13
	goto_if_ne PinestampTown_EventScript_DressUp_8
# 82 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 2
# 83 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_THANKS
# 84 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_MARKET
# 85 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 86 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
	return

PinestampTown_EventScript_DressUp_2:
	return

PinestampTown_EventScript_DressUp_5:
# 73 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_FESTIVAL
# 74 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_3, 14, 19
	return

PinestampTown_EventScript_DressUp_8:
# 79 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 1
	return


PinestampTown_EventScript_TownSign::
# 91 "data/maps/PinestampTown/scripts.pory"
	callnative RanchTown_GetState
# 92 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, RANCH_TOWN_HARVEST
	goto_if_ge PinestampTown_EventScript_TownSign_2
# 96 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TownSign_Text_1, MSGBOX_SIGN
	return

PinestampTown_EventScript_TownSign_2:
# 93 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	end


PinestampTown_EventScript_Npc1::
# 100 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc2::
# 104 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Npc3::
# 108 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Gardener::
# 113 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Gardener_Text_0, MSGBOX_NPC
	return


PinestampTown_EventScript_Greengrocer::
# 119 "data/maps/PinestampTown/scripts.pory"
	lock
# 120 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 121 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 122 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Greengrocer_2
# 129 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Greengrocer_3
# 131 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Greengrocer_4
# 134 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 135 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_READY
	goto_if_eq PinestampTown_EventScript_Greengrocer_15
# 138 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_5
PinestampTown_EventScript_Greengrocer_1:
# 141 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 142 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Greengrocer_10
# 146 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_GREENGROCER
# 147 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 148 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetStake
# 149 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampTown_EventScript_Greengrocer_19
# 152 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_7
PinestampTown_EventScript_Greengrocer_18:
# 154 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 155 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_GREENGROCER
# 156 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 157 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Greengrocer_24
# 164 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Greengrocer_25
PinestampTown_EventScript_Greengrocer_22:
# 169 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_10
# 170 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_2:
# 123 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetOutsold
# 124 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Greengrocer_12
# 127 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_1
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_3:
# 130 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_2
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_4:
# 132 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_3
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_10:
# 143 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Greengrocer_12:
# 125 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_0
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_15:
# 136 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_4
	goto PinestampTown_EventScript_Greengrocer_1

PinestampTown_EventScript_Greengrocer_19:
# 150 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_6
	goto PinestampTown_EventScript_Greengrocer_18

PinestampTown_EventScript_Greengrocer_24:
# 158 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 159 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Greengrocer_26
# 162 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Greengrocer_22

PinestampTown_EventScript_Greengrocer_25:
# 165 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 166 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Greengrocer_Text_9
# 167 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SeedShop
	goto PinestampTown_EventScript_Greengrocer_22

PinestampTown_EventScript_Greengrocer_26:
# 160 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Greengrocer_Text_8
	goto PinestampTown_EventScript_Greengrocer_22


PinestampTown_EventScript_Baker::
# 176 "data/maps/PinestampTown/scripts.pory"
	lock
# 177 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 178 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 179 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_Baker_2
# 191 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BAKER
# 192 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 193 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 194 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 195 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 196 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_PERK_TOAST
# 197 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckTreat
# 198 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Baker_5
PinestampTown_EventScript_Baker_4:
# 203 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 204 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 205 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckGreeting
# 206 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 207 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_Baker_13
# 208 "data/maps/PinestampTown/scripts.pory"
	case 5, PinestampTown_EventScript_Baker_14
# 209 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_Baker_15
# 210 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Baker_16
# 211 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Baker_17
# 212 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_8
PinestampTown_EventScript_Baker_11:
# 214 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 215 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 216 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 217 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 218 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_Baker_21
# 221 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_Baker_22
PinestampTown_EventScript_Baker_19:
# 230 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 231 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_2:
# 180 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_Baker_8
# 183 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_1
PinestampTown_EventScript_Baker_7:
# 185 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 186 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
# 187 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_2
# 188 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Baker_5:
# 199 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_3
# 200 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ITEM_KAYA_TOAST
# 201 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TakeTreat
	goto PinestampTown_EventScript_Baker_4

PinestampTown_EventScript_Baker_8:
# 181 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_7

PinestampTown_EventScript_Baker_13:
# 207 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_4
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_14:
# 208 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_5
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_15:
# 209 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_6
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_16:
# 210 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_0
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_17:
# 211 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Baker_Text_7
	goto PinestampTown_EventScript_Baker_11

PinestampTown_EventScript_Baker_21:
# 219 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 220 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Baker
	goto PinestampTown_EventScript_Baker_19

PinestampTown_EventScript_Baker_22:
# 222 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_BAKER
# 223 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 224 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Baker_23
# 227 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Baker_19

PinestampTown_EventScript_Baker_23:
# 225 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Baker_Text_9
	goto PinestampTown_EventScript_Baker_19


PinestampTown_EventScript_CheckGreeting:
# 238 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_CheckGreeting_2
PinestampTown_EventScript_CheckGreeting_1:
# 241 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 242 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_CheckGreeting_5
PinestampTown_EventScript_CheckGreeting_4:
# 245 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 246 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_CheckGreeting_9
PinestampTown_EventScript_CheckGreeting_7:
	return

PinestampTown_EventScript_CheckGreeting_2:
# 239 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 5
	goto PinestampTown_EventScript_CheckGreeting_1

PinestampTown_EventScript_CheckGreeting_5:
# 243 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 3
	goto PinestampTown_EventScript_CheckGreeting_4

PinestampTown_EventScript_CheckGreeting_8:
# 247 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 4
	goto PinestampTown_EventScript_CheckGreeting_7

PinestampTown_EventScript_CheckGreeting_9:
# 246 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_CheckGreeting_8
	goto PinestampTown_EventScript_CheckGreeting_7


	.align 2
# 252 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_Baker:
# 253 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_LOAF
# 254 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_KAYA_TOAST
	.2byte ITEM_NONE

PinestampTown_EventScript_HoneySeller::
# 259 "data/maps/PinestampTown/scripts.pory"
	lock
# 260 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 261 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 262 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_EventScript_HoneySeller_2
# 274 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_BEEKEEPER
# 275 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Chat
# 276 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 277 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 278 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 279 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 280 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 281 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CheckGreeting
# 282 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8009
# 283 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_HoneySeller_6
# 284 "data/maps/PinestampTown/scripts.pory"
	case 5, PinestampTown_EventScript_HoneySeller_7
# 285 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_HoneySeller_8
# 286 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_HoneySeller_9
# 287 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_HoneySeller_10
# 288 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_7
PinestampTown_EventScript_HoneySeller_4:
# 290 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 291 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_HONEY
# 292 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
# 293 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 294 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampTown_EventScript_HoneySeller_18
# 297 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampTown_EventScript_HoneySeller_19
PinestampTown_EventScript_HoneySeller_16:
# 306 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
# 307 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_2:
# 263 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_HoneySeller_13
# 269 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_2
PinestampTown_EventScript_HoneySeller_12:
# 271 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_HoneySeller_6:
# 283 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_3
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_7:
# 284 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_4
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_8:
# 285 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_5
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_9:
# 286 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_0
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_10:
# 287 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_HoneySeller_Text_6
	goto PinestampTown_EventScript_HoneySeller_4

PinestampTown_EventScript_HoneySeller_13:
# 264 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_0
# 265 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 266 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
# 267 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_1
	goto PinestampTown_EventScript_HoneySeller_12

PinestampTown_EventScript_HoneySeller_18:
# 295 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 296 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_HoneySeller
	goto PinestampTown_EventScript_HoneySeller_16

PinestampTown_EventScript_HoneySeller_19:
# 298 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_HONEY
# 299 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 300 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_HoneySeller_20
# 303 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_HoneySeller_16

PinestampTown_EventScript_HoneySeller_20:
# 301 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_HoneySeller_Text_8
	goto PinestampTown_EventScript_HoneySeller_16


	.align 2
# 311 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_HoneySeller:
# 312 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FARM_JAM
# 313 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_HONEY
	.2byte ITEM_NONE

PinestampTown_EventScript_Florist::
# 317 "data/maps/PinestampTown/scripts.pory"
	lock
# 318 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 319 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 320 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Florist_2
# 322 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Florist_3
# 325 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_2
PinestampTown_EventScript_Florist_1:
# 327 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 328 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_Florist_8
PinestampTown_EventScript_Florist_7:
# 357 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Florist_2:
# 321 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_0
	goto PinestampTown_EventScript_Florist_1

PinestampTown_EventScript_Florist_3:
# 323 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_1
	goto PinestampTown_EventScript_Florist_1

PinestampTown_EventScript_Florist_8:
# 329 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_3
# 330 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 331 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Florist_11
PinestampTown_EventScript_Florist_10:
# 334 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_5, 1
# 335 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_6, 2
# 336 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_7, 3
# 337 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 338 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 339 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_Florist_15
# 341 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_Florist_16
# 346 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_Florist_17
PinestampTown_EventScript_Florist_13:
# 355 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_10
	goto PinestampTown_EventScript_Florist_7

PinestampTown_EventScript_Florist_11:
# 332 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_4, 0
	goto PinestampTown_EventScript_Florist_10

PinestampTown_EventScript_Florist_15:
# 340 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ScoopGoldeen
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_16:
# 342 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SHOP_FLORIST
# 343 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 344 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Florist_Text_8
# 345 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_FurnitureShop
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_17:
# 347 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_FLORIST
# 348 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 349 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Florist_18
# 352 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_Florist_13

PinestampTown_EventScript_Florist_18:
# 350 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Florist_Text_9
	goto PinestampTown_EventScript_Florist_13


PinestampTown_EventScript_SatayGriller::
# 362 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_SatayGriller_2
# 366 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SatayGriller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_SatayGriller_2:
# 363 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SatayGriller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_CoconutSeller::
# 370 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_CoconutSeller_2
# 374 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CoconutSeller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_CoconutSeller_2:
# 371 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CoconutSeller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_KuehSeller::
# 378 "data/maps/PinestampTown/scripts.pory"
	lock
# 379 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 380 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 381 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_KuehSeller_2
# 383 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_KuehSeller_3
# 386 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_2
PinestampTown_EventScript_KuehSeller_1:
# 388 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetState
# 389 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampTown_EventScript_KuehSeller_8
PinestampTown_EventScript_KuehSeller_7:
# 405 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_KuehSeller_2:
# 382 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_0
	goto PinestampTown_EventScript_KuehSeller_1

PinestampTown_EventScript_KuehSeller_3:
# 384 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_1
	goto PinestampTown_EventScript_KuehSeller_1

PinestampTown_EventScript_KuehSeller_8:
# 390 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_KUEH
# 391 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
# 392 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_KuehSeller_Text_3
# 393 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_Stall
# 394 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_SELL
	goto_if_eq PinestampTown_EventScript_KuehSeller_11
PinestampTown_EventScript_KuehSeller_10:
# 403 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_5
	goto PinestampTown_EventScript_KuehSeller_7

PinestampTown_EventScript_KuehSeller_11:
# 395 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_KUEH
# 396 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 397 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_KuehSeller_13
# 400 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampTown_EventScript_KuehSeller_10

PinestampTown_EventScript_KuehSeller_13:
# 398 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehSeller_Text_4
	goto PinestampTown_EventScript_KuehSeller_10


PinestampTown_EventScript_ShavedIceSeller::
# 410 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_ShavedIceSeller_2
# 414 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShavedIceSeller_Text_1, MSGBOX_NPC
	return

PinestampTown_EventScript_ShavedIceSeller_2:
# 411 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShavedIceSeller_Text_0, MSGBOX_NPC
	end


PinestampTown_EventScript_Shopper1::
# 419 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Shopper1_2
# 428 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper1_2:
# 420 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 421 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Shopper1_5
# 424 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_1, MSGBOX_NPC
PinestampTown_EventScript_Shopper1_4:
	end

PinestampTown_EventScript_Shopper1_5:
# 422 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper1_Text_0, MSGBOX_NPC
	goto PinestampTown_EventScript_Shopper1_4


PinestampTown_EventScript_Shopper2::
# 432 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_Shopper2_2
# 441 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper2_2:
# 433 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 434 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Shopper2_5
# 437 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_1, MSGBOX_NPC
PinestampTown_EventScript_Shopper2_4:
	end

PinestampTown_EventScript_Shopper2_5:
# 435 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper2_Text_0, MSGBOX_NPC
	goto PinestampTown_EventScript_Shopper2_4


PinestampTown_EventScript_Shopper3::
# 445 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Shopper3_2
# 449 "data/maps/PinestampTown/scripts.pory"
	callnative RanchTown_GetState
# 450 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq PinestampTown_EventScript_Shopper3_5
# 454 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_Shopper3_2:
# 446 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_0, MSGBOX_NPC
	end

PinestampTown_EventScript_Shopper3_5:
# 451 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Shopper3_Text_1, MSGBOX_NPC
	end


PinestampTown_EventScript_SurplusMat::
# 459 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_SurplusMat_2
PinestampTown_EventScript_SurplusMat_1:
	end

PinestampTown_EventScript_SurplusMat_2:
# 460 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SurplusMat_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_SurplusMat_1


PinestampTown_EventScript_PackedStall::
# 467 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_PackedStall_2
PinestampTown_EventScript_PackedStall_1:
	end

PinestampTown_EventScript_PackedStall_2:
# 468 "data/maps/PinestampTown/scripts.pory"
	callnative RanchTown_GetState
# 469 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq PinestampTown_EventScript_PackedStall_4
# 472 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_PackedStall_Text_1, MSGBOX_SIGN
	goto PinestampTown_EventScript_PackedStall_1

PinestampTown_EventScript_PackedStall_4:
# 470 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_PackedStall_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_PackedStall_1


PinestampTown_EventScript_CheckTycoon::
# 486 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_TYCOON
# 487 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE
# 488 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 489 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
# 490 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 491 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 492 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_CheckTycoon_2
# 495 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
# 496 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
# 497 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ComeToMarket
# 498 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 499 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_NONE
	goto_if_eq PinestampTown_EventScript_CheckTycoon_5
# 499 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OVER
	goto_if_eq PinestampTown_EventScript_CheckTycoon_5
# 503 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OFFER
	goto_if_eq PinestampTown_EventScript_CheckTycoon_10
# 510 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_GRAND_TABLE
# 511 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 512 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_ne PinestampTown_EventScript_CheckTycoon_13
PinestampTown_EventScript_CheckTycoon_12:
# 516 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_GRIP_SHUT
	goto_if_ge PinestampTown_EventScript_CheckTycoon_19
PinestampTown_EventScript_CheckTycoon_18:
	return

PinestampTown_EventScript_CheckTycoon_2:
	return

PinestampTown_EventScript_CheckTycoon_5:
# 500 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
	return

PinestampTown_EventScript_CheckTycoon_10:
# 504 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_TYCOON
# 505 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_NONE
	goto_if_eq PinestampTown_EventScript_CheckTycoon_16
PinestampTown_EventScript_CheckTycoon_15:
	return

PinestampTown_EventScript_CheckTycoon_13:
# 513 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_1, 15, 17
# 514 "data/maps/PinestampTown/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_SHOPPER_2, 13, 17
	goto PinestampTown_EventScript_CheckTycoon_12

PinestampTown_EventScript_CheckTycoon_16:
# 506 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto PinestampTown_EventScript_CheckTycoon_15

PinestampTown_EventScript_CheckTycoon_19:
# 517 "data/maps/PinestampTown/scripts.pory"
	setflag FLAG_TEMP_PINESTAMP_HIDE_KUEH
	goto PinestampTown_EventScript_CheckTycoon_18


PinestampTown_EventScript_SetUpGrandTable::
# 524 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 525 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_NONE
	goto_if_ne PinestampTown_EventScript_SetUpGrandTable_2
# 533 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_SetUpGrandTable_5
# 537 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 538 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_UNDERCUT
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
# 538 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
# 538 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_SetUpGrandTable_12
PinestampTown_EventScript_SetUpGrandTable_11:
	return

PinestampTown_EventScript_SetUpGrandTable_2:
# 526 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_SetUpGrandTable_8
# 529 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_PackUpGrandTable
PinestampTown_EventScript_SetUpGrandTable_7:
	return

PinestampTown_EventScript_SetUpGrandTable_5:
# 534 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_OpenGrandTable
	return

PinestampTown_EventScript_SetUpGrandTable_8:
# 527 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_OpenPlayersPitch
	goto PinestampTown_EventScript_SetUpGrandTable_7

PinestampTown_EventScript_SetUpGrandTable_12:
# 539 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_PackUpGrandTable
	goto PinestampTown_EventScript_SetUpGrandTable_11


PinestampTown_EventScript_OpenGrandTable:
# 545 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x370, FALSE
# 546 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x371, FALSE
# 547 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x372, FALSE
# 548 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x378, TRUE
# 549 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x379, TRUE
# 550 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x37A, TRUE
# 551 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x380, TRUE
# 552 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x381, FALSE
# 553 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x382, TRUE
# 554 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x388, TRUE
# 555 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x389, TRUE
# 556 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x38A, TRUE
	return


PinestampTown_EventScript_OpenPlayersPitch:
# 561 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x3D0, FALSE
# 562 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x3D1, FALSE
# 563 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x3D2, FALSE
# 564 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x3D8, TRUE
# 565 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x3D9, TRUE
# 566 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x3DA, TRUE
# 567 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x3E0, TRUE
# 568 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x3E1, FALSE
# 569 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x3E2, TRUE
# 570 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x3E8, TRUE
# 571 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x3E9, TRUE
# 572 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x3EA, TRUE
	return


PinestampTown_EventScript_PackUpGrandTable:
# 577 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x3A0, FALSE
# 578 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x3A1, FALSE
# 579 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x3A2, FALSE
# 580 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x3A8, TRUE
# 581 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x3A9, TRUE
# 582 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x3AA, TRUE
# 583 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x3B0, TRUE
# 584 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x3B1, TRUE
# 585 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x3B2, TRUE
# 586 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x3B8, TRUE
# 587 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x3B9, TRUE
# 588 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x3BA, TRUE
	return


PinestampTown_EventScript_MeetTycoon::
# 594 "data/maps/PinestampTown/scripts.pory"
	lockall
# 595 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 0
# 596 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 597 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, Common_Movement_ExclamationMark
# 598 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 599 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 600 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8008, VAR_0x8009
# 601 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 25
PinestampTown_EventScript_MeetTycoon_2:
# 602 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, VAR_0x8008
	goto_if_lt PinestampTown_EventScript_MeetTycoon_3
PinestampTown_EventScript_MeetTycoon_6:
# 607 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, VAR_0x8008
	goto_if_gt PinestampTown_EventScript_MeetTycoon_7
# 612 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_2
# 613 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 614 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
# 615 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 616 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_3
# 617 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 618 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_MeetTycoon_3:
# 603 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_0
# 604 "data/maps/PinestampTown/scripts.pory"
	waitmovement LOCALID_PINESTAMP_TYCOON
# 605 "data/maps/PinestampTown/scripts.pory"
	addvar VAR_0x8009, 1
	goto PinestampTown_EventScript_MeetTycoon_2

PinestampTown_EventScript_MeetTycoon_7:
# 608 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_TYCOON, PinestampTown_EventScript_MeetTycoon_Movement_1
# 609 "data/maps/PinestampTown/scripts.pory"
	waitmovement LOCALID_PINESTAMP_TYCOON
# 610 "data/maps/PinestampTown/scripts.pory"
	subvar VAR_0x8009, 1
	goto PinestampTown_EventScript_MeetTycoon_6


PinestampTown_EventScript_TycoonOnGreen::
# 623 "data/maps/PinestampTown/scripts.pory"
	lock
# 624 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 625 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_1, 0
# 626 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 627 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_EventScript_TycoonOnGreen_2
# 630 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
PinestampTown_EventScript_TycoonOnGreen_1:
# 632 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonOnGreen_2:
# 628 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonOnGreen_Text_0
	goto PinestampTown_EventScript_TycoonOnGreen_1


PinestampTown_EventScript_Offer:
# 638 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 639 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_NONE
	goto_if_eq PinestampTown_EventScript_Offer_2
# 646 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_4
# 647 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_5, MSGBOX_YESNO
PinestampTown_EventScript_Offer_1:
# 649 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_Offer_6
# 655 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
# 656 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 657 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 658 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 659 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Offer_Text_7
# 660 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 661 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 662 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_8
	return

PinestampTown_EventScript_Offer_2:
# 640 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_0
# 641 "data/maps/PinestampTown/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_GRAND_TABLE
# 642 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_1
# 643 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_2
# 644 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_3, MSGBOX_YESNO
	goto PinestampTown_EventScript_Offer_1

PinestampTown_EventScript_Offer_6:
# 650 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_REFUSED
# 651 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 652 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Offer_Text_6
	return


PinestampTown_EventScript_Tycoon::
# 668 "data/maps/PinestampTown/scripts.pory"
	lock
# 669 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 670 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 671 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_Tycoon_2
PinestampTown_EventScript_Tycoon_1:
# 674 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8005
# 675 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_CONTRACT_SIGNED, PinestampTown_EventScript_Tycoon_6
# 677 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_CONTRACT_ENDED, PinestampTown_EventScript_Tycoon_7
# 680 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Offer
PinestampTown_EventScript_Tycoon_4:
# 682 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Tycoon_2:
# 672 "data/maps/PinestampTown/scripts.pory"
	goto PinestampTown_EventScript_TycoonShowdown
	goto PinestampTown_EventScript_Tycoon_1

PinestampTown_EventScript_Tycoon_6:
# 676 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_TycoonPartner
	goto PinestampTown_EventScript_Tycoon_4

PinestampTown_EventScript_Tycoon_7:
# 678 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Tycoon_Text_0
	goto PinestampTown_EventScript_Tycoon_4


PinestampTown_EventScript_TycoonPartner:
# 687 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckContract
# 688 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_TycoonPartner_2
# 691 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_1
PinestampTown_EventScript_TycoonPartner_1:
# 693 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 694 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckNextStep
# 695 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_2, 0
# 696 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_FIND_OUT
	goto_if_eq PinestampTown_EventScript_TycoonPartner_6
PinestampTown_EventScript_TycoonPartner_5:
# 699 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_4, 2
# 700 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_Florist_Text_7, 3
# 701 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 702 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 703 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_TycoonPartner_10
# 712 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_TycoonPartner_11
# 714 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_TycoonPartner_12
# 730 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_11
PinestampTown_EventScript_TycoonPartner_8:
	return

PinestampTown_EventScript_TycoonPartner_2:
# 689 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_0
	goto PinestampTown_EventScript_TycoonPartner_1

PinestampTown_EventScript_TycoonPartner_6:
# 697 "data/maps/PinestampTown/scripts.pory"
	dynmultipush PinestampTown_EventScript_TycoonPartner_Text_3, 1
	goto PinestampTown_EventScript_TycoonPartner_5

PinestampTown_EventScript_TycoonPartner_10:
# 704 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_TYCOON
# 705 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 706 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_TycoonPartner_14
# 709 "data/maps/PinestampTown/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
# 710 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_6
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_11:
# 713 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_Ledger
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_12:
# 715 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_7, MSGBOX_YESNO
# 716 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_TycoonPartner_17
# 727 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_10
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_14:
# 707 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_5
	goto PinestampTown_EventScript_TycoonPartner_8

PinestampTown_EventScript_TycoonPartner_17:
# 717 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_CONTRACT_ENDED
# 718 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ChangeContract
# 719 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 720 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_SCRATCH
# 721 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 722 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonPartner_Text_8
# 723 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 724 "data/maps/PinestampTown/scripts.pory"
	waitbuttonpress
# 725 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonPartner_Text_9
	goto PinestampTown_EventScript_TycoonPartner_8


PinestampTown_EventScript_Ledger:
# 737 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_0
# 738 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_1
# 739 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_2
# 740 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_3
# 741 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_EVIDENCE_TOLD
# 742 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_FindEvidence
# 743 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Ledger_Text_4
	return


PinestampTown_EventScript_TycoonShowdown::
# 749 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetOutsold
# 750 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_2
# 756 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_1
# 757 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_2, MSGBOX_YESNO
# 758 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_5
# 763 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 764 "data/maps/PinestampTown/scripts.pory"
	trainerbattle_no_intro TRAINER_GRAND_TABLE, PinestampTown_Text_TycoonDefeat
# 765 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_4
# 766 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_5
# 767 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 768 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_BeatTycoon
# 769 "data/maps/PinestampTown/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 770 "data/maps/PinestampTown/scripts.pory"
	playse SE_TRUCK_MOVE
# 771 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_TYCOON_STALL
# 772 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_GRAND_TABLE_HAND
# 773 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN
# 774 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 13, 0x1, FALSE
# 775 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 13, 0x1, FALSE
# 776 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 13, 0x1, FALSE
# 777 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 14, 0x1, FALSE
# 778 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 14, 0x1, FALSE
# 779 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 14, 0x1, FALSE
# 780 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 15, 0x1, FALSE
# 781 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 15, 0x1, FALSE
# 782 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 15, 0x1, FALSE
# 783 "data/maps/PinestampTown/scripts.pory"
	setmetatile 13, 16, 0x1, FALSE
# 784 "data/maps/PinestampTown/scripts.pory"
	setmetatile 14, 16, 0x1, FALSE
# 785 "data/maps/PinestampTown/scripts.pory"
	setmetatile 15, 16, 0x1, FALSE
# 786 "data/maps/PinestampTown/scripts.pory"
	special DrawWholeMapView
# 787 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_HIDE_KUEH, PinestampTown_EventScript_TycoonShowdown_8
PinestampTown_EventScript_TycoonShowdown_7:
# 790 "data/maps/PinestampTown/scripts.pory"
	delay 60
# 791 "data/maps/PinestampTown/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 792 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 793 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_TycoonShowdown_Text_6
# 794 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 795 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 796 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_7
# 797 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_CARD_KEY
# 798 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_TycoonShowdown_11
PinestampTown_EventScript_TycoonShowdown_10:
# 801 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_2:
# 751 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckCoOp
# 752 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_0
# 753 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_5:
# 759 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_3
# 760 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_TycoonShowdown_8:
# 788 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_KUEH_SELLER
	goto PinestampTown_EventScript_TycoonShowdown_7

PinestampTown_EventScript_TycoonShowdown_11:
# 799 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_TycoonShowdown_Text_8
	goto PinestampTown_EventScript_TycoonShowdown_10


PinestampTown_EventScript_GrandTableHand::
# 810 "data/maps/PinestampTown/scripts.pory"
	lock
# 811 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 812 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 813 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_GrandTableHand_2
# 815 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampTown_EventScript_GrandTableHand_3
# 818 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_2
PinestampTown_EventScript_GrandTableHand_1:
# 820 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_GrandTableHand_2:
# 814 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_0
	goto PinestampTown_EventScript_GrandTableHand_1

PinestampTown_EventScript_GrandTableHand_3:
# 816 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTableHand_Text_1
	goto PinestampTown_EventScript_GrandTableHand_1


PinestampTown_EventScript_GrandTable::
# 826 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPitch
# 827 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PITCH_NONE
	goto_if_ne PinestampTown_EventScript_GrandTable_2
PinestampTown_EventScript_GrandTable_1:
# 830 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_GrandTable_5
# 834 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTycoon
# 835 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_UNDERCUT
	goto_if_eq PinestampTown_EventScript_GrandTable_8
# 835 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampTown_EventScript_GrandTable_8
# 835 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampTown_EventScript_GrandTable_8
PinestampTown_EventScript_GrandTable_7:
	end

PinestampTown_EventScript_GrandTable_2:
# 828 "data/maps/PinestampTown/scripts.pory"
	goto PinestampTown_EventScript_Pitch
	goto PinestampTown_EventScript_GrandTable_1

PinestampTown_EventScript_GrandTable_5:
# 831 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTable_Text_0, MSGBOX_SIGN
	end

PinestampTown_EventScript_GrandTable_8:
# 836 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_GrandTable_Text_1, MSGBOX_SIGN
	goto PinestampTown_EventScript_GrandTable_7


PinestampTown_EventScript_KuehCart::
# 843 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_KuehCart_3
PinestampTown_EventScript_KuehCart_1:
	end

PinestampTown_EventScript_KuehCart_2:
# 844 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_KuehCart_Text_0, MSGBOX_SIGN
	goto PinestampTown_EventScript_KuehCart_1

PinestampTown_EventScript_KuehCart_3:
# 843 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_HIDE_KUEH, PinestampTown_EventScript_KuehCart_2
	goto PinestampTown_EventScript_KuehCart_1


PinestampTown_EventScript_Pitch:
# 855 "data/maps/PinestampTown/scripts.pory"
	lockall
# 856 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_MARKET_OPEN, PinestampTown_EventScript_Pitch_2
# 861 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 862 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_PITCH_DONE, PinestampTown_EventScript_Pitch_6
# 866 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_PITCH_EMPTY, PinestampTown_EventScript_Pitch_7
# 871 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_3, MSGBOX_YESNO
# 872 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 873 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_Pitch_9
# 877 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SCREEN_PITCH
# 878 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 879 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenScreen
# 880 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 881 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_Pitch_12
# 886 "data/maps/PinestampTown/scripts.pory"
	hidefollower 0
# 887 "data/maps/PinestampTown/scripts.pory"
	getplayerxy VAR_0x8000, VAR_0x8001
# 888 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 13
	goto_if_eq PinestampTown_EventScript_Pitch_15
# 890 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8000, 15
	goto_if_eq PinestampTown_EventScript_Pitch_16
PinestampTown_EventScript_Pitch_14:
# 893 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 894 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 895 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_1
# 896 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_2
# 897 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_SHOPPER_3
# 898 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenPitch
# 899 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ShowTakings
# 900 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 901 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8008, 0
# 902 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, 0
# 903 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, 0
# 904 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_1
# 905 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 0
# 906 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 907 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_20
PinestampTown_EventScript_Pitch_19:
# 913 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_2
# 914 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 1
# 915 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 916 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_23
PinestampTown_EventScript_Pitch_22:
# 922 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, LOCALID_PINESTAMP_CUSTOMER_3
# 923 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 2
# 924 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 925 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_26
PinestampTown_EventScript_Pitch_25:
PinestampTown_EventScript_Pitch_29:
# 930 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8008, 0
	goto_if_ne PinestampTown_EventScript_Pitch_30
PinestampTown_EventScript_Pitch_28:
# 949 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetTakings
# 950 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_33
# 953 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_7
PinestampTown_EventScript_Pitch_32:
# 955 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 956 "data/maps/PinestampTown/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 957 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HideTakings
# 958 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_1
# 959 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_2
# 960 "data/maps/PinestampTown/scripts.pory"
	removeobject LOCALID_PINESTAMP_CUSTOMER_3
# 961 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ClosePitch
# 962 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_Pitch_40
PinestampTown_EventScript_Pitch_39:
# 967 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_3
# 968 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPER
# 969 "data/maps/PinestampTown/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 970 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_2:
# 857 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_0
# 858 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_6:
# 863 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_1
# 864 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_7:
# 867 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_2
# 868 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_9:
# 874 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_12:
# 882 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Pitch_15:
# 889 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampTown_EventScript_Pitch_Movement_0
	goto PinestampTown_EventScript_Pitch_14

PinestampTown_EventScript_Pitch_16:
# 891 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampTown_EventScript_Pitch_Movement_1
	goto PinestampTown_EventScript_Pitch_14

PinestampTown_EventScript_Pitch_20:
# 908 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_1
# 909 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_1, PinestampTown_Movement_ToTheCounter
# 910 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8008, LOCALID_PINESTAMP_CUSTOMER_1
# 911 "data/maps/PinestampTown/scripts.pory"
	delay 48
	goto PinestampTown_EventScript_Pitch_19

PinestampTown_EventScript_Pitch_23:
# 917 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_2
# 918 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_2, PinestampTown_Movement_SecondInTheQueue
# 919 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8009, LOCALID_PINESTAMP_CUSTOMER_2
# 920 "data/maps/PinestampTown/scripts.pory"
	delay 48
	goto PinestampTown_EventScript_Pitch_22

PinestampTown_EventScript_Pitch_26:
# 926 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_CUSTOMER_3
# 927 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_CUSTOMER_3, PinestampTown_Movement_ThirdInTheQueue
# 928 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, LOCALID_PINESTAMP_CUSTOMER_3
	goto PinestampTown_EventScript_Pitch_25

PinestampTown_EventScript_Pitch_30:
# 931 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8008
# 932 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CheckPackUp
# 933 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Pitch_37
PinestampTown_EventScript_Pitch_36:
# 940 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HearCustomer
# 941 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_SHOPPER_NONE
	goto_if_eq PinestampTown_EventScript_Pitch_43
# 946 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ServeCustomer
# 947 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_MoveUp
	goto PinestampTown_EventScript_Pitch_29

PinestampTown_EventScript_Pitch_33:
# 951 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_6
	goto PinestampTown_EventScript_Pitch_32

PinestampTown_EventScript_Pitch_37:
# 934 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_4, MSGBOX_YESNO
# 935 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 936 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_Pitch_45
	goto PinestampTown_EventScript_Pitch_36

PinestampTown_EventScript_Pitch_40:
# 963 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_1
# 964 "data/maps/PinestampTown/scripts.pory"
	addobject LOCALID_PINESTAMP_SHOPPER_2
# 965 "data/maps/PinestampTown/scripts.pory"
	clearflag FLAG_TEMP_PINESTAMP_HIDE_SHOPPERS
	goto PinestampTown_EventScript_Pitch_39

PinestampTown_EventScript_Pitch_43:
# 942 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Pitch_Text_5
# 943 "data/maps/PinestampTown/scripts.pory"
	closemessage
	goto PinestampTown_EventScript_Pitch_28

PinestampTown_EventScript_Pitch_45:
	goto PinestampTown_EventScript_Pitch_28


PinestampTown_EventScript_ServeCustomer:
# 976 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, TRUE
# 977 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 978 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOPPER_BUYS, PinestampTown_EventScript_ServeCustomer_3
# 990 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOPPER_HAGGLES, PinestampTown_EventScript_ServeCustomer_4
# 1003 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, FALSE
# 1004 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 1005 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_ServeCustomer_19
# 1006 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_ServeCustomer_20
# 1007 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_ServeCustomer_21
# 1008 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_12
PinestampTown_EventScript_ServeCustomer_1:
# 1011 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1012 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampTown_EventScript_ServeCustomer_7
PinestampTown_EventScript_ServeCustomer_6:
# 1015 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_ServeCustomer
# 1016 "data/maps/PinestampTown/scripts.pory"
	waitbuttonpress
# 1017 "data/maps/PinestampTown/scripts.pory"
	closemessage
	return

PinestampTown_EventScript_ServeCustomer_3:
# 979 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 980 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_ServeCustomer_10
# 981 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_ServeCustomer_11
# 982 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_ServeCustomer_12
# 988 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_4
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_4:
# 991 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_lt PinestampTown_EventScript_ServeCustomer_15
# 994 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ServeCustomer_Text_6, MSGBOX_YESNO
PinestampTown_EventScript_ServeCustomer_14:
# 996 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ServeCustomer_26
# 999 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, FALSE
# 1000 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_8
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_7:
# 1013 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
	goto PinestampTown_EventScript_ServeCustomer_6

PinestampTown_EventScript_ServeCustomer_10:
# 980 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_0
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_11:
# 981 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_1
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_12:
# 983 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_ServeCustomer_23
# 986 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_3
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_15:
# 992 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ServeCustomer_Text_5, MSGBOX_YESNO
	goto PinestampTown_EventScript_ServeCustomer_14

PinestampTown_EventScript_ServeCustomer_19:
# 1005 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_9
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_20:
# 1006 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_10
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_21:
# 1007 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_11
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_23:
# 984 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_2
	goto PinestampTown_EventScript_ServeCustomer_1

PinestampTown_EventScript_ServeCustomer_26:
# 997 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ServeCustomer_Text_7
	goto PinestampTown_EventScript_ServeCustomer_1


PinestampTown_EventScript_MoveUp:
# 1023 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8008, PinestampTown_Movement_LeaveTheCounter
# 1024 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8008
# 1025 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8009
# 1026 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8009, VAR_0x800A
# 1027 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x800A, 0
# 1028 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8008, 0
	goto_if_ne PinestampTown_EventScript_MoveUp_2
PinestampTown_EventScript_MoveUp_1:
# 1033 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8009, 0
	goto_if_ne PinestampTown_EventScript_MoveUp_5
PinestampTown_EventScript_MoveUp_4:
# 1037 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8004
# 1038 "data/maps/PinestampTown/scripts.pory"
	removeobject VAR_0x8004
# 1039 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 2
# 1040 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_CallCustomer
# 1041 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_MoveUp_8
PinestampTown_EventScript_MoveUp_7:
	return

PinestampTown_EventScript_MoveUp_2:
# 1029 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8008
# 1030 "data/maps/PinestampTown/scripts.pory"
	delay 8
# 1031 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8008, PinestampTown_Movement_FromSecondToFirst
	goto PinestampTown_EventScript_MoveUp_1

PinestampTown_EventScript_MoveUp_5:
# 1034 "data/maps/PinestampTown/scripts.pory"
	waitmovement VAR_0x8009
# 1035 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8009, PinestampTown_Movement_FromThirdToSecond
	goto PinestampTown_EventScript_MoveUp_4

PinestampTown_EventScript_MoveUp_8:
# 1042 "data/maps/PinestampTown/scripts.pory"
	addobject VAR_0x8004
# 1043 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_0x8004, PinestampTown_Movement_ThirdInTheQueue
# 1044 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x800A, VAR_0x8004
	goto PinestampTown_EventScript_MoveUp_7


# 1050 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_ToTheCounter:
# 1051 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1051 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1051 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1051 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1051 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1051 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1052 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1052 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1052 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1053 "data/maps/PinestampTown/scripts.pory"
	face_up
	step_end

# 1056 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_SecondInTheQueue:
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1057 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1058 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1059 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1062 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_ThirdInTheQueue:
# 1063 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1063 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1063 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1063 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1063 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1063 "data/maps/PinestampTown/scripts.pory"
	walk_up
# 1064 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1067 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_FromThirdToSecond:
# 1068 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1069 "data/maps/PinestampTown/scripts.pory"
	face_left
	step_end

# 1072 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_FromSecondToFirst:
# 1073 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1073 "data/maps/PinestampTown/scripts.pory"
	walk_left
# 1074 "data/maps/PinestampTown/scripts.pory"
	face_up
	step_end

# 1077 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Movement_LeaveTheCounter:
# 1078 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1078 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1078 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1078 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1078 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
# 1078 "data/maps/PinestampTown/scripts.pory"
	walk_fast_down
	step_end

PinestampTown_EventScript_CalledToTheGate::
# 1087 "data/maps/PinestampTown/scripts.pory"
	lockall
# 1088 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 0
# 1089 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 1090 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
# 1091 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1092 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CalledToTheGate_Text_0
# 1093 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1094 "data/maps/PinestampTown/scripts.pory"
	hidefollower
# 1095 "data/maps/PinestampTown/scripts.pory"
	warp MAP_PINESTAMP_TOWN, 16, 13
# 1096 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1097 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end


PinestampTown_EventScript_Thanks::
# 1102 "data/maps/PinestampTown/scripts.pory"
	lockall
# 1103 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_TEMP_2, 0
# 1104 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 1105 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1106 "data/maps/PinestampTown/scripts.pory"
	delay 20
# 1107 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_0
# 1108 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_BAKER, Common_Movement_WalkInPlaceFasterDown
# 1109 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1110 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_1
# 1111 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_BEEKEEPER, Common_Movement_WalkInPlaceFasterLeft
# 1112 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1113 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_2
# 1114 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_COLLECTOR, PinestampTown_EventScript_Thanks_Movement_0
# 1115 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1116 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_3
# 1117 "data/maps/PinestampTown/scripts.pory"
	applymovement LOCALID_PINESTAMP_THANKS_SENG, Common_Movement_WalkInPlaceFasterDown
# 1118 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1119 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_4
# 1120 "data/maps/PinestampTown/scripts.pory"
	givedecoration DECOR_GOLD_SHIELD
# 1121 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1122 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampTown_EventScript_Thanks_2
PinestampTown_EventScript_Thanks_1:
# 1125 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HoldFestival
# 1126 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_6
# 1127 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_7
# 1128 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1129 "data/maps/PinestampTown/scripts.pory"
	warp MAP_PINESTAMP_TOWN, 16, 13
# 1130 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1131 "data/maps/PinestampTown/scripts.pory"
	releaseall
	end

PinestampTown_EventScript_Thanks_2:
# 1123 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Thanks_Text_5
	goto PinestampTown_EventScript_Thanks_1


PinestampTown_EventScript_ShowJudge::
# 1137 "data/maps/PinestampTown/scripts.pory"
	lock
# 1138 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 1139 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_IsShieldOwed
# 1140 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_ShowJudge_2
PinestampTown_EventScript_ShowJudge_1:
# 1149 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_GetShow
# 1150 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1151 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_COUNT, PinestampTown_EventScript_ShowJudge_6
# 1155 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_GROWN, PinestampTown_EventScript_ShowJudge_7
# 1157 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SHOW_COOKED, PinestampTown_EventScript_ShowJudge_8
# 1160 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_5
PinestampTown_EventScript_ShowJudge_4:
# 1162 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_6, MSGBOX_YESNO
# 1163 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1164 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampTown_EventScript_ShowJudge_13
# 1169 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SCREEN_SHOW
# 1170 "data/maps/PinestampTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1171 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_OpenScreen
# 1172 "data/maps/PinestampTown/scripts.pory"
	waitstate
# 1173 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GOOD_NONE
	goto_if_eq PinestampTown_EventScript_ShowJudge_16
# 1178 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1179 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_JudgeShow
# 1180 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1181 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_8
# 1182 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1183 "data/maps/PinestampTown/scripts.pory"
	playse SE_PIN
# 1184 "data/maps/PinestampTown/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
# 1185 "data/maps/PinestampTown/scripts.pory"
	waitmovement 0
# 1186 "data/maps/PinestampTown/scripts.pory"
	switch VAR_0x8006
# 1187 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_ROSETTE_FIRST, PinestampTown_EventScript_ShowJudge_20
# 1191 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_ROSETTE_SECOND, PinestampTown_EventScript_ShowJudge_21
# 1196 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1197 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_11
# 1198 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
PinestampTown_EventScript_ShowJudge_18:
# 1200 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1201 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
# 1202 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_12
# 1203 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_2:
# 1141 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_0
# 1142 "data/maps/PinestampTown/scripts.pory"
	givedecoration DECOR_GOLD_SHIELD
# 1143 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1144 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_HoldFestival
# 1145 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampTown_EventScript_ShowJudge_10
	goto PinestampTown_EventScript_ShowJudge_1

PinestampTown_EventScript_ShowJudge_6:
# 1152 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_2
# 1153 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_7:
# 1156 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_3
	goto PinestampTown_EventScript_ShowJudge_4

PinestampTown_EventScript_ShowJudge_8:
# 1158 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_4
	goto PinestampTown_EventScript_ShowJudge_4

PinestampTown_EventScript_ShowJudge_10:
# 1146 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_1
	goto PinestampTown_EventScript_ShowJudge_1

PinestampTown_EventScript_ShowJudge_13:
# 1165 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_7
# 1166 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_16:
# 1174 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ShowJudge_Text_7
# 1175 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_ShowJudge_20:
# 1188 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 1189 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_9
# 1190 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
	goto PinestampTown_EventScript_ShowJudge_18

PinestampTown_EventScript_ShowJudge_21:
# 1192 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1193 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ShowJudge_Text_10
# 1194 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
	goto PinestampTown_EventScript_ShowJudge_18


PinestampTown_EventScript_ScoopGoldeen:
# 1209 "data/maps/PinestampTown/scripts.pory"
	showmoneybox 0, 0
# 1210 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_0, MSGBOX_YESNO
PinestampTown_EventScript_ScoopGoldeen_2:
# 1211 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ScoopGoldeen_3
PinestampTown_EventScript_ScoopGoldeen_1:
# 1223 "data/maps/PinestampTown/scripts.pory"
	hidemoneybox
	return

PinestampTown_EventScript_ScoopGoldeen_3:
# 1212 "data/maps/PinestampTown/scripts.pory"
	checkmoney ALLOTMENT_SCOOP_PRICE
# 1213 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_ScoopGoldeen_6
# 1217 "data/maps/PinestampTown/scripts.pory"
	removemoney ALLOTMENT_SCOOP_PRICE
# 1218 "data/maps/PinestampTown/scripts.pory"
	updatemoneybox
# 1219 "data/maps/PinestampTown/scripts.pory"
	playse SE_SHOP
# 1220 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_ScoopOnce
# 1221 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_2, MSGBOX_YESNO
	goto PinestampTown_EventScript_ScoopGoldeen_2

PinestampTown_EventScript_ScoopGoldeen_6:
# 1214 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopGoldeen_Text_1
	goto PinestampTown_EventScript_ScoopGoldeen_1


PinestampTown_EventScript_ScoopOnce:
# 1228 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8005, 0
# 1229 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_RESULT, YES
PinestampTown_EventScript_ScoopOnce_2:
# 1230 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampTown_EventScript_ScoopOnce_3
PinestampTown_EventScript_ScoopOnce_1:
# 1248 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_StopScooping
# 1249 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1250 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SCOOP_BEST, PinestampTown_EventScript_ScoopOnce_7
# 1257 "data/maps/PinestampTown/scripts.pory"
	case ALLOTMENT_SCOOP_GOOD, PinestampTown_EventScript_ScoopOnce_8
# 1262 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_6
# 1263 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_FRESH_WATER
# 1264 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_NoRoomForPrize
PinestampTown_EventScript_ScoopOnce_5:
	return

PinestampTown_EventScript_ScoopOnce_3:
# 1231 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ScoopOnce_Text_0
# 1232 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1233 "data/maps/PinestampTown/scripts.pory"
	delay 30
# 1234 "data/maps/PinestampTown/scripts.pory"
	callnative Allotment_Scoop
# 1235 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_ScoopOnce_11
# 1240 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_BUBBLE
# 1241 "data/maps/PinestampTown/scripts.pory"
	addvar VAR_0x8005, 1
# 1242 "data/maps/PinestampTown/scripts.pory"
	compare VAR_0x8005, 5
	goto_if_eq PinestampTown_EventScript_ScoopOnce_14
# 1245 "data/maps/PinestampTown/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8005
# 1246 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_2, MSGBOX_YESNO
	goto PinestampTown_EventScript_ScoopOnce_2

PinestampTown_EventScript_ScoopOnce_7:
# 1251 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 1252 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_ScoopOnce_Text_3
# 1253 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1254 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1255 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_4
# 1256 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_WinGoldeen
	goto PinestampTown_EventScript_ScoopOnce_5

PinestampTown_EventScript_ScoopOnce_8:
# 1258 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_5
# 1259 "data/maps/PinestampTown/scripts.pory"
	giveitem ITEM_NET_BALL
# 1260 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_NoRoomForPrize
	goto PinestampTown_EventScript_ScoopOnce_5

PinestampTown_EventScript_ScoopOnce_11:
# 1236 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_SCRATCH
# 1237 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_ScoopOnce_Text_1
	return

PinestampTown_EventScript_ScoopOnce_14:
	goto PinestampTown_EventScript_ScoopOnce_1


PinestampTown_EventScript_NoRoomForPrize:
# 1270 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_NoRoomForPrize_2
PinestampTown_EventScript_NoRoomForPrize_1:
	return

PinestampTown_EventScript_NoRoomForPrize_2:
# 1271 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_NoRoomForPrize_Text_0
	goto PinestampTown_EventScript_NoRoomForPrize_1


PinestampTown_EventScript_WinGoldeen:
# 1277 "data/maps/PinestampTown/scripts.pory"
	givemon SPECIES_GOLDEEN, 20
# 1278 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1279 "data/maps/PinestampTown/scripts.pory"
	case MON_GIVEN_TO_PARTY, PinestampTown_EventScript_WinGoldeen_3
# 1284 "data/maps/PinestampTown/scripts.pory"
	case MON_GIVEN_TO_PC, PinestampTown_EventScript_WinGoldeen_4
# 1290 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_WinGoldeen_Text_2
PinestampTown_EventScript_WinGoldeen_1:
	return

PinestampTown_EventScript_WinGoldeen_3:
# 1280 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1281 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_WinGoldeen_Text_0
# 1282 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1283 "data/maps/PinestampTown/scripts.pory"
	waitmessage
	goto PinestampTown_EventScript_WinGoldeen_1

PinestampTown_EventScript_WinGoldeen_4:
# 1285 "data/maps/PinestampTown/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1286 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_WinGoldeen_Text_1
# 1287 "data/maps/PinestampTown/scripts.pory"
	waitfanfare
# 1288 "data/maps/PinestampTown/scripts.pory"
	waitmessage
	goto PinestampTown_EventScript_WinGoldeen_1


PinestampTown_EventScript_SetUpMochiStall:
# 1301 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_HIDE_CARMINE, PinestampTown_EventScript_SetUpMochiStall_2
# 1316 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetStory
# 1317 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_MET
	goto_if_ge PinestampTown_EventScript_SetUpMochiStall_6
PinestampTown_EventScript_SetUpMochiStall_4:
	return

PinestampTown_EventScript_SetUpMochiStall_2:
# 1302 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 16, 0x3D3, FALSE
# 1303 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 16, 0x3D4, FALSE
# 1304 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 16, 0x3D5, FALSE
# 1305 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 17, 0x3DB, TRUE
# 1306 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 17, 0x3DC, TRUE
# 1307 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 17, 0x3DD, TRUE
# 1308 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 18, 0x3E3, TRUE
# 1309 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 18, 0x3E4, FALSE
# 1310 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 18, 0x3E5, TRUE
# 1311 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 19, 0x3EB, TRUE
# 1312 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 19, 0x3EC, TRUE
# 1313 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 19, 0x3ED, TRUE
	return

PinestampTown_EventScript_SetUpMochiStall_5:
# 1318 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 16, 0x3A0, FALSE
# 1319 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 16, 0x3A1, FALSE
# 1320 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 16, 0x3A2, FALSE
# 1321 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 17, 0x3A8, TRUE
# 1322 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 17, 0x3A9, TRUE
# 1323 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 17, 0x3AA, TRUE
# 1324 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 18, 0x3B0, TRUE
# 1325 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 18, 0x3B1, TRUE
# 1326 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 18, 0x3B2, TRUE
# 1327 "data/maps/PinestampTown/scripts.pory"
	setmetatile 34, 19, 0x3B8, TRUE
# 1328 "data/maps/PinestampTown/scripts.pory"
	setmetatile 35, 19, 0x3B9, TRUE
# 1329 "data/maps/PinestampTown/scripts.pory"
	setmetatile 36, 19, 0x3BA, TRUE
	goto PinestampTown_EventScript_SetUpMochiStall_4

PinestampTown_EventScript_SetUpMochiStall_6:
# 1317 "data/maps/PinestampTown/scripts.pory"
	goto_if_unset FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_SetUpMochiStall_5
	goto PinestampTown_EventScript_SetUpMochiStall_4


PinestampTown_EventScript_Carmine::
# 1335 "data/maps/PinestampTown/scripts.pory"
	lock
# 1336 "data/maps/PinestampTown/scripts.pory"
	faceplayer
# 1337 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_CheckFreeMochi
# 1338 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_Carmine_2
# 1341 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CarmineSaysHello
# 1342 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetStory
# 1343 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_MET
	goto_if_eq PinestampTown_EventScript_Carmine_9
PinestampTown_EventScript_Carmine_1:
# 1348 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Carmine_Text_0
# 1349 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1350 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CarminesMenu
PinestampTown_EventScript_Carmine_6:
# 1351 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_lt PinestampTown_EventScript_Carmine_7
# 1363 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Carmine_Text_3
# 1364 "data/maps/PinestampTown/scripts.pory"
	release
	end

PinestampTown_EventScript_Carmine_2:
# 1339 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_FirstMochi
	goto PinestampTown_EventScript_Carmine_1

PinestampTown_EventScript_Carmine_7:
# 1352 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampTown_EventScript_Carmine_12
# 1355 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_Carmine_Text_1
# 1356 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1357 "data/maps/PinestampTown/scripts.pory"
	pokemart PinestampTown_Mart_Carmine
PinestampTown_EventScript_Carmine_11:
# 1359 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_Carmine_Text_2
# 1360 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1361 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CarminesMenu
	goto PinestampTown_EventScript_Carmine_6

PinestampTown_EventScript_Carmine_9:
# 1344 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetTale
# 1345 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_CarminesTale
	goto PinestampTown_EventScript_Carmine_1

PinestampTown_EventScript_Carmine_12:
# 1353 "data/maps/PinestampTown/scripts.pory"
	call PinestampTown_EventScript_SwapRice
	goto PinestampTown_EventScript_Carmine_11


PinestampTown_EventScript_CarminesMenu:
# 1369 "data/maps/PinestampTown/scripts.pory"
	dynmultichoice 12, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampTown_EventScript_CarminesMenu_Text_0, PinestampTown_EventScript_CarminesMenu_Text_1, PinestampTown_EventScript_CarminesMenu_Text_2
	return


	.align 2
# 1373 "data/maps/PinestampTown/scripts.pory"
PinestampTown_Mart_Carmine:
# 1374 "data/maps/PinestampTown/scripts.pory"
	.2byte ITEM_FRESH_START_MOCHI
	.2byte ITEM_NONE

PinestampTown_EventScript_FirstMochi:
# 1379 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_0
# 1380 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_1
# 1381 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_2
# 1382 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_FirstMochi_Text_3
# 1383 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1384 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_PushMochi
# 1385 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1386 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampTown_EventScript_FirstMochi_2
# 1390 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1391 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_TakeFreeMochi
# 1392 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampTown_EventScript_FirstMochi_5
# 1396 "data/maps/PinestampTown/scripts.pory"
	giveitem VAR_0x8005
# 1397 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_6
	return

PinestampTown_EventScript_FirstMochi_2:
# 1387 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_4
	return

PinestampTown_EventScript_FirstMochi_5:
# 1393 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_FirstMochi_Text_5
	return


PinestampTown_EventScript_CarmineSaysHello:
# 1402 "data/maps/PinestampTown/scripts.pory"
	setvar VAR_0x8007, LOCALID_PINESTAMP_PURPLE_MOCHI
# 1403 "data/maps/PinestampTown/scripts.pory"
	call Kitakami_EventScript_Talk
# 1404 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_CarmineSaysHello_2
# 1407 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_EventScript_CarmineSaysHello_5
# 1411 "data/maps/PinestampTown/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_GRAND_TABLE_OPEN, PinestampTown_EventScript_CarmineSaysHello_8
# 1415 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetStory
# 1416 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_STORY_CAUGHT
	goto_if_eq PinestampTown_EventScript_CarmineSaysHello_11
# 1419 "data/maps/PinestampTown/scripts.pory"
	random 3
PinestampTown_EventScript_CarmineSaysHello_10:
# 1421 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1422 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_CarmineSaysHello_16
# 1423 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_CarmineSaysHello_17
# 1424 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_CarmineSaysHello_18
# 1425 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_5
PinestampTown_EventScript_CarmineSaysHello_14:
	return

PinestampTown_EventScript_CarmineSaysHello_2:
	return

PinestampTown_EventScript_CarmineSaysHello_5:
# 1408 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_0
	return

PinestampTown_EventScript_CarmineSaysHello_8:
# 1412 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_1
	return

PinestampTown_EventScript_CarmineSaysHello_11:
# 1417 "data/maps/PinestampTown/scripts.pory"
	random 4
	goto PinestampTown_EventScript_CarmineSaysHello_10

PinestampTown_EventScript_CarmineSaysHello_16:
# 1422 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_2
	goto PinestampTown_EventScript_CarmineSaysHello_14

PinestampTown_EventScript_CarmineSaysHello_17:
# 1423 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_3
	goto PinestampTown_EventScript_CarmineSaysHello_14

PinestampTown_EventScript_CarmineSaysHello_18:
# 1424 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarmineSaysHello_Text_4
	goto PinestampTown_EventScript_CarmineSaysHello_14


PinestampTown_EventScript_CarminesTale:
# 1432 "data/maps/PinestampTown/scripts.pory"
	switch VAR_RESULT
# 1433 "data/maps/PinestampTown/scripts.pory"
	case 0, PinestampTown_EventScript_CarminesTale_3
# 1436 "data/maps/PinestampTown/scripts.pory"
	case 1, PinestampTown_EventScript_CarminesTale_4
# 1439 "data/maps/PinestampTown/scripts.pory"
	case 2, PinestampTown_EventScript_CarminesTale_5
# 1442 "data/maps/PinestampTown/scripts.pory"
	case 3, PinestampTown_EventScript_CarminesTale_6
# 1445 "data/maps/PinestampTown/scripts.pory"
	case 4, PinestampTown_EventScript_CarminesTale_7
PinestampTown_EventScript_CarminesTale_1:
	return

PinestampTown_EventScript_CarminesTale_3:
# 1434 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_0
# 1435 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_1
	goto PinestampTown_EventScript_CarminesTale_1

PinestampTown_EventScript_CarminesTale_4:
# 1437 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_2
# 1438 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_3
	goto PinestampTown_EventScript_CarminesTale_1

PinestampTown_EventScript_CarminesTale_5:
# 1440 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_4
# 1441 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_5
	goto PinestampTown_EventScript_CarminesTale_1

PinestampTown_EventScript_CarminesTale_6:
# 1443 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_6
# 1444 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_7
	goto PinestampTown_EventScript_CarminesTale_1

PinestampTown_EventScript_CarminesTale_7:
# 1446 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_8
# 1447 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_CarminesTale_Text_9
	goto PinestampTown_EventScript_CarminesTale_1


PinestampTown_EventScript_SwapRice:
# 1453 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_CheckMochi
PinestampTown_EventScript_SwapRice_2:
# 1454 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_MOCHI_READY
	goto_if_eq PinestampTown_EventScript_SwapRice_3
# 1484 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_MOCHI_GONE
	goto_if_eq PinestampTown_EventScript_SwapRice_6
# 1492 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_5
# 1493 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetTip
# 1494 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_TIP_BARN
	goto_if_eq PinestampTown_EventScript_SwapRice_12
PinestampTown_EventScript_SwapRice_11:
	return

PinestampTown_EventScript_SwapRice_3:
# 1455 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_SwapRice_Text_0
# 1456 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1457 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_PushMochi
# 1458 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1459 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampTown_EventScript_SwapRice_9
# 1462 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1463 "data/maps/PinestampTown/scripts.pory"
	message PinestampTown_EventScript_SwapRice_Text_1
# 1464 "data/maps/PinestampTown/scripts.pory"
	waitmessage
# 1465 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_PushAmounts
# 1467 "data/maps/PinestampTown/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, MULTI_B_PRESSED, DYN_MULTICHOICE_CB_NONE
# 1468 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampTown_EventScript_SwapRice_18
PinestampTown_EventScript_SwapRice_17:
# 1482 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_CheckMochi
	goto PinestampTown_EventScript_SwapRice_2

PinestampTown_EventScript_SwapRice_6:
# 1485 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_3
# 1486 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_GetTip
# 1487 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, KITAKAMI_TIP_TERRACES
	goto_if_eq PinestampTown_EventScript_SwapRice_15
PinestampTown_EventScript_SwapRice_14:
	return

PinestampTown_EventScript_SwapRice_9:
	return

PinestampTown_EventScript_SwapRice_12:
# 1495 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_6
	goto PinestampTown_EventScript_SwapRice_11

PinestampTown_EventScript_SwapRice_15:
# 1488 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_4
	goto PinestampTown_EventScript_SwapRice_14

PinestampTown_EventScript_SwapRice_18:
# 1469 "data/maps/PinestampTown/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1470 "data/maps/PinestampTown/scripts.pory"
	callnative Kitakami_SwapRice
# 1471 "data/maps/PinestampTown/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampTown_EventScript_SwapRice_20
# 1479 "data/maps/PinestampTown/scripts.pory"
	msgbox PinestampTown_EventScript_SwapRice_Text_2
	goto PinestampTown_EventScript_SwapRice_17

PinestampTown_EventScript_SwapRice_20:
# 1472 "data/maps/PinestampTown/scripts.pory"
	closemessage
# 1473 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_VITAL_THROW2
# 1474 "data/maps/PinestampTown/scripts.pory"
	delay 24
# 1475 "data/maps/PinestampTown/scripts.pory"
	playse SE_M_VITAL_THROW2
# 1476 "data/maps/PinestampTown/scripts.pory"
	delay 24
# 1477 "data/maps/PinestampTown/scripts.pory"
	giveitem VAR_0x8005, VAR_0x8006
	goto PinestampTown_EventScript_SwapRice_17


PinestampTown_EventScript_SetUpMarket::
# 1504 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 9, 0x300, TRUE
# 1505 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 9, 0x301, TRUE
# 1506 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 9, 0x302, TRUE
# 1507 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 10, 0x308, TRUE
# 1508 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 10, 0x309, TRUE
# 1509 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 10, 0x30A, TRUE
# 1510 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 14, 0x2A0, FALSE
# 1511 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 14, 0x2A1, FALSE
# 1512 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 14, 0x2A2, FALSE
# 1513 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 14, 0x330, FALSE
# 1514 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 14, 0x331, FALSE
# 1515 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 14, 0x332, FALSE
# 1516 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 14, 0x310, FALSE
# 1517 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 14, 0x311, FALSE
# 1518 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 14, 0x312, FALSE
# 1519 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 14, 0x350, FALSE
# 1520 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 14, 0x351, FALSE
# 1521 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 14, 0x352, FALSE
# 1522 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 15, 0x2A8, TRUE
# 1523 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 15, 0x2A9, TRUE
# 1524 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 15, 0x2AA, TRUE
# 1525 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 15, 0x338, TRUE
# 1526 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 15, 0x339, TRUE
# 1527 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 15, 0x33A, TRUE
# 1528 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 15, 0x318, TRUE
# 1529 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 15, 0x319, TRUE
# 1530 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 15, 0x31A, TRUE
# 1531 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 15, 0x358, TRUE
# 1532 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 15, 0x359, TRUE
# 1533 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 15, 0x35A, TRUE
# 1534 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 16, 0x2B0, TRUE
# 1535 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 16, 0x2B1, FALSE
# 1536 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 16, 0x2B2, TRUE
# 1537 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 16, 0x340, TRUE
# 1538 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 16, 0x341, FALSE
# 1539 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 16, 0x342, TRUE
# 1540 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 16, 0x320, TRUE
# 1541 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 16, 0x321, FALSE
# 1542 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 16, 0x322, TRUE
# 1543 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 16, 0x360, TRUE
# 1544 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 16, 0x361, FALSE
# 1545 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 16, 0x362, TRUE
# 1546 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 17, 0x2B8, TRUE
# 1547 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 17, 0x2B9, TRUE
# 1548 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 17, 0x2BA, TRUE
# 1549 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 17, 0x348, TRUE
# 1550 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 17, 0x349, TRUE
# 1551 "data/maps/PinestampTown/scripts.pory"
	setmetatile 24, 17, 0x34A, TRUE
# 1552 "data/maps/PinestampTown/scripts.pory"
	setmetatile 25, 17, 0x328, TRUE
# 1553 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 17, 0x329, TRUE
# 1554 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 17, 0x32A, TRUE
# 1555 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 17, 0x368, TRUE
# 1556 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 17, 0x369, TRUE
# 1557 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 17, 0x36A, TRUE
# 1558 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 21, 0x2C0, FALSE
# 1559 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 21, 0x2C1, FALSE
# 1560 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 21, 0x2C2, FALSE
# 1561 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 21, 0x2E0, FALSE
# 1562 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 21, 0x2E1, FALSE
# 1563 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 21, 0x2E2, FALSE
# 1564 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 22, 0x2C8, TRUE
# 1565 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 22, 0x2C9, TRUE
# 1566 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 22, 0x2CA, TRUE
# 1567 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 22, 0x296, FALSE
# 1568 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 22, 0x297, FALSE
# 1569 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 22, 0x2E6, FALSE
# 1570 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 22, 0x2E7, FALSE
# 1571 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 22, 0x2E8, TRUE
# 1572 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 22, 0x2E9, TRUE
# 1573 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 22, 0x2EA, TRUE
# 1574 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 23, 0x2D0, TRUE
# 1575 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 23, 0x2D1, FALSE
# 1576 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 23, 0x2D2, TRUE
# 1577 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 23, 0x29E, FALSE
# 1578 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 23, 0x29F, FALSE
# 1579 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 23, 0x2EE, FALSE
# 1580 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 23, 0x2EF, FALSE
# 1581 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 23, 0x2F0, TRUE
# 1582 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 23, 0x2F1, FALSE
# 1583 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 23, 0x2F2, TRUE
# 1584 "data/maps/PinestampTown/scripts.pory"
	setmetatile 19, 24, 0x2D8, TRUE
# 1585 "data/maps/PinestampTown/scripts.pory"
	setmetatile 20, 24, 0x2D9, TRUE
# 1586 "data/maps/PinestampTown/scripts.pory"
	setmetatile 21, 24, 0x2DA, TRUE
# 1587 "data/maps/PinestampTown/scripts.pory"
	setmetatile 22, 24, 0x2A6, TRUE
# 1588 "data/maps/PinestampTown/scripts.pory"
	setmetatile 23, 24, 0x2A7, TRUE
# 1589 "data/maps/PinestampTown/scripts.pory"
	setmetatile 26, 24, 0x2F6, TRUE
# 1590 "data/maps/PinestampTown/scripts.pory"
	setmetatile 27, 24, 0x2F7, TRUE
# 1591 "data/maps/PinestampTown/scripts.pory"
	setmetatile 28, 24, 0x2F8, TRUE
# 1592 "data/maps/PinestampTown/scripts.pory"
	setmetatile 29, 24, 0x2F9, TRUE
# 1593 "data/maps/PinestampTown/scripts.pory"
	setmetatile 30, 24, 0x2FA, TRUE
	return


# 603 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_0:
# 603 "data/maps/PinestampTown/scripts.pory"
	walk_right
	step_end

# 608 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_1:
# 608 "data/maps/PinestampTown/scripts.pory"
	walk_left
	step_end

# 612 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_2:
# 612 "data/maps/PinestampTown/scripts.pory"
	walk_up
	step_end

# 616 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_MeetTycoon_Movement_3:
# 616 "data/maps/PinestampTown/scripts.pory"
	walk_down
	step_end

# 889 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Pitch_Movement_0:
# 889 "data/maps/PinestampTown/scripts.pory"
	walk_fast_right
	step_end

# 891 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Pitch_Movement_1:
# 891 "data/maps/PinestampTown/scripts.pory"
	walk_fast_left
	step_end

# 1114 "data/maps/PinestampTown/scripts.pory"
PinestampTown_EventScript_Thanks_Movement_0:
# 1114 "data/maps/PinestampTown/scripts.pory"
	jump_in_place_right
# 1114 "data/maps/PinestampTown/scripts.pory"
	jump_in_place_right
	step_end

PinestampTown_EventScript_TownSign_Text_0:
# 93 "data/maps/PinestampTown/scripts.pory"
	.string "Pinestamp Town\n"
	.string "“The Harvest Town.”$"

PinestampTown_EventScript_TownSign_Text_1:
# 96 "data/maps/PinestampTown/scripts.pory"
	.string "Pinestamp Town\n"
	.string "“A quiet town among the pines.”$"

PinestampTown_EventScript_Npc1_Text_0:
# 100 "data/maps/PinestampTown/scripts.pory"
	.string "The pine trees keep Pinestamp cool,\n"
	.string "even in the dry season.$"

PinestampTown_EventScript_Npc2_Text_0:
# 104 "data/maps/PinestampTown/scripts.pory"
	.string "Bug Pokémon love pine sap. Check the\n"
	.string "trees around town for a surprise!$"

PinestampTown_EventScript_Npc3_Text_0:
# 108 "data/maps/PinestampTown/scripts.pory"
	.string "Most Trainers pass straight through on\n"
	.string "their way somewhere else. Stop and\l"
	.string "smell the pines, I say.$"

PinestampTown_EventScript_Gardener_Text_0:
# 113 "data/maps/PinestampTown/scripts.pory"
	.string "Look at these poor flowers. What they\n"
	.string "need is a bit of mulch, but nobody in\l"
	.string "Pinestamp sells any!\p"
	.string "I've heard there's someone selling it\n"
	.string "over near Changu City. I bet it'd do\l"
	.string "wonders for your crops, too.$"

PinestampTown_EventScript_Greengrocer_Text_0:
# 125 "data/maps/PinestampTown/scripts.pory"
	.string "We did it! One big stall, and not a thing\n"
	.string "left on his that anybody wants. Go and\l"
	.string "tell him so!$"

PinestampTown_EventScript_Greengrocer_Text_1:
# 127 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Co-op! Every\n"
	.string "stall on the green, all in it together.\p"
	.string "Sold today: {STR_VAR_1}\n"
	.string "Needed: {STR_VAR_2}$"

PinestampTown_EventScript_Greengrocer_Text_2:
# 130 "data/maps/PinestampTown/scripts.pory"
	.string "Happy harvest! Pak choi, tomatoes,\n"
	.string "carrots! There's a lantern over every\l"
	.string "one of them.$"

PinestampTown_EventScript_Greengrocer_Text_3:
# 132 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Anybody?\n"
	.string "They've all gone across the lane. He's\l"
	.string "asking half what I am.$"

PinestampTown_EventScript_Greengrocer_Text_4:
# 136 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! And if you\n"
	.string "want to try selling your own, that pitch\l"
	.string "across the lane is yours now. We all\l"
	.string "agreed.$"

PinestampTown_EventScript_Greengrocer_Text_5:
# 138 "data/maps/PinestampTown/scripts.pory"
	.string "Pak choi, tomatoes, carrots! Everything\n"
	.string "on this stall grew right here in\l"
	.string "Pinestamp.$"

PinestampTown_EventScript_Greengrocer_Text_6:
# 150 "data/maps/PinestampTown/scripts.pory"
	.string "You've got a bed at the allotments,\n"
	.string "haven't you? What can I do for you?$"

PinestampTown_EventScript_Greengrocer_Text_7:
# 152 "data/maps/PinestampTown/scripts.pory"
	.string "Good to see you, partner! What'll it be?$"

PinestampTown_EventScript_Greengrocer_Text_8:
# 160 "data/maps/PinestampTown/scripts.pory"
	.string "I'll take nearly anything you can grow,\n"
	.string "and veg boxes too. But your farm\l"
	.string "store's got nothing for me today.$"

PinestampTown_EventScript_Greengrocer_Text_9:
# 166 "data/maps/PinestampTown/scripts.pory"
	.string "I sell them in packs of six. Which would\n"
	.string "you like?$"

PinestampTown_EventScript_Greengrocer_Text_10:
# 169 "data/maps/PinestampTown/scripts.pory"
	.string "See you next market day!$"

PinestampTown_EventScript_Baker_Text_0:
# 181 "data/maps/PinestampTown/scripts.pory"
	.string "Bread, still warm! I've been baking since\n"
	.string "four this morning.$"

PinestampTown_EventScript_Baker_Text_1:
# 183 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Pinestamp Bakery! The\n"
	.string "ovens came at last, so it's fresh bread\l"
	.string "every day now.$"

PinestampTown_EventScript_Baker_Text_2:
# 187 "data/maps/PinestampTown/scripts.pory"
	.string "Mind the crumbs!$"

PinestampTown_EventScript_Baker_Text_3:
# 199 "data/maps/PinestampTown/scripts.pory"
	.string "There you are! I kept some toast back\n"
	.string "for you.$"

PinestampTown_EventScript_Baker_Text_4:
# 207 "data/maps/PinestampTown/scripts.pory"
	.string "He's made me an offer for the bakery.\n"
	.string "It's a lot of money. I said I'd think\l"
	.string "about it, and I haven't slept since.$"

PinestampTown_EventScript_Baker_Text_5:
# 208 "data/maps/PinestampTown/scripts.pory"
	.string "Zigzagoon, Pikachu, Meowth! I've been\n"
	.string "painting masks since Monday. The\l"
	.string "bread's under the counter, if you want\l"
	.string "some.$"

PinestampTown_EventScript_Baker_Text_6:
# 209 "data/maps/PinestampTown/scripts.pory"
	.string "Co-op bread, still warm! I've never sold\n"
	.string "so much in one morning!$"

PinestampTown_EventScript_Baker_Text_7:
# 211 "data/maps/PinestampTown/scripts.pory"
	.string "Two new ovens, and I've already run out\n"
	.string "of flour. If you ever grow wheat or\l"
	.string "pumpkins, keep some for me.$"

PinestampTown_EventScript_Baker_Text_8:
# 212 "data/maps/PinestampTown/scripts.pory"
	.string "I've got the bread and I've got the\n"
	.string "customers. What I haven't got is enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Baker_Text_9:
# 225 "data/maps/PinestampTown/scripts.pory"
	.string "Wheat, flour, pumpkins, or anything\n"
	.string "you've baked yourself. Bring them to me!\l"
	.string "I pay better than the greengrocer.$"

PinestampTown_EventScript_HoneySeller_Text_0:
# 264 "data/maps/PinestampTown/scripts.pory"
	.string "The jam is my own recipe, dear. The\n"
	.string "honey is all Combee's work.$"

PinestampTown_EventScript_HoneySeller_Text_1:
# 267 "data/maps/PinestampTown/scripts.pory"
	.string "Take care, dear.$"

PinestampTown_EventScript_HoneySeller_Text_2:
# 269 "data/maps/PinestampTown/scripts.pory"
	.string "My Combee like to stretch their wings\n"
	.string "on the green. Come and see my stall on\l"
	.string "market day, dear.$"

PinestampTown_EventScript_HoneySeller_Text_3:
# 283 "data/maps/PinestampTown/scripts.pory"
	.string "He says my stall would look lovely in a\n"
	.string "museum, dear. Such nice manners. I\l"
	.string "nearly threw a jar at him.$"

PinestampTown_EventScript_HoneySeller_Text_4:
# 284 "data/maps/PinestampTown/scripts.pory"
	.string "Candyfloss, dear! It's only sugar and\n"
	.string "air, but the Combee are furious about\l"
	.string "it. I've still got the honey.$"

PinestampTown_EventScript_HoneySeller_Text_5:
# 285 "data/maps/PinestampTown/scripts.pory"
	.string "It's all one stall today, dear! I've sold\n"
	.string "two loaves and a kueh, and I don't even\l"
	.string "bake.$"

PinestampTown_EventScript_HoneySeller_Text_6:
# 287 "data/maps/PinestampTown/scripts.pory"
	.string "Combee know every flower in town, dear.\n"
	.string "They speak very highly of your beds.$"

PinestampTown_EventScript_HoneySeller_Text_7:
# 288 "data/maps/PinestampTown/scripts.pory"
	.string "All day with honey, and do you know what\n"
	.string "I want for my tea? A good sharp pickle.$"

PinestampTown_EventScript_HoneySeller_Text_8:
# 301 "data/maps/PinestampTown/scripts.pory"
	.string "I need strawberries, dear, or jam if\n"
	.string "you've made some. And I'm very fond of\l"
	.string "pickles.$"

PinestampTown_EventScript_Florist_Text_0:
# 321 "data/maps/PinestampTown/scripts.pory"
	.string "It's Goldeen instead of geraniums\n"
	.string "today! They're much harder to arrange.$"

PinestampTown_EventScript_Florist_Text_1:
# 323 "data/maps/PinestampTown/scripts.pory"
	.string "I've tied a flower to every bag the\n"
	.string "Co-op's sold today. I've nearly run out\l"
	.string "of flowers!$"

PinestampTown_EventScript_Florist_Text_2:
# 325 "data/maps/PinestampTown/scripts.pory"
	.string "I pick them before sunrise, while\n"
	.string "they're still cool. That way they last\l"
	.string "all week.$"

PinestampTown_EventScript_Florist_Text_3:
# 329 "data/maps/PinestampTown/scripts.pory"
	.string "I've got plants in pots today, too. They\n"
	.string "like it indoors. What'll it be?$"

PinestampTown_EventScript_Florist_Text_4:
# 332 "data/maps/PinestampTown/scripts.pory"
	.string "Scoop Goldeen$"

PinestampTown_EventScript_Florist_Text_5:
# 334 "data/maps/PinestampTown/scripts.pory"
	.string "Buy plants$"

PinestampTown_EventScript_Florist_Text_6:
# 335 "data/maps/PinestampTown/scripts.pory"
	.string "Sell produce$"

PinestampTown_EventScript_Florist_Text_7:
# 336 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing$"

PinestampTown_EventScript_Florist_Text_8:
# 344 "data/maps/PinestampTown/scripts.pory"
	.string "Pick one you'd like to wake up to!$"

PinestampTown_EventScript_Florist_Text_9:
# 350 "data/maps/PinestampTown/scripts.pory"
	.string "Do you grow wheat? I could use some\n"
	.string "straw, and I can never find enough\l"
	.string "baskets.$"

PinestampTown_EventScript_Florist_Text_10:
# 355 "data/maps/PinestampTown/scripts.pory"
	.string "Thanks for stopping by!$"

PinestampTown_EventScript_SatayGriller_Text_0:
# 363 "data/maps/PinestampTown/scripts.pory"
	.string "Festival satay! It's the same as the\n"
	.string "other satay, but there's a lantern over\l"
	.string "it, so it's two sticks for your trouble.$"

PinestampTown_EventScript_SatayGriller_Text_1:
# 366 "data/maps/PinestampTown/scripts.pory"
	.string "The secret is in the peanut sauce. No, I\n"
	.string "won't tell you what it is!$"

PinestampTown_EventScript_CoconutSeller_Text_0:
# 371 "data/maps/PinestampTown/scripts.pory"
	.string "I've been here since six this morning\n"
	.string "and I'm staying until midnight. I've had\l"
	.string "eleven coconuts.$"

PinestampTown_EventScript_CoconutSeller_Text_1:
# 374 "data/maps/PinestampTown/scripts.pory"
	.string "Fresh coconut! Fresh sugarcane juice!\n"
	.string "Nothing beats it in the dry season.$"

PinestampTown_EventScript_KuehSeller_Text_0:
# 382 "data/maps/PinestampTown/scripts.pory"
	.string "Co-op kueh, in every colour!\n"
	.string "Grandmother says it's about time we all\l"
	.string "got organised.$"

PinestampTown_EventScript_KuehSeller_Text_1:
# 384 "data/maps/PinestampTown/scripts.pory"
	.string "Festival kueh! Grandmother's allowed me\n"
	.string "one new colour. She's calling it a trial.$"

PinestampTown_EventScript_KuehSeller_Text_2:
# 386 "data/maps/PinestampTown/scripts.pory"
	.string "Kueh in every colour! It's my\n"
	.string "grandmother's recipe, so I'm not allowed\l"
	.string "to change a thing.$"

PinestampTown_EventScript_KuehSeller_Text_3:
# 392 "data/maps/PinestampTown/scripts.pory"
	.string "What can I do for you?$"

PinestampTown_EventScript_KuehSeller_Text_4:
# 398 "data/maps/PinestampTown/scripts.pory"
	.string "She was strict about the sweetcorn and\n"
	.string "the pumpkin, too. They have to be local.\l"
	.string "Do you grow any?$"

PinestampTown_EventScript_KuehSeller_Text_5:
# 403 "data/maps/PinestampTown/scripts.pory"
	.string "Grandmother says hello!$"

PinestampTown_EventScript_ShavedIceSeller_Text_0:
# 411 "data/maps/PinestampTown/scripts.pory"
	.string "Shaved ice! I've put edible glitter on\n"
	.string "it. I've put it on me as well, by\l"
	.string "accident.$"

PinestampTown_EventScript_ShavedIceSeller_Text_1:
# 414 "data/maps/PinestampTown/scripts.pory"
	.string "Shaved ice! Eat it quickly. In this heat,\n"
	.string "it's a race!$"

PinestampTown_EventScript_Shopper1_Text_0:
# 422 "data/maps/PinestampTown/scripts.pory"
	.string "Who needs that other stall? I've bought\n"
	.string "one of everything from the Co-op, and\l"
	.string "I'm going round again!$"

PinestampTown_EventScript_Shopper1_Text_1:
# 424 "data/maps/PinestampTown/scripts.pory"
	.string "Two cabbages for the price of half a\n"
	.string "cabbage! I don't know how they do it. I\l"
	.string "haven't asked.$"

PinestampTown_EventScript_Shopper1_Text_2:
# 428 "data/maps/PinestampTown/scripts.pory"
	.string "I came for the satay. Then I smelled the\n"
	.string "bread. Now I can't decide!$"

PinestampTown_EventScript_Shopper2_Text_0:
# 435 "data/maps/PinestampTown/scripts.pory"
	.string "I bought a carrot over there last time.\n"
	.string "It didn't taste of anything! I'm\l"
	.string "sticking to the Co-op.$"

PinestampTown_EventScript_Shopper2_Text_1:
# 437 "data/maps/PinestampTown/scripts.pory"
	.string "It's all so cheap! And it's local. It says\n"
	.string "so on the box, look.$"

PinestampTown_EventScript_Shopper2_Text_2:
# 441 "data/maps/PinestampTown/scripts.pory"
	.string "I come up from Changu City every market\n"
	.string "day. You can't get jam like this at a\l"
	.string "Poké Mart.$"

PinestampTown_EventScript_Shopper3_Text_0:
# 446 "data/maps/PinestampTown/scripts.pory"
	.string "Open until midnight, and lanterns all\n"
	.string "round the green! I'm staying until\l"
	.string "somebody sweeps me up.$"

PinestampTown_EventScript_Shopper3_Text_1:
# 451 "data/maps/PinestampTown/scripts.pory"
	.string "Wednesdays and Saturdays, six in the\n"
	.string "morning until midnight, now that there\l"
	.string "are lanterns. I haven't been to bed\l"
	.string "early since.$"

PinestampTown_EventScript_Shopper3_Text_2:
# 454 "data/maps/PinestampTown/scripts.pory"
	.string "Wednesdays and Saturdays, six in the\n"
	.string "morning until eight at night. I haven't\l"
	.string "missed a market in years.$"

PinestampTown_EventScript_SurplusMat_Text_0:
# 460 "data/maps/PinestampTown/scripts.pory"
	.string "“Allotment surplus. Pay what you like.”\p"
	.string "Somebody's been and bought nearly all\n"
	.string "of it already.$"

PinestampTown_EventScript_PackedStall_Text_0:
# 470 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Market days: Wednesday and Saturday,\n"
	.string "6 AM to midnight”$"

PinestampTown_EventScript_PackedStall_Text_1:
# 472 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Market days: Wednesday and Saturday,\n"
	.string "6 AM to 8 PM”$"

PinestampTown_EventScript_TycoonOnGreen_Text_0:
# 628 "data/maps/PinestampTown/scripts.pory"
	.string "I've got my eye on that pitch across\n"
	.string "the lane. Next market day, partner!\l"
	.string "Bring everything you can carry.$"

PinestampTown_EventScript_Offer_Text_0:
# 640 "data/maps/PinestampTown/scripts.pory"
	.string "So you're the one who grows all this!\n"
	.string "Carrots with the mud still on them.\l"
	.string "People in Juran City would pay extra for\l"
	.string "that mud.$"

PinestampTown_EventScript_Offer_Text_1:
# 642 "data/maps/PinestampTown/scripts.pory"
	.string "The name's {STR_VAR_1}.\n"
	.string "Tycoon {STR_VAR_1}, they call me.\p"
	.string "They're very kind. I'm in hotels, mostly.\p"
	.string "This is my new venture. Grand Table!\n"
	.string "“From our field to your table.” All it\l"
	.string "needs is a field.$"

PinestampTown_EventScript_Offer_Text_2:
# 643 "data/maps/PinestampTown/scripts.pory"
	.string "So here's my offer. I'll buy up to 30 of\n"
	.string "any crop you grow, at every market, for\l"
	.string "a quarter more than full price.\p"
	.string "It doesn't matter what the stalls say\n"
	.string "they've had enough of. I never have\l"
	.string "enough.$"

PinestampTown_EventScript_Offer_Text_3:
# 644 "data/maps/PinestampTown/scripts.pory"
	.string "It's all in the contract. There's a little\n"
	.string "small print, but there always is! Don't\l"
	.string "trouble yourself with it.\p"
	.string "What do you say? Partners?$"

PinestampTown_EventScript_Offer_Text_4:
# 646 "data/maps/PinestampTown/scripts.pory"
	.string "Changed your mind? Nobody's counting!\n"
	.string "The offer stands. Up to 30 of any crop,\l"
	.string "at every market, and a quarter more\l"
	.string "than full price.$"

PinestampTown_EventScript_Offer_Text_5:
# 647 "data/maps/PinestampTown/scripts.pory"
	.string "So, what do you say? Partners?$"

PinestampTown_EventScript_Offer_Text_6:
# 652 "data/maps/PinestampTown/scripts.pory"
	.string "Not today? Quite right. Never sign\n"
	.string "anything on an empty stomach.\p"
	.string "I'll ask you again. I'm a very patient\n"
	.string "man.$"

PinestampTown_EventScript_Offer_Text_7:
# 659 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} signed the contract with\n"
	.string "Grand Table.$"

PinestampTown_EventScript_Offer_Text_8:
# 662 "data/maps/PinestampTown/scripts.pory"
	.string "Splendid! Keep the pen. You'll find we\n"
	.string "look after our growers.$"

PinestampTown_EventScript_Tycoon_Text_0:
# 678 "data/maps/PinestampTown/scripts.pory"
	.string "No hard feelings about the contract! I\n"
	.string "never hold a grudge. They don't pay\l"
	.string "anything.$"

PinestampTown_EventScript_TycoonPartner_Text_0:
# 689 "data/maps/PinestampTown/scripts.pory"
	.string "There's my favourite grower! What have\n"
	.string "you got for me today?$"

PinestampTown_EventScript_TycoonPartner_Text_1:
# 691 "data/maps/PinestampTown/scripts.pory"
	.string "Ah, partner. The price has come down a\n"
	.string "little, I'm afraid. A fifth under the\l"
	.string "market. It's all there on page four, in\l"
	.string "the small print.$"

PinestampTown_EventScript_TycoonPartner_Text_2:
# 695 "data/maps/PinestampTown/scripts.pory"
	.string "Sell crops$"

PinestampTown_EventScript_TycoonPartner_Text_3:
# 697 "data/maps/PinestampTown/scripts.pory"
	.string "Look at the ledger$"

PinestampTown_EventScript_TycoonPartner_Text_4:
# 699 "data/maps/PinestampTown/scripts.pory"
	.string "End the contract$"

PinestampTown_EventScript_TycoonPartner_Text_5:
# 707 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing left in that store of yours? I\n"
	.string "take crops, fresh from the ground, up\l"
	.string "to 30 of each. Do grow faster!$"

PinestampTown_EventScript_TycoonPartner_Text_6:
# 710 "data/maps/PinestampTown/scripts.pory"
	.string "A pleasure, as always.$"

PinestampTown_EventScript_TycoonPartner_Text_7:
# 715 "data/maps/PinestampTown/scripts.pory"
	.string "End it? My dear partner! Who else is\n"
	.string "going to pay you for all those carrots?\p"
	.string "You're quite sure?$"

PinestampTown_EventScript_TycoonPartner_Text_8:
# 722 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} tore up the contract!$"

PinestampTown_EventScript_TycoonPartner_Text_9:
# 725 "data/maps/PinestampTown/scripts.pory"
	.string "Well! That was only a copy, but I do take\n"
	.string "the point.\p"
	.string "It's a small town, you know. I wonder\n"
	.string "whether they'll have you back.$"

PinestampTown_EventScript_TycoonPartner_Text_10:
# 727 "data/maps/PinestampTown/scripts.pory"
	.string "I thought so. You've a head for\n"
	.string "business.$"

PinestampTown_EventScript_TycoonPartner_Text_11:
# 730 "data/maps/PinestampTown/scripts.pory"
	.string "Any time. My door's always open. It's a\n"
	.string "stall, you see.$"

PinestampTown_EventScript_Ledger_Text_0:
# 737 "data/maps/PinestampTown/scripts.pory"
	.string "The tycoon turns round to shake a\n"
	.string "customer's hand. The ledger's lying open\l"
	.string "next to the pumpkins.$"

PinestampTown_EventScript_Ledger_Text_1:
# 738 "data/maps/PinestampTown/scripts.pory"
	.string "“Carrots, 900. Cabbages, 600. In by air.\n"
	.string "Collect from Changu Airport, crates by\l"
	.string "the trucks.”$"

PinestampTown_EventScript_Ledger_Text_2:
# 739 "data/maps/PinestampTown/scripts.pory"
	.string "“Labels, GROWN IN PINESTAMP: 5,000.\n"
	.string "To go on before the van leaves.”$"

PinestampTown_EventScript_Ledger_Text_3:
# 740 "data/maps/PinestampTown/scripts.pory"
	.string "“Paid to T., for loading and for hands.”\p"
	.string "“Paid to farms in Pinestamp, not\n"
	.string "counting {PLAYER}: ¥0.”$"

PinestampTown_EventScript_Ledger_Text_4:
# 743 "data/maps/PinestampTown/scripts.pory"
	.string "Admiring my handwriting? Everybody\n"
	.string "does.$"

PinestampTown_EventScript_TycoonShowdown_Text_0:
# 752 "data/maps/PinestampTown/scripts.pory"
	.string "A co-op! All the little stalls in one big\n"
	.string "one. How charming.\p"
	.string "I give it until lunchtime. I've been\n"
	.string "doing this for a very long time.$"

PinestampTown_EventScript_TycoonShowdown_Text_1:
# 756 "data/maps/PinestampTown/scripts.pory"
	.string "Not one carrot since ten o'clock. Not\n"
	.string "one! Do you know how long it is since\l"
	.string "anybody outsold me at my own table?$"

PinestampTown_EventScript_TycoonShowdown_Text_2:
# 757 "data/maps/PinestampTown/scripts.pory"
	.string "Let's settle this like business people.\n"
	.string "One battle. If I win, your little Co-op\l"
	.string "packs up and goes home.\p"
	.string "If you win, I do. That's fair, isn't it?\n"
	.string "I'm always fair.$"

PinestampTown_EventScript_TycoonShowdown_Text_3:
# 759 "data/maps/PinestampTown/scripts.pory"
	.string "Take your time. It isn't as if I've got\n"
	.string "any customers.$"

PinestampTown_EventScript_TycoonShowdown_Text_4:
# 765 "data/maps/PinestampTown/scripts.pory"
	.string "Well, well. You drive a hard bargain, and\n"
	.string "you don't even charge for it.\p"
	.string "It's a pretty little town. You're\n"
	.string "welcome to it.$"

PinestampTown_EventScript_TycoonShowdown_Text_5:
# 766 "data/maps/PinestampTown/scripts.pory"
	.string "I've got a hotel to open, and there are\n"
	.string "much bigger tables than this one. Do\l"
	.string "look me up, if you're ever in Juran City.\p"
	.string "I never forget a face that's cost me\n"
	.string "money.$"

PinestampTown_EventScript_TycoonShowdown_Text_6:
# 793 "data/maps/PinestampTown/scripts.pory"
	.string "Grand Table has packed up and gone!$"

PinestampTown_EventScript_TycoonShowdown_Text_7:
# 796 "data/maps/PinestampTown/scripts.pory"
	.string "There's something in the grass, where\n"
	.string "the tycoon was standing.$"

PinestampTown_EventScript_TycoonShowdown_Text_8:
# 799 "data/maps/PinestampTown/scripts.pory"
	.string "“Grand Juran Hotel & Casino.”\n"
	.string "But the sign in Juran City says it\l"
	.string "hasn't opened yet…$"

PinestampTown_EventScript_GrandTableHand_Text_0:
# 814 "data/maps/PinestampTown/scripts.pory"
	.string "Nobody's bought anything for an hour.\n"
	.string "Can I go home now? This apron itches.$"

PinestampTown_EventScript_GrandTableHand_Text_1:
# 816 "data/maps/PinestampTown/scripts.pory"
	.string "You're the one who grows things, right?\n"
	.string "Out of the ground? Huh.\p"
	.string "Talk to the boss if you're selling. I\n"
	.string "only do the stacking.$"

PinestampTown_EventScript_GrandTableHand_Text_2:
# 818 "data/maps/PinestampTown/scripts.pory"
	.string "Grand Table. From our field to your\n"
	.string "table.\p"
	.string "What field? The, er, big one. With the\n"
	.string "plants in it.$"

PinestampTown_EventScript_GrandTable_Text_0:
# 831 "data/maps/PinestampTown/scripts.pory"
	.string "“Grown in Pinestamp”, says the stamp on\n"
	.string "every box. It's all half the price of\l"
	.string "anything on the green.$"

PinestampTown_EventScript_GrandTable_Text_1:
# 836 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“Grand Table. From our field to your\n"
	.string "table.”$"

PinestampTown_EventScript_KuehCart_Text_0:
# 844 "data/maps/PinestampTown/scripts.pory"
	.string "“No kueh today. Nobody was buying, so\n"
	.string "we've stayed at home. Grandmother\l"
	.string "sends her love.”$"

PinestampTown_EventScript_Pitch_Text_0:
# 857 "data/maps/PinestampTown/scripts.pory"
	.string "The stall is packed up.\p"
	.string "“This pitch is {PLAYER}'s. With love\n"
	.string "from everybody on the green.”$"

PinestampTown_EventScript_Pitch_Text_1:
# 863 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch. Everybody's been already,\n"
	.string "and they all went home with something\l"
	.string "to think about.$"

PinestampTown_EventScript_Pitch_Text_2:
# 867 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch, on the village green. There's\n"
	.string "nothing in the farm store to put on it.$"

PinestampTown_EventScript_Pitch_Text_3:
# 871 "data/maps/PinestampTown/scripts.pory"
	.string "Your pitch, on the village green.\n"
	.string "Open up for the day?$"

PinestampTown_EventScript_Pitch_Text_4:
# 934 "data/maps/PinestampTown/scripts.pory"
	.string "Pack up early?$"

PinestampTown_EventScript_Pitch_Text_5:
# 942 "data/maps/PinestampTown/scripts.pory"
	.string "Sold out already? I'll come earlier next\n"
	.string "time!$"

PinestampTown_EventScript_Pitch_Text_6:
# 951 "data/maps/PinestampTown/scripts.pory"
	.string "That's everybody for today!\n"
	.string "{PLAYER} packed up the pitch.$"

PinestampTown_EventScript_Pitch_Text_7:
# 953 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} packed up the pitch.$"

PinestampTown_EventScript_ServeCustomer_Text_0:
# 980 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! All your own work?\n"
	.string "I'll have {STR_VAR_2}, please.$"

PinestampTown_EventScript_ServeCustomer_Text_1:
# 981 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! That's what I came for.\n"
	.string "Make it {STR_VAR_2}!$"

PinestampTown_EventScript_ServeCustomer_Text_2:
# 984 "data/maps/PinestampTown/scripts.pory"
	.string "I came for the lanterns, but…\n"
	.string "{STR_VAR_1}! I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_3:
# 986 "data/maps/PinestampTown/scripts.pory"
	.string "They told me to come here for these.\n"
	.string "{STR_VAR_1}, please! I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_4:
# 988 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3}? That seems fair to\n"
	.string "me.\n"
	.string "{STR_VAR_1}, please. I'll take\l"
	.string "{STR_VAR_2}.$"

PinestampTown_EventScript_ServeCustomer_Text_5:
# 992 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! It's a bit dear, though.\n"
	.string "I'd take {STR_VAR_2}, if you'll do\l"
	.string "¥{STR_VAR_3}?$"

PinestampTown_EventScript_ServeCustomer_Text_6:
# 994 "data/maps/PinestampTown/scripts.pory"
	.string "Hmm, {STR_VAR_1}. If I have\n"
	.string "{STR_VAR_2},\n"
	.string "would ¥{STR_VAR_3} do?$"

PinestampTown_EventScript_ServeCustomer_Text_7:
# 997 "data/maps/PinestampTown/scripts.pory"
	.string "You're very kind. I'll tell all my friends!$"

PinestampTown_EventScript_ServeCustomer_Text_8:
# 1000 "data/maps/PinestampTown/scripts.pory"
	.string "No? Well, it was worth asking.$"

PinestampTown_EventScript_ServeCustomer_Text_9:
# 1005 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3} for {STR_VAR_1}?\n"
	.string "I'd better ask at home first.$"

PinestampTown_EventScript_ServeCustomer_Text_10:
# 1006 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! Oh, but I've just\n"
	.string "eaten.\n"
	.string "Never mind.$"

PinestampTown_EventScript_ServeCustomer_Text_11:
# 1007 "data/maps/PinestampTown/scripts.pory"
	.string "I'll have another look round, and I\n"
	.string "might come back. I probably won't.$"

PinestampTown_EventScript_ServeCustomer_Text_12:
# 1008 "data/maps/PinestampTown/scripts.pory"
	.string "¥{STR_VAR_3}? My purse says no. It's\n"
	.string "a very strict purse.$"

PinestampTown_EventScript_CalledToTheGate_Text_0:
# 1092 "data/maps/PinestampTown/scripts.pory"
	.string "The whole green's covered in lanterns\n"
	.string "and bunting!\p"
	.string "Somebody's calling. “{PLAYER}! There\n"
	.string "you are! Over here, by the gate!”$"

PinestampTown_EventScript_Thanks_Text_0:
# 1107 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER}! You took your time. We've\n"
	.string "been standing here since breakfast,\l"
	.string "trying to look surprised.\p"
	.string "It's the harvest festival! We haven't\n"
	.string "had one of these in twenty years.$"

PinestampTown_EventScript_Thanks_Text_1:
# 1110 "data/maps/PinestampTown/scripts.pory"
	.string "There was never anything to celebrate.\n"
	.string "There was one carrot in the\l"
	.string "greengrocer's, and everybody was being\l"
	.string "polite about it.$"

PinestampTown_EventScript_Thanks_Text_2:
# 1113 "data/maps/PinestampTown/scripts.pory"
	.string "Then you came along, dear. And now\n"
	.string "there isn't a stall on the green you\l"
	.string "haven't had a hand in.$"

PinestampTown_EventScript_Thanks_Text_3:
# 1116 "data/maps/PinestampTown/scripts.pory"
	.string "AND you got rid of that tycoon! His\n"
	.string "stamps weren't even real!$"

PinestampTown_EventScript_Thanks_Text_4:
# 1119 "data/maps/PinestampTown/scripts.pory"
	.string "What they're trying to say is thank you.\n"
	.string "So here. We all put something in for it,\l"
	.string "and the carver did the polishing.$"

PinestampTown_EventScript_Thanks_Text_5:
# 1123 "data/maps/PinestampTown/scripts.pory"
	.string "It's a Gold Shield, only you've no room\n"
	.string "left for it at home! I'll leave it with\l"
	.string "the judge. Ask about it on the green\l"
	.string "when you've made some space.$"

PinestampTown_EventScript_Thanks_Text_6:
# 1126 "data/maps/PinestampTown/scripts.pory"
	.string "Hang it up somewhere it'll catch the\n"
	.string "sun.\p"
	.string "Now go on! There are Goldeen to scoop,\n"
	.string "and masks, and a Harvest Show to enter.\l"
	.string "And that pitch of yours is still open, if\l"
	.string "you can't stop working for five minutes.$"

PinestampTown_EventScript_Thanks_Text_7:
# 1127 "data/maps/PinestampTown/scripts.pory"
	.string "I've got to get back. Somebody's got to\n"
	.string "mind the allotments!$"

PinestampTown_EventScript_ShowJudge_Text_0:
# 1141 "data/maps/PinestampTown/scripts.pory"
	.string "Seng left your shield with me. I've been\n"
	.string "giving it a rub with my sleeve.$"

PinestampTown_EventScript_ShowJudge_Text_1:
# 1146 "data/maps/PinestampTown/scripts.pory"
	.string "Still no room for it? I'll hang on to it,\n"
	.string "then. It suits me.$"

PinestampTown_EventScript_ShowJudge_Text_2:
# 1152 "data/maps/PinestampTown/scripts.pory"
	.string "One entry each, I'm afraid! Otherwise\n"
	.string "we'd be here until Sunday. Enjoy the\l"
	.string "lanterns.$"

PinestampTown_EventScript_ShowJudge_Text_3:
# 1156 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, because I'm the oldest and\l"
	.string "nobody dares to argue.\p"
	.string "This time it's for anything home-grown.\n"
	.string "The grander it is, the better its\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_4:
# 1158 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, because I'm the oldest and I\l"
	.string "get to eat it all.\p"
	.string "This time it's for anything home-made.\n"
	.string "The grander it is, the better its\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_5:
# 1160 "data/maps/PinestampTown/scripts.pory"
	.string "Welcome to the Harvest Show! I'm\n"
	.string "judging, and I've brought my own spoon.\p"
	.string "This time it's for jams and pickles. The\n"
	.string "grander they are, the better their\l"
	.string "chances.$"

PinestampTown_EventScript_ShowJudge_Text_6:
# 1162 "data/maps/PinestampTown/scripts.pory"
	.string "Have you got something to enter? We\n"
	.string "keep what's entered, mind. That's how we\l"
	.string "know it's good.$"

PinestampTown_EventScript_ShowJudge_Text_7:
# 1165 "data/maps/PinestampTown/scripts.pory"
	.string "The table's here until midnight.$"

PinestampTown_EventScript_ShowJudge_Text_8:
# 1181 "data/maps/PinestampTown/scripts.pory"
	.string "{STR_VAR_1}! Let me see. Hold it up\n"
	.string "to the light. Mm. Mm-hm.$"

PinestampTown_EventScript_ShowJudge_Text_9:
# 1189 "data/maps/PinestampTown/scripts.pory"
	.string "First prize in the Harvest Show goes to\n"
	.string "{PLAYER}'s {STR_VAR_1}!$"

PinestampTown_EventScript_ShowJudge_Text_10:
# 1193 "data/maps/PinestampTown/scripts.pory"
	.string "Second prize! It would have been first,\n"
	.string "if I hadn't entered my own.$"

PinestampTown_EventScript_ShowJudge_Text_11:
# 1197 "data/maps/PinestampTown/scripts.pory"
	.string "Third prize! There's no shame in it.\n"
	.string "There were four entries.$"

PinestampTown_EventScript_ShowJudge_Text_12:
# 1202 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} won ¥{STR_VAR_2}!$"

PinestampTown_EventScript_ScoopGoldeen_Text_0:
# 1210 "data/maps/PinestampTown/scripts.pory"
	.string "Goldeen scooping! It's ¥300 a go. The\n"
	.string "net's only paper, so it gets weaker\l"
	.string "every time.\p"
	.string "Scoop one, keep three, or be very brave\n"
	.string "and get five, and you take a Goldeen\l"
	.string "home! Tear it, and they all go back.\l"
	.string "Fancy a try?$"

PinestampTown_EventScript_ScoopGoldeen_Text_1:
# 1214 "data/maps/PinestampTown/scripts.pory"
	.string "Oh, you haven't got enough on you.\n"
	.string "They'll still be here later!$"

PinestampTown_EventScript_ScoopGoldeen_Text_2:
# 1221 "data/maps/PinestampTown/scripts.pory"
	.string "Another go?$"

PinestampTown_EventScript_ScoopOnce_Text_0:
# 1231 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} slid the net into the water…$"

PinestampTown_EventScript_ScoopOnce_Text_1:
# 1237 "data/maps/PinestampTown/scripts.pory"
	.string "The net tore! The Goldeen plopped back\n"
	.string "in, and they all look very pleased with\l"
	.string "themselves.$"

PinestampTown_EventScript_ScoopOnce_Text_2:
# 1246 "data/maps/PinestampTown/scripts.pory"
	.string "Got one! In the bowl: {STR_VAR_1}\n"
	.string "Keep going?$"

PinestampTown_EventScript_ScoopOnce_Text_3:
# 1252 "data/maps/PinestampTown/scripts.pory"
	.string "FIVE! I've never seen anybody get five!\n"
	.string "The net's nothing but a hoop!$"

PinestampTown_EventScript_ScoopOnce_Text_4:
# 1255 "data/maps/PinestampTown/scripts.pory"
	.string "Go on, pick one. This one likes you. Look\n"
	.string "after it!$"

PinestampTown_EventScript_ScoopOnce_Text_5:
# 1258 "data/maps/PinestampTown/scripts.pory"
	.string "Very neat! You've got steady hands.\n"
	.string "Here, this is for you.$"

PinestampTown_EventScript_ScoopOnce_Text_6:
# 1262 "data/maps/PinestampTown/scripts.pory"
	.string "Stopping while you're ahead? Very wise.\n"
	.string "Here, have something cold.$"

PinestampTown_EventScript_NoRoomForPrize_Text_0:
# 1271 "data/maps/PinestampTown/scripts.pory"
	.string "Oh, your Bag's full! Never mind. It was a\n"
	.string "lovely bit of scooping.$"

PinestampTown_EventScript_WinGoldeen_Text_0:
# 1281 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER} took the Goldeen home in a\n"
	.string "Poké Ball!$"

PinestampTown_EventScript_WinGoldeen_Text_1:
# 1286 "data/maps/PinestampTown/scripts.pory"
	.string "{PLAYER}'s party is full, so the\n"
	.string "Goldeen was sent to the PC!$"

PinestampTown_EventScript_WinGoldeen_Text_2:
# 1290 "data/maps/PinestampTown/scripts.pory"
	.string "You've nowhere to put it! It's gone back\n"
	.string "in with its friends.$"

PinestampTown_EventScript_Carmine_Text_0:
# 1348 "data/maps/PinestampTown/scripts.pory"
	.string "So, what do you want?$"

PinestampTown_EventScript_Carmine_Text_1:
# 1355 "data/maps/PinestampTown/scripts.pory"
	.string "They make a Pokémon forget all its\n"
	.string "training, so that you can start again.\l"
	.string "¥300, because they take me ages.$"

PinestampTown_EventScript_Carmine_Text_2:
# 1359 "data/maps/PinestampTown/scripts.pory"
	.string "Anything else?$"

PinestampTown_EventScript_Carmine_Text_3:
# 1363 "data/maps/PinestampTown/scripts.pory"
	.string "Go on, then. Off you go. I've got rice to\n"
	.string "hit.$"

PinestampTown_EventScript_CarminesMenu_Text_0:
# 1369 "data/maps/PinestampTown/scripts.pory"
	.string "Swap some rice$"

PinestampTown_EventScript_CarminesMenu_Text_1:
# 1369 "data/maps/PinestampTown/scripts.pory"
	.string "Fresh-Start Mochi$"

PinestampTown_EventScript_CarminesMenu_Text_2:
# 1369 "data/maps/PinestampTown/scripts.pory"
	.string "Nothing today$"

PinestampTown_EventScript_FirstMochi_Text_0:
# 1379 "data/maps/PinestampTown/scripts.pory"
	.string "Don't say anything. This is my second\n"
	.string "mortar.$"

PinestampTown_EventScript_FirstMochi_Text_1:
# 1380 "data/maps/PinestampTown/scripts.pory"
	.string "You bring the rice, and I do the hitting.\n"
	.string "It's four bundles to a mochi, and you\l"
	.string "pick what it's good for.\p"
	.string "Give one to a Pokémon and it'll get a bit\n"
	.string "stronger, like it does from battling.$"

PinestampTown_EventScript_FirstMochi_Text_2:
# 1381 "data/maps/PinestampTown/scripts.pory"
	.string "The first one's free. I need somebody\n"
	.string "to tell me they aren't awful.$"

PinestampTown_EventScript_FirstMochi_Text_3:
# 1382 "data/maps/PinestampTown/scripts.pory"
	.string "Which sort do you want?$"

PinestampTown_EventScript_FirstMochi_Text_4:
# 1387 "data/maps/PinestampTown/scripts.pory"
	.string "You don't want it? Fine. It'll be here\n"
	.string "when you change your mind.$"

PinestampTown_EventScript_FirstMochi_Text_5:
# 1393 "data/maps/PinestampTown/scripts.pory"
	.string "Your Bag's full! Go and sort it out, and\n"
	.string "I'll keep this one for you.$"

PinestampTown_EventScript_FirstMochi_Text_6:
# 1397 "data/maps/PinestampTown/scripts.pory"
	.string "Well? …Don't tell me yet. Let a Pokémon\n"
	.string "try it first.$"

PinestampTown_EventScript_CarmineSaysHello_Text_0:
# 1408 "data/maps/PinestampTown/scripts.pory"
	.string "A whole festival, for vegetables! We've\n"
	.string "got one at home as well, with masks and\l"
	.string "lanterns and far too many people.\p"
	.string "…This one's all right, actually.$"

PinestampTown_EventScript_CarmineSaysHello_Text_1:
# 1412 "data/maps/PinestampTown/scripts.pory"
	.string "That man with the enormous stall\n"
	.string "offered to buy me out. I've only got one\l"
	.string "mortar!\p"
	.string "I told him where he could put it.$"

PinestampTown_EventScript_CarmineSaysHello_Text_2:
# 1422 "data/maps/PinestampTown/scripts.pory"
	.string "There aren't any purple ones today. I\n"
	.string "look every morning.\p"
	.string "…It's a habit. Leave me alone.$"

PinestampTown_EventScript_CarmineSaysHello_Text_3:
# 1423 "data/maps/PinestampTown/scripts.pory"
	.string "Oh, it's you. Good. I was running out of\n"
	.string "people to shout at.$"

PinestampTown_EventScript_CarmineSaysHello_Text_4:
# 1424 "data/maps/PinestampTown/scripts.pory"
	.string "I've only hit my thumb once this\n"
	.string "morning. I'm getting better at this.$"

PinestampTown_EventScript_CarmineSaysHello_Text_5:
# 1425 "data/maps/PinestampTown/scripts.pory"
	.string "You're late! …All right, you aren't. But\n"
	.string "you could have been.$"

PinestampTown_EventScript_CarminesTale_Text_0:
# 1434 "data/maps/PinestampTown/scripts.pory"
	.string "There are three statues up the hill at\n"
	.string "home. Okidogi, Munkidori and\l"
	.string "Fezandipiti. Everybody calls them the\l"
	.string "Loyal Three.\p"
	.string "They saved the whole town, hundreds of\n"
	.string "years ago. They're heroes. There's a\l"
	.string "shrine and everything.$"

PinestampTown_EventScript_CarminesTale_Text_1:
# 1435 "data/maps/PinestampTown/scripts.pory"
	.string "…It's complicated.$"

PinestampTown_EventScript_CarminesTale_Text_2:
# 1437 "data/maps/PinestampTown/scripts.pory"
	.string "There's an old story about a couple who\n"
	.string "found a Pokémon, no bigger than a\l"
	.string "peach, and took it in.\p"
	.string "It loved them so much that it only\n"
	.string "wanted to bring them presents. So they\l"
	.string "asked for more, and it brought them\l"
	.string "more.$"

PinestampTown_EventScript_CarminesTale_Text_3:
# 1438 "data/maps/PinestampTown/scripts.pory"
	.string "Nobody will tell you how it ends. They\n"
	.string "just go quiet and put the kettle on.$"

PinestampTown_EventScript_CarminesTale_Text_4:
# 1440 "data/maps/PinestampTown/scripts.pory"
	.string "Here's some advice, and it's free. Never\n"
	.string "accept mochi from somebody you don't\l"
	.string "know.$"

PinestampTown_EventScript_CarminesTale_Text_5:
# 1441 "data/maps/PinestampTown/scripts.pory"
	.string "Yes, I do know what I'm doing for a\n"
	.string "living! You can watch me make mine.\p"
	.string "But if you ever see a purple one, don't\n"
	.string "eat it. Come and find me.$"

PinestampTown_EventScript_CarminesTale_Text_6:
# 1443 "data/maps/PinestampTown/scripts.pory"
	.string "Everybody in Mossui Town knows the\n"
	.string "same dance. The old people know it, and\l"
	.string "the babies know it.\p"
	.string "And not one of them can remember who\n"
	.string "taught them.$"

PinestampTown_EventScript_CarminesTale_Text_7:
# 1444 "data/maps/PinestampTown/scripts.pory"
	.string "No, I won't show you. Stop asking.$"

PinestampTown_EventScript_CarminesTale_Text_8:
# 1446 "data/maps/PinestampTown/scripts.pory"
	.string "Does your spring always run that clear?\n"
	.string "I mean right at the top, where it comes\l"
	.string "out of the rock.$"

PinestampTown_EventScript_CarminesTale_Text_9:
# 1447 "data/maps/PinestampTown/scripts.pory"
	.string "I'm only asking. But if it ever changes\n"
	.string "colour, or starts to smell sweet, I'd\l"
	.string "want to know.\p"
	.string "…It's the sort of thing tourists like.$"

PinestampTown_EventScript_SwapRice_Text_0:
# 1455 "data/maps/PinestampTown/scripts.pory"
	.string "Rice in store: {STR_VAR_2}\n"
	.string "Mochi left today: {STR_VAR_1}$"

PinestampTown_EventScript_SwapRice_Text_1:
# 1463 "data/maps/PinestampTown/scripts.pory"
	.string "How many do you want?$"

PinestampTown_EventScript_SwapRice_Text_2:
# 1479 "data/maps/PinestampTown/scripts.pory"
	.string "You haven't got room in your Bag for\n"
	.string "those! I'm not making them twice.$"

PinestampTown_EventScript_SwapRice_Text_3:
# 1485 "data/maps/PinestampTown/scripts.pory"
	.string "That's the lot. My arms have stopped\n"
	.string "working. Come back next market.$"

PinestampTown_EventScript_SwapRice_Text_4:
# 1488 "data/maps/PinestampTown/scripts.pory"
	.string "If you want more, grow more. There's a\n"
	.string "terrace up there doing nothing.$"

PinestampTown_EventScript_SwapRice_Text_5:
# 1492 "data/maps/PinestampTown/scripts.pory"
	.string "It's four bundles to a mochi, and you\n"
	.string "haven't got four. I can't pound thin air.\p"
	.string "Rice in your store: {STR_VAR_2}$"

PinestampTown_EventScript_SwapRice_Text_6:
# 1495 "data/maps/PinestampTown/scripts.pory"
	.string "I could have made you more, you know.\n"
	.string "But that store of yours only holds\l"
	.string "{STR_VAR_1} bundles. Build yourself\l"
	.string "a proper barn!$"

PinestampTown_Text_TycoonDefeat::
# 805 "data/maps/PinestampTown/scripts.pory"
	.string "Dear me. That wasn't in the forecast.$"
