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
	call RanchTown_EventScript_TellLevel
# 94 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 95 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_TO_DO
	goto_if_eq PinestampRanch_EventScript_Deng_24
# 98 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Tip
PinestampRanch_EventScript_Deng_23:
# 100 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 101 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_3, 0
# 102 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_4, 1
# 103 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 104 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_28
PinestampRanch_EventScript_Deng_27:
# 107 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_6, 6
# 108 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 109 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_ge PinestampRanch_EventScript_Deng_31
PinestampRanch_EventScript_Deng_30:
# 112 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_COUNT
	goto_if_ge PinestampRanch_EventScript_Deng_34
PinestampRanch_EventScript_Deng_33:
# 115 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 116 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 117 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_37
PinestampRanch_EventScript_Deng_36:
# 120 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_BUNKHOUSE
# 121 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 122 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_40
PinestampRanch_EventScript_Deng_39:
# 125 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_PADDOCK2
# 126 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 127 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_43
PinestampRanch_EventScript_Deng_42:
# 130 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 131 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Deng_46
PinestampRanch_EventScript_Deng_45:
# 134 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_13, 3
# 135 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_14, MULTI_B_PRESSED
# 136 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 137 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 138 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_Deng_50
# 143 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_Deng_51
# 145 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_Deng_52
# 147 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_Deng_53
# 149 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_Deng_54
# 151 "data/maps/PinestampRanch/scripts.pory"
	case 5, PinestampRanch_EventScript_Deng_55
# 153 "data/maps/PinestampRanch/scripts.pory"
	case 6, PinestampRanch_EventScript_Deng_56
# 158 "data/maps/PinestampRanch/scripts.pory"
	case 7, PinestampRanch_EventScript_Deng_57
# 162 "data/maps/PinestampRanch/scripts.pory"
	case 8, PinestampRanch_EventScript_Deng_58
# 165 "data/maps/PinestampRanch/scripts.pory"
	case 9, PinestampRanch_EventScript_Deng_59
# 168 "data/maps/PinestampRanch/scripts.pory"
	case 10, PinestampRanch_EventScript_Deng_60
# 171 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_15
PinestampRanch_EventScript_Deng_48:
# 173 "data/maps/PinestampRanch/scripts.pory"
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
# 96 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hint
	goto PinestampRanch_EventScript_Deng_23

PinestampRanch_EventScript_Deng_28:
# 105 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_5, 5
	goto PinestampRanch_EventScript_Deng_27

PinestampRanch_EventScript_Deng_31:
# 110 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_7, 7
	goto PinestampRanch_EventScript_Deng_30

PinestampRanch_EventScript_Deng_34:
# 113 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_8, 10
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_37:
# 118 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_9, 4
	goto PinestampRanch_EventScript_Deng_36

PinestampRanch_EventScript_Deng_40:
# 123 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_10, 8
	goto PinestampRanch_EventScript_Deng_39

PinestampRanch_EventScript_Deng_43:
# 128 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_11, 9
	goto PinestampRanch_EventScript_Deng_42

PinestampRanch_EventScript_Deng_46:
# 132 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_12, 2
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_50:
# 139 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 140 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 141 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_51:
# 144 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyFeed
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_52:
# 146 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Loan
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_53:
# 148 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HowItWorks
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_54:
# 150 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyHatchery
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_55:
# 152 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Order
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_56:
# 154 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 155 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 156 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenBooksScreen
# 157 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_57:
# 159 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 160 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 161 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_58:
# 163 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
# 164 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_59:
# 166 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_PADDOCK2
# 167 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_60:
# 169 "data/maps/PinestampRanch/scripts.pory"
	call RanchTown_EventScript_OpenPage
	goto PinestampRanch_EventScript_Deng_48


PinestampRanch_EventScript_OfferPaddock:
# 179 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_0
# 180 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 181 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_1
# 182 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 183 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_OfferPaddock_Text_2, PinestampRanch_EventScript_OfferPaddock_Text_3, PinestampRanch_EventScript_OfferPaddock_Text_4
# 184 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 185 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_OfferPaddock_3
# 186 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_OfferPaddock_4
# 188 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 189 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 190 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_1:
# 193 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 194 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_7
PinestampRanch_EventScript_OfferPaddock_6:
# 203 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 204 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_7
# 205 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 206 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 207 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 208 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 209 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 210 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 211 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 212 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 213 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 214 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 215 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyPaddockHere
# 216 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 217 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 218 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 219 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_8
# 220 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 221 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 222 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, TRUE
	return

PinestampRanch_EventScript_OfferPaddock_3:
# 185 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, FALSE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_4:
# 186 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, TRUE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_7:
# 195 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 20000
# 196 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_9
	goto PinestampRanch_EventScript_OfferPaddock_6

PinestampRanch_EventScript_OfferPaddock_9:
# 197 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 198 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_6
# 199 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return


PinestampRanch_EventScript_Lessons:
# 228 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
PinestampRanch_EventScript_Lessons_2:
# 229 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_DONE
	goto_if_eq PinestampRanch_EventScript_Lessons_3
	return

PinestampRanch_EventScript_Lessons_3:
# 230 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 231 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PADDOCK, PinestampRanch_EventScript_Lessons_7
# 240 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Lessons_8
# 247 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Lessons_9
# 259 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Lessons_10
# 273 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_Lessons_11
# 282 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Lessons_12
# 293 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Lessons_13
# 302 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Lessons_14
PinestampRanch_EventScript_Lessons_5:
# 318 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_NextLesson
# 319 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
	goto PinestampRanch_EventScript_Lessons_2

PinestampRanch_EventScript_Lessons_7:
# 232 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PADDOCK
# 233 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_0
# 234 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_1
# 235 "data/maps/PinestampRanch/scripts.pory"
	setflag FLAG_PINESTAMP_DENG_PHONE
# 236 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 237 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_2
# 238 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 239 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_8:
# 241 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_CARE
# 242 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_3
# 243 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 244 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_4
# 245 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 246 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_9:
# 248 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PHONE
# 249 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_5
# 250 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveWeeksFeed
# 251 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Lessons_15
# 254 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 255 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_7
# 256 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 257 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_10:
# 260 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_WOOL
# 261 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_8
# 262 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveRug
# 263 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 264 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_9
# 265 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 266 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 267 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_10
# 268 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnCushions
# 269 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 270 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_11
# 271 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 272 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_11:
# 274 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_FEED
# 275 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_12
# 276 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnHay
# 277 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 278 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_13
# 279 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 280 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 281 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_14
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_12:
# 283 "data/maps/PinestampRanch/scripts.pory"
	checkitemspace ITEM_EVERSTONE
# 284 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Lessons_19
# 288 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BREED
# 289 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_16
# 290 "data/maps/PinestampRanch/scripts.pory"
	giveitem ITEM_EVERSTONE
# 291 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_17
# 292 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_18
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_13:
# 294 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_HANDS
# 295 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_19
# 296 "data/maps/PinestampRanch/scripts.pory"
	addmoney 3000
# 297 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 298 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_20
# 299 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 300 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 301 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_21
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_14:
# 303 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BOOKS
# 304 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_22
# 305 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NoteLastLesson
# 306 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Lessons_22
# 309 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_24
# 310 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 311 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_25
# 312 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 313 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
PinestampRanch_EventScript_Lessons_21:
# 315 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_26
# 316 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_27
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_15:
# 252 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_6
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_19:
# 285 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_15
	return

PinestampRanch_EventScript_Lessons_22:
# 307 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_23
	goto PinestampRanch_EventScript_Lessons_21


PinestampRanch_EventScript_NextLesson:
# 325 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NextQuest
# 326 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 327 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_NextLesson_3
# 328 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_NextLesson_4
# 329 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_NextLesson_5
# 330 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_NextLesson_6
# 331 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_NextLesson_7
PinestampRanch_EventScript_NextLesson_1:
	return

PinestampRanch_EventScript_NextLesson_3:
# 327 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_CARE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_4:
# 328 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PHONE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_5:
# 329 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_WOOL
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_6:
# 330 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_FEED
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_7:
# 332 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BOOKS
# 333 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_NextLesson_Text_0
	goto PinestampRanch_EventScript_NextLesson_1


PinestampRanch_EventScript_BreedLesson:
# 340 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_0
# 341 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_1
# 342 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_2
# 343 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BREED
	return


PinestampRanch_EventScript_HandsLesson:
# 348 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_0
# 349 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_1
# 350 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_2
# 351 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_HANDS
	return


