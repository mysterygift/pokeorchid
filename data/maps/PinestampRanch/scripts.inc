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
PinestampRanch_EventScript_OfferPaddock_6:
# 197 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 198 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_7
# 199 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 200 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 201 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 202 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 203 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 204 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 205 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 206 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 207 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 208 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 209 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyPaddockHere
# 210 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 211 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 212 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 213 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_8
# 214 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 215 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 216 "data/maps/PinestampRanch/scripts.pory"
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
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_9
	goto PinestampRanch_EventScript_OfferPaddock_6

PinestampRanch_EventScript_OfferPaddock_9:
# 191 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 192 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_6
# 193 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return


PinestampRanch_EventScript_Lessons:
# 222 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
PinestampRanch_EventScript_Lessons_2:
# 223 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_DONE
	goto_if_eq PinestampRanch_EventScript_Lessons_3
	return

PinestampRanch_EventScript_Lessons_3:
# 224 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 225 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PADDOCK, PinestampRanch_EventScript_Lessons_7
# 234 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Lessons_8
# 241 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Lessons_9
# 253 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Lessons_10
# 267 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_Lessons_11
# 276 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Lessons_12
# 287 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Lessons_13
# 296 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Lessons_14
PinestampRanch_EventScript_Lessons_5:
# 311 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_NextLesson
# 312 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
	goto PinestampRanch_EventScript_Lessons_2

PinestampRanch_EventScript_Lessons_7:
# 226 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PADDOCK
# 227 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_0
# 228 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_1
# 229 "data/maps/PinestampRanch/scripts.pory"
	setflag FLAG_PINESTAMP_DENG_PHONE
# 230 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 231 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_2
# 232 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 233 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_8:
# 235 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_CARE
# 236 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_3
# 237 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 238 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_4
# 239 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 240 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_9:
# 242 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PHONE
# 243 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_5
# 244 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveWeeksFeed
# 245 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Lessons_15
# 248 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 249 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_7
# 250 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 251 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_10:
# 254 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_WOOL
# 255 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_8
# 256 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveRug
# 257 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 258 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_9
# 259 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 260 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 261 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_10
# 262 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnCushions
# 263 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 264 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_11
# 265 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 266 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_11:
# 268 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_FEED
# 269 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_12
# 270 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnHay
# 271 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 272 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_13
# 273 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 274 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 275 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_14
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_12:
# 277 "data/maps/PinestampRanch/scripts.pory"
	checkitemspace ITEM_EVERSTONE
# 278 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Lessons_19
# 282 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BREED
# 283 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_16
# 284 "data/maps/PinestampRanch/scripts.pory"
	giveitem ITEM_EVERSTONE
# 285 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_17
# 286 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_18
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_13:
# 288 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_HANDS
# 289 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_19
# 290 "data/maps/PinestampRanch/scripts.pory"
	addmoney 3000
# 291 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 292 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_20
# 293 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 294 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 295 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_21
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_14:
# 297 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BOOKS
# 298 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_22
# 299 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NoteLastLesson
# 300 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Lessons_22
# 303 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_24
# 304 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 305 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_25
# 306 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 307 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
PinestampRanch_EventScript_Lessons_21:
# 309 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_26
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_15:
# 246 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_6
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_19:
# 279 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_15
	return

PinestampRanch_EventScript_Lessons_22:
# 301 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_23
	goto PinestampRanch_EventScript_Lessons_21


PinestampRanch_EventScript_NextLesson:
# 318 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NextQuest
# 319 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 320 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_NextLesson_3
# 321 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_NextLesson_4
# 322 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_NextLesson_5
# 323 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_NextLesson_6
# 324 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_NextLesson_7
PinestampRanch_EventScript_NextLesson_1:
	return

PinestampRanch_EventScript_NextLesson_3:
# 320 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_CARE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_4:
# 321 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PHONE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_5:
# 322 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_WOOL
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_6:
# 323 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_FEED
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_7:
# 325 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BOOKS
# 326 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_NextLesson_Text_0
	goto PinestampRanch_EventScript_NextLesson_1


PinestampRanch_EventScript_BreedLesson:
# 333 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_0
# 334 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_1
# 335 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_2
# 336 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BREED
	return


PinestampRanch_EventScript_HandsLesson:
# 341 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_0
# 342 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_1
# 343 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_2
# 344 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_HANDS
	return


PinestampRanch_EventScript_BringPair:
# 349 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_0
# 350 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 351 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 352 "data/maps/PinestampRanch/scripts.pory"
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
# 353 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 354 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BringPairHere
# 355 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 356 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_1
# 357 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_2
	return


PinestampRanch_EventScript_Hint:
# 363 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 364 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Hint_3
# 371 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Hint_4
# 373 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Hint_5
# 375 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Hint_6
# 382 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Hint_7
# 389 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Hint_8
# 399 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_11
PinestampRanch_EventScript_Hint_1:
	return

PinestampRanch_EventScript_Hint_3:
# 365 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 366 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Hint_11
# 370 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_1
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_4:
# 372 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_2
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_5:
# 374 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_3
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_6:
# 376 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 377 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Hint_13
# 380 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_5
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_7:
# 383 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 384 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hint_16
# 387 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_7
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_8:
# 390 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 391 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_READY
	goto_if_eq PinestampRanch_EventScript_Hint_19
# 393 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_EGG
	goto_if_eq PinestampRanch_EventScript_Hint_20
# 396 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_10
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_11:
# 367 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_0
	return

PinestampRanch_EventScript_Hint_13:
# 378 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_4
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_16:
# 385 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_6
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_19:
# 392 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_8
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_20:
# 394 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_9
	goto PinestampRanch_EventScript_Hint_1


PinestampRanch_EventScript_Tip:
# 406 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTip
# 407 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 408 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NOBODY, PinestampRanch_EventScript_Tip_3
# 410 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NO_FEED, PinestampRanch_EventScript_Tip_4
# 412 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_HUNGRY, PinestampRanch_EventScript_Tip_5
# 414 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_AWAY, PinestampRanch_EventScript_Tip_6
# 416 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_FULL, PinestampRanch_EventScript_Tip_7
# 418 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_LOW_FEED, PinestampRanch_EventScript_Tip_8
# 420 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_READY, PinestampRanch_EventScript_Tip_9
# 422 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG_READY, PinestampRanch_EventScript_Tip_10
# 424 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG, PinestampRanch_EventScript_Tip_11
# 426 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_BRUSH, PinestampRanch_EventScript_Tip_12
# 429 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_10
PinestampRanch_EventScript_Tip_1:
	return

PinestampRanch_EventScript_Tip_3:
# 409 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_0
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_4:
# 411 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_1
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_5:
# 413 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_2
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_6:
# 415 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_3
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_7:
# 417 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_8:
# 419 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_5
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_9:
# 421 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_6
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_10:
# 423 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_7
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_11:
# 425 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_8
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_12:
# 427 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_9
	goto PinestampRanch_EventScript_Tip_1


PinestampRanch_EventScript_HowItWorks:
# 435 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_0
# 436 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_1
# 437 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_2
# 438 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_3
# 439 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 440 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_BREED
	goto_if_ge PinestampRanch_EventScript_HowItWorks_2
PinestampRanch_EventScript_HowItWorks_1:
# 444 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_ge PinestampRanch_EventScript_HowItWorks_5
PinestampRanch_EventScript_HowItWorks_4:
	return

