PinestampRanch_MapScripts::
# 9 "data/maps/PinestampRanch/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampRanch_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/PinestampRanch/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampRanch_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

PinestampRanch_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 10 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PlaceObjects
	return

PinestampRanch_MapScripts_MAP_SCRIPT_ON_LOAD:
# 13 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_DrawRanch
	return


PinestampRanch_EventScript_OpenRoad::
# 20 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_0
# 21 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_1, MSGBOX_YESNO
# 22 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_OpenRoad_2
# 26 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_3
# 27 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 28 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 29 "data/maps/PinestampRanch/scripts.pory"
	clearflag FLAG_TEMP_15
# 30 "data/maps/PinestampRanch/scripts.pory"
	addobject LOCALID_PINESTAMP_DENG
# 31 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_ROCK_THROW
# 32 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 33 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 34 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 35 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_ROCK_THROW
# 36 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenRoad
# 37 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 38 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 39 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_4
# 40 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_5
# 41 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_6
# 42 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 43 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PADDOCK
# 44 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 45 "data/maps/PinestampRanch/scripts.pory"
	removeobject LOCALID_PINESTAMP_DENG
# 46 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 47 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 48 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 49 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OpenRoad_Text_7
# 50 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 51 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 52 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_8
	return

PinestampRanch_EventScript_OpenRoad_2:
# 23 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OpenRoad_Text_2
	return


PinestampRanch_EventScript_Deng::
# 59 "data/maps/PinestampRanch/scripts.pory"
	lock
# 60 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 61 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 62 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Deng_2
PinestampRanch_EventScript_Deng_1:
# 69 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Lessons
# 70 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 71 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_6
PinestampRanch_EventScript_Deng_4:
# 74 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckLesson
# 75 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_12
PinestampRanch_EventScript_Deng_11:
# 82 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckSpareFeed
# 83 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_15
PinestampRanch_EventScript_Deng_14:
# 86 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckCheese
# 87 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_21
PinestampRanch_EventScript_Deng_20:
# 94 "data/maps/PinestampRanch/scripts.pory"
	call RanchTown_EventScript_TellLevel
# 95 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 96 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_TO_DO
	goto_if_eq PinestampRanch_EventScript_Deng_24
# 99 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Tip
PinestampRanch_EventScript_Deng_23:
# 101 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 102 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_3, 0
# 103 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_4, 1
# 104 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 105 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_28
PinestampRanch_EventScript_Deng_27:
# 108 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_6, 6
# 109 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 110 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_ge PinestampRanch_EventScript_Deng_31
PinestampRanch_EventScript_Deng_30:
# 113 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_COUNT
	goto_if_ge PinestampRanch_EventScript_Deng_34
PinestampRanch_EventScript_Deng_33:
# 116 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 117 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 118 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_37
PinestampRanch_EventScript_Deng_36:
# 121 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_BUNKHOUSE
# 122 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 123 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_40
PinestampRanch_EventScript_Deng_39:
# 126 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_PADDOCK2
# 127 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 128 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_43
PinestampRanch_EventScript_Deng_42:
# 131 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_MILKING_SHED
# 132 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 133 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_46
PinestampRanch_EventScript_Deng_45:
# 136 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_BIG_BARN
# 137 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 138 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_49
PinestampRanch_EventScript_Deng_48:
# 141 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_SHOW_RING
# 142 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 143 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_52
PinestampRanch_EventScript_Deng_51:
# 146 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 147 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Deng_55
PinestampRanch_EventScript_Deng_54:
# 150 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_16, 3
# 151 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_17, MULTI_B_PRESSED
# 152 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 153 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 154 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_Deng_59
# 159 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_Deng_60
# 161 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_Deng_61
# 163 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_Deng_62
# 165 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_Deng_63
# 167 "data/maps/PinestampRanch/scripts.pory"
	case 5, PinestampRanch_EventScript_Deng_64
# 169 "data/maps/PinestampRanch/scripts.pory"
	case 6, PinestampRanch_EventScript_Deng_65
# 174 "data/maps/PinestampRanch/scripts.pory"
	case 7, PinestampRanch_EventScript_Deng_66
# 178 "data/maps/PinestampRanch/scripts.pory"
	case 8, PinestampRanch_EventScript_Deng_67
# 181 "data/maps/PinestampRanch/scripts.pory"
	case 9, PinestampRanch_EventScript_Deng_68
# 184 "data/maps/PinestampRanch/scripts.pory"
	case 10, PinestampRanch_EventScript_Deng_69
# 186 "data/maps/PinestampRanch/scripts.pory"
	case 11, PinestampRanch_EventScript_Deng_70
# 189 "data/maps/PinestampRanch/scripts.pory"
	case 12, PinestampRanch_EventScript_Deng_71
# 192 "data/maps/PinestampRanch/scripts.pory"
	case 13, PinestampRanch_EventScript_Deng_72
# 196 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_18
PinestampRanch_EventScript_Deng_57:
# 198 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_2:
# 63 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OfferPaddock
# 64 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Deng_9
	goto PinestampRanch_EventScript_Deng_1

PinestampRanch_EventScript_Deng_5:
# 72 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BringPair
	goto PinestampRanch_EventScript_Deng_4

PinestampRanch_EventScript_Deng_6:
# 71 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_5
	goto PinestampRanch_EventScript_Deng_4

PinestampRanch_EventScript_Deng_9:
# 65 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_12:
# 76 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_eq PinestampRanch_EventScript_Deng_17
# 79 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BreedLesson
	goto PinestampRanch_EventScript_Deng_11

PinestampRanch_EventScript_Deng_15:
# 84 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_0
	goto PinestampRanch_EventScript_Deng_14

PinestampRanch_EventScript_Deng_17:
# 77 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HandsLesson
	goto PinestampRanch_EventScript_Deng_11

PinestampRanch_EventScript_Deng_21:
# 88 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_1
# 89 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 90 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Deng_Text_2
# 91 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 92 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Deng_20

PinestampRanch_EventScript_Deng_24:
# 97 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hint
	goto PinestampRanch_EventScript_Deng_23

PinestampRanch_EventScript_Deng_28:
# 106 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_5, 5
	goto PinestampRanch_EventScript_Deng_27

PinestampRanch_EventScript_Deng_31:
# 111 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_7, 7
	goto PinestampRanch_EventScript_Deng_30

PinestampRanch_EventScript_Deng_34:
# 114 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_8, 10
	goto PinestampRanch_EventScript_Deng_33

PinestampRanch_EventScript_Deng_37:
# 119 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_9, 4
	goto PinestampRanch_EventScript_Deng_36

PinestampRanch_EventScript_Deng_40:
# 124 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_10, 8
	goto PinestampRanch_EventScript_Deng_39

PinestampRanch_EventScript_Deng_43:
# 129 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_11, 9
	goto PinestampRanch_EventScript_Deng_42

PinestampRanch_EventScript_Deng_46:
# 134 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_12, 11
	goto PinestampRanch_EventScript_Deng_45

PinestampRanch_EventScript_Deng_49:
# 139 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_13, 12
	goto PinestampRanch_EventScript_Deng_48

PinestampRanch_EventScript_Deng_52:
# 144 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_14, 13
	goto PinestampRanch_EventScript_Deng_51

PinestampRanch_EventScript_Deng_55:
# 148 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_15, 2
	goto PinestampRanch_EventScript_Deng_54

PinestampRanch_EventScript_Deng_59:
# 155 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 156 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 157 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_60:
# 160 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyFeed
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_61:
# 162 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Loan
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_62:
# 164 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HowItWorks
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_63:
# 166 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyHatchery
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_64:
# 168 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Order
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_65:
# 170 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 171 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 172 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenBooksScreen
# 173 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_66:
# 175 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 176 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 177 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_67:
# 179 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_BUNKHOUSE
# 180 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_68:
# 182 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_PADDOCK2
# 183 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_69:
# 185 "data/maps/PinestampRanch/scripts.pory"
	call RanchTown_EventScript_OpenPage
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_70:
# 187 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_MILKING_SHED
# 188 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_71:
# 190 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_BIG_BARN
# 191 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57

PinestampRanch_EventScript_Deng_72:
# 193 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8009, RANCH_BUILDING_SHOW_RING
# 194 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Build
	goto PinestampRanch_EventScript_Deng_57


PinestampRanch_EventScript_OfferPaddock:
# 204 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_0
# 205 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 206 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_1
# 207 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 208 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_OfferPaddock_Text_2, PinestampRanch_EventScript_OfferPaddock_Text_3, PinestampRanch_EventScript_OfferPaddock_Text_4
# 209 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 210 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_OfferPaddock_3
# 211 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_OfferPaddock_4
# 213 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 214 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 215 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_1:
# 218 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 219 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_7
PinestampRanch_EventScript_OfferPaddock_6:
# 228 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 229 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_7
# 230 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 231 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 232 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 233 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 234 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 235 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 236 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 237 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 238 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 239 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 240 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyPaddockHere
# 241 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 242 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 243 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 244 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_8
# 245 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 246 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 247 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, TRUE
	return

PinestampRanch_EventScript_OfferPaddock_3:
# 210 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, FALSE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_4:
# 211 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, TRUE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_7:
# 220 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 20000
# 221 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_9
	goto PinestampRanch_EventScript_OfferPaddock_6

PinestampRanch_EventScript_OfferPaddock_9:
# 222 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 223 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_6
# 224 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return


PinestampRanch_EventScript_Lessons:
# 253 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
PinestampRanch_EventScript_Lessons_2:
# 254 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_DONE
	goto_if_eq PinestampRanch_EventScript_Lessons_3
	return

PinestampRanch_EventScript_Lessons_3:
# 255 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 256 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PADDOCK, PinestampRanch_EventScript_Lessons_7
# 265 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Lessons_8
# 272 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Lessons_9
# 284 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Lessons_10
# 298 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_Lessons_11
# 307 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Lessons_12
# 318 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Lessons_13
# 327 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Lessons_14
PinestampRanch_EventScript_Lessons_5:
# 343 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_NextLesson
# 344 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
	goto PinestampRanch_EventScript_Lessons_2

PinestampRanch_EventScript_Lessons_7:
# 257 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PADDOCK
# 258 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_0
# 259 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_1
# 260 "data/maps/PinestampRanch/scripts.pory"
	setflag FLAG_PINESTAMP_DENG_PHONE
# 261 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 262 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_2
# 263 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 264 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_8:
# 266 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_CARE
# 267 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_3
# 268 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 269 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_4
# 270 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 271 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_9:
# 273 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PHONE
# 274 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_5
# 275 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveWeeksFeed
# 276 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Lessons_15
# 279 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 280 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_7
# 281 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 282 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_10:
# 285 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_WOOL
# 286 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_8
# 287 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveRug
# 288 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 289 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_9
# 290 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 291 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 292 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_10
# 293 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnCushions
# 294 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 295 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_11
# 296 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 297 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_11:
# 299 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_FEED
# 300 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_12
# 301 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnHay
# 302 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 303 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_13
# 304 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 305 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 306 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_14
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_12:
# 308 "data/maps/PinestampRanch/scripts.pory"
	checkitemspace ITEM_EVERSTONE
# 309 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Lessons_19
# 313 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BREED
# 314 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_16
# 315 "data/maps/PinestampRanch/scripts.pory"
	giveitem ITEM_EVERSTONE