PinestampRanch_EventScript_BringPair:
# 356 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_0
# 357 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 358 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 359 "data/maps/PinestampRanch/scripts.pory"
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
# 360 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 361 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BringPairHere
# 362 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 363 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_1
# 364 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_2
	return


PinestampRanch_EventScript_Hint:
# 370 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 371 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Hint_3
# 378 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Hint_4
# 380 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Hint_5
# 382 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Hint_6
# 389 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Hint_7
# 396 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Hint_8
# 406 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_11
PinestampRanch_EventScript_Hint_1:
	return

PinestampRanch_EventScript_Hint_3:
# 372 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 373 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Hint_11
# 377 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_1
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_4:
# 379 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_2
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_5:
# 381 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_3
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_6:
# 383 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 384 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Hint_13
# 387 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_5
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_7:
# 390 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 391 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hint_16
# 394 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_7
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_8:
# 397 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 398 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_READY
	goto_if_eq PinestampRanch_EventScript_Hint_19
# 400 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_EGG
	goto_if_eq PinestampRanch_EventScript_Hint_20
# 403 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_10
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_11:
# 374 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_0
	return

PinestampRanch_EventScript_Hint_13:
# 385 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_4
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_16:
# 392 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_6
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_19:
# 399 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_8
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_20:
# 401 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_9
	goto PinestampRanch_EventScript_Hint_1


PinestampRanch_EventScript_Tip:
# 413 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTip
# 414 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 415 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NOBODY, PinestampRanch_EventScript_Tip_3
# 417 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NO_FEED, PinestampRanch_EventScript_Tip_4
# 419 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_HUNGRY, PinestampRanch_EventScript_Tip_5
# 421 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_AWAY, PinestampRanch_EventScript_Tip_6
# 423 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_FULL, PinestampRanch_EventScript_Tip_7
# 425 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_LOW_FEED, PinestampRanch_EventScript_Tip_8
# 427 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_READY, PinestampRanch_EventScript_Tip_9
# 429 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG_READY, PinestampRanch_EventScript_Tip_10
# 431 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG, PinestampRanch_EventScript_Tip_11
# 433 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_BRUSH, PinestampRanch_EventScript_Tip_12
# 436 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_10
PinestampRanch_EventScript_Tip_1:
	return

PinestampRanch_EventScript_Tip_3:
# 416 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_0
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_4:
# 418 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_1
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_5:
# 420 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_2
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_6:
# 422 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_3
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_7:
# 424 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_8:
# 426 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_5
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_9:
# 428 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_6
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_10:
# 430 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_7
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_11:
# 432 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_8
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_12:
# 434 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_9
	goto PinestampRanch_EventScript_Tip_1


PinestampRanch_EventScript_HowItWorks:
# 442 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_0
# 443 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_1
# 444 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_2
# 445 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_3
# 446 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 447 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_BREED
	goto_if_ge PinestampRanch_EventScript_HowItWorks_2
PinestampRanch_EventScript_HowItWorks_1:
# 451 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_ge PinestampRanch_EventScript_HowItWorks_5
PinestampRanch_EventScript_HowItWorks_4:
# 456 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_COUNT
	goto_if_ge PinestampRanch_EventScript_HowItWorks_8
PinestampRanch_EventScript_HowItWorks_7:
	return

PinestampRanch_EventScript_HowItWorks_2:
# 448 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_4
# 449 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_5
	goto PinestampRanch_EventScript_HowItWorks_1

PinestampRanch_EventScript_HowItWorks_5:
# 452 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_6
# 453 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_7
# 454 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_8
	goto PinestampRanch_EventScript_HowItWorks_4

PinestampRanch_EventScript_HowItWorks_8:
# 457 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_9
	goto PinestampRanch_EventScript_HowItWorks_7


PinestampRanch_EventScript_Build:
# 464 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 465 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 466 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 467 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
	goto_if_eq PinestampRanch_EventScript_Build_2
# 470 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_1
PinestampRanch_EventScript_Build_1:
# 472 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 473 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 474 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Build_6
# 479 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 480 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 481 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 482 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Build_9
# 486 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_4
# 487 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 488 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 489 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 490 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 491 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 492 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 493 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 494 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 495 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 496 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 497 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 498 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 499 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 500 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 501 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
	goto_if_eq PinestampRanch_EventScript_Build_12
# 504 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_6
PinestampRanch_EventScript_Build_11:
# 506 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 507 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Build_2:
# 468 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_0
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_6:
# 475 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 476 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_2
	return

PinestampRanch_EventScript_Build_9:
# 483 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_3
	return

PinestampRanch_EventScript_Build_12:
# 502 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_5
	goto PinestampRanch_EventScript_Build_11


PinestampRanch_EventScript_Hands:
# 515 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 516 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 517 "data/maps/PinestampRanch/scripts.pory"
	waitstate
PinestampRanch_EventScript_Hands_2:
# 518 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CLOSED
	goto_if_ne PinestampRanch_EventScript_Hands_3
	return

PinestampRanch_EventScript_Hands_3:
# 519 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 520 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 521 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HIRE
	goto_if_eq PinestampRanch_EventScript_Hands_6
# 529 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_1
# 530 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 531 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 532 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_11
PinestampRanch_EventScript_Hands_5:
# 543 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 544 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 545 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 546 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 547 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Hands_2

PinestampRanch_EventScript_Hands_6:
# 522 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_0
# 523 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 524 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 525 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_9
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_9:
# 526 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hire
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_11:
# 533 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 534 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 535 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 536 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LetGoHere
# 537 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 538 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 539 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hands_Text_2
	return


PinestampRanch_EventScript_Hire:
# 554 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 555 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 556 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 557 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_HireHere
# 558 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 559 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 560 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 561 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 562 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, RANCH_HIRE_DONE
	goto_if_ne PinestampRanch_EventScript_Hire_2
# 568 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 569 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 570 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 571 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 572 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hire_Text_1
# 573 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 574 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Hire_2:
# 563 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 564 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 565 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hire_Text_0
	return


PinestampRanch_EventScript_Hand::
# 580 "data/maps/PinestampRanch/scripts.pory"
	lock
# 581 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 582 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetHandHere
# 583 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8004
# 584 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 585 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_FIELD, PinestampRanch_EventScript_Hand_3
# 587 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_STOCK, PinestampRanch_EventScript_Hand_4
# 590 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_2
PinestampRanch_EventScript_Hand_1:
# 592 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 593 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Hand_Text_3, PinestampRanch_EventScript_Hand_Text_4
# 594 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 595 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hand_7
PinestampRanch_EventScript_Hand_6:
# 599 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Hand_3:
# 586 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_0
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_4:
# 588 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_1
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_7:
# 596 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8008
# 597 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Hand_6


PinestampRanch_EventScript_BuyHatchery:
# 604 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 605 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_0, MSGBOX_YESNO
# 606 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_2
# 611 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 12000
# 612 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_5
# 617 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 618 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_2
# 619 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 620 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 621 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 622 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 623 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 624 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 625 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 626 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 627 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 628 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 629 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 630 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 631 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 632 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 633 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyHatchery_Text_3
# 634 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 635 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_BuyHatchery_2:
# 607 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 608 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_1
	return

PinestampRanch_EventScript_BuyHatchery_5:
# 613 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 614 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_3
	return


PinestampRanch_EventScript_Order:
# 642 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 643 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Order_2
# 647 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 648 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 649 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 650 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_1
# 651 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 652 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 653 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenOrderScreen
# 654 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 655 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CHOSE
	goto_if_ne PinestampRanch_EventScript_Order_5
# 659 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 660 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_8
PinestampRanch_EventScript_Order_7:
# 669 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 670 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 671 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 672 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 673 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_5
# 674 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 675 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 676 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Order_11
PinestampRanch_EventScript_Order_10:
# 681 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_16
# 685 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 686 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 687 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_SellToOrderHere
# 688 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 689 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 690 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 691 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 692 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 693 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_19
PinestampRanch_EventScript_Order_18:
	return

PinestampRanch_EventScript_Order_2:
# 644 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_0
	return

PinestampRanch_EventScript_Order_5:
# 656 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_2
	return

PinestampRanch_EventScript_Order_8:
# 661 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_3
# 662 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 663 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 664 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_13
	goto PinestampRanch_EventScript_Order_7

PinestampRanch_EventScript_Order_11:
# 677 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_6
# 678 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 679 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
	goto PinestampRanch_EventScript_Order_10

PinestampRanch_EventScript_Order_13:
# 665 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_4
	return

PinestampRanch_EventScript_Order_16:
# 682 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_7
	return

