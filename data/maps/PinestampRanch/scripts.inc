PinestampRanch_MapScripts::
# 7 "data/maps/PinestampRanch/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampRanch_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 10 "data/maps/PinestampRanch/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampRanch_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

PinestampRanch_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PlaceObjects
	return

PinestampRanch_MapScripts_MAP_SCRIPT_ON_LOAD:
# 11 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_DrawRanch
	return


PinestampRanch_EventScript_OpenRoad::
# 18 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_0
# 19 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_1, MSGBOX_YESNO
# 20 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_OpenRoad_2
# 24 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_3
# 25 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 26 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 27 "data/maps/PinestampRanch/scripts.pory"
	clearflag FLAG_TEMP_15
# 28 "data/maps/PinestampRanch/scripts.pory"
	addobject LOCALID_PINESTAMP_DENG
# 29 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_ROCK_THROW
# 30 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 31 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 32 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 33 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_ROCK_THROW
# 34 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenRoad
# 35 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 36 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 37 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_4
# 38 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_5
# 39 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_6
# 40 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 41 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PADDOCK
# 42 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 43 "data/maps/PinestampRanch/scripts.pory"
	removeobject LOCALID_PINESTAMP_DENG
# 44 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 45 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 46 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 47 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OpenRoad_Text_7
# 48 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 49 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 50 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_8
	return

PinestampRanch_EventScript_OpenRoad_2:
# 21 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_2
	return


PinestampRanch_EventScript_Deng::
# 57 "data/maps/PinestampRanch/scripts.pory"
	lock
# 58 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 59 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 60 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Deng_2
PinestampRanch_EventScript_Deng_1:
# 67 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Lessons
# 68 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 69 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_6
PinestampRanch_EventScript_Deng_4:
# 72 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBreedLesson
# 73 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_12
PinestampRanch_EventScript_Deng_11:
# 76 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckSpareFeed
# 77 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_15
PinestampRanch_EventScript_Deng_14:
# 80 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckCheese
# 81 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_18
PinestampRanch_EventScript_Deng_17:
# 88 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 89 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_TO_DO
	goto_if_eq PinestampRanch_EventScript_Deng_21
# 92 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Tip
PinestampRanch_EventScript_Deng_20:
# 94 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 95 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_3, 0
# 96 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_4, 1
# 97 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 98 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_25
PinestampRanch_EventScript_Deng_24:
# 101 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckHatchery
# 102 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_28
PinestampRanch_EventScript_Deng_27:
# 105 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 106 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Deng_31
PinestampRanch_EventScript_Deng_30:
# 109 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_8, 3
# 110 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_9, MULTI_B_PRESSED
# 111 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 112 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 113 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_Deng_35
# 118 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_Deng_36
# 120 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_Deng_37
# 122 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_Deng_38
# 124 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_Deng_39
# 126 "data/maps/PinestampRanch/scripts.pory"
	case 5, PinestampRanch_EventScript_Deng_40
# 129 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_10
PinestampRanch_EventScript_Deng_33:
# 131 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_2:
# 61 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OfferPaddock
# 62 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Deng_9
	goto PinestampRanch_EventScript_Deng_1

PinestampRanch_EventScript_Deng_5:
# 70 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BringPair
	goto PinestampRanch_EventScript_Deng_4

PinestampRanch_EventScript_Deng_6:
# 69 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_5
	goto PinestampRanch_EventScript_Deng_4

PinestampRanch_EventScript_Deng_9:
# 63 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_12:
# 74 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BreedLesson
	goto PinestampRanch_EventScript_Deng_11

PinestampRanch_EventScript_Deng_15:
# 78 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_0
	goto PinestampRanch_EventScript_Deng_14

PinestampRanch_EventScript_Deng_18:
# 82 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_1
# 83 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 84 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Deng_Text_2
# 85 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 86 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Deng_17

PinestampRanch_EventScript_Deng_21:
# 90 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hint
	goto PinestampRanch_EventScript_Deng_20

PinestampRanch_EventScript_Deng_25:
# 99 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_5, 5
	goto PinestampRanch_EventScript_Deng_24

PinestampRanch_EventScript_Deng_28:
# 103 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_6, 4
	goto PinestampRanch_EventScript_Deng_27

PinestampRanch_EventScript_Deng_31:
# 107 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_7, 2
	goto PinestampRanch_EventScript_Deng_30

PinestampRanch_EventScript_Deng_35:
# 114 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 115 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 116 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_36:
# 119 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyFeed
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_37:
# 121 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Loan
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_38:
# 123 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HowItWorks
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_39:
# 125 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyHatchery
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_40:
# 127 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Order
	goto PinestampRanch_EventScript_Deng_33


PinestampRanch_EventScript_OfferPaddock:
# 137 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_0
# 138 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 139 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_1
# 140 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 141 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_OfferPaddock_Text_2, PinestampRanch_EventScript_OfferPaddock_Text_3, PinestampRanch_EventScript_OfferPaddock_Text_4
# 142 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 143 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_OfferPaddock_3
# 144 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_OfferPaddock_4
# 146 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 147 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 148 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_1:
# 151 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 152 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_7
# 162 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_8, MSGBOX_NO_FIRST
PinestampRanch_EventScript_OfferPaddock_6:
# 164 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_11
# 170 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 171 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_9
# 172 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 173 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 174 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 175 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 176 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 177 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 178 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 179 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 180 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 181 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 182 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyPaddockHere
# 183 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 184 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 185 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 186 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_10
# 187 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 188 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 189 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, TRUE
	return

PinestampRanch_EventScript_OfferPaddock_3:
# 143 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, FALSE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_4:
# 144 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, TRUE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_7:
# 153 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 20000
# 154 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_14
# 160 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_7, MSGBOX_NO_FIRST
	goto PinestampRanch_EventScript_OfferPaddock_6

PinestampRanch_EventScript_OfferPaddock_11:
# 165 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 166 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 167 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_14:
# 155 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 156 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_6
# 157 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return


PinestampRanch_EventScript_Lessons:
# 195 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
PinestampRanch_EventScript_Lessons_2:
# 196 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_DONE
	goto_if_eq PinestampRanch_EventScript_Lessons_3
	return

PinestampRanch_EventScript_Lessons_3:
# 197 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 198 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PADDOCK, PinestampRanch_EventScript_Lessons_7
# 207 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Lessons_8
# 214 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Lessons_9
# 226 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Lessons_10
# 240 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_Lessons_11
# 249 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Lessons_12
PinestampRanch_EventScript_Lessons_5:
# 261 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_NextLesson
# 262 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
	goto PinestampRanch_EventScript_Lessons_2

PinestampRanch_EventScript_Lessons_7:
# 199 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PADDOCK
# 200 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_0
# 201 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_1
# 202 "data/maps/PinestampRanch/scripts.pory"
	setflag FLAG_PINESTAMP_DENG_PHONE