# 316 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_17
# 317 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_18
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_13:
# 319 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_HANDS
# 320 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_19
# 321 "data/maps/PinestampRanch/scripts.pory"
	addmoney 3000
# 322 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 323 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_20
# 324 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 325 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 326 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_21
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_14:
# 328 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_BOOKS
# 329 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_22
# 330 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NoteLastLesson
# 331 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Lessons_22
# 334 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_24
# 335 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 336 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_25
# 337 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 338 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
PinestampRanch_EventScript_Lessons_21:
# 340 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_26
# 341 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_27
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_15:
# 277 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_6
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_19:
# 310 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_15
	return

PinestampRanch_EventScript_Lessons_22:
# 332 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_23
	goto PinestampRanch_EventScript_Lessons_21


PinestampRanch_EventScript_NextLesson:
# 350 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NextQuest
# 351 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 352 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_NextLesson_3
# 353 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_NextLesson_4
# 354 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_NextLesson_5
# 355 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_NextLesson_6
# 356 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_NextLesson_7
PinestampRanch_EventScript_NextLesson_1:
	return

PinestampRanch_EventScript_NextLesson_3:
# 352 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_CARE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_4:
# 353 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PHONE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_5:
# 354 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_WOOL
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_6:
# 355 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_FEED
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_7:
# 357 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BOOKS
# 358 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_NextLesson_Text_0
	goto PinestampRanch_EventScript_NextLesson_1


PinestampRanch_EventScript_BreedLesson:
# 365 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_0
# 366 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_1
# 367 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BreedLesson_Text_2
# 368 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_BREED
	return


PinestampRanch_EventScript_HandsLesson:
# 373 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_0
# 374 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_1
# 375 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HandsLesson_Text_2
# 376 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_HANDS
	return


PinestampRanch_EventScript_BringPair:
# 381 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_0
# 382 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 383 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 384 "data/maps/PinestampRanch/scripts.pory"
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
# 385 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 386 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BringPairHere
# 387 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 388 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_1
# 389 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_2
	return


PinestampRanch_EventScript_Hint:
# 395 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 396 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Hint_3
# 403 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Hint_4
# 405 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Hint_5
# 407 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_HANDS, PinestampRanch_EventScript_Hint_6
# 414 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BOOKS, PinestampRanch_EventScript_Hint_7
# 421 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_BREED, PinestampRanch_EventScript_Hint_8
# 431 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_11
PinestampRanch_EventScript_Hint_1:
	return

PinestampRanch_EventScript_Hint_3:
# 397 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 398 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Hint_11
# 402 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_1
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_4:
# 404 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_2
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_5:
# 406 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_3
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_6:
# 408 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 409 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Hint_13
# 412 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_5
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_7:
# 415 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CountHandsHere
# 416 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hint_16
# 419 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_7
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_8:
# 422 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 423 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_READY
	goto_if_eq PinestampRanch_EventScript_Hint_19
# 425 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_NEST_EGG
	goto_if_eq PinestampRanch_EventScript_Hint_20
# 428 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_10
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_11:
# 399 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_0
	return

PinestampRanch_EventScript_Hint_13:
# 410 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_4
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_16:
# 417 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_6
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_19:
# 424 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_8
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_20:
# 426 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_9
	goto PinestampRanch_EventScript_Hint_1


PinestampRanch_EventScript_Tip:
# 438 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTip
# 439 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 440 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NOBODY, PinestampRanch_EventScript_Tip_3
# 442 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NO_FEED, PinestampRanch_EventScript_Tip_4
# 444 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_HUNGRY, PinestampRanch_EventScript_Tip_5
# 446 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_AWAY, PinestampRanch_EventScript_Tip_6
# 448 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_FULL, PinestampRanch_EventScript_Tip_7
# 450 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_LOW_FEED, PinestampRanch_EventScript_Tip_8
# 452 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_SHOW, PinestampRanch_EventScript_Tip_9
# 454 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_SAILOR, PinestampRanch_EventScript_Tip_10
# 456 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_SHOW_SOON, PinestampRanch_EventScript_Tip_11
# 458 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_READY, PinestampRanch_EventScript_Tip_12
# 460 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG_READY, PinestampRanch_EventScript_Tip_13
# 462 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_EGG, PinestampRanch_EventScript_Tip_14
# 464 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_BRUSH, PinestampRanch_EventScript_Tip_15
# 467 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_12
PinestampRanch_EventScript_Tip_1:
	return

PinestampRanch_EventScript_Tip_3:
# 441 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_0
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_4:
# 443 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_1
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_5:
# 445 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_2
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_6:
# 447 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_3
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_7:
# 449 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_8:
# 451 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_5
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_9:
# 453 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_6
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_10:
# 455 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_7
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_11:
# 457 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_8
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_12:
# 459 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_13:
# 461 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_9
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_14:
# 463 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_10
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_15:
# 465 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_11
	goto PinestampRanch_EventScript_Tip_1


PinestampRanch_EventScript_HowItWorks:
# 473 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_0
# 474 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_1
# 475 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_2
# 476 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_3
# 477 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 478 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_BREED
	goto_if_ge PinestampRanch_EventScript_HowItWorks_2
PinestampRanch_EventScript_HowItWorks_1:
# 482 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_HANDS
	goto_if_ge PinestampRanch_EventScript_HowItWorks_5
PinestampRanch_EventScript_HowItWorks_4:
# 487 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8004, RANCH_QUEST_COUNT
	goto_if_ge PinestampRanch_EventScript_HowItWorks_8
PinestampRanch_EventScript_HowItWorks_7:
	return

PinestampRanch_EventScript_HowItWorks_2:
# 479 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_4
# 480 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_5
	goto PinestampRanch_EventScript_HowItWorks_1

PinestampRanch_EventScript_HowItWorks_5:
# 483 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_6
# 484 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_7
# 485 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_8
	goto PinestampRanch_EventScript_HowItWorks_4

PinestampRanch_EventScript_HowItWorks_8:
# 488 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_9
# 489 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_10
	goto PinestampRanch_EventScript_HowItWorks_7


PinestampRanch_EventScript_Build:
# 496 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 497 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 498 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 499 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 500 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_BUNKHOUSE, PinestampRanch_EventScript_Build_3
# 502 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_MILKING_SHED, PinestampRanch_EventScript_Build_4
# 504 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_BIG_BARN, PinestampRanch_EventScript_Build_5
# 506 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_SHOW_RING, PinestampRanch_EventScript_Build_6
# 509 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_4
PinestampRanch_EventScript_Build_1:
# 511 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 512 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 513 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Build_9
# 518 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 519 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckBuilding
# 520 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 521 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Build_12
# 525 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_7
# 526 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 527 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 528 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 529 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 530 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 531 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 532 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 533 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 534 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 535 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 536 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 537 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 538 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 539 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 540 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 541 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_BUNKHOUSE, PinestampRanch_EventScript_Build_16
# 543 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_MILKING_SHED, PinestampRanch_EventScript_Build_17
# 545 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_BIG_BARN, PinestampRanch_EventScript_Build_18
# 547 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_BUILDING_SHOW_RING, PinestampRanch_EventScript_Build_19
# 550 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_12
PinestampRanch_EventScript_Build_14:
# 552 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 553 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Build_3:
# 501 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_0
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_4:
# 503 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_1
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_5:
# 505 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_2
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_6:
# 507 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_3
	goto PinestampRanch_EventScript_Build_1

PinestampRanch_EventScript_Build_9:
# 514 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 515 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_5
	return

PinestampRanch_EventScript_Build_12:
# 522 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_6
	return

PinestampRanch_EventScript_Build_16:
# 542 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_8
	goto PinestampRanch_EventScript_Build_14

PinestampRanch_EventScript_Build_17:
# 544 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_9
	goto PinestampRanch_EventScript_Build_14

PinestampRanch_EventScript_Build_18:
# 546 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_10
	goto PinestampRanch_EventScript_Build_14

PinestampRanch_EventScript_Build_19:
# 548 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Build_Text_11
	goto PinestampRanch_EventScript_Build_14


PinestampRanch_EventScript_Hands:
# 561 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 562 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 563 "data/maps/PinestampRanch/scripts.pory"
	waitstate
PinestampRanch_EventScript_Hands_2:
# 564 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CLOSED
	goto_if_ne PinestampRanch_EventScript_Hands_3
	return

PinestampRanch_EventScript_Hands_3:
# 565 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 566 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 567 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HIRE
	goto_if_eq PinestampRanch_EventScript_Hands_6
# 575 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_1
# 576 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 577 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 578 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_11
PinestampRanch_EventScript_Hands_5:
# 589 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 590 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 591 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 592 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHandsScreen
# 593 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	goto PinestampRanch_EventScript_Hands_2

PinestampRanch_EventScript_Hands_6:
# 568 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hands_Text_0
# 569 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 570 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 571 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hands_9
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_9:
# 572 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hire
	goto PinestampRanch_EventScript_Hands_5

PinestampRanch_EventScript_Hands_11:
# 579 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 580 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 581 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 582 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LetGoHere
# 583 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 584 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 585 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hands_Text_2
	return


PinestampRanch_EventScript_Hire:
# 600 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 601 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 602 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 603 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_HireHere
# 604 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 605 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 606 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPersonHere
# 607 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 608 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, RANCH_HIRE_DONE
	goto_if_ne PinestampRanch_EventScript_Hire_2
# 614 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 615 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 616 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 617 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 618 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hire_Text_1
# 619 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 620 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_Hire_2:
# 609 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 610 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 611 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hire_Text_0
	return


PinestampRanch_EventScript_Hand::
# 626 "data/maps/PinestampRanch/scripts.pory"
	lock
# 627 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 628 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetHandHere
# 629 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8008, VAR_0x8004
# 630 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 631 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_FIELD, PinestampRanch_EventScript_Hand_3
# 633 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_JOB_STOCK, PinestampRanch_EventScript_Hand_4
# 636 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_2
PinestampRanch_EventScript_Hand_1:
# 638 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 639 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Hand_Text_3, PinestampRanch_EventScript_Hand_Text_4
# 640 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 641 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Hand_7
PinestampRanch_EventScript_Hand_6:
# 645 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Hand_3:
# 632 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_0
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_4:
# 634 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hand_Text_1
	goto PinestampRanch_EventScript_Hand_1

PinestampRanch_EventScript_Hand_7:
# 642 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8008
# 643 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
	goto PinestampRanch_EventScript_Hand_6


PinestampRanch_EventScript_BuyHatchery:
# 650 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 651 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_0, MSGBOX_YESNO
# 652 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_2
# 657 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 12000
# 658 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BuyHatchery_5
# 663 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 664 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_2
# 665 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 666 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 667 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 668 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 669 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 670 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 671 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 672 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 673 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 674 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_BUILDING_HATCHERY
# 675 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuildHere
# 676 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 677 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 678 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 679 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyHatchery_Text_3
# 680 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 681 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_BuyHatchery_2:
# 653 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 654 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyHatchery_Text_1
	return

PinestampRanch_EventScript_BuyHatchery_5:
# 659 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 660 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Build_Text_6
	return


PinestampRanch_EventScript_Order:
# 688 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 689 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Order_2
# 693 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 694 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 695 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 696 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_1
# 697 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 698 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 699 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenOrderScreen
# 700 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 701 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_CHOSE
	goto_if_ne PinestampRanch_EventScript_Order_5