PinestampRanch_EventScript_Order_19:
# 694 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_8
	goto PinestampRanch_EventScript_Order_18


PinestampRanch_EventScript_AskSend:
# 701 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_AskSend_Text_0, PinestampRanch_EventScript_AskSend_Text_1
	return


PinestampRanch_EventScript_BoardOrder::
# 707 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 708 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BoardOrder_2
# 711 "data/maps/PinestampRanch/scripts.pory"
	addvar VAR_0x8007, 1
# 712 "data/maps/PinestampRanch/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 713 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 714 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 715 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 716 "data/maps/PinestampRanch/scripts.pory"
	hidemonpic
	return

PinestampRanch_EventScript_BoardOrder_2:
	return


PinestampRanch_EventScript_Egg:
# 724 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 725 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 726 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_READY, PinestampRanch_EventScript_Egg_3
# 735 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_EGG, PinestampRanch_EventScript_Egg_4
# 743 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Egg_Text_5
PinestampRanch_EventScript_Egg_1:
	return

PinestampRanch_EventScript_Egg_3:
# 727 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_0
# 728 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 729 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_1, PinestampRanch_EventScript_Egg_Text_2, PinestampRanch_EventScript_Egg_Text_3
# 730 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Egg_6
# 732 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_7
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_4:
# 736 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_4
# 737 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 738 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_3, PinestampRanch_EventScript_Egg_Text_2
# 739 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_10
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_6:
# 731 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_7:
# 733 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_10:
# 740 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1


PinestampRanch_EventScript_Hatch:
# 750 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 751 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 752 "data/maps/PinestampRanch/scripts.pory"
	callnative EggHatchAtRanch
# 753 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 754 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 755 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 756 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hatch_Text_0
	return


PinestampRanch_EventScript_TakeEgg:
# 762 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeEggHere
# 763 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeEgg_2
# 768 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 769 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_TakeEgg_Text_1
# 770 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 771 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_TakeEgg_2:
# 764 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 765 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeEgg_Text_0
	return


PinestampRanch_EventScript_BuyFeed:
# 776 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 777 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 778 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyFeed_Text_0
# 779 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 780 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushFeedAmounts
# 781 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 782 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampRanch_EventScript_BuyFeed_2
# 787 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyFeedHere
# 788 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_NO_MONEY
	goto_if_eq PinestampRanch_EventScript_BuyFeed_5
# 793 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 794 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 795 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_3
# 796 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_BuyFeed_2:
# 783 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 784 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_1
	return

PinestampRanch_EventScript_BuyFeed_5:
# 789 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 790 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_2
	return


PinestampRanch_EventScript_Loan:
# 801 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 802 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 803 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_0, MSGBOX_YESNO
# 804 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_Loan_2
# 814 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_3
PinestampRanch_EventScript_Loan_1:
# 816 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_Loan_2:
# 805 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PayLoanHere
# 806 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_eq PinestampRanch_EventScript_Loan_5
# 811 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_2
	goto PinestampRanch_EventScript_Loan_1

PinestampRanch_EventScript_Loan_5:
# 807 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 808 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 809 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_1
	goto PinestampRanch_EventScript_Loan_1


PinestampRanch_EventScript_DengRings::
# 823 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 824 "data/maps/PinestampRanch/scripts.pory"
	playse SE_POKENAV_CALL
# 825 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 826 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 827 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_FIRST_EGG, PinestampRanch_EventScript_DengRings_3
# 828 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_NO_FEED, PinestampRanch_EventScript_DengRings_4
# 829 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_PAIR_EGG, PinestampRanch_EventScript_DengRings_5
# 830 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_SHORT, PinestampRanch_EventScript_DengRings_6
# 836 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_TOWN, PinestampRanch_EventScript_DengRings_7
# 843 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_StoreFull
PinestampRanch_EventScript_DengRings_1:
# 845 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 846 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 847 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_DengRings_3:
# 827 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_FirstEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_4:
# 828 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_NoFeed
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_5:
# 829 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_PairEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_6:
# 831 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne PinestampRanch_EventScript_DengRings_9
# 834 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_LoanShort
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_7:
# 837 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8005
# 838 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_DengRings_13
# 839 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_DengRings_14
# 840 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_DengRings_15
# 841 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level5
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_9:
# 832 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_HandsUnpaid
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_13:
# 838 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level2
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_14:
# 839 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level3
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_15:
# 840 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level4
	goto PinestampRanch_EventScript_DengRings_1


PinestampRanch_EventScript_Animal::
# 878 "data/maps/PinestampRanch/scripts.pory"
	lock
# 879 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 880 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetAnimal
# 881 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 882 "data/maps/PinestampRanch/scripts.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 883 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 884 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HUNGRY, PinestampRanch_EventScript_Animal_3
# 885 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_FULL, PinestampRanch_EventScript_Animal_4
# 886 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_READY, PinestampRanch_EventScript_Animal_5
# 887 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_FEED, PinestampRanch_EventScript_Animal_6
# 888 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_BRUSH, PinestampRanch_EventScript_Animal_7
# 889 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HAPPY, PinestampRanch_EventScript_Animal_8
# 890 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_6
PinestampRanch_EventScript_Animal_1:
# 892 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 893 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 894 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 895 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampRanch_EventScript_Animal_11:
# 896 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampRanch_EventScript_Animal_12
# 907 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 908 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Animal_3:
# 884 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_0
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_4:
# 885 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_1
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_5:
# 886 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_2
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_6:
# 887 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_3
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_7:
# 888 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_4
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_8:
# 889 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_5
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_12:
# 897 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 898 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_TAKE
	goto_if_eq PinestampRanch_EventScript_Animal_15
PinestampRanch_EventScript_Animal_14:
# 901 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CareForHere
# 902 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_SayCare
# 903 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 904 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 905 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampRanch_EventScript_Animal_11

PinestampRanch_EventScript_Animal_15:
# 899 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_TakeAnimal
	goto PinestampRanch_EventScript_Animal_14


PinestampRanch_EventScript_SayCare:
# 914 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 915 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_ALREADY, PinestampRanch_EventScript_SayCare_3
# 921 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NO_FEED, PinestampRanch_EventScript_SayCare_4
# 923 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NOTHING, PinestampRanch_EventScript_SayCare_5
# 925 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_STORE_FULL, PinestampRanch_EventScript_SayCare_6
# 928 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_BAG_FULL, PinestampRanch_EventScript_SayCare_7
# 932 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_12
# 935 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_BRUSH
	goto_if_eq PinestampRanch_EventScript_SayCare_13
# 939 "data/maps/PinestampRanch/scripts.pory"
	playse SE_PIN
# 940 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_SayCare_17
# 943 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_9
PinestampRanch_EventScript_SayCare_1:
	return

PinestampRanch_EventScript_SayCare_3:
# 916 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_9
# 919 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_1
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_4:
# 922 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_2
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_5:
# 924 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_3
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_6:
# 926 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 927 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_4
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_7:
# 929 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 930 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_5
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_9:
# 917 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_0
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_12:
# 933 "data/maps/PinestampRanch/scripts.pory"
	playse SE_USE_ITEM
# 934 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_6
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_13:
# 936 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_CHARM
# 937 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_7
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_17:
# 941 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_8
	goto PinestampRanch_EventScript_SayCare_1


PinestampRanch_EventScript_TakeAnimal:
# 952 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTake
# 953 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_2
# 959 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_5
# 962 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_2, MSGBOX_YESNO
PinestampRanch_EventScript_TakeAnimal_4:
# 964 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_9
PinestampRanch_EventScript_TakeAnimal_8:
# 975 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 976 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_2:
# 954 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_0
# 955 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 956 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_5:
# 960 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_1, MSGBOX_YESNO
	goto PinestampRanch_EventScript_TakeAnimal_4

PinestampRanch_EventScript_TakeAnimal_9:
# 965 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 966 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 967 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeHere
# 968 "data/maps/PinestampRanch/scripts.pory"
	removeobject VAR_LAST_TALKED
# 969 "data/maps/PinestampRanch/scripts.pory"
	callnative UpdateFollowingPokemon
# 970 "data/maps/PinestampRanch/scripts.pory"
	playse SE_BALL_OPEN
# 971 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 972 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 973 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_3
	goto PinestampRanch_EventScript_TakeAnimal_8


PinestampRanch_EventScript_OpenHerd:
# 983 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 984 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHerdScreen
# 985 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 986 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenHerd_2
PinestampRanch_EventScript_OpenHerd_1:
	return