PinestampRanch_EventScript_HowItWorks_2:
# 441 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_4
# 442 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_5
	goto PinestampRanch_EventScript_HowItWorks_1

PinestampRanch_EventScript_HowItWorks_5:
# 445 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_6
# 446 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_7
	goto PinestampRanch_EventScript_HowItWorks_4


PinestampRanch_EventScript_Build:
# 453 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 454 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 455 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 456 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
	goto_if_eq PinestampRanch_EventScript_Build_2
# 459 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_1
PinestampRanch_EventScript_Build_1:
# 461 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 462 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 463 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Build_6
# 468 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 469 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 470 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 471 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Build_9
# 475 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_4
# 476 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 477 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 478 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 479 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 480 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 481 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 482 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 483 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 484 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 485 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 486 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 487 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 488 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 489 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 490 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
	goto_if_eq PinestampRanch_EventScript_Build_12
# 493 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_6
PinestampRanch_EventScript_Build_11:
# 495 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 496 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Build_2:
# 457 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_0
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_6:
# 464 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 465 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_2
	return

PinestampRanch_EventScript_Build_9:
# 472 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_3
	return

PinestampRanch_EventScript_Build_12:
# 491 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_5
	goto PinestampRanch_EventScript_Build_11


PinestampRanch_EventScript_Hands:
# 504 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 505 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 506 "data/maps/PinestampRanch/scripts.pory"
	waitstate
PinestampRanch_EventScript_Hands_2:
# 507 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CLOSED
	goto_if_ne PinestampRanch_EventScript_Hands_3
	return

PinestampRanch_EventScript_Hands_3:
# 508 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 509 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 510 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HIRE
	goto_if_eq PinestampRanch_EventScript_Hands_6
# 518 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_1
# 519 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 520 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 521 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_11
PinestampRanch_EventScript_Hands_5:
# 532 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 533 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 534 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 535 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 536 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Hands_2

PinestampRanch_EventScript_Hands_6:
# 511 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_0
# 512 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 513 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 514 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_9
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_9:
# 515 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hire
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_11:
# 522 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 523 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 524 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 525 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LetGoHere
# 526 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 527 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 528 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hands_Text_2
	return


PinestampRanch_EventScript_Hire:
# 543 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 544 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 545 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 546 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_HireHere
# 547 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 548 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 549 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 550 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 551 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, RANCH_HIRE_DONE
	goto_if_ne PinestampRanch_EventScript_Hire_2
# 557 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 558 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 559 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 560 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 561 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hire_Text_1
# 562 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 563 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Hire_2:
# 552 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 553 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 554 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hire_Text_0
	return


PinestampRanch_EventScript_Hand::
# 569 "data/maps/PinestampRanch/scripts.pory"
	lock
# 570 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 571 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetHandHere
# 572 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8004
# 573 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 574 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_FIELD, PinestampRanch_EventScript_Hand_3
# 576 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_STOCK, PinestampRanch_EventScript_Hand_4
# 579 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_2
PinestampRanch_EventScript_Hand_1:
# 581 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 582 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Hand_Text_3, PinestampRanch_EventScript_Hand_Text_4
# 583 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 584 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hand_7
PinestampRanch_EventScript_Hand_6:
# 588 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Hand_3:
# 575 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_0
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_4:
# 577 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_1
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_7:
# 585 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8008
# 586 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Hand_6


PinestampRanch_EventScript_BuyHatchery:
# 593 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 594 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_0, MSGBOX_YESNO
# 595 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_2
# 600 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 12000
# 601 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_5
# 606 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 607 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_2
# 608 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 609 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 610 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 611 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 612 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 613 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 614 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 615 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 616 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 617 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 618 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 619 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 620 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 621 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 622 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyHatchery_Text_3
# 623 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 624 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_BuyHatchery_2:
# 596 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 597 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_1
	return

PinestampRanch_EventScript_BuyHatchery_5:
# 602 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 603 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_3
	return


PinestampRanch_EventScript_Order:
# 631 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 632 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Order_2
# 636 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 637 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 638 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 639 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_1
# 640 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 641 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 642 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenOrderScreen
# 643 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 644 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CHOSE
	goto_if_ne PinestampRanch_EventScript_Order_5
# 648 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 649 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_8
PinestampRanch_EventScript_Order_7:
# 658 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 659 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 660 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 661 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 662 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_5
# 663 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 664 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 665 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Order_11
PinestampRanch_EventScript_Order_10:
# 670 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_16
# 674 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 675 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 676 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_SellToOrderHere
# 677 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 678 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 679 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 680 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 681 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 682 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_19
PinestampRanch_EventScript_Order_18:
	return

PinestampRanch_EventScript_Order_2:
# 633 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_0
	return

PinestampRanch_EventScript_Order_5:
# 645 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_2
	return

PinestampRanch_EventScript_Order_8:
# 650 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_3
# 651 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 652 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 653 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_13
	goto PinestampRanch_EventScript_Order_7

PinestampRanch_EventScript_Order_11:
# 666 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_6
# 667 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 668 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
	goto PinestampRanch_EventScript_Order_10

PinestampRanch_EventScript_Order_13:
# 654 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_4
	return

PinestampRanch_EventScript_Order_16:
# 671 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_7
	return

PinestampRanch_EventScript_Order_19:
# 683 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_8
	goto PinestampRanch_EventScript_Order_18


PinestampRanch_EventScript_AskSend:
# 690 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_AskSend_Text_0, PinestampRanch_EventScript_AskSend_Text_1
	return


PinestampRanch_EventScript_BoardOrder::
# 696 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 697 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BoardOrder_2
# 700 "data/maps/PinestampRanch/scripts.pory"
	addvar VAR_0x8007, 1
# 701 "data/maps/PinestampRanch/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 702 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 703 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 704 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 705 "data/maps/PinestampRanch/scripts.pory"
	hidemonpic
	return

PinestampRanch_EventScript_BoardOrder_2:
	return


PinestampRanch_EventScript_Egg:
# 713 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 714 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 715 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_READY, PinestampRanch_EventScript_Egg_3
# 724 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_EGG, PinestampRanch_EventScript_Egg_4
# 732 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Egg_Text_5
PinestampRanch_EventScript_Egg_1:
	return

PinestampRanch_EventScript_Egg_3:
# 716 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_0
# 717 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 718 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_1, PinestampRanch_EventScript_Egg_Text_2, PinestampRanch_EventScript_Egg_Text_3
# 719 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Egg_6
# 721 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_7
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_4:
# 725 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_4
# 726 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 727 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_3, PinestampRanch_EventScript_Egg_Text_2
# 728 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_10
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_6:
# 720 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_7:
# 722 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_10:
# 729 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1


PinestampRanch_EventScript_Hatch:
# 739 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 740 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 741 "data/maps/PinestampRanch/scripts.pory"
	callnative EggHatchAtRanch
# 742 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 743 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 744 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 745 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hatch_Text_0
	return


PinestampRanch_EventScript_TakeEgg:
# 751 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeEggHere
# 752 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeEgg_2
# 757 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 758 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_TakeEgg_Text_1
# 759 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 760 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_TakeEgg_2:
# 753 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 754 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeEgg_Text_0
	return


