PinestampRanch_MapScripts::
# 8 "data/maps/PinestampRanch/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampRanch_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/PinestampRanch/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampRanch_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

PinestampRanch_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PlaceObjects
	return

PinestampRanch_MapScripts_MAP_SCRIPT_ON_LOAD:
# 12 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_DrawRanch
	return


PinestampRanch_EventScript_OpenRoad::
# 19 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_0
# 20 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_1, MSGBOX_YESNO
# 21 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_OpenRoad_2
# 25 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_3
# 26 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 27 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 28 "data/maps/PinestampRanch/scripts.pory"
	clearflag FLAG_TEMP_15
# 29 "data/maps/PinestampRanch/scripts.pory"
	addobject LOCALID_PINESTAMP_DENG
# 30 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_ROCK_THROW
# 31 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 32 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 33 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 34 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_ROCK_THROW
# 35 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenRoad
# 36 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 37 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 38 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_4
# 39 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_5
# 40 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_6
# 41 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 42 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PADDOCK
# 43 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 44 "data/maps/PinestampRanch/scripts.pory"
	removeobject LOCALID_PINESTAMP_DENG
# 45 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 46 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 47 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 48 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OpenRoad_Text_7
# 49 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 50 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 51 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_8
	return

PinestampRanch_EventScript_OpenRoad_2:
# 22 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_2
	return


PinestampRanch_EventScript_Deng::
# 58 "data/maps/PinestampRanch/scripts.pory"
	lock
# 59 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 60 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 61 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Deng_2
PinestampRanch_EventScript_Deng_1:
# 68 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Lessons
# 69 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 70 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_6
PinestampRanch_EventScript_Deng_4:
# 73 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckLesson
# 74 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_12
PinestampRanch_EventScript_Deng_11:
# 81 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckSpareFeed
# 82 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_15
PinestampRanch_EventScript_Deng_14:
# 85 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckCheese
# 86 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_21
PinestampRanch_EventScript_Deng_20:
# 93 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 94 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_TO_DO
	goto_if_eq PinestampRanch_EventScript_Deng_24
# 97 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Tip
PinestampRanch_EventScript_Deng_23:
# 99 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 100 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_3, 0
# 101 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_4, 1
# 102 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 103 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_28
PinestampRanch_EventScript_Deng_27:
# 106 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_6, 6
# 107 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 108 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_ge PinestampRanch_EventScript_Deng_31
PinestampRanch_EventScript_Deng_30:
# 111 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 112 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 113 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_34
PinestampRanch_EventScript_Deng_33:
# 116 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_BUNKHOUSE
# 117 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 118 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_37
PinestampRanch_EventScript_Deng_36:
# 121 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_PADDOCK2
# 122 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 123 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_40
PinestampRanch_EventScript_Deng_39:
# 126 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 127 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Deng_43
PinestampRanch_EventScript_Deng_42:
# 130 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_12, 3
# 131 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_13, MULTI_B_PRESSED
# 132 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 133 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 134 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_Deng_47
# 139 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_Deng_48
# 141 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_Deng_49
# 143 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_Deng_50
# 145 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_Deng_51
# 147 "data/maps/PinestampRanch/scripts.pory"
	case 5, PinestampRanch_EventScript_Deng_52
# 149 "data/maps/PinestampRanch/scripts.pory"
	case 6, PinestampRanch_EventScript_Deng_53
# 154 "data/maps/PinestampRanch/scripts.pory"
	case 7, PinestampRanch_EventScript_Deng_54
# 158 "data/maps/PinestampRanch/scripts.pory"
	case 8, PinestampRanch_EventScript_Deng_55
# 161 "data/maps/PinestampRanch/scripts.pory"
	case 9, PinestampRanch_EventScript_Deng_56
# 165 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_14
PinestampRanch_EventScript_Deng_45:
# 167 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_2:
# 62 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OfferPaddock
# 63 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Deng_9
	goto PinestampRanch_EventScript_Deng_1

PinestampRanch_EventScript_Deng_5:
# 71 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BringPair
	goto PinestampRanch_EventScript_Deng_4

PinestampRanch_EventScript_Deng_6:
# 70 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_5
	goto PinestampRanch_EventScript_Deng_4

PinestampRanch_EventScript_Deng_9:
# 64 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_12:
# 75 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_eq PinestampRanch_EventScript_Deng_17
# 78 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BreedLesson
	goto PinestampRanch_EventScript_Deng_11

PinestampRanch_EventScript_Deng_15:
# 83 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_0
	goto PinestampRanch_EventScript_Deng_14

PinestampRanch_EventScript_Deng_17:
# 76 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HandsLesson
	goto PinestampRanch_EventScript_Deng_11

PinestampRanch_EventScript_Deng_21:
# 87 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_1
# 88 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 89 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Deng_Text_2
# 90 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 91 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Deng_20

PinestampRanch_EventScript_Deng_24:
# 95 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hint
	goto PinestampRanch_EventScript_Deng_23

PinestampRanch_EventScript_Deng_28:
# 104 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_5, 5
	goto PinestampRanch_EventScript_Deng_27

PinestampRanch_EventScript_Deng_31:
# 109 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_7, 7
	goto PinestampRanch_EventScript_Deng_30

PinestampRanch_EventScript_Deng_34:
# 114 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_8, 4
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_37:
# 119 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_9, 8
	goto PinestampRanch_EventScript_Deng_36

PinestampRanch_EventScript_Deng_40:
# 124 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_10, 9
	goto PinestampRanch_EventScript_Deng_39

PinestampRanch_EventScript_Deng_43:
# 128 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_11, 2
	goto PinestampRanch_EventScript_Deng_42

PinestampRanch_EventScript_Deng_47:
# 135 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 136 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 137 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_48:
# 140 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyFeed
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_49:
# 142 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Loan
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_50:
# 144 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HowItWorks
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_51:
# 146 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyHatchery
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_52:
# 148 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Order
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_53:
# 150 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 151 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 152 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenBooksScreen
# 153 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_54:
# 155 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 156 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 157 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_55:
# 159 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
# 160 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_56:
# 162 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_PADDOCK2
# 163 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_45


PinestampRanch_EventScript_OfferPaddock:
# 173 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_0
# 174 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 175 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_1
# 176 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 177 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_OfferPaddock_Text_2, PinestampRanch_EventScript_OfferPaddock_Text_3, PinestampRanch_EventScript_OfferPaddock_Text_4
# 178 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 179 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_OfferPaddock_3
# 180 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_OfferPaddock_4
# 182 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 183 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 184 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_1:
# 187 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 188 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_7
# 198 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_8, MSGBOX_NO_FIRST
PinestampRanch_EventScript_OfferPaddock_6:
# 200 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_11
# 206 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 207 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_9
# 208 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 209 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 210 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 211 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 212 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 213 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 214 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 215 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 216 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 217 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 218 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyPaddockHere
# 219 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 220 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 221 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 222 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_10
# 223 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 224 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 225 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, TRUE
	return

PinestampRanch_EventScript_OfferPaddock_3:
# 179 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, FALSE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_4:
# 180 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, TRUE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_7:
# 189 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 20000
# 190 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_14
# 196 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_7, MSGBOX_NO_FIRST
	goto PinestampRanch_EventScript_OfferPaddock_6

PinestampRanch_EventScript_OfferPaddock_11:
# 201 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 202 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 203 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_14:
# 191 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 192 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_6
# 193 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return


PinestampRanch_EventScript_Lessons:
# 231 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
PinestampRanch_EventScript_Lessons_2:
# 232 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_DONE
	goto_if_eq PinestampRanch_EventScript_Lessons_3
	return

PinestampRanch_EventScript_Lessons_3:
# 233 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 234 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PADDOCK, PinestampRanch_EventScript_Lessons_7
# 243 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Lessons_8
# 250 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Lessons_9
# 262 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Lessons_10
# 276 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_Lessons_11
# 285 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Lessons_12
# 296 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Lessons_13
# 305 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Lessons_14
PinestampRanch_EventScript_Lessons_5:
# 320 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_NextLesson
# 321 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
	goto PinestampRanch_EventScript_Lessons_2

PinestampRanch_EventScript_Lessons_7:
# 235 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PADDOCK
# 236 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_0
# 237 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_1
# 238 "data/maps/PinestampRanch/scripts.pory"
	setflag FLAG_PINESTAMP_DENG_PHONE
# 239 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 240 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_2
# 241 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 242 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_8:
# 244 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_CARE
# 245 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_3
# 246 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 247 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_4
# 248 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 249 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_9:
# 251 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PHONE
# 252 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_5
# 253 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveWeeksFeed
# 254 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Lessons_15
# 257 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 258 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_7
# 259 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 260 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_10:
# 263 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_WOOL
# 264 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_8
# 265 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveRug
# 266 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 267 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_9
# 268 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 269 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 270 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_10
# 271 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnCushions
# 272 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 273 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_11
# 274 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 275 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_11:
# 277 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_FEED
# 278 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_12
# 279 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnHay
# 280 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 281 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_13
# 282 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 283 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 284 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_14
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_12:
# 286 "data/maps/PinestampRanch/scripts.pory"
	checkitemspace ITEM_EVERSTONE