# 705 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 706 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_8
PinestampRanch_EventScript_Order_7:
# 715 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 716 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 717 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 718 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 719 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_5
# 720 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 721 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 722 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Order_11
PinestampRanch_EventScript_Order_10:
# 727 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_16
# 731 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 732 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 733 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_SellToOrderHere
# 734 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 735 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 736 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 737 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 738 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 739 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8009, TRUE
	goto_if_eq PinestampRanch_EventScript_Order_19
PinestampRanch_EventScript_Order_18:
	return

PinestampRanch_EventScript_Order_2:
# 690 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_0
	return

PinestampRanch_EventScript_Order_5:
# 702 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_2
	return

PinestampRanch_EventScript_Order_8:
# 707 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_3
# 708 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 709 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
# 710 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampRanch_EventScript_Order_13
	goto PinestampRanch_EventScript_Order_7

PinestampRanch_EventScript_Order_11:
# 723 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Order_Text_6
# 724 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 725 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_AskSend
	goto PinestampRanch_EventScript_Order_10

PinestampRanch_EventScript_Order_13:
# 711 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_4
	return

PinestampRanch_EventScript_Order_16:
# 728 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_7
	return

PinestampRanch_EventScript_Order_19:
# 740 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Order_Text_8
	goto PinestampRanch_EventScript_Order_18


PinestampRanch_EventScript_AskSend:
# 747 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 20, 8, FALSE, 2, 1, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_AskSend_Text_0, PinestampRanch_EventScript_AskSend_Text_1
	return


PinestampRanch_EventScript_BoardOrder::
# 753 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetOrderHere
# 754 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_BoardOrder_2
# 757 "data/maps/PinestampRanch/scripts.pory"
	addvar VAR_0x8007, 1
# 758 "data/maps/PinestampRanch/scripts.pory"
	showmonpic VAR_0x8006, 10, 3
# 759 "data/maps/PinestampRanch/scripts.pory"
	message gStringVar4
# 760 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 761 "data/maps/PinestampRanch/scripts.pory"
	waitbuttonpress
# 762 "data/maps/PinestampRanch/scripts.pory"
	hidemonpic
	return

PinestampRanch_EventScript_BoardOrder_2:
	return


PinestampRanch_EventScript_Egg:
# 770 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetEggHere
# 771 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 772 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_READY, PinestampRanch_EventScript_Egg_3
# 781 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEST_EGG, PinestampRanch_EventScript_Egg_4
# 789 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Egg_Text_5
PinestampRanch_EventScript_Egg_1:
	return

PinestampRanch_EventScript_Egg_3:
# 773 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_0
# 774 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 775 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_1, PinestampRanch_EventScript_Egg_Text_2, PinestampRanch_EventScript_Egg_Text_3
# 776 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Egg_6
# 778 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_7
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_4:
# 782 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Egg_Text_4
# 783 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 784 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_Egg_Text_3, PinestampRanch_EventScript_Egg_Text_2
# 785 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampRanch_EventScript_Egg_10
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_6:
# 777 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_7:
# 779 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1

PinestampRanch_EventScript_Egg_10:
# 786 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_TakeEgg
	goto PinestampRanch_EventScript_Egg_1


PinestampRanch_EventScript_Hatch:
# 796 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_0x8004
# 797 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 798 "data/maps/PinestampRanch/scripts.pory"
	callnative EggHatchAtRanch
# 799 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 800 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 801 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetNameHere
# 802 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Hatch_Text_0
	return


PinestampRanch_EventScript_TakeEgg:
# 808 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeEggHere
# 809 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeEgg_2
# 814 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 815 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_TakeEgg_Text_1
# 816 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 817 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	return

PinestampRanch_EventScript_TakeEgg_2:
# 810 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 811 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeEgg_Text_0
	return


PinestampRanch_EventScript_BuyFeed:
# 822 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 823 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 824 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyFeed_Text_0
# 825 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 826 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushFeedAmounts
# 827 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 828 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampRanch_EventScript_BuyFeed_2
# 833 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyFeedHere
# 834 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_NO_MONEY
	goto_if_eq PinestampRanch_EventScript_BuyFeed_5
# 839 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 840 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 841 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_3
# 842 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_BuyFeed_2:
# 829 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 830 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_1
	return

PinestampRanch_EventScript_BuyFeed_5:
# 835 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 836 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_2
	return


PinestampRanch_EventScript_Loan:
# 847 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 848 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 849 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_0, MSGBOX_YESNO
# 850 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_Loan_2
# 860 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_3
PinestampRanch_EventScript_Loan_1:
# 862 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_Loan_2:
# 851 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PayLoanHere
# 852 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_eq PinestampRanch_EventScript_Loan_5
# 857 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_2
	goto PinestampRanch_EventScript_Loan_1

PinestampRanch_EventScript_Loan_5:
# 853 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 854 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 855 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_1
	goto PinestampRanch_EventScript_Loan_1


PinestampRanch_EventScript_DengRings::
# 869 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 870 "data/maps/PinestampRanch/scripts.pory"
	playse SE_POKENAV_CALL
# 871 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 872 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 873 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_FIRST_EGG, PinestampRanch_EventScript_DengRings_3
# 874 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_NO_FEED, PinestampRanch_EventScript_DengRings_4
# 875 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_PAIR_EGG, PinestampRanch_EventScript_DengRings_5
# 876 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_SHORT, PinestampRanch_EventScript_DengRings_6
# 882 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_TOWN, PinestampRanch_EventScript_DengRings_7
# 889 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_StoreFull
PinestampRanch_EventScript_DengRings_1:
# 891 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 892 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 893 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_DengRings_3:
# 873 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_FirstEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_4:
# 874 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_NoFeed
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_5:
# 875 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_PairEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_6:
# 877 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne PinestampRanch_EventScript_DengRings_9
# 880 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_LoanShort
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_7:
# 883 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8005
# 884 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_DengRings_13
# 885 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_DengRings_14
# 886 "data/maps/PinestampRanch/scripts.pory"
	case 4, PinestampRanch_EventScript_DengRings_15
# 887 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level5
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_9:
# 878 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_HandsUnpaid
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_13:
# 884 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level2
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_14:
# 885 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level3
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_15:
# 886 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall RanchTown_Text_Level4
	goto PinestampRanch_EventScript_DengRings_1


PinestampRanch_EventScript_Animal::
# 924 "data/maps/PinestampRanch/scripts.pory"
	lock
# 925 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 926 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetAnimal
# 927 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 928 "data/maps/PinestampRanch/scripts.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 929 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 930 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HUNGRY, PinestampRanch_EventScript_Animal_3
# 931 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_FULL, PinestampRanch_EventScript_Animal_4
# 932 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_READY, PinestampRanch_EventScript_Animal_5
# 933 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_FEED, PinestampRanch_EventScript_Animal_6
# 934 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_BRUSH, PinestampRanch_EventScript_Animal_7
# 935 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HAPPY, PinestampRanch_EventScript_Animal_8
# 936 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_6
PinestampRanch_EventScript_Animal_1:
# 938 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 939 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 940 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 941 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampRanch_EventScript_Animal_11:
# 942 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampRanch_EventScript_Animal_12
# 953 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 954 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Animal_3:
# 930 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_0
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_4:
# 931 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_1
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_5:
# 932 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_2
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_6:
# 933 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_3
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_7:
# 934 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_4
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_8:
# 935 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_5
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_12:
# 943 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 944 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_TAKE
	goto_if_eq PinestampRanch_EventScript_Animal_15
PinestampRanch_EventScript_Animal_14:
# 947 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CareForHere
# 948 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_SayCare
# 949 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 950 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 951 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampRanch_EventScript_Animal_11

PinestampRanch_EventScript_Animal_15:
# 945 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_TakeAnimal
	goto PinestampRanch_EventScript_Animal_14


PinestampRanch_EventScript_SayCare:
# 960 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 961 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_ALREADY, PinestampRanch_EventScript_SayCare_3
# 967 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NO_FEED, PinestampRanch_EventScript_SayCare_4
# 969 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NOTHING, PinestampRanch_EventScript_SayCare_5
# 971 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_STORE_FULL, PinestampRanch_EventScript_SayCare_6
# 974 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_BAG_FULL, PinestampRanch_EventScript_SayCare_7
# 978 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_12
# 981 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_BRUSH
	goto_if_eq PinestampRanch_EventScript_SayCare_13
# 985 "data/maps/PinestampRanch/scripts.pory"
	playse SE_PIN
# 986 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_SayCare_17
# 989 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_9
PinestampRanch_EventScript_SayCare_1:
	return

PinestampRanch_EventScript_SayCare_3:
# 962 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_9
# 965 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_1
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_4:
# 968 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_2
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_5:
# 970 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_3
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_6:
# 972 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 973 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_4
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_7:
# 975 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 976 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_5
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_9:
# 963 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_0
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_12:
# 979 "data/maps/PinestampRanch/scripts.pory"
	playse SE_USE_ITEM
# 980 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_6
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_13:
# 982 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_CHARM
# 983 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_7
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_17:
# 987 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_8
	goto PinestampRanch_EventScript_SayCare_1


PinestampRanch_EventScript_TakeAnimal:
# 998 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTake
# 999 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_2
# 1005 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_5
# 1008 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_2, MSGBOX_YESNO
PinestampRanch_EventScript_TakeAnimal_4:
# 1010 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_9
PinestampRanch_EventScript_TakeAnimal_8:
# 1021 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1022 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_2:
# 1000 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_0
# 1001 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1002 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_5:
# 1006 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_1, MSGBOX_YESNO
	goto PinestampRanch_EventScript_TakeAnimal_4

PinestampRanch_EventScript_TakeAnimal_9:
# 1011 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1012 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 1013 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeHere
# 1014 "data/maps/PinestampRanch/scripts.pory"
	removeobject VAR_LAST_TALKED
# 1015 "data/maps/PinestampRanch/scripts.pory"
	callnative UpdateFollowingPokemon
# 1016 "data/maps/PinestampRanch/scripts.pory"
	playse SE_BALL_OPEN
# 1017 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 1018 "data/maps/PinestampRanch/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 1019 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_3
	goto PinestampRanch_EventScript_TakeAnimal_8


PinestampRanch_EventScript_OpenHerd:
# 1029 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1030 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHerdScreen
# 1031 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 1032 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenHerd_2
PinestampRanch_EventScript_OpenHerd_1:
	return

PinestampRanch_EventScript_OpenHerd_2:
# 1033 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenHerd_1


PinestampRanch_EventScript_OpenPairs:
# 1039 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1040 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenPairsScreen
# 1041 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 1042 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_SCREEN_HATCH
	goto_if_eq PinestampRanch_EventScript_OpenPairs_2
PinestampRanch_EventScript_OpenPairs_1:
	return

PinestampRanch_EventScript_OpenPairs_2:
# 1043 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hatch
	goto PinestampRanch_EventScript_OpenPairs_1