PinestampRanch_EventScript_BuyFeed:
# 765 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 766 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 767 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyFeed_Text_0
# 768 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 769 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushFeedAmounts
# 770 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 771 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampRanch_EventScript_BuyFeed_2
# 776 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyFeedHere
# 777 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_NO_MONEY
	goto_if_eq PinestampRanch_EventScript_BuyFeed_5
# 782 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 783 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 784 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_3
# 785 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_BuyFeed_2:
# 772 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 773 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_1
	return

PinestampRanch_EventScript_BuyFeed_5:
# 778 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 779 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_2
	return


PinestampRanch_EventScript_Loan:
# 790 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 791 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 792 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_0, MSGBOX_YESNO
# 793 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_Loan_2
# 803 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_3
PinestampRanch_EventScript_Loan_1:
# 805 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_Loan_2:
# 794 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PayLoanHere
# 795 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_eq PinestampRanch_EventScript_Loan_5
# 800 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_2
	goto PinestampRanch_EventScript_Loan_1

PinestampRanch_EventScript_Loan_5:
# 796 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 797 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 798 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_1
	goto PinestampRanch_EventScript_Loan_1


PinestampRanch_EventScript_DengRings::
# 812 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 813 "data/maps/PinestampRanch/scripts.pory"
	playse SE_POKENAV_CALL
# 814 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 815 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 816 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_FIRST_EGG, PinestampRanch_EventScript_DengRings_3
# 817 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_NO_FEED, PinestampRanch_EventScript_DengRings_4
# 818 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_PAIR_EGG, PinestampRanch_EventScript_DengRings_5
# 819 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_SHORT, PinestampRanch_EventScript_DengRings_6
# 825 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_StoreFull
PinestampRanch_EventScript_DengRings_1:
# 827 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 828 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 829 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_DengRings_3:
# 816 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_FirstEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_4:
# 817 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_NoFeed
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_5:
# 818 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_PairEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_6:
# 820 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne PinestampRanch_EventScript_DengRings_8
# 823 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_LoanShort
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_8:
# 821 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_HandsUnpaid
	goto PinestampRanch_EventScript_DengRings_1


PinestampRanch_EventScript_Animal::
# 860 "data/maps/PinestampRanch/scripts.pory"
	lock
# 861 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 862 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetAnimal
# 863 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 864 "data/maps/PinestampRanch/scripts.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 865 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 866 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HUNGRY, PinestampRanch_EventScript_Animal_3
# 867 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_FULL, PinestampRanch_EventScript_Animal_4
# 868 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_READY, PinestampRanch_EventScript_Animal_5
# 869 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_FEED, PinestampRanch_EventScript_Animal_6
# 870 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_BRUSH, PinestampRanch_EventScript_Animal_7
# 871 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HAPPY, PinestampRanch_EventScript_Animal_8
# 872 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_6
PinestampRanch_EventScript_Animal_1:
# 874 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 875 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 876 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 877 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampRanch_EventScript_Animal_11:
# 878 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampRanch_EventScript_Animal_12
# 889 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 890 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Animal_3:
# 866 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_0
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_4:
# 867 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_1
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_5:
# 868 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_2
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_6:
# 869 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_3
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_7:
# 870 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_4
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_8:
# 871 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_5
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_12:
# 879 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 880 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_TAKE
	goto_if_eq PinestampRanch_EventScript_Animal_15
PinestampRanch_EventScript_Animal_14:
# 883 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CareForHere
# 884 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_SayCare
# 885 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 886 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 887 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampRanch_EventScript_Animal_11

PinestampRanch_EventScript_Animal_15:
# 881 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_TakeAnimal
	goto PinestampRanch_EventScript_Animal_14


PinestampRanch_EventScript_SayCare:
# 896 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 897 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_ALREADY, PinestampRanch_EventScript_SayCare_3
# 903 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NO_FEED, PinestampRanch_EventScript_SayCare_4
# 905 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NOTHING, PinestampRanch_EventScript_SayCare_5
# 907 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_STORE_FULL, PinestampRanch_EventScript_SayCare_6
# 910 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_BAG_FULL, PinestampRanch_EventScript_SayCare_7
# 914 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_12
# 917 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_BRUSH
	goto_if_eq PinestampRanch_EventScript_SayCare_13
# 921 "data/maps/PinestampRanch/scripts.pory"
	playse SE_PIN
# 922 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_SayCare_17
# 925 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_9
PinestampRanch_EventScript_SayCare_1:
	return

PinestampRanch_EventScript_SayCare_3:
# 898 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_9
# 901 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_1
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_4:
# 904 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_2
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_5:
# 906 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_3
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_6:
# 908 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 909 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_4
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_7:
# 911 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 912 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_5
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_9:
# 899 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_0
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_12:
# 915 "data/maps/PinestampRanch/scripts.pory"
	playse SE_USE_ITEM
# 916 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_6
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_13:
# 918 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_CHARM
# 919 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_7
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_17:
# 923 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_8
	goto PinestampRanch_EventScript_SayCare_1


PinestampRanch_EventScript_TakeAnimal:
# 934 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTake
# 935 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_2
# 941 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_5
# 944 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_2, MSGBOX_YESNO
PinestampRanch_EventScript_TakeAnimal_4:
# 946 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_9
PinestampRanch_EventScript_TakeAnimal_8:
# 957 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 958 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_2:
# 936 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_0
# 937 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 938 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_5:
# 942 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_1, MSGBOX_YESNO
	goto PinestampRanch_EventScript_TakeAnimal_4

PinestampRanch_EventScript_TakeAnimal_9:
# 947 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 948 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 949 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeHere
# 950 "data/maps/PinestampRanch/scripts.pory"
	removeobject VAR_LAST_TALKED
# 951 "data/maps/PinestampRanch/scripts.pory"
	callnative UpdateFollowingPokemon
# 952 "data/maps/PinestampRanch/scripts.pory"
	playse SE_BALL_OPEN
# 953 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 954 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 955 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_3
	goto PinestampRanch_EventScript_TakeAnimal_8


PinestampRanch_EventScript_OpenHerd:
# 965 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 966 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHerdScreen
# 967 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 968 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenHerd_2
PinestampRanch_EventScript_OpenHerd_1:
	return

PinestampRanch_EventScript_OpenHerd_2:
# 969 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenHerd_1


PinestampRanch_EventScript_OpenPairs:
# 975 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 976 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenPairsScreen
# 977 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 978 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenPairs_2
PinestampRanch_EventScript_OpenPairs_1:
	return

PinestampRanch_EventScript_OpenPairs_2:
# 979 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenPairs_1


