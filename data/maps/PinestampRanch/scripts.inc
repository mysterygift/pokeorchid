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
	callnative Ranch_CheckSpareFeed
# 73 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_12
PinestampRanch_EventScript_Deng_11:
# 76 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckCheese
# 77 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Deng_15
PinestampRanch_EventScript_Deng_14:
# 84 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
# 85 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_TO_DO
	goto_if_eq PinestampRanch_EventScript_Deng_18
# 88 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Tip
PinestampRanch_EventScript_Deng_17:
# 90 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 91 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 92 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Deng_22
# 98 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_3, 0
# 99 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_4, 1
# 100 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_7, 2
# 101 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_5, 3
# 102 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_6, MULTI_B_PRESSED
PinestampRanch_EventScript_Deng_21:
# 104 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 105 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 106 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_Deng_27
# 111 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_Deng_28
# 113 "data/maps/PinestampRanch/scripts.pory"
	case 2, PinestampRanch_EventScript_Deng_29
# 115 "data/maps/PinestampRanch/scripts.pory"
	case 3, PinestampRanch_EventScript_Deng_30
# 118 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_8
PinestampRanch_EventScript_Deng_25:
# 120 "data/maps/PinestampRanch/scripts.pory"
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
	msgbox PinestampRanch_EventScript_Deng_Text_0
	goto PinestampRanch_EventScript_Deng_11

PinestampRanch_EventScript_Deng_15:
# 78 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Deng_Text_1
# 79 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 80 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Deng_Text_2
# 81 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 82 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Deng_14

PinestampRanch_EventScript_Deng_18:
# 86 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Hint
	goto PinestampRanch_EventScript_Deng_17

PinestampRanch_EventScript_Deng_22:
# 93 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_3, 0
# 94 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_4, 1
# 95 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_5, 3
# 96 "data/maps/PinestampRanch/scripts.pory"
	dynmultipush PinestampRanch_EventScript_Deng_Text_6, MULTI_B_PRESSED
	goto PinestampRanch_EventScript_Deng_21

PinestampRanch_EventScript_Deng_27:
# 107 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 108 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 109 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Deng_28:
# 112 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_BuyFeed
	goto PinestampRanch_EventScript_Deng_25

PinestampRanch_EventScript_Deng_29:
# 114 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_Loan
	goto PinestampRanch_EventScript_Deng_25

PinestampRanch_EventScript_Deng_30:
# 116 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_HowItWorks
	goto PinestampRanch_EventScript_Deng_25


PinestampRanch_EventScript_OfferPaddock:
# 126 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_0
# 127 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 128 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_1
# 129 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 130 "data/maps/PinestampRanch/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampRanch_EventScript_OfferPaddock_Text_2, PinestampRanch_EventScript_OfferPaddock_Text_3, PinestampRanch_EventScript_OfferPaddock_Text_4
# 131 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 132 "data/maps/PinestampRanch/scripts.pory"
	case 0, PinestampRanch_EventScript_OfferPaddock_3
# 133 "data/maps/PinestampRanch/scripts.pory"
	case 1, PinestampRanch_EventScript_OfferPaddock_4
# 135 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 136 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_5
# 137 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

PinestampRanch_EventScript_OfferPaddock_1:
# 140 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 141 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_7
PinestampRanch_EventScript_OfferPaddock_6:
# 150 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 151 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_7
# 152 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 153 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 154 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 155 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 156 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 157 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 158 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 159 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_VITAL_THROW2
# 160 "data/maps/PinestampRanch/scripts.pory"
	delay 24
# 161 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_STRENGTH
# 162 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyPaddockHere
# 163 "data/maps/PinestampRanch/scripts.pory"
	delay 30
# 164 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 165 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 166 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_OfferPaddock_Text_8
# 167 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 168 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 169 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, TRUE
	return

PinestampRanch_EventScript_OfferPaddock_3:
# 132 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, FALSE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_4:
# 133 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_0x8004, TRUE
	goto PinestampRanch_EventScript_OfferPaddock_1

PinestampRanch_EventScript_OfferPaddock_7:
# 142 "data/maps/PinestampRanch/scripts.pory"
	checkmoney 20000
# 143 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_OfferPaddock_9
	goto PinestampRanch_EventScript_OfferPaddock_6

PinestampRanch_EventScript_OfferPaddock_9:
# 144 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 145 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_OfferPaddock_Text_6
# 146 "data/maps/PinestampRanch/scripts.pory"
	setvar VAR_RESULT, FALSE
	return


PinestampRanch_EventScript_Lessons:
# 175 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
PinestampRanch_EventScript_Lessons_2:
# 176 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_QUEST_DONE
	goto_if_eq PinestampRanch_EventScript_Lessons_3
	return

PinestampRanch_EventScript_Lessons_3:
# 177 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 178 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PADDOCK, PinestampRanch_EventScript_Lessons_7
# 187 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Lessons_8
# 194 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Lessons_9
# 206 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Lessons_10
# 220 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_Lessons_11
PinestampRanch_EventScript_Lessons_5:
# 230 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_NextLesson
# 231 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetQuest
	goto PinestampRanch_EventScript_Lessons_2

PinestampRanch_EventScript_Lessons_7:
# 179 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PADDOCK
# 180 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_0
# 181 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_1
# 182 "data/maps/PinestampRanch/scripts.pory"
	setflag FLAG_PINESTAMP_DENG_PHONE