PinestampRanch_EventScript_OpenHerd_2:
# 987 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenHerd_1


PinestampRanch_EventScript_OpenPairs:
# 993 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 994 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenPairsScreen
# 995 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 996 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenPairs_2
PinestampRanch_EventScript_OpenPairs_1:
	return

PinestampRanch_EventScript_OpenPairs_2:
# 997 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenPairs_1


PinestampRanch_EventScript_Place::
# 1003 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 1004 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPlace
# 1005 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 1006 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BARN, PinestampRanch_EventScript_Place_3
# 1010 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIN, PinestampRanch_EventScript_Place_4
# 1012 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH, PinestampRanch_EventScript_Place_5
# 1014 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY, PinestampRanch_EventScript_Place_6
# 1016 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RAIN_BUTT, PinestampRanch_EventScript_Place_7
# 1018 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MARKER, PinestampRanch_EventScript_Place_8
# 1020 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SHUT_BARN, PinestampRanch_EventScript_Place_9
# 1022 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY, PinestampRanch_EventScript_Place_10
# 1026 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_NEST, PinestampRanch_EventScript_Place_11
# 1028 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY_SIGN, PinestampRanch_EventScript_Place_12
# 1030 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE, PinestampRanch_EventScript_Place_13
# 1036 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE_SIGN, PinestampRanch_EventScript_Place_14
# 1038 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH2, PinestampRanch_EventScript_Place_15
# 1040 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY2, PinestampRanch_EventScript_Place_16
# 1042 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN2, PinestampRanch_EventScript_Place_17
# 1044 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_POND, PinestampRanch_EventScript_Place_18
# 1046 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN, PinestampRanch_EventScript_Place_19
# 1049 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_12
PinestampRanch_EventScript_Place_1:
# 1051 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1052 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_3:
# 1007 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 1008 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_4:
# 1011 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_FillBin
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_5:
# 1013 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_0
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_6:
# 1015 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_1
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_7:
# 1017 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_2
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_8:
# 1019 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_3
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_9:
# 1021 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_4
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_10:
# 1023 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenPairs
# 1024 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_11:
# 1027 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Egg
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_12:
# 1029 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_5
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_13:
# 1031 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1032 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 1033 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
# 1034 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_14:
# 1037 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_6
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_15:
# 1039 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_7
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_16:
# 1041 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_8
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_17:
# 1043 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_9
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_18:
# 1045 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_10
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_19:
# 1047 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_11
	goto PinestampRanch_EventScript_Place_1


PinestampRanch_EventScript_FillBin:
# 1057 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 1058 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_2
# 1062 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_1, MSGBOX_YESNO
# 1063 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_FillBin_5
PinestampRanch_EventScript_FillBin_4:
	return

PinestampRanch_EventScript_FillBin_2:
# 1059 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_0
	return

PinestampRanch_EventScript_FillBin_5:
# 1064 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_FillBinHere
# 1065 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_7
# 1068 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 1069 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_3
	goto PinestampRanch_EventScript_FillBin_4

PinestampRanch_EventScript_FillBin_7:
# 1066 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_2
	goto PinestampRanch_EventScript_FillBin_4


PinestampRanch_EventScript_Sign::
# 1076 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 1077 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Sign_2
# 1080 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_1, MSGBOX_SIGN
PinestampRanch_EventScript_Sign_1:
	end

PinestampRanch_EventScript_Sign_2:
# 1078 "data/maps/PinestampRanch/scripts.pory"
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
# 101 "data/maps/PinestampRanch/scripts.pory"
	.string "The herd$"

PinestampRanch_EventScript_Deng_Text_4:
# 102 "data/maps/PinestampRanch/scripts.pory"
	.string "Buy feed$"

PinestampRanch_EventScript_Deng_Text_5:
# 105 "data/maps/PinestampRanch/scripts.pory"
	.string "The order$"

PinestampRanch_EventScript_Deng_Text_6:
# 107 "data/maps/PinestampRanch/scripts.pory"
	.string "The books$"

PinestampRanch_EventScript_Deng_Text_7:
# 110 "data/maps/PinestampRanch/scripts.pory"
	.string "Hired hands$"

PinestampRanch_EventScript_Deng_Text_8:
# 113 "data/maps/PinestampRanch/scripts.pory"
	.string "The town$"

PinestampRanch_EventScript_Deng_Text_9:
# 118 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery$"

PinestampRanch_EventScript_Deng_Text_10:
# 123 "data/maps/PinestampRanch/scripts.pory"
	.string "A bunkhouse$"

PinestampRanch_EventScript_Deng_Text_11:
# 128 "data/maps/PinestampRanch/scripts.pory"
	.string "Another paddock$"

PinestampRanch_EventScript_Deng_Text_12:
# 132 "data/maps/PinestampRanch/scripts.pory"
	.string "The loan$"

PinestampRanch_EventScript_Deng_Text_13:
# 134 "data/maps/PinestampRanch/scripts.pory"
	.string "How it works$"

PinestampRanch_EventScript_Deng_Text_14:
# 135 "data/maps/PinestampRanch/scripts.pory"
	.string "Goodbye$"

PinestampRanch_EventScript_Deng_Text_15:
# 171 "data/maps/PinestampRanch/scripts.pory"
	.string "Right, then. Back to work!$"

PinestampRanch_EventScript_OfferPaddock_Text_0:
# 179 "data/maps/PinestampRanch/scripts.pory"
	.string "Would you look at it! The barn's still\n"
	.string "standing. A bit of paint and it'll be as\l"
	.string "good as new.\p"
	.string "What we haven't got is a fence. And\n"
	.string "without a fence, what you've got isn't a\l"
	.string "ranch. It's a view.$"

PinestampRanch_EventScript_OfferPaddock_Text_1:
# 181 "data/maps/PinestampRanch/scripts.pory"
	.string "A paddock for six Pokémon comes to\n"
	.string "¥20,000.\p"
	.string "Or the bank will lend it to us: ¥1,100\n"
	.string "each market day, twenty times over. It\l"
	.string "comes out of the ranch's account, and\l"
	.string "if that's short one week, they'll wait.$"

PinestampRanch_EventScript_OfferPaddock_Text_2:
# 183 "data/maps/PinestampRanch/scripts.pory"
	.string "Pay ¥20,000$"

PinestampRanch_EventScript_OfferPaddock_Text_3:
# 183 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the loan$"

PinestampRanch_EventScript_OfferPaddock_Text_4:
# 183 "data/maps/PinestampRanch/scripts.pory"
	.string "Not yet$"

PinestampRanch_EventScript_OfferPaddock_Text_5:
# 189 "data/maps/PinestampRanch/scripts.pory"
	.string "No rush. I'll get on with the barn. Bring\n"
	.string "some Pokémon to look at next time, will\l"
	.string "you?$"

PinestampRanch_EventScript_OfferPaddock_Text_6:
# 198 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. There's always\n"
	.string "the loan, if you'd like to start today.$"

PinestampRanch_EventScript_OfferPaddock_Text_7:
# 204 "data/maps/PinestampRanch/scripts.pory"
	.string "Then let's get some posts in the\n"
	.string "ground! Mind your feet.$"

PinestampRanch_EventScript_OfferPaddock_Text_8:
# 219 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER}'s first paddock!$"

PinestampRanch_EventScript_Lessons_Text_0:
# 233 "data/maps/PinestampRanch/scripts.pory"
	.string "A field of your own! And you've got me,\n"
	.string "too. I'll see that everybody gets their\l"
	.string "breakfast, up to six of them, as long as\l"
	.string "there's feed in the bin.$"

PinestampRanch_EventScript_Lessons_Text_1:
# 234 "data/maps/PinestampRanch/scripts.pory"
	.string "Here, take my number. If you're ever far\n"
	.string "away and wondering how they're all\l"
	.string "doing, just call.$"

PinestampRanch_EventScript_Lessons_Text_2:
# 237 "data/maps/PinestampRanch/scripts.pory"
	.string "Deng was added to the Rotom Phone's\n"
	.string "contacts!$"

PinestampRanch_EventScript_Lessons_Text_3:
# 242 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed, and look how they follow\n"
	.string "you about! They've made up their minds.\p"
	.string "Those two are yours now. Look after\n"
	.string "each other!$"

PinestampRanch_EventScript_Lessons_Text_4:
# 244 "data/maps/PinestampRanch/scripts.pory"
	.string "The pair of Wooloo are {PLAYER}'s now!$"