PinestampRanch_EventScript_Place::
# 985 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 986 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPlace
# 987 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 988 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BARN, PinestampRanch_EventScript_Place_3
# 992 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIN, PinestampRanch_EventScript_Place_4
# 994 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH, PinestampRanch_EventScript_Place_5
# 996 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY, PinestampRanch_EventScript_Place_6
# 998 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RAIN_BUTT, PinestampRanch_EventScript_Place_7
# 1000 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MARKER, PinestampRanch_EventScript_Place_8
# 1002 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SHUT_BARN, PinestampRanch_EventScript_Place_9
# 1004 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY, PinestampRanch_EventScript_Place_10
# 1008 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_NEST, PinestampRanch_EventScript_Place_11
# 1010 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY_SIGN, PinestampRanch_EventScript_Place_12
# 1012 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE, PinestampRanch_EventScript_Place_13
# 1018 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE_SIGN, PinestampRanch_EventScript_Place_14
# 1020 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH2, PinestampRanch_EventScript_Place_15
# 1022 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY2, PinestampRanch_EventScript_Place_16
# 1024 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN2, PinestampRanch_EventScript_Place_17
# 1026 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_POND, PinestampRanch_EventScript_Place_18
# 1028 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN, PinestampRanch_EventScript_Place_19
# 1031 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_12
PinestampRanch_EventScript_Place_1:
# 1033 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1034 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_3:
# 989 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 990 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_4:
# 993 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_FillBin
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_5:
# 995 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_0
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_6:
# 997 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_1
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_7:
# 999 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_2
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_8:
# 1001 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_3
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_9:
# 1003 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_4
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_10:
# 1005 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenPairs
# 1006 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_11:
# 1009 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Egg
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_12:
# 1011 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_5
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_13:
# 1013 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1014 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 1015 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
# 1016 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_14:
# 1019 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_6
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_15:
# 1021 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_7
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_16:
# 1023 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_8
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_17:
# 1025 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_9
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_18:
# 1027 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_10
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_19:
# 1029 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_11
	goto PinestampRanch_EventScript_Place_1


PinestampRanch_EventScript_FillBin:
# 1039 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 1040 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_2
# 1044 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_1, MSGBOX_YESNO
# 1045 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_FillBin_5
PinestampRanch_EventScript_FillBin_4:
	return

PinestampRanch_EventScript_FillBin_2:
# 1041 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_0
	return

PinestampRanch_EventScript_FillBin_5:
# 1046 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_FillBinHere
# 1047 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_7
# 1050 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 1051 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_3
	goto PinestampRanch_EventScript_FillBin_4

PinestampRanch_EventScript_FillBin_7:
# 1048 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_2
	goto PinestampRanch_EventScript_FillBin_4


PinestampRanch_EventScript_Sign::
# 1058 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 1059 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Sign_2
# 1062 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_1, MSGBOX_SIGN
PinestampRanch_EventScript_Sign_1:
	end

PinestampRanch_EventScript_Sign_2:
# 1060 "data/maps/PinestampRanch/scripts.pory"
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
# 198 "data/maps/PinestampRanch/scripts.pory"
	.string "Then let's get some posts in the\n"
	.string "ground! Mind your feet.$"

PinestampRanch_EventScript_OfferPaddock_Text_8:
# 213 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER}'s first paddock!$"

PinestampRanch_EventScript_Lessons_Text_0:
# 227 "data/maps/PinestampRanch/scripts.pory"
	.string "A field of your own! And you've got me,\n"
	.string "too. I'll see that everybody gets their\l"
	.string "breakfast, up to six of them, as long as\l"
	.string "there's feed in the bin.$"

PinestampRanch_EventScript_Lessons_Text_1:
# 228 "data/maps/PinestampRanch/scripts.pory"
	.string "Here, take my number. If you're ever far\n"
	.string "away and wondering how they're all\l"
	.string "doing, just call.$"

PinestampRanch_EventScript_Lessons_Text_2:
# 231 "data/maps/PinestampRanch/scripts.pory"
	.string "Deng was added to the Rotom Phone's\n"
	.string "contacts!$"

PinestampRanch_EventScript_Lessons_Text_3:
# 236 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed, and look how they follow\n"
	.string "you about! They've made up their minds.\p"
	.string "Those two are yours now. Look after\n"
	.string "each other!$"

PinestampRanch_EventScript_Lessons_Text_4:
# 238 "data/maps/PinestampRanch/scripts.pory"
	.string "The pair of Wooloo are {PLAYER}'s now!$"

PinestampRanch_EventScript_Lessons_Text_5:
# 243 "data/maps/PinestampRanch/scripts.pory"
	.string "You rang! It's nice to know somebody's\n"
	.string "thinking of us.\p"
	.string "I've had a delivery, by the way. There\n"
	.string "was a bit too much, so I've put it in\l"
	.string "your bin.$"

PinestampRanch_EventScript_Lessons_Text_6:
# 246 "data/maps/PinestampRanch/scripts.pory"
	.string "Or I would have, but the bin's full! You\n"
	.string "hardly need it, do you?$"

PinestampRanch_EventScript_Lessons_Text_7:
# 249 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed put in the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Lessons_Text_8:
# 255 "data/maps/PinestampRanch/scripts.pory"
	.string "You sold it! The florist's been after\n"
	.string "wool like that for years.\p"
	.string "I made something out of the first bit\n"
	.string "we combed. It's for your cottage.$"

PinestampRanch_EventScript_Lessons_Text_9:
# 258 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received a Wool Rug! It's in\n"
	.string "the cottage's furniture catalogue.$"

PinestampRanch_EventScript_Lessons_Text_10:
# 261 "data/maps/PinestampRanch/scripts.pory"
	.string "And if you've wool to spare, stuff a\n"
	.string "cushion with it. Three fleeces each, at\l"
	.string "your work table. They sell for a good bit\l"
	.string "more than the wool does.$"

PinestampRanch_EventScript_Lessons_Text_11:
# 264 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make a wool\n"
	.string "cushion!$"

PinestampRanch_EventScript_Lessons_Text_12:
# 269 "data/maps/PinestampRanch/scripts.pory"
	.string "You made your own feed! That's it.\n"
	.string "That's the whole secret. The farm feeds\l"
	.string "the ranch, and the ranch pays for the\l"
	.string "farm.\p"
	.string "Try this, next time. A few carrots in\n"
	.string "with the wheat, and it goes more than\l"
	.string "twice as far.$"

PinestampRanch_EventScript_Lessons_Text_13:
# 272 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make better\n"
	.string "hay!$"

PinestampRanch_EventScript_Lessons_Text_14:
# 275 "data/maps/PinestampRanch/scripts.pory"
	.string "That's keeping them seen to. There's\n"
	.string "one thing left I'd like to show you,\l"
	.string "though.$"

PinestampRanch_EventScript_Lessons_Text_15:
# 279 "data/maps/PinestampRanch/scripts.pory"
	.string "You've hatched one! I've got something\n"
	.string "for you, but your Bag's full to bursting.\l"
	.string "Make a bit of room and come back, will\l"
	.string "you?$"

PinestampRanch_EventScript_Lessons_Text_16:
# 283 "data/maps/PinestampRanch/scripts.pory"
	.string "Look at that! There wasn't anybody\n"
	.string "there yesterday, and now there is. I\l"
	.string "never get tired of it.$"

PinestampRanch_EventScript_Lessons_Text_17:
# 285 "data/maps/PinestampRanch/scripts.pory"
	.string "Give that to one of a pair to hold, and\n"
	.string "the young one's likely to take after it\l"
	.string "in temper. It keeps the kind, too, if\l"
	.string "they're from far away.$"

PinestampRanch_EventScript_Lessons_Text_18:
# 286 "data/maps/PinestampRanch/scripts.pory"
	.string "People will be asking now, you know. If\n"
	.string "somebody wants a Pokémon like one of\l"
	.string "ours, they'll pin it up on the farm's\l"
	.string "notice board. Come and see me if you've\l"
	.string "got one to send.$"