# 203 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 204 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_2
# 205 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 206 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_8:
# 208 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_CARE
# 209 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_3
# 210 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 211 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_4
# 212 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 213 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_9:
# 215 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PHONE
# 216 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_5
# 217 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveWeeksFeed
# 218 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Lessons_13
# 221 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 222 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_7
# 223 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 224 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_10:
# 227 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_WOOL
# 228 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_8
# 229 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveRug
# 230 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 231 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_9
# 232 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 233 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 234 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_10
# 235 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnCushions
# 236 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 237 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_11
# 238 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 239 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_11:
# 241 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_FEED
# 242 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_12
# 243 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnHay
# 244 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 245 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_13
# 246 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 247 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 248 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_14
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_12:
# 250 "data/maps/PinestampRanch/scripts.pory"
	checkitemspace ITEM_EVERSTONE
# 251 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Lessons_17
# 255 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BREED
# 256 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_16
# 257 "data/maps/PinestampRanch/scripts.pory"
	giveitem ITEM_EVERSTONE
# 258 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_17
# 259 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_18
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_13:
# 219 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_6
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_17:
# 252 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_15
	return


PinestampRanch_EventScript_NextLesson:
# 268 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NextQuest
# 269 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 270 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_NextLesson_3
# 271 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_NextLesson_4
# 272 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_NextLesson_5
# 273 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_NextLesson_6
PinestampRanch_EventScript_NextLesson_1:
	return

PinestampRanch_EventScript_NextLesson_3:
# 270 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_CARE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_4:
# 271 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PHONE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_5:
# 272 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_WOOL
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_6:
# 273 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_FEED
	goto PinestampRanch_EventScript_NextLesson_1


PinestampRanch_EventScript_BreedLesson:
# 280 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_0
# 281 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_1
# 282 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_2
# 283 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BREED
	return


PinestampRanch_EventScript_BringPair:
# 288 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_0
# 289 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 290 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 291 "data/maps/PinestampRanch/scripts.pory"
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
# 292 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 293 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BringPairHere
# 294 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 295 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_1
# 296 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_2
	return


PinestampRanch_EventScript_Hint:
# 302 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 303 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Hint_3
# 310 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Hint_4
# 312 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Hint_5
# 314 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Hint_6
# 324 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_7
PinestampRanch_EventScript_Hint_1:
	return

PinestampRanch_EventScript_Hint_3:
# 304 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 305 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Hint_9
# 309 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_1
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_4:
# 311 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_2
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_5:
# 313 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_3
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_6:
# 315 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 316 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_READY
	goto_if_eq PinestampRanch_EventScript_Hint_11
# 318 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_EGG
	goto_if_eq PinestampRanch_EventScript_Hint_12
# 321 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_6
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_9:
# 306 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_0
	return

PinestampRanch_EventScript_Hint_11:
# 317 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_4
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_12:
# 319 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_5
	goto PinestampRanch_EventScript_Hint_1


PinestampRanch_EventScript_Tip:
# 331 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTip
# 332 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 333 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NOBODY, PinestampRanch_EventScript_Tip_3
# 335 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NO_FEED, PinestampRanch_EventScript_Tip_4
# 337 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_HUNGRY, PinestampRanch_EventScript_Tip_5
# 339 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_FULL, PinestampRanch_EventScript_Tip_6
# 341 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_LOW_FEED, PinestampRanch_EventScript_Tip_7
# 343 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_READY, PinestampRanch_EventScript_Tip_8
# 345 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG_READY, PinestampRanch_EventScript_Tip_9
# 347 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG, PinestampRanch_EventScript_Tip_10
# 349 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_BRUSH, PinestampRanch_EventScript_Tip_11
# 352 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_9
PinestampRanch_EventScript_Tip_1:
	return

PinestampRanch_EventScript_Tip_3:
# 334 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_0
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_4:
# 336 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_1
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_5:
# 338 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_2
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_6:
# 340 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_3
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_7:
# 342 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_8:
# 344 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_5
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_9:
# 346 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_6
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_10:
# 348 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_7
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_11:
# 350 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_8
	goto PinestampRanch_EventScript_Tip_1


PinestampRanch_EventScript_HowItWorks:
# 358 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_0
# 359 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_1
# 360 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_2
# 361 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_3
# 362 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 363 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_BREED
	goto_if_ge PinestampRanch_EventScript_HowItWorks_2
PinestampRanch_EventScript_HowItWorks_1:
	return

PinestampRanch_EventScript_HowItWorks_2:
# 364 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_4
# 365 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_5
	goto PinestampRanch_EventScript_HowItWorks_1


PinestampRanch_EventScript_BuyHatchery:
# 371 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 372 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_0, MSGBOX_NO_FIRST
# 373 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_2
# 378 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 12000
# 379 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_5
# 384 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 385 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_3
# 386 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 387 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 388 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 389 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 390 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 391 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 392 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 393 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 394 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 395 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyHatcheryHere
# 396 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 397 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 398 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 399 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyHatchery_Text_4
# 400 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 401 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_BuyHatchery_2:
# 374 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 375 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_1
	return

PinestampRanch_EventScript_BuyHatchery_5:
# 380 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 381 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_2
	return


PinestampRanch_EventScript_Order:
# 408 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 409 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Order_2
# 413 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 414 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 415 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 416 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_1
# 417 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 418 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 419 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenOrderScreen
# 420 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 421 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CHOSE
	goto_if_ne PinestampRanch_EventScript_Order_5
# 425 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 426 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_8
PinestampRanch_EventScript_Order_7:
# 435 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 436 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 437 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 438 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 439 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_5
# 440 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 441 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 442 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Order_11
PinestampRanch_EventScript_Order_10:
# 447 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_16
# 451 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 452 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 453 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_SellToOrderHere
# 454 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 455 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 456 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 457 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 458 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 459 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_19
PinestampRanch_EventScript_Order_18:
	return

PinestampRanch_EventScript_Order_2:
# 410 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_0
	return

PinestampRanch_EventScript_Order_5:
# 422 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_2
	return

PinestampRanch_EventScript_Order_8:
# 427 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_3
# 428 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 429 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 430 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_13
	goto PinestampRanch_EventScript_Order_7

PinestampRanch_EventScript_Order_11:
# 443 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_6
# 444 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 445 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
	goto PinestampRanch_EventScript_Order_10

PinestampRanch_EventScript_Order_13:
# 431 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_4
	return

PinestampRanch_EventScript_Order_16:
# 448 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_7
	return

PinestampRanch_EventScript_Order_19:
# 460 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_8
	goto PinestampRanch_EventScript_Order_18


PinestampRanch_EventScript_AskSend:
# 467 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_AskSend_Text_0, PinestampRanch_EventScript_AskSend_Text_1
	return