PinestampRanch_EventScript_Place::
# 1049 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 1050 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPlace
# 1051 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 1052 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BARN, PinestampRanch_EventScript_Place_3
# 1052 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIG_BARN, PinestampRanch_EventScript_Place_3
# 1056 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIN, PinestampRanch_EventScript_Place_4
# 1058 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH, PinestampRanch_EventScript_Place_5
# 1060 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY, PinestampRanch_EventScript_Place_6
# 1062 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RAIN_BUTT, PinestampRanch_EventScript_Place_7
# 1064 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MARKER, PinestampRanch_EventScript_Place_8
# 1066 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SHUT_BARN, PinestampRanch_EventScript_Place_9
# 1068 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY, PinestampRanch_EventScript_Place_10
# 1072 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_NEST, PinestampRanch_EventScript_Place_11
# 1074 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HATCHERY_SIGN, PinestampRanch_EventScript_Place_12
# 1076 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE, PinestampRanch_EventScript_Place_13
# 1082 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BUNKHOUSE_SIGN, PinestampRanch_EventScript_Place_14
# 1084 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BALES, PinestampRanch_EventScript_Place_15
# 1086 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MILKING_SHED, PinestampRanch_EventScript_Place_16
# 1088 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_CHURN, PinestampRanch_EventScript_Place_17
# 1088 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_CHURN2, PinestampRanch_EventScript_Place_17
# 1090 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RING_SIGN, PinestampRanch_EventScript_Place_18
# 1092 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH2, PinestampRanch_EventScript_Place_19
# 1094 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY2, PinestampRanch_EventScript_Place_20
# 1096 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN2, PinestampRanch_EventScript_Place_21
# 1098 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_POND, PinestampRanch_EventScript_Place_22
# 1100 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN, PinestampRanch_EventScript_Place_23
# 1103 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_14
PinestampRanch_EventScript_Place_1:
# 1105 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1106 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_3:
# 1053 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 1054 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_4:
# 1057 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_FillBin
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_5:
# 1059 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_0
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_6:
# 1061 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_1
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_7:
# 1063 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_2
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_8:
# 1065 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_3
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_9:
# 1067 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_4
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_10:
# 1069 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenPairs
# 1070 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_11:
# 1073 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Egg
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_12:
# 1075 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_5
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_13:
# 1077 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1078 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, RANCH_PERSON_NONE
# 1079 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hands
# 1080 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_14:
# 1083 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_6
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_15:
# 1085 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_7
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_16:
# 1087 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Shed
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_17:
# 1089 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_8
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_18:
# 1091 "data/maps/PinestampRanch/scripts.pory"
	call RanchShow_EventScript_Sign
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_19:
# 1093 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_9
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_20:
# 1095 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_10
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_21:
# 1097 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_11
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_22:
# 1099 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_12
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_23:
# 1101 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_13
	goto PinestampRanch_EventScript_Place_1


PinestampRanch_EventScript_Shed:
# 1112 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetShedHere
# 1113 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampRanch_EventScript_Shed_2
# 1116 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_1
PinestampRanch_EventScript_Shed_1:
# 1118 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Shed_6
# 1122 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetShedHere
# 1123 "data/maps/PinestampRanch/scripts.pory"
	msgbox gStringVar4, MSGBOX_YESNO
# 1124 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_Shed_9
# 1127 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CollectAllHere
# 1128 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Shed_12
# 1132 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 1133 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_3
# 1134 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8005, FALSE
	goto_if_eq PinestampRanch_EventScript_Shed_15
PinestampRanch_EventScript_Shed_14:
	return

PinestampRanch_EventScript_Shed_2:
# 1114 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_0
	goto PinestampRanch_EventScript_Shed_1

PinestampRanch_EventScript_Shed_6:
# 1119 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_SayCare_Text_3
	return

PinestampRanch_EventScript_Shed_9:
	return

PinestampRanch_EventScript_Shed_12:
# 1129 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_2
	return

PinestampRanch_EventScript_Shed_15:
# 1135 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Shed_Text_4
	goto PinestampRanch_EventScript_Shed_14


PinestampRanch_EventScript_FillBin:
# 1141 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 1142 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_2
# 1146 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_1, MSGBOX_YESNO
# 1147 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_FillBin_5
PinestampRanch_EventScript_FillBin_4:
	return

PinestampRanch_EventScript_FillBin_2:
# 1143 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_0
	return

PinestampRanch_EventScript_FillBin_5:
# 1148 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_FillBinHere
# 1149 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_7
# 1152 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 1153 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_3
	goto PinestampRanch_EventScript_FillBin_4

PinestampRanch_EventScript_FillBin_7:
# 1150 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_2
	goto PinestampRanch_EventScript_FillBin_4


PinestampRanch_EventScript_Sign::
# 1160 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 1161 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Sign_2
# 1164 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_1, MSGBOX_SIGN
PinestampRanch_EventScript_Sign_1:
	end

PinestampRanch_EventScript_Sign_2:
# 1162 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_0, MSGBOX_SIGN
	goto PinestampRanch_EventScript_Sign_1


PinestampRanch_EventScript_OldSailor::
# 1172 "data/maps/PinestampRanch/scripts.pory"
	lock
# 1173 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 1174 "data/maps/PinestampRanch/scripts.pory"
	checktrainerflag TRAINER_OLD_SAILOR
	goto_if 1, PinestampRanch_EventScript_OldSailor_2
PinestampRanch_EventScript_OldSailor_1:
# 1182 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_2
# 1183 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_3, MSGBOX_YESNO
# 1184 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampRanch_EventScript_OldSailor_5
# 1189 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_5
# 1190 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1191 "data/maps/PinestampRanch/scripts.pory"
	trainerbattle_no_intro TRAINER_OLD_SAILOR, PinestampRanch_Text_OldSailorDefeat
# 1192 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_6
# 1193 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_7
# 1194 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_8
# 1195 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_OldSailorsWord
	return

PinestampRanch_EventScript_OldSailor_2:
# 1175 "data/maps/PinestampRanch/scripts.pory"
	goto_if_set FLAG_VOYAGE_SEVII, PinestampRanch_EventScript_OldSailor_8
# 1178 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_1
PinestampRanch_EventScript_OldSailor_7:
# 1180 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_OldSailorsWord
	goto PinestampRanch_EventScript_OldSailor_1

PinestampRanch_EventScript_OldSailor_5:
# 1185 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_4
# 1186 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_OldSailor_8:
# 1176 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailor_Text_0
	goto PinestampRanch_EventScript_OldSailor_7


PinestampRanch_EventScript_OldSailorsWord:
# 1199 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 1200 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1201 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8006, VOYAGE_DEST_SEVII
# 1202 "data/maps/PinestampRanch/scripts.pory"
	callnative Voyage_ShowPassword
# 1203 "data/maps/PinestampRanch/scripts.pory"
	waitstate
# 1204 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 1205 "data/maps/PinestampRanch/scripts.pory"
	goto_if_unset FLAG_VOYAGE_SEVII, PinestampRanch_EventScript_OldSailorsWord_2
PinestampRanch_EventScript_OldSailorsWord_1:
# 1208 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_OldSailorsWord_2:
# 1206 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OldSailorsWord_Text_0
	goto PinestampRanch_EventScript_OldSailorsWord_1


PinestampRanch_EventScript_OpenRoad_Text_0:
# 20 "data/maps/PinestampRanch/scripts.pory"
	.string "You know, I've been thinking about that\n"
	.string "road to the west.\p"
	.string "There's a ranch at the end of it. My\n"
	.string "family kept it for a hundred years,\l"
	.string "until I was the only one left to do it.$"

PinestampRanch_EventScript_OpenRoad_Text_1:
# 21 "data/maps/PinestampRanch/scripts.pory"
	.string "Well, my cousin Deng's just moved back\n"
	.string "to town, and nobody knows more about\l"
	.string "farm Pokémon. All that's missing is\l"
	.string "somebody to do it with.\p"
	.string "So I said I'd ask you. How about it?\n"
	.string "Shall we open it up?$"

PinestampRanch_EventScript_OpenRoad_Text_2:
# 23 "data/maps/PinestampRanch/scripts.pory"
	.string "Have a think. Deng isn't going anywhere,\n"
	.string "and nor are the rocks.$"

PinestampRanch_EventScript_OpenRoad_Text_3:
# 26 "data/maps/PinestampRanch/scripts.pory"
	.string "I hoped you'd say that. DENG!\n"
	.string "{PLAYER} said yes!$"

PinestampRanch_EventScript_OpenRoad_Text_4:
# 39 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Phew! That's the last of the\n"
	.string "rocks. Hello! I'm Deng. You must be\l"
	.string "{PLAYER}.\p"
	.string "Uncle Seng never stops talking about\n"
	.string "you. “Best pak choi in Pinestamp”, he\l"
	.string "says.$"

PinestampRanch_EventScript_OpenRoad_Text_5:
# 40 "data/maps/PinestampRanch/scripts.pory"
	.string "SENG: I only said it the once.$"

PinestampRanch_EventScript_OpenRoad_Text_6:
# 41 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: I'll go on ahead and see if the\n"
	.string "barn's still standing. Come down the\l"
	.string "road when you're ready!$"

PinestampRanch_EventScript_OpenRoad_Text_7:
# 49 "data/maps/PinestampRanch/scripts.pory"
	.string "The road west is open!$"

PinestampRanch_EventScript_OpenRoad_Text_8:
# 52 "data/maps/PinestampRanch/scripts.pory"
	.string "SENG: The animals are Deng's business,\n"
	.string "so you'd better ask Deng about them.\l"
	.string "I'll stick to cabbages.$"

PinestampRanch_EventScript_Deng_Text_0:
# 84 "data/maps/PinestampRanch/scripts.pory"
	.string "Nothing in the bin, nothing in the store,\n"
	.string "and nothing in your purse? We've all\l"
	.string "been there.\p"
	.string "I've put some of my own feed in. Sell\n"
	.string "something before it runs out!$"

PinestampRanch_EventScript_Deng_Text_1:
# 88 "data/maps/PinestampRanch/scripts.pory"
	.string "Now that we've got milk, do you know how\n"
	.string "to make cheese?\p"
	.string "It's two pails to a cheese, and you'll\n"
	.string "want a kitchen. Don't hurry it. That's\l"
	.string "the only trick there is.$"

PinestampRanch_EventScript_Deng_Text_2:
# 90 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make farm\n"
	.string "cheese!$"

PinestampRanch_EventScript_Deng_Text_3:
# 102 "data/maps/PinestampRanch/scripts.pory"
	.string "The herd$"

PinestampRanch_EventScript_Deng_Text_4:
# 103 "data/maps/PinestampRanch/scripts.pory"
	.string "Buy feed$"

PinestampRanch_EventScript_Deng_Text_5:
# 106 "data/maps/PinestampRanch/scripts.pory"
	.string "The order$"

PinestampRanch_EventScript_Deng_Text_6:
# 108 "data/maps/PinestampRanch/scripts.pory"
	.string "The books$"

PinestampRanch_EventScript_Deng_Text_7:
# 111 "data/maps/PinestampRanch/scripts.pory"
	.string "Hired hands$"

PinestampRanch_EventScript_Deng_Text_8:
# 114 "data/maps/PinestampRanch/scripts.pory"
	.string "The town$"

PinestampRanch_EventScript_Deng_Text_9:
# 119 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery$"

PinestampRanch_EventScript_Deng_Text_10:
# 124 "data/maps/PinestampRanch/scripts.pory"
	.string "A bunkhouse$"

PinestampRanch_EventScript_Deng_Text_11:
# 129 "data/maps/PinestampRanch/scripts.pory"
	.string "Another paddock$"

PinestampRanch_EventScript_Deng_Text_12:
# 134 "data/maps/PinestampRanch/scripts.pory"
	.string "A milking shed$"