PinestampRanch_EventScript_Lessons_Text_19:
# 289 "data/maps/PinestampRanch/scripts.pory"
	.string "Somebody to share the work with! It's a\n"
	.string "different place already, isn't it?\p"
	.string "I was clearing out the barn for them,\n"
	.string "and look what was under the old straw.\l"
	.string "It's only right that you have it.$"

PinestampRanch_EventScript_Lessons_Text_20:
# 292 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥3,000!$"

PinestampRanch_EventScript_Lessons_Text_21:
# 295 "data/maps/PinestampRanch/scripts.pory"
	.string "Anybody who's good at something gets\n"
	.string "better at it. Pay them well, and they'll\l"
	.string "get better faster.$"

PinestampRanch_EventScript_Lessons_Text_22:
# 298 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see those books. Wages paid, and\n"
	.string "there's still something left over?\l"
	.string "You've done it! The place pays for\l"
	.string "itself.\p"
	.string "I never managed that, you know. Not on\n"
	.string "my own.$"

PinestampRanch_EventScript_Lessons_Text_23:
# 301 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. But if you ever want a second\l"
	.string "paddock, I'll do it for half the price.\l"
	.string "¥6,000, and I'll bring my own hammer.$"

PinestampRanch_EventScript_Lessons_Text_24:
# 303 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. And as you've already paid for both\l"
	.string "the paddocks, here's half of the second\l"
	.string "one back.$"

PinestampRanch_EventScript_Lessons_Text_25:
# 305 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥6,000!$"

PinestampRanch_EventScript_Lessons_Text_26:
# 309 "data/maps/PinestampRanch/scripts.pory"
	.string "One thing, though. A place this size\n"
	.string "costs a bit to keep up. Paint, nails, the\l"
	.string "odd hinge. It's ¥500 each market day,\l"
	.string "out of the account.$"

PinestampRanch_EventScript_NextLesson_Text_0:
# 326 "data/maps/PinestampRanch/scripts.pory"
	.string "Now, the last thing. Let's see if the\n"
	.string "books can finish a market with more in\l"
	.string "them than they started with, wages and\l"
	.string "all.$"

PinestampRanch_EventScript_BreedLesson_Text_0:
# 333 "data/maps/PinestampRanch/scripts.pory"
	.string "You know what this place could do with?\n"
	.string "Some little ones!\p"
	.string "Tell me which two to put together, and\n"
	.string "I'll make them up a bed in the barn. They\l"
	.string "have to get along, mind. You can't argue\l"
	.string "them into it.$"

PinestampRanch_EventScript_BreedLesson_Text_1:
# 334 "data/maps/PinestampRanch/scripts.pory"
	.string "If they've both had their feed, there\n"
	.string "might be an egg in the morning. It needs\l"
	.string "a day in the straw, and then it's ready.\l"
	.string "I won't let it hatch until you're here to\l"
	.string "see it!$"

PinestampRanch_EventScript_BreedLesson_Text_2:
# 335 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave some room for it, that's all. An\n"
	.string "egg takes up a place, the same as\l"
	.string "anybody else.$"

PinestampRanch_EventScript_HandsLesson_Text_0:
# 341 "data/maps/PinestampRanch/scripts.pory"
	.string "How are you finding it? It's a lot for\n"
	.string "one person, the farm and the ranch. I\l"
	.string "should know. I'm nearly one person\l"
	.string "myself.\p"
	.string "Why don't you hire somebody? There are\n"
	.string "people in town who'd be glad of the\l"
	.string "work, and I know who's good at what.$"

PinestampRanch_EventScript_HandsLesson_Text_1:
# 342 "data/maps/PinestampRanch/scripts.pory"
	.string "Their wages come out of the ranch's\n"
	.string "account, so pay a bit into it first. Ask\l"
	.string "me for the books, or look on the shelf in\l"
	.string "your cottage.\p"
	.string "What you sell yourself still goes in\n"
	.string "your purse. The account's only for what\l"
	.string "the ranch does without you.$"

PinestampRanch_EventScript_HandsLesson_Text_2:
# 343 "data/maps/PinestampRanch/scripts.pory"
	.string "There's a spare bed for one in my loft.\n"
	.string "If you want more, we'll need somewhere\l"
	.string "for them to sleep.$"

PinestampRanch_EventScript_BringPair_Text_0:
# 349 "data/maps/PinestampRanch/scripts.pory"
	.string "Wait there a minute. I've got two\n"
	.string "friends for you to meet.$"

PinestampRanch_EventScript_BringPair_Text_1:
# 356 "data/maps/PinestampRanch/scripts.pory"
	.string "There! Two Wooloo. I brought them with\n"
	.string "me. You won't find any in the wild around\l"
	.string "here.\p"
	.string "Give them both some feed and a good\n"
	.string "brush, on the same day, and we'll see\l"
	.string "what they make of you.$"

PinestampRanch_EventScript_BringPair_Text_2:
# 357 "data/maps/PinestampRanch/scripts.pory"
	.string "I've put a bit of feed in the bin to\n"
	.string "start you off.$"

PinestampRanch_EventScript_Hint_Text_0:
# 367 "data/maps/PinestampRanch/scripts.pory"
	.string "I've got two friends for you to meet,\n"
	.string "but there isn't room for them both!\l"
	.string "Take somebody along with you, and then\l"
	.string "come and see me.$"

PinestampRanch_EventScript_Hint_Text_1:
# 370 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed both the Wooloo and brush them, on\n"
	.string "the same day. Just go into the paddock\l"
	.string "and say hello to them.$"

PinestampRanch_EventScript_Hint_Text_2:
# 372 "data/maps/PinestampRanch/scripts.pory"
	.string "Next time you're out of town, give me a\n"
	.string "ring. It's in your Rotom Phone, under\l"
	.string "CALL. I'll tell you how they all are.$"

PinestampRanch_EventScript_Hint_Text_3:
# 374 "data/maps/PinestampRanch/scripts.pory"
	.string "Wool next! When there's a fleece ready,\n"
	.string "collect it, then take it to the florist\l"
	.string "on market day. Wednesdays and\l"
	.string "Saturdays, mind.$"

PinestampRanch_EventScript_Hint_Text_4:
# 378 "data/maps/PinestampRanch/scripts.pory"
	.string "If you want to hire somebody, pay a bit\n"
	.string "into the account first. It's the books\l"
	.string "you'll want to look at.$"

PinestampRanch_EventScript_Hint_Text_5:
# 380 "data/maps/PinestampRanch/scripts.pory"
	.string "Have you seen who's looking for work?\n"
	.string "I'll show you. It's ¥800 to begin with.$"

PinestampRanch_EventScript_Hint_Text_6:
# 385 "data/maps/PinestampRanch/scripts.pory"
	.string "It doesn't count if there's nobody to\n"
	.string "pay! Hire somebody again, and let's see\l"
	.string "if the books come out ahead.$"

PinestampRanch_EventScript_Hint_Text_7:
# 387 "data/maps/PinestampRanch/scripts.pory"
	.string "We want a market that ends in profit,\n"
	.string "with the wages paid. Somebody on the\l"
	.string "stall would help, if there's plenty in\l"
	.string "the store.$"

PinestampRanch_EventScript_Hint_Text_8:
# 392 "data/maps/PinestampRanch/scripts.pory"
	.string "It's rocking about in there! Go on, go\n"
	.string "and see who it is.$"