PinestampRanch_EventScript_BoardOrder::
# 473 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 474 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BoardOrder_2
# 477 "data/maps/PinestampRanch/scripts.pory"
	addvar VAR_0x8007, 1
# 478 "data/maps/PinestampRanch/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 479 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 480 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 481 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 482 "data/maps/PinestampRanch/scripts.pory"
	hidemonpic
	return

PinestampRanch_EventScript_BoardOrder_2:
	return


PinestampRanch_EventScript_Egg:
# 490 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 491 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 492 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_READY, PinestampRanch_EventScript_Egg_3
# 501 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_EGG, PinestampRanch_EventScript_Egg_4
# 509 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Egg_Text_5
PinestampRanch_EventScript_Egg_1:
	return

PinestampRanch_EventScript_Egg_3:
# 493 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_0
# 494 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 495 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_1, PinestampRanch_EventScript_Egg_Text_2, PinestampRanch_EventScript_Egg_Text_3
# 496 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Egg_6
# 498 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_7
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_4:
# 502 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_4
# 503 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 504 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_3, PinestampRanch_EventScript_Egg_Text_2
# 505 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_10
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_6:
# 497 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_7:
# 499 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_10:
# 506 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1


PinestampRanch_EventScript_Hatch:
# 516 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 517 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 518 "data/maps/PinestampRanch/scripts.pory"
	callnative EggHatchAtRanch
# 519 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 520 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 521 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 522 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hatch_Text_0
	return


PinestampRanch_EventScript_TakeEgg:
# 528 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeEggHere
# 529 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeEgg_2
# 534 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 535 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_TakeEgg_Text_1
# 536 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 537 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_TakeEgg_2:
# 530 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 531 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeEgg_Text_0
	return


PinestampRanch_EventScript_BuyFeed:
# 543 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 544 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 545 "data/maps/PinestampRanch/scripts.pory"
	callnative FarmShop_OpenFeed
# 546 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 547 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_10
	return


PinestampRanch_EventScript_Loan:
# 552 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 553 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 554 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_0, MSGBOX_NO_FIRST
# 555 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_Loan_2
# 565 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_3
PinestampRanch_EventScript_Loan_1:
# 567 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_Loan_2:
# 556 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PayLoanHere
# 557 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_eq PinestampRanch_EventScript_Loan_5
# 562 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_2
	goto PinestampRanch_EventScript_Loan_1

PinestampRanch_EventScript_Loan_5:
# 558 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 559 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 560 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_1
	goto PinestampRanch_EventScript_Loan_1


PinestampRanch_EventScript_DengRings::
# 574 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 575 "data/maps/PinestampRanch/scripts.pory"
	playse SE_POKENAV_CALL
# 576 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 577 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 578 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_FIRST_EGG, PinestampRanch_EventScript_DengRings_3
# 579 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_NO_FEED, PinestampRanch_EventScript_DengRings_4
# 580 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_PAIR_EGG, PinestampRanch_EventScript_DengRings_5
# 581 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_StoreFull
PinestampRanch_EventScript_DengRings_1:
# 583 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 584 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 585 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_DengRings_3:
# 578 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_FirstEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_4:
# 579 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_NoFeed
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_5:
# 580 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_PairEgg
	goto PinestampRanch_EventScript_DengRings_1


PinestampRanch_EventScript_Animal::
# 608 "data/maps/PinestampRanch/scripts.pory"
	lock
# 609 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 610 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetAnimal
# 611 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 612 "data/maps/PinestampRanch/scripts.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 613 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 614 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HUNGRY, PinestampRanch_EventScript_Animal_3
# 615 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_FULL, PinestampRanch_EventScript_Animal_4
# 616 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_READY, PinestampRanch_EventScript_Animal_5
# 617 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_FEED, PinestampRanch_EventScript_Animal_6
# 618 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_BRUSH, PinestampRanch_EventScript_Animal_7
# 619 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HAPPY, PinestampRanch_EventScript_Animal_8
# 620 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_6
PinestampRanch_EventScript_Animal_1:
# 622 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 623 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 624 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 625 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampRanch_EventScript_Animal_11:
# 626 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampRanch_EventScript_Animal_12
# 637 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 638 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Animal_3:
# 614 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_0
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_4:
# 615 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_1
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_5:
# 616 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_2
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_6:
# 617 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_3
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_7:
# 618 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_4
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_8:
# 619 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_5
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_12:
# 627 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 628 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_TAKE
	goto_if_eq PinestampRanch_EventScript_Animal_15
PinestampRanch_EventScript_Animal_14:
# 631 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CareForHere
# 632 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_SayCare
# 633 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 634 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 635 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampRanch_EventScript_Animal_11

PinestampRanch_EventScript_Animal_15:
# 629 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_TakeAnimal
	goto PinestampRanch_EventScript_Animal_14


PinestampRanch_EventScript_SayCare:
# 644 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 645 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_ALREADY, PinestampRanch_EventScript_SayCare_3
# 651 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NO_FEED, PinestampRanch_EventScript_SayCare_4
# 653 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NOTHING, PinestampRanch_EventScript_SayCare_5
# 655 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_STORE_FULL, PinestampRanch_EventScript_SayCare_6
# 658 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_BAG_FULL, PinestampRanch_EventScript_SayCare_7
# 662 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_12
# 665 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_BRUSH
	goto_if_eq PinestampRanch_EventScript_SayCare_13
# 669 "data/maps/PinestampRanch/scripts.pory"
	playse SE_PIN
# 670 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_SayCare_17
# 673 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_9
PinestampRanch_EventScript_SayCare_1:
	return

PinestampRanch_EventScript_SayCare_3:
# 646 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_9
# 649 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_1
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_4:
# 652 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_2
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_5:
# 654 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_3
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_6:
# 656 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 657 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_4
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_7:
# 659 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 660 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_5
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_9:
# 647 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_0
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_12:
# 663 "data/maps/PinestampRanch/scripts.pory"
	playse SE_USE_ITEM
# 664 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_6
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_13:
# 666 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_CHARM
# 667 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_7
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_17:
# 671 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_8
	goto PinestampRanch_EventScript_SayCare_1


PinestampRanch_EventScript_TakeAnimal:
# 682 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTake
# 683 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_2
# 689 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_5
# 692 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_2, MSGBOX_YESNO
PinestampRanch_EventScript_TakeAnimal_4:
# 694 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_9
PinestampRanch_EventScript_TakeAnimal_8:
# 705 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 706 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_2:
# 684 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_0
# 685 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 686 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_5:
# 690 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_1, MSGBOX_YESNO
	goto PinestampRanch_EventScript_TakeAnimal_4