PinestampRanch_EventScript_Lessons_Text_5:
# 249 "data/maps/PinestampRanch/scripts.pory"
	.string "You rang! It's nice to know somebody's\n"
	.string "thinking of us.\p"
	.string "I've had a delivery, by the way. There\n"
	.string "was a bit too much, so I've put it in\l"
	.string "your bin.$"

PinestampRanch_EventScript_Lessons_Text_6:
# 252 "data/maps/PinestampRanch/scripts.pory"
	.string "Or I would have, but the bin's full! You\n"
	.string "hardly need it, do you?$"

PinestampRanch_EventScript_Lessons_Text_7:
# 255 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed put in the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Lessons_Text_8:
# 261 "data/maps/PinestampRanch/scripts.pory"
	.string "You sold it! The florist's been after\n"
	.string "wool like that for years.\p"
	.string "I made something out of the first bit\n"
	.string "we combed. It's for your cottage.$"

PinestampRanch_EventScript_Lessons_Text_9:
# 264 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received a Wool Rug! It's in\n"
	.string "the cottage's furniture catalogue.$"

PinestampRanch_EventScript_Lessons_Text_10:
# 267 "data/maps/PinestampRanch/scripts.pory"
	.string "And if you've wool to spare, stuff a\n"
	.string "cushion with it. Three fleeces each, at\l"
	.string "your work table. They sell for a good bit\l"
	.string "more than the wool does.$"

PinestampRanch_EventScript_Lessons_Text_11:
# 270 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make a wool\n"
	.string "cushion!$"

PinestampRanch_EventScript_Lessons_Text_12:
# 275 "data/maps/PinestampRanch/scripts.pory"
	.string "You made your own feed! That's it.\n"
	.string "That's the whole secret. The farm feeds\l"
	.string "the ranch, and the ranch pays for the\l"
	.string "farm.\p"
	.string "Try this, next time. A few carrots in\n"
	.string "with the wheat, and it goes more than\l"
	.string "twice as far.$"

PinestampRanch_EventScript_Lessons_Text_13:
# 278 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make better\n"
	.string "hay!$"

PinestampRanch_EventScript_Lessons_Text_14:
# 281 "data/maps/PinestampRanch/scripts.pory"
	.string "That's keeping them seen to. There's\n"
	.string "one thing left I'd like to show you,\l"
	.string "though.$"

PinestampRanch_EventScript_Lessons_Text_15:
# 285 "data/maps/PinestampRanch/scripts.pory"
	.string "You've hatched one! I've got something\n"
	.string "for you, but your Bag's full to bursting.\l"
	.string "Make a bit of room and come back, will\l"
	.string "you?$"

PinestampRanch_EventScript_Lessons_Text_16:
# 289 "data/maps/PinestampRanch/scripts.pory"
	.string "Look at that! There wasn't anybody\n"
	.string "there yesterday, and now there is. I\l"
	.string "never get tired of it.$"

PinestampRanch_EventScript_Lessons_Text_17:
# 291 "data/maps/PinestampRanch/scripts.pory"
	.string "Give that to one of a pair to hold, and\n"
	.string "the young one's likely to take after it\l"
	.string "in temper. It keeps the kind, too, if\l"
	.string "they're from far away.$"

PinestampRanch_EventScript_Lessons_Text_18:
# 292 "data/maps/PinestampRanch/scripts.pory"
	.string "People will be asking now, you know. If\n"
	.string "somebody wants a Pokémon like one of\l"
	.string "ours, they'll pin it up on the farm's\l"
	.string "notice board. Come and see me if you've\l"
	.string "got one to send.$"

PinestampRanch_EventScript_Lessons_Text_19:
# 295 "data/maps/PinestampRanch/scripts.pory"
	.string "Somebody to share the work with! It's a\n"
	.string "different place already, isn't it?\p"
	.string "I was clearing out the barn for them,\n"
	.string "and look what was under the old straw.\l"
	.string "It's only right that you have it.$"

PinestampRanch_EventScript_Lessons_Text_20:
# 298 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥3,000!$"

PinestampRanch_EventScript_Lessons_Text_21:
# 301 "data/maps/PinestampRanch/scripts.pory"
	.string "Anybody who's good at something gets\n"
	.string "better at it. Pay them well, and they'll\l"
	.string "get better faster.$"

PinestampRanch_EventScript_Lessons_Text_22:
# 304 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see those books. Wages paid, and\n"
	.string "there's still something left over?\l"
	.string "You've done it! The place pays for\l"
	.string "itself.\p"
	.string "I never managed that, you know. Not on\n"
	.string "my own.$"

PinestampRanch_EventScript_Lessons_Text_23:
# 307 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. But if you ever want a second\l"
	.string "paddock, I'll do it for half the price.\l"
	.string "¥6,000, and I'll bring my own hammer.$"

PinestampRanch_EventScript_Lessons_Text_24:
# 309 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. And as you've already paid for both\l"
	.string "the paddocks, here's half of the second\l"
	.string "one back.$"

PinestampRanch_EventScript_Lessons_Text_25:
# 311 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥6,000!$"

PinestampRanch_EventScript_Lessons_Text_26:
# 315 "data/maps/PinestampRanch/scripts.pory"
	.string "One thing, though. A place this size\n"
	.string "costs a bit to keep up. Paint, nails, the\l"
	.string "odd hinge. It's ¥500 each market day,\l"
	.string "out of the account.$"

PinestampRanch_EventScript_Lessons_Text_27:
# 316 "data/maps/PinestampRanch/scripts.pory"
	.string "And it isn't only us it's paid for. Every\n"
	.string "time you sell something in Pinestamp, or\l"
	.string "pay somebody who lives there, the town\l"
	.string "does a bit better.\p"
	.string "Ask me about the town, when you've a\n"
	.string "minute. There are one or two things\l"
	.string "people have been hoping for.$"

PinestampRanch_EventScript_NextLesson_Text_0:
# 333 "data/maps/PinestampRanch/scripts.pory"
	.string "Now, the last thing. Let's see if the\n"
	.string "books can finish a market with more in\l"
	.string "them than they started with, wages and\l"
	.string "all.$"

PinestampRanch_EventScript_BreedLesson_Text_0:
# 340 "data/maps/PinestampRanch/scripts.pory"
	.string "You know what this place could do with?\n"
	.string "Some little ones!\p"
	.string "Tell me which two to put together, and\n"
	.string "I'll make them up a bed in the barn. They\l"
	.string "have to get along, mind. You can't argue\l"
	.string "them into it.$"

PinestampRanch_EventScript_BreedLesson_Text_1:
# 341 "data/maps/PinestampRanch/scripts.pory"
	.string "If they've both had their feed, there\n"
	.string "might be an egg in the morning. It needs\l"
	.string "a day in the straw, and then it's ready.\l"
	.string "I won't let it hatch until you're here to\l"
	.string "see it!$"

PinestampRanch_EventScript_BreedLesson_Text_2:
# 342 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave some room for it, that's all. An\n"
	.string "egg takes up a place, the same as\l"
	.string "anybody else.$"

PinestampRanch_EventScript_HandsLesson_Text_0:
# 348 "data/maps/PinestampRanch/scripts.pory"
	.string "How are you finding it? It's a lot for\n"
	.string "one person, the farm and the ranch. I\l"
	.string "should know. I'm nearly one person\l"
	.string "myself.\p"
	.string "Why don't you hire somebody? There are\n"
	.string "people in town who'd be glad of the\l"
	.string "work, and I know who's good at what.$"

PinestampRanch_EventScript_HandsLesson_Text_1:
# 349 "data/maps/PinestampRanch/scripts.pory"
	.string "Their wages come out of the ranch's\n"
	.string "account, so pay a bit into it first. Ask\l"
	.string "me for the books, or look on the shelf in\l"
	.string "your cottage.\p"
	.string "What you sell yourself still goes in\n"
	.string "your purse. The account's only for what\l"
	.string "the ranch does without you.$"

PinestampRanch_EventScript_HandsLesson_Text_2:
# 350 "data/maps/PinestampRanch/scripts.pory"
	.string "There's a spare bed for one in my loft.\n"
	.string "If you want more, we'll need somewhere\l"
	.string "for them to sleep.$"

PinestampRanch_EventScript_BringPair_Text_0:
# 356 "data/maps/PinestampRanch/scripts.pory"
	.string "Wait there a minute. I've got two\n"
	.string "friends for you to meet.$"