PinestampRanch_EventScript_Hint_Text_9:
# 394 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg! It's keeping warm in the\n"
	.string "straw. Come back tomorrow, and it'll be\l"
	.string "ready.$"

PinestampRanch_EventScript_Hint_Text_10:
# 396 "data/maps/PinestampRanch/scripts.pory"
	.string "Pick two of them who get along. It's\n"
	.string "under PAIRS, when you look at the herd.\l"
	.string "Then keep them fed, and look in each\l"
	.string "morning.$"

PinestampRanch_EventScript_Hint_Text_11:
# 399 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed's only wheat, you know. If you grow\n"
	.string "some, you can make your own at the work\l"
	.string "table in your cottage.$"

PinestampRanch_EventScript_Tip_Text_0:
# 409 "data/maps/PinestampRanch/scripts.pory"
	.string "It's a bit quiet, isn't it? Leave a\n"
	.string "Pokémon or two here. Anything woolly,\l"
	.string "milky or good at laying eggs!$"

PinestampRanch_EventScript_Tip_Text_1:
# 411 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty! Nobody makes\n"
	.string "anything on an empty stomach.$"

PinestampRanch_EventScript_Tip_Text_2:
# 413 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} didn't get anything to\n"
	.string "eat yesterday. Go and see to that\l"
	.string "first, would you?$"

PinestampRanch_EventScript_Tip_Text_3:
# 415 "data/maps/PinestampRanch/scripts.pory"
	.string "There isn't enough in the account, so\n"
	.string "{STR_VAR_1} stayed at home. Pay\l"
	.string "some in, and I'll send word.$"

PinestampRanch_EventScript_Tip_Text_4:
# 417 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more! Go\n"
	.string "and collect it, or it'll go to waste.$"

PinestampRanch_EventScript_Tip_Text_5:
# 419 "data/maps/PinestampRanch/scripts.pory"
	.string "We're nearly out of feed. I'd top the bin\n"
	.string "up if I were you.$"

PinestampRanch_EventScript_Tip_Text_6:
# 421 "data/maps/PinestampRanch/scripts.pory"
	.string "Ready for you to collect:\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_Tip_Text_7:
# 423 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg rocking about in the\n"
	.string "straw! It's ready when you are.$"

PinestampRanch_EventScript_Tip_Text_8:
# 425 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg keeping warm in the\n"
	.string "straw. It should be ready tomorrow.$"

PinestampRanch_EventScript_Tip_Text_9:
# 427 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} hasn't had a brush\n"
	.string "today. The better they know you, the\l"
	.string "more they make!$"

PinestampRanch_EventScript_Tip_Text_10:
# 429 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed and happy, the lot of them.\n"
	.string "You've a gift for this.$"

PinestampRanch_EventScript_HowItWorks_Text_0:
# 435 "data/maps/PinestampRanch/scripts.pory"
	.string "Bring me Pokémon that like farm life.\n"
	.string "Wooloo and Mareep for wool, Miltank and\l"
	.string "Skiddo for milk, Chansey for eggs.\p"
	.string "Combee make Honey, and Lechonk dig up\n"
	.string "mushrooms. Those go straight into your\l"
	.string "Bag.$"

PinestampRanch_EventScript_HowItWorks_Text_1:
# 436 "data/maps/PinestampRanch/scripts.pory"
	.string "Tell me at the barn who's staying and\n"
	.string "who's going. They're still yours, and you\l"
	.string "can take them along whenever you like.\l"
	.string "Nothing about them changes, except\l"
	.string "that they'll know you better.$"

PinestampRanch_EventScript_HowItWorks_Text_2:
# 437 "data/maps/PinestampRanch/scripts.pory"
	.string "Each of them eats one feed a day, out\n"
	.string "of the bin. I'll feed six for you. Brush\l"
	.string "them when you can!\p"
	.string "A hungry one doesn't make anything, and\n"
	.string "sulks a bit. But it won't run off.$"

PinestampRanch_EventScript_HowItWorks_Text_3:
# 438 "data/maps/PinestampRanch/scripts.pory"
	.string "The stars are how good they are at it.\n"
	.string "They're born with some of that, and the\l"
	.string "rest is how well they know you.\p"
	.string "A Lillipup or a Growlithe is worth\n"
	.string "having, too. With one of those about,\l"
	.string "you can collect from everybody at once.$"

PinestampRanch_EventScript_HowItWorks_Text_4:
# 441 "data/maps/PinestampRanch/scripts.pory"
	.string "As for eggs, it's just like a day care. A\n"
	.string "pair that get along might have one each\l"
	.string "morning, if they've both eaten and\l"
	.string "there's room for it.\p"
	.string "What's in it takes after the two of\n"
	.string "them. Ditto's no use for wool, but it\l"
	.string "gets along with nearly anybody.$"

PinestampRanch_EventScript_HowItWorks_Text_5:
# 442 "data/maps/PinestampRanch/scripts.pory"
	.string "It takes a day, and then it waits for\n"
	.string "you. The little one starts work two days\l"
	.string "after that. Or take the egg with you,\l"
	.string "and walk it yourself.$"

PinestampRanch_EventScript_HowItWorks_Text_6:
# 445 "data/maps/PinestampRanch/scripts.pory"
	.string "If you hire somebody, you choose what\n"
	.string "they do. Field hands pick, water and sow\l"
	.string "the same again. Stock hands see to the\l"
	.string "animals. Stall keepers sell for you on\l"
	.string "market days.\p"
	.string "They're not quite as good at it as you\n"
	.string "are, but they don't go wandering off\l"
	.string "round Tosa.$"

PinestampRanch_EventScript_HowItWorks_Text_7:
# 446 "data/maps/PinestampRanch/scripts.pory"
	.string "They're paid every market day, out of\n"
	.string "the account. If there isn't enough,\l"
	.string "they stay at home until there is.\l"
	.string "Nobody here works for nothing, but\l"
	.string "nobody walks out, either.$"

PinestampRanch_EventScript_Build_Text_0:
# 457 "data/maps/PinestampRanch/scripts.pory"
	.string "A bunkhouse, next to the barn? Three\n"
	.string "beds, a stove, and a door that shuts.\l"
	.string "You could have three people here at\l"
	.string "once.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_1:
# 459 "data/maps/PinestampRanch/scripts.pory"
	.string "Another paddock? There's room to the\n"
	.string "west. Six more places, and a pond this\l"
	.string "time!\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_2:
# 465 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. It isn't going anywhere.$"

PinestampRanch_EventScript_Build_Text_3:
# 472 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. It'll keep!$"

PinestampRanch_EventScript_Build_Text_4:
# 475 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! Stand back, and mind your toes.$"

PinestampRanch_EventScript_Build_Text_5:
# 491 "data/maps/PinestampRanch/scripts.pory"
	.string "The bunkhouse is built! There's room for\n"
	.string "three hands now.$"

PinestampRanch_EventScript_Build_Text_6:
# 493 "data/maps/PinestampRanch/scripts.pory"
	.string "The second paddock's ready! There's\n"
	.string "room for six more now.$"

PinestampRanch_EventScript_Hands_Text_0:
# 511 "data/maps/PinestampRanch/scripts.pory"
	.string "Hire {STR_VAR_1}? It's\n"
	.string "¥{STR_VAR_2} now and every market\l"
	.string "day, out of the account.$"