# 287 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Lessons_19
# 291 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BREED
# 292 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_16
# 293 "data/maps/PinestampRanch/scripts.pory"
	giveitem ITEM_EVERSTONE
# 294 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_17
# 295 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_18
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_13:
# 297 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_HANDS
# 298 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_19
# 299 "data/maps/PinestampRanch/scripts.pory"
	addmoney 3000
# 300 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 301 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_20
# 302 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 303 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 304 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_21
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_14:
# 306 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BOOKS
# 307 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_22
# 308 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NoteLastLesson
# 309 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Lessons_22
# 312 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_24
# 313 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 314 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_25
# 315 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 316 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
PinestampRanch_EventScript_Lessons_21:
# 318 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_26
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_15:
# 255 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_6
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_19:
# 288 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_15
	return

PinestampRanch_EventScript_Lessons_22:
# 310 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_23
	goto PinestampRanch_EventScript_Lessons_21


PinestampRanch_EventScript_NextLesson:
# 327 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NextQuest
# 328 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 329 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_NextLesson_3
# 330 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_NextLesson_4
# 331 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_NextLesson_5
# 332 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_NextLesson_6
# 333 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_NextLesson_7
PinestampRanch_EventScript_NextLesson_1:
	return

PinestampRanch_EventScript_NextLesson_3:
# 329 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_CARE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_4:
# 330 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PHONE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_5:
# 331 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_WOOL
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_6:
# 332 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_FEED
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_7:
# 334 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BOOKS
# 335 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_NextLesson_Text_0
	goto PinestampRanch_EventScript_NextLesson_1


PinestampRanch_EventScript_BreedLesson:
# 342 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_0
# 343 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_1
# 344 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_2
# 345 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BREED
	return


PinestampRanch_EventScript_HandsLesson:
# 350 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_0
# 351 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_1
# 352 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_2
# 353 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_HANDS
	return


PinestampRanch_EventScript_BringPair:
# 358 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_0
# 359 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 360 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 361 "data/maps/PinestampRanch/scripts.pory"
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
# 362 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 363 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BringPairHere
# 364 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 365 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_1
# 366 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_2
	return


PinestampRanch_EventScript_Hint:
# 372 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 373 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Hint_3
# 380 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Hint_4
# 382 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Hint_5
# 384 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Hint_6
# 391 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Hint_7
# 398 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Hint_8
# 408 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_11
PinestampRanch_EventScript_Hint_1:
	return

PinestampRanch_EventScript_Hint_3:
# 374 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 375 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Hint_11
# 379 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_1
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_4:
# 381 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_2
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_5:
# 383 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_3
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_6:
# 385 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 386 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Hint_13
# 389 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_5
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_7:
# 392 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 393 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hint_16
# 396 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_7
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_8:
# 399 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 400 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_READY
	goto_if_eq PinestampRanch_EventScript_Hint_19
# 402 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_EGG
	goto_if_eq PinestampRanch_EventScript_Hint_20
# 405 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_10
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_11:
# 376 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_0
	return

PinestampRanch_EventScript_Hint_13:
# 387 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_4
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_16:
# 394 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_6
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_19:
# 401 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_8
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_20:
# 403 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_9
	goto PinestampRanch_EventScript_Hint_1


PinestampRanch_EventScript_Tip:
# 415 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTip
# 416 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 417 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NOBODY, PinestampRanch_EventScript_Tip_3
# 419 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NO_FEED, PinestampRanch_EventScript_Tip_4
# 421 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_HUNGRY, PinestampRanch_EventScript_Tip_5
# 423 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_AWAY, PinestampRanch_EventScript_Tip_6
# 425 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_FULL, PinestampRanch_EventScript_Tip_7
# 427 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_LOW_FEED, PinestampRanch_EventScript_Tip_8
# 429 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_READY, PinestampRanch_EventScript_Tip_9
# 431 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG_READY, PinestampRanch_EventScript_Tip_10
# 433 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG, PinestampRanch_EventScript_Tip_11
# 435 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_BRUSH, PinestampRanch_EventScript_Tip_12
# 438 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_10
PinestampRanch_EventScript_Tip_1:
	return

PinestampRanch_EventScript_Tip_3:
# 418 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_0
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_4:
# 420 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_1
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_5:
# 422 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_2
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_6:
# 424 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_3
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_7:
# 426 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_8:
# 428 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_5
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_9:
# 430 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_6
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_10:
# 432 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_7
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_11:
# 434 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_8
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_12:
# 436 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_9
	goto PinestampRanch_EventScript_Tip_1


PinestampRanch_EventScript_HowItWorks:
# 444 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_0
# 445 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_1
# 446 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_2
# 447 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_3
# 448 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 449 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_BREED
	goto_if_ge PinestampRanch_EventScript_HowItWorks_2
PinestampRanch_EventScript_HowItWorks_1:
# 453 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_ge PinestampRanch_EventScript_HowItWorks_5
PinestampRanch_EventScript_HowItWorks_4:
	return

PinestampRanch_EventScript_HowItWorks_2:
# 450 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_4
# 451 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_5
	goto PinestampRanch_EventScript_HowItWorks_1

PinestampRanch_EventScript_HowItWorks_5:
# 454 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_6
# 455 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_7
	goto PinestampRanch_EventScript_HowItWorks_4


PinestampRanch_EventScript_Build:
# 462 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 463 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 464 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 465 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
	goto_if_eq PinestampRanch_EventScript_Build_2
# 468 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_1
PinestampRanch_EventScript_Build_1:
# 470 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 471 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 472 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Build_6
# 477 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 478 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 479 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 480 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Build_9
# 484 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_4
# 485 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 486 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 487 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 488 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 489 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 490 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 491 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 492 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 493 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 494 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 495 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 496 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 497 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 498 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 499 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
	goto_if_eq PinestampRanch_EventScript_Build_12
# 502 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_6
PinestampRanch_EventScript_Build_11:
# 504 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 505 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Build_2:
# 466 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_0
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_6:
# 473 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 474 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_2
	return

PinestampRanch_EventScript_Build_9:
# 481 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_3
	return

PinestampRanch_EventScript_Build_12:
# 500 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_5
	goto PinestampRanch_EventScript_Build_11


PinestampRanch_EventScript_Hands:
# 513 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 514 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 515 "data/maps/PinestampRanch/scripts.pory"
	waitstate
PinestampRanch_EventScript_Hands_2:
# 516 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CLOSED
	goto_if_ne PinestampRanch_EventScript_Hands_3
	return

PinestampRanch_EventScript_Hands_3:
# 517 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 518 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 519 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HIRE
	goto_if_eq PinestampRanch_EventScript_Hands_6
# 527 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_1
# 528 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 529 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 530 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_11
PinestampRanch_EventScript_Hands_5:
# 541 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 542 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 543 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 544 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 545 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Hands_2

PinestampRanch_EventScript_Hands_6:
# 520 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_0
# 521 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 522 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 523 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_9
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_9:
# 524 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hire
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_11:
# 531 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 532 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 533 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 534 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LetGoHere
# 535 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 536 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 537 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hands_Text_2
	return


PinestampRanch_EventScript_Hire:
# 552 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 553 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 554 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 555 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_HireHere
# 556 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 557 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 558 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 559 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 560 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, RANCH_HIRE_DONE
	goto_if_ne PinestampRanch_EventScript_Hire_2
# 566 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 567 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 568 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 569 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 570 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hire_Text_1
# 571 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 572 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Hire_2:
# 561 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 562 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 563 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hire_Text_0
	return


PinestampRanch_EventScript_Hand::
# 578 "data/maps/PinestampRanch/scripts.pory"
	lock
# 579 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 580 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetHandHere
# 581 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8004
# 582 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 583 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_FIELD, PinestampRanch_EventScript_Hand_3
# 585 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_STOCK, PinestampRanch_EventScript_Hand_4
# 588 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_2
PinestampRanch_EventScript_Hand_1:
# 590 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 591 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Hand_Text_3, PinestampRanch_EventScript_Hand_Text_4
# 592 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 593 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hand_7
PinestampRanch_EventScript_Hand_6:
# 597 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Hand_3:
# 584 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_0
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_4:
# 586 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_1
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_7:
# 594 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8008
# 595 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Hand_6


PinestampRanch_EventScript_BuyHatchery:
# 602 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 603 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_0, MSGBOX_NO_FIRST
# 604 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_2
# 609 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 12000
# 610 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_5
# 615 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 616 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_2
# 617 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 618 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 619 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 620 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 621 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 622 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 623 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 624 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 625 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 626 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 627 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 628 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 629 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 630 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 631 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyHatchery_Text_3
# 632 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 633 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_BuyHatchery_2:
# 605 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 606 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_1
	return