PinestampRanch_EventScript_BringPair_Text_1:
# 363 "data/maps/PinestampRanch/scripts.pory"
	.string "There! Two Wooloo. I brought them with\n"
	.string "me. You won't find any in the wild around\l"
	.string "here.\p"
	.string "Give them both some feed and a good\n"
	.string "brush, on the same day, and we'll see\l"
	.string "what they make of you.$"

PinestampRanch_EventScript_BringPair_Text_2:
# 364 "data/maps/PinestampRanch/scripts.pory"
	.string "I've put a bit of feed in the bin to\n"
	.string "start you off.$"

PinestampRanch_EventScript_Hint_Text_0:
# 374 "data/maps/PinestampRanch/scripts.pory"
	.string "I've got two friends for you to meet,\n"
	.string "but there isn't room for them both!\l"
	.string "Take somebody along with you, and then\l"
	.string "come and see me.$"

PinestampRanch_EventScript_Hint_Text_1:
# 377 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed both the Wooloo and brush them, on\n"
	.string "the same day. Just go into the paddock\l"
	.string "and say hello to them.$"

PinestampRanch_EventScript_Hint_Text_2:
# 379 "data/maps/PinestampRanch/scripts.pory"
	.string "Next time you're out of town, give me a\n"
	.string "ring. It's in your Rotom Phone, under\l"
	.string "CALL. I'll tell you how they all are.$"

PinestampRanch_EventScript_Hint_Text_3:
# 381 "data/maps/PinestampRanch/scripts.pory"
	.string "Wool next! When there's a fleece ready,\n"
	.string "collect it, then take it to the florist\l"
	.string "on market day. Wednesdays and\l"
	.string "Saturdays, mind.$"

PinestampRanch_EventScript_Hint_Text_4:
# 385 "data/maps/PinestampRanch/scripts.pory"
	.string "If you want to hire somebody, pay a bit\n"
	.string "into the account first. It's the books\l"
	.string "you'll want to look at.$"

PinestampRanch_EventScript_Hint_Text_5:
# 387 "data/maps/PinestampRanch/scripts.pory"
	.string "Have you seen who's looking for work?\n"
	.string "I'll show you. It's ¥800 to begin with.$"

PinestampRanch_EventScript_Hint_Text_6:
# 392 "data/maps/PinestampRanch/scripts.pory"
	.string "It doesn't count if there's nobody to\n"
	.string "pay! Hire somebody again, and let's see\l"
	.string "if the books come out ahead.$"

PinestampRanch_EventScript_Hint_Text_7:
# 394 "data/maps/PinestampRanch/scripts.pory"
	.string "We want a market that ends in profit,\n"
	.string "with the wages paid. Somebody on the\l"
	.string "stall would help, if there's plenty in\l"
	.string "the store.$"

PinestampRanch_EventScript_Hint_Text_8:
# 399 "data/maps/PinestampRanch/scripts.pory"
	.string "It's rocking about in there! Go on, go\n"
	.string "and see who it is.$"

PinestampRanch_EventScript_Hint_Text_9:
# 401 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg! It's keeping warm in the\n"
	.string "straw. Come back tomorrow, and it'll be\l"
	.string "ready.$"

PinestampRanch_EventScript_Hint_Text_10:
# 403 "data/maps/PinestampRanch/scripts.pory"
	.string "Pick two of them who get along. It's\n"
	.string "under PAIRS, when you look at the herd.\l"
	.string "Then keep them fed, and look in each\l"
	.string "morning.$"

PinestampRanch_EventScript_Hint_Text_11:
# 406 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed's only wheat, you know. If you grow\n"
	.string "some, you can make your own at the work\l"
	.string "table in your cottage.$"

PinestampRanch_EventScript_Tip_Text_0:
# 416 "data/maps/PinestampRanch/scripts.pory"
	.string "It's a bit quiet, isn't it? Leave a\n"
	.string "Pokémon or two here. Anything woolly,\l"
	.string "milky or good at laying eggs!$"

PinestampRanch_EventScript_Tip_Text_1:
# 418 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty! Nobody makes\n"
	.string "anything on an empty stomach.$"

PinestampRanch_EventScript_Tip_Text_2:
# 420 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} didn't get anything to\n"
	.string "eat yesterday. Go and see to that\l"
	.string "first, would you?$"

PinestampRanch_EventScript_Tip_Text_3:
# 422 "data/maps/PinestampRanch/scripts.pory"
	.string "There isn't enough in the account, so\n"
	.string "{STR_VAR_1} stayed at home. Pay\l"
	.string "some in, and I'll send word.$"

PinestampRanch_EventScript_Tip_Text_4:
# 424 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more! Go\n"
	.string "and collect it, or it'll go to waste.$"

PinestampRanch_EventScript_Tip_Text_5:
# 426 "data/maps/PinestampRanch/scripts.pory"
	.string "We're nearly out of feed. I'd top the bin\n"
	.string "up if I were you.$"

PinestampRanch_EventScript_Tip_Text_6:
# 428 "data/maps/PinestampRanch/scripts.pory"
	.string "Ready for you to collect:\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_Tip_Text_7:
# 430 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg rocking about in the\n"
	.string "straw! It's ready when you are.$"

PinestampRanch_EventScript_Tip_Text_8:
# 432 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg keeping warm in the\n"
	.string "straw. It should be ready tomorrow.$"

PinestampRanch_EventScript_Tip_Text_9:
# 434 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} hasn't had a brush\n"
	.string "today. The better they know you, the\l"
	.string "more they make!$"

PinestampRanch_EventScript_Tip_Text_10:
# 436 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed and happy, the lot of them.\n"
	.string "You've a gift for this.$"

PinestampRanch_EventScript_HowItWorks_Text_0:
# 442 "data/maps/PinestampRanch/scripts.pory"
	.string "Bring me Pokémon that like farm life.\n"
	.string "Wooloo and Mareep for wool, Miltank and\l"
	.string "Skiddo for milk, Chansey for eggs.\p"
	.string "Combee make Honey, and Lechonk dig up\n"
	.string "mushrooms. Those go straight into your\l"
	.string "Bag.$"

PinestampRanch_EventScript_HowItWorks_Text_1:
# 443 "data/maps/PinestampRanch/scripts.pory"
	.string "Tell me at the barn who's staying and\n"
	.string "who's going. They're still yours, and you\l"
	.string "can take them along whenever you like.\l"
	.string "Nothing about them changes, except\l"
	.string "that they'll know you better.$"

PinestampRanch_EventScript_HowItWorks_Text_2:
# 444 "data/maps/PinestampRanch/scripts.pory"
	.string "Each of them eats one feed a day, out\n"
	.string "of the bin. I'll feed six for you. Brush\l"
	.string "them when you can!\p"
	.string "A hungry one doesn't make anything, and\n"
	.string "sulks a bit. But it won't run off.$"

PinestampRanch_EventScript_HowItWorks_Text_3:
# 445 "data/maps/PinestampRanch/scripts.pory"
	.string "The stars are how good they are at it.\n"
	.string "They're born with some of that, and the\l"
	.string "rest is how well they know you.\p"
	.string "A Lillipup or a Growlithe is worth\n"
	.string "having, too. With one of those about,\l"
	.string "you can collect from everybody at once.$"

PinestampRanch_EventScript_HowItWorks_Text_4:
# 448 "data/maps/PinestampRanch/scripts.pory"
	.string "As for eggs, it's just like a day care. A\n"
	.string "pair that get along might have one each\l"
	.string "morning, if they've both eaten and\l"
	.string "there's room for it.\p"
	.string "What's in it takes after the two of\n"
	.string "them. Ditto's no use for wool, but it\l"
	.string "gets along with nearly anybody.$"

PinestampRanch_EventScript_HowItWorks_Text_5:
# 449 "data/maps/PinestampRanch/scripts.pory"
	.string "It takes a day, and then it waits for\n"
	.string "you. The little one starts work two days\l"
	.string "after that. Or take the egg with you,\l"
	.string "and walk it yourself.$"

PinestampRanch_EventScript_HowItWorks_Text_6:
# 452 "data/maps/PinestampRanch/scripts.pory"
	.string "If you hire somebody, you choose what\n"
	.string "they do. Field hands pick, water and sow\l"
	.string "the same again. Stock hands see to the\l"
	.string "animals. Stall keepers sell for you on\l"
	.string "market days.\p"
	.string "They're not quite as good at it as you\n"
	.string "are, but they don't go wandering off\l"
	.string "round Tosa.$"

PinestampRanch_EventScript_HowItWorks_Text_7:
# 453 "data/maps/PinestampRanch/scripts.pory"
	.string "They're paid every market day, out of\n"
	.string "the account. If there isn't enough,\l"
	.string "they stay at home until there is.\l"
	.string "Nobody here works for nothing, but\l"
	.string "nobody walks out, either.$"

