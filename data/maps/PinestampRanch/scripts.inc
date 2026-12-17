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
	callnative Ranch_CheckLesson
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
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 102 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 103 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_28
PinestampRanch_EventScript_Deng_27:
# 106 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 107 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Deng_31
PinestampRanch_EventScript_Deng_30:
# 110 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_8, 3
# 111 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_9, MULTI_B_PRESSED
# 112 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 113 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 114 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_Deng_35
# 119 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_Deng_36
# 121 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_Deng_37
# 123 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_Deng_38
# 125 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_Deng_39
# 127 "data/maps/PinestampRanch/scripts.pory"
	case 5, PinestampRanch_EventScript_Deng_40
# 130 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_10
PinestampRanch_EventScript_Deng_33:
# 132 "data/maps/PinestampRanch/scripts.pory"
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
# 104 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_6, 4
	goto PinestampRanch_EventScript_Deng_27

PinestampRanch_EventScript_Deng_31:
# 108 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_7, 2
	goto PinestampRanch_EventScript_Deng_30

PinestampRanch_EventScript_Deng_35:
# 115 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 116 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 117 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_36:
# 120 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyFeed
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_37:
# 122 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Loan
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_38:
# 124 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HowItWorks
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_39:
# 126 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyHatchery
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_40:
# 128 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Order
	goto PinestampRanch_EventScript_Deng_33


PinestampRanch_EventScript_OfferPaddock:
# 138 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_0
# 139 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 140 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_1
# 141 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 142 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_OfferPaddock_Text_2, PinestampRanch_EventScript_OfferPaddock_Text_3, PinestampRanch_EventScript_OfferPaddock_Text_4
# 143 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 144 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_OfferPaddock_3
# 145 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_OfferPaddock_4
# 147 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 148 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 149 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_1:
# 152 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 153 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_7
PinestampRanch_EventScript_OfferPaddock_6:
# 162 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 163 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_7
# 164 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 165 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 166 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 167 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 168 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 169 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 170 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 171 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 172 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 173 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 174 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyPaddockHere
# 175 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 176 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 177 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 178 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_8
# 179 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 180 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 181 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, TRUE
	return

PinestampRanch_EventScript_OfferPaddock_3:
# 144 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, FALSE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_4:
# 145 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, TRUE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_7:
# 154 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 20000
# 155 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_9
	goto PinestampRanch_EventScript_OfferPaddock_6

PinestampRanch_EventScript_OfferPaddock_9:
# 156 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 157 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_6
# 158 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return


PinestampRanch_EventScript_Lessons:
# 187 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
PinestampRanch_EventScript_Lessons_2:
# 188 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_DONE
	goto_if_eq PinestampRanch_EventScript_Lessons_3
	return

PinestampRanch_EventScript_Lessons_3:
# 189 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 190 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PADDOCK, PinestampRanch_EventScript_Lessons_7
# 199 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Lessons_8
# 206 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Lessons_9
# 218 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Lessons_10
# 232 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_Lessons_11
# 241 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Lessons_12
PinestampRanch_EventScript_Lessons_5:
# 253 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_NextLesson
# 254 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
	goto PinestampRanch_EventScript_Lessons_2

PinestampRanch_EventScript_Lessons_7:
# 191 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PADDOCK
# 192 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_0
# 193 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_1
# 194 "data/maps/PinestampRanch/scripts.pory"
	setflag FLAG_PINESTAMP_DENG_PHONE
# 195 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 196 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_2
# 197 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 198 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_8:
# 200 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_CARE
# 201 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_3
# 202 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 203 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_4
# 204 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 205 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_9:
# 207 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PHONE
# 208 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_5
# 209 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveWeeksFeed
# 210 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Lessons_13
# 213 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 214 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_7
# 215 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 216 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_10:
# 219 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_WOOL
# 220 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_8
# 221 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveRug
# 222 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 223 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_9
# 224 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 225 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 226 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_10
# 227 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnCushions
# 228 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 229 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_11
# 230 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 231 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_11:
# 233 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_FEED
# 234 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_12
# 235 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnHay
# 236 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 237 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_13
# 238 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 239 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 240 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_14
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_12:
# 242 "data/maps/PinestampRanch/scripts.pory"
	checkitemspace ITEM_EVERSTONE
# 243 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Lessons_17
# 247 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BREED
# 248 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_16
# 249 "data/maps/PinestampRanch/scripts.pory"
	giveitem ITEM_EVERSTONE
# 250 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_17
# 251 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_18
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_13:
# 211 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_6
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_17:
# 244 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_15
	return


PinestampRanch_EventScript_NextLesson:
# 260 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NextQuest
# 261 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 262 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_NextLesson_3
# 263 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_NextLesson_4
# 264 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_NextLesson_5
# 265 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_NextLesson_6
PinestampRanch_EventScript_NextLesson_1:
	return

PinestampRanch_EventScript_NextLesson_3:
# 262 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_CARE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_4:
# 263 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PHONE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_5:
# 264 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_WOOL
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_6:
# 265 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_FEED
	goto PinestampRanch_EventScript_NextLesson_1


PinestampRanch_EventScript_BreedLesson:
# 272 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_0
# 273 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_1
# 274 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_2
# 275 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BREED
	return


PinestampRanch_EventScript_BringPair:
# 280 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_0
# 281 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 282 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 283 "data/maps/PinestampRanch/scripts.pory"
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
# 284 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 285 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BringPairHere
# 286 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 287 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_1
# 288 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_2
	return


PinestampRanch_EventScript_Hint:
# 294 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 295 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Hint_3
# 302 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Hint_4
# 304 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Hint_5
# 306 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Hint_6
# 316 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_7
PinestampRanch_EventScript_Hint_1:
	return

PinestampRanch_EventScript_Hint_3:
# 296 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 297 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Hint_9
# 301 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_1
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_4:
# 303 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_2
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_5:
# 305 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_3
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_6:
# 307 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 308 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_READY
	goto_if_eq PinestampRanch_EventScript_Hint_11