PinestampRanch_EventScript_Deng_Text_13:
# 139 "data/maps/PinestampRanch/scripts.pory"
	.string "A bigger barn$"

PinestampRanch_EventScript_Deng_Text_14:
# 144 "data/maps/PinestampRanch/scripts.pory"
	.string "A show ring$"

PinestampRanch_EventScript_Deng_Text_15:
# 148 "data/maps/PinestampRanch/scripts.pory"
	.string "The loan$"

PinestampRanch_EventScript_Deng_Text_16:
# 150 "data/maps/PinestampRanch/scripts.pory"
	.string "How it works$"

PinestampRanch_EventScript_Deng_Text_17:
# 151 "data/maps/PinestampRanch/scripts.pory"
	.string "Goodbye$"

PinestampRanch_EventScript_Deng_Text_18:
# 196 "data/maps/PinestampRanch/scripts.pory"
	.string "Right, then. Back to work!$"

PinestampRanch_EventScript_OfferPaddock_Text_0:
# 204 "data/maps/PinestampRanch/scripts.pory"
	.string "Would you look at it! The barn's still\n"
	.string "standing. A bit of paint and it'll be as\l"
	.string "good as new.\p"
	.string "What we haven't got is a fence. And\n"
	.string "without a fence, what you've got isn't a\l"
	.string "ranch. It's a view.$"

PinestampRanch_EventScript_OfferPaddock_Text_1:
# 206 "data/maps/PinestampRanch/scripts.pory"
	.string "A paddock for six Pokémon comes to\n"
	.string "¥20,000.\p"
	.string "Or the bank will lend it to us: ¥1,100\n"
	.string "each market day, twenty times over. It\l"
	.string "comes out of the ranch's account, and\l"
	.string "if that's short one week, they'll wait.$"

PinestampRanch_EventScript_OfferPaddock_Text_2:
# 208 "data/maps/PinestampRanch/scripts.pory"
	.string "Pay ¥20,000$"

PinestampRanch_EventScript_OfferPaddock_Text_3:
# 208 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the loan$"

PinestampRanch_EventScript_OfferPaddock_Text_4:
# 208 "data/maps/PinestampRanch/scripts.pory"
	.string "Not yet$"

PinestampRanch_EventScript_OfferPaddock_Text_5:
# 214 "data/maps/PinestampRanch/scripts.pory"
	.string "No rush. I'll get on with the barn. Bring\n"
	.string "some Pokémon to look at next time, will\l"
	.string "you?$"

PinestampRanch_EventScript_OfferPaddock_Text_6:
# 223 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. There's always\n"
	.string "the loan, if you'd like to start today.$"

PinestampRanch_EventScript_OfferPaddock_Text_7:
# 229 "data/maps/PinestampRanch/scripts.pory"
	.string "Then let's get some posts in the\n"
	.string "ground! Mind your feet.$"

PinestampRanch_EventScript_OfferPaddock_Text_8:
# 244 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER}'s first paddock!$"

PinestampRanch_EventScript_Lessons_Text_0:
# 258 "data/maps/PinestampRanch/scripts.pory"
	.string "A field of your own! And you've got me,\n"
	.string "too. I'll see that everybody gets their\l"
	.string "breakfast, up to six of them, as long as\l"
	.string "there's feed in the bin.$"

PinestampRanch_EventScript_Lessons_Text_1:
# 259 "data/maps/PinestampRanch/scripts.pory"
	.string "Here, take my number. If you're ever far\n"
	.string "away and wondering how they're all\l"
	.string "doing, just call.$"

PinestampRanch_EventScript_Lessons_Text_2:
# 262 "data/maps/PinestampRanch/scripts.pory"
	.string "Deng was added to the Rotom Phone's\n"
	.string "contacts!$"

PinestampRanch_EventScript_Lessons_Text_3:
# 267 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed, and look how they follow\n"
	.string "you about! They've made up their minds.\p"
	.string "Those two are yours now. Look after\n"
	.string "each other!$"

PinestampRanch_EventScript_Lessons_Text_4:
# 269 "data/maps/PinestampRanch/scripts.pory"
	.string "The pair of Wooloo are {PLAYER}'s now!$"

PinestampRanch_EventScript_Lessons_Text_5:
# 274 "data/maps/PinestampRanch/scripts.pory"
	.string "You rang! It's nice to know somebody's\n"
	.string "thinking of us.\p"
	.string "I've had a delivery, by the way. There\n"
	.string "was a bit too much, so I've put it in\l"
	.string "your bin.$"

PinestampRanch_EventScript_Lessons_Text_6:
# 277 "data/maps/PinestampRanch/scripts.pory"
	.string "Or I would have, but the bin's full! You\n"
	.string "hardly need it, do you?$"

PinestampRanch_EventScript_Lessons_Text_7:
# 280 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed put in the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Lessons_Text_8:
# 286 "data/maps/PinestampRanch/scripts.pory"
	.string "You sold it! The florist's been after\n"
	.string "wool like that for years.\p"
	.string "I made something out of the first bit\n"
	.string "we combed. It's for your cottage.$"

PinestampRanch_EventScript_Lessons_Text_9:
# 289 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received a Wool Rug! It's in\n"
	.string "the cottage's furniture catalogue.$"

PinestampRanch_EventScript_Lessons_Text_10:
# 292 "data/maps/PinestampRanch/scripts.pory"
	.string "And if you've wool to spare, stuff a\n"
	.string "cushion with it. Three fleeces each, at\l"
	.string "your work table. They sell for a good bit\l"
	.string "more than the wool does.$"

PinestampRanch_EventScript_Lessons_Text_11:
# 295 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make a wool\n"
	.string "cushion!$"

PinestampRanch_EventScript_Lessons_Text_12:
# 300 "data/maps/PinestampRanch/scripts.pory"
	.string "You made your own feed! That's it.\n"
	.string "That's the whole secret. The farm feeds\l"
	.string "the ranch, and the ranch pays for the\l"
	.string "farm.\p"
	.string "Try this, next time. A few carrots in\n"
	.string "with the wheat, and it goes more than\l"
	.string "twice as far.$"

PinestampRanch_EventScript_Lessons_Text_13:
# 303 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make better\n"
	.string "hay!$"

PinestampRanch_EventScript_Lessons_Text_14:
# 306 "data/maps/PinestampRanch/scripts.pory"
	.string "That's keeping them seen to. There's\n"
	.string "one thing left I'd like to show you,\l"
	.string "though.$"

PinestampRanch_EventScript_Lessons_Text_15:
# 310 "data/maps/PinestampRanch/scripts.pory"
	.string "You've hatched one! I've got something\n"
	.string "for you, but your Bag's full to bursting.\l"
	.string "Make a bit of room and come back, will\l"
	.string "you?$"

PinestampRanch_EventScript_Lessons_Text_16:
# 314 "data/maps/PinestampRanch/scripts.pory"
	.string "Look at that! There wasn't anybody\n"
	.string "there yesterday, and now there is. I\l"
	.string "never get tired of it.$"

PinestampRanch_EventScript_Lessons_Text_17:
# 316 "data/maps/PinestampRanch/scripts.pory"
	.string "Give that to one of a pair to hold, and\n"
	.string "the young one's likely to take after it\l"
	.string "in temper. It keeps the kind, too, if\l"
	.string "they're from far away.$"

PinestampRanch_EventScript_Lessons_Text_18:
# 317 "data/maps/PinestampRanch/scripts.pory"
	.string "People will be asking now, you know. If\n"
	.string "somebody wants a Pokémon like one of\l"
	.string "ours, they'll pin it up on the farm's\l"
	.string "notice board. Come and see me if you've\l"
	.string "got one to send.$"

PinestampRanch_EventScript_Lessons_Text_19:
# 320 "data/maps/PinestampRanch/scripts.pory"
	.string "Somebody to share the work with! It's a\n"
	.string "different place already, isn't it?\p"
	.string "I was clearing out the barn for them,\n"
	.string "and look what was under the old straw.\l"
	.string "It's only right that you have it.$"

PinestampRanch_EventScript_Lessons_Text_20:
# 323 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥3,000!$"

PinestampRanch_EventScript_Lessons_Text_21:
# 326 "data/maps/PinestampRanch/scripts.pory"
	.string "Anybody who's good at something gets\n"
	.string "better at it. Pay them well, and they'll\l"
	.string "get better faster.$"

PinestampRanch_EventScript_Lessons_Text_22:
# 329 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see those books. Wages paid, and\n"
	.string "there's still something left over?\l"
	.string "You've done it! The place pays for\l"
	.string "itself.\p"
	.string "I never managed that, you know. Not on\n"
	.string "my own.$"

PinestampRanch_EventScript_Lessons_Text_23:
# 332 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. But if you ever want a second\l"
	.string "paddock, I'll do it for half the price.\l"
	.string "¥6,000, and I'll bring my own hammer.$"

PinestampRanch_EventScript_Lessons_Text_24:
# 334 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing left for me to teach\n"
	.string "you. And as you've already paid for both\l"
	.string "the paddocks, here's half of the second\l"
	.string "one back.$"

PinestampRanch_EventScript_Lessons_Text_25:
# 336 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received ¥6,000!$"

PinestampRanch_EventScript_Lessons_Text_26:
# 340 "data/maps/PinestampRanch/scripts.pory"
	.string "One thing, though. A place this size\n"
	.string "costs a bit to keep up. Paint, nails, the\l"
	.string "odd hinge. It's ¥500 each market day,\l"
	.string "out of the account.$"

PinestampRanch_EventScript_Lessons_Text_27:
# 341 "data/maps/PinestampRanch/scripts.pory"
	.string "And it isn't only us it's paid for. Every\n"
	.string "time you sell something in Pinestamp, or\l"
	.string "pay somebody who lives there, the town\l"
	.string "does a bit better.\p"
	.string "Ask me about the town, when you've a\n"
	.string "minute. There are one or two things\l"
	.string "people have been hoping for.$"

PinestampRanch_EventScript_NextLesson_Text_0:
# 358 "data/maps/PinestampRanch/scripts.pory"
	.string "Now, the last thing. Let's see if the\n"
	.string "books can finish a market with more in\l"
	.string "them than they started with, wages and\l"
	.string "all.$"

PinestampRanch_EventScript_BreedLesson_Text_0:
# 365 "data/maps/PinestampRanch/scripts.pory"
	.string "You know what this place could do with?\n"
	.string "Some little ones!\p"
	.string "Tell me which two to put together, and\n"
	.string "I'll make them up a bed in the barn. They\l"
	.string "have to get along, mind. You can't argue\l"
	.string "them into it.$"

PinestampRanch_EventScript_BreedLesson_Text_1:
# 366 "data/maps/PinestampRanch/scripts.pory"
	.string "If they've both had their feed, there\n"
	.string "might be an egg in the morning. It needs\l"
	.string "a day in the straw, and then it's ready.\l"
	.string "I won't let it hatch until you're here to\l"
	.string "see it!$"

PinestampRanch_EventScript_BreedLesson_Text_2:
# 367 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave some room for it, that's all. An\n"
	.string "egg takes up a place, the same as\l"
	.string "anybody else.$"

PinestampRanch_EventScript_HandsLesson_Text_0:
# 373 "data/maps/PinestampRanch/scripts.pory"
	.string "How are you finding it? It's a lot for\n"
	.string "one person, the farm and the ranch. I\l"
	.string "should know. I'm nearly one person\l"
	.string "myself.\p"
	.string "Why don't you hire somebody? There are\n"
	.string "people in town who'd be glad of the\l"
	.string "work, and I know who's good at what.$"