PinestampRanch_EventScript_HowItWorks_Text_8:
# 454 "data/maps/PinestampRanch/scripts.pory"
	.string "If there's a Ponyta or a Mudbray here\n"
	.string "that's old enough, you could have a\l"
	.string "driver, too. Changu Airport's cargo hall\l"
	.string "pays a quarter more than the market\l"
	.string "does. It doesn't do much for Pinestamp,\l"
	.string "though.$"

PinestampRanch_EventScript_HowItWorks_Text_9:
# 457 "data/maps/PinestampRanch/scripts.pory"
	.string "The town grows when you sell to it, hire\n"
	.string "from it, or help with something on its\l"
	.string "list. It never shrinks, so take your\l"
	.string "time.\p"
	.string "And if you sign a contract, put that\n"
	.string "much by. I'll hand it over when the\l"
	.string "market shuts, before anybody else can\l"
	.string "sell it.$"

PinestampRanch_EventScript_Build_Text_0:
# 468 "data/maps/PinestampRanch/scripts.pory"
	.string "A bunkhouse, next to the barn? Three\n"
	.string "beds, a stove, and a door that shuts.\l"
	.string "You could have three people here at\l"
	.string "once.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_1:
# 470 "data/maps/PinestampRanch/scripts.pory"
	.string "Another paddock? There's room to the\n"
	.string "west. Six more places, and a pond this\l"
	.string "time!\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_2:
# 476 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. It isn't going anywhere.$"

PinestampRanch_EventScript_Build_Text_3:
# 483 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. It'll keep!$"

PinestampRanch_EventScript_Build_Text_4:
# 486 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! Stand back, and mind your toes.$"

PinestampRanch_EventScript_Build_Text_5:
# 502 "data/maps/PinestampRanch/scripts.pory"
	.string "The bunkhouse is built! There's room for\n"
	.string "three hands now.$"

PinestampRanch_EventScript_Build_Text_6:
# 504 "data/maps/PinestampRanch/scripts.pory"
	.string "The second paddock's ready! There's\n"
	.string "room for six more now.$"

PinestampRanch_EventScript_Hands_Text_0:
# 522 "data/maps/PinestampRanch/scripts.pory"
	.string "Hire {STR_VAR_1}? It's ¥{STR_VAR_2} now and every\nmarket day, out of the account.$"

PinestampRanch_EventScript_Hands_Text_1:
# 529 "data/maps/PinestampRanch/scripts.pory"
	.string "Let {STR_VAR_1} go? You can always\n"
	.string "ask again.$"

PinestampRanch_EventScript_Hands_Text_2:
# 539 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went back to town.$"

PinestampRanch_EventScript_Hire_Text_0:
# 565 "data/maps/PinestampRanch/scripts.pory"
	.string "It didn't work out with {STR_VAR_1}\n"
	.string "just now.$"

PinestampRanch_EventScript_Hire_Text_1:
# 572 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} works at the ranch now!$"

PinestampRanch_EventScript_Hand_Text_0:
# 586 "data/maps/PinestampRanch/scripts.pory"
	.string "The beds are done for today. I was up\n"
	.string "before the Pidgey!\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_1:
# 588 "data/maps/PinestampRanch/scripts.pory"
	.string "They've been good as gold today. Well,\n"
	.string "nearly all of them.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_2:
# 590 "data/maps/PinestampRanch/scripts.pory"
	.string "I'm counting what's in the store before\n"
	.string "the next market.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_3:
# 593 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see$"

PinestampRanch_EventScript_Hand_Text_4:
# 593 "data/maps/PinestampRanch/scripts.pory"
	.string "No, thanks$"

PinestampRanch_EventScript_BuyHatchery_Text_0:
# 605 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery? There's a spot west of the\n"
	.string "barn, by the trees. With a shed of its\l"
	.string "own, we could look after two pairs at\l"
	.string "once.\p"
	.string "It comes to ¥12,000. Shall I start?$"

PinestampRanch_EventScript_BuyHatchery_Text_1:
# 608 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. One pair's plenty to be\n"
	.string "going on with.$"

PinestampRanch_EventScript_BuyHatchery_Text_2:
# 618 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! I've got the planks already. I\n"
	.string "was hoping you'd say that.$"

PinestampRanch_EventScript_BuyHatchery_Text_3:
# 633 "data/maps/PinestampRanch/scripts.pory"
	.string "The hatchery's built! There's room for\n"
	.string "two pairs now.$"

PinestampRanch_EventScript_Order_Text_0:
# 644 "data/maps/PinestampRanch/scripts.pory"
	.string "Nobody's asking for anybody just now.$"

PinestampRanch_EventScript_Order_Text_1:
# 650 "data/maps/PinestampRanch/scripts.pory"
	.string "Have we got one like that? You show me\n"
	.string "which.$"

PinestampRanch_EventScript_Order_Text_2:
# 656 "data/maps/PinestampRanch/scripts.pory"
	.string "No hurry! It'll stay up on the board\n"
	.string "until they find somebody else.$"

PinestampRanch_EventScript_Order_Text_3:
# 661 "data/maps/PinestampRanch/scripts.pory"
	.string "Hang on! {STR_VAR_1} is shiny! You\n"
	.string "might never see another. Really send\l"
	.string "it?$"

PinestampRanch_EventScript_Order_Text_4:
# 665 "data/maps/PinestampRanch/scripts.pory"
	.string "Phew. I'd have cried.$"

PinestampRanch_EventScript_Order_Text_5:
# 673 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1}, for {STR_VAR_3}?\n"
	.string "They'll pay ¥{STR_VAR_2}.$"

PinestampRanch_EventScript_Order_Text_6:
# 677 "data/maps/PinestampRanch/scripts.pory"
	.string "You won't get {STR_VAR_1} back, you\n"
	.string "know. Are you quite sure?$"

PinestampRanch_EventScript_Order_Text_7:
# 682 "data/maps/PinestampRanch/scripts.pory"
	.string "I don't blame you. {STR_VAR_1} can\n"
	.string "stay right here.$"

PinestampRanch_EventScript_Order_Text_8:
# 694 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went off without a\n"
	.string "backward glance. It's going to be spoilt\l"
	.string "rotten.\p"
	.string "They paid ¥{STR_VAR_2}, and it's\n"
	.string "gone in the ranch's account.$"

PinestampRanch_EventScript_AskSend_Text_0:
# 701 "data/maps/PinestampRanch/scripts.pory"
	.string "Yes$"

PinestampRanch_EventScript_AskSend_Text_1:
# 701 "data/maps/PinestampRanch/scripts.pory"
	.string "No$"

PinestampRanch_EventScript_Egg_Text_0:
# 727 "data/maps/PinestampRanch/scripts.pory"
	.string "The egg's rocking about!\n"
	.string "It looks ready to hatch.$"

PinestampRanch_EventScript_Egg_Text_1:
# 729 "data/maps/PinestampRanch/scripts.pory"
	.string "Watch it hatch$"

PinestampRanch_EventScript_Egg_Text_2:
# 729 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the egg$"

PinestampRanch_EventScript_Egg_Text_3:
# 729 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave it$"

PinestampRanch_EventScript_Egg_Text_4:
# 736 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg, snug in the straw.\n"
	.string "It should hatch tomorrow.$"

PinestampRanch_EventScript_Egg_Text_5:
# 743 "data/maps/PinestampRanch/scripts.pory"
	.string "Clean straw, with a hollow in the middle.\n"
	.string "All it needs is an egg.$"

PinestampRanch_EventScript_Hatch_Text_0:
# 756 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has joined the herd! It\n"
	.string "can start work in two days' time.$"

PinestampRanch_EventScript_TakeEgg_Text_0:
# 765 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for an\n"
	.string "egg.$"

PinestampRanch_EventScript_TakeEgg_Text_1:
# 769 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} took the egg.\n"
	.string "It's lovely and warm.$"

PinestampRanch_EventScript_BuyFeed_Text_0:
# 778 "data/maps/PinestampRanch/scripts.pory"
	.string "There's {STR_VAR_1} in the bin. How\n"
	.string "much more would you like?$"

PinestampRanch_EventScript_BuyFeed_Text_1:
# 784 "data/maps/PinestampRanch/scripts.pory"
	.string "It's cheaper to grow it, anyway!$"