PinestampRanch_EventScript_TakeAnimal_9:
# 695 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 696 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 697 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeHere
# 698 "data/maps/PinestampRanch/scripts.pory"
	removeobject VAR_LAST_TALKED
# 699 "data/maps/PinestampRanch/scripts.pory"
	callnative UpdateFollowingPokemon
# 700 "data/maps/PinestampRanch/scripts.pory"
	playse SE_BALL_OPEN
# 701 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 702 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 703 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_3
	goto PinestampRanch_EventScript_TakeAnimal_8


PinestampRanch_EventScript_OpenHerd:
# 713 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 714 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHerdScreen
# 715 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 716 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenHerd_2
PinestampRanch_EventScript_OpenHerd_1:
	return

PinestampRanch_EventScript_OpenHerd_2:
# 717 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenHerd_1


PinestampRanch_EventScript_OpenPairs:
# 723 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 724 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenPairsScreen
# 725 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 726 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenPairs_2
PinestampRanch_EventScript_OpenPairs_1:
	return

PinestampRanch_EventScript_OpenPairs_2:
# 727 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenPairs_1


PinestampRanch_EventScript_Place::
# 733 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 734 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPlace
# 735 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 736 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BARN, PinestampRanch_EventScript_Place_3
# 740 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIN, PinestampRanch_EventScript_Place_4
# 742 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH, PinestampRanch_EventScript_Place_5
# 744 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY, PinestampRanch_EventScript_Place_6
# 746 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RAIN_BUTT, PinestampRanch_EventScript_Place_7
# 748 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MARKER, PinestampRanch_EventScript_Place_8
# 750 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SHUT_BARN, PinestampRanch_EventScript_Place_9
# 752 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY, PinestampRanch_EventScript_Place_10
# 756 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_NEST, PinestampRanch_EventScript_Place_11
# 758 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY_SIGN, PinestampRanch_EventScript_Place_12
# 760 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN, PinestampRanch_EventScript_Place_13
# 763 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_7
PinestampRanch_EventScript_Place_1:
# 765 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 766 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_3:
# 737 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 738 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_4:
# 741 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_FillBin
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_5:
# 743 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_0
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_6:
# 745 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_1
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_7:
# 747 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_2
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_8:
# 749 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_3
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_9:
# 751 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_4
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_10:
# 753 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenPairs
# 754 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_11:
# 757 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Egg
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_12:
# 759 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_5
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_13:
# 761 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_6
	goto PinestampRanch_EventScript_Place_1


PinestampRanch_EventScript_FillBin:
# 771 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 772 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_2
# 776 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_1, MSGBOX_YESNO
# 777 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_FillBin_5
PinestampRanch_EventScript_FillBin_4:
	return

PinestampRanch_EventScript_FillBin_2:
# 773 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_0
	return

PinestampRanch_EventScript_FillBin_5:
# 778 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_FillBinHere
# 779 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_7
# 782 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 783 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_3
	goto PinestampRanch_EventScript_FillBin_4

PinestampRanch_EventScript_FillBin_7:
# 780 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_2
	goto PinestampRanch_EventScript_FillBin_4


PinestampRanch_EventScript_Sign::
# 790 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 791 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Sign_2
# 794 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_1, MSGBOX_SIGN
PinestampRanch_EventScript_Sign_1:
	end

PinestampRanch_EventScript_Sign_2:
# 792 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_0, MSGBOX_SIGN
	goto PinestampRanch_EventScript_Sign_1


PinestampRanch_EventScript_OpenRoad_Text_0:
# 18 "data/maps/PinestampRanch/scripts.pory"
	.string "You know, I've been thinking about that\n"
	.string "road to the west.\p"
	.string "There's a ranch at the end of it. My\n"
	.string "family kept it for a hundred years,\l"
	.string "until I was the only one left to do it.$"

PinestampRanch_EventScript_OpenRoad_Text_1:
# 19 "data/maps/PinestampRanch/scripts.pory"
	.string "Well, my cousin Deng's just moved back\n"
	.string "to town, and nobody knows more about\l"
	.string "farm Pokémon. All that's missing is\l"
	.string "somebody to do it with.\p"
	.string "So I said I'd ask you. How about it?\n"
	.string "Shall we open it up?$"

PinestampRanch_EventScript_OpenRoad_Text_2:
# 21 "data/maps/PinestampRanch/scripts.pory"
	.string "Have a think. Deng isn't going anywhere,\n"
	.string "and nor are the rocks.$"

PinestampRanch_EventScript_OpenRoad_Text_3:
# 24 "data/maps/PinestampRanch/scripts.pory"
	.string "I hoped you'd say that. DENG!\n"
	.string "{PLAYER} said yes!$"

PinestampRanch_EventScript_OpenRoad_Text_4:
# 37 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Phew! That's the last of the\n"
	.string "rocks. Hello! I'm Deng. You must be\l"
	.string "{PLAYER}.\p"
	.string "Uncle Seng never stops talking about\n"
	.string "you. “Best pak choi in Pinestamp”, he\l"
	.string "says.$"

PinestampRanch_EventScript_OpenRoad_Text_5:
# 38 "data/maps/PinestampRanch/scripts.pory"
	.string "SENG: I only said it the once.$"

PinestampRanch_EventScript_OpenRoad_Text_6:
# 39 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: I'll go on ahead and see if the\n"
	.string "barn's still standing. Come down the\l"
	.string "road when you're ready!$"

PinestampRanch_EventScript_OpenRoad_Text_7:
# 47 "data/maps/PinestampRanch/scripts.pory"
	.string "The road west is open!$"

PinestampRanch_EventScript_OpenRoad_Text_8:
# 50 "data/maps/PinestampRanch/scripts.pory"
	.string "SENG: The animals are Deng's business,\n"
	.string "so you'd better ask Deng about them.\l"
	.string "I'll stick to cabbages.$"

PinestampRanch_EventScript_Deng_Text_0:
# 78 "data/maps/PinestampRanch/scripts.pory"
	.string "Nothing in the bin, nothing in the store,\n"
	.string "and nothing in your purse? We've all\l"
	.string "been there.\p"
	.string "I've put some of my own feed in. Sell\n"
	.string "something before it runs out!$"

PinestampRanch_EventScript_Deng_Text_1:
# 82 "data/maps/PinestampRanch/scripts.pory"
	.string "Now that we've got milk, do you know how\n"
	.string "to make cheese?\p"
	.string "It's two pails to a cheese, and you'll\n"
	.string "want a kitchen. Don't hurry it. That's\l"
	.string "the only trick there is.$"

PinestampRanch_EventScript_Deng_Text_2:
# 84 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make farm\n"
	.string "cheese!$"

PinestampRanch_EventScript_Deng_Text_3:
# 95 "data/maps/PinestampRanch/scripts.pory"
	.string "The herd$"

