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
	setvar VAR_0x8004, RANCH_BUILDING_MILKING_SHED
# 131 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 132 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_46
PinestampRanch_EventScript_Deng_45:
# 135 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_BIG_BARN
# 136 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 137 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_49
PinestampRanch_EventScript_Deng_48:
# 140 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_SHOW_RING
# 141 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 142 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_52
PinestampRanch_EventScript_Deng_51:
# 145 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 146 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Deng_55
PinestampRanch_EventScript_Deng_54:
# 149 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_16, 3
# 150 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_17, MULTI_B_PRESSED
# 151 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 152 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 153 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_Deng_59
# 158 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_Deng_60
# 160 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_Deng_61
# 162 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_Deng_62
# 164 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_Deng_63
# 166 "data/maps/PinestampRanch/scripts.pory"
	case 5, PinestampRanch_EventScript_Deng_64
# 168 "data/maps/PinestampRanch/scripts.pory"
	case 6, PinestampRanch_EventScript_Deng_65
# 173 "data/maps/PinestampRanch/scripts.pory"
	case 7, PinestampRanch_EventScript_Deng_66
# 177 "data/maps/PinestampRanch/scripts.pory"
	case 8, PinestampRanch_EventScript_Deng_67
# 180 "data/maps/PinestampRanch/scripts.pory"
	case 9, PinestampRanch_EventScript_Deng_68
# 183 "data/maps/PinestampRanch/scripts.pory"
	case 10, PinestampRanch_EventScript_Deng_69
# 185 "data/maps/PinestampRanch/scripts.pory"
	case 11, PinestampRanch_EventScript_Deng_70
# 188 "data/maps/PinestampRanch/scripts.pory"
	case 12, PinestampRanch_EventScript_Deng_71
# 191 "data/maps/PinestampRanch/scripts.pory"
	case 13, PinestampRanch_EventScript_Deng_72
# 195 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_18
PinestampRanch_EventScript_Deng_57:
# 197 "data/maps/PinestampRanch/scripts.pory"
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
# 133 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_12, 11
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_49:
# 138 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_13, 12
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_52:
# 143 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_14, 13
	goto PinestampRanch_EventScript_Deng_51

PinestampRanch_EventScript_Deng_55:
# 147 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_15, 2
	goto PinestampRanch_EventScript_Deng_54

PinestampRanch_EventScript_Deng_59:
# 154 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 155 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 156 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_60:
# 159 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyFeed
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_61:
# 161 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Loan
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_62:
# 163 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HowItWorks
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_63:
# 165 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyHatchery
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_64:
# 167 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Order
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_65:
# 169 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 170 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 171 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenBooksScreen
# 172 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_66:
# 174 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 175 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 176 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_67:
# 178 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
# 179 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_68:
# 181 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_PADDOCK2
# 182 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_69:
# 184 "data/maps/PinestampRanch/scripts.pory"
	call RanchTown_EventScript_OpenPage
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_70:
# 186 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_MILKING_SHED
# 187 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_71:
# 189 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_BIG_BARN
# 190 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_72:
# 192 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_SHOW_RING
# 193 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57


PinestampRanch_EventScript_OfferPaddock:
# 203 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_0
# 204 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 205 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_1
# 206 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 207 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_OfferPaddock_Text_2, PinestampRanch_EventScript_OfferPaddock_Text_3, PinestampRanch_EventScript_OfferPaddock_Text_4
# 208 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 209 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_OfferPaddock_3
# 210 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_OfferPaddock_4
# 212 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 213 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 214 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_1:
# 217 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 218 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_7
PinestampRanch_EventScript_OfferPaddock_6:
# 227 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 228 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_7
# 229 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 230 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 231 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 232 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 233 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 234 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 235 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 236 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 237 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 238 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 239 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyPaddockHere
# 240 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 241 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 242 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 243 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_8
# 244 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 245 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 246 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, TRUE
	return

PinestampRanch_EventScript_OfferPaddock_3:
# 209 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, FALSE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_4:
# 210 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, TRUE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_7:
# 219 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 20000
# 220 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_9
	goto PinestampRanch_EventScript_OfferPaddock_6

PinestampRanch_EventScript_OfferPaddock_9:
# 221 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 222 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_6
# 223 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return


PinestampRanch_EventScript_Lessons:
# 252 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
PinestampRanch_EventScript_Lessons_2:
# 253 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_DONE
	goto_if_eq PinestampRanch_EventScript_Lessons_3
	return

PinestampRanch_EventScript_Lessons_3:
# 254 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 255 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PADDOCK, PinestampRanch_EventScript_Lessons_7
# 264 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Lessons_8
# 271 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Lessons_9
# 283 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Lessons_10
# 297 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_Lessons_11
# 306 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Lessons_12
# 317 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Lessons_13
# 326 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Lessons_14
PinestampRanch_EventScript_Lessons_5:
# 342 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_NextLesson
# 343 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
	goto PinestampRanch_EventScript_Lessons_2

PinestampRanch_EventScript_Lessons_7:
# 256 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PADDOCK
# 257 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_0
# 258 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_1
# 259 "data/maps/PinestampRanch/scripts.pory"
	setflag FLAG_PINESTAMP_DENG_PHONE
# 260 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 261 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_2
# 262 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 263 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_8:
# 265 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_CARE
# 266 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_3
# 267 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 268 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_4
# 269 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 270 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_9:
# 272 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PHONE
# 273 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_5
# 274 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveWeeksFeed
# 275 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Lessons_15
# 278 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 279 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_7
# 280 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 281 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_10:
# 284 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_WOOL
# 285 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_8
# 286 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveRug
# 287 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 288 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_9
# 289 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 290 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 291 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_10
# 292 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnCushions
# 293 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 294 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_11
# 295 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 296 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_11:
# 298 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_FEED
# 299 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_12
# 300 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnHay
# 301 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 302 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_13
# 303 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 304 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 305 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_14
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_12:
# 307 "data/maps/PinestampRanch/scripts.pory"
	checkitemspace ITEM_EVERSTONE
# 308 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Lessons_19
# 312 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BREED
# 313 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_16
# 314 "data/maps/PinestampRanch/scripts.pory"
	giveitem ITEM_EVERSTONE
# 315 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_17
# 316 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_18
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_13:
# 318 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_HANDS
# 319 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_19
# 320 "data/maps/PinestampRanch/scripts.pory"
	addmoney 3000
# 321 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 322 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_20
# 323 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 324 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 325 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_21
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_14:
# 327 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BOOKS
# 328 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_22
# 329 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NoteLastLesson
# 330 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Lessons_22
# 333 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_24
# 334 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 335 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_25
# 336 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 337 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
PinestampRanch_EventScript_Lessons_21:
# 339 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_26
# 340 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_27
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_15:
# 276 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_6
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_19:
# 309 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_15
	return

PinestampRanch_EventScript_Lessons_22:
# 331 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_23
	goto PinestampRanch_EventScript_Lessons_21


PinestampRanch_EventScript_NextLesson:
# 349 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NextQuest
# 350 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 351 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_NextLesson_3
# 352 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_NextLesson_4
# 353 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_NextLesson_5
# 354 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_NextLesson_6
# 355 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_NextLesson_7
PinestampRanch_EventScript_NextLesson_1:
	return

PinestampRanch_EventScript_NextLesson_3:
# 351 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_CARE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_4:
# 352 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PHONE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_5:
# 353 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_WOOL
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_6:
# 354 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_FEED
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_7:
# 356 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BOOKS
# 357 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_NextLesson_Text_0
	goto PinestampRanch_EventScript_NextLesson_1


PinestampRanch_EventScript_BreedLesson:
# 364 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_0
# 365 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_1
# 366 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_2
# 367 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BREED
	return


PinestampRanch_EventScript_HandsLesson:
# 372 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_0
# 373 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_1
# 374 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_2
# 375 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_HANDS
	return


PinestampRanch_EventScript_BringPair:
# 380 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_0
# 381 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 382 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 383 "data/maps/PinestampRanch/scripts.pory"
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
# 384 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 385 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BringPairHere
# 386 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 387 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_1
# 388 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_2
	return


PinestampRanch_EventScript_Hint:
# 394 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 395 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Hint_3
# 402 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Hint_4
# 404 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Hint_5
# 406 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Hint_6
# 413 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Hint_7
# 420 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Hint_8
# 430 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_11
PinestampRanch_EventScript_Hint_1:
	return

PinestampRanch_EventScript_Hint_3:
# 396 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 397 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Hint_11
# 401 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_1
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_4:
# 403 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_2
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_5:
# 405 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_3
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_6:
# 407 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 408 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Hint_13
# 411 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_5
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_7:
# 414 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 415 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hint_16
# 418 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_7
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_8:
# 421 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 422 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_READY
	goto_if_eq PinestampRanch_EventScript_Hint_19
# 424 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_EGG
	goto_if_eq PinestampRanch_EventScript_Hint_20
# 427 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_10
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_11:
# 398 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_0
	return

PinestampRanch_EventScript_Hint_13:
# 409 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_4
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_16:
# 416 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_6
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_19:
# 423 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_8
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_20:
# 425 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_9
	goto PinestampRanch_EventScript_Hint_1