# 310 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_EGG
	goto_if_eq PinestampRanch_EventScript_Hint_12
# 313 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_6
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_9:
# 298 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_0
	return

PinestampRanch_EventScript_Hint_11:
# 309 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_4
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_12:
# 311 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_5
	goto PinestampRanch_EventScript_Hint_1


PinestampRanch_EventScript_Tip:
# 323 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTip
# 324 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 325 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NOBODY, PinestampRanch_EventScript_Tip_3
# 327 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NO_FEED, PinestampRanch_EventScript_Tip_4
# 329 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_HUNGRY, PinestampRanch_EventScript_Tip_5
# 331 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_FULL, PinestampRanch_EventScript_Tip_6
# 333 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_LOW_FEED, PinestampRanch_EventScript_Tip_7
# 335 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_READY, PinestampRanch_EventScript_Tip_8
# 337 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG_READY, PinestampRanch_EventScript_Tip_9
# 339 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG, PinestampRanch_EventScript_Tip_10
# 341 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_BRUSH, PinestampRanch_EventScript_Tip_11
# 344 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_9
PinestampRanch_EventScript_Tip_1:
	return

PinestampRanch_EventScript_Tip_3:
# 326 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_0
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_4:
# 328 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_1
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_5:
# 330 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_2
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_6:
# 332 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_3
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_7:
# 334 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_8:
# 336 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_5
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_9:
# 338 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_6
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_10:
# 340 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_7
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_11:
# 342 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_8
	goto PinestampRanch_EventScript_Tip_1


PinestampRanch_EventScript_HowItWorks:
# 350 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_0
# 351 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_1
# 352 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_2
# 353 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_3
# 354 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 355 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_BREED
	goto_if_ge PinestampRanch_EventScript_HowItWorks_2
PinestampRanch_EventScript_HowItWorks_1:
	return

PinestampRanch_EventScript_HowItWorks_2:
# 356 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_4
# 357 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_5
	goto PinestampRanch_EventScript_HowItWorks_1


PinestampRanch_EventScript_BuyHatchery:
# 363 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 364 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_0, MSGBOX_YESNO
# 365 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_2
# 370 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 12000
# 371 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_5
# 376 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 377 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_3
# 378 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 379 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 380 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 381 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 382 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 383 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 384 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 385 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 386 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 387 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 388 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 389 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 390 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 391 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 392 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyHatchery_Text_4
# 393 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 394 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_BuyHatchery_2:
# 366 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 367 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_1
	return

PinestampRanch_EventScript_BuyHatchery_5:
# 372 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 373 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_2
	return


PinestampRanch_EventScript_Order:
# 401 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 402 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Order_2
# 406 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 407 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 408 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 409 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_1
# 410 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 411 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 412 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenOrderScreen
# 413 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 414 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CHOSE
	goto_if_ne PinestampRanch_EventScript_Order_5
# 418 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 419 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_8
PinestampRanch_EventScript_Order_7:
# 428 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 429 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 430 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 431 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 432 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_5
# 433 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 434 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 435 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Order_11
PinestampRanch_EventScript_Order_10:
# 440 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_16
# 444 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 445 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 446 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_SellToOrderHere
# 447 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 448 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 449 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 450 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 451 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 452 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_19
PinestampRanch_EventScript_Order_18:
	return

PinestampRanch_EventScript_Order_2:
# 403 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_0
	return

PinestampRanch_EventScript_Order_5:
# 415 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_2
	return

PinestampRanch_EventScript_Order_8:
# 420 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_3
# 421 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 422 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 423 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_13
	goto PinestampRanch_EventScript_Order_7

PinestampRanch_EventScript_Order_11:
# 436 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_6
# 437 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 438 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
	goto PinestampRanch_EventScript_Order_10

PinestampRanch_EventScript_Order_13:
# 424 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_4
	return

PinestampRanch_EventScript_Order_16:
# 441 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_7
	return

PinestampRanch_EventScript_Order_19:
# 453 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_8
	goto PinestampRanch_EventScript_Order_18


PinestampRanch_EventScript_AskSend:
# 460 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_AskSend_Text_0, PinestampRanch_EventScript_AskSend_Text_1
	return


PinestampRanch_EventScript_BoardOrder::
# 466 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 467 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BoardOrder_2
# 470 "data/maps/PinestampRanch/scripts.pory"
	addvar VAR_0x8007, 1
# 471 "data/maps/PinestampRanch/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 472 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 473 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 474 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 475 "data/maps/PinestampRanch/scripts.pory"
	hidemonpic
	return

PinestampRanch_EventScript_BoardOrder_2:
	return


PinestampRanch_EventScript_Egg:
# 483 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 484 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 485 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_READY, PinestampRanch_EventScript_Egg_3
# 494 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_EGG, PinestampRanch_EventScript_Egg_4
# 502 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Egg_Text_5
PinestampRanch_EventScript_Egg_1:
	return

PinestampRanch_EventScript_Egg_3:
# 486 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_0
# 487 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 488 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_1, PinestampRanch_EventScript_Egg_Text_2, PinestampRanch_EventScript_Egg_Text_3
# 489 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Egg_6
# 491 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_7
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_4:
# 495 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_4
# 496 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 497 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_3, PinestampRanch_EventScript_Egg_Text_2
# 498 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_10
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_6:
# 490 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_7:
# 492 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_10:
# 499 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1


PinestampRanch_EventScript_Hatch:
# 509 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 510 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 511 "data/maps/PinestampRanch/scripts.pory"
	callnative EggHatchAtRanch
# 512 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 513 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 514 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 515 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hatch_Text_0
	return


PinestampRanch_EventScript_TakeEgg:
# 521 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeEggHere
# 522 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeEgg_2
# 527 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 528 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_TakeEgg_Text_1
# 529 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 530 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_TakeEgg_2:
# 523 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 524 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeEgg_Text_0
	return