PinestampRanch_EventScript_Deng_Text_4:
# 96 "data/maps/PinestampRanch/scripts.pory"
	.string "Buy feed$"

PinestampRanch_EventScript_Deng_Text_5:
# 99 "data/maps/PinestampRanch/scripts.pory"
	.string "The order$"

PinestampRanch_EventScript_Deng_Text_6:
# 103 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery$"

PinestampRanch_EventScript_Deng_Text_7:
# 107 "data/maps/PinestampRanch/scripts.pory"
	.string "The loan$"

PinestampRanch_EventScript_Deng_Text_8:
# 109 "data/maps/PinestampRanch/scripts.pory"
	.string "How it works$"

PinestampRanch_EventScript_Deng_Text_9:
# 110 "data/maps/PinestampRanch/scripts.pory"
	.string "Goodbye$"

PinestampRanch_EventScript_Deng_Text_10:
# 129 "data/maps/PinestampRanch/scripts.pory"
	.string "Right, then. Back to work!$"

PinestampRanch_EventScript_OfferPaddock_Text_0:
# 137 "data/maps/PinestampRanch/scripts.pory"
	.string "Would you look at it! The barn's still\n"
	.string "standing. A bit of paint and it'll be as\l"
	.string "good as new.\p"
	.string "What we haven't got is a fence. And\n"
	.string "without a fence, what you've got isn't a\l"
	.string "ranch. It's a view.$"

PinestampRanch_EventScript_OfferPaddock_Text_1:
# 139 "data/maps/PinestampRanch/scripts.pory"
	.string "A paddock for six Pokémon comes to\n"
	.string "¥20,000.\p"
	.string "Or the bank will lend it to us: ¥1,100\n"
	.string "each market day, twenty times over. If\l"
	.string "you're short one week, they'll wait.$"

PinestampRanch_EventScript_OfferPaddock_Text_2:
# 141 "data/maps/PinestampRanch/scripts.pory"
	.string "Pay ¥20,000$"

PinestampRanch_EventScript_OfferPaddock_Text_3:
# 141 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the loan$"

PinestampRanch_EventScript_OfferPaddock_Text_4:
# 141 "data/maps/PinestampRanch/scripts.pory"
	.string "Not yet$"

PinestampRanch_EventScript_OfferPaddock_Text_5:
# 147 "data/maps/PinestampRanch/scripts.pory"
	.string "No rush. I'll get on with the barn. Bring\n"
	.string "some Pokémon to look at next time, will\l"
	.string "you?$"

PinestampRanch_EventScript_OfferPaddock_Text_6:
# 156 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. There's always\n"
	.string "the loan, if you'd like to start today.$"

PinestampRanch_EventScript_OfferPaddock_Text_7:
# 160 "data/maps/PinestampRanch/scripts.pory"
	.string "¥20,000, then, all in one go. Shall we?$"

PinestampRanch_EventScript_OfferPaddock_Text_8:
# 162 "data/maps/PinestampRanch/scripts.pory"
	.string "¥1,100 each market day, twenty times\n"
	.string "over, then. Shall we?$"

PinestampRanch_EventScript_OfferPaddock_Text_9:
# 171 "data/maps/PinestampRanch/scripts.pory"
	.string "Then let's get some posts in the\n"
	.string "ground! Mind your feet.$"

PinestampRanch_EventScript_OfferPaddock_Text_10:
# 186 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER}'s first paddock!$"

PinestampRanch_EventScript_Lessons_Text_0:
# 200 "data/maps/PinestampRanch/scripts.pory"
	.string "A field of your own! And you've got me,\n"
	.string "too. I'll see that everybody gets their\l"
	.string "breakfast, up to six of them, as long as\l"
	.string "there's feed in the bin.$"

PinestampRanch_EventScript_Lessons_Text_1:
# 201 "data/maps/PinestampRanch/scripts.pory"
	.string "Here, take my number. If you're ever far\n"
	.string "away and wondering how they're all\l"
	.string "doing, just call.$"

PinestampRanch_EventScript_Lessons_Text_2:
# 204 "data/maps/PinestampRanch/scripts.pory"
	.string "Deng was added to the Rotom Phone's\n"
	.string "contacts!$"

PinestampRanch_EventScript_Lessons_Text_3:
# 209 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed, and look how they follow\n"
	.string "you about! They've made up their minds.\p"
	.string "Those two are yours now. Look after\n"
	.string "each other!$"

PinestampRanch_EventScript_Lessons_Text_4:
# 211 "data/maps/PinestampRanch/scripts.pory"
	.string "The pair of Wooloo are {PLAYER}'s now!$"

PinestampRanch_EventScript_Lessons_Text_5:
# 216 "data/maps/PinestampRanch/scripts.pory"
	.string "You rang! It's nice to know somebody's\n"
	.string "thinking of us.\p"
	.string "I've had a delivery, by the way. There\n"
	.string "was a bit too much, so I've put it in\l"
	.string "your bin.$"

PinestampRanch_EventScript_Lessons_Text_6:
# 219 "data/maps/PinestampRanch/scripts.pory"
	.string "Or I would have, but the bin's full! You\n"
	.string "hardly need it, do you?$"

PinestampRanch_EventScript_Lessons_Text_7:
# 222 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed put in the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Lessons_Text_8:
# 228 "data/maps/PinestampRanch/scripts.pory"
	.string "You sold it! The florist's been after\n"
	.string "wool like that for years.\p"
	.string "I made something out of the first bit\n"
	.string "we combed. It's for your cottage.$"

PinestampRanch_EventScript_Lessons_Text_9:
# 231 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received a Wool Rug! It's in\n"
	.string "the cottage's furniture catalogue.$"

PinestampRanch_EventScript_Lessons_Text_10:
# 234 "data/maps/PinestampRanch/scripts.pory"
	.string "And if you've wool to spare, stuff a\n"
	.string "cushion with it. Three fleeces each, at\l"
	.string "your work table. They sell for a good bit\l"
	.string "more than the wool does.$"

PinestampRanch_EventScript_Lessons_Text_11:
# 237 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make a wool\n"
	.string "cushion!$"

PinestampRanch_EventScript_Lessons_Text_12:
# 242 "data/maps/PinestampRanch/scripts.pory"
	.string "You made your own feed! That's it.\n"
	.string "That's the whole secret. The farm feeds\l"
	.string "the ranch, and the ranch pays for the\l"
	.string "farm.\p"
	.string "Try this, next time. A few carrots in\n"
	.string "with the wheat, and it goes more than\l"
	.string "twice as far.$"

PinestampRanch_EventScript_Lessons_Text_13:
# 245 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make better\n"
	.string "hay!$"

PinestampRanch_EventScript_Lessons_Text_14:
# 248 "data/maps/PinestampRanch/scripts.pory"
	.string "That's keeping them seen to. There's\n"
	.string "one thing left I'd like to show you,\l"
	.string "though.$"