# 183 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 184 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_2
# 185 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 186 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_8:
# 188 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_CARE
# 189 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_3
# 190 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 191 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_4
# 192 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 193 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_9:
# 195 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_PHONE
# 196 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_5
# 197 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveWeeksFeed
# 198 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_Lessons_12
# 201 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 202 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_7
# 203 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 204 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_10:
# 207 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_WOOL
# 208 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_8
# 209 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GiveRug
# 210 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 211 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_9
# 212 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 213 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 214 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_10
# 215 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnCushions
# 216 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 217 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_11
# 218 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 219 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_11:
# 221 "data/maps/PinestampRanch/scripts.pory"
	completequest QUEST_RANCH_FEED
# 222 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_12
# 223 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_LearnHay
# 224 "data/maps/PinestampRanch/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 225 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Lessons_Text_13
# 226 "data/maps/PinestampRanch/scripts.pory"
	waitfanfare
# 227 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 228 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_14
	goto PinestampRanch_EventScript_Lessons_5

PinestampRanch_EventScript_Lessons_12:
# 199 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Lessons_Text_6
	goto PinestampRanch_EventScript_Lessons_5


PinestampRanch_EventScript_NextLesson:
# 237 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_NextQuest
# 238 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 239 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_NextLesson_3
# 240 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_NextLesson_4
# 241 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_NextLesson_5
# 242 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_FEED, PinestampRanch_EventScript_NextLesson_6
PinestampRanch_EventScript_NextLesson_1:
	return

PinestampRanch_EventScript_NextLesson_3:
# 239 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_CARE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_4:
# 240 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_PHONE
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_5:
# 241 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_WOOL
	goto PinestampRanch_EventScript_NextLesson_1

PinestampRanch_EventScript_NextLesson_6:
# 242 "data/maps/PinestampRanch/scripts.pory"
	startquest QUEST_RANCH_FEED
	goto PinestampRanch_EventScript_NextLesson_1


PinestampRanch_EventScript_BringPair:
# 248 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_0
# 249 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 250 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 251 "data/maps/PinestampRanch/scripts.pory"
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
# 252 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 253 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BringPairHere
# 254 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 255 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_1
# 256 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BringPair_Text_2
	return


PinestampRanch_EventScript_Hint:
# 262 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 263 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_CARE, PinestampRanch_EventScript_Hint_3
# 270 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_PHONE, PinestampRanch_EventScript_Hint_4
# 272 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_QUEST_WOOL, PinestampRanch_EventScript_Hint_5
# 275 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_4
PinestampRanch_EventScript_Hint_1:
	return

PinestampRanch_EventScript_Hint_3:
# 264 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CheckPair
# 265 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampRanch_EventScript_Hint_8
# 269 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_1
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_4:
# 271 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_2
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_5:
# 273 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_3
	goto PinestampRanch_EventScript_Hint_1

PinestampRanch_EventScript_Hint_8:
# 266 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Hint_Text_0
	return


PinestampRanch_EventScript_Tip:
# 282 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTip
# 283 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 284 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NOBODY, PinestampRanch_EventScript_Tip_3
# 286 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_NO_FEED, PinestampRanch_EventScript_Tip_4
# 288 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_HUNGRY, PinestampRanch_EventScript_Tip_5
# 290 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_FULL, PinestampRanch_EventScript_Tip_6
# 292 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_LOW_FEED, PinestampRanch_EventScript_Tip_7
# 294 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_READY, PinestampRanch_EventScript_Tip_8
# 296 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_TIP_BRUSH, PinestampRanch_EventScript_Tip_9
# 299 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_7
PinestampRanch_EventScript_Tip_1:
	return

PinestampRanch_EventScript_Tip_3:
# 285 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_0
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_4:
# 287 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_1
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_5:
# 289 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_2
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_6:
# 291 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_3
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_7:
# 293 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_4
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_8:
# 295 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_5
	goto PinestampRanch_EventScript_Tip_1

PinestampRanch_EventScript_Tip_9:
# 297 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Tip_Text_6
	goto PinestampRanch_EventScript_Tip_1


PinestampRanch_EventScript_HowItWorks:
# 305 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_0
# 306 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_1
# 307 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_2
# 308 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_HowItWorks_Text_3
	return


PinestampRanch_EventScript_BuyFeed:
# 313 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 314 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 315 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_BuyFeed_Text_0
# 316 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 317 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushFeedAmounts
# 318 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 319 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampRanch_EventScript_BuyFeed_2
# 324 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_BuyFeedHere
# 325 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_NO_MONEY
	goto_if_eq PinestampRanch_EventScript_BuyFeed_5
# 330 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 331 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 332 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_3
# 333 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_BuyFeed_2:
# 320 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 321 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_1
	return

PinestampRanch_EventScript_BuyFeed_5:
# 326 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
# 327 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_BuyFeed_Text_2
	return


PinestampRanch_EventScript_Loan:
# 338 "data/maps/PinestampRanch/scripts.pory"
	showmoneybox 17, 0
# 339 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetLoan
# 340 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_0, MSGBOX_YESNO
# 341 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_Loan_2
# 351 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_3
PinestampRanch_EventScript_Loan_1:
# 353 "data/maps/PinestampRanch/scripts.pory"
	hidemoneybox
	return