PinestampRanch_EventScript_BuyHatchery_5:
# 611 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 612 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_3
	return


PinestampRanch_EventScript_Order:
# 640 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 641 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Order_2
# 645 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 646 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 647 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 648 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_1
# 649 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 650 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 651 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenOrderScreen
# 652 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 653 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CHOSE
	goto_if_ne PinestampRanch_EventScript_Order_5
# 657 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 658 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_8
PinestampRanch_EventScript_Order_7:
# 667 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 668 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 669 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 670 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 671 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_5
# 672 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 673 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 674 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Order_11
PinestampRanch_EventScript_Order_10:
# 679 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_16
# 683 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 684 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 685 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_SellToOrderHere
# 686 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 687 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 688 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 689 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 690 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 691 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_19
PinestampRanch_EventScript_Order_18:
	return

PinestampRanch_EventScript_Order_2:
# 642 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_0
	return

PinestampRanch_EventScript_Order_5:
# 654 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_2
	return

PinestampRanch_EventScript_Order_8:
# 659 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_3
# 660 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 661 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 662 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_13
	goto PinestampRanch_EventScript_Order_7

PinestampRanch_EventScript_Order_11:
# 675 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_6
# 676 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 677 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
	goto PinestampRanch_EventScript_Order_10

PinestampRanch_EventScript_Order_13:
# 663 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_4
	return

PinestampRanch_EventScript_Order_16:
# 680 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_7
	return

PinestampRanch_EventScript_Order_19:
# 692 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_8
	goto PinestampRanch_EventScript_Order_18


PinestampRanch_EventScript_AskSend:
# 699 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_AskSend_Text_0, PinestampRanch_EventScript_AskSend_Text_1
	return


PinestampRanch_EventScript_BoardOrder::
# 705 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 706 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BoardOrder_2
# 709 "data/maps/PinestampRanch/scripts.pory"
	addvar VAR_0x8007, 1
# 710 "data/maps/PinestampRanch/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 711 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 712 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 713 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 714 "data/maps/PinestampRanch/scripts.pory"
	hidemonpic
	return

PinestampRanch_EventScript_BoardOrder_2:
	return


PinestampRanch_EventScript_Egg:
# 722 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 723 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 724 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_READY, PinestampRanch_EventScript_Egg_3
# 733 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_EGG, PinestampRanch_EventScript_Egg_4
# 741 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Egg_Text_5
PinestampRanch_EventScript_Egg_1:
	return

PinestampRanch_EventScript_Egg_3:
# 725 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_0
# 726 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 727 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_1, PinestampRanch_EventScript_Egg_Text_2, PinestampRanch_EventScript_Egg_Text_3
# 728 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Egg_6
# 730 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_7
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_4:
# 734 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_4
# 735 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 736 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_3, PinestampRanch_EventScript_Egg_Text_2
# 737 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_10
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_6:
# 729 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_7:
# 731 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_10:
# 738 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1


PinestampRanch_EventScript_Hatch:
# 748 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 749 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 750 "data/maps/PinestampRanch/scripts.pory"
	callnative EggHatchAtRanch
# 751 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 752 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 753 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 754 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hatch_Text_0
	return


PinestampRanch_EventScript_TakeEgg:
# 760 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeEggHere
# 761 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeEgg_2
# 766 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 767 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_TakeEgg_Text_1
# 768 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 769 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_TakeEgg_2:
# 762 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 763 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeEgg_Text_0
	return


PinestampRanch_EventScript_BuyFeed:
# 775 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 776 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 777 "data/maps/PinestampRanch/scripts.pory"
	callnative FarmShop_OpenFeed
# 778 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 779 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_14
	return


PinestampRanch_EventScript_Loan:
# 784 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 785 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 786 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_0, MSGBOX_NO_FIRST
# 787 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_Loan_2
# 797 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_3
PinestampRanch_EventScript_Loan_1:
# 799 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_Loan_2:
# 788 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PayLoanHere
# 789 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_eq PinestampRanch_EventScript_Loan_5
# 794 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_2
	goto PinestampRanch_EventScript_Loan_1

PinestampRanch_EventScript_Loan_5:
# 790 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 791 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 792 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_1
	goto PinestampRanch_EventScript_Loan_1


PinestampRanch_EventScript_DengRings::
# 806 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 807 "data/maps/PinestampRanch/scripts.pory"
	playse SE_POKENAV_CALL
# 808 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 809 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 810 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_FIRST_EGG, PinestampRanch_EventScript_DengRings_3
# 811 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_NO_FEED, PinestampRanch_EventScript_DengRings_4
# 812 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_PAIR_EGG, PinestampRanch_EventScript_DengRings_5
# 813 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_SHORT, PinestampRanch_EventScript_DengRings_6
# 819 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_StoreFull
PinestampRanch_EventScript_DengRings_1:
# 821 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 822 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 823 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_DengRings_3:
# 810 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_FirstEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_4:
# 811 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_NoFeed
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_5:
# 812 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_PairEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_6:
# 814 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne PinestampRanch_EventScript_DengRings_8
# 817 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_LoanShort
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_8:
# 815 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_HandsUnpaid
	goto PinestampRanch_EventScript_DengRings_1


PinestampRanch_EventScript_Animal::
# 854 "data/maps/PinestampRanch/scripts.pory"
	lock
# 855 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 856 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetAnimal
# 857 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 858 "data/maps/PinestampRanch/scripts.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 859 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 860 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HUNGRY, PinestampRanch_EventScript_Animal_3
# 861 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_FULL, PinestampRanch_EventScript_Animal_4
# 862 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_READY, PinestampRanch_EventScript_Animal_5
# 863 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_FEED, PinestampRanch_EventScript_Animal_6
# 864 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_BRUSH, PinestampRanch_EventScript_Animal_7
# 865 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HAPPY, PinestampRanch_EventScript_Animal_8
# 866 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_6
PinestampRanch_EventScript_Animal_1:
# 868 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 869 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 870 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 871 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampRanch_EventScript_Animal_11:
# 872 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampRanch_EventScript_Animal_12
# 883 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 884 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Animal_3:
# 860 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_0
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_4:
# 861 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_1
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_5:
# 862 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_2
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_6:
# 863 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_3
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_7:
# 864 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_4
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_8:
# 865 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_5
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_12:
# 873 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 874 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_TAKE
	goto_if_eq PinestampRanch_EventScript_Animal_15
PinestampRanch_EventScript_Animal_14:
# 877 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CareForHere
# 878 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_SayCare
# 879 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 880 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 881 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampRanch_EventScript_Animal_11

PinestampRanch_EventScript_Animal_15:
# 875 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_TakeAnimal
	goto PinestampRanch_EventScript_Animal_14


PinestampRanch_EventScript_SayCare:
# 890 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 891 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_ALREADY, PinestampRanch_EventScript_SayCare_3
# 897 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NO_FEED, PinestampRanch_EventScript_SayCare_4
# 899 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NOTHING, PinestampRanch_EventScript_SayCare_5
# 901 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_STORE_FULL, PinestampRanch_EventScript_SayCare_6
# 904 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_BAG_FULL, PinestampRanch_EventScript_SayCare_7
# 908 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_12
# 911 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_BRUSH
	goto_if_eq PinestampRanch_EventScript_SayCare_13
# 915 "data/maps/PinestampRanch/scripts.pory"
	playse SE_PIN
# 916 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_SayCare_17
# 919 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_9
PinestampRanch_EventScript_SayCare_1:
	return

PinestampRanch_EventScript_SayCare_3:
# 892 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_9
# 895 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_1
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_4:
# 898 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_2
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_5:
# 900 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_3
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_6:
# 902 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 903 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_4
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_7:
# 905 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 906 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_5
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_9:
# 893 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_0
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_12:
# 909 "data/maps/PinestampRanch/scripts.pory"
	playse SE_USE_ITEM
# 910 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_6
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_13:
# 912 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_CHARM
# 913 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_7
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_17:
# 917 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_8
	goto PinestampRanch_EventScript_SayCare_1


PinestampRanch_EventScript_TakeAnimal:
# 928 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTake
# 929 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_2
# 935 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_5
# 938 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_2, MSGBOX_YESNO
PinestampRanch_EventScript_TakeAnimal_4:
# 940 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_9
PinestampRanch_EventScript_TakeAnimal_8:
# 951 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 952 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_2:
# 930 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_0
# 931 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 932 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_5:
# 936 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_1, MSGBOX_YESNO
	goto PinestampRanch_EventScript_TakeAnimal_4

PinestampRanch_EventScript_TakeAnimal_9:
# 941 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 942 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 943 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeHere
# 944 "data/maps/PinestampRanch/scripts.pory"
	removeobject VAR_LAST_TALKED