PinestampRanch_EventScript_Tip:
# 437 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTip
# 438 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 439 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NOBODY, PinestampRanch_EventScript_Tip_3
# 441 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NO_FEED, PinestampRanch_EventScript_Tip_4
# 443 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_HUNGRY, PinestampRanch_EventScript_Tip_5
# 445 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_AWAY, PinestampRanch_EventScript_Tip_6
# 447 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_FULL, PinestampRanch_EventScript_Tip_7
# 449 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_LOW_FEED, PinestampRanch_EventScript_Tip_8
# 451 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_SHOW, PinestampRanch_EventScript_Tip_9
# 453 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_SHOW_SOON, PinestampRanch_EventScript_Tip_10
# 455 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_READY, PinestampRanch_EventScript_Tip_11
# 457 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG_READY, PinestampRanch_EventScript_Tip_12
# 459 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG, PinestampRanch_EventScript_Tip_13
# 461 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_BRUSH, PinestampRanch_EventScript_Tip_14
# 464 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_12
PinestampRanch_EventScript_Tip_1:
	return

PinestampRanch_EventScript_Tip_3:
# 440 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_0
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_4:
# 442 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_1
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_5:
# 444 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_2
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_6:
# 446 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_3
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_7:
# 448 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_8:
# 450 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_5
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_9:
# 452 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_6
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_10:
# 454 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_7
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_11:
# 456 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_8
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_12:
# 458 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_9
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_13:
# 460 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_10
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_14:
# 462 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_11
	goto PinestampRanch_EventScript_Tip_1


PinestampRanch_EventScript_HowItWorks:
# 470 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_0
# 471 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_1
# 472 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_2
# 473 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_3
# 474 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 475 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_BREED
	goto_if_ge PinestampRanch_EventScript_HowItWorks_2
PinestampRanch_EventScript_HowItWorks_1:
# 479 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_ge PinestampRanch_EventScript_HowItWorks_5
PinestampRanch_EventScript_HowItWorks_4:
# 484 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_COUNT
	goto_if_ge PinestampRanch_EventScript_HowItWorks_8
PinestampRanch_EventScript_HowItWorks_7:
	return

PinestampRanch_EventScript_HowItWorks_2:
# 476 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_4
# 477 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_5
	goto PinestampRanch_EventScript_HowItWorks_1

PinestampRanch_EventScript_HowItWorks_5:
# 480 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_6
# 481 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_7
# 482 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_8
	goto PinestampRanch_EventScript_HowItWorks_4

PinestampRanch_EventScript_HowItWorks_8:
# 485 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_9
# 486 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_10
	goto PinestampRanch_EventScript_HowItWorks_7


PinestampRanch_EventScript_Build:
# 493 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 494 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 495 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 496 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 497 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_BUNKHOUSE, PinestampRanch_EventScript_Build_3
# 499 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_MILKING_SHED, PinestampRanch_EventScript_Build_4
# 501 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_BIG_BARN, PinestampRanch_EventScript_Build_5
# 503 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_SHOW_RING, PinestampRanch_EventScript_Build_6
# 506 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_4
PinestampRanch_EventScript_Build_1:
# 508 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 509 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 510 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Build_9
# 515 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 516 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 517 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 518 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Build_12
# 522 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_7
# 523 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 524 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 525 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 526 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 527 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 528 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 529 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 530 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 531 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 532 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 533 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 534 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 535 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 536 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 537 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 538 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_BUNKHOUSE, PinestampRanch_EventScript_Build_16
# 540 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_MILKING_SHED, PinestampRanch_EventScript_Build_17
# 542 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_BIG_BARN, PinestampRanch_EventScript_Build_18
# 544 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_SHOW_RING, PinestampRanch_EventScript_Build_19
# 547 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_12
PinestampRanch_EventScript_Build_14:
# 549 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 550 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Build_3:
# 498 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_0
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_4:
# 500 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_1
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_5:
# 502 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_2
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_6:
# 504 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_3
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_9:
# 511 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 512 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_5
	return

PinestampRanch_EventScript_Build_12:
# 519 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_6
	return

PinestampRanch_EventScript_Build_16:
# 539 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_8
	goto PinestampRanch_EventScript_Build_14

PinestampRanch_EventScript_Build_17:
# 541 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_9
	goto PinestampRanch_EventScript_Build_14

PinestampRanch_EventScript_Build_18:
# 543 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_10
	goto PinestampRanch_EventScript_Build_14

PinestampRanch_EventScript_Build_19:
# 545 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_11
	goto PinestampRanch_EventScript_Build_14


PinestampRanch_EventScript_Hands:
# 558 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 559 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 560 "data/maps/PinestampRanch/scripts.pory"
	waitstate
PinestampRanch_EventScript_Hands_2:
# 561 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CLOSED
	goto_if_ne PinestampRanch_EventScript_Hands_3
	return

PinestampRanch_EventScript_Hands_3:
# 562 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 563 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 564 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HIRE
	goto_if_eq PinestampRanch_EventScript_Hands_6
# 572 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_1
# 573 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 574 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 575 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_11
PinestampRanch_EventScript_Hands_5:
# 586 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 587 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 588 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 589 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 590 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Hands_2

PinestampRanch_EventScript_Hands_6:
# 565 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_0
# 566 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 567 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 568 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_9
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_9:
# 569 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hire
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_11:
# 576 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 577 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 578 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 579 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LetGoHere
# 580 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 581 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 582 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hands_Text_2
	return


PinestampRanch_EventScript_Hire:
# 597 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 598 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 599 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 600 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_HireHere
# 601 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 602 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 603 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 604 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 605 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, RANCH_HIRE_DONE
	goto_if_ne PinestampRanch_EventScript_Hire_2
# 611 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 612 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 613 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 614 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 615 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hire_Text_1
# 616 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 617 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Hire_2:
# 606 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 607 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 608 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hire_Text_0
	return


PinestampRanch_EventScript_Hand::
# 623 "data/maps/PinestampRanch/scripts.pory"
	lock
# 624 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 625 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetHandHere
# 626 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8004
# 627 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 628 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_FIELD, PinestampRanch_EventScript_Hand_3
# 630 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_STOCK, PinestampRanch_EventScript_Hand_4
# 633 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_2
PinestampRanch_EventScript_Hand_1:
# 635 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 636 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Hand_Text_3, PinestampRanch_EventScript_Hand_Text_4
# 637 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 638 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hand_7
PinestampRanch_EventScript_Hand_6:
# 642 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Hand_3:
# 629 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_0
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_4:
# 631 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_1
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_7:
# 639 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8008
# 640 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Hand_6


PinestampRanch_EventScript_BuyHatchery:
# 647 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 648 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_0, MSGBOX_YESNO
# 649 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_2
# 654 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 12000
# 655 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_5
# 660 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 661 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_2
# 662 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 663 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 664 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 665 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 666 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 667 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 668 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 669 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 670 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 671 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 672 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 673 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 674 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 675 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 676 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyHatchery_Text_3
# 677 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 678 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_BuyHatchery_2:
# 650 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 651 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_1
	return

PinestampRanch_EventScript_BuyHatchery_5:
# 656 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 657 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_6
	return


PinestampRanch_EventScript_Order:
# 685 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 686 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Order_2
# 690 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 691 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 692 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 693 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_1
# 694 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 695 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 696 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenOrderScreen
# 697 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 698 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CHOSE
	goto_if_ne PinestampRanch_EventScript_Order_5
# 702 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 703 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_8
PinestampRanch_EventScript_Order_7:
# 712 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 713 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 714 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 715 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 716 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_5
# 717 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 718 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 719 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Order_11
PinestampRanch_EventScript_Order_10:
# 724 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_16
# 728 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 729 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 730 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_SellToOrderHere
# 731 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 732 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 733 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 734 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 735 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 736 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_19
PinestampRanch_EventScript_Order_18:
	return

PinestampRanch_EventScript_Order_2:
# 687 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_0
	return

PinestampRanch_EventScript_Order_5:
# 699 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_2
	return

PinestampRanch_EventScript_Order_8:
# 704 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_3
# 705 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 706 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 707 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_13
	goto PinestampRanch_EventScript_Order_7

PinestampRanch_EventScript_Order_11:
# 720 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_6
# 721 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 722 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
	goto PinestampRanch_EventScript_Order_10

PinestampRanch_EventScript_Order_13:
# 708 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_4
	return

PinestampRanch_EventScript_Order_16:
# 725 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_7
	return

PinestampRanch_EventScript_Order_19:
# 737 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_8
	goto PinestampRanch_EventScript_Order_18


PinestampRanch_EventScript_AskSend:
# 744 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_AskSend_Text_0, PinestampRanch_EventScript_AskSend_Text_1
	return


PinestampRanch_EventScript_BoardOrder::
# 750 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 751 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BoardOrder_2
# 754 "data/maps/PinestampRanch/scripts.pory"
	addvar VAR_0x8007, 1
# 755 "data/maps/PinestampRanch/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 756 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 757 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 758 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 759 "data/maps/PinestampRanch/scripts.pory"
	hidemonpic
	return

PinestampRanch_EventScript_BoardOrder_2:
	return