PinestampRanch_EventScript_Loan_2:
# 342 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PayLoanHere
# 343 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_BUY_DONE
	goto_if_eq PinestampRanch_EventScript_Loan_5
# 348 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_2
	goto PinestampRanch_EventScript_Loan_1

PinestampRanch_EventScript_Loan_5:
# 344 "data/maps/PinestampRanch/scripts.pory"
	updatemoneybox
# 345 "data/maps/PinestampRanch/scripts.pory"
	playse SE_SHOP
# 346 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Loan_Text_1
	goto PinestampRanch_EventScript_Loan_1


PinestampRanch_EventScript_DengRings::
# 360 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 361 "data/maps/PinestampRanch/scripts.pory"
	playse SE_POKENAV_CALL
# 362 "data/maps/PinestampRanch/scripts.pory"
	waitse
# 363 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8004
# 364 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_FIRST_EGG, PinestampRanch_EventScript_DengRings_3
# 365 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_NEWS_NO_FEED, PinestampRanch_EventScript_DengRings_4
# 366 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_StoreFull
PinestampRanch_EventScript_DengRings_1:
# 368 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 369 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 370 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_DengRings_3:
# 364 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_FirstEgg
	goto PinestampRanch_EventScript_DengRings_1

PinestampRanch_EventScript_DengRings_4:
# 365 "data/maps/PinestampRanch/scripts.pory"
	pokenavcall PinestampRanch_Text_NoFeed
	goto PinestampRanch_EventScript_DengRings_1


PinestampRanch_EventScript_Animal::
# 389 "data/maps/PinestampRanch/scripts.pory"
	lock
# 390 "data/maps/PinestampRanch/scripts.pory"
	faceplayer
# 391 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetAnimal
# 392 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 393 "data/maps/PinestampRanch/scripts.pory"
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
# 394 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_0x8009
# 395 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HUNGRY, PinestampRanch_EventScript_Animal_3
# 396 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_FULL, PinestampRanch_EventScript_Animal_4
# 397 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_READY, PinestampRanch_EventScript_Animal_5
# 398 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_FEED, PinestampRanch_EventScript_Animal_6
# 399 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_WANTS_BRUSH, PinestampRanch_EventScript_Animal_7
# 400 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_REMARK_HAPPY, PinestampRanch_EventScript_Animal_8
# 401 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_6
PinestampRanch_EventScript_Animal_1:
# 403 "data/maps/PinestampRanch/scripts.pory"
	waitmoncry
# 404 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 405 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 406 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampRanch_EventScript_Animal_11:
# 407 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampRanch_EventScript_Animal_12
# 418 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 419 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_Animal_3:
# 395 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_0
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_4:
# 396 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_1
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_5:
# 397 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_2
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_6:
# 398 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_3
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_7:
# 399 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_4
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_8:
# 400 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_Animal_Text_5
	goto PinestampRanch_EventScript_Animal_1

PinestampRanch_EventScript_Animal_12:
# 408 "data/maps/PinestampRanch/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
# 409 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_TAKE
	goto_if_eq PinestampRanch_EventScript_Animal_15
PinestampRanch_EventScript_Animal_14:
# 412 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_CareForHere
# 413 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_SayCare
# 414 "data/maps/PinestampRanch/scripts.pory"
	waitmessage
# 415 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_PushCareMenu
# 416 "data/maps/PinestampRanch/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampRanch_EventScript_Animal_11

PinestampRanch_EventScript_Animal_15:
# 410 "data/maps/PinestampRanch/scripts.pory"
	goto PinestampRanch_EventScript_TakeAnimal
	goto PinestampRanch_EventScript_Animal_14


PinestampRanch_EventScript_SayCare:
# 425 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 426 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_ALREADY, PinestampRanch_EventScript_SayCare_3
# 432 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NO_FEED, PinestampRanch_EventScript_SayCare_4
# 434 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_NOTHING, PinestampRanch_EventScript_SayCare_5
# 436 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_STORE_FULL, PinestampRanch_EventScript_SayCare_6
# 439 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_CARE_BAG_FULL, PinestampRanch_EventScript_SayCare_7
# 443 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_12
# 446 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_BRUSH
	goto_if_eq PinestampRanch_EventScript_SayCare_13
# 450 "data/maps/PinestampRanch/scripts.pory"
	playse SE_PIN
# 451 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_SayCare_17
# 454 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_9
PinestampRanch_EventScript_SayCare_1:
	return

PinestampRanch_EventScript_SayCare_3:
# 427 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8007, RANCH_CARE_FEED
	goto_if_eq PinestampRanch_EventScript_SayCare_9
# 430 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_1
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_4:
# 433 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_2
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_5:
# 435 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_3
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_6:
# 437 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 438 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_4
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_7:
# 440 "data/maps/PinestampRanch/scripts.pory"
	playse SE_FAILURE
# 441 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_5
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_9:
# 428 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_0
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_12:
# 444 "data/maps/PinestampRanch/scripts.pory"
	playse SE_USE_ITEM
# 445 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_6
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_13:
# 447 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_CHARM
# 448 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_7
	goto PinestampRanch_EventScript_SayCare_1