# 945 "data/maps/PinestampRanch/scripts.pory"
	callnative UpdateFollowingPokemon
# 946 "data/maps/PinestampRanch/scripts.pory"
	playse SE_BALL_OPEN
# 947 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 948 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 949 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_3
	goto PinestampRanch_EventScript_TakeAnimal_8


PinestampRanch_EventScript_OpenHerd:
# 959 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 960 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHerdScreen
# 961 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 962 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenHerd_2
PinestampRanch_EventScript_OpenHerd_1:
	return

PinestampRanch_EventScript_OpenHerd_2:
# 963 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenHerd_1


PinestampRanch_EventScript_OpenPairs:
# 969 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 970 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenPairsScreen
# 971 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 972 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenPairs_2
PinestampRanch_EventScript_OpenPairs_1:
	return

PinestampRanch_EventScript_OpenPairs_2:
# 973 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenPairs_1


PinestampRanch_EventScript_Place::
# 979 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 980 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPlace
# 981 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 982 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BARN, PinestampRanch_EventScript_Place_3
# 986 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIN, PinestampRanch_EventScript_Place_4
# 988 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH, PinestampRanch_EventScript_Place_5
# 990 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY, PinestampRanch_EventScript_Place_6
# 992 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RAIN_BUTT, PinestampRanch_EventScript_Place_7
# 994 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MARKER, PinestampRanch_EventScript_Place_8
# 996 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SHUT_BARN, PinestampRanch_EventScript_Place_9
# 998 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY, PinestampRanch_EventScript_Place_10
# 1002 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_NEST, PinestampRanch_EventScript_Place_11
# 1004 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY_SIGN, PinestampRanch_EventScript_Place_12
# 1006 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE, PinestampRanch_EventScript_Place_13
# 1012 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE_SIGN, PinestampRanch_EventScript_Place_14
# 1014 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH2, PinestampRanch_EventScript_Place_15
# 1016 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY2, PinestampRanch_EventScript_Place_16
# 1018 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN2, PinestampRanch_EventScript_Place_17
# 1020 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_POND, PinestampRanch_EventScript_Place_18
# 1022 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN, PinestampRanch_EventScript_Place_19
# 1025 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_12
PinestampRanch_EventScript_Place_1:
# 1027 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1028 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_3:
# 983 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 984 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_4:
# 987 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_FillBin
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_5:
# 989 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_0
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_6:
# 991 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_1
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_7:
# 993 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_2
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_8:
# 995 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_3
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_9:
# 997 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_4
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_10:
# 999 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenPairs
# 1000 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_11:
# 1003 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Egg
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_12:
# 1005 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_5
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_13:
# 1007 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1008 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 1009 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
# 1010 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_14:
# 1013 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_6
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_15:
# 1015 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_7
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_16:
# 1017 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_8
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_17:
# 1019 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_9
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_18:
# 1021 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_10
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_19:
# 1023 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_11
	goto PinestampRanch_EventScript_Place_1


PinestampRanch_EventScript_FillBin:
# 1033 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 1034 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_2
# 1038 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_1, MSGBOX_YESNO
# 1039 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_FillBin_5
PinestampRanch_EventScript_FillBin_4:
	return

PinestampRanch_EventScript_FillBin_2:
# 1035 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_0
	return

PinestampRanch_EventScript_FillBin_5:
# 1040 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_FillBinHere
# 1041 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_7
# 1044 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 1045 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_3
	goto PinestampRanch_EventScript_FillBin_4

PinestampRanch_EventScript_FillBin_7:
# 1042 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_2
	goto PinestampRanch_EventScript_FillBin_4


PinestampRanch_EventScript_Sign::
# 1052 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 1053 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Sign_2
# 1056 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_1, MSGBOX_SIGN
PinestampRanch_EventScript_Sign_1:
	end

PinestampRanch_EventScript_Sign_2:
# 1054 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_0, MSGBOX_SIGN
	goto PinestampRanch_EventScript_Sign_1


PinestampRanch_EventScript_OpenRoad_Text_0:
# 19 "data/maps/PinestampRanch/scripts.pory"
	.string "You know, I've been thinking about that\n"
	.string "road to the west.\p"
	.string "There's a ranch at the end of it. My\n"
	.string "family kept it for a hundred years,\l"
	.string "until I was the only one left to do it.$"

PinestampRanch_EventScript_OpenRoad_Text_1:
# 20 "data/maps/PinestampRanch/scripts.pory"
	.string "Well, my cousin Deng's just moved back\n"
	.string "to town, and nobody knows more about\l"
	.string "farm Pokémon. All that's missing is\l"
	.string "somebody to do it with.\p"
	.string "So I said I'd ask you. How about it?\n"
	.string "Shall we open it up?$"

PinestampRanch_EventScript_OpenRoad_Text_2:
# 22 "data/maps/PinestampRanch/scripts.pory"
	.string "Have a think. Deng isn't going anywhere,\n"
	.string "and nor are the rocks.$"

PinestampRanch_EventScript_OpenRoad_Text_3:
# 25 "data/maps/PinestampRanch/scripts.pory"
	.string "I hoped you'd say that. DENG!\n"
	.string "{PLAYER} said yes!$"

PinestampRanch_EventScript_OpenRoad_Text_4:
# 38 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Phew! That's the last of the\n"
	.string "rocks. Hello! I'm Deng. You must be\l"
	.string "{PLAYER}.\p"
	.string "Uncle Seng never stops talking about\n"
	.string "you. “Best pak choi in Pinestamp”, he\l"
	.string "says.$"

PinestampRanch_EventScript_OpenRoad_Text_5:
# 39 "data/maps/PinestampRanch/scripts.pory"
	.string "SENG: I only said it the once.$"

PinestampRanch_EventScript_OpenRoad_Text_6:
# 40 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: I'll go on ahead and see if the\n"
	.string "barn's still standing. Come down the\l"
	.string "road when you're ready!$"

PinestampRanch_EventScript_OpenRoad_Text_7:
# 48 "data/maps/PinestampRanch/scripts.pory"
	.string "The road west is open!$"

PinestampRanch_EventScript_OpenRoad_Text_8:
# 51 "data/maps/PinestampRanch/scripts.pory"
	.string "SENG: The animals are Deng's business,\n"
	.string "so you'd better ask Deng about them.\l"
	.string "I'll stick to cabbages.$"

PinestampRanch_EventScript_Deng_Text_0:
# 83 "data/maps/PinestampRanch/scripts.pory"
	.string "Nothing in the bin, nothing in the store,\n"
	.string "and nothing in your purse? We've all\l"
	.string "been there.\p"
	.string "I've put some of my own feed in. Sell\n"
	.string "something before it runs out!$"

PinestampRanch_EventScript_Deng_Text_1:
# 87 "data/maps/PinestampRanch/scripts.pory"
	.string "Now that we've got milk, do you know how\n"
	.string "to make cheese?\p"
	.string "It's two pails to a cheese, and you'll\n"
	.string "want a kitchen. Don't hurry it. That's\l"
	.string "the only trick there is.$"

PinestampRanch_EventScript_Deng_Text_2:
# 89 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make farm\n"
	.string "cheese!$"

PinestampRanch_EventScript_Deng_Text_3:
# 100 "data/maps/PinestampRanch/scripts.pory"
	.string "The herd$"

PinestampRanch_EventScript_Deng_Text_4:
# 101 "data/maps/PinestampRanch/scripts.pory"
	.string "Buy feed$"

PinestampRanch_EventScript_Deng_Text_5:
# 104 "data/maps/PinestampRanch/scripts.pory"
	.string "The order$"

PinestampRanch_EventScript_Deng_Text_6:
# 106 "data/maps/PinestampRanch/scripts.pory"
	.string "The books$"

PinestampRanch_EventScript_Deng_Text_7:
# 109 "data/maps/PinestampRanch/scripts.pory"
	.string "Hired hands$"

PinestampRanch_EventScript_Deng_Text_8:
# 114 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery$"

PinestampRanch_EventScript_Deng_Text_9:
# 119 "data/maps/PinestampRanch/scripts.pory"
	.string "A bunkhouse$"

PinestampRanch_EventScript_Deng_Text_10:
# 124 "data/maps/PinestampRanch/scripts.pory"
	.string "Another paddock$"

PinestampRanch_EventScript_Deng_Text_11:
# 128 "data/maps/PinestampRanch/scripts.pory"
	.string "The loan$"

PinestampRanch_EventScript_Deng_Text_12:
# 130 "data/maps/PinestampRanch/scripts.pory"
	.string "How it works$"

PinestampRanch_EventScript_Deng_Text_13:
# 131 "data/maps/PinestampRanch/scripts.pory"
	.string "Goodbye$"

PinestampRanch_EventScript_Deng_Text_14:
# 165 "data/maps/PinestampRanch/scripts.pory"
	.string "Right, then. Back to work!$"