PinestampRanch_EventScript_BuyFeed_Text_2:
# 790 "data/maps/PinestampRanch/scripts.pory"
	.string "You're a bit short for that much, I'm\n"
	.string "afraid.$"

PinestampRanch_EventScript_BuyFeed_Text_3:
# 795 "data/maps/PinestampRanch/scripts.pory"
	.string "Straight in the bin with it! They'll be\n"
	.string "pleased.$"

PinestampRanch_EventScript_Loan_Text_0:
# 803 "data/maps/PinestampRanch/scripts.pory"
	.string "Payments left: {STR_VAR_1}. One\n"
	.string "goes out of the ranch's account each\l"
	.string "market day.\p"
	.string "Pay the rest off now, for\n"
	.string "¥{STR_VAR_2} from your purse?$"

PinestampRanch_EventScript_Loan_Text_1:
# 809 "data/maps/PinestampRanch/scripts.pory"
	.string "That's that! Every post in that fence\n"
	.string "is yours.$"

PinestampRanch_EventScript_Loan_Text_2:
# 811 "data/maps/PinestampRanch/scripts.pory"
	.string "Not quite enough. Never mind! A bit at a\n"
	.string "time does it.$"

PinestampRanch_EventScript_Loan_Text_3:
# 814 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. A bit at a time does it.$"

PinestampRanch_EventScript_Animal_Text_0:
# 884 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} gives you a long, hungry\n"
	.string "look.$"

PinestampRanch_EventScript_Animal_Text_1:
# 885 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more!\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_2:
# 886 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks proud of itself.\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_3:
# 887 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} sniffs at your pockets.\n"
	.string "It'd like something to eat.$"

PinestampRanch_EventScript_Animal_Text_4:
# 888 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} leans against you. It'd\n"
	.string "love a good brush.$"

PinestampRanch_EventScript_Animal_Text_5:
# 889 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is delighted to see you!$"

PinestampRanch_EventScript_Animal_Text_6:
# 890 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks quite at home\n"
	.string "here.$"

PinestampRanch_EventScript_SayCare_Text_0:
# 917 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has already eaten\n"
	.string "today. It doesn't want any more.$"

PinestampRanch_EventScript_SayCare_Text_1:
# 919 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is already as smooth as\n"
	.string "it's going to get today.$"

PinestampRanch_EventScript_SayCare_Text_2:
# 922 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty. Deng sells feed,\n"
	.string "or you can make your own from wheat.$"

PinestampRanch_EventScript_SayCare_Text_3:
# 924 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing to collect just now.$"

PinestampRanch_EventScript_SayCare_Text_4:
# 927 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the farm store.\n"
	.string "It'll have to wait.$"

PinestampRanch_EventScript_SayCare_Text_5:
# 930 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the Bag. It'll\n"
	.string "have to wait.$"

PinestampRanch_EventScript_SayCare_Text_6:
# 934 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} ate every last bit!$"

PinestampRanch_EventScript_SayCare_Text_7:
# 937 "data/maps/PinestampRanch/scripts.pory"
	.string "You gave {STR_VAR_1} a good brush.\n"
	.string "It wriggled with joy!$"

PinestampRanch_EventScript_SayCare_Text_8:
# 941 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}!$"

PinestampRanch_EventScript_SayCare_Text_9:
# 943 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}. There\n"
	.string "wasn't room for the rest.$"

PinestampRanch_EventScript_TakeAnimal_Text_0:
# 954 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_TakeAnimal_Text_1:
# 960 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along? You'll\n"
	.string "collect what it's made first, and\l"
	.string "anything that doesn't fit will be left\l"
	.string "behind.$"

PinestampRanch_EventScript_TakeAnimal_Text_2:
# 962 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along with you?$"

PinestampRanch_EventScript_TakeAnimal_Text_3:
# 973 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} joined your party!$"

PinestampRanch_EventScript_Place_Text_0:
# 1013 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and a few bits of hay\n"
	.string "floating in it.$"

PinestampRanch_EventScript_Place_Text_1:
# 1015 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay to nibble at between\n"
	.string "meals. Somebody's been using it as a\l"
	.string "pillow.$"

PinestampRanch_EventScript_Place_Text_2:
# 1017 "data/maps/PinestampRanch/scripts.pory"
	.string "A rain butt. It's nearly full. This is\n"
	.string "Pinestamp, after all.$"

PinestampRanch_EventScript_Place_Text_3:
# 1019 "data/maps/PinestampRanch/scripts.pory"
	.string "A stake with a bit of string on it.\n"
	.string "“Paddock goes here! Deng”$"

PinestampRanch_EventScript_Place_Text_4:
# 1021 "data/maps/PinestampRanch/scripts.pory"
	.string "A big old barn. You can hear Deng's\n"
	.string "broom has been busy, but there's nobody\l"
	.string "living here yet.$"

PinestampRanch_EventScript_Place_Text_5:
# 1029 "data/maps/PinestampRanch/scripts.pory"
	.string "“Hatchery. Quiet, please!”\n"
	.string "There's a little egg painted on it.$"

PinestampRanch_EventScript_Place_Text_6:
# 1037 "data/maps/PinestampRanch/scripts.pory"
	.string "“Bunkhouse. Boots off!”\n"
	.string "There's a little bed painted on it.$"

PinestampRanch_EventScript_Place_Text_7:
# 1039 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and somebody's hoofprint\n"
	.string "on the rim.$"

PinestampRanch_EventScript_Place_Text_8:
# 1041 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay. It's the good stuff, from\n"
	.string "the top of the pile.$"

PinestampRanch_EventScript_Place_Text_9:
# 1043 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut this gate, too!”\n"
	.string "There isn't a gate here, either.$"

PinestampRanch_EventScript_Place_Text_10:
# 1045 "data/maps/PinestampRanch/scripts.pory"
	.string "The water's clear and cold. Something\n"
	.string "small and quick darts away.$"

PinestampRanch_EventScript_Place_Text_11:
# 1047 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut the gate!”\n"
	.string "There isn't a gate.$"

PinestampRanch_EventScript_Place_Text_12:
# 1049 "data/maps/PinestampRanch/scripts.pory"
	.string "A bale of hay, taller than you are.$"

PinestampRanch_EventScript_FillBin_Text_0:
# 1059 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "There's none in the farm store to fill it\n"
	.string "up with. Deng sells it, or you can make it\l"
	.string "from wheat.$"

PinestampRanch_EventScript_FillBin_Text_1:
# 1062 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "Fill it up from the farm store? There's\n"
	.string "{STR_VAR_2} in there.$"

PinestampRanch_EventScript_FillBin_Text_2:
# 1066 "data/maps/PinestampRanch/scripts.pory"
	.string "The bin's already full to the brim.$"

PinestampRanch_EventScript_FillBin_Text_3:
# 1069 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed added to the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Sign_Text_0:
# 1078 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "Somebody's just wiped the moss off.$"

PinestampRanch_EventScript_Sign_Text_1:
# 1080 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "“{PLAYER} and Deng”$"

PinestampRanch_Text_FirstEgg::
# 851 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! It's Deng, at\n"
	.string "the ranch. We've got an egg! Our\l"
	.string "very first one!\p"
	.string "It's still warm. Come and see!\n"
	.string "Well, when you're passing.$"

PinestampRanch_Text_PairEgg::
# 855 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! There's an\n"
	.string "egg! Not one of Chansey's. This\l"
	.string "one's got somebody in it!\p"
	.string "Give it a day in the straw. I'll\n"
	.string "make it wait until you're here to\l"
	.string "see it hatch.$"

PinestampRanch_Text_NoFeed::
# 859 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. The feed bin's empty!\p"
	.string "They'll be all right, but\n"
	.string "nobody's going to make anything\l"
	.string "until there's something in it.\l"
	.string "Could you see to it?$"

PinestampRanch_Text_HandsUnpaid::
# 863 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. There wasn't enough in the\l"
	.string "account for the wages, so I've\l"
	.string "sent {STR_VAR_1} home.\p"
	.string "Pay some in when you can. The\n"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_LoanShort::
# 867 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng.\n"
	.string "There isn't enough in the\l"
	.string "ranch's account for the next\l"
	.string "payment on the loan.\p"
	.string "It's all right, they'll wait. But\n"
	.string "pay some in when you can! The\l"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_StoreFull::
# 871 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng. The\n"
	.string "farm store's full of\l"
	.string "{STR_VAR_1}! There isn't\l"
	.string "room for any more.\p"
	.string "You'd better sell some before\n"
	.string "you pick or collect anything\l"
	.string "else.$"