PinestampRanch_EventScript_Lessons_Text_15:
# 252 "data/maps/PinestampRanch/scripts.pory"
	.string "You've hatched one! I've got something\n"
	.string "for you, but your Bag's full to bursting.\l"
	.string "Make a bit of room and come back, will\l"
	.string "you?$"

PinestampRanch_EventScript_Lessons_Text_16:
# 256 "data/maps/PinestampRanch/scripts.pory"
	.string "Look at that! There wasn't anybody\n"
	.string "there yesterday, and now there is. I\l"
	.string "never get tired of it.$"

PinestampRanch_EventScript_Lessons_Text_17:
# 258 "data/maps/PinestampRanch/scripts.pory"
	.string "Give that to one of a pair to hold, and\n"
	.string "the young one's likely to take after it\l"
	.string "in temper. It keeps the kind, too, if\l"
	.string "they're from far away.$"

PinestampRanch_EventScript_Lessons_Text_18:
# 259 "data/maps/PinestampRanch/scripts.pory"
	.string "People will be asking now, you know. If\n"
	.string "somebody wants a Pokémon like one of\l"
	.string "ours, they'll pin it up on the farm's\l"
	.string "notice board. Come and see me if you've\l"
	.string "got one to send.$"

PinestampRanch_EventScript_BreedLesson_Text_0:
# 280 "data/maps/PinestampRanch/scripts.pory"
	.string "You know what this place could do with?\n"
	.string "Some little ones!\p"
	.string "Tell me which two to put together, and\n"
	.string "I'll make them up a bed in the barn. They\l"
	.string "have to get along, mind. You can't argue\l"
	.string "them into it.$"

PinestampRanch_EventScript_BreedLesson_Text_1:
# 281 "data/maps/PinestampRanch/scripts.pory"
	.string "If they've both had their feed, there\n"
	.string "might be an egg in the morning. It needs\l"
	.string "a day in the straw, and then it's ready.\l"
	.string "I won't let it hatch until you're here to\l"
	.string "see it!$"

PinestampRanch_EventScript_BreedLesson_Text_2:
# 282 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave some room for it, that's all. An\n"
	.string "egg takes up a place, the same as\l"
	.string "anybody else.$"

PinestampRanch_EventScript_BringPair_Text_0:
# 288 "data/maps/PinestampRanch/scripts.pory"
	.string "Wait there a minute. I've got two\n"
	.string "friends for you to meet.$"

PinestampRanch_EventScript_BringPair_Text_1:
# 295 "data/maps/PinestampRanch/scripts.pory"
	.string "There! Two Wooloo. I brought them with\n"
	.string "me. You won't find any in the wild around\l"
	.string "here.\p"
	.string "Give them both some feed and a good\n"
	.string "brush, on the same day, and we'll see\l"
	.string "what they make of you.$"

PinestampRanch_EventScript_BringPair_Text_2:
# 296 "data/maps/PinestampRanch/scripts.pory"
	.string "I've put a bit of feed in the bin to\n"
	.string "start you off.$"

PinestampRanch_EventScript_Hint_Text_0:
# 306 "data/maps/PinestampRanch/scripts.pory"
	.string "I've got two friends for you to meet,\n"
	.string "but there isn't room for them both!\l"
	.string "Take somebody along with you, and then\l"
	.string "come and see me.$"

PinestampRanch_EventScript_Hint_Text_1:
# 309 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed both the Wooloo and brush them, on\n"
	.string "the same day. Just go into the paddock\l"
	.string "and say hello to them.$"

PinestampRanch_EventScript_Hint_Text_2:
# 311 "data/maps/PinestampRanch/scripts.pory"
	.string "Next time you're out of town, give me a\n"
	.string "ring. It's in your Rotom Phone, under\l"
	.string "CALL. I'll tell you how they all are.$"

PinestampRanch_EventScript_Hint_Text_3:
# 313 "data/maps/PinestampRanch/scripts.pory"
	.string "Wool next! When there's a fleece ready,\n"
	.string "collect it, then take it to the florist\l"
	.string "on market day. Wednesdays and\l"
	.string "Saturdays, mind.$"

PinestampRanch_EventScript_Hint_Text_4:
# 317 "data/maps/PinestampRanch/scripts.pory"
	.string "It's rocking about in there! Go on, go\n"
	.string "and see who it is.$"

PinestampRanch_EventScript_Hint_Text_5:
# 319 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg! It's keeping warm in the\n"
	.string "straw. Come back tomorrow, and it'll be\l"
	.string "ready.$"

PinestampRanch_EventScript_Hint_Text_6:
# 321 "data/maps/PinestampRanch/scripts.pory"
	.string "Pick two of them who get along. It's\n"
	.string "under PAIRS, when you look at the herd.\l"
	.string "Then keep them fed, and look in each\l"
	.string "morning.$"

PinestampRanch_EventScript_Hint_Text_7:
# 324 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed's only wheat, you know. If you grow\n"
	.string "some, you can make your own at the work\l"
	.string "table in your cottage.$"

PinestampRanch_EventScript_Tip_Text_0:
# 334 "data/maps/PinestampRanch/scripts.pory"
	.string "It's a bit quiet, isn't it? Leave a\n"
	.string "Pokémon or two here. Anything woolly,\l"
	.string "milky or good at laying eggs!$"

PinestampRanch_EventScript_Tip_Text_1:
# 336 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty! Nobody makes\n"
	.string "anything on an empty stomach.$"

PinestampRanch_EventScript_Tip_Text_2:
# 338 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} didn't get anything to\n"
	.string "eat yesterday. Go and see to that\l"
	.string "first, would you?$"

PinestampRanch_EventScript_Tip_Text_3:
# 340 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more! Go\n"
	.string "and collect it, or it'll go to waste.$"

PinestampRanch_EventScript_Tip_Text_4:
# 342 "data/maps/PinestampRanch/scripts.pory"
	.string "We're nearly out of feed. I'd top the bin\n"
	.string "up if I were you.$"

PinestampRanch_EventScript_Tip_Text_5:
# 344 "data/maps/PinestampRanch/scripts.pory"
	.string "Ready for you to collect:\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_Tip_Text_6:
# 346 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg rocking about in the\n"
	.string "straw! It's ready when you are.$"

PinestampRanch_EventScript_Tip_Text_7:
# 348 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg keeping warm in the\n"
	.string "straw. It should be ready tomorrow.$"

PinestampRanch_EventScript_Tip_Text_8:
# 350 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} hasn't had a brush\n"
	.string "today. The better they know you, the\l"
	.string "more they make!$"

PinestampRanch_EventScript_Tip_Text_9:
# 352 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed and happy, the lot of them.\n"
	.string "You've a gift for this.$"