PinestampRanch_EventScript_OfferPaddock_Text_0:
# 173 "data/maps/PinestampRanch/scripts.pory"
	.string "Would you look at it! The barn's still\n"
	.string "standing. A bit of paint and it'll be as\l"
	.string "good as new.\p"
	.string "What we haven't got is a fence. And\n"
	.string "without a fence, what you've got isn't a\l"
	.string "ranch. It's a view.$"

PinestampRanch_EventScript_OfferPaddock_Text_1:
# 175 "data/maps/PinestampRanch/scripts.pory"
	.string "A paddock for six Pokémon comes to\n"
	.string "¥20,000.\p"
	.string "Or the bank will lend it to us: ¥1,100\n"
	.string "each market day, twenty times over. It\l"
	.string "comes out of the ranch's account, and\l"
	.string "if that's short one week, they'll wait.$"

PinestampRanch_EventScript_OfferPaddock_Text_2:
# 177 "data/maps/PinestampRanch/scripts.pory"
	.string "Pay ¥20,000$"

PinestampRanch_EventScript_OfferPaddock_Text_3:
# 177 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the loan$"

PinestampRanch_EventScript_OfferPaddock_Text_4:
# 177 "data/maps/PinestampRanch/scripts.pory"
	.string "Not yet$"

PinestampRanch_EventScript_OfferPaddock_Text_5:
# 183 "data/maps/PinestampRanch/scripts.pory"
	.string "No rush. I'll get on with the barn. Bring\n"
	.string "some Pokémon to look at next time, will\l"
	.string "you?$"

PinestampRanch_EventScript_OfferPaddock_Text_6:
# 192 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. There's always\n"
	.string "the loan, if you'd like to start today.$"

PinestampRanch_EventScript_OfferPaddock_Text_7:
# 196 "data/maps/PinestampRanch/scripts.pory"
	.string "¥20,000, then, all in one go. Shall we?$"

PinestampRanch_EventScript_OfferPaddock_Text_8:
# 198 "data/maps/PinestampRanch/scripts.pory"
	.string "¥1,100 each market day, twenty times\n"
	.string "over, then. Shall we?$"

PinestampRanch_EventScript_OfferPaddock_Text_9:
# 207 "data/maps/PinestampRanch/scripts.pory"
	.string "Then let's get some posts in the\n"
	.string "ground! Mind your feet.$"

PinestampRanch_EventScript_OfferPaddock_Text_10:
# 222 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER}'s first paddock!$"

PinestampRanch_EventScript_Lessons_Text_0:
# 236 "data/maps/PinestampRanch/scripts.pory"
	.string "A field of your own! And you've got me,\n"
	.string "too. I'll see that everybody gets their\l"
	.string "breakfast, up to six of them, as long as\l"
	.string "there's feed in the bin.$"

PinestampRanch_EventScript_Lessons_Text_1:
# 237 "data/maps/PinestampRanch/scripts.pory"
	.string "Here, take my number. If you're ever far\n"
	.string "away and wondering how they're all\l"
	.string "doing, just call.$"

PinestampRanch_EventScript_Lessons_Text_2:
# 240 "data/maps/PinestampRanch/scripts.pory"
	.string "Deng was added to the Rotom Phone's\n"
	.string "contacts!$"

PinestampRanch_EventScript_Lessons_Text_3:
# 245 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed, and look how they follow\n"
	.string "you about! They've made up their minds.\p"
	.string "Those two are yours now. Look after\n"
	.string "each other!$"

PinestampRanch_EventScript_Lessons_Text_4:
# 247 "data/maps/PinestampRanch/scripts.pory"
	.string "The pair of Wooloo are {PLAYER}'s now!$"

PinestampRanch_EventScript_Lessons_Text_5:
# 252 "data/maps/PinestampRanch/scripts.pory"
	.string "You rang! It's nice to know somebody's\n"
	.string "thinking of us.\p"
	.string "I've had a delivery, by the way. There\n"
	.string "was a bit too much, so I've put it in\l"
	.string "your bin.$"

PinestampRanch_EventScript_Lessons_Text_6:
# 255 "data/maps/PinestampRanch/scripts.pory"
	.string "Or I would have, but the bin's full! You\n"
	.string "hardly need it, do you?$"

PinestampRanch_EventScript_Lessons_Text_7:
# 258 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed put in the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Lessons_Text_8:
# 264 "data/maps/PinestampRanch/scripts.pory"
	.string "You sold it! The florist's been after\n"
	.string "wool like that for years.\p"
	.string "I made something out of the first bit\n"
	.string "we combed. It's for your cottage.$"

PinestampRanch_EventScript_Lessons_Text_9:
# 267 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received a Wool Rug! It's in\n"
	.string "the cottage's furniture catalogue.$"

PinestampRanch_EventScript_Lessons_Text_10:
# 270 "data/maps/PinestampRanch/scripts.pory"
	.string "And if you've wool to spare, stuff a\n"
	.string "cushion with it. Three fleeces each, at\l"
	.string "your work table. They sell for a good bit\l"
	.string "more than the wool does.$"

PinestampRanch_EventScript_Lessons_Text_11:
# 273 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make a wool\n"
	.string "cushion!$"

PinestampRanch_EventScript_Lessons_Text_12:
# 278 "data/maps/PinestampRanch/scripts.pory"
	.string "You made your own feed! That's it.\n"
	.string "That's the whole secret. The farm feeds\l"
	.string "the ranch, and the ranch pays for the\l"
	.string "farm.\p"
	.string "Try this, next time. A few carrots in\n"
	.string "with the wheat, and it goes more than\l"
	.string "twice as far.$"

PinestampRanch_EventScript_Lessons_Text_13:
# 281 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make better\n"
	.string "hay!$"

PinestampRanch_EventScript_Lessons_Text_14:
# 284 "data/maps/PinestampRanch/scripts.pory"
	.string "That's keeping them seen to. There's\n"
	.string "one thing left I'd like to show you,\l"
	.string "though.$"

PinestampRanch_EventScript_Lessons_Text_15:
# 288 "data/maps/PinestampRanch/scripts.pory"
	.string "You've hatched one! I've got something\n"
	.string "for you, but your Bag's full to bursting.\l"
	.string "Make a bit of room and come back, will\l"
	.string "you?$"

PinestampRanch_EventScript_Lessons_Text_16:
# 292 "data/maps/PinestampRanch/scripts.pory"
	.string "Look at that! There wasn't anybody\n"
	.string "there yesterday, and now there is. I\l"
	.string "never get tired of it.$"

PinestampRanch_EventScript_Lessons_Text_17:
# 294 "data/maps/PinestampRanch/scripts.pory"
	.string "Give that to one of a pair to hold, and\n"
	.string "the young one's likely to take after it\l"
	.string "in temper. It keeps the kind, too, if\l"
	.string "they're from far away.$"

PinestampRanch_EventScript_Lessons_Text_18:
# 295 "data/maps/PinestampRanch/scripts.pory"
	.string "People will be asking now, you know. If\n"
	.string "somebody wants a Pokémon like one of\l"
	.string "ours, they'll pin it up on the farm's\l"
	.string "notice board. Come and see me if you've\l"
	.string "got one to send.$"

PinestampRanch_EventScript_Lessons_Text_19:
# 298 "data/maps/PinestampRanch/scripts.pory"
	.string "Somebody to share the work with! It's a\n"
	.string "different place already, isn't it?\p"
	.string "I was clearing out the barn for them,\n"
	.string "and look what was under the old straw.\l"
	.string "It's only right that you have it.$"

PinestampRanch_EventScript_Lessons_Text_20:
# 301 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥3,000!$"

PinestampRanch_EventScript_Lessons_Text_21:
# 304 "data/maps/PinestampRanch/scripts.pory"
	.string "Anybody who's good at something gets\n"
	.string "better at it. Pay them well, and they'll\l"
	.string "get better faster.$"

PinestampRanch_EventScript_Lessons_Text_22:
# 307 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see those books. Wages paid, and\n"
	.string "there's still something left over?\l"
	.string "You've done it! The place pays for\l"
	.string "itself.\p"
	.string "I never managed that, you know. Not on\n"
	.string "my own.$"

PinestampRanch_EventScript_Lessons_Text_23:
# 310 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. But if you ever want a second\l"
	.string "paddock, I'll do it for half the price.\l"
	.string "¥6,000, and I'll bring my own hammer.$"

PinestampRanch_EventScript_Lessons_Text_24:
# 312 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. And as you've already paid for both\l"
	.string "the paddocks, here's half of the second\l"
	.string "one back.$"

PinestampRanch_EventScript_Lessons_Text_25:
# 314 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥6,000!$"

PinestampRanch_EventScript_Lessons_Text_26:
# 318 "data/maps/PinestampRanch/scripts.pory"
	.string "One thing, though. A place this size\n"
	.string "costs a bit to keep up. Paint, nails, the\l"
	.string "odd hinge. It's ¥500 each market day,\l"
	.string "out of the account.$"