PinestampRanch_EventScript_SayCare_17:
# 452 "data/maps/PinestampRanch/scripts.pory"
	message PinestampRanch_EventScript_SayCare_Text_8
	goto PinestampRanch_EventScript_SayCare_1


PinestampRanch_EventScript_TakeAnimal:
# 463 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetTake
# 464 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, RANCH_PARTY_FULL
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_2
# 470 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_5
# 473 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_2, MSGBOX_YESNO
PinestampRanch_EventScript_TakeAnimal_4:
# 475 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_TakeAnimal_9
PinestampRanch_EventScript_TakeAnimal_8:
# 486 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 487 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_2:
# 465 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_0
# 466 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 467 "data/maps/PinestampRanch/scripts.pory"
	release
	end

PinestampRanch_EventScript_TakeAnimal_5:
# 471 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_1, MSGBOX_YESNO
	goto PinestampRanch_EventScript_TakeAnimal_4

PinestampRanch_EventScript_TakeAnimal_9:
# 476 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 477 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 478 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_TakeHere
# 479 "data/maps/PinestampRanch/scripts.pory"
	removeobject VAR_LAST_TALKED
# 480 "data/maps/PinestampRanch/scripts.pory"
	callnative UpdateFollowingPokemon
# 481 "data/maps/PinestampRanch/scripts.pory"
	playse SE_BALL_OPEN
# 482 "data/maps/PinestampRanch/scripts.pory"
	delay 16
# 483 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 484 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_TakeAnimal_Text_3
	goto PinestampRanch_EventScript_TakeAnimal_8


PinestampRanch_EventScript_OpenHerd:
# 494 "data/maps/PinestampRanch/scripts.pory"
	fadescreen FADE_TO_BLACK
# 495 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_OpenHerdScreen
# 496 "data/maps/PinestampRanch/scripts.pory"
	waitstate
	return


PinestampRanch_EventScript_Place::
# 501 "data/maps/PinestampRanch/scripts.pory"
	lockall
# 502 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetPlace
# 503 "data/maps/PinestampRanch/scripts.pory"
	switch VAR_RESULT
# 504 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BARN, PinestampRanch_EventScript_Place_3
# 508 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_BIN, PinestampRanch_EventScript_Place_4
# 510 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_TROUGH, PinestampRanch_EventScript_Place_5
# 512 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_HAY, PinestampRanch_EventScript_Place_6
# 514 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_RAIN_BUTT, PinestampRanch_EventScript_Place_7
# 516 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_MARKER, PinestampRanch_EventScript_Place_8
# 518 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SHUT_BARN, PinestampRanch_EventScript_Place_9
# 520 "data/maps/PinestampRanch/scripts.pory"
	case RANCH_PLACE_SIGN, PinestampRanch_EventScript_Place_10
# 523 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_6
PinestampRanch_EventScript_Place_1:
# 525 "data/maps/PinestampRanch/scripts.pory"
	closemessage
# 526 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_3:
# 505 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_OpenHerd
# 506 "data/maps/PinestampRanch/scripts.pory"
	releaseall
	end

PinestampRanch_EventScript_Place_4:
# 509 "data/maps/PinestampRanch/scripts.pory"
	call PinestampRanch_EventScript_FillBin
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_5:
# 511 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_0
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_6:
# 513 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_1
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_7:
# 515 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_2
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_8:
# 517 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_3
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_9:
# 519 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_4
	goto PinestampRanch_EventScript_Place_1

PinestampRanch_EventScript_Place_10:
# 521 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Place_Text_5
	goto PinestampRanch_EventScript_Place_1


PinestampRanch_EventScript_FillBin:
# 531 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetFeed
# 532 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_2
# 536 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_1, MSGBOX_YESNO
# 537 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampRanch_EventScript_FillBin_5
PinestampRanch_EventScript_FillBin_4:
	return

PinestampRanch_EventScript_FillBin_2:
# 533 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_0
	return

PinestampRanch_EventScript_FillBin_5:
# 538 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_FillBinHere
# 539 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampRanch_EventScript_FillBin_7
# 542 "data/maps/PinestampRanch/scripts.pory"
	playse SE_M_SAND_ATTACK
# 543 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_3
	goto PinestampRanch_EventScript_FillBin_4

PinestampRanch_EventScript_FillBin_7:
# 540 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_FillBin_Text_2
	goto PinestampRanch_EventScript_FillBin_4


PinestampRanch_EventScript_Sign::
# 550 "data/maps/PinestampRanch/scripts.pory"
	callnative Ranch_GetState
# 551 "data/maps/PinestampRanch/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampRanch_EventScript_Sign_2
# 554 "data/maps/PinestampRanch/scripts.pory"
	msgbox PinestampRanch_EventScript_Sign_Text_1, MSGBOX_SIGN
PinestampRanch_EventScript_Sign_1:
	end

PinestampRanch_EventScript_Sign_2:
# 552 "data/maps/PinestampRanch/scripts.pory"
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
# 74 "data/maps/PinestampRanch/scripts.pory"
	.string "Nothing in the bin, nothing in the store,\n"
	.string "and nothing in your purse? We've all\l"
	.string "been there.\p"
	.string "I've put some of my own feed in. Sell\n"
	.string "something before it runs out!$"