PinestampRanch_EventScript_BuyFeed:
# 535 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 536 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 537 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyFeed_Text_0
# 538 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 539 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushFeedAmounts
# 540 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 541 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampRanch_EventScript_BuyFeed_2
# 546 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyFeedHere
# 547 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_NO_MONEY
	goto_if_eq PinestampRanch_EventScript_BuyFeed_5
# 552 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 553 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 554 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_3
# 555 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_BuyFeed_2:
# 542 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 543 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_1
	return

PinestampRanch_EventScript_BuyFeed_5:
# 548 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 549 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_2
	return


PinestampRanch_EventScript_Loan:
# 560 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 561 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 562 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_0, MSGBOX_YESNO
# 563 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_Loan_2
# 573 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_3
PinestampRanch_EventScript_Loan_1:
# 575 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_Loan_2:
# 564 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PayLoanHere
# 565 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_eq PinestampRanch_EventScript_Loan_5
# 570 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_2
	goto PinestampRanch_EventScript_Loan_1

PinestampRanch_EventScript_Loan_5:
# 566 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 567 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 568 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_1
	goto PinestampRanch_EventScript_Loan_1


PinestampRanch_EventScript_DengRings::
# 582 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 583 "data/maps/PinestampRanch/scripts.pory"
	playse SE_POKENAV_CALL
# 584 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 585 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 586 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_FIRST_EGG, PinestampRanch_EventScript_DengRings_3
# 587 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_NO_FEED, PinestampRanch_EventScript_DengRings_4
# 588 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_PAIR_EGG, PinestampRanch_EventScript_DengRings_5
# 589 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_StoreFull
PinestampRanch_EventScript_DengRings_1:
# 591 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 592 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 593 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_DengRings_3:
# 586 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_FirstEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_4:
# 587 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_NoFeed
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_5:
# 588 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_PairEgg
	goto PinestampRanch_EventScript_DengRings_1


PinestampRanch_EventScript_Animal::
# 616 "data/maps/PinestampRanch/scripts.pory"
	lock
# 617 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 618 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetAnimal
# 619 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 620 "data/maps/PinestampRanch/scripts.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 621 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 622 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HUNGRY, PinestampRanch_EventScript_Animal_3
# 623 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_FULL, PinestampRanch_EventScript_Animal_4
# 624 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_READY, PinestampRanch_EventScript_Animal_5
# 625 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_FEED, PinestampRanch_EventScript_Animal_6
# 626 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_BRUSH, PinestampRanch_EventScript_Animal_7
# 627 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HAPPY, PinestampRanch_EventScript_Animal_8
# 628 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_6
PinestampRanch_EventScript_Animal_1:
# 630 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 631 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 632 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 633 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampRanch_EventScript_Animal_11:
# 634 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampRanch_EventScript_Animal_12
# 645 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 646 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Animal_3:
# 622 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_0
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_4:
# 623 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_1
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_5:
# 624 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_2
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_6:
# 625 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_3
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_7:
# 626 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_4
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_8:
# 627 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_5
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_12:
# 635 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 636 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_TAKE
	goto_if_eq PinestampRanch_EventScript_Animal_15
PinestampRanch_EventScript_Animal_14:
# 639 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CareForHere
# 640 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_SayCare
# 641 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 642 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 643 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampRanch_EventScript_Animal_11

PinestampRanch_EventScript_Animal_15:
# 637 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_TakeAnimal
	goto PinestampRanch_EventScript_Animal_14


PinestampRanch_EventScript_SayCare:
# 652 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 653 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_ALREADY, PinestampRanch_EventScript_SayCare_3
# 659 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NO_FEED, PinestampRanch_EventScript_SayCare_4
# 661 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NOTHING, PinestampRanch_EventScript_SayCare_5
# 663 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_STORE_FULL, PinestampRanch_EventScript_SayCare_6
# 666 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_BAG_FULL, PinestampRanch_EventScript_SayCare_7
# 670 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_12
# 673 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_BRUSH
	goto_if_eq PinestampRanch_EventScript_SayCare_13
# 677 "data/maps/PinestampRanch/scripts.pory"
	playse SE_PIN
# 678 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_SayCare_17
# 681 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_9
PinestampRanch_EventScript_SayCare_1:
	return

PinestampRanch_EventScript_SayCare_3:
# 654 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_9
# 657 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_1
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_4:
# 660 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_2
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_5:
# 662 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_3
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_6:
# 664 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 665 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_4
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_7:
# 667 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 668 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_5
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_9:
# 655 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_0
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_12:
# 671 "data/maps/PinestampRanch/scripts.pory"
	playse SE_USE_ITEM
# 672 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_6
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_13:
# 674 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_CHARM
# 675 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_7
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_17:
# 679 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_8
	goto PinestampRanch_EventScript_SayCare_1


PinestampRanch_EventScript_TakeAnimal:
# 690 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTake
# 691 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_2
# 697 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_5
# 700 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_2, MSGBOX_YESNO
PinestampRanch_EventScript_TakeAnimal_4:
# 702 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_9
PinestampRanch_EventScript_TakeAnimal_8:
# 713 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 714 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_2:
# 692 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_0
# 693 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 694 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_5:
# 698 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_1, MSGBOX_YESNO
	goto PinestampRanch_EventScript_TakeAnimal_4

PinestampRanch_EventScript_TakeAnimal_9:
# 703 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 704 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 705 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeHere
# 706 "data/maps/PinestampRanch/scripts.pory"
	removeobject VAR_LAST_TALKED
# 707 "data/maps/PinestampRanch/scripts.pory"
	callnative UpdateFollowingPokemon
# 708 "data/maps/PinestampRanch/scripts.pory"
	playse SE_BALL_OPEN
# 709 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 710 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 711 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_3
	goto PinestampRanch_EventScript_TakeAnimal_8


PinestampRanch_EventScript_OpenHerd:
# 721 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 722 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHerdScreen
# 723 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 724 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenHerd_2
PinestampRanch_EventScript_OpenHerd_1:
	return

PinestampRanch_EventScript_OpenHerd_2:
# 725 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenHerd_1