PinestampRanch_EventScript_NextLesson_Text_0:
# 335 "data/maps/PinestampRanch/scripts.pory"
	.string "Now, the last thing. Let's see if the\n"
	.string "books can finish a market with more in\l"
	.string "them than they started with, wages and\l"
	.string "all.$"

PinestampRanch_EventScript_BreedLesson_Text_0:
# 342 "data/maps/PinestampRanch/scripts.pory"
	.string "You know what this place could do with?\n"
	.string "Some little ones!\p"
	.string "Tell me which two to put together, and\n"
	.string "I'll make them up a bed in the barn. They\l"
	.string "have to get along, mind. You can't argue\l"
	.string "them into it.$"

PinestampRanch_EventScript_BreedLesson_Text_1:
# 343 "data/maps/PinestampRanch/scripts.pory"
	.string "If they've both had their feed, there\n"
	.string "might be an egg in the morning. It needs\l"
	.string "a day in the straw, and then it's ready.\l"
	.string "I won't let it hatch until you're here to\l"
	.string "see it!$"

PinestampRanch_EventScript_BreedLesson_Text_2:
# 344 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave some room for it, that's all. An\n"
	.string "egg takes up a place, the same as\l"
	.string "anybody else.$"

PinestampRanch_EventScript_HandsLesson_Text_0:
# 350 "data/maps/PinestampRanch/scripts.pory"
	.string "How are you finding it? It's a lot for\n"
	.string "one person, the farm and the ranch. I\l"
	.string "should know. I'm nearly one person\l"
	.string "myself.\p"
	.string "Why don't you hire somebody? There are\n"
	.string "people in town who'd be glad of the\l"
	.string "work, and I know who's good at what.$"

PinestampRanch_EventScript_HandsLesson_Text_1:
# 351 "data/maps/PinestampRanch/scripts.pory"
	.string "Their wages come out of the ranch's\n"
	.string "account, so pay a bit into it first. Ask\l"
	.string "me for the books, or look on the shelf in\l"
	.string "your cottage.\p"
	.string "What you sell yourself still goes in\n"
	.string "your purse. The account's only for what\l"
	.string "the ranch does without you.$"

PinestampRanch_EventScript_HandsLesson_Text_2:
# 352 "data/maps/PinestampRanch/scripts.pory"
	.string "There's a spare bed for one in my loft.\n"
	.string "If you want more, we'll need somewhere\l"
	.string "for them to sleep.$"

PinestampRanch_EventScript_BringPair_Text_0:
# 358 "data/maps/PinestampRanch/scripts.pory"
	.string "Wait there a minute. I've got two\n"
	.string "friends for you to meet.$"

PinestampRanch_EventScript_BringPair_Text_1:
# 365 "data/maps/PinestampRanch/scripts.pory"
	.string "There! Two Wooloo. I brought them with\n"
	.string "me. You won't find any in the wild around\l"
	.string "here.\p"
	.string "Give them both some feed and a good\n"
	.string "brush, on the same day, and we'll see\l"
	.string "what they make of you.$"

PinestampRanch_EventScript_BringPair_Text_2:
# 366 "data/maps/PinestampRanch/scripts.pory"
	.string "I've put a bit of feed in the bin to\n"
	.string "start you off.$"

PinestampRanch_EventScript_Hint_Text_0:
# 376 "data/maps/PinestampRanch/scripts.pory"
	.string "I've got two friends for you to meet,\n"
	.string "but there isn't room for them both!\l"
	.string "Take somebody along with you, and then\l"
	.string "come and see me.$"

PinestampRanch_EventScript_Hint_Text_1:
# 379 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed both the Wooloo and brush them, on\n"
	.string "the same day. Just go into the paddock\l"
	.string "and say hello to them.$"

PinestampRanch_EventScript_Hint_Text_2:
# 381 "data/maps/PinestampRanch/scripts.pory"
	.string "Next time you're out of town, give me a\n"
	.string "ring. It's in your Rotom Phone, under\l"
	.string "CALL. I'll tell you how they all are.$"

PinestampRanch_EventScript_Hint_Text_3:
# 383 "data/maps/PinestampRanch/scripts.pory"
	.string "Wool next! When there's a fleece ready,\n"
	.string "collect it, then take it to the florist\l"
	.string "on market day. Wednesdays and\l"
	.string "Saturdays, mind.$"

PinestampRanch_EventScript_Hint_Text_4:
# 387 "data/maps/PinestampRanch/scripts.pory"
	.string "If you want to hire somebody, pay a bit\n"
	.string "into the account first. It's the books\l"
	.string "you'll want to look at.$"

PinestampRanch_EventScript_Hint_Text_5:
# 389 "data/maps/PinestampRanch/scripts.pory"
	.string "Have you seen who's looking for work?\n"
	.string "I'll show you. It's ¥800 to begin with.$"

PinestampRanch_EventScript_Hint_Text_6:
# 394 "data/maps/PinestampRanch/scripts.pory"
	.string "It doesn't count if there's nobody to\n"
	.string "pay! Hire somebody again, and let's see\l"
	.string "if the books come out ahead.$"

PinestampRanch_EventScript_Hint_Text_7:
# 396 "data/maps/PinestampRanch/scripts.pory"
	.string "We want a market that ends in profit,\n"
	.string "with the wages paid. Somebody on the\l"
	.string "stall would help, if there's plenty in\l"
	.string "the store.$"

PinestampRanch_EventScript_Hint_Text_8:
# 401 "data/maps/PinestampRanch/scripts.pory"
	.string "It's rocking about in there! Go on, go\n"
	.string "and see who it is.$"

PinestampRanch_EventScript_Hint_Text_9:
# 403 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg! It's keeping warm in the\n"
	.string "straw. Come back tomorrow, and it'll be\l"
	.string "ready.$"

PinestampRanch_EventScript_Hint_Text_10:
# 405 "data/maps/PinestampRanch/scripts.pory"
	.string "Pick two of them who get along. It's\n"
	.string "under PAIRS, when you look at the herd.\l"
	.string "Then keep them fed, and look in each\l"
	.string "morning.$"

PinestampRanch_EventScript_Hint_Text_11:
# 408 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed's only wheat, you know. If you grow\n"
	.string "some, you can make your own at the work\l"
	.string "table in your cottage.$"

PinestampRanch_EventScript_Tip_Text_0:
# 418 "data/maps/PinestampRanch/scripts.pory"
	.string "It's a bit quiet, isn't it? Leave a\n"
	.string "Pokémon or two here. Anything woolly,\l"
	.string "milky or good at laying eggs!$"

PinestampRanch_EventScript_Tip_Text_1:
# 420 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty! Nobody makes\n"
	.string "anything on an empty stomach.$"

PinestampRanch_EventScript_Tip_Text_2:
# 422 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} didn't get anything to\n"
	.string "eat yesterday. Go and see to that\l"
	.string "first, would you?$"

PinestampRanch_EventScript_Tip_Text_3:
# 424 "data/maps/PinestampRanch/scripts.pory"
	.string "There isn't enough in the account, so\n"
	.string "{STR_VAR_1} stayed at home. Pay\l"
	.string "some in, and I'll send word.$"

PinestampRanch_EventScript_Tip_Text_4:
# 426 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more! Go\n"
	.string "and collect it, or it'll go to waste.$"

PinestampRanch_EventScript_Tip_Text_5:
# 428 "data/maps/PinestampRanch/scripts.pory"
	.string "We're nearly out of feed. I'd top the bin\n"
	.string "up if I were you.$"

PinestampRanch_EventScript_Tip_Text_6:
# 430 "data/maps/PinestampRanch/scripts.pory"
	.string "Ready for you to collect:\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_Tip_Text_7:
# 432 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg rocking about in the\n"
	.string "straw! It's ready when you are.$"

PinestampRanch_EventScript_Tip_Text_8:
# 434 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg keeping warm in the\n"
	.string "straw. It should be ready tomorrow.$"

PinestampRanch_EventScript_Tip_Text_9:
# 436 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} hasn't had a brush\n"
	.string "today. The better they know you, the\l"
	.string "more they make!$"

PinestampRanch_EventScript_Tip_Text_10:
# 438 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed and happy, the lot of them.\n"
	.string "You've a gift for this.$"

PinestampRanch_EventScript_HowItWorks_Text_0:
# 444 "data/maps/PinestampRanch/scripts.pory"
	.string "Bring me Pokémon that like farm life.\n"
	.string "Wooloo and Mareep for wool, Miltank and\l"
	.string "Skiddo for milk, Chansey for eggs.\p"
	.string "Combee make Honey, and Lechonk dig up\n"
	.string "mushrooms. Those go straight into your\l"
	.string "Bag.$"