PinestampRanch_EventScript_Deng_Text_1:
# 78 "data/maps/PinestampRanch/scripts.pory"
	.string "Now that we've got milk, do you know how\n"
	.string "to make cheese?\p"
	.string "It's two pails to a cheese, and you'll\n"
	.string "want a kitchen. Don't hurry it. That's\l"
	.string "the only trick there is.$"

PinestampRanch_EventScript_Deng_Text_2:
# 80 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make farm\n"
	.string "cheese!$"

PinestampRanch_EventScript_Deng_Text_3:
# 93 "data/maps/PinestampRanch/scripts.pory"
	.string "The herd$"

PinestampRanch_EventScript_Deng_Text_4:
# 94 "data/maps/PinestampRanch/scripts.pory"
	.string "Buy feed$"

PinestampRanch_EventScript_Deng_Text_5:
# 95 "data/maps/PinestampRanch/scripts.pory"
	.string "How it works$"

PinestampRanch_EventScript_Deng_Text_6:
# 96 "data/maps/PinestampRanch/scripts.pory"
	.string "Goodbye$"

PinestampRanch_EventScript_Deng_Text_7:
# 100 "data/maps/PinestampRanch/scripts.pory"
	.string "The loan$"

PinestampRanch_EventScript_Deng_Text_8:
# 118 "data/maps/PinestampRanch/scripts.pory"
	.string "Right, then. Back to work!$"

PinestampRanch_EventScript_OfferPaddock_Text_0:
# 126 "data/maps/PinestampRanch/scripts.pory"
	.string "Would you look at it! The barn's still\n"
	.string "standing. A bit of paint and it'll be as\l"
	.string "good as new.\p"
	.string "What we haven't got is a fence. And\n"
	.string "without a fence, what you've got isn't a\l"
	.string "ranch. It's a view.$"

PinestampRanch_EventScript_OfferPaddock_Text_1:
# 128 "data/maps/PinestampRanch/scripts.pory"
	.string "A paddock for six Pokémon comes to\n"
	.string "¥20,000.\p"
	.string "Or the bank will lend it to us: ¥1,100\n"
	.string "each market day, twenty times over. If\l"
	.string "you're short one week, they'll wait.$"

PinestampRanch_EventScript_OfferPaddock_Text_2:
# 130 "data/maps/PinestampRanch/scripts.pory"
	.string "Pay ¥20,000$"

PinestampRanch_EventScript_OfferPaddock_Text_3:
# 130 "data/maps/PinestampRanch/scripts.pory"
	.string "Take the loan$"

PinestampRanch_EventScript_OfferPaddock_Text_4:
# 130 "data/maps/PinestampRanch/scripts.pory"
	.string "Not yet$"

PinestampRanch_EventScript_OfferPaddock_Text_5:
# 136 "data/maps/PinestampRanch/scripts.pory"
	.string "No rush. I'll get on with the barn. Bring\n"
	.string "some Pokémon to look at next time, will\l"
	.string "you?$"

PinestampRanch_EventScript_OfferPaddock_Text_6:
# 145 "data/maps/PinestampRanch/scripts.pory"
	.string "Ah. You're a bit short. There's always\n"
	.string "the loan, if you'd like to start today.$"

PinestampRanch_EventScript_OfferPaddock_Text_7:
# 151 "data/maps/PinestampRanch/scripts.pory"
	.string "Then let's get some posts in the\n"
	.string "ground! Mind your feet.$"

PinestampRanch_EventScript_OfferPaddock_Text_8:
# 166 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER}'s first paddock!$"

PinestampRanch_EventScript_Lessons_Text_0:
# 180 "data/maps/PinestampRanch/scripts.pory"
	.string "A field of your own! And you've got me,\n"
	.string "too. I'll see that everybody gets their\l"
	.string "breakfast, up to six of them, as long as\l"
	.string "there's feed in the bin.$"

PinestampRanch_EventScript_Lessons_Text_1:
# 181 "data/maps/PinestampRanch/scripts.pory"
	.string "Here, take my number. If you're ever far\n"
	.string "away and wondering how they're all\l"
	.string "doing, just call.$"

PinestampRanch_EventScript_Lessons_Text_2:
# 184 "data/maps/PinestampRanch/scripts.pory"
	.string "Deng was added to the Rotom Phone's\n"
	.string "contacts!$"

PinestampRanch_EventScript_Lessons_Text_3:
# 189 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed, and look how they follow\n"
	.string "you about! They've made up their minds.\p"
	.string "Those two are yours now. Look after\n"
	.string "each other!$"

PinestampRanch_EventScript_Lessons_Text_4:
# 191 "data/maps/PinestampRanch/scripts.pory"
	.string "The pair of Wooloo are {PLAYER}'s now!$"

PinestampRanch_EventScript_Lessons_Text_5:
# 196 "data/maps/PinestampRanch/scripts.pory"
	.string "You rang! It's nice to know somebody's\n"
	.string "thinking of us.\p"
	.string "I've had a delivery, by the way. There\n"
	.string "was a bit too much, so I've put it in\l"
	.string "your bin.$"

PinestampRanch_EventScript_Lessons_Text_6:
# 199 "data/maps/PinestampRanch/scripts.pory"
	.string "Or I would have, but the bin's full! You\n"
	.string "hardly need it, do you?$"