PinestampRanch_EventScript_HandsLesson_Text_1:
# 374 "data/maps/PinestampRanch/scripts.pory"
	.string "Their wages come out of the ranch's\n"
	.string "account, so pay a bit into it first. Ask\l"
	.string "me for the books, or look on the shelf in\l"
	.string "your cottage.\p"
	.string "What you sell yourself still goes in\n"
	.string "your purse. The account's only for what\l"
	.string "the ranch does without you.$"

PinestampRanch_EventScript_HandsLesson_Text_2:
# 375 "data/maps/PinestampRanch/scripts.pory"
	.string "There's a spare bed for one in my loft.\n"
	.string "If you want more, we'll need somewhere\l"
	.string "for them to sleep.$"

PinestampRanch_EventScript_BringPair_Text_0:
# 381 "data/maps/PinestampRanch/scripts.pory"
	.string "Wait there a minute. I've got two\n"
	.string "friends for you to meet.$"

PinestampRanch_EventScript_BringPair_Text_1:
# 388 "data/maps/PinestampRanch/scripts.pory"
	.string "There! Two Wooloo. I brought them with\n"
	.string "me. You won't find any in the wild around\l"
	.string "here.\p"
	.string "Give them both some feed and a good\n"
	.string "brush, on the same day, and we'll see\l"
	.string "what they make of you.$"

PinestampRanch_EventScript_BringPair_Text_2:
# 389 "data/maps/PinestampRanch/scripts.pory"
	.string "I've put a bit of feed in the bin to\n"
	.string "start you off.$"

PinestampRanch_EventScript_Hint_Text_0:
# 399 "data/maps/PinestampRanch/scripts.pory"
	.string "I've got two friends for you to meet,\n"
	.string "but there isn't room for them both!\l"
	.string "Take somebody along with you, and then\l"
	.string "come and see me.$"

PinestampRanch_EventScript_Hint_Text_1:
# 402 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed both the Wooloo and brush them, on\n"
	.string "the same day. Just go into the paddock\l"
	.string "and say hello to them.$"

PinestampRanch_EventScript_Hint_Text_2:
# 404 "data/maps/PinestampRanch/scripts.pory"
	.string "Next time you're out of town, give me a\n"
	.string "ring. It's in your Rotom Phone, under\l"
	.string "CALL. I'll tell you how they all are.$"

PinestampRanch_EventScript_Hint_Text_3:
# 406 "data/maps/PinestampRanch/scripts.pory"
	.string "Wool next! When there's a fleece ready,\n"
	.string "collect it, then take it to the florist\l"
	.string "on market day. Wednesdays and\l"
	.string "Saturdays, mind.$"

PinestampRanch_EventScript_Hint_Text_4:
# 410 "data/maps/PinestampRanch/scripts.pory"
	.string "If you want to hire somebody, pay a bit\n"
	.string "into the account first. It's the books\l"
	.string "you'll want to look at.$"

PinestampRanch_EventScript_Hint_Text_5:
# 412 "data/maps/PinestampRanch/scripts.pory"
	.string "Have you seen who's looking for work?\n"
	.string "I'll show you. It's ¥800 to begin with.$"

PinestampRanch_EventScript_Hint_Text_6:
# 417 "data/maps/PinestampRanch/scripts.pory"
	.string "It doesn't count if there's nobody to\n"
	.string "pay! Hire somebody again, and let's see\l"
	.string "if the books come out ahead.$"

PinestampRanch_EventScript_Hint_Text_7:
# 419 "data/maps/PinestampRanch/scripts.pory"
	.string "We want a market that ends in profit,\n"
	.string "with the wages paid. Somebody on the\l"
	.string "stall would help, if there's plenty in\l"
	.string "the store.$"

PinestampRanch_EventScript_Hint_Text_8:
# 424 "data/maps/PinestampRanch/scripts.pory"
	.string "It's rocking about in there! Go on, go\n"
	.string "and see who it is.$"

PinestampRanch_EventScript_Hint_Text_9:
# 426 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg! It's keeping warm in the\n"
	.string "straw. Come back tomorrow, and it'll be\l"
	.string "ready.$"

PinestampRanch_EventScript_Hint_Text_10:
# 428 "data/maps/PinestampRanch/scripts.pory"
	.string "Pick two of them who get along. It's\n"
	.string "under PAIRS, when you look at the herd.\l"
	.string "Then keep them fed, and look in each\l"
	.string "morning.$"

PinestampRanch_EventScript_Hint_Text_11:
# 431 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed's only wheat, you know. If you grow\n"
	.string "some, you can make your own at the work\l"
	.string "table in your cottage.$"

PinestampRanch_EventScript_Tip_Text_0:
# 441 "data/maps/PinestampRanch/scripts.pory"
	.string "It's a bit quiet, isn't it? Leave a\n"
	.string "Pokémon or two here. Anything woolly,\l"
	.string "milky or good at laying eggs!$"

PinestampRanch_EventScript_Tip_Text_1:
# 443 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty! Nobody makes\n"
	.string "anything on an empty stomach.$"

PinestampRanch_EventScript_Tip_Text_2:
# 445 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} didn't get anything to\n"
	.string "eat yesterday. Go and see to that\l"
	.string "first, would you?$"

PinestampRanch_EventScript_Tip_Text_3:
# 447 "data/maps/PinestampRanch/scripts.pory"
	.string "There isn't enough in the account, so\n"
	.string "{STR_VAR_1} stayed at home. Pay\l"
	.string "some in, and I'll send word.$"

PinestampRanch_EventScript_Tip_Text_4:
# 449 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more! Go\n"
	.string "and collect it, or it'll go to waste.$"

PinestampRanch_EventScript_Tip_Text_5:
# 451 "data/maps/PinestampRanch/scripts.pory"
	.string "We're nearly out of feed. I'd top the bin\n"
	.string "up if I were you.$"

PinestampRanch_EventScript_Tip_Text_6:
# 453 "data/maps/PinestampRanch/scripts.pory"
	.string "It's show day! The judge is down at the\n"
	.string "ring until eight. Have you given\l"
	.string "somebody a good brush?$"

PinestampRanch_EventScript_Tip_Text_7:
# 455 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an old sailor standing at our\n"
	.string "gate. I asked what he was after, and he\l"
	.string "said “a proper battle”. I said I'd tell\l"
	.string "you.$"

PinestampRanch_EventScript_Tip_Text_8:
# 457 "data/maps/PinestampRanch/scripts.pory"
	.string "The show's tomorrow! Whoever's going in,\n"
	.string "see that they get something to eat\l"
	.string "today.$"

PinestampRanch_EventScript_Tip_Text_9:
# 461 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg rocking about in the\n"
	.string "straw! It's ready when you are.$"

PinestampRanch_EventScript_Tip_Text_10:
# 463 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg keeping warm in the\n"
	.string "straw. It should be ready tomorrow.$"

PinestampRanch_EventScript_Tip_Text_11:
# 465 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} hasn't had a brush\n"
	.string "today. The better they know you, the\l"
	.string "more they make!$"

PinestampRanch_EventScript_Tip_Text_12:
# 467 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed and happy, the lot of them.\n"
	.string "You've a gift for this.$"

PinestampRanch_EventScript_HowItWorks_Text_0:
# 473 "data/maps/PinestampRanch/scripts.pory"
	.string "Bring me Pokémon that like farm life.\n"
	.string "Wooloo and Mareep for wool, Miltank and\l"
	.string "Skiddo for milk, Chansey for eggs.\p"
	.string "Combee make Honey, and Lechonk dig up\n"
	.string "mushrooms. Those go straight into your\l"
	.string "Bag.$"

PinestampRanch_EventScript_HowItWorks_Text_1:
# 474 "data/maps/PinestampRanch/scripts.pory"
	.string "Tell me at the barn who's staying and\n"
	.string "who's going. They're still yours, and you\l"
	.string "can take them along whenever you like.\l"
	.string "Nothing about them changes, except\l"
	.string "that they'll know you better.$"

PinestampRanch_EventScript_HowItWorks_Text_2:
# 475 "data/maps/PinestampRanch/scripts.pory"
	.string "Each of them eats one feed a day, out\n"
	.string "of the bin. I'll feed six for you. Brush\l"
	.string "them when you can!\p"
	.string "A hungry one doesn't make anything, and\n"
	.string "sulks a bit. But it won't run off.$"

PinestampRanch_EventScript_HowItWorks_Text_3:
# 476 "data/maps/PinestampRanch/scripts.pory"
	.string "The stars are how good they are at it.\n"
	.string "They're born with some of that, and the\l"
	.string "rest is how well they know you.\p"
	.string "A Lillipup or a Growlithe is worth\n"
	.string "having, too. With one of those about,\l"
	.string "you can collect from everybody at once.$"

PinestampRanch_EventScript_HowItWorks_Text_4:
# 479 "data/maps/PinestampRanch/scripts.pory"
	.string "As for eggs, it's just like a day care. A\n"
	.string "pair that get along might have one each\l"
	.string "morning, if they've both eaten and\l"
	.string "there's room for it.\p"
	.string "What's in it takes after the two of\n"
	.string "them. Ditto's no use for wool, but it\l"
	.string "gets along with nearly anybody.$"

PinestampRanch_EventScript_HowItWorks_Text_5:
# 480 "data/maps/PinestampRanch/scripts.pory"
	.string "It takes a day, and then it waits for\n"
	.string "you. The little one starts work two days\l"
	.string "after that. Or take the egg with you,\l"
	.string "and walk it yourself.$"

PinestampRanch_EventScript_HowItWorks_Text_6:
# 483 "data/maps/PinestampRanch/scripts.pory"
	.string "If you hire somebody, you choose what\n"
	.string "they do. Field hands pick, water and sow\l"
	.string "the same again. Stock hands see to the\l"
	.string "animals. Stall keepers sell for you on\l"
	.string "market days.\p"
	.string "They're not quite as good at it as you\n"
	.string "are, but they don't go wandering off\l"
	.string "round Tosa.$"

PinestampRanch_EventScript_HowItWorks_Text_7:
# 484 "data/maps/PinestampRanch/scripts.pory"
	.string "They're paid every market day, out of\n"
	.string "the account. If there isn't enough,\l"
	.string "they stay at home until there is.\l"
	.string "Nobody here works for nothing, but\l"
	.string "nobody walks out, either.$"

PinestampRanch_EventScript_HowItWorks_Text_8:
# 485 "data/maps/PinestampRanch/scripts.pory"
	.string "If there's a Ponyta or a Mudbray here\n"
	.string "that's old enough, you could have a\l"
	.string "driver, too. Changu Airport's cargo hall\l"
	.string "pays a quarter more than the market\l"
	.string "does. It doesn't do much for Pinestamp,\l"
	.string "though.$"

PinestampRanch_EventScript_HowItWorks_Text_9:
# 488 "data/maps/PinestampRanch/scripts.pory"
	.string "The town grows when you sell to it, hire\n"
	.string "from it, or help with something on its\l"
	.string "list. It never shrinks, so take your\l"
	.string "time.\p"
	.string "And if you sign a contract, put that\n"
	.string "much by. I'll hand it over when the\l"
	.string "market shuts, before anybody else can\l"
	.string "sell it.$"