PinestampRanch_EventScript_HowItWorks_Text_1:
# 445 "data/maps/PinestampRanch/scripts.pory"
	.string "Tell me at the barn who's staying and\n"
	.string "who's going. They're still yours, and you\l"
	.string "can take them along whenever you like.\l"
	.string "Nothing about them changes, except\l"
	.string "that they'll know you better.$"

PinestampRanch_EventScript_HowItWorks_Text_2:
# 446 "data/maps/PinestampRanch/scripts.pory"
	.string "Each of them eats one feed a day, out\n"
	.string "of the bin. I'll feed six for you. Brush\l"
	.string "them when you can!\p"
	.string "A hungry one doesn't make anything, and\n"
	.string "sulks a bit. But it won't run off.$"

PinestampRanch_EventScript_HowItWorks_Text_3:
# 447 "data/maps/PinestampRanch/scripts.pory"
	.string "The stars are how good they are at it.\n"
	.string "They're born with some of that, and the\l"
	.string "rest is how well they know you.\p"
	.string "A Lillipup or a Growlithe is worth\n"
	.string "having, too. With one of those about,\l"
	.string "you can collect from everybody at once.$"

PinestampRanch_EventScript_HowItWorks_Text_4:
# 450 "data/maps/PinestampRanch/scripts.pory"
	.string "As for eggs, it's just like a day care. A\n"
	.string "pair that get along might have one each\l"
	.string "morning, if they've both eaten and\l"
	.string "there's room for it.\p"
	.string "What's in it takes after the two of\n"
	.string "them. Ditto's no use for wool, but it\l"
	.string "gets along with nearly anybody.$"

PinestampRanch_EventScript_HowItWorks_Text_5:
# 451 "data/maps/PinestampRanch/scripts.pory"
	.string "It takes a day, and then it waits for\n"
	.string "you. The little one starts work two days\l"
	.string "after that. Or take the egg with you,\l"
	.string "and walk it yourself.$"

PinestampRanch_EventScript_HowItWorks_Text_6:
# 454 "data/maps/PinestampRanch/scripts.pory"
	.string "If you hire somebody, you choose what\n"
	.string "they do. Field hands pick, water and sow\l"
	.string "the same again. Stock hands see to the\l"
	.string "animals. Stall keepers sell for you on\l"
	.string "market days.\p"
	.string "They're not quite as good at it as you\n"
	.string "are, but they don't go wandering off\l"
	.string "round Tosa.$"

PinestampRanch_EventScript_HowItWorks_Text_7:
# 455 "data/maps/PinestampRanch/scripts.pory"
	.string "They're paid every market day, out of\n"
	.string "the account. If there isn't enough,\l"
	.string "they stay at home until there is.\l"
	.string "Nobody here works for nothing, but\l"
	.string "nobody walks out, either.$"

PinestampRanch_EventScript_Build_Text_0:
# 466 "data/maps/PinestampRanch/scripts.pory"
	.string "A bunkhouse, next to the barn? Three\n"
	.string "beds, a stove, and a door that shuts.\l"
	.string "You could have three people here at\l"
	.string "once.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_1:
# 468 "data/maps/PinestampRanch/scripts.pory"
	.string "Another paddock? There's room to the\n"
	.string "west. Six more places, and a pond this\l"
	.string "time!\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_2:
# 474 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. It isn't going anywhere.$"

PinestampRanch_EventScript_Build_Text_3:
# 481 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. It'll keep!$"

PinestampRanch_EventScript_Build_Text_4:
# 484 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! Stand back, and mind your toes.$"

PinestampRanch_EventScript_Build_Text_5:
# 500 "data/maps/PinestampRanch/scripts.pory"
	.string "The bunkhouse is built! There's room for\n"
	.string "three hands now.$"

PinestampRanch_EventScript_Build_Text_6:
# 502 "data/maps/PinestampRanch/scripts.pory"
	.string "The second paddock's ready! There's\n"
	.string "room for six more now.$"

PinestampRanch_EventScript_Hands_Text_0:
# 520 "data/maps/PinestampRanch/scripts.pory"
	.string "Hire {STR_VAR_1}? It's ¥{STR_VAR_2} now and every\nmarket day, out of the account.$"

PinestampRanch_EventScript_Hands_Text_1:
# 527 "data/maps/PinestampRanch/scripts.pory"
	.string "Let {STR_VAR_1} go? You can always\n"
	.string "ask again.$"

PinestampRanch_EventScript_Hands_Text_2:
# 537 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went back to town.$"

PinestampRanch_EventScript_Hire_Text_0:
# 563 "data/maps/PinestampRanch/scripts.pory"
	.string "It didn't work out with {STR_VAR_1}\n"
	.string "just now.$"

PinestampRanch_EventScript_Hire_Text_1:
# 570 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} works at the ranch now!$"

PinestampRanch_EventScript_Hand_Text_0:
# 584 "data/maps/PinestampRanch/scripts.pory"
	.string "The beds are done for today. I was up\n"
	.string "before the Pidgey!\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_1:
# 586 "data/maps/PinestampRanch/scripts.pory"
	.string "They've been good as gold today. Well,\n"
	.string "nearly all of them.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_2:
# 588 "data/maps/PinestampRanch/scripts.pory"
	.string "I'm counting what's in the store before\n"
	.string "the next market.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_3:
# 591 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see$"

PinestampRanch_EventScript_Hand_Text_4:
# 591 "data/maps/PinestampRanch/scripts.pory"
	.string "No, thanks$"

PinestampRanch_EventScript_BuyHatchery_Text_0:
# 603 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery? There's a spot west of the\n"
	.string "barn, by the trees. With a shed of its\l"
	.string "own, we could look after two pairs at\l"
	.string "once.\p"
	.string "It comes to ¥12,000. Shall I start?$"

PinestampRanch_EventScript_BuyHatchery_Text_1:
# 606 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. One pair's plenty to be\n"
	.string "going on with.$"

PinestampRanch_EventScript_BuyHatchery_Text_2:
# 616 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! I've got the planks already. I\n"
	.string "was hoping you'd say that.$"

PinestampRanch_EventScript_BuyHatchery_Text_3:
# 631 "data/maps/PinestampRanch/scripts.pory"
	.string "The hatchery's built! There's room for\n"
	.string "two pairs now.$"

PinestampRanch_EventScript_Order_Text_0:
# 642 "data/maps/PinestampRanch/scripts.pory"
	.string "Nobody's asking for anybody just now.$"

PinestampRanch_EventScript_Order_Text_1:
# 648 "data/maps/PinestampRanch/scripts.pory"
	.string "Have we got one like that? You show me\n"
	.string "which.$"

PinestampRanch_EventScript_Order_Text_2:
# 654 "data/maps/PinestampRanch/scripts.pory"
	.string "No hurry! It'll stay up on the board\n"
	.string "until they find somebody else.$"

PinestampRanch_EventScript_Order_Text_3:
# 659 "data/maps/PinestampRanch/scripts.pory"
	.string "Hang on! {STR_VAR_1} is shiny! You\n"
	.string "might never see another. Really send\l"
	.string "it?$"

PinestampRanch_EventScript_Order_Text_4:
# 663 "data/maps/PinestampRanch/scripts.pory"
	.string "Phew. I'd have cried.$"

PinestampRanch_EventScript_Order_Text_5:
# 671 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1}, for {STR_VAR_3}?\n"
	.string "They'll pay ¥{STR_VAR_2}.$"

PinestampRanch_EventScript_Order_Text_6:
# 675 "data/maps/PinestampRanch/scripts.pory"
	.string "You won't get {STR_VAR_1} back, you\n"
	.string "know. Are you quite sure?$"

PinestampRanch_EventScript_Order_Text_7:
# 680 "data/maps/PinestampRanch/scripts.pory"
	.string "I don't blame you. {STR_VAR_1} can\n"
	.string "stay right here.$"

PinestampRanch_EventScript_Order_Text_8:
# 692 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went off without a\n"
	.string "backward glance. It's going to be spoilt\l"
	.string "rotten.\p"
	.string "They paid ¥{STR_VAR_2}, and it's\n"
	.string "gone in the ranch's account.$"

PinestampRanch_EventScript_AskSend_Text_0:
# 699 "data/maps/PinestampRanch/scripts.pory"
	.string "Yes$"

PinestampRanch_EventScript_AskSend_Text_1:
# 699 "data/maps/PinestampRanch/scripts.pory"
	.string "No$"

PinestampRanch_EventScript_Egg_Text_0:
# 725 "data/maps/PinestampRanch/scripts.pory"
	.string "The egg's rocking about!\n"
	.string "It looks ready to hatch.$"

PinestampRanch_EventScript_Egg_Text_1:
# 727 "data/maps/PinestampRanch/scripts.pory"
	.string "Watch it hatch$"

PinestampRanch_EventScript_Egg_Text_2:
# 727 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the egg$"

PinestampRanch_EventScript_Egg_Text_3:
# 727 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave it$"