PinestampRanch_EventScript_Egg:
# 767 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 768 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 769 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_READY, PinestampRanch_EventScript_Egg_3
# 778 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_EGG, PinestampRanch_EventScript_Egg_4
# 786 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Egg_Text_5
PinestampRanch_EventScript_Egg_1:
	return

PinestampRanch_EventScript_Egg_3:
# 770 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_0
# 771 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 772 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_1, PinestampRanch_EventScript_Egg_Text_2, PinestampRanch_EventScript_Egg_Text_3
# 773 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Egg_6
# 775 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_7
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_4:
# 779 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_4
# 780 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 781 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_3, PinestampRanch_EventScript_Egg_Text_2
# 782 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_10
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_6:
# 774 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_7:
# 776 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_10:
# 783 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1


PinestampRanch_EventScript_Hatch:
# 793 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 794 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 795 "data/maps/PinestampRanch/scripts.pory"
	callnative EggHatchAtRanch
# 796 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 797 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 798 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 799 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hatch_Text_0
	return


PinestampRanch_EventScript_TakeEgg:
# 805 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeEggHere
# 806 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeEgg_2
# 811 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 812 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_TakeEgg_Text_1
# 813 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 814 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_TakeEgg_2:
# 807 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 808 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeEgg_Text_0
	return


PinestampRanch_EventScript_BuyFeed:
# 819 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 820 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 821 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyFeed_Text_0
# 822 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 823 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushFeedAmounts
# 824 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 825 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampRanch_EventScript_BuyFeed_2
# 830 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyFeedHere
# 831 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_NO_MONEY
	goto_if_eq PinestampRanch_EventScript_BuyFeed_5
# 836 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 837 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 838 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_3
# 839 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_BuyFeed_2:
# 826 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 827 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_1
	return

PinestampRanch_EventScript_BuyFeed_5:
# 832 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 833 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_2
	return


PinestampRanch_EventScript_Loan:
# 844 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 845 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 846 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_0, MSGBOX_YESNO
# 847 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_Loan_2
# 857 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_3
PinestampRanch_EventScript_Loan_1:
# 859 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_Loan_2:
# 848 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PayLoanHere
# 849 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_eq PinestampRanch_EventScript_Loan_5
# 854 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_2
	goto PinestampRanch_EventScript_Loan_1

PinestampRanch_EventScript_Loan_5:
# 850 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 851 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 852 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_1
	goto PinestampRanch_EventScript_Loan_1


PinestampRanch_EventScript_DengRings::
# 866 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 867 "data/maps/PinestampRanch/scripts.pory"
	playse SE_POKENAV_CALL
# 868 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 869 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 870 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_FIRST_EGG, PinestampRanch_EventScript_DengRings_3
# 871 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_NO_FEED, PinestampRanch_EventScript_DengRings_4
# 872 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_PAIR_EGG, PinestampRanch_EventScript_DengRings_5
# 873 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_SHORT, PinestampRanch_EventScript_DengRings_6
# 879 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_TOWN, PinestampRanch_EventScript_DengRings_7
# 886 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_StoreFull
PinestampRanch_EventScript_DengRings_1:
# 888 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 889 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 890 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_DengRings_3:
# 870 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_FirstEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_4:
# 871 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_NoFeed
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_5:
# 872 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_PairEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_6:
# 874 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne PinestampRanch_EventScript_DengRings_9
# 877 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_LoanShort
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_7:
# 880 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8005
# 881 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_DengRings_13
# 882 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_DengRings_14
# 883 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_DengRings_15
# 884 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level5
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_9:
# 875 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_HandsUnpaid
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_13:
# 881 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level2
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_14:
# 882 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level3
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_15:
# 883 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level4
	goto PinestampRanch_EventScript_DengRings_1


PinestampRanch_EventScript_Animal::
# 921 "data/maps/PinestampRanch/scripts.pory"
	lock
# 922 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 923 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetAnimal
# 924 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 925 "data/maps/PinestampRanch/scripts.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 926 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 927 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HUNGRY, PinestampRanch_EventScript_Animal_3
# 928 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_FULL, PinestampRanch_EventScript_Animal_4
# 929 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_READY, PinestampRanch_EventScript_Animal_5
# 930 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_FEED, PinestampRanch_EventScript_Animal_6
# 931 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_BRUSH, PinestampRanch_EventScript_Animal_7
# 932 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HAPPY, PinestampRanch_EventScript_Animal_8
# 933 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_6
PinestampRanch_EventScript_Animal_1:
# 935 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 936 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 937 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 938 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampRanch_EventScript_Animal_11:
# 939 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampRanch_EventScript_Animal_12
# 950 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 951 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Animal_3:
# 927 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_0
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_4:
# 928 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_1
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_5:
# 929 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_2
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_6:
# 930 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_3
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_7:
# 931 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_4
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_8:
# 932 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_5
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_12:
# 940 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 941 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_TAKE
	goto_if_eq PinestampRanch_EventScript_Animal_15
PinestampRanch_EventScript_Animal_14:
# 944 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CareForHere
# 945 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_SayCare
# 946 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 947 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 948 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampRanch_EventScript_Animal_11

PinestampRanch_EventScript_Animal_15:
# 942 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_TakeAnimal
	goto PinestampRanch_EventScript_Animal_14


PinestampRanch_EventScript_SayCare:
# 957 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 958 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_ALREADY, PinestampRanch_EventScript_SayCare_3
# 964 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NO_FEED, PinestampRanch_EventScript_SayCare_4
# 966 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NOTHING, PinestampRanch_EventScript_SayCare_5
# 968 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_STORE_FULL, PinestampRanch_EventScript_SayCare_6
# 971 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_BAG_FULL, PinestampRanch_EventScript_SayCare_7
# 975 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_12
# 978 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_BRUSH
	goto_if_eq PinestampRanch_EventScript_SayCare_13
# 982 "data/maps/PinestampRanch/scripts.pory"
	playse SE_PIN
# 983 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_SayCare_17
# 986 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_9
PinestampRanch_EventScript_SayCare_1:
	return

PinestampRanch_EventScript_SayCare_3:
# 959 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_9
# 962 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_1
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_4:
# 965 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_2
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_5:
# 967 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_3
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_6:
# 969 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 970 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_4
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_7:
# 972 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 973 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_5
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_9:
# 960 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_0
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_12:
# 976 "data/maps/PinestampRanch/scripts.pory"
	playse SE_USE_ITEM
# 977 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_6
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_13:
# 979 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_CHARM
# 980 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_7
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_17:
# 984 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_8
	goto PinestampRanch_EventScript_SayCare_1


PinestampRanch_EventScript_TakeAnimal:
# 995 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTake
# 996 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_2
# 1002 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_5
# 1005 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_2, MSGBOX_YESNO
PinestampRanch_EventScript_TakeAnimal_4:
# 1007 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_9
PinestampRanch_EventScript_TakeAnimal_8:
# 1018 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1019 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_2:
# 997 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_0
# 998 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 999 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_5:
# 1003 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_1, MSGBOX_YESNO
	goto PinestampRanch_EventScript_TakeAnimal_4

PinestampRanch_EventScript_TakeAnimal_9:
# 1008 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1009 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1010 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeHere
# 1011 "data/maps/PinestampRanch/scripts.pory"
	removeobject VAR_LAST_TALKED
# 1012 "data/maps/PinestampRanch/scripts.pory"
	callnative UpdateFollowingPokemon
# 1013 "data/maps/PinestampRanch/scripts.pory"
	playse SE_BALL_OPEN
# 1014 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 1015 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 1016 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_3
	goto PinestampRanch_EventScript_TakeAnimal_8


PinestampRanch_EventScript_OpenHerd:
# 1026 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1027 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHerdScreen
# 1028 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 1029 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenHerd_2
PinestampRanch_EventScript_OpenHerd_1:
	return

PinestampRanch_EventScript_OpenHerd_2:
# 1030 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenHerd_1


PinestampRanch_EventScript_OpenPairs:
# 1036 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1037 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenPairsScreen
# 1038 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 1039 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenPairs_2
PinestampRanch_EventScript_OpenPairs_1:
	return

PinestampRanch_EventScript_OpenPairs_2:
# 1040 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenPairs_1