PinestampRanch_EventScript_Hands_Text_1:
# 518 "data/maps/PinestampRanch/scripts.pory"
	.string "Let {STR_VAR_1} go? You can always\n"
	.string "ask again.$"

PinestampRanch_EventScript_Hands_Text_2:
# 528 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went back to town.$"

PinestampRanch_EventScript_Hire_Text_0:
# 554 "data/maps/PinestampRanch/scripts.pory"
	.string "It didn't work out with {STR_VAR_1}\n"
	.string "just now.$"

PinestampRanch_EventScript_Hire_Text_1:
# 561 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} works at the ranch now!$"

PinestampRanch_EventScript_Hand_Text_0:
# 575 "data/maps/PinestampRanch/scripts.pory"
	.string "The beds are done for today. I was up\n"
	.string "before the Pidgey!\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_1:
# 577 "data/maps/PinestampRanch/scripts.pory"
	.string "They've been good as gold today. Well,\n"
	.string "nearly all of them.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_2:
# 579 "data/maps/PinestampRanch/scripts.pory"
	.string "I'm counting what's in the store before\n"
	.string "the next market.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_3:
# 582 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see$"

PinestampRanch_EventScript_Hand_Text_4:
# 582 "data/maps/PinestampRanch/scripts.pory"
	.string "No, thanks$"

PinestampRanch_EventScript_BuyHatchery_Text_0:
# 594 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery? There's a spot west of the\n"
	.string "barn, by the trees. With a shed of its\l"
	.string "own, we could look after two pairs at\l"
	.string "once.\p"
	.string "It comes to ¥12,000. Shall I start?$"

PinestampRanch_EventScript_BuyHatchery_Text_1:
# 597 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. One pair's plenty to be\n"
	.string "going on with.$"

PinestampRanch_EventScript_BuyHatchery_Text_2:
# 607 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! I've got the planks already. I\n"
	.string "was hoping you'd say that.$"

PinestampRanch_EventScript_BuyHatchery_Text_3:
# 622 "data/maps/PinestampRanch/scripts.pory"
	.string "The hatchery's built! There's room for\n"
	.string "two pairs now.$"

PinestampRanch_EventScript_Order_Text_0:
# 633 "data/maps/PinestampRanch/scripts.pory"
	.string "Nobody's asking for anybody just now.$"

PinestampRanch_EventScript_Order_Text_1:
# 639 "data/maps/PinestampRanch/scripts.pory"
	.string "Have we got one like that? You show me\n"
	.string "which.$"

PinestampRanch_EventScript_Order_Text_2:
# 645 "data/maps/PinestampRanch/scripts.pory"
	.string "No hurry! It'll stay up on the board\n"
	.string "until they find somebody else.$"

PinestampRanch_EventScript_Order_Text_3:
# 650 "data/maps/PinestampRanch/scripts.pory"
	.string "Hang on! {STR_VAR_1} is shiny! You\n"
	.string "might never see another. Really send\l"
	.string "it?$"

PinestampRanch_EventScript_Order_Text_4:
# 654 "data/maps/PinestampRanch/scripts.pory"
	.string "Phew. I'd have cried.$"

PinestampRanch_EventScript_Order_Text_5:
# 662 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1}, for {STR_VAR_3}?\n"
	.string "They'll pay ¥{STR_VAR_2}.$"

PinestampRanch_EventScript_Order_Text_6:
# 666 "data/maps/PinestampRanch/scripts.pory"
	.string "You won't get {STR_VAR_1} back, you\n"
	.string "know. Are you quite sure?$"

PinestampRanch_EventScript_Order_Text_7:
# 671 "data/maps/PinestampRanch/scripts.pory"
	.string "I don't blame you. {STR_VAR_1} can\n"
	.string "stay right here.$"

PinestampRanch_EventScript_Order_Text_8:
# 683 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went off without a\n"
	.string "backward glance. It's going to be spoilt\l"
	.string "rotten.\p"
	.string "They paid ¥{STR_VAR_2}, and it's\n"
	.string "gone in the ranch's account.$"

PinestampRanch_EventScript_AskSend_Text_0:
# 690 "data/maps/PinestampRanch/scripts.pory"
	.string "Yes$"

PinestampRanch_EventScript_AskSend_Text_1:
# 690 "data/maps/PinestampRanch/scripts.pory"
	.string "No$"

PinestampRanch_EventScript_Egg_Text_0:
# 716 "data/maps/PinestampRanch/scripts.pory"
	.string "The egg's rocking about!\n"
	.string "It looks ready to hatch.$"

PinestampRanch_EventScript_Egg_Text_1:
# 718 "data/maps/PinestampRanch/scripts.pory"
	.string "Watch it hatch$"

PinestampRanch_EventScript_Egg_Text_2:
# 718 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the egg$"

PinestampRanch_EventScript_Egg_Text_3:
# 718 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave it$"

PinestampRanch_EventScript_Egg_Text_4:
# 725 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg, snug in the straw.\n"
	.string "It should hatch tomorrow.$"

PinestampRanch_EventScript_Egg_Text_5:
# 732 "data/maps/PinestampRanch/scripts.pory"
	.string "Clean straw, with a hollow in the middle.\n"
	.string "All it needs is an egg.$"

PinestampRanch_EventScript_Hatch_Text_0:
# 745 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has joined the herd! It\n"
	.string "can start work in two days' time.$"

PinestampRanch_EventScript_TakeEgg_Text_0:
# 754 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for an\n"
	.string "egg.$"

PinestampRanch_EventScript_TakeEgg_Text_1:
# 758 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} took the egg.\n"
	.string "It's lovely and warm.$"

PinestampRanch_EventScript_BuyFeed_Text_0:
# 767 "data/maps/PinestampRanch/scripts.pory"
	.string "There's {STR_VAR_1} in the bin. How\n"
	.string "much more would you like?$"

PinestampRanch_EventScript_BuyFeed_Text_1:
# 773 "data/maps/PinestampRanch/scripts.pory"
	.string "It's cheaper to grow it, anyway!$"

PinestampRanch_EventScript_BuyFeed_Text_2:
# 779 "data/maps/PinestampRanch/scripts.pory"
	.string "You're a bit short for that much, I'm\n"
	.string "afraid.$"

PinestampRanch_EventScript_BuyFeed_Text_3:
# 784 "data/maps/PinestampRanch/scripts.pory"
	.string "Straight in the bin with it! They'll be\n"
	.string "pleased.$"

PinestampRanch_EventScript_Loan_Text_0:
# 792 "data/maps/PinestampRanch/scripts.pory"
	.string "Payments left: {STR_VAR_1}. One\n"
	.string "goes out of the ranch's account each\l"
	.string "market day.\p"
	.string "Pay the rest off now, for\n"
	.string "¥{STR_VAR_2} from your purse?$"

PinestampRanch_EventScript_Loan_Text_1:
# 798 "data/maps/PinestampRanch/scripts.pory"
	.string "That's that! Every post in that fence\n"
	.string "is yours.$"

PinestampRanch_EventScript_Loan_Text_2:
# 800 "data/maps/PinestampRanch/scripts.pory"
	.string "Not quite enough. Never mind! A bit at a\n"
	.string "time does it.$"

PinestampRanch_EventScript_Loan_Text_3:
# 803 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. A bit at a time does it.$"