PinestampRanch_EventScript_Egg_Text_4:
# 734 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg, snug in the straw.\n"
	.string "It should hatch tomorrow.$"

PinestampRanch_EventScript_Egg_Text_5:
# 741 "data/maps/PinestampRanch/scripts.pory"
	.string "Clean straw, with a hollow in the middle.\n"
	.string "All it needs is an egg.$"

PinestampRanch_EventScript_Hatch_Text_0:
# 754 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has joined the herd! It\n"
	.string "can start work in two days' time.$"

PinestampRanch_EventScript_TakeEgg_Text_0:
# 763 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for an\n"
	.string "egg.$"

PinestampRanch_EventScript_TakeEgg_Text_1:
# 767 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} took the egg.\n"
	.string "It's lovely and warm.$"

PinestampRanch_EventScript_Loan_Text_0:
# 786 "data/maps/PinestampRanch/scripts.pory"
	.string "Payments left: {STR_VAR_1}. One\n"
	.string "goes out of the ranch's account each\l"
	.string "market day.\p"
	.string "Pay the rest off now, for\n"
	.string "¥{STR_VAR_2} from your purse?$"

PinestampRanch_EventScript_Loan_Text_1:
# 792 "data/maps/PinestampRanch/scripts.pory"
	.string "That's that! Every post in that fence\n"
	.string "is yours.$"

PinestampRanch_EventScript_Loan_Text_2:
# 794 "data/maps/PinestampRanch/scripts.pory"
	.string "Not quite enough. Never mind! A bit at a\n"
	.string "time does it.$"

PinestampRanch_EventScript_Loan_Text_3:
# 797 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. A bit at a time does it.$"

PinestampRanch_EventScript_Animal_Text_0:
# 860 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} gives you a long, hungry\n"
	.string "look.$"

PinestampRanch_EventScript_Animal_Text_1:
# 861 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more!\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_2:
# 862 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks proud of itself.\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_3:
# 863 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} sniffs at your pockets.\n"
	.string "It'd like something to eat.$"

PinestampRanch_EventScript_Animal_Text_4:
# 864 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} leans against you. It'd\n"
	.string "love a good brush.$"

PinestampRanch_EventScript_Animal_Text_5:
# 865 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is delighted to see you!$"

PinestampRanch_EventScript_Animal_Text_6:
# 866 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks quite at home\n"
	.string "here.$"

PinestampRanch_EventScript_SayCare_Text_0:
# 893 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has already eaten\n"
	.string "today. It doesn't want any more.$"

PinestampRanch_EventScript_SayCare_Text_1:
# 895 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is already as smooth as\n"
	.string "it's going to get today.$"

PinestampRanch_EventScript_SayCare_Text_2:
# 898 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty. Deng sells feed,\n"
	.string "or you can make your own from wheat.$"

PinestampRanch_EventScript_SayCare_Text_3:
# 900 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing to collect just now.$"

PinestampRanch_EventScript_SayCare_Text_4:
# 903 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the farm store.\n"
	.string "It'll have to wait.$"

PinestampRanch_EventScript_SayCare_Text_5:
# 906 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the Bag. It'll\n"
	.string "have to wait.$"

PinestampRanch_EventScript_SayCare_Text_6:
# 910 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} ate every last bit!$"

PinestampRanch_EventScript_SayCare_Text_7:
# 913 "data/maps/PinestampRanch/scripts.pory"
	.string "You gave {STR_VAR_1} a good brush.\n"
	.string "It wriggled with joy!$"

PinestampRanch_EventScript_SayCare_Text_8:
# 917 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}!$"

PinestampRanch_EventScript_SayCare_Text_9:
# 919 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}. There\n"
	.string "wasn't room for the rest.$"

PinestampRanch_EventScript_TakeAnimal_Text_0:
# 930 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_TakeAnimal_Text_1:
# 936 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along? You'll\n"
	.string "collect what it's made first, and\l"
	.string "anything that doesn't fit will be left\l"
	.string "behind.$"

PinestampRanch_EventScript_TakeAnimal_Text_2:
# 938 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along with you?$"

PinestampRanch_EventScript_TakeAnimal_Text_3:
# 949 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} joined your party!$"

PinestampRanch_EventScript_Place_Text_0:
# 989 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and a few bits of hay\n"
	.string "floating in it.$"

PinestampRanch_EventScript_Place_Text_1:
# 991 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay to nibble at between\n"
	.string "meals. Somebody's been using it as a\l"
	.string "pillow.$"

PinestampRanch_EventScript_Place_Text_2:
# 993 "data/maps/PinestampRanch/scripts.pory"
	.string "A rain butt. It's nearly full. This is\n"
	.string "Pinestamp, after all.$"

PinestampRanch_EventScript_Place_Text_3:
# 995 "data/maps/PinestampRanch/scripts.pory"
	.string "A stake with a bit of string on it.\n"
	.string "“Paddock goes here! Deng”$"

PinestampRanch_EventScript_Place_Text_4:
# 997 "data/maps/PinestampRanch/scripts.pory"
	.string "A big old barn. You can hear Deng's\n"
	.string "broom has been busy, but there's nobody\l"
	.string "living here yet.$"

PinestampRanch_EventScript_Place_Text_5:
# 1005 "data/maps/PinestampRanch/scripts.pory"
	.string "“Hatchery. Quiet, please!”\n"
	.string "There's a little egg painted on it.$"

PinestampRanch_EventScript_Place_Text_6:
# 1013 "data/maps/PinestampRanch/scripts.pory"
	.string "“Bunkhouse. Boots off!”\n"
	.string "There's a little bed painted on it.$"

PinestampRanch_EventScript_Place_Text_7:
# 1015 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and somebody's hoofprint\n"
	.string "on the rim.$"

PinestampRanch_EventScript_Place_Text_8:
# 1017 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay. It's the good stuff, from\n"
	.string "the top of the pile.$"

PinestampRanch_EventScript_Place_Text_9:
# 1019 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut this gate, too!”\n"
	.string "There isn't a gate here, either.$"

PinestampRanch_EventScript_Place_Text_10:
# 1021 "data/maps/PinestampRanch/scripts.pory"
	.string "The water's clear and cold. Something\n"
	.string "small and quick darts away.$"

PinestampRanch_EventScript_Place_Text_11:
# 1023 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut the gate!”\n"
	.string "There isn't a gate.$"

PinestampRanch_EventScript_Place_Text_12:
# 1025 "data/maps/PinestampRanch/scripts.pory"
	.string "A bale of hay, taller than you are.$"

PinestampRanch_EventScript_FillBin_Text_0:
# 1035 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "There's none in the farm store to fill it\n"
	.string "up with. Deng sells it, or you can make it\l"
	.string "from wheat.$"

PinestampRanch_EventScript_FillBin_Text_1:
# 1038 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "Fill it up from the farm store? There's\n"
	.string "{STR_VAR_2} in there.$"

PinestampRanch_EventScript_FillBin_Text_2:
# 1042 "data/maps/PinestampRanch/scripts.pory"
	.string "The bin's already full to the brim.$"

PinestampRanch_EventScript_FillBin_Text_3:
# 1045 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed added to the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Sign_Text_0:
# 1054 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "Somebody's just wiped the moss off.$"

PinestampRanch_EventScript_Sign_Text_1:
# 1056 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "“{PLAYER} and Deng”$"

PinestampRanch_Text_FirstEgg::
# 827 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! It's Deng, at\n"
	.string "the ranch. We've got an egg! Our\l"
	.string "very first one!\p"
	.string "It's still warm. Come and see!\n"
	.string "Well, when you're passing.$"

PinestampRanch_Text_PairEgg::
# 831 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! There's an\n"
	.string "egg! Not one of Chansey's. This\l"
	.string "one's got somebody in it!\p"
	.string "Give it a day in the straw. I'll\n"
	.string "make it wait until you're here to\l"
	.string "see it hatch.$"

PinestampRanch_Text_NoFeed::
# 835 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. The feed bin's empty!\p"
	.string "They'll be all right, but\n"
	.string "nobody's going to make anything\l"
	.string "until there's something in it.\l"
	.string "Could you see to it?$"

PinestampRanch_Text_HandsUnpaid::
# 839 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. There wasn't enough in the\l"
	.string "account for the wages, so I've\l"
	.string "sent {STR_VAR_1} home.\p"
	.string "Pay some in when you can. The\n"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_LoanShort::
# 843 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng.\n"
	.string "There isn't enough in the\l"
	.string "ranch's account for the next\l"
	.string "payment on the loan.\p"
	.string "It's all right, they'll wait. But\n"
	.string "pay some in when you can! The\l"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_StoreFull::
# 847 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng. The\n"
	.string "farm store's full of\l"
	.string "{STR_VAR_1}! There isn't\l"
	.string "room for any more.\p"
	.string "You'd better sell some before\n"
	.string "you pick or collect anything\l"
	.string "else.$"