PinestampRanch_EventScript_Place::
# 1046 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 1047 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPlace
# 1048 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 1049 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BARN, PinestampRanch_EventScript_Place_3
# 1049 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIG_BARN, PinestampRanch_EventScript_Place_3
# 1053 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIN, PinestampRanch_EventScript_Place_4
# 1055 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH, PinestampRanch_EventScript_Place_5
# 1057 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY, PinestampRanch_EventScript_Place_6
# 1059 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RAIN_BUTT, PinestampRanch_EventScript_Place_7
# 1061 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MARKER, PinestampRanch_EventScript_Place_8
# 1063 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SHUT_BARN, PinestampRanch_EventScript_Place_9
# 1065 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY, PinestampRanch_EventScript_Place_10
# 1069 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_NEST, PinestampRanch_EventScript_Place_11
# 1071 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY_SIGN, PinestampRanch_EventScript_Place_12
# 1073 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE, PinestampRanch_EventScript_Place_13
# 1079 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE_SIGN, PinestampRanch_EventScript_Place_14
# 1081 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BALES, PinestampRanch_EventScript_Place_15
# 1083 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MILKING_SHED, PinestampRanch_EventScript_Place_16
# 1085 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_CHURN, PinestampRanch_EventScript_Place_17
# 1085 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_CHURN2, PinestampRanch_EventScript_Place_17
# 1087 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RING_SIGN, PinestampRanch_EventScript_Place_18
# 1089 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH2, PinestampRanch_EventScript_Place_19
# 1091 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY2, PinestampRanch_EventScript_Place_20
# 1093 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN2, PinestampRanch_EventScript_Place_21
# 1095 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_POND, PinestampRanch_EventScript_Place_22
# 1097 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN, PinestampRanch_EventScript_Place_23
# 1100 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_14
PinestampRanch_EventScript_Place_1:
# 1102 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1103 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_3:
# 1050 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 1051 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_4:
# 1054 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_FillBin
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_5:
# 1056 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_0
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_6:
# 1058 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_1
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_7:
# 1060 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_2
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_8:
# 1062 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_3
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_9:
# 1064 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_4
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_10:
# 1066 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenPairs
# 1067 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_11:
# 1070 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Egg
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_12:
# 1072 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_5
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_13:
# 1074 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1075 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 1076 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
# 1077 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_14:
# 1080 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_6
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_15:
# 1082 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_7
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_16:
# 1084 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Shed
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_17:
# 1086 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_8
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_18:
# 1088 "data/maps/PinestampRanch/scripts.pory"
	call RanchShow_EventScript_Sign
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_19:
# 1090 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_9
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_20:
# 1092 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_10
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_21:
# 1094 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_11
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_22:
# 1096 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_12
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_23:
# 1098 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_13
	goto PinestampRanch_EventScript_Place_1


PinestampRanch_EventScript_Shed:
# 1109 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetShedHere
# 1110 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampRanch_EventScript_Shed_2
# 1113 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_1
PinestampRanch_EventScript_Shed_1:
# 1115 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Shed_6
# 1119 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_2, MSGBOX_YESNO
# 1120 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_Shed_9
# 1123 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CollectAllHere
# 1124 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Shed_12
# 1128 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 1129 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_4
# 1130 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Shed_15
PinestampRanch_EventScript_Shed_14:
	return

PinestampRanch_EventScript_Shed_2:
# 1111 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_0
	goto PinestampRanch_EventScript_Shed_1

PinestampRanch_EventScript_Shed_6:
# 1116 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_SayCare_Text_3
	return

PinestampRanch_EventScript_Shed_9:
	return

PinestampRanch_EventScript_Shed_12:
# 1125 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_3
	return

PinestampRanch_EventScript_Shed_15:
# 1131 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_5
	goto PinestampRanch_EventScript_Shed_14


PinestampRanch_EventScript_FillBin:
# 1137 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 1138 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_2
# 1142 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_1, MSGBOX_YESNO
# 1143 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_FillBin_5
PinestampRanch_EventScript_FillBin_4:
	return

PinestampRanch_EventScript_FillBin_2:
# 1139 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_0
	return

PinestampRanch_EventScript_FillBin_5:
# 1144 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_FillBinHere
# 1145 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_7
# 1148 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 1149 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_3
	goto PinestampRanch_EventScript_FillBin_4

PinestampRanch_EventScript_FillBin_7:
# 1146 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_2
	goto PinestampRanch_EventScript_FillBin_4


PinestampRanch_EventScript_Sign::
# 1156 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 1157 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Sign_2
# 1160 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_1, MSGBOX_SIGN
PinestampRanch_EventScript_Sign_1:
	end

PinestampRanch_EventScript_Sign_2:
# 1158 "data/maps/PinestampRanch/scripts.pory"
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
# 133 "data/maps/PinestampRanch/scripts.pory"
	.string "A milking shed$"

PinestampRanch_EventScript_Deng_Text_13:
# 138 "data/maps/PinestampRanch/scripts.pory"
	.string "A bigger barn$"

PinestampRanch_EventScript_Deng_Text_14:
# 143 "data/maps/PinestampRanch/scripts.pory"
	.string "A show ring$"

PinestampRanch_EventScript_Deng_Text_15:
# 147 "data/maps/PinestampRanch/scripts.pory"
	.string "The loan$"

PinestampRanch_EventScript_Deng_Text_16:
# 149 "data/maps/PinestampRanch/scripts.pory"
	.string "How it works$"

PinestampRanch_EventScript_Deng_Text_17:
# 150 "data/maps/PinestampRanch/scripts.pory"
	.string "Goodbye$"

PinestampRanch_EventScript_Deng_Text_18:
# 195 "data/maps/PinestampRanch/scripts.pory"
	.string "Right, then. Back to work!$"

PinestampRanch_EventScript_OfferPaddock_Text_0:
# 203 "data/maps/PinestampRanch/scripts.pory"
	.string "Would you look at it! The barn's still\n"
	.string "standing. A bit of paint and it'll be as\l"
	.string "good as new.\p"
	.string "What we haven't got is a fence. And\n"
	.string "without a fence, what you've got isn't a\l"
	.string "ranch. It's a view.$"

PinestampRanch_EventScript_OfferPaddock_Text_1:
# 205 "data/maps/PinestampRanch/scripts.pory"
	.string "A paddock for six Pokémon comes to\n"
	.string "¥20,000.\p"
	.string "Or the bank will lend it to us: ¥1,100\n"
	.string "each market day, twenty times over. It\l"
	.string "comes out of the ranch's account, and\l"
	.string "if that's short one week, they'll wait.$"

PinestampRanch_EventScript_OfferPaddock_Text_2:
# 207 "data/maps/PinestampRanch/scripts.pory"
	.string "Pay ¥20,000$"

PinestampRanch_EventScript_OfferPaddock_Text_3:
# 207 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the loan$"

PinestampRanch_EventScript_OfferPaddock_Text_4:
# 207 "data/maps/PinestampRanch/scripts.pory"
	.string "Not yet$"

PinestampRanch_EventScript_OfferPaddock_Text_5:
# 213 "data/maps/PinestampRanch/scripts.pory"
	.string "No rush. I'll get on with the barn. Bring\n"
	.string "some Pokémon to look at next time, will\l"
	.string "you?$"

PinestampRanch_EventScript_OfferPaddock_Text_6:
# 222 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. There's always\n"
	.string "the loan, if you'd like to start today.$"

PinestampRanch_EventScript_OfferPaddock_Text_7:
# 228 "data/maps/PinestampRanch/scripts.pory"
	.string "Then let's get some posts in the\n"
	.string "ground! Mind your feet.$"

PinestampRanch_EventScript_OfferPaddock_Text_8:
# 243 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER}'s first paddock!$"

PinestampRanch_EventScript_Lessons_Text_0:
# 257 "data/maps/PinestampRanch/scripts.pory"
	.string "A field of your own! And you've got me,\n"
	.string "too. I'll see that everybody gets their\l"
	.string "breakfast, up to six of them, as long as\l"
	.string "there's feed in the bin.$"

PinestampRanch_EventScript_Lessons_Text_1:
# 258 "data/maps/PinestampRanch/scripts.pory"
	.string "Here, take my number. If you're ever far\n"
	.string "away and wondering how they're all\l"
	.string "doing, just call.$"

PinestampRanch_EventScript_Lessons_Text_2:
# 261 "data/maps/PinestampRanch/scripts.pory"
	.string "Deng was added to the Rotom Phone's\n"
	.string "contacts!$"

PinestampRanch_EventScript_Lessons_Text_3:
# 266 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed, and look how they follow\n"
	.string "you about! They've made up their minds.\p"
	.string "Those two are yours now. Look after\n"
	.string "each other!$"

PinestampRanch_EventScript_Lessons_Text_4:
# 268 "data/maps/PinestampRanch/scripts.pory"
	.string "The pair of Wooloo are {PLAYER}'s now!$"

PinestampRanch_EventScript_Lessons_Text_5:
# 273 "data/maps/PinestampRanch/scripts.pory"
	.string "You rang! It's nice to know somebody's\n"
	.string "thinking of us.\p"
	.string "I've had a delivery, by the way. There\n"
	.string "was a bit too much, so I've put it in\l"
	.string "your bin.$"

PinestampRanch_EventScript_Lessons_Text_6:
# 276 "data/maps/PinestampRanch/scripts.pory"
	.string "Or I would have, but the bin's full! You\n"
	.string "hardly need it, do you?$"

PinestampRanch_EventScript_Lessons_Text_7:
# 279 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed put in the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Lessons_Text_8:
# 285 "data/maps/PinestampRanch/scripts.pory"
	.string "You sold it! The florist's been after\n"
	.string "wool like that for years.\p"
	.string "I made something out of the first bit\n"
	.string "we combed. It's for your cottage.$"

PinestampRanch_EventScript_Lessons_Text_9:
# 288 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received a Wool Rug! It's in\n"
	.string "the cottage's furniture catalogue.$"

PinestampRanch_EventScript_Lessons_Text_10:
# 291 "data/maps/PinestampRanch/scripts.pory"
	.string "And if you've wool to spare, stuff a\n"
	.string "cushion with it. Three fleeces each, at\l"
	.string "your work table. They sell for a good bit\l"
	.string "more than the wool does.$"