PinestampRanch_EventScript_Lessons_Text_7:
# 202 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed put in the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Lessons_Text_8:
# 208 "data/maps/PinestampRanch/scripts.pory"
	.string "You sold it! The florist's been after\n"
	.string "wool like that for years.\p"
	.string "I made something out of the first bit\n"
	.string "we combed. It's for your cottage.$"

PinestampRanch_EventScript_Lessons_Text_9:
# 211 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} received a Wool Rug! It's in\n"
	.string "the cottage's furniture catalogue.$"

PinestampRanch_EventScript_Lessons_Text_10:
# 214 "data/maps/PinestampRanch/scripts.pory"
	.string "And if you've wool to spare, stuff a\n"
	.string "cushion with it. Three fleeces each, at\l"
	.string "your work table. They sell for a good bit\l"
	.string "more than the wool does.$"

PinestampRanch_EventScript_Lessons_Text_11:
# 217 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make a wool\n"
	.string "cushion!$"

PinestampRanch_EventScript_Lessons_Text_12:
# 222 "data/maps/PinestampRanch/scripts.pory"
	.string "You made your own feed! That's it.\n"
	.string "That's the whole secret. The farm feeds\l"
	.string "the ranch, and the ranch pays for the\l"
	.string "farm.\p"
	.string "Try this, next time. A few carrots in\n"
	.string "with the wheat, and it goes more than\l"
	.string "twice as far.$"

PinestampRanch_EventScript_Lessons_Text_13:
# 225 "data/maps/PinestampRanch/scripts.pory"
	.string "{PLAYER} learned how to make better\n"
	.string "hay!$"

PinestampRanch_EventScript_Lessons_Text_14:
# 228 "data/maps/PinestampRanch/scripts.pory"
	.string "I don't think there's much more I can\n"
	.string "teach you about keeping them. Bring me\l"
	.string "some new faces for the paddock!$"

PinestampRanch_EventScript_BringPair_Text_0:
# 248 "data/maps/PinestampRanch/scripts.pory"
	.string "Wait there a minute. I've got two\n"
	.string "friends for you to meet.$"

PinestampRanch_EventScript_BringPair_Text_1:
# 255 "data/maps/PinestampRanch/scripts.pory"
	.string "There! Two Wooloo. I brought them with\n"
	.string "me. You won't find any in the wild around\l"
	.string "here.\p"
	.string "Give them both some feed and a good\n"
	.string "brush, on the same day, and we'll see\l"
	.string "what they make of you.$"

PinestampRanch_EventScript_BringPair_Text_2:
# 256 "data/maps/PinestampRanch/scripts.pory"
	.string "I've put a bit of feed in the bin to\n"
	.string "start you off.$"

PinestampRanch_EventScript_Hint_Text_0:
# 266 "data/maps/PinestampRanch/scripts.pory"
	.string "I've got two friends for you to meet,\n"
	.string "but there isn't room for them both!\l"
	.string "Take somebody along with you, and then\l"
	.string "come and see me.$"

PinestampRanch_EventScript_Hint_Text_1:
# 269 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed both the Wooloo and brush them, on\n"
	.string "the same day. Just go into the paddock\l"
	.string "and say hello to them.$"

PinestampRanch_EventScript_Hint_Text_2:
# 271 "data/maps/PinestampRanch/scripts.pory"
	.string "Next time you're out of town, give me a\n"
	.string "ring. It's in your Rotom Phone, under\l"
	.string "CALL. I'll tell you how they all are.$"

PinestampRanch_EventScript_Hint_Text_3:
# 273 "data/maps/PinestampRanch/scripts.pory"
	.string "Wool next! When there's a fleece ready,\n"
	.string "collect it, then take it to the florist\l"
	.string "on market day. Wednesdays and\l"
	.string "Saturdays, mind.$"

PinestampRanch_EventScript_Hint_Text_4:
# 275 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed's only wheat, you know. If you grow\n"
	.string "some, you can make your own at the work\l"
	.string "table in your cottage.$"

PinestampRanch_EventScript_Tip_Text_0:
# 285 "data/maps/PinestampRanch/scripts.pory"
	.string "It's a bit quiet, isn't it? Leave a\n"
	.string "Pokémon or two here. Anything woolly,\l"
	.string "milky or good at laying eggs!$"

PinestampRanch_EventScript_Tip_Text_1:
# 287 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty! Nobody makes\n"
	.string "anything on an empty stomach.$"

PinestampRanch_EventScript_Tip_Text_2:
# 289 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} didn't get anything to\n"
	.string "eat yesterday. Go and see to that\l"
	.string "first, would you?$"

PinestampRanch_EventScript_Tip_Text_3:
# 291 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more! Go\n"
	.string "and collect it, or it'll go to waste.$"

PinestampRanch_EventScript_Tip_Text_4:
# 293 "data/maps/PinestampRanch/scripts.pory"
	.string "We're nearly out of feed. I'd top the bin\n"
	.string "up if I were you.$"

PinestampRanch_EventScript_Tip_Text_5:
# 295 "data/maps/PinestampRanch/scripts.pory"
	.string "Ready for you to collect:\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_Tip_Text_6:
# 297 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} hasn't had a brush\n"
	.string "today. The better they know you, the\l"
	.string "more they make!$"