PinestampRanch_EventScript_Animal_Text_0:
# 866 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} gives you a long, hungry\n"
	.string "look.$"

PinestampRanch_EventScript_Animal_Text_1:
# 867 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more!\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_2:
# 868 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks proud of itself.\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_3:
# 869 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} sniffs at your pockets.\n"
	.string "It'd like something to eat.$"

PinestampRanch_EventScript_Animal_Text_4:
# 870 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} leans against you. It'd\n"
	.string "love a good brush.$"

PinestampRanch_EventScript_Animal_Text_5:
# 871 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is delighted to see you!$"

PinestampRanch_EventScript_Animal_Text_6:
# 872 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks quite at home\n"
	.string "here.$"

PinestampRanch_EventScript_SayCare_Text_0:
# 899 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has already eaten\n"
	.string "today. It doesn't want any more.$"

PinestampRanch_EventScript_SayCare_Text_1:
# 901 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is already as smooth as\n"
	.string "it's going to get today.$"

PinestampRanch_EventScript_SayCare_Text_2:
# 904 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty. Deng sells feed,\n"
	.string "or you can make your own from wheat.$"

PinestampRanch_EventScript_SayCare_Text_3:
# 906 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing to collect just now.$"

PinestampRanch_EventScript_SayCare_Text_4:
# 909 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the farm store.\n"
	.string "It'll have to wait.$"

PinestampRanch_EventScript_SayCare_Text_5:
# 912 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the Bag. It'll\n"
	.string "have to wait.$"

PinestampRanch_EventScript_SayCare_Text_6:
# 916 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} ate every last bit!$"

PinestampRanch_EventScript_SayCare_Text_7:
# 919 "data/maps/PinestampRanch/scripts.pory"
	.string "You gave {STR_VAR_1} a good brush.\n"
	.string "It wriggled with joy!$"

PinestampRanch_EventScript_SayCare_Text_8:
# 923 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}!$"

PinestampRanch_EventScript_SayCare_Text_9:
# 925 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}. There\n"
	.string "wasn't room for the rest.$"

PinestampRanch_EventScript_TakeAnimal_Text_0:
# 936 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_TakeAnimal_Text_1:
# 942 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along? You'll\n"
	.string "collect what it's made first, and\l"
	.string "anything that doesn't fit will be left\l"
	.string "behind.$"

PinestampRanch_EventScript_TakeAnimal_Text_2:
# 944 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along with you?$"

PinestampRanch_EventScript_TakeAnimal_Text_3:
# 955 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} joined your party!$"

PinestampRanch_EventScript_Place_Text_0:
# 995 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and a few bits of hay\n"
	.string "floating in it.$"

PinestampRanch_EventScript_Place_Text_1:
# 997 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay to nibble at between\n"
	.string "meals. Somebody's been using it as a\l"
	.string "pillow.$"

PinestampRanch_EventScript_Place_Text_2:
# 999 "data/maps/PinestampRanch/scripts.pory"
	.string "A rain butt. It's nearly full. This is\n"
	.string "Pinestamp, after all.$"

PinestampRanch_EventScript_Place_Text_3:
# 1001 "data/maps/PinestampRanch/scripts.pory"
	.string "A stake with a bit of string on it.\n"
	.string "“Paddock goes here! Deng”$"

PinestampRanch_EventScript_Place_Text_4:
# 1003 "data/maps/PinestampRanch/scripts.pory"
	.string "A big old barn. You can hear Deng's\n"
	.string "broom has been busy, but there's nobody\l"
	.string "living here yet.$"

PinestampRanch_EventScript_Place_Text_5:
# 1011 "data/maps/PinestampRanch/scripts.pory"
	.string "“Hatchery. Quiet, please!”\n"
	.string "There's a little egg painted on it.$"

PinestampRanch_EventScript_Place_Text_6:
# 1019 "data/maps/PinestampRanch/scripts.pory"
	.string "“Bunkhouse. Boots off!”\n"
	.string "There's a little bed painted on it.$"

PinestampRanch_EventScript_Place_Text_7:
# 1021 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and somebody's hoofprint\n"
	.string "on the rim.$"

PinestampRanch_EventScript_Place_Text_8:
# 1023 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay. It's the good stuff, from\n"
	.string "the top of the pile.$"

PinestampRanch_EventScript_Place_Text_9:
# 1025 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut this gate, too!”\n"
	.string "There isn't a gate here, either.$"

PinestampRanch_EventScript_Place_Text_10:
# 1027 "data/maps/PinestampRanch/scripts.pory"
	.string "The water's clear and cold. Something\n"
	.string "small and quick darts away.$"

PinestampRanch_EventScript_Place_Text_11:
# 1029 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut the gate!”\n"
	.string "There isn't a gate.$"

PinestampRanch_EventScript_Place_Text_12:
# 1031 "data/maps/PinestampRanch/scripts.pory"
	.string "A bale of hay, taller than you are.$"

PinestampRanch_EventScript_FillBin_Text_0:
# 1041 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "There's none in the farm store to fill it\n"
	.string "up with. Deng sells it, or you can make it\l"
	.string "from wheat.$"

PinestampRanch_EventScript_FillBin_Text_1:
# 1044 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "Fill it up from the farm store? There's\n"
	.string "{STR_VAR_2} in there.$"

PinestampRanch_EventScript_FillBin_Text_2:
# 1048 "data/maps/PinestampRanch/scripts.pory"
	.string "The bin's already full to the brim.$"

PinestampRanch_EventScript_FillBin_Text_3:
# 1051 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed added to the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Sign_Text_0:
# 1060 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "Somebody's just wiped the moss off.$"

PinestampRanch_EventScript_Sign_Text_1:
# 1062 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "“{PLAYER} and Deng”$"

PinestampRanch_Text_FirstEgg::
# 833 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! It's Deng, at\n"
	.string "the ranch. We've got an egg! Our\l"
	.string "very first one!\p"
	.string "It's still warm. Come and see!\n"
	.string "Well, when you're passing.$"

PinestampRanch_Text_PairEgg::
# 837 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! There's an\n"
	.string "egg! Not one of Chansey's. This\l"
	.string "one's got somebody in it!\p"
	.string "Give it a day in the straw. I'll\n"
	.string "make it wait until you're here to\l"
	.string "see it hatch.$"

PinestampRanch_Text_NoFeed::
# 841 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. The feed bin's empty!\p"
	.string "They'll be all right, but\n"
	.string "nobody's going to make anything\l"
	.string "until there's something in it.\l"
	.string "Could you see to it?$"

PinestampRanch_Text_HandsUnpaid::
# 845 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. There wasn't enough in the\l"
	.string "account for the wages, so I've\l"
	.string "sent {STR_VAR_1} home.\p"
	.string "Pay some in when you can. The\n"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_LoanShort::
# 849 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng.\n"
	.string "There isn't enough in the\l"
	.string "ranch's account for the next\l"
	.string "payment on the loan.\p"
	.string "It's all right, they'll wait. But\n"
	.string "pay some in when you can! The\l"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_StoreFull::
# 853 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng. The\n"
	.string "farm store's full of\l"
	.string "{STR_VAR_1}! There isn't\l"
	.string "room for any more.\p"
	.string "You'd better sell some before\n"
	.string "you pick or collect anything\l"
	.string "else.$"