PinestampRanch_EventScript_OpenPairs:
# 731 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 732 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenPairsScreen
# 733 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 734 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenPairs_2
PinestampRanch_EventScript_OpenPairs_1:
	return

PinestampRanch_EventScript_OpenPairs_2:
# 735 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenPairs_1


PinestampRanch_EventScript_Place::
# 741 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 742 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPlace
# 743 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 744 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BARN, PinestampRanch_EventScript_Place_3
# 748 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIN, PinestampRanch_EventScript_Place_4
# 750 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH, PinestampRanch_EventScript_Place_5
# 752 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY, PinestampRanch_EventScript_Place_6
# 754 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RAIN_BUTT, PinestampRanch_EventScript_Place_7
# 756 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MARKER, PinestampRanch_EventScript_Place_8
# 758 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SHUT_BARN, PinestampRanch_EventScript_Place_9
# 760 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY, PinestampRanch_EventScript_Place_10
# 764 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_NEST, PinestampRanch_EventScript_Place_11
# 766 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY_SIGN, PinestampRanch_EventScript_Place_12
# 768 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN, PinestampRanch_EventScript_Place_13
# 771 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_7
PinestampRanch_EventScript_Place_1:
# 773 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 774 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_3:
# 745 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 746 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_4:
# 749 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_FillBin
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_5:
# 751 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_0
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_6:
# 753 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_1
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_7:
# 755 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_2
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_8:
# 757 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_3
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_9:
# 759 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_4
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_10:
# 761 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenPairs
# 762 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_11:
# 765 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Egg
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_12:
# 767 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_5
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_13:
# 769 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_6
	goto PinestampRanch_EventScript_Place_1


PinestampRanch_EventScript_FillBin:
# 779 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 780 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_2
# 784 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_1, MSGBOX_YESNO
# 785 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_FillBin_5
PinestampRanch_EventScript_FillBin_4:
	return

PinestampRanch_EventScript_FillBin_2:
# 781 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_0
	return

PinestampRanch_EventScript_FillBin_5:
# 786 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_FillBinHere
# 787 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_7
# 790 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 791 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_3
	goto PinestampRanch_EventScript_FillBin_4

PinestampRanch_EventScript_FillBin_7:
# 788 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_2
	goto PinestampRanch_EventScript_FillBin_4


PinestampRanch_EventScript_Sign::
# 798 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 799 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Sign_2
# 802 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_1, MSGBOX_SIGN
PinestampRanch_EventScript_Sign_1:
	end

PinestampRanch_EventScript_Sign_2:
# 800 "data/maps/PinestampRanch/scripts.pory"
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
# 104 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery$"

PinestampRanch_EventScript_Deng_Text_7:
# 108 "data/maps/PinestampRanch/scripts.pory"
	.string "The loan$"

PinestampRanch_EventScript_Deng_Text_8:
# 110 "data/maps/PinestampRanch/scripts.pory"
	.string "How it works$"

PinestampRanch_EventScript_Deng_Text_9:
# 111 "data/maps/PinestampRanch/scripts.pory"
	.string "Goodbye$"

PinestampRanch_EventScript_Deng_Text_10:
# 130 "data/maps/PinestampRanch/scripts.pory"
	.string "Right, then. Back to work!$"

PinestampRanch_EventScript_OfferPaddock_Text_0:
# 138 "data/maps/PinestampRanch/scripts.pory"
	.string "Would you look at it! The barn's still\n"
	.string "standing. A bit of paint and it'll be as\l"
	.string "good as new.\p"
	.string "What we haven't got is a fence. And\n"
	.string "without a fence, what you've got isn't a\l"
	.string "ranch. It's a view.$"

PinestampRanch_EventScript_OfferPaddock_Text_1:
# 140 "data/maps/PinestampRanch/scripts.pory"
	.string "A paddock for six Pokémon comes to\n"
	.string "¥20,000.\p"
	.string "Or the bank will lend it to us: ¥1,100\n"
	.string "each market day, twenty times over. If\l"
	.string "you're short one week, they'll wait.$"

PinestampRanch_EventScript_OfferPaddock_Text_2:
# 142 "data/maps/PinestampRanch/scripts.pory"
	.string "Pay ¥20,000$"

PinestampRanch_EventScript_OfferPaddock_Text_3:
# 142 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the loan$"

PinestampRanch_EventScript_OfferPaddock_Text_4:
# 142 "data/maps/PinestampRanch/scripts.pory"
	.string "Not yet$"

PinestampRanch_EventScript_OfferPaddock_Text_5:
# 148 "data/maps/PinestampRanch/scripts.pory"
	.string "No rush. I'll get on with the barn. Bring\n"
	.string "some Pokémon to look at next time, will\l"
	.string "you?$"

PinestampRanch_EventScript_OfferPaddock_Text_6:
# 157 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. There's always\n"
	.string "the loan, if you'd like to start today.$"

PinestampRanch_EventScript_OfferPaddock_Text_7:
# 163 "data/maps/PinestampRanch/scripts.pory"
	.string "Then let's get some posts in the\n"
	.string "ground! Mind your feet.$"

PinestampRanch_EventScript_OfferPaddock_Text_8:
# 178 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER}'s first paddock!$"

PinestampRanch_EventScript_Lessons_Text_0:
# 192 "data/maps/PinestampRanch/scripts.pory"
	.string "A field of your own! And you've got me,\n"
	.string "too. I'll see that everybody gets their\l"
	.string "breakfast, up to six of them, as long as\l"
	.string "there's feed in the bin.$"

PinestampRanch_EventScript_Lessons_Text_1:
# 193 "data/maps/PinestampRanch/scripts.pory"
	.string "Here, take my number. If you're ever far\n"
	.string "away and wondering how they're all\l"
	.string "doing, just call.$"

PinestampRanch_EventScript_Lessons_Text_2:
# 196 "data/maps/PinestampRanch/scripts.pory"
	.string "Deng was added to the Rotom Phone's\n"
	.string "contacts!$"