PinestampRanch_EventScript_HowItWorks_Text_10:
# 489 "data/maps/PinestampRanch/scripts.pory"
	.string "With a ring, there'd be a show every\n"
	.string "other week. Good stars and a good brush\l"
	.string "go a long way, and so does knowing you.\l"
	.string "Tauros were born for it, if you ask me.$"

PinestampRanch_EventScript_Build_Text_0:
# 501 "data/maps/PinestampRanch/scripts.pory"
	.string "A bunkhouse, next to the barn? Three\n"
	.string "beds, a stove, and a door that shuts.\l"
	.string "You could have three people here at\l"
	.string "once.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_1:
# 503 "data/maps/PinestampRanch/scripts.pory"
	.string "A milking shed? We'd shear in there, as\n"
	.string "well. Everything would be in one place,\l"
	.string "so you could collect the lot in one go.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_2:
# 505 "data/maps/PinestampRanch/scripts.pory"
	.string "A bigger barn, past the hatchery?\n"
	.string "That'd make room for eighteen. And that\l"
	.string "really is as many as I can count.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_3:
# 507 "data/maps/PinestampRanch/scripts.pory"
	.string "A show ring! Pinestamp used to have a\n"
	.string "show every other week. We'd get a judge\l"
	.string "from Juran City, prizes, and people\l"
	.string "who'd pay more for our young ones.\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_4:
# 509 "data/maps/PinestampRanch/scripts.pory"
	.string "Another paddock? There's room to the\n"
	.string "west. Six more places, and a pond this\l"
	.string "time!\p"
	.string "It comes to ¥{STR_VAR_1}. Shall I\n"
	.string "start?$"

PinestampRanch_EventScript_Build_Text_5:
# 515 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. It isn't going anywhere.$"

PinestampRanch_EventScript_Build_Text_6:
# 522 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. It'll keep!$"

PinestampRanch_EventScript_Build_Text_7:
# 525 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! Stand back, and mind your toes.$"

PinestampRanch_EventScript_Build_Text_8:
# 542 "data/maps/PinestampRanch/scripts.pory"
	.string "The bunkhouse is built! There's room for\n"
	.string "three hands now.$"

PinestampRanch_EventScript_Build_Text_9:
# 544 "data/maps/PinestampRanch/scripts.pory"
	.string "The milking shed's ready! Everything\n"
	.string "can be collected there in one go.$"

PinestampRanch_EventScript_Build_Text_10:
# 546 "data/maps/PinestampRanch/scripts.pory"
	.string "The big barn is built! There's room for\n"
	.string "eighteen Pokémon now.$"

PinestampRanch_EventScript_Build_Text_11:
# 548 "data/maps/PinestampRanch/scripts.pory"
	.string "The show ring's ready! The sign beside\n"
	.string "it says when the next show is.$"

PinestampRanch_EventScript_Build_Text_12:
# 550 "data/maps/PinestampRanch/scripts.pory"
	.string "The second paddock's ready! There's\n"
	.string "room for six more now.$"

PinestampRanch_EventScript_Hands_Text_0:
# 568 "data/maps/PinestampRanch/scripts.pory"
	.string "Hire {STR_VAR_1}? It's ¥{STR_VAR_2} now and every\nmarket day, out of the account.$"

PinestampRanch_EventScript_Hands_Text_1:
# 575 "data/maps/PinestampRanch/scripts.pory"
	.string "Let {STR_VAR_1} go? You can always\n"
	.string "ask again.$"

PinestampRanch_EventScript_Hands_Text_2:
# 585 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went back to town.$"

PinestampRanch_EventScript_Hire_Text_0:
# 611 "data/maps/PinestampRanch/scripts.pory"
	.string "It didn't work out with {STR_VAR_1}\n"
	.string "just now.$"

PinestampRanch_EventScript_Hire_Text_1:
# 618 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} works at the ranch now!$"

PinestampRanch_EventScript_Hand_Text_0:
# 632 "data/maps/PinestampRanch/scripts.pory"
	.string "The beds are done for today. I was up\n"
	.string "before the Pidgey!\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_1:
# 634 "data/maps/PinestampRanch/scripts.pory"
	.string "They've been good as gold today. Well,\n"
	.string "nearly all of them.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_2:
# 636 "data/maps/PinestampRanch/scripts.pory"
	.string "I'm counting what's in the store before\n"
	.string "the next market.\p"
	.string "Is there anything you'd like done\n"
	.string "differently?$"

PinestampRanch_EventScript_Hand_Text_3:
# 639 "data/maps/PinestampRanch/scripts.pory"
	.string "Let me see$"

PinestampRanch_EventScript_Hand_Text_4:
# 639 "data/maps/PinestampRanch/scripts.pory"
	.string "No, thanks$"

PinestampRanch_EventScript_BuyHatchery_Text_0:
# 651 "data/maps/PinestampRanch/scripts.pory"
	.string "A hatchery? There's a spot west of the\n"
	.string "barn, by the trees. With a shed of its\l"
	.string "own, we could look after two pairs at\l"
	.string "once.\p"
	.string "It comes to ¥12,000. Shall I start?$"

PinestampRanch_EventScript_BuyHatchery_Text_1:
# 654 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. One pair's plenty to be\n"
	.string "going on with.$"

PinestampRanch_EventScript_BuyHatchery_Text_2:
# 664 "data/maps/PinestampRanch/scripts.pory"
	.string "Right! I've got the planks already. I\n"
	.string "was hoping you'd say that.$"

PinestampRanch_EventScript_BuyHatchery_Text_3:
# 679 "data/maps/PinestampRanch/scripts.pory"
	.string "The hatchery's built! There's room for\n"
	.string "two pairs now.$"

PinestampRanch_EventScript_Order_Text_0:
# 690 "data/maps/PinestampRanch/scripts.pory"
	.string "Nobody's asking for anybody just now.$"

PinestampRanch_EventScript_Order_Text_1:
# 696 "data/maps/PinestampRanch/scripts.pory"
	.string "Have we got one like that? You show me\n"
	.string "which.$"

PinestampRanch_EventScript_Order_Text_2:
# 702 "data/maps/PinestampRanch/scripts.pory"
	.string "No hurry! It'll stay up on the board\n"
	.string "until they find somebody else.$"

PinestampRanch_EventScript_Order_Text_3:
# 707 "data/maps/PinestampRanch/scripts.pory"
	.string "Hang on! {STR_VAR_1} is shiny! You\n"
	.string "might never see another. Really send\l"
	.string "it?$"

PinestampRanch_EventScript_Order_Text_4:
# 711 "data/maps/PinestampRanch/scripts.pory"
	.string "Phew. I'd have cried.$"

PinestampRanch_EventScript_Order_Text_5:
# 719 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1}, for {STR_VAR_3}?\n"
	.string "They'll pay ¥{STR_VAR_2}.$"

PinestampRanch_EventScript_Order_Text_6:
# 723 "data/maps/PinestampRanch/scripts.pory"
	.string "You won't get {STR_VAR_1} back, you\n"
	.string "know. Are you quite sure?$"

PinestampRanch_EventScript_Order_Text_7:
# 728 "data/maps/PinestampRanch/scripts.pory"
	.string "I don't blame you. {STR_VAR_1} can\n"
	.string "stay right here.$"

PinestampRanch_EventScript_Order_Text_8:
# 740 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} went off without a\n"
	.string "backward glance. It's going to be spoilt\l"
	.string "rotten.\p"
	.string "They paid ¥{STR_VAR_2}, and it's\n"
	.string "gone in the ranch's account.$"

PinestampRanch_EventScript_AskSend_Text_0:
# 747 "data/maps/PinestampRanch/scripts.pory"
	.string "Yes$"

PinestampRanch_EventScript_AskSend_Text_1:
# 747 "data/maps/PinestampRanch/scripts.pory"
	.string "No$"

PinestampRanch_EventScript_Egg_Text_0:
# 773 "data/maps/PinestampRanch/scripts.pory"
	.string "The egg's rocking about!\n"
	.string "It looks ready to hatch.$"

PinestampRanch_EventScript_Egg_Text_1:
# 775 "data/maps/PinestampRanch/scripts.pory"
	.string "Watch it hatch$"

PinestampRanch_EventScript_Egg_Text_2:
# 775 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the egg$"

PinestampRanch_EventScript_Egg_Text_3:
# 775 "data/maps/PinestampRanch/scripts.pory"
	.string "Leave it$"

PinestampRanch_EventScript_Egg_Text_4:
# 782 "data/maps/PinestampRanch/scripts.pory"
	.string "There's an egg, snug in the straw.\n"
	.string "It should hatch tomorrow.$"

PinestampRanch_EventScript_Egg_Text_5:
# 789 "data/maps/PinestampRanch/scripts.pory"
	.string "Clean straw, with a hollow in the middle.\n"
	.string "All it needs is an egg.$"

PinestampRanch_EventScript_Hatch_Text_0:
# 802 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has joined the herd! It\n"
	.string "can start work in two days' time.$"

PinestampRanch_EventScript_TakeEgg_Text_0:
# 811 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for an\n"
	.string "egg.$"

PinestampRanch_EventScript_TakeEgg_Text_1:
# 815 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} took the egg.\n"
	.string "It's lovely and warm.$"

PinestampRanch_EventScript_BuyFeed_Text_0:
# 824 "data/maps/PinestampRanch/scripts.pory"
	.string "There's {STR_VAR_1} in the bin. How\n"
	.string "much more would you like?$"

PinestampRanch_EventScript_BuyFeed_Text_1:
# 830 "data/maps/PinestampRanch/scripts.pory"
	.string "It's cheaper to grow it, anyway!$"

PinestampRanch_EventScript_BuyFeed_Text_2:
# 836 "data/maps/PinestampRanch/scripts.pory"
	.string "You're a bit short for that much, I'm\n"
	.string "afraid.$"

PinestampRanch_EventScript_BuyFeed_Text_3:
# 841 "data/maps/PinestampRanch/scripts.pory"
	.string "Straight in the bin with it! They'll be\n"
	.string "pleased.$"

PinestampRanch_EventScript_Loan_Text_0:
# 849 "data/maps/PinestampRanch/scripts.pory"
	.string "Payments left: {STR_VAR_1}. One\n"
	.string "goes out of the ranch's account each\l"
	.string "market day.\p"
	.string "Pay the rest off now, for\n"
	.string "¥{STR_VAR_2} from your purse?$"

PinestampRanch_EventScript_Loan_Text_1:
# 855 "data/maps/PinestampRanch/scripts.pory"
	.string "That's that! Every post in that fence\n"
	.string "is yours.$"

PinestampRanch_EventScript_Loan_Text_2:
# 857 "data/maps/PinestampRanch/scripts.pory"
	.string "Not quite enough. Never mind! A bit at a\n"
	.string "time does it.$"

PinestampRanch_EventScript_Loan_Text_3:
# 860 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. A bit at a time does it.$"

PinestampRanch_EventScript_Animal_Text_0:
# 930 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} gives you a long, hungry\n"
	.string "look.$"

PinestampRanch_EventScript_Animal_Text_1:
# 931 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more!\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_2:
# 932 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks proud of itself.\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_3:
# 933 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} sniffs at your pockets.\n"
	.string "It'd like something to eat.$"

PinestampRanch_EventScript_Animal_Text_4:
# 934 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} leans against you. It'd\n"
	.string "love a good brush.$"