PinestampRanch_EventScript_HowItWorks_Text_0:
# 358 "data/maps/PinestampRanch/scripts.pory"
	.string "Bring me Pokémon that like farm life.\n"
	.string "Wooloo and Mareep for wool, Miltank and\l"
	.string "Skiddo for milk, Chansey for eggs.\p"
	.string "Combee make Honey, and Lechonk dig up\n"
	.string "mushrooms. Those go straight into your\l"
	.string "Bag.$"

PinestampRanch_EventScript_HowItWorks_Text_1:
# 359 "data/maps/PinestampRanch/scripts.pory"
	.string "Tell me at the barn who's staying and\n"
	.string "who's going. They're still yours, and you\l"
	.string "can take them along whenever you like.\l"
	.string "Nothing about them changes, except\l"
	.string "that they'll know you better.$"

PinestampRanch_EventScript_HowItWorks_Text_2:
# 360 "data/maps/PinestampRanch/scripts.pory"
	.string "Each of them eats one feed a day, out\n"
	.string "of the bin. I'll feed six for you. Brush\l"
	.string "them when you can!\p"
	.string "A hungry one doesn't make anything, and\n"
	.string "sulks a bit. But it won't run off.$"

PinestampRanch_EventScript_HowItWorks_Text_3:
# 361 "data/maps/PinestampRanch/scripts.pory"
	.string "The stars are how good they are at it.\n"
	.string "They're born with some of that, and the\l"
	.string "rest is how well they know you.\p"
	.string "A Lillipup or a Growlithe is worth\n"
	.string "having, too. With one of those about,\l"
	.string "you can collect from everybody at once.$"

PinestampRanch_EventScript_HowItWorks_Text_4:
# 364 "data/maps/PinestampRanch/scripts.pory"
	.string "As for eggs, it's just like a day care. A\n"
	.string "pair that get along might have one each\l"
	.string "morning, if they've both eaten and\l"
	.string "there's room for it.\p"
	.string "What's in it takes after the two of\n"
	.string "them. Ditto's no use for wool, but it\l"
	.string "gets along with nearly anybody.$"

PinestampRanch_EventScript_HowItWorks_Text_5:
# 365 "data/maps/PinestampRanch/scripts.pory"
	.string "It takes a day, and then it waits for\n"
	.string "you. The little one starts work two days\l"
	.string "after that. Or take the egg with you,\l"
	.string "and walk it yourself.$"

PinestampRanch_EventScript_BuyHatchery_Text_0:
# 372 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery? There's a spot west of the\n"
	.string "barn, by the trees. With a shed of its\l"
	.string "own, we could look after two pairs at\l"
	.string "once.\p"
	.string "It comes to ¥12,000. Shall I start?$"

PinestampRanch_EventScript_BuyHatchery_Text_1:
# 375 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. One pair's plenty to be\n"
	.string "going on with.$"

PinestampRanch_EventScript_BuyHatchery_Text_2:
# 381 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. It'll keep!$"

PinestampRanch_EventScript_BuyHatchery_Text_3:
# 385 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! I've got the planks already. I\n"
	.string "was hoping you'd say that.$"

PinestampRanch_EventScript_BuyHatchery_Text_4:
# 399 "data/maps/PinestampRanch/scripts.pory"
	.string "The hatchery's built! There's room for\n"
	.string "two pairs now.$"

PinestampRanch_EventScript_Order_Text_0:
# 410 "data/maps/PinestampRanch/scripts.pory"
	.string "Nobody's asking for anybody just now.$"

PinestampRanch_EventScript_Order_Text_1:
# 416 "data/maps/PinestampRanch/scripts.pory"
	.string "Have we got one like that? You show me\n"
	.string "which.$"

PinestampRanch_EventScript_Order_Text_2:
# 422 "data/maps/PinestampRanch/scripts.pory"
	.string "No hurry! It'll stay up on the board\n"
	.string "until they find somebody else.$"

PinestampRanch_EventScript_Order_Text_3:
# 427 "data/maps/PinestampRanch/scripts.pory"
	.string "Hang on! {STR_VAR_1} is shiny! You\n"
	.string "might never see another. Really send\l"
	.string "it?$"

PinestampRanch_EventScript_Order_Text_4:
# 431 "data/maps/PinestampRanch/scripts.pory"
	.string "Phew. I'd have cried.$"

PinestampRanch_EventScript_Order_Text_5:
# 439 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1}, for {STR_VAR_3}?\n"
	.string "They'll pay ¥{STR_VAR_2}.$"

PinestampRanch_EventScript_Order_Text_6:
# 443 "data/maps/PinestampRanch/scripts.pory"
	.string "You won't get {STR_VAR_1} back, you\n"
	.string "know. Are you quite sure?$"

PinestampRanch_EventScript_Order_Text_7:
# 448 "data/maps/PinestampRanch/scripts.pory"
	.string "I don't blame you. {STR_VAR_1} can\n"
	.string "stay right here.$"

PinestampRanch_EventScript_Order_Text_8:
# 460 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went off without a\n"
	.string "backward glance. It's going to be spoilt\l"
	.string "rotten.\p"
	.string "And here's what they paid:\n"
	.string "¥{STR_VAR_2}!$"

PinestampRanch_EventScript_AskSend_Text_0:
# 467 "data/maps/PinestampRanch/scripts.pory"
	.string "Yes$"

PinestampRanch_EventScript_AskSend_Text_1:
# 467 "data/maps/PinestampRanch/scripts.pory"
	.string "No$"

PinestampRanch_EventScript_Egg_Text_0:
# 493 "data/maps/PinestampRanch/scripts.pory"
	.string "The egg's rocking about!\n"
	.string "It looks ready to hatch.$"

PinestampRanch_EventScript_Egg_Text_1:
# 495 "data/maps/PinestampRanch/scripts.pory"
	.string "Watch it hatch$"

PinestampRanch_EventScript_Egg_Text_2:
# 495 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the egg$"

PinestampRanch_EventScript_Egg_Text_3:
# 495 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave it$"

PinestampRanch_EventScript_Egg_Text_4:
# 502 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg, snug in the straw.\n"
	.string "It should hatch tomorrow.$"

PinestampRanch_EventScript_Egg_Text_5:
# 509 "data/maps/PinestampRanch/scripts.pory"
	.string "Clean straw, with a hollow in the middle.\n"
	.string "All it needs is an egg.$"

PinestampRanch_EventScript_Hatch_Text_0:
# 522 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has joined the herd! It\n"
	.string "can start work in two days' time.$"

PinestampRanch_EventScript_TakeEgg_Text_0:
# 531 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for an\n"
	.string "egg.$"

PinestampRanch_EventScript_TakeEgg_Text_1:
# 535 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} took the egg.\n"
	.string "It's lovely and warm.$"