PinestampRanch_EventScript_Lessons_Text_3:
# 201 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed, and look how they follow\n"
	.string "you about! They've made up their minds.\p"
	.string "Those two are yours now. Look after\n"
	.string "each other!$"

PinestampRanch_EventScript_Lessons_Text_4:
# 203 "data/maps/PinestampRanch/scripts.pory"
	.string "The pair of Wooloo are {PLAYER}'s now!$"

PinestampRanch_EventScript_Lessons_Text_5:
# 208 "data/maps/PinestampRanch/scripts.pory"
	.string "You rang! It's nice to know somebody's\n"
	.string "thinking of us.\p"
	.string "I've had a delivery, by the way. There\n"
	.string "was a bit too much, so I've put it in\l"
	.string "your bin.$"

PinestampRanch_EventScript_Lessons_Text_6:
# 211 "data/maps/PinestampRanch/scripts.pory"
	.string "Or I would have, but the bin's full! You\n"
	.string "hardly need it, do you?$"

PinestampRanch_EventScript_Lessons_Text_7:
# 214 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed put in the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Lessons_Text_8:
# 220 "data/maps/PinestampRanch/scripts.pory"
	.string "You sold it! The florist's been after\n"
	.string "wool like that for years.\p"
	.string "I made something out of the first bit\n"
	.string "we combed. It's for your cottage.$"

PinestampRanch_EventScript_Lessons_Text_9:
# 223 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received a Wool Rug! It's in\n"
	.string "the cottage's furniture catalogue.$"

PinestampRanch_EventScript_Lessons_Text_10:
# 226 "data/maps/PinestampRanch/scripts.pory"
	.string "And if you've wool to spare, stuff a\n"
	.string "cushion with it. Three fleeces each, at\l"
	.string "your work table. They sell for a good bit\l"
	.string "more than the wool does.$"

PinestampRanch_EventScript_Lessons_Text_11:
# 229 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make a wool\n"
	.string "cushion!$"

PinestampRanch_EventScript_Lessons_Text_12:
# 234 "data/maps/PinestampRanch/scripts.pory"
	.string "You made your own feed! That's it.\n"
	.string "That's the whole secret. The farm feeds\l"
	.string "the ranch, and the ranch pays for the\l"
	.string "farm.\p"
	.string "Try this, next time. A few carrots in\n"
	.string "with the wheat, and it goes more than\l"
	.string "twice as far.$"

PinestampRanch_EventScript_Lessons_Text_13:
# 237 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make better\n"
	.string "hay!$"

PinestampRanch_EventScript_Lessons_Text_14:
# 240 "data/maps/PinestampRanch/scripts.pory"
	.string "That's keeping them seen to. There's\n"
	.string "one thing left I'd like to show you,\l"
	.string "though.$"

PinestampRanch_EventScript_Lessons_Text_15:
# 244 "data/maps/PinestampRanch/scripts.pory"
	.string "You've hatched one! I've got something\n"
	.string "for you, but your Bag's full to bursting.\l"
	.string "Make a bit of room and come back, will\l"
	.string "you?$"

PinestampRanch_EventScript_Lessons_Text_16:
# 248 "data/maps/PinestampRanch/scripts.pory"
	.string "Look at that! There wasn't anybody\n"
	.string "there yesterday, and now there is. I\l"
	.string "never get tired of it.$"

PinestampRanch_EventScript_Lessons_Text_17:
# 250 "data/maps/PinestampRanch/scripts.pory"
	.string "Give that to one of a pair to hold, and\n"
	.string "the young one's likely to take after it\l"
	.string "in temper. It keeps the kind, too, if\l"
	.string "they're from far away.$"

PinestampRanch_EventScript_Lessons_Text_18:
# 251 "data/maps/PinestampRanch/scripts.pory"
	.string "People will be asking now, you know. If\n"
	.string "somebody wants a Pokémon like one of\l"
	.string "ours, they'll pin it up on the farm's\l"
	.string "notice board. Come and see me if you've\l"
	.string "got one to send.$"

PinestampRanch_EventScript_BreedLesson_Text_0:
# 272 "data/maps/PinestampRanch/scripts.pory"
	.string "You know what this place could do with?\n"
	.string "Some little ones!\p"
	.string "Tell me which two to put together, and\n"
	.string "I'll make them up a bed in the barn. They\l"
	.string "have to get along, mind. You can't argue\l"
	.string "them into it.$"

PinestampRanch_EventScript_BreedLesson_Text_1:
# 273 "data/maps/PinestampRanch/scripts.pory"
	.string "If they've both had their feed, there\n"
	.string "might be an egg in the morning. It needs\l"
	.string "a day in the straw, and then it's ready.\l"
	.string "I won't let it hatch until you're here to\l"
	.string "see it!$"

PinestampRanch_EventScript_BreedLesson_Text_2:
# 274 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave some room for it, that's all. An\n"
	.string "egg takes up a place, the same as\l"
	.string "anybody else.$"

PinestampRanch_EventScript_BringPair_Text_0:
# 280 "data/maps/PinestampRanch/scripts.pory"
	.string "Wait there a minute. I've got two\n"
	.string "friends for you to meet.$"

PinestampRanch_EventScript_BringPair_Text_1:
# 287 "data/maps/PinestampRanch/scripts.pory"
	.string "There! Two Wooloo. I brought them with\n"
	.string "me. You won't find any in the wild around\l"
	.string "here.\p"
	.string "Give them both some feed and a good\n"
	.string "brush, on the same day, and we'll see\l"
	.string "what they make of you.$"

PinestampRanch_EventScript_BringPair_Text_2:
# 288 "data/maps/PinestampRanch/scripts.pory"
	.string "I've put a bit of feed in the bin to\n"
	.string "start you off.$"

PinestampRanch_EventScript_Hint_Text_0:
# 298 "data/maps/PinestampRanch/scripts.pory"
	.string "I've got two friends for you to meet,\n"
	.string "but there isn't room for them both!\l"
	.string "Take somebody along with you, and then\l"
	.string "come and see me.$"