PinestampRanch_EventScript_Lessons_Text_11:
# 294 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make a wool\n"
	.string "cushion!$"

PinestampRanch_EventScript_Lessons_Text_12:
# 299 "data/maps/PinestampRanch/scripts.pory"
	.string "You made your own feed! That's it.\n"
	.string "That's the whole secret. The farm feeds\l"
	.string "the ranch, and the ranch pays for the\l"
	.string "farm.\p"
	.string "Try this, next time. A few carrots in\n"
	.string "with the wheat, and it goes more than\l"
	.string "twice as far.$"

PinestampRanch_EventScript_Lessons_Text_13:
# 302 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make better\n"
	.string "hay!$"

PinestampRanch_EventScript_Lessons_Text_14:
# 305 "data/maps/PinestampRanch/scripts.pory"
	.string "That's keeping them seen to. There's\n"
	.string "one thing left I'd like to show you,\l"
	.string "though.$"

PinestampRanch_EventScript_Lessons_Text_15:
# 309 "data/maps/PinestampRanch/scripts.pory"
	.string "You've hatched one! I've got something\n"
	.string "for you, but your Bag's full to bursting.\l"
	.string "Make a bit of room and come back, will\l"
	.string "you?$"

PinestampRanch_EventScript_Lessons_Text_16:
# 313 "data/maps/PinestampRanch/scripts.pory"
	.string "Look at that! There wasn't anybody\n"
	.string "there yesterday, and now there is. I\l"
	.string "never get tired of it.$"

PinestampRanch_EventScript_Lessons_Text_17:
# 315 "data/maps/PinestampRanch/scripts.pory"
	.string "Give that to one of a pair to hold, and\n"
	.string "the young one's likely to take after it\l"
	.string "in temper. It keeps the kind, too, if\l"
	.string "they're from far away.$"

PinestampRanch_EventScript_Lessons_Text_18:
# 316 "data/maps/PinestampRanch/scripts.pory"
	.string "People will be asking now, you know. If\n"
	.string "somebody wants a Pokémon like one of\l"
	.string "ours, they'll pin it up on the farm's\l"
	.string "notice board. Come and see me if you've\l"
	.string "got one to send.$"

PinestampRanch_EventScript_Lessons_Text_19:
# 319 "data/maps/PinestampRanch/scripts.pory"
	.string "Somebody to share the work with! It's a\n"
	.string "different place already, isn't it?\p"
	.string "I was clearing out the barn for them,\n"
	.string "and look what was under the old straw.\l"
	.string "It's only right that you have it.$"

PinestampRanch_EventScript_Lessons_Text_20:
# 322 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥3,000!$"

PinestampRanch_EventScript_Lessons_Text_21:
# 325 "data/maps/PinestampRanch/scripts.pory"
	.string "Anybody who's good at something gets\n"
	.string "better at it. Pay them well, and they'll\l"
	.string "get better faster.$"

PinestampRanch_EventScript_Lessons_Text_22:
# 328 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see those books. Wages paid, and\n"
	.string "there's still something left over?\l"
	.string "You've done it! The place pays for\l"
	.string "itself.\p"
	.string "I never managed that, you know. Not on\n"
	.string "my own.$"

PinestampRanch_EventScript_Lessons_Text_23:
# 331 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. But if you ever want a second\l"
	.string "paddock, I'll do it for half the price.\l"
	.string "¥6,000, and I'll bring my own hammer.$"

PinestampRanch_EventScript_Lessons_Text_24:
# 333 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. And as you've already paid for both\l"
	.string "the paddocks, here's half of the second\l"
	.string "one back.$"

PinestampRanch_EventScript_Lessons_Text_25:
# 335 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥6,000!$"

PinestampRanch_EventScript_Lessons_Text_26:
# 339 "data/maps/PinestampRanch/scripts.pory"
	.string "One thing, though. A place this size\n"
	.string "costs a bit to keep up. Paint, nails, the\l"
	.string "odd hinge. It's ¥500 each market day,\l"
	.string "out of the account.$"

PinestampRanch_EventScript_Lessons_Text_27:
# 340 "data/maps/PinestampRanch/scripts.pory"
	.string "And it isn't only us it's paid for. Every\n"
	.string "time you sell something in Pinestamp, or\l"
	.string "pay somebody who lives there, the town\l"
	.string "does a bit better.\p"
	.string "Ask me about the town, when you've a\n"
	.string "minute. There are one or two things\l"
	.string "people have been hoping for.$"

PinestampRanch_EventScript_NextLesson_Text_0:
# 357 "data/maps/PinestampRanch/scripts.pory"
	.string "Now, the last thing. Let's see if the\n"
	.string "books can finish a market with more in\l"
	.string "them than they started with, wages and\l"
	.string "all.$"

PinestampRanch_EventScript_BreedLesson_Text_0:
# 364 "data/maps/PinestampRanch/scripts.pory"
	.string "You know what this place could do with?\n"
	.string "Some little ones!\p"
	.string "Tell me which two to put together, and\n"
	.string "I'll make them up a bed in the barn. They\l"
	.string "have to get along, mind. You can't argue\l"
	.string "them into it.$"

PinestampRanch_EventScript_BreedLesson_Text_1:
# 365 "data/maps/PinestampRanch/scripts.pory"
	.string "If they've both had their feed, there\n"
	.string "might be an egg in the morning. It needs\l"
	.string "a day in the straw, and then it's ready.\l"
	.string "I won't let it hatch until you're here to\l"
	.string "see it!$"

PinestampRanch_EventScript_BreedLesson_Text_2:
# 366 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave some room for it, that's all. An\n"
	.string "egg takes up a place, the same as\l"
	.string "anybody else.$"

PinestampRanch_EventScript_HandsLesson_Text_0:
# 372 "data/maps/PinestampRanch/scripts.pory"
	.string "How are you finding it? It's a lot for\n"
	.string "one person, the farm and the ranch. I\l"
	.string "should know. I'm nearly one person\l"
	.string "myself.\p"
	.string "Why don't you hire somebody? There are\n"
	.string "people in town who'd be glad of the\l"
	.string "work, and I know who's good at what.$"

PinestampRanch_EventScript_HandsLesson_Text_1:
# 373 "data/maps/PinestampRanch/scripts.pory"
	.string "Their wages come out of the ranch's\n"
	.string "account, so pay a bit into it first. Ask\l"
	.string "me for the books, or look on the shelf in\l"
	.string "your cottage.\p"
	.string "What you sell yourself still goes in\n"
	.string "your purse. The account's only for what\l"
	.string "the ranch does without you.$"

PinestampRanch_EventScript_HandsLesson_Text_2:
# 374 "data/maps/PinestampRanch/scripts.pory"
	.string "There's a spare bed for one in my loft.\n"
	.string "If you want more, we'll need somewhere\l"
	.string "for them to sleep.$"

PinestampRanch_EventScript_BringPair_Text_0:
# 380 "data/maps/PinestampRanch/scripts.pory"
	.string "Wait there a minute. I've got two\n"
	.string "friends for you to meet.$"

PinestampRanch_EventScript_BringPair_Text_1:
# 387 "data/maps/PinestampRanch/scripts.pory"
	.string "There! Two Wooloo. I brought them with\n"
	.string "me. You won't find any in the wild around\l"
	.string "here.\p"
	.string "Give them both some feed and a good\n"
	.string "brush, on the same day, and we'll see\l"
	.string "what they make of you.$"

PinestampRanch_EventScript_BringPair_Text_2:
# 388 "data/maps/PinestampRanch/scripts.pory"
	.string "I've put a bit of feed in the bin to\n"
	.string "start you off.$"

PinestampRanch_EventScript_Hint_Text_0:
# 398 "data/maps/PinestampRanch/scripts.pory"
	.string "I've got two friends for you to meet,\n"
	.string "but there isn't room for them both!\l"
	.string "Take somebody along with you, and then\l"
	.string "come and see me.$"

PinestampRanch_EventScript_Hint_Text_1:
# 401 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed both the Wooloo and brush them, on\n"
	.string "the same day. Just go into the paddock\l"
	.string "and say hello to them.$"

PinestampRanch_EventScript_Hint_Text_2:
# 403 "data/maps/PinestampRanch/scripts.pory"
	.string "Next time you're out of town, give me a\n"
	.string "ring. It's in your Rotom Phone, under\l"
	.string "CALL. I'll tell you how they all are.$"

PinestampRanch_EventScript_Hint_Text_3:
# 405 "data/maps/PinestampRanch/scripts.pory"
	.string "Wool next! When there's a fleece ready,\n"
	.string "collect it, then take it to the florist\l"
	.string "on market day. Wednesdays and\l"
	.string "Saturdays, mind.$"

PinestampRanch_EventScript_Hint_Text_4:
# 409 "data/maps/PinestampRanch/scripts.pory"
	.string "If you want to hire somebody, pay a bit\n"
	.string "into the account first. It's the books\l"
	.string "you'll want to look at.$"