PinestampRanch_EventScript_Tip_Text_7:
# 299 "data/maps/PinestampRanch/scripts.pory"
	.string "Fed, brushed and happy, the lot of them.\n"
	.string "You've a gift for this.$"

PinestampRanch_EventScript_HowItWorks_Text_0:
# 305 "data/maps/PinestampRanch/scripts.pory"
	.string "Bring me Pokémon that like farm life.\n"
	.string "Wooloo and Mareep for wool, Miltank and\l"
	.string "Skiddo for milk, Chansey for eggs.\p"
	.string "Combee make Honey, and Lechonk dig up\n"
	.string "mushrooms. Those go straight into your\l"
	.string "Bag.$"

PinestampRanch_EventScript_HowItWorks_Text_1:
# 306 "data/maps/PinestampRanch/scripts.pory"
	.string "Tell me at the barn who's staying and\n"
	.string "who's going. They're still yours, and you\l"
	.string "can take them along whenever you like.\l"
	.string "Nothing about them changes, except\l"
	.string "that they'll know you better.$"

PinestampRanch_EventScript_HowItWorks_Text_2:
# 307 "data/maps/PinestampRanch/scripts.pory"
	.string "Each of them eats one feed a day, out\n"
	.string "of the bin. I'll feed six for you. Brush\l"
	.string "them when you can!\p"
	.string "A hungry one doesn't make anything, and\n"
	.string "sulks a bit. But it won't run off.$"

PinestampRanch_EventScript_HowItWorks_Text_3:
# 308 "data/maps/PinestampRanch/scripts.pory"
	.string "The stars are how good they are at it.\n"
	.string "They're born with some of that, and the\l"
	.string "rest is how well they know you.\p"
	.string "A Lillipup or a Growlithe is worth\n"
	.string "having, too. With one of those about,\l"
	.string "you can collect from everybody at once.$"

PinestampRanch_EventScript_BuyFeed_Text_0:
# 315 "data/maps/PinestampRanch/scripts.pory"
	.string "There's {STR_VAR_1} in the bin. How\n"
	.string "much more would you like?$"

PinestampRanch_EventScript_BuyFeed_Text_1:
# 321 "data/maps/PinestampRanch/scripts.pory"
	.string "It's cheaper to grow it, anyway!$"

PinestampRanch_EventScript_BuyFeed_Text_2:
# 327 "data/maps/PinestampRanch/scripts.pory"
	.string "You're a bit short for that much, I'm\n"
	.string "afraid.$"

PinestampRanch_EventScript_BuyFeed_Text_3:
# 332 "data/maps/PinestampRanch/scripts.pory"
	.string "Straight in the bin with it! They'll be\n"
	.string "pleased.$"

PinestampRanch_EventScript_Loan_Text_0:
# 340 "data/maps/PinestampRanch/scripts.pory"
	.string "Payments left: {STR_VAR_1}. One\n"
	.string "goes out of your purse each market day.\p"
	.string "Pay the rest off now, for\n"
	.string "¥{STR_VAR_2}?$"

PinestampRanch_EventScript_Loan_Text_1:
# 346 "data/maps/PinestampRanch/scripts.pory"
	.string "That's that! Every post in that fence\n"
	.string "is yours.$"

PinestampRanch_EventScript_Loan_Text_2:
# 348 "data/maps/PinestampRanch/scripts.pory"
	.string "Not quite enough. Never mind! A bit at a\n"
	.string "time does it.$"

PinestampRanch_EventScript_Loan_Text_3:
# 351 "data/maps/PinestampRanch/scripts.pory"
	.string "Fair enough. A bit at a time does it.$"

PinestampRanch_EventScript_Animal_Text_0:
# 395 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} gives you a long, hungry\n"
	.string "look.$"

PinestampRanch_EventScript_Animal_Text_1:
# 396 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} can't carry any more!\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_2:
# 397 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks proud of itself.\n"
	.string "Ready to collect: {STR_VAR_2}.$"

PinestampRanch_EventScript_Animal_Text_3:
# 398 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} sniffs at your pockets.\n"
	.string "It'd like something to eat.$"

PinestampRanch_EventScript_Animal_Text_4:
# 399 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} leans against you. It'd\n"
	.string "love a good brush.$"

PinestampRanch_EventScript_Animal_Text_5:
# 400 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is delighted to see you!$"

PinestampRanch_EventScript_Animal_Text_6:
# 401 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} looks quite at home\n"
	.string "here.$"

PinestampRanch_EventScript_SayCare_Text_0:
# 428 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} has already eaten\n"
	.string "today. It doesn't want any more.$"

PinestampRanch_EventScript_SayCare_Text_1:
# 430 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} is already as smooth as\n"
	.string "it's going to get today.$"

PinestampRanch_EventScript_SayCare_Text_2:
# 433 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin's empty. Deng sells feed,\n"
	.string "or you can make your own from wheat.$"

PinestampRanch_EventScript_SayCare_Text_3:
# 435 "data/maps/PinestampRanch/scripts.pory"
	.string "There's nothing to collect just now.$"

PinestampRanch_EventScript_SayCare_Text_4:
# 438 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the farm store.\n"
	.string "It'll have to wait.$"

PinestampRanch_EventScript_SayCare_Text_5:
# 441 "data/maps/PinestampRanch/scripts.pory"
	.string "There's no room for it in the Bag. It'll\n"
	.string "have to wait.$"