PinestampRanch_EventScript_Hint_Text_1:
# 301 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed both the Wooloo and brush them, on\n"
	.string "the same day. Just go into the paddock\l"
	.string "and say hello to them.$"

PinestampRanch_EventScript_Hint_Text_2:
# 303 "data/maps/PinestampRanch/scripts.pory"
	.string "Next time you're out of town, give me a\n"
	.string "ring. It's in your Rotom Phone, under\l"
	.string "CALL. I'll tell you how they all are.$"

PinestampRanch_EventScript_Hint_Text_3:
# 305 "data/maps/PinestampRanch/scripts.pory"
	.string "Wool next! When there's a fleece ready,\n"
	.string "collect it, then take it to the florist\l"
	.string "on market day. Wednesdays and\l"
	.string "Saturdays, mind.$"

PinestampRanch_EventScript_Hint_Text_4:
# 309 "data/maps/PinestampRanch/scripts.pory"
	.string "It's rocking about in there! Go on, go\n"
	.string "and see who it is.$"

PinestampRanch_EventScript_Hint_Text_5:
# 311 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg! It's keeping warm in the\n"
	.string "straw. Come back tomorrow, and it'll be\l"
	.string "ready.$"

PinestampRanch_EventScript_Hint_Text_6:
# 313 "data/maps/PinestampRanch/scripts.pory"
	.string "Pick two of them who get along. It's\n"
	.string "under PAIRS, when you look at the herd.\l"
	.string "Then keep them fed, and look in each\l"
	.string "morning.$"

PinestampRanch_EventScript_Hint_Text_7:
# 316 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed's only wheat, you know. If you grow\n"
	.string "some, you can make your own at the work\l"
	.string "table in your cottage.$"

PinestampRanch_EventScript_Tip_Text_0:
# 326 "data/maps/PinestampRanch/scripts.pory"
	.string "It's a bit quiet, isn't it? Leave a\n"
	.string "Pokémon or two here. Anything woolly,\l"
	.string "milky or good at laying eggs!$"

PinestampRanch_EventScript_Tip_Text_1:
# 328 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty! Nobody makes\n"
	.string "anything on an empty stomach.$"

PinestampRanch_EventScript_Tip_Text_2:
# 330 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} didn't get anything to\n"
	.string "eat yesterday. Go and see to that\l"
	.string "first, would you?$"

PinestampRanch_EventScript_Tip_Text_3:
# 332 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more! Go\n"
	.string "and collect it, or it'll go to waste.$"

PinestampRanch_EventScript_Tip_Text_4:
# 334 "data/maps/PinestampRanch/scripts.pory"
	.string "We're nearly out of feed. I'd top the bin\n"
	.string "up if I were you.$"

PinestampRanch_EventScript_Tip_Text_5:
# 336 "data/maps/PinestampRanch/scripts.pory"
	.string "Ready for you to collect:\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_Tip_Text_6:
# 338 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg rocking about in the\n"
	.string "straw! It's ready when you are.$"

PinestampRanch_EventScript_Tip_Text_7:
# 340 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg keeping warm in the\n"
	.string "straw. It should be ready tomorrow.$"

PinestampRanch_EventScript_Tip_Text_8:
# 342 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} hasn't had a brush\n"
	.string "today. The better they know you, the\l"
	.string "more they make!$"

PinestampRanch_EventScript_Tip_Text_9:
# 344 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed and happy, the lot of them.\n"
	.string "You've a gift for this.$"

PinestampRanch_EventScript_HowItWorks_Text_0:
# 350 "data/maps/PinestampRanch/scripts.pory"
	.string "Bring me Pokémon that like farm life.\n"
	.string "Wooloo and Mareep for wool, Miltank and\l"
	.string "Skiddo for milk, Chansey for eggs.\p"
	.string "Combee make Honey, and Lechonk dig up\n"
	.string "mushrooms. Those go straight into your\l"
	.string "Bag.$"

PinestampRanch_EventScript_HowItWorks_Text_1:
# 351 "data/maps/PinestampRanch/scripts.pory"
	.string "Tell me at the barn who's staying and\n"
	.string "who's going. They're still yours, and you\l"
	.string "can take them along whenever you like.\l"
	.string "Nothing about them changes, except\l"
	.string "that they'll know you better.$"

PinestampRanch_EventScript_HowItWorks_Text_2:
# 352 "data/maps/PinestampRanch/scripts.pory"
	.string "Each of them eats one feed a day, out\n"
	.string "of the bin. I'll feed six for you. Brush\l"
	.string "them when you can!\p"
	.string "A hungry one doesn't make anything, and\n"
	.string "sulks a bit. But it won't run off.$"

PinestampRanch_EventScript_HowItWorks_Text_3:
# 353 "data/maps/PinestampRanch/scripts.pory"
	.string "The stars are how good they are at it.\n"
	.string "They're born with some of that, and the\l"
	.string "rest is how well they know you.\p"
	.string "A Lillipup or a Growlithe is worth\n"
	.string "having, too. With one of those about,\l"
	.string "you can collect from everybody at once.$"

PinestampRanch_EventScript_HowItWorks_Text_4:
# 356 "data/maps/PinestampRanch/scripts.pory"
	.string "As for eggs, it's just like a day care. A\n"
	.string "pair that get along might have one each\l"
	.string "morning, if they've both eaten and\l"
	.string "there's room for it.\p"
	.string "What's in it takes after the two of\n"
	.string "them. Ditto's no use for wool, but it\l"
	.string "gets along with nearly anybody.$"

PinestampRanch_EventScript_HowItWorks_Text_5:
# 357 "data/maps/PinestampRanch/scripts.pory"
	.string "It takes a day, and then it waits for\n"
	.string "you. The little one starts work two days\l"
	.string "after that. Or take the egg with you,\l"
	.string "and walk it yourself.$"