PinestampRanch_EventScript_Loan_Text_0:
# 554 "data/maps/PinestampRanch/scripts.pory"
	.string "Payments left: {STR_VAR_1}. One\n"
	.string "goes out of your purse each market day.\p"
	.string "Pay the rest off now, for\n"
	.string "¥{STR_VAR_2}?$"

PinestampRanch_EventScript_Loan_Text_1:
# 560 "data/maps/PinestampRanch/scripts.pory"
	.string "That's that! Every post in that fence\n"
	.string "is yours.$"

PinestampRanch_EventScript_Loan_Text_2:
# 562 "data/maps/PinestampRanch/scripts.pory"
	.string "Not quite enough. Never mind! A bit at a\n"
	.string "time does it.$"

PinestampRanch_EventScript_Loan_Text_3:
# 565 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. A bit at a time does it.$"

PinestampRanch_EventScript_Animal_Text_0:
# 614 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} gives you a long, hungry\n"
	.string "look.$"

PinestampRanch_EventScript_Animal_Text_1:
# 615 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more!\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_2:
# 616 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks proud of itself.\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_3:
# 617 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} sniffs at your pockets.\n"
	.string "It'd like something to eat.$"

PinestampRanch_EventScript_Animal_Text_4:
# 618 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} leans against you. It'd\n"
	.string "love a good brush.$"

PinestampRanch_EventScript_Animal_Text_5:
# 619 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is delighted to see you!$"

PinestampRanch_EventScript_Animal_Text_6:
# 620 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks quite at home\n"
	.string "here.$"

PinestampRanch_EventScript_SayCare_Text_0:
# 647 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has already eaten\n"
	.string "today. It doesn't want any more.$"

PinestampRanch_EventScript_SayCare_Text_1:
# 649 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is already as smooth as\n"
	.string "it's going to get today.$"

PinestampRanch_EventScript_SayCare_Text_2:
# 652 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty. Deng sells feed,\n"
	.string "or you can make your own from wheat.$"

PinestampRanch_EventScript_SayCare_Text_3:
# 654 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing to collect just now.$"

PinestampRanch_EventScript_SayCare_Text_4:
# 657 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the farm store.\n"
	.string "It'll have to wait.$"

PinestampRanch_EventScript_SayCare_Text_5:
# 660 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the Bag. It'll\n"
	.string "have to wait.$"

PinestampRanch_EventScript_SayCare_Text_6:
# 664 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} ate every last bit!$"

PinestampRanch_EventScript_SayCare_Text_7:
# 667 "data/maps/PinestampRanch/scripts.pory"
	.string "You gave {STR_VAR_1} a good brush.\n"
	.string "It wriggled with joy!$"

PinestampRanch_EventScript_SayCare_Text_8:
# 671 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}!$"

PinestampRanch_EventScript_SayCare_Text_9:
# 673 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}. There\n"
	.string "wasn't room for the rest.$"

PinestampRanch_EventScript_TakeAnimal_Text_0:
# 684 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_TakeAnimal_Text_1:
# 690 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along? You'll\n"
	.string "collect what it's made first, and\l"
	.string "anything that doesn't fit will be left\l"
	.string "behind.$"

PinestampRanch_EventScript_TakeAnimal_Text_2:
# 692 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along with you?$"

PinestampRanch_EventScript_TakeAnimal_Text_3:
# 703 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} joined your party!$"

PinestampRanch_EventScript_Place_Text_0:
# 743 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and a few bits of hay\n"
	.string "floating in it.$"

PinestampRanch_EventScript_Place_Text_1:
# 745 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay to nibble at between\n"
	.string "meals. Somebody's been using it as a\l"
	.string "pillow.$"

PinestampRanch_EventScript_Place_Text_2:
# 747 "data/maps/PinestampRanch/scripts.pory"
	.string "A rain butt. It's nearly full. This is\n"
	.string "Pinestamp, after all.$"

PinestampRanch_EventScript_Place_Text_3:
# 749 "data/maps/PinestampRanch/scripts.pory"
	.string "A stake with a bit of string on it.\n"
	.string "“Paddock goes here! Deng”$"

PinestampRanch_EventScript_Place_Text_4:
# 751 "data/maps/PinestampRanch/scripts.pory"
	.string "A big old barn. You can hear Deng's\n"
	.string "broom has been busy, but there's nobody\l"
	.string "living here yet.$"

PinestampRanch_EventScript_Place_Text_5:
# 759 "data/maps/PinestampRanch/scripts.pory"
	.string "“Hatchery. Quiet, please!”\n"
	.string "There's a little egg painted on it.$"

PinestampRanch_EventScript_Place_Text_6:
# 761 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut the gate!”\n"
	.string "There isn't a gate.$"

PinestampRanch_EventScript_Place_Text_7:
# 763 "data/maps/PinestampRanch/scripts.pory"
	.string "A bale of hay, taller than you are.$"

PinestampRanch_EventScript_FillBin_Text_0:
# 773 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "There's none in the farm store to fill it\n"
	.string "up with. Deng sells it, or you can make it\l"
	.string "from wheat.$"

PinestampRanch_EventScript_FillBin_Text_1:
# 776 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "Fill it up from the farm store? There's\n"
	.string "{STR_VAR_2} in there.$"

PinestampRanch_EventScript_FillBin_Text_2:
# 780 "data/maps/PinestampRanch/scripts.pory"
	.string "The bin's already full to the brim.$"

PinestampRanch_EventScript_FillBin_Text_3:
# 783 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed added to the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Sign_Text_0:
# 792 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "Somebody's just wiped the moss off.$"

PinestampRanch_EventScript_Sign_Text_1:
# 794 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "“{PLAYER} and Deng”$"

PinestampRanch_Text_FirstEgg::
# 589 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! It's Deng, at\n"
	.string "the ranch. We've got an egg! Our\l"
	.string "very first one!\p"
	.string "It's still warm. Come and see!\n"
	.string "Well, when you're passing.$"

PinestampRanch_Text_PairEgg::
# 593 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! There's an\n"
	.string "egg! Not one of Chansey's. This\l"
	.string "one's got somebody in it!\p"
	.string "Give it a day in the straw. I'll\n"
	.string "make it wait until you're here to\l"
	.string "see it hatch.$"

PinestampRanch_Text_NoFeed::
# 597 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. The feed bin's empty!\p"
	.string "They'll be all right, but\n"
	.string "nobody's going to make anything\l"
	.string "until there's something in it.\l"
	.string "Could you see to it?$"

PinestampRanch_Text_StoreFull::
# 601 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng. The\n"
	.string "farm store's full of\l"
	.string "{STR_VAR_1}! There isn't\l"
	.string "room for any more.\p"
	.string "You'd better sell some before\n"
	.string "you pick or collect anything\l"
	.string "else.$"