PinestampRanch_EventScript_Hint_Text_5:
# 411 "data/maps/PinestampRanch/scripts.pory"
	.string "Have you seen who's looking for work?\n"
	.string "I'll show you. It's ¥800 to begin with.$"

PinestampRanch_EventScript_Hint_Text_6:
# 416 "data/maps/PinestampRanch/scripts.pory"
	.string "It doesn't count if there's nobody to\n"
	.string "pay! Hire somebody again, and let's see\l"
	.string "if the books come out ahead.$"

PinestampRanch_EventScript_Hint_Text_7:
# 418 "data/maps/PinestampRanch/scripts.pory"
	.string "We want a market that ends in profit,\n"
	.string "with the wages paid. Somebody on the\l"
	.string "stall would help, if there's plenty in\l"
	.string "the store.$"

PinestampRanch_EventScript_Hint_Text_8:
# 423 "data/maps/PinestampRanch/scripts.pory"
	.string "It's rocking about in there! Go on, go\n"
	.string "and see who it is.$"

PinestampRanch_EventScript_Hint_Text_9:
# 425 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg! It's keeping warm in the\n"
	.string "straw. Come back tomorrow, and it'll be\l"
	.string "ready.$"

PinestampRanch_EventScript_Hint_Text_10:
# 427 "data/maps/PinestampRanch/scripts.pory"
	.string "Pick two of them who get along. It's\n"
	.string "under PAIRS, when you look at the herd.\l"
	.string "Then keep them fed, and look in each\l"
	.string "morning.$"

PinestampRanch_EventScript_Hint_Text_11:
# 430 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed's only wheat, you know. If you grow\n"
	.string "some, you can make your own at the work\l"
	.string "table in your cottage.$"

PinestampRanch_EventScript_Tip_Text_0:
# 440 "data/maps/PinestampRanch/scripts.pory"
	.string "It's a bit quiet, isn't it? Leave a\n"
	.string "Pokémon or two here. Anything woolly,\l"
	.string "milky or good at laying eggs!$"

PinestampRanch_EventScript_Tip_Text_1:
# 442 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty! Nobody makes\n"
	.string "anything on an empty stomach.$"

PinestampRanch_EventScript_Tip_Text_2:
# 444 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} didn't get anything to\n"
	.string "eat yesterday. Go and see to that\l"
	.string "first, would you?$"

PinestampRanch_EventScript_Tip_Text_3:
# 446 "data/maps/PinestampRanch/scripts.pory"
	.string "There isn't enough in the account, so\n"
	.string "{STR_VAR_1} stayed at home. Pay\l"
	.string "some in, and I'll send word.$"

PinestampRanch_EventScript_Tip_Text_4:
# 448 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more! Go\n"
	.string "and collect it, or it'll go to waste.$"

PinestampRanch_EventScript_Tip_Text_5:
# 450 "data/maps/PinestampRanch/scripts.pory"
	.string "We're nearly out of feed. I'd top the bin\n"
	.string "up if I were you.$"

PinestampRanch_EventScript_Tip_Text_6:
# 452 "data/maps/PinestampRanch/scripts.pory"
	.string "It's show day! The judge is down at the\n"
	.string "ring until eight. Have you given\l"
	.string "somebody a good brush?$"

PinestampRanch_EventScript_Tip_Text_7:
# 454 "data/maps/PinestampRanch/scripts.pory"
	.string "The show's tomorrow! Whoever's going in,\n"
	.string "see that they get something to eat\l"
	.string "today.$"

PinestampRanch_EventScript_Tip_Text_8:
# 456 "data/maps/PinestampRanch/scripts.pory"
	.string "Ready for you to collect:\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_Tip_Text_9:
# 458 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg rocking about in the\n"
	.string "straw! It's ready when you are.$"

PinestampRanch_EventScript_Tip_Text_10:
# 460 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg keeping warm in the\n"
	.string "straw. It should be ready tomorrow.$"

PinestampRanch_EventScript_Tip_Text_11:
# 462 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} hasn't had a brush\n"
	.string "today. The better they know you, the\l"
	.string "more they make!$"

PinestampRanch_EventScript_Tip_Text_12:
# 464 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed and happy, the lot of them.\n"
	.string "You've a gift for this.$"

PinestampRanch_EventScript_HowItWorks_Text_0:
# 470 "data/maps/PinestampRanch/scripts.pory"
	.string "Bring me Pokémon that like farm life.\n"
	.string "Wooloo and Mareep for wool, Miltank and\l"
	.string "Skiddo for milk, Chansey for eggs.\p"
	.string "Combee make Honey, and Lechonk dig up\n"
	.string "mushrooms. Those go straight into your\l"
	.string "Bag.$"

PinestampRanch_EventScript_HowItWorks_Text_1:
# 471 "data/maps/PinestampRanch/scripts.pory"
	.string "Tell me at the barn who's staying and\n"
	.string "who's going. They're still yours, and you\l"
	.string "can take them along whenever you like.\l"
	.string "Nothing about them changes, except\l"
	.string "that they'll know you better.$"

PinestampRanch_EventScript_HowItWorks_Text_2:
# 472 "data/maps/PinestampRanch/scripts.pory"
	.string "Each of them eats one feed a day, out\n"
	.string "of the bin. I'll feed six for you. Brush\l"
	.string "them when you can!\p"
	.string "A hungry one doesn't make anything, and\n"
	.string "sulks a bit. But it won't run off.$"

PinestampRanch_EventScript_HowItWorks_Text_3:
# 473 "data/maps/PinestampRanch/scripts.pory"
	.string "The stars are how good they are at it.\n"
	.string "They're born with some of that, and the\l"
	.string "rest is how well they know you.\p"
	.string "A Lillipup or a Growlithe is worth\n"
	.string "having, too. With one of those about,\l"
	.string "you can collect from everybody at once.$"

PinestampRanch_EventScript_HowItWorks_Text_4:
# 476 "data/maps/PinestampRanch/scripts.pory"
	.string "As for eggs, it's just like a day care. A\n"
	.string "pair that get along might have one each\l"
	.string "morning, if they've both eaten and\l"
	.string "there's room for it.\p"
	.string "What's in it takes after the two of\n"
	.string "them. Ditto's no use for wool, but it\l"
	.string "gets along with nearly anybody.$"

PinestampRanch_EventScript_HowItWorks_Text_5:
# 477 "data/maps/PinestampRanch/scripts.pory"
	.string "It takes a day, and then it waits for\n"
	.string "you. The little one starts work two days\l"
	.string "after that. Or take the egg with you,\l"
	.string "and walk it yourself.$"

PinestampRanch_EventScript_HowItWorks_Text_6:
# 480 "data/maps/PinestampRanch/scripts.pory"
	.string "If you hire somebody, you choose what\n"
	.string "they do. Field hands pick, water and sow\l"
	.string "the same again. Stock hands see to the\l"
	.string "animals. Stall keepers sell for you on\l"
	.string "market days.\p"
	.string "They're not quite as good at it as you\n"
	.string "are, but they don't go wandering off\l"
	.string "round Tosa.$"

PinestampRanch_EventScript_HowItWorks_Text_7:
# 481 "data/maps/PinestampRanch/scripts.pory"
	.string "They're paid every market day, out of\n"
	.string "the account. If there isn't enough,\l"
	.string "they stay at home until there is.\l"
	.string "Nobody here works for nothing, but\l"
	.string "nobody walks out, either.$"

PinestampRanch_EventScript_HowItWorks_Text_8:
# 482 "data/maps/PinestampRanch/scripts.pory"
	.string "If there's a Ponyta or a Mudbray here\n"
	.string "that's old enough, you could have a\l"
	.string "driver, too. Changu Airport's cargo hall\l"
	.string "pays a quarter more than the market\l"
	.string "does. It doesn't do much for Pinestamp,\l"
	.string "though.$"

PinestampRanch_EventScript_HowItWorks_Text_9:
# 485 "data/maps/PinestampRanch/scripts.pory"
	.string "The town grows when you sell to it, hire\n"
	.string "from it, or help with something on its\l"
	.string "list. It never shrinks, so take your\l"
	.string "time.\p"
	.string "And if you sign a contract, put that\n"
	.string "much by. I'll hand it over when the\l"
	.string "market shuts, before anybody else can\l"
	.string "sell it.$"

PinestampRanch_EventScript_HowItWorks_Text_10:
# 486 "data/maps/PinestampRanch/scripts.pory"
	.string "With a ring, there'd be a show every\n"
	.string "other week. Good stars and a good brush\l"
	.string "go a long way, and so does knowing you.\l"
	.string "Tauros were born for it, if you ask me.$"

PinestampRanch_EventScript_Build_Text_0:
# 498 "data/maps/PinestampRanch/scripts.pory"
	.string "A bunkhouse, next to the barn? Three\n"
	.string "beds, a stove, and a door that shuts.\l"
	.string "You could have three people here at\l"
	.string "once.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_1:
# 500 "data/maps/PinestampRanch/scripts.pory"
	.string "A milking shed? We'd shear in there, as\n"
	.string "well. Everything would be in one place,\l"
	.string "so you could collect the lot in one go.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_2:
# 502 "data/maps/PinestampRanch/scripts.pory"
	.string "A bigger barn, past the hatchery?\n"
	.string "That'd make room for eighteen. And that\l"
	.string "really is as many as I can count.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_3:
# 504 "data/maps/PinestampRanch/scripts.pory"
	.string "A show ring! Pinestamp used to have a\n"
	.string "show every other week. We'd get a judge\l"
	.string "from Juran City, prizes, and people\l"
	.string "who'd pay more for our young ones.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_4:
# 506 "data/maps/PinestampRanch/scripts.pory"
	.string "Another paddock? There's room to the\n"
	.string "west. Six more places, and a pond this\l"
	.string "time!\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_5:
# 512 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. It isn't going anywhere.$"

PinestampRanch_EventScript_Build_Text_6:
# 519 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. It'll keep!$"

PinestampRanch_EventScript_Build_Text_7:
# 522 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! Stand back, and mind your toes.$"

PinestampRanch_EventScript_Build_Text_8:
# 539 "data/maps/PinestampRanch/scripts.pory"
	.string "The bunkhouse is built! There's room for\n"
	.string "three hands now.$"

PinestampRanch_EventScript_Build_Text_9:
# 541 "data/maps/PinestampRanch/scripts.pory"
	.string "The milking shed's ready! Everything\n"
	.string "can be collected there in one go.$"

PinestampRanch_EventScript_Build_Text_10:
# 543 "data/maps/PinestampRanch/scripts.pory"
	.string "The big barn is built! There's room for\n"
	.string "eighteen Pokémon now.$"

PinestampRanch_EventScript_Build_Text_11:
# 545 "data/maps/PinestampRanch/scripts.pory"
	.string "The show ring's ready! The sign beside\n"
	.string "it says when the next show is.$"

PinestampRanch_EventScript_Build_Text_12:
# 547 "data/maps/PinestampRanch/scripts.pory"
	.string "The second paddock's ready! There's\n"
	.string "room for six more now.$"

PinestampRanch_EventScript_Hands_Text_0:
# 565 "data/maps/PinestampRanch/scripts.pory"
	.string "Hire {STR_VAR_1}? It's ¥{STR_VAR_2} now and every\nmarket day, out of the account.$"

PinestampRanch_EventScript_Hands_Text_1:
# 572 "data/maps/PinestampRanch/scripts.pory"
	.string "Let {STR_VAR_1} go? You can always\n"
	.string "ask again.$"

PinestampRanch_EventScript_Hands_Text_2:
# 582 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went back to town.$"

PinestampRanch_EventScript_Hire_Text_0:
# 608 "data/maps/PinestampRanch/scripts.pory"
	.string "It didn't work out with {STR_VAR_1}\n"
	.string "just now.$"

PinestampRanch_EventScript_Hire_Text_1:
# 615 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} works at the ranch now!$"

PinestampRanch_EventScript_Hand_Text_0:
# 629 "data/maps/PinestampRanch/scripts.pory"
	.string "The beds are done for today. I was up\n"
	.string "before the Pidgey!\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_1:
# 631 "data/maps/PinestampRanch/scripts.pory"
	.string "They've been good as gold today. Well,\n"
	.string "nearly all of them.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_2:
# 633 "data/maps/PinestampRanch/scripts.pory"
	.string "I'm counting what's in the store before\n"
	.string "the next market.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_3:
# 636 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see$"

PinestampRanch_EventScript_Hand_Text_4:
# 636 "data/maps/PinestampRanch/scripts.pory"
	.string "No, thanks$"

PinestampRanch_EventScript_BuyHatchery_Text_0:
# 648 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery? There's a spot west of the\n"
	.string "barn, by the trees. With a shed of its\l"
	.string "own, we could look after two pairs at\l"
	.string "once.\p"
	.string "It comes to ¥12,000. Shall I start?$"

PinestampRanch_EventScript_BuyHatchery_Text_1:
# 651 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. One pair's plenty to be\n"
	.string "going on with.$"

PinestampRanch_EventScript_BuyHatchery_Text_2:
# 661 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! I've got the planks already. I\n"
	.string "was hoping you'd say that.$"

PinestampRanch_EventScript_BuyHatchery_Text_3:
# 676 "data/maps/PinestampRanch/scripts.pory"
	.string "The hatchery's built! There's room for\n"
	.string "two pairs now.$"

PinestampRanch_EventScript_Order_Text_0:
# 687 "data/maps/PinestampRanch/scripts.pory"
	.string "Nobody's asking for anybody just now.$"

PinestampRanch_EventScript_Order_Text_1:
# 693 "data/maps/PinestampRanch/scripts.pory"
	.string "Have we got one like that? You show me\n"
	.string "which.$"

PinestampRanch_EventScript_Order_Text_2:
# 699 "data/maps/PinestampRanch/scripts.pory"
	.string "No hurry! It'll stay up on the board\n"
	.string "until they find somebody else.$"

PinestampRanch_EventScript_Order_Text_3:
# 704 "data/maps/PinestampRanch/scripts.pory"
	.string "Hang on! {STR_VAR_1} is shiny! You\n"
	.string "might never see another. Really send\l"
	.string "it?$"

PinestampRanch_EventScript_Order_Text_4:
# 708 "data/maps/PinestampRanch/scripts.pory"
	.string "Phew. I'd have cried.$"

PinestampRanch_EventScript_Order_Text_5:
# 716 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1}, for {STR_VAR_3}?\n"
	.string "They'll pay ¥{STR_VAR_2}.$"

PinestampRanch_EventScript_Order_Text_6:
# 720 "data/maps/PinestampRanch/scripts.pory"
	.string "You won't get {STR_VAR_1} back, you\n"
	.string "know. Are you quite sure?$"

PinestampRanch_EventScript_Order_Text_7:
# 725 "data/maps/PinestampRanch/scripts.pory"
	.string "I don't blame you. {STR_VAR_1} can\n"
	.string "stay right here.$"

PinestampRanch_EventScript_Order_Text_8:
# 737 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went off without a\n"
	.string "backward glance. It's going to be spoilt\l"
	.string "rotten.\p"
	.string "They paid ¥{STR_VAR_2}, and it's\n"
	.string "gone in the ranch's account.$"

PinestampRanch_EventScript_AskSend_Text_0:
# 744 "data/maps/PinestampRanch/scripts.pory"
	.string "Yes$"

PinestampRanch_EventScript_AskSend_Text_1:
# 744 "data/maps/PinestampRanch/scripts.pory"
	.string "No$"

PinestampRanch_EventScript_Egg_Text_0:
# 770 "data/maps/PinestampRanch/scripts.pory"
	.string "The egg's rocking about!\n"
	.string "It looks ready to hatch.$"

PinestampRanch_EventScript_Egg_Text_1:
# 772 "data/maps/PinestampRanch/scripts.pory"
	.string "Watch it hatch$"

PinestampRanch_EventScript_Egg_Text_2:
# 772 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the egg$"

PinestampRanch_EventScript_Egg_Text_3:
# 772 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave it$"

PinestampRanch_EventScript_Egg_Text_4:
# 779 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg, snug in the straw.\n"
	.string "It should hatch tomorrow.$"

PinestampRanch_EventScript_Egg_Text_5:
# 786 "data/maps/PinestampRanch/scripts.pory"
	.string "Clean straw, with a hollow in the middle.\n"
	.string "All it needs is an egg.$"

PinestampRanch_EventScript_Hatch_Text_0:
# 799 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has joined the herd! It\n"
	.string "can start work in two days' time.$"

PinestampRanch_EventScript_TakeEgg_Text_0:
# 808 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for an\n"
	.string "egg.$"

PinestampRanch_EventScript_TakeEgg_Text_1:
# 812 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} took the egg.\n"
	.string "It's lovely and warm.$"

PinestampRanch_EventScript_BuyFeed_Text_0:
# 821 "data/maps/PinestampRanch/scripts.pory"
	.string "There's {STR_VAR_1} in the bin. How\n"
	.string "much more would you like?$"

PinestampRanch_EventScript_BuyFeed_Text_1:
# 827 "data/maps/PinestampRanch/scripts.pory"
	.string "It's cheaper to grow it, anyway!$"

PinestampRanch_EventScript_BuyFeed_Text_2:
# 833 "data/maps/PinestampRanch/scripts.pory"
	.string "You're a bit short for that much, I'm\n"
	.string "afraid.$"

PinestampRanch_EventScript_BuyFeed_Text_3:
# 838 "data/maps/PinestampRanch/scripts.pory"
	.string "Straight in the bin with it! They'll be\n"
	.string "pleased.$"

PinestampRanch_EventScript_Loan_Text_0:
# 846 "data/maps/PinestampRanch/scripts.pory"
	.string "Payments left: {STR_VAR_1}. One\n"
	.string "goes out of the ranch's account each\l"
	.string "market day.\p"
	.string "Pay the rest off now, for\n"
	.string "¥{STR_VAR_2} from your purse?$"

PinestampRanch_EventScript_Loan_Text_1:
# 852 "data/maps/PinestampRanch/scripts.pory"
	.string "That's that! Every post in that fence\n"
	.string "is yours.$"

PinestampRanch_EventScript_Loan_Text_2:
# 854 "data/maps/PinestampRanch/scripts.pory"
	.string "Not quite enough. Never mind! A bit at a\n"
	.string "time does it.$"