PinestampRanch_EventScript_Animal_Text_5:
# 935 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is delighted to see you!$"

PinestampRanch_EventScript_Animal_Text_6:
# 936 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks quite at home\n"
	.string "here.$"

PinestampRanch_EventScript_SayCare_Text_0:
# 963 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has already eaten\n"
	.string "today. It doesn't want any more.$"

PinestampRanch_EventScript_SayCare_Text_1:
# 965 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is already as smooth as\n"
	.string "it's going to get today.$"

PinestampRanch_EventScript_SayCare_Text_2:
# 968 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty. Deng sells feed,\n"
	.string "or you can make your own from wheat.$"

PinestampRanch_EventScript_SayCare_Text_3:
# 970 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing to collect just now.$"

PinestampRanch_EventScript_SayCare_Text_4:
# 973 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the farm store.\n"
	.string "It'll have to wait.$"

PinestampRanch_EventScript_SayCare_Text_5:
# 976 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the Bag. It'll\n"
	.string "have to wait.$"

PinestampRanch_EventScript_SayCare_Text_6:
# 980 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} ate every last bit!$"

PinestampRanch_EventScript_SayCare_Text_7:
# 983 "data/maps/PinestampRanch/scripts.pory"
	.string "You gave {STR_VAR_1} a good brush.\n"
	.string "It wriggled with joy!$"

PinestampRanch_EventScript_SayCare_Text_8:
# 987 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}!$"

PinestampRanch_EventScript_SayCare_Text_9:
# 989 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}. There\n"
	.string "wasn't room for the rest.$"

PinestampRanch_EventScript_TakeAnimal_Text_0:
# 1000 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_TakeAnimal_Text_1:
# 1006 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along? You'll\n"
	.string "collect what it's made first, and\l"
	.string "anything that doesn't fit will be left\l"
	.string "behind.$"

PinestampRanch_EventScript_TakeAnimal_Text_2:
# 1008 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along with you?$"

PinestampRanch_EventScript_TakeAnimal_Text_3:
# 1019 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} joined your party!$"

PinestampRanch_EventScript_Place_Text_0:
# 1059 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and a few bits of hay\n"
	.string "floating in it.$"

PinestampRanch_EventScript_Place_Text_1:
# 1061 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay to nibble at between\n"
	.string "meals. Somebody's been using it as a\l"
	.string "pillow.$"

PinestampRanch_EventScript_Place_Text_2:
# 1063 "data/maps/PinestampRanch/scripts.pory"
	.string "A rain butt. It's nearly full. This is\n"
	.string "Pinestamp, after all.$"

PinestampRanch_EventScript_Place_Text_3:
# 1065 "data/maps/PinestampRanch/scripts.pory"
	.string "A stake with a bit of string on it.\n"
	.string "“Paddock goes here! Deng”$"

PinestampRanch_EventScript_Place_Text_4:
# 1067 "data/maps/PinestampRanch/scripts.pory"
	.string "A big old barn. You can hear Deng's\n"
	.string "broom has been busy, but there's nobody\l"
	.string "living here yet.$"

PinestampRanch_EventScript_Place_Text_5:
# 1075 "data/maps/PinestampRanch/scripts.pory"
	.string "“Hatchery. Quiet, please!”\n"
	.string "There's a little egg painted on it.$"

PinestampRanch_EventScript_Place_Text_6:
# 1083 "data/maps/PinestampRanch/scripts.pory"
	.string "“Bunkhouse. Boots off!”\n"
	.string "There's a little bed painted on it.$"

PinestampRanch_EventScript_Place_Text_7:
# 1085 "data/maps/PinestampRanch/scripts.pory"
	.string "Bales of hay. Deng's stacked them up\n"
	.string "like stairs, and swears it was an\l"
	.string "accident.$"

PinestampRanch_EventScript_Place_Text_8:
# 1089 "data/maps/PinestampRanch/scripts.pory"
	.string "A milk churn. It's cold to the touch, and\n"
	.string "shinier than anything else here.$"

PinestampRanch_EventScript_Place_Text_9:
# 1093 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and somebody's hoofprint\n"
	.string "on the rim.$"

PinestampRanch_EventScript_Place_Text_10:
# 1095 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay. It's the good stuff, from\n"
	.string "the top of the pile.$"

PinestampRanch_EventScript_Place_Text_11:
# 1097 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut this gate, too!”\n"
	.string "There isn't a gate here, either.$"

PinestampRanch_EventScript_Place_Text_12:
# 1099 "data/maps/PinestampRanch/scripts.pory"
	.string "The water's clear and cold. Something\n"
	.string "small and quick darts away.$"

PinestampRanch_EventScript_Place_Text_13:
# 1101 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut the gate!”\n"
	.string "There isn't a gate.$"

PinestampRanch_EventScript_Place_Text_14:
# 1103 "data/maps/PinestampRanch/scripts.pory"
	.string "A bale of hay, taller than you are.$"

PinestampRanch_EventScript_Shed_Text_0:
# 1114 "data/maps/PinestampRanch/scripts.pory"
	.string "The milking shed. The lights hum, and dim\n"
	.string "a bit whenever {STR_VAR_3} yawns.$"

PinestampRanch_EventScript_Shed_Text_1:
# 1116 "data/maps/PinestampRanch/scripts.pory"
	.string "The milking shed. There's a hand crank\n"
	.string "for the lights. A Mareep would be less\l"
	.string "trouble.$"

PinestampRanch_EventScript_Shed_Text_2:
# 1129 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for any of it! It can\n"
	.string "wait here until there is.$"

PinestampRanch_EventScript_Shed_Text_3:
# 1133 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} collected everything that\n"
	.string "was ready, all {STR_VAR_1} of it.$"

PinestampRanch_EventScript_Shed_Text_4:
# 1135 "data/maps/PinestampRanch/scripts.pory"
	.string "Well, nearly everything. There wasn't\n"
	.string "room for the rest, so it can wait here.$"

PinestampRanch_EventScript_FillBin_Text_0:
# 1143 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "There's none in the farm store to fill it\n"
	.string "up with. Deng sells it, or you can make it\l"
	.string "from wheat.$"

PinestampRanch_EventScript_FillBin_Text_1:
# 1146 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "Fill it up from the farm store? There's\n"
	.string "{STR_VAR_2} in there.$"

PinestampRanch_EventScript_FillBin_Text_2:
# 1150 "data/maps/PinestampRanch/scripts.pory"
	.string "The bin's already full to the brim.$"

PinestampRanch_EventScript_FillBin_Text_3:
# 1153 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed added to the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Sign_Text_0:
# 1162 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "Somebody's just wiped the moss off.$"

PinestampRanch_EventScript_Sign_Text_1:
# 1164 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "“{PLAYER} and Deng”$"

PinestampRanch_EventScript_OldSailor_Text_0:
# 1176 "data/maps/PinestampRanch/scripts.pory"
	.string "You found him, then? Ha! I knew he'd\n"
	.string "still be afloat. Here, I'll write the word\l"
	.string "down for you again.$"

PinestampRanch_EventScript_OldSailor_Text_1:
# 1178 "data/maps/PinestampRanch/scripts.pory"
	.string "Still here? I'd have thought you'd be\n"
	.string "halfway to Wavebreak Town by now.\l"
	.string "Forgotten the word, have you? Here.$"

PinestampRanch_EventScript_OldSailor_Text_2:
# 1182 "data/maps/PinestampRanch/scripts.pory"
	.string "Ahoy! You'll be the one with the ranch.\n"
	.string "And the Champion too, so they tell me in\l"
	.string "town.\p"
	.string "I've been walking inland for a week. I\n"
	.string "said I'd stop at the first place where\l"
	.string "nobody asked me what an anchor was.\l"
	.string "Your friend over there asked me what an\l"
	.string "anchor was.$"

PinestampRanch_EventScript_OldSailor_Text_3:
# 1183 "data/maps/PinestampRanch/scripts.pory"
	.string "Sixty years at sea, and I've battled in\n"
	.string "every port there is. I've never lost to a\l"
	.string "farmer, mind you.\p"
	.string "How about it? Have you got time for an\n"
	.string "old sailor?$"

PinestampRanch_EventScript_OldSailor_Text_4:
# 1185 "data/maps/PinestampRanch/scripts.pory"
	.string "No hurry. I've waited longer for a tide.$"

PinestampRanch_EventScript_OldSailor_Text_5:
# 1189 "data/maps/PinestampRanch/scripts.pory"
	.string "That's the spirit! Batten down your\n"
	.string "hens!$"

PinestampRanch_EventScript_OldSailor_Text_6:
# 1192 "data/maps/PinestampRanch/scripts.pory"
	.string "Well, that's me sunk. By a farmer!\p"
	.string "It's been a long time since anybody's\n"
	.string "done that. The last one was a shipmate\l"
	.string "of mine.$"

PinestampRanch_EventScript_OldSailor_Text_7:
# 1193 "data/maps/PinestampRanch/scripts.pory"
	.string "I used to sail with an old fella… last I\n"
	.string "saw him he said he was heading out to\l"
	.string "Wavebreak Town in the West.$"

PinestampRanch_EventScript_OldSailor_Text_8:
# 1194 "data/maps/PinestampRanch/scripts.pory"
	.string "If you ever see him, tell him this:$"

PinestampRanch_EventScript_OldSailorsWord_Text_0:
# 1206 "data/maps/PinestampRanch/scripts.pory"
	.string "He'll know who it's from. And if you\n"
	.string "forget it, come and find me. I like it\l"
	.string "here. It doesn't rock.$"

PinestampRanch_Text_FirstEgg::
# 897 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! It's Deng, at\n"
	.string "the ranch. We've got an egg! Our\l"
	.string "very first one!\p"
	.string "It's still warm. Come and see!\n"
	.string "Well, when you're passing.$"

PinestampRanch_Text_PairEgg::
# 901 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! There's an\n"
	.string "egg! Not one of Chansey's. This\l"
	.string "one's got somebody in it!\p"
	.string "Give it a day in the straw. I'll\n"
	.string "make it wait until you're here to\l"
	.string "see it hatch.$"

PinestampRanch_Text_NoFeed::
# 905 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. The feed bin's empty!\p"
	.string "They'll be all right, but\n"
	.string "nobody's going to make anything\l"
	.string "until there's something in it.\l"
	.string "Could you see to it?$"

PinestampRanch_Text_HandsUnpaid::
# 909 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. There wasn't enough in the\l"
	.string "account for the wages, so I've\l"
	.string "sent {STR_VAR_1} home.\p"
	.string "Pay some in when you can. The\n"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_LoanShort::
# 913 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng.\n"
	.string "There isn't enough in the\l"
	.string "ranch's account for the next\l"
	.string "payment on the loan.\p"
	.string "It's all right, they'll wait. But\n"
	.string "pay some in when you can! The\l"
	.string "books are on the shelf in your\l"
	.string "cottage, or ask me.$"

PinestampRanch_Text_StoreFull::
# 917 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng. The\n"
	.string "farm store's full of\l"
	.string "{STR_VAR_1}! There isn't\l"
	.string "room for any more.\p"
	.string "You'd better sell some before\n"
	.string "you pick or collect anything\l"
	.string "else.$"

PinestampRanch_Text_OldSailorDefeat::
# 1212 "data/maps/PinestampRanch/scripts.pory"
	.string "All hands lost!$"