PinestampRanch_EventScript_BuyHatchery_Text_0:
# 364 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery? There's a spot west of the\n"
	.string "barn, by the trees. With a shed of its\l"
	.string "own, we could look after two pairs at\l"
	.string "once.\p"
	.string "It comes to ¥12,000. Shall I start?$"

PinestampRanch_EventScript_BuyHatchery_Text_1:
# 367 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. One pair's plenty to be\n"
	.string "going on with.$"

PinestampRanch_EventScript_BuyHatchery_Text_2:
# 373 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. It'll keep!$"

PinestampRanch_EventScript_BuyHatchery_Text_3:
# 377 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! I've got the planks already. I\n"
	.string "was hoping you'd say that.$"

PinestampRanch_EventScript_BuyHatchery_Text_4:
# 392 "data/maps/PinestampRanch/scripts.pory"
	.string "The hatchery's built! There's room for\n"
	.string "two pairs now.$"

PinestampRanch_EventScript_Order_Text_0:
# 403 "data/maps/PinestampRanch/scripts.pory"
	.string "Nobody's asking for anybody just now.$"

PinestampRanch_EventScript_Order_Text_1:
# 409 "data/maps/PinestampRanch/scripts.pory"
	.string "Have we got one like that? You show me\n"
	.string "which.$"

PinestampRanch_EventScript_Order_Text_2:
# 415 "data/maps/PinestampRanch/scripts.pory"
	.string "No hurry! It'll stay up on the board\n"
	.string "until they find somebody else.$"

PinestampRanch_EventScript_Order_Text_3:
# 420 "data/maps/PinestampRanch/scripts.pory"
	.string "Hang on! {STR_VAR_1} is shiny! You\n"
	.string "might never see another. Really send\l"
	.string "it?$"

PinestampRanch_EventScript_Order_Text_4:
# 424 "data/maps/PinestampRanch/scripts.pory"
	.string "Phew. I'd have cried.$"

PinestampRanch_EventScript_Order_Text_5:
# 432 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1}, for {STR_VAR_3}?\n"
	.string "They'll pay ¥{STR_VAR_2}.$"

PinestampRanch_EventScript_Order_Text_6:
# 436 "data/maps/PinestampRanch/scripts.pory"
	.string "You won't get {STR_VAR_1} back, you\n"
	.string "know. Are you quite sure?$"

PinestampRanch_EventScript_Order_Text_7:
# 441 "data/maps/PinestampRanch/scripts.pory"
	.string "I don't blame you. {STR_VAR_1} can\n"
	.string "stay right here.$"

PinestampRanch_EventScript_Order_Text_8:
# 453 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went off without a\n"
	.string "backward glance. It's going to be spoilt\l"
	.string "rotten.\p"
	.string "And here's what they paid:\n"
	.string "¥{STR_VAR_2}!$"

PinestampRanch_EventScript_AskSend_Text_0:
# 460 "data/maps/PinestampRanch/scripts.pory"
	.string "Yes$"

PinestampRanch_EventScript_AskSend_Text_1:
# 460 "data/maps/PinestampRanch/scripts.pory"
	.string "No$"

PinestampRanch_EventScript_Egg_Text_0:
# 486 "data/maps/PinestampRanch/scripts.pory"
	.string "The egg's rocking about!\n"
	.string "It looks ready to hatch.$"

PinestampRanch_EventScript_Egg_Text_1:
# 488 "data/maps/PinestampRanch/scripts.pory"
	.string "Watch it hatch$"

PinestampRanch_EventScript_Egg_Text_2:
# 488 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the egg$"

PinestampRanch_EventScript_Egg_Text_3:
# 488 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave it$"

PinestampRanch_EventScript_Egg_Text_4:
# 495 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg, snug in the straw.\n"
	.string "It should hatch tomorrow.$"

PinestampRanch_EventScript_Egg_Text_5:
# 502 "data/maps/PinestampRanch/scripts.pory"
	.string "Clean straw, with a hollow in the middle.\n"
	.string "All it needs is an egg.$"

PinestampRanch_EventScript_Hatch_Text_0:
# 515 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has joined the herd! It\n"
	.string "can start work in two days' time.$"

PinestampRanch_EventScript_TakeEgg_Text_0:
# 524 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for an\n"
	.string "egg.$"

PinestampRanch_EventScript_TakeEgg_Text_1:
# 528 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} took the egg.\n"
	.string "It's lovely and warm.$"

PinestampRanch_EventScript_BuyFeed_Text_0:
# 537 "data/maps/PinestampRanch/scripts.pory"
	.string "There's {STR_VAR_1} in the bin. How\n"
	.string "much more would you like?$"

PinestampRanch_EventScript_BuyFeed_Text_1:
# 543 "data/maps/PinestampRanch/scripts.pory"
	.string "It's cheaper to grow it, anyway!$"

PinestampRanch_EventScript_BuyFeed_Text_2:
# 549 "data/maps/PinestampRanch/scripts.pory"
	.string "You're a bit short for that much, I'm\n"
	.string "afraid.$"

PinestampRanch_EventScript_BuyFeed_Text_3:
# 554 "data/maps/PinestampRanch/scripts.pory"
	.string "Straight in the bin with it! They'll be\n"
	.string "pleased.$"

PinestampRanch_EventScript_Loan_Text_0:
# 562 "data/maps/PinestampRanch/scripts.pory"
	.string "Payments left: {STR_VAR_1}. One\n"
	.string "goes out of your purse each market day.\p"
	.string "Pay the rest off now, for\n"
	.string "¥{STR_VAR_2}?$"

PinestampRanch_EventScript_Loan_Text_1:
# 568 "data/maps/PinestampRanch/scripts.pory"
	.string "That's that! Every post in that fence\n"
	.string "is yours.$"

PinestampRanch_EventScript_Loan_Text_2:
# 570 "data/maps/PinestampRanch/scripts.pory"
	.string "Not quite enough. Never mind! A bit at a\n"
	.string "time does it.$"

PinestampRanch_EventScript_Loan_Text_3:
# 573 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. A bit at a time does it.$"