PinestampRanch_EventScript_Loan_Text_3:
# 857 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. A bit at a time does it.$"

PinestampRanch_EventScript_Animal_Text_0:
# 927 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} gives you a long, hungry\n"
	.string "look.$"

PinestampRanch_EventScript_Animal_Text_1:
# 928 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more!\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_2:
# 929 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks proud of itself.\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_3:
# 930 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} sniffs at your pockets.\n"
	.string "It'd like something to eat.$"

PinestampRanch_EventScript_Animal_Text_4:
# 931 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} leans against you. It'd\n"
	.string "love a good brush.$"

PinestampRanch_EventScript_Animal_Text_5:
# 932 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is delighted to see you!$"

PinestampRanch_EventScript_Animal_Text_6:
# 933 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks quite at home\n"
	.string "here.$"

PinestampRanch_EventScript_SayCare_Text_0:
# 960 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has already eaten\n"
	.string "today. It doesn't want any more.$"

PinestampRanch_EventScript_SayCare_Text_1:
# 962 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is already as smooth as\n"
	.string "it's going to get today.$"

PinestampRanch_EventScript_SayCare_Text_2:
# 965 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty. Deng sells feed,\n"
	.string "or you can make your own from wheat.$"

PinestampRanch_EventScript_SayCare_Text_3:
# 967 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing to collect just now.$"

PinestampRanch_EventScript_SayCare_Text_4:
# 970 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the farm store.\n"
	.string "It'll have to wait.$"

PinestampRanch_EventScript_SayCare_Text_5:
# 973 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the Bag. It'll\n"
	.string "have to wait.$"

PinestampRanch_EventScript_SayCare_Text_6:
# 977 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} ate every last bit!$"

PinestampRanch_EventScript_SayCare_Text_7:
# 980 "data/maps/PinestampRanch/scripts.pory"
	.string "You gave {STR_VAR_1} a good brush.\n"
	.string "It wriggled with joy!$"

PinestampRanch_EventScript_SayCare_Text_8:
# 984 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}!$"

PinestampRanch_EventScript_SayCare_Text_9:
# 986 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}. There\n"
	.string "wasn't room for the rest.$"

PinestampRanch_EventScript_TakeAnimal_Text_0:
# 997 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_TakeAnimal_Text_1:
# 1003 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along? You'll\n"
	.string "collect what it's made first, and\l"
	.string "anything that doesn't fit will be left\l"
	.string "behind.$"

PinestampRanch_EventScript_TakeAnimal_Text_2:
# 1005 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along with you?$"

PinestampRanch_EventScript_TakeAnimal_Text_3:
# 1016 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} joined your party!$"

PinestampRanch_EventScript_Place_Text_0:
# 1056 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and a few bits of hay\n"
	.string "floating in it.$"

PinestampRanch_EventScript_Place_Text_1:
# 1058 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay to nibble at between\n"
	.string "meals. Somebody's been using it as a\l"
	.string "pillow.$"

PinestampRanch_EventScript_Place_Text_2:
# 1060 "data/maps/PinestampRanch/scripts.pory"
	.string "A rain butt. It's nearly full. This is\n"
	.string "Pinestamp, after all.$"

PinestampRanch_EventScript_Place_Text_3:
# 1062 "data/maps/PinestampRanch/scripts.pory"
	.string "A stake with a bit of string on it.\n"
	.string "“Paddock goes here! Deng”$"

PinestampRanch_EventScript_Place_Text_4:
# 1064 "data/maps/PinestampRanch/scripts.pory"
	.string "A big old barn. You can hear Deng's\n"
	.string "broom has been busy, but there's nobody\l"
	.string "living here yet.$"

PinestampRanch_EventScript_Place_Text_5:
# 1072 "data/maps/PinestampRanch/scripts.pory"
	.string "“Hatchery. Quiet, please!”\n"
	.string "There's a little egg painted on it.$"

PinestampRanch_EventScript_Place_Text_6:
# 1080 "data/maps/PinestampRanch/scripts.pory"
	.string "“Bunkhouse. Boots off!”\n"
	.string "There's a little bed painted on it.$"

PinestampRanch_EventScript_Place_Text_7:
# 1082 "data/maps/PinestampRanch/scripts.pory"
	.string "Bales of hay. Deng's stacked them up\n"
	.string "like stairs, and swears it was an\l"
	.string "accident.$"

PinestampRanch_EventScript_Place_Text_8:
# 1086 "data/maps/PinestampRanch/scripts.pory"
	.string "A milk churn. It's cold to the touch, and\n"
	.string "shinier than anything else here.$"

PinestampRanch_EventScript_Place_Text_9:
# 1090 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and somebody's hoofprint\n"
	.string "on the rim.$"

PinestampRanch_EventScript_Place_Text_10:
# 1092 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay. It's the good stuff, from\n"
	.string "the top of the pile.$"

PinestampRanch_EventScript_Place_Text_11:
# 1094 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut this gate, too!”\n"
	.string "There isn't a gate here, either.$"

PinestampRanch_EventScript_Place_Text_12:
# 1096 "data/maps/PinestampRanch/scripts.pory"
	.string "The water's clear and cold. Something\n"
	.string "small and quick darts away.$"

PinestampRanch_EventScript_Place_Text_13:
# 1098 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut the gate!”\n"
	.string "There isn't a gate.$"

PinestampRanch_EventScript_Place_Text_14:
# 1100 "data/maps/PinestampRanch/scripts.pory"
	.string "A bale of hay, taller than you are.$"

PinestampRanch_EventScript_Shed_Text_0:
# 1111 "data/maps/PinestampRanch/scripts.pory"
	.string "The milking shed. The lights hum, and dim\n"
	.string "a bit whenever {STR_VAR_3} yawns.$"

PinestampRanch_EventScript_Shed_Text_1:
# 1113 "data/maps/PinestampRanch/scripts.pory"
	.string "The milking shed. There's a hand crank\n"
	.string "for the lights. A Mareep would be less\l"
	.string "trouble.$"

PinestampRanch_EventScript_Shed_Text_2:
# 1119 "data/maps/PinestampRanch/scripts.pory"
	.string "Ready to collect: {STR_VAR_2}. Bring\n"
	.string "it all in?$"

PinestampRanch_EventScript_Shed_Text_3:
# 1125 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for any of it! It can\n"
	.string "wait here until there is.$"

PinestampRanch_EventScript_Shed_Text_4:
# 1129 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} collected everything that\n"
	.string "was ready, all {STR_VAR_1} of it.$"

PinestampRanch_EventScript_Shed_Text_5:
# 1131 "data/maps/PinestampRanch/scripts.pory"
	.string "Well, nearly everything. There wasn't\n"
	.string "room for the rest, so it can wait here.$"

PinestampRanch_EventScript_FillBin_Text_0:
# 1139 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "There's none in the farm store to fill it\n"
	.string "up with. Deng sells it, or you can make it\l"
	.string "from wheat.$"

PinestampRanch_EventScript_FillBin_Text_1:
# 1142 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "Fill it up from the farm store? There's\n"
	.string "{STR_VAR_2} in there.$"

PinestampRanch_EventScript_FillBin_Text_2:
# 1146 "data/maps/PinestampRanch/scripts.pory"
	.string "The bin's already full to the brim.$"

PinestampRanch_EventScript_FillBin_Text_3:
# 1149 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed added to the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Sign_Text_0:
# 1158 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "Somebody's just wiped the moss off.$"

PinestampRanch_EventScript_Sign_Text_1:
# 1160 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "“{PLAYER} and Deng”$"

PinestampRanch_Text_FirstEgg::
# 894 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! It's Deng, at\n"
	.string "the ranch. We've got an egg! Our\l"
	.string "very first one!\p"
	.string "It's still warm. Come and see!\n"
	.string "Well, when you're passing.$"

PinestampRanch_Text_PairEgg::
# 898 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! There's an\n"
	.string "egg! Not one of Chansey's. This\l"
	.string "one's got somebody in it!\p"
	.string "Give it a day in the straw. I'll\n"
	.string "make it wait until you're here to\l"
	.string "see it hatch.$"

PinestampRanch_Text_NoFeed::
# 902 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. The feed bin's empty!\p"
	.string "They'll be all right, but\n"
	.string "nobody's going to make anything\l"
	.string "until there's something in it.\l"
	.string "Could you see to it?$"

PinestampRanch_Text_HandsUnpaid::
# 906 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. There wasn't enough in the\l"
	.string "account for the wages, so I've\l"
	.string "sent {STR_VAR_1} home.\p"
	.string "Pay some in when you can. The\n"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_LoanShort::
# 910 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng.\n"
	.string "There isn't enough in the\l"
	.string "ranch's account for the next\l"
	.string "payment on the loan.\p"
	.string "It's all right, they'll wait. But\n"
	.string "pay some in when you can! The\l"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_StoreFull::
# 914 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng. The\n"
	.string "farm store's full of\l"
	.string "{STR_VAR_1}! There isn't\l"
	.string "room for any more.\p"
	.string "You'd better sell some before\n"
	.string "you pick or collect anything\l"
	.string "else.$"