PinestampRanch_EventScript_SayCare_Text_6:
# 445 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} ate every last bit!$"

PinestampRanch_EventScript_SayCare_Text_7:
# 448 "data/maps/PinestampRanch/scripts.pory"
	.string "You gave {STR_VAR_1} a good brush.\n"
	.string "It wriggled with joy!$"

PinestampRanch_EventScript_SayCare_Text_8:
# 452 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}!$"

PinestampRanch_EventScript_SayCare_Text_9:
# 454 "data/maps/PinestampRanch/scripts.pory"
	.string "You collected {STR_VAR_2}. There\n"
	.string "wasn't room for the rest.$"

PinestampRanch_EventScript_TakeAnimal_Text_0:
# 465 "data/maps/PinestampRanch/scripts.pory"
	.string "Your party's full. There's no room for\n"
	.string "{STR_VAR_1}.$"

PinestampRanch_EventScript_TakeAnimal_Text_1:
# 471 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along? You'll\n"
	.string "collect what it's made first, and\l"
	.string "anything that doesn't fit will be left\l"
	.string "behind.$"

PinestampRanch_EventScript_TakeAnimal_Text_2:
# 473 "data/maps/PinestampRanch/scripts.pory"
	.string "Take {STR_VAR_1} along with you?$"

PinestampRanch_EventScript_TakeAnimal_Text_3:
# 484 "data/maps/PinestampRanch/scripts.pory"
	.string "{STR_VAR_1} joined your party!$"

PinestampRanch_EventScript_Place_Text_0:
# 511 "data/maps/PinestampRanch/scripts.pory"
	.string "Fresh water, and a few bits of hay\n"
	.string "floating in it.$"

PinestampRanch_EventScript_Place_Text_1:
# 513 "data/maps/PinestampRanch/scripts.pory"
	.string "A rack of hay to nibble at between\n"
	.string "meals. Somebody's been using it as a\l"
	.string "pillow.$"

PinestampRanch_EventScript_Place_Text_2:
# 515 "data/maps/PinestampRanch/scripts.pory"
	.string "A rain butt. It's nearly full. This is\n"
	.string "Pinestamp, after all.$"

PinestampRanch_EventScript_Place_Text_3:
# 517 "data/maps/PinestampRanch/scripts.pory"
	.string "A stake with a bit of string on it.\n"
	.string "“Paddock goes here! Deng”$"

PinestampRanch_EventScript_Place_Text_4:
# 519 "data/maps/PinestampRanch/scripts.pory"
	.string "A big old barn. You can hear Deng's\n"
	.string "broom has been busy, but there's nobody\l"
	.string "living here yet.$"

PinestampRanch_EventScript_Place_Text_5:
# 521 "data/maps/PinestampRanch/scripts.pory"
	.string "“Please shut the gate!”\n"
	.string "There isn't a gate.$"

PinestampRanch_EventScript_Place_Text_6:
# 523 "data/maps/PinestampRanch/scripts.pory"
	.string "A bale of hay, taller than you are.$"

PinestampRanch_EventScript_FillBin_Text_0:
# 533 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "There's none in the farm store to fill it\n"
	.string "up with. Deng sells it, or you can make it\l"
	.string "from wheat.$"

PinestampRanch_EventScript_FillBin_Text_1:
# 536 "data/maps/PinestampRanch/scripts.pory"
	.string "The feed bin. There's {STR_VAR_1} in\n"
	.string "it.\p"
	.string "Fill it up from the farm store? There's\n"
	.string "{STR_VAR_2} in there.$"

PinestampRanch_EventScript_FillBin_Text_2:
# 540 "data/maps/PinestampRanch/scripts.pory"
	.string "The bin's already full to the brim.$"

PinestampRanch_EventScript_FillBin_Text_3:
# 543 "data/maps/PinestampRanch/scripts.pory"
	.string "Feed added to the bin: {STR_VAR_1}.$"

PinestampRanch_EventScript_Sign_Text_0:
# 552 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "Somebody's just wiped the moss off.$"

PinestampRanch_EventScript_Sign_Text_1:
# 554 "data/maps/PinestampRanch/scripts.pory"
	.string "“Pinestamp Ranch”\n"
	.string "“{PLAYER} and Deng”$"

PinestampRanch_Text_FirstEgg::
# 374 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}! It's Deng, at\n"
	.string "the ranch. We've got an egg! Our\l"
	.string "very first one!\p"
	.string "It's still warm. Come and see!\n"
	.string "Well, when you're passing.$"

PinestampRanch_Text_NoFeed::
# 378 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: Hello, {PLAYER}, it's\n"
	.string "Deng. The feed bin's empty!\p"
	.string "They'll be all right, but\n"
	.string "nobody's going to make anything\l"
	.string "until there's something in it.\l"
	.string "Could you see to it?$"

PinestampRanch_Text_StoreFull::
# 382 "data/maps/PinestampRanch/scripts.pory"
	.string "DENG: {PLAYER}, it's Deng. The\n"
	.string "farm store's full of\l"
	.string "{STR_VAR_1}! There isn't\l"
	.string "room for any more.\p"
	.string "You'd better sell some before\n"
	.string "you pick or collect anything\l"
	.string "else.$"