PinestampRanch_EventScript_Animal_Text_0:
# 622 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} gives you a long, hungry\n"
	.string "look.$"

PinestampRanch_EventScript_Animal_Text_1:
# 623 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more!\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_2:
# 624 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks proud of itself.\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_3:
# 625 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} sniffs at your pockets.\n"
	.string "It'd like something to eat.$"

PinestampRanch_EventScript_Animal_Text_4:
# 626 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} leans against you. It'd\n"
	.string "love a good brush.$"

PinestampRanch_EventScript_Animal_Text_5:
# 627 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is delighted to see you!$"

PinestampRanch_EventScript_Animal_Text_6:
# 628 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks quite at home\n"
	.string "here.$"

PinestampRanch_EventScript_SayCare_Text_0:
# 655 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has already eaten\n"
	.string "today. It doesn't want any more.$"

PinestampRanch_EventScript_SayCare_Text_1:
# 657 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is already as smooth as\n"
	.string "it's going to get today.$"

PinestampRanch_EventScript_SayCare_Text_2:
# 660 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty. Deng sells feed,\n"
	.string "or you can make your own from wheat.$"

PinestampRanch_EventScript_SayCare_Text_3:
# 662 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing to collect just now.$"

PinestampRanch_EventScript_SayCare_Text_4:
# 665 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the farm store.\n"
	.string "It'll have to wait.$"

PinestampRanch_EventScript_SayCare_Text_5:
# 668 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the Bag. It'll\n"
	.string "have to wait.$"

PinestampRanch_EventScript_SayCare_Text_6:
# 672 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} ate every last bit!$"

PinestampRanch_EventScript_SayCare_Text_7:
# 675 "data/maps/PinestampRanch/scripts.pory"
	.string "You gave {STR_VAR_1} a good brush.\n"
	.string "It wriggled with joy!$"

PinestampRanch_EventScript_SayCare_Text_8:
# 679 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}!$"

PinestampRanch_EventScript_SayCare_Text_9:
# 681 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}. There\n"
	.string "wasn't room for the rest.$"

PinestampRanch_EventScript_TakeAnimal_Text_0:
# 692 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_TakeAnimal_Text_1:
# 698 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along? You'll\n"
	.string "collect what it's made first, and\l"
	.string "anything that doesn't fit will be left\l"
	.string "behind.$"

PinestampRanch_EventScript_TakeAnimal_Text_2:
# 700 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along with you?$"

PinestampRanch_EventScript_TakeAnimal_Text_3:
# 711 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} joined your party!$"

PinestampRanch_EventScript_Place_Text_0:
# 751 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and a few bits of hay\n"
	.string "floating in it.$"

PinestampRanch_EventScript_Place_Text_1:
# 753 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay to nibble at between\n"
	.string "meals. Somebody's been using it as a\l"
	.string "pillow.$"

PinestampRanch_EventScript_Place_Text_2:
# 755 "data/maps/PinestampRanch/scripts.pory"
	.string "A rain butt. It's nearly full. This is\n"
	.string "Pinestamp, after all.$"

PinestampRanch_EventScript_Place_Text_3:
# 757 "data/maps/PinestampRanch/scripts.pory"
	.string "A stake with a bit of string on it.\n"
	.string "“Paddock goes here! Deng”$"

PinestampRanch_EventScript_Place_Text_4:
# 759 "data/maps/PinestampRanch/scripts.pory"
	.string "A big old barn. You can hear Deng's\n"
	.string "broom has been busy, but there's nobody\l"
	.string "living here yet.$"

PinestampRanch_EventScript_Place_Text_5:
# 767 "data/maps/PinestampRanch/scripts.pory"
	.string "“Hatchery. Quiet, please!”\n"
	.string "There's a little egg painted on it.$"

PinestampRanch_EventScript_Place_Text_6:
# 769 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut the gate!”\n"
	.string "There isn't a gate.$"

PinestampRanch_EventScript_Place_Text_7:
# 771 "data/maps/PinestampRanch/scripts.pory"
	.string "A bale of hay, taller than you are.$"

PinestampRanch_EventScript_FillBin_Text_0:
# 781 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "There's none in the farm store to fill it\n"
	.string "up with. Deng sells it, or you can make it\l"
	.string "from wheat.$"

PinestampRanch_EventScript_FillBin_Text_1:
# 784 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "Fill it up from the farm store? There's\n"
	.string "{STR_VAR_2} in there.$"

PinestampRanch_EventScript_FillBin_Text_2:
# 788 "data/maps/PinestampRanch/scripts.pory"
	.string "The bin's already full to the brim.$"

PinestampRanch_EventScript_FillBin_Text_3:
# 791 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed added to the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Sign_Text_0:
# 800 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "Somebody's just wiped the moss off.$"

PinestampRanch_EventScript_Sign_Text_1:
# 802 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "“{PLAYER} and Deng”$"

PinestampRanch_Text_FirstEgg::
# 597 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! It's Deng, at\n"
	.string "the ranch. We've got an egg! Our\l"
	.string "very first one!\p"
	.string "It's still warm. Come and see!\n"
	.string "Well, when you're passing.$"

PinestampRanch_Text_PairEgg::
# 601 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! There's an\n"
	.string "egg! Not one of Chansey's. This\l"
	.string "one's got somebody in it!\p"
	.string "Give it a day in the straw. I'll\n"
	.string "make it wait until you're here to\l"
	.string "see it hatch.$"

PinestampRanch_Text_NoFeed::
# 605 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. The feed bin's empty!\p"
	.string "They'll be all right, but\n"
	.string "nobody's going to make anything\l"
	.string "until there's something in it.\l"
	.string "Could you see to it?$"

PinestampRanch_Text_StoreFull::
# 609 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng. The\n"
	.string "farm store's full of\l"
	.string "{STR_VAR_1}! There isn't\l"
	.string "room for any more.\p"
	.string "You'd better sell some before\n"
	.string "you pick or collect anything\l"
	.string "else.$"
