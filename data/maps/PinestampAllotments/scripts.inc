PinestampAllotments_MapScripts::
# 9 "data/maps/PinestampAllotments/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 17 "data/maps/PinestampAllotments/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PinestampAllotments_MapScripts_MAP_SCRIPT_ON_LOAD
# 20 "data/maps/PinestampAllotments/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PinestampAllotments_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 10 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 11 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_NEW
	goto_if_eq PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 14 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PlaceObjects
# 15 "data/maps/PinestampAllotments/scripts.pory"
	setflag FLAG_TEMP_15
	return

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 12 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto PinestampAllotments_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_LOAD:
# 18 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DrawFarm
	return

PinestampAllotments_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 21 "data/maps/PinestampAllotments/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, PinestampAllotments_EventScript_AllTogether
	.2byte 0


# 28 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengNotices:
# 29 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 30 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 33 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo14:
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 33 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 34 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo15:
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 34 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 35 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo16:
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_up
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 35 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 36 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengTo17:
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
# 36 "data/maps/PinestampAllotments/scripts.pory"
	walk_right
	step_end

# 37 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom14:
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 37 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 37 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 38 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom15:
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 38 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 38 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 39 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom16:
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_down
# 39 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 39 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 40 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_SengFrom17:
# 40 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 40 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 40 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 40 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 40 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 40 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 40 "data/maps/PinestampAllotments/scripts.pory"
	walk_left
# 40 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

PinestampAllotments_EventScript_MeetSeng::
# 43 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 44 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_TEMP_1, 0
# 45 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_PIN
# 46 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampAllotments_EventScript_MeetSeng_Movement_0
# 47 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengNotices
# 48 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 49 "data/maps/PinestampAllotments/scripts.pory"
	getplayerxy VAR_0x8008, VAR_0x8009
# 50 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 51 "data/maps/PinestampAllotments/scripts.pory"
	case 14, PinestampAllotments_EventScript_MeetSeng_3
# 52 "data/maps/PinestampAllotments/scripts.pory"
	case 15, PinestampAllotments_EventScript_MeetSeng_4
# 53 "data/maps/PinestampAllotments/scripts.pory"
	case 16, PinestampAllotments_EventScript_MeetSeng_5
# 54 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo17
PinestampAllotments_EventScript_MeetSeng_1:
# 56 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_SENG
# 57 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Offer
# 58 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MeetSeng_Text_0
# 59 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MeetSeng_Text_1
# 60 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferBed
# 61 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 62 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 63 "data/maps/PinestampAllotments/scripts.pory"
	case 14, PinestampAllotments_EventScript_MeetSeng_9
# 64 "data/maps/PinestampAllotments/scripts.pory"
	case 15, PinestampAllotments_EventScript_MeetSeng_10
# 65 "data/maps/PinestampAllotments/scripts.pory"
	case 16, PinestampAllotments_EventScript_MeetSeng_11
# 66 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom17
PinestampAllotments_EventScript_MeetSeng_7:
# 68 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_SENG
# 69 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_MeetSeng_3:
# 51 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo14
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_4:
# 52 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo15
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_5:
# 53 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengTo16
	goto PinestampAllotments_EventScript_MeetSeng_1

PinestampAllotments_EventScript_MeetSeng_9:
# 63 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom14
	goto PinestampAllotments_EventScript_MeetSeng_7

PinestampAllotments_EventScript_MeetSeng_10:
# 64 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom15
	goto PinestampAllotments_EventScript_MeetSeng_7

PinestampAllotments_EventScript_MeetSeng_11:
# 65 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_SENG, PinestampAllotments_Movement_SengFrom16
	goto PinestampAllotments_EventScript_MeetSeng_7


PinestampAllotments_EventScript_OfferBed:
# 74 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_0, MSGBOX_YESNO
# 75 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_OfferBed_2
# 79 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Start
	checkitem ITEM_WAILMER_PAIL
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_OfferBed_5
# 84 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_3
PinestampAllotments_EventScript_OfferBed_4:
# 86 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_4
# 87 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 88 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_OfferBed_Text_5
# 89 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 90 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 91 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowItWorks
# 92 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_6
# 93 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
	return

PinestampAllotments_EventScript_OfferBed_2:
# 76 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_1
	return

PinestampAllotments_EventScript_OfferBed_5:
# 81 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferBed_Text_2
# 82 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_WAILMER_PAIL
	goto PinestampAllotments_EventScript_OfferBed_4


PinestampAllotments_EventScript_HowItWorks:
# 98 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_0
# 99 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_1
# 100 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_2
# 101 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_3
# 102 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_4
# 103 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_5
# 104 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_HowItWorks_Text_6
# 105 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTerraces
# 106 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_HowItWorks_2
PinestampAllotments_EventScript_HowItWorks_1:
	return

PinestampAllotments_EventScript_HowItWorks_2:
# 107 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampTerraces_EventScript_HowRiceWorks
	goto PinestampAllotments_EventScript_HowItWorks_1


PinestampAllotments_EventScript_Seng::
# 113 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 114 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 115 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 116 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Seng_2
# 122 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Lessons
# 123 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HasMetalCoat
# 124 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Seng_5
PinestampAllotments_EventScript_Seng_4:
# 127 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_SENG
# 128 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 129 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 130 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 131 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_LeftBehind
# 132 "data/maps/PinestampAllotments/scripts.pory"
	callnative Ranch_GetRoad
# 133 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, RANCH_ROAD_READY
	goto_if_eq PinestampAllotments_EventScript_Seng_8
PinestampAllotments_EventScript_Seng_7:
# 136 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NasiLemak
# 137 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SengsAdvice
# 138 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 139 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 140 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_IMPROVE, PinestampAllotments_EventScript_Seng_12
# 142 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_LAND, PinestampAllotments_EventScript_Seng_13
# 144 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_HELP, PinestampAllotments_EventScript_Seng_14
# 147 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Seng_Text_1
PinestampAllotments_EventScript_Seng_10:
# 149 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Seng_2:
# 117 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Seng_Text_0
# 118 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferBed
# 119 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Seng_5:
# 125 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MetalCoat
	goto PinestampAllotments_EventScript_Seng_4

PinestampAllotments_EventScript_Seng_8:
# 134 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampRanch_EventScript_OpenRoad
	goto PinestampAllotments_EventScript_Seng_7

PinestampAllotments_EventScript_Seng_12:
# 141 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Improve
	goto PinestampAllotments_EventScript_Seng_10

PinestampAllotments_EventScript_Seng_13:
# 143 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_LandHint
	goto PinestampAllotments_EventScript_Seng_10

PinestampAllotments_EventScript_Seng_14:
# 145 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowItWorks
	goto PinestampAllotments_EventScript_Seng_10


PinestampAllotments_EventScript_Lessons:
# 155 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
# 156 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_NOT_SET
	goto_if_eq PinestampAllotments_EventScript_Lessons_2
PinestampAllotments_EventScript_Lessons_1:
PinestampAllotments_EventScript_Lessons_5:
# 161 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_DONE
	goto_if_eq PinestampAllotments_EventScript_Lessons_6
# 193 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetReport
# 194 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_REPORT_NO_SEEDS
	goto_if_eq PinestampAllotments_EventScript_Lessons_9
# 203 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 204 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
# 205 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_LESSON_TO_DO
	goto_if_eq PinestampAllotments_EventScript_Lessons_19
# 209 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8006
# 210 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_RIPE, PinestampAllotments_EventScript_Lessons_26
# 212 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_DRY, PinestampAllotments_EventScript_Lessons_27
# 214 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_RICE, PinestampAllotments_EventScript_Lessons_28
# 216 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_REPORT_EMPTY, PinestampAllotments_EventScript_Lessons_29
# 219 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_15
PinestampAllotments_EventScript_Lessons_24:
	return

PinestampAllotments_EventScript_Lessons_2:
# 157 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_0
# 158 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
# 159 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
	goto PinestampAllotments_EventScript_Lessons_1

PinestampAllotments_EventScript_Lessons_6:
# 162 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 163 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_Lessons_13
# 166 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_Lessons_14
# 174 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_Lessons_15
# 177 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_Lessons_16
# 182 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_6
	checkitem ITEM_HM01
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Lessons_22
PinestampAllotments_EventScript_Lessons_21:
# 187 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_SELL
# 188 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_8
PinestampAllotments_EventScript_Lessons_11:
# 190 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_NextLesson
# 191 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLesson
	goto PinestampAllotments_EventScript_Lessons_5

PinestampAllotments_EventScript_Lessons_9:
# 195 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_9
# 196 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveSpareSeeds
# 197 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 198 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Lessons_Text_10
# 199 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 200 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
	return

PinestampAllotments_EventScript_Lessons_13:
# 164 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_1
# 165 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_SOW
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_14:
# 167 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_2
# 168 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveCabbageSeeds
# 169 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 170 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Lessons_Text_3
# 171 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 172 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 173 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_WATER
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_15:
# 175 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_4
# 176 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_HARVEST
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_16:
# 178 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_5
# 179 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_MIRACLE_SEED
# 180 "data/maps/PinestampAllotments/scripts.pory"
	completequest QUEST_FARM_MAKE
	goto PinestampAllotments_EventScript_Lessons_11

PinestampAllotments_EventScript_Lessons_19:
# 206 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_LessonHint
	return

PinestampAllotments_EventScript_Lessons_22:
# 184 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_7
# 185 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_HM01
	goto PinestampAllotments_EventScript_Lessons_21

PinestampAllotments_EventScript_Lessons_26:
# 211 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_11
	goto PinestampAllotments_EventScript_Lessons_24

PinestampAllotments_EventScript_Lessons_27:
# 213 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_12
	goto PinestampAllotments_EventScript_Lessons_24

PinestampAllotments_EventScript_Lessons_28:
# 215 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_13
	goto PinestampAllotments_EventScript_Lessons_24

PinestampAllotments_EventScript_Lessons_29:
# 217 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Lessons_Text_14
	goto PinestampAllotments_EventScript_Lessons_24


PinestampAllotments_EventScript_NextLesson:
# 225 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_NextLesson
# 226 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 227 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_NextLesson_3
# 228 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_NextLesson_4
# 229 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_NextLesson_5
# 230 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_NextLesson_6
# 231 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SELL, PinestampAllotments_EventScript_NextLesson_7
PinestampAllotments_EventScript_NextLesson_1:
	return

PinestampAllotments_EventScript_NextLesson_3:
# 227 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_SOW
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_4:
# 228 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_WATER
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_5:
# 229 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_HARVEST
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_6:
# 230 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_MAKE
	goto PinestampAllotments_EventScript_NextLesson_1

PinestampAllotments_EventScript_NextLesson_7:
# 231 "data/maps/PinestampAllotments/scripts.pory"
	startquest QUEST_FARM_SELL
	goto PinestampAllotments_EventScript_NextLesson_1


PinestampAllotments_EventScript_LessonHint:
# 238 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 239 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_SOW, PinestampAllotments_EventScript_LessonHint_3
# 241 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_WATER, PinestampAllotments_EventScript_LessonHint_4
# 243 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_HARVEST, PinestampAllotments_EventScript_LessonHint_5
# 245 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LESSON_MAKE, PinestampAllotments_EventScript_LessonHint_6
# 248 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_4
PinestampAllotments_EventScript_LessonHint_1:
	return

PinestampAllotments_EventScript_LessonHint_3:
# 240 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_0
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_4:
# 242 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_1
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_5:
# 244 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_2
	goto PinestampAllotments_EventScript_LessonHint_1

PinestampAllotments_EventScript_LessonHint_6:
# 246 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LessonHint_Text_3
	goto PinestampAllotments_EventScript_LessonHint_1


PinestampAllotments_EventScript_MetalCoat:
# 254 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_0
# 255 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_METAL_COAT
# 256 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_MetalCoat_2
# 260 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TookMetalCoat
# 261 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_2
	return

PinestampAllotments_EventScript_MetalCoat_2:
# 257 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_MetalCoat_Text_1
	return


PinestampAllotments_EventScript_AnotherMetalCoat:
# 267 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 268 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_0, MSGBOX_YESNO
# 269 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_2
# 273 "data/maps/PinestampAllotments/scripts.pory"
	checkmoney 3000
# 274 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_5
# 279 "data/maps/PinestampAllotments/scripts.pory"
	checkitemspace ITEM_METAL_COAT
# 280 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_AnotherMetalCoat_8
# 285 "data/maps/PinestampAllotments/scripts.pory"
	removemoney 3000
# 286 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 287 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 288 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_3
# 289 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 290 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_METAL_COAT
	return

PinestampAllotments_EventScript_AnotherMetalCoat_2:
# 270 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_AnotherMetalCoat_5:
# 275 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 276 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_1
	return

PinestampAllotments_EventScript_AnotherMetalCoat_8:
# 281 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 282 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AnotherMetalCoat_Text_2
	return


PinestampAllotments_EventScript_Improve:
# 297 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushUpgrades
# 298 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 299 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADES_NO_LAND, PinestampAllotments_EventScript_Improve_3
# 302 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADES_ALL_DONE, PinestampAllotments_EventScript_Improve_4
# 306 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 307 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Improve_Text_2
# 308 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 309 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 310 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Improve_6
# 314 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 315 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 316 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SCARECROW, PinestampAllotments_EventScript_Improve_10
# 318 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SHED, PinestampAllotments_EventScript_Improve_11
# 320 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_COMPOST, PinestampAllotments_EventScript_Improve_12
# 322 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_BARN, PinestampAllotments_EventScript_Improve_13
# 324 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SPRINKLERS, PinestampAllotments_EventScript_Improve_14
# 326 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_GREENHOUSE, PinestampAllotments_EventScript_Improve_15
# 328 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_KITCHEN, PinestampAllotments_EventScript_Improve_16
# 330 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_EXTENSION, PinestampAllotments_EventScript_Improve_17
# 333 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_11, MSGBOX_YESNO
PinestampAllotments_EventScript_Improve_8:
# 335 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Improve_20
# 340 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PayForUpgrade
# 341 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampAllotments_EventScript_Improve_23
# 346 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 347 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 348 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_14
# 349 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 350 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 351 "data/maps/PinestampAllotments/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 352 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuildUpgrade
# 353 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8004, ALLOTMENT_UPGRADE_TRACTOR
	goto_if_eq PinestampAllotments_EventScript_Improve_26
# 358 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_VITAL_THROW2
PinestampAllotments_EventScript_Improve_25:
# 360 "data/maps/PinestampAllotments/scripts.pory"
	delay 40
# 361 "data/maps/PinestampAllotments/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 362 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 363 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SCARECROW, PinestampAllotments_EventScript_Improve_31
# 365 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SHED, PinestampAllotments_EventScript_Improve_32
# 367 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_COMPOST, PinestampAllotments_EventScript_Improve_33
# 369 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_BARN, PinestampAllotments_EventScript_Improve_34
# 371 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_SPRINKLERS, PinestampAllotments_EventScript_Improve_35
# 373 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_GREENHOUSE, PinestampAllotments_EventScript_Improve_36
# 375 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_KITCHEN, PinestampAllotments_EventScript_Improve_37
# 377 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_UPGRADE_EXTENSION, PinestampAllotments_EventScript_Improve_38
# 380 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_23
PinestampAllotments_EventScript_Improve_29:
	return

PinestampAllotments_EventScript_Improve_3:
# 300 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_0
	return

PinestampAllotments_EventScript_Improve_4:
# 303 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_1
	return

PinestampAllotments_EventScript_Improve_6:
# 311 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_Improve_10:
# 317 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_3, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_11:
# 319 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_4, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_12:
# 321 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_5, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_13:
# 323 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_6, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_14:
# 325 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_7, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_15:
# 327 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_8, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_16:
# 329 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_9, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_17:
# 331 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_10, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Improve_8

PinestampAllotments_EventScript_Improve_20:
# 336 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 337 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_12
	return

PinestampAllotments_EventScript_Improve_23:
# 342 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 343 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_13
	return

PinestampAllotments_EventScript_Improve_26:
# 354 "data/maps/PinestampAllotments/scripts.pory"
	clearflag FLAG_TEMP_11
# 355 "data/maps/PinestampAllotments/scripts.pory"
	addobject LOCALID_PINESTAMP_TRACTOR
# 356 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_STRENGTH
	goto PinestampAllotments_EventScript_Improve_25

PinestampAllotments_EventScript_Improve_31:
# 364 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_15
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_32:
# 366 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_16
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_33:
# 368 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_17
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_34:
# 370 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_18
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_35:
# 372 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_19
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_36:
# 374 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_20
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_37:
# 376 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_21
	goto PinestampAllotments_EventScript_Improve_29

PinestampAllotments_EventScript_Improve_38:
# 378 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Improve_Text_22
	goto PinestampAllotments_EventScript_Improve_29


PinestampAllotments_EventScript_LandHint:
# 386 "data/maps/PinestampAllotments/scripts.pory"
	callnative Ranch_GetRoad
# 387 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, RANCH_ROAD_HEARTS
	goto_if_eq PinestampAllotments_EventScript_LandHint_2
PinestampAllotments_EventScript_LandHint_1:
# 390 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNorthPath
# 391 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PATH_READY
	goto_if_eq PinestampAllotments_EventScript_LandHint_5
PinestampAllotments_EventScript_LandHint_4:
# 398 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetNextLand
# 399 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 400 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_LandHint_9
# 402 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_LandHint_10
# 404 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_LandHint_11
# 410 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_LandHint_12
# 412 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKFALL, PinestampAllotments_EventScript_LandHint_13
# 419 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTerraces
# 420 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TERRACE_COUNT
	goto_if_eq PinestampAllotments_EventScript_LandHint_24
# 423 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_10
PinestampAllotments_EventScript_LandHint_7:
	return

PinestampAllotments_EventScript_LandHint_2:
# 388 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_0
	goto PinestampAllotments_EventScript_LandHint_1

PinestampAllotments_EventScript_LandHint_5:
# 392 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_1, MSGBOX_YESNO
# 393 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_LandHint_16
PinestampAllotments_EventScript_LandHint_15:
# 396 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_2
	goto PinestampAllotments_EventScript_LandHint_4

PinestampAllotments_EventScript_LandHint_9:
# 401 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_3
	goto PinestampAllotments_EventScript_LandHint_7

PinestampAllotments_EventScript_LandHint_10:
# 403 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_4
	goto PinestampAllotments_EventScript_LandHint_7

PinestampAllotments_EventScript_LandHint_11:
# 405 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_5
# 406 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HasMetalCoat
# 407 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_LandHint_19
	goto PinestampAllotments_EventScript_LandHint_7

PinestampAllotments_EventScript_LandHint_12:
# 411 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_6
	goto PinestampAllotments_EventScript_LandHint_7

PinestampAllotments_EventScript_LandHint_13:
# 413 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetFriendCount
# 414 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_RESIDENT_COUNT
	goto_if_ne PinestampAllotments_EventScript_LandHint_22
	goto PinestampAllotments_EventScript_LandHint_7

PinestampAllotments_EventScript_LandHint_16:
# 394 "data/maps/PinestampAllotments/scripts.pory"
	goto PinestampAllotments_EventScript_GatherEverybody
	goto PinestampAllotments_EventScript_LandHint_15

PinestampAllotments_EventScript_LandHint_18:
# 408 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_AnotherMetalCoat
	goto PinestampAllotments_EventScript_LandHint_7

PinestampAllotments_EventScript_LandHint_19:
	checkitem ITEM_METAL_COAT
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_LandHint_18
	goto PinestampAllotments_EventScript_LandHint_7

PinestampAllotments_EventScript_LandHint_22:
# 415 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_7
# 416 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_8
	goto PinestampAllotments_EventScript_LandHint_7

PinestampAllotments_EventScript_LandHint_24:
# 421 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LandHint_Text_9
	goto PinestampAllotments_EventScript_LandHint_7


PinestampAllotments_EventScript_Neighbour::
# 435 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 436 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 437 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushNeighbourMenu
# 438 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_Neighbour_2:
# 439 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_GIFT
	goto_if_eq PinestampAllotments_EventScript_Neighbour_3
# 439 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_ORDER
	goto_if_eq PinestampAllotments_EventScript_Neighbour_3
# 439 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_FAVOUR
	goto_if_eq PinestampAllotments_EventScript_Neighbour_3
# 455 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
	return

PinestampAllotments_EventScript_Neighbour_3:
# 440 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
# 441 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_GIFT
	goto_if_eq PinestampAllotments_EventScript_Neighbour_10
# 443 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_FAVOUR
	goto_if_eq PinestampAllotments_EventScript_Neighbour_11
# 446 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Order
PinestampAllotments_EventScript_Neighbour_9:
# 448 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 449 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Neighbour_Text_0
# 450 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 451 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 452 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushNeighbourMenu
# 453 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_Neighbour_2

PinestampAllotments_EventScript_Neighbour_10:
# 442 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Gift
	goto PinestampAllotments_EventScript_Neighbour_9

PinestampAllotments_EventScript_Neighbour_11:
# 444 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Favour
	goto PinestampAllotments_EventScript_Neighbour_9


# 459 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Heart:
# 460 "data/maps/PinestampAllotments/scripts.pory"
	emote_heart
	step_end

PinestampAllotments_EventScript_Gift:
# 464 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Gift_Text_0
# 465 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 466 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGifts
# 467 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 468 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Gift_2
# 471 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GiveGift
# 472 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 473 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GIFT_FAVOURITE
	goto_if_eq PinestampAllotments_EventScript_Gift_5
# 496 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_GIFT_MADE
	goto_if_eq PinestampAllotments_EventScript_Gift_6
# 499 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_10
PinestampAllotments_EventScript_Gift_4:
	return

PinestampAllotments_EventScript_Gift_2:
	return

PinestampAllotments_EventScript_Gift_5:
# 474 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 475 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 476 "data/maps/PinestampAllotments/scripts.pory"
	applymovement VAR_LAST_TALKED, PinestampAllotments_Movement_Heart
# 477 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 478 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 479 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_Gift_11
# 481 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_Gift_12
# 483 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_Gift_13
# 485 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_Gift_14
# 487 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_Gift_15
# 489 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_Gift_16
# 491 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_Gift_17
# 494 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_8
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_6:
# 497 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_9
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_11:
# 480 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_1
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_12:
# 482 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_2
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_13:
# 484 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_3
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_14:
# 486 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_4
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_15:
# 488 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_5
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_16:
# 490 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_6
	goto PinestampAllotments_EventScript_Gift_4

PinestampAllotments_EventScript_Gift_17:
# 492 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Gift_Text_7
	goto PinestampAllotments_EventScript_Gift_4


PinestampAllotments_EventScript_Order:
# 505 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckOrder
# 506 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Order_2
# 510 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_1, MSGBOX_YESNO
# 511 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Order_5
# 515 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BringOrder
# 516 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 517 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 518 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 519 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_3
# 520 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, 1
	goto_if_eq PinestampAllotments_EventScript_Order_8
# 522 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_eq PinestampAllotments_EventScript_Order_9
PinestampAllotments_EventScript_Order_7:
# 525 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOrdersFurniture
# 526 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Order_13
PinestampAllotments_EventScript_Order_12:
	return

PinestampAllotments_EventScript_Order_2:
# 507 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_0
	return

PinestampAllotments_EventScript_Order_5:
# 512 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_2
	return

PinestampAllotments_EventScript_Order_8:
# 521 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_4
	goto PinestampAllotments_EventScript_Order_7

PinestampAllotments_EventScript_Order_9:
# 523 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_5
	goto PinestampAllotments_EventScript_Order_7

PinestampAllotments_EventScript_Order_13:
# 527 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Order_Text_6
# 528 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_GotFurniture
	goto PinestampAllotments_EventScript_Order_12


PinestampAllotments_EventScript_GotFurniture:
# 535 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 536 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_GotFurniture_Text_0
# 537 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 538 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 539 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_GotFurniture_Text_1
	return


PinestampAllotments_EventScript_FriendsFurniture:
# 545 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetFriendsFurniture
# 546 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_FriendsFurniture_2
# 549 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 550 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_FriendsFurniture_6
# 552 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_FriendsFurniture_7
# 554 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_FriendsFurniture_8
# 556 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_FriendsFurniture_9
# 558 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_FriendsFurniture_10
# 560 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_FriendsFurniture_11
# 562 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_FriendsFurniture_12
# 565 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_7
PinestampAllotments_EventScript_FriendsFurniture_4:
# 567 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_GotFurniture
	return

PinestampAllotments_EventScript_FriendsFurniture_2:
	return

PinestampAllotments_EventScript_FriendsFurniture_6:
# 551 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_0
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_7:
# 553 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_1
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_8:
# 555 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_2
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_9:
# 557 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_3
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_10:
# 559 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_4
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_11:
# 561 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_5
	goto PinestampAllotments_EventScript_FriendsFurniture_4

PinestampAllotments_EventScript_FriendsFurniture_12:
# 563 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_FriendsFurniture_Text_6
	goto PinestampAllotments_EventScript_FriendsFurniture_4


PinestampAllotments_EventScript_PerkNews::
# 573 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_FriendsFurniture
# 574 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPerkNews
PinestampAllotments_EventScript_PerkNews_2:
# 575 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PERK_NONE
	goto_if_ne PinestampAllotments_EventScript_PerkNews_3
	return

PinestampAllotments_EventScript_PerkNews_3:
# 576 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 577 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_PHONE, PinestampAllotments_EventScript_PerkNews_7
# 584 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_STAMPS, PinestampAllotments_EventScript_PerkNews_8
# 586 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_STAMPS_DOUBLE, PinestampAllotments_EventScript_PerkNews_9
# 588 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HEIRLOOM, PinestampAllotments_EventScript_PerkNews_10
# 590 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HEIRLOOM_ALL, PinestampAllotments_EventScript_PerkNews_11
# 592 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_TABLE, PinestampAllotments_EventScript_PerkNews_12
# 594 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_TOAST, PinestampAllotments_EventScript_PerkNews_13
# 596 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_HONEY, PinestampAllotments_EventScript_PerkNews_14
# 598 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_MILLER_SWAPS, PinestampAllotments_EventScript_PerkNews_15
# 600 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_MILLER_FLOUR, PinestampAllotments_EventScript_PerkNews_16
# 602 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS, PinestampAllotments_EventScript_PerkNews_17
# 604 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS_ALL, PinestampAllotments_EventScript_PerkNews_18
# 606 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PERK_SEEDS_CHEAP, PinestampAllotments_EventScript_PerkNews_19
PinestampAllotments_EventScript_PerkNews_5:
# 609 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPerkNews
	goto PinestampAllotments_EventScript_PerkNews_2

PinestampAllotments_EventScript_PerkNews_7:
# 578 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_0
# 579 "data/maps/PinestampAllotments/scripts.pory"
	setflag FLAG_PINESTAMP_SENG_PHONE
# 580 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_REGISTER_MATCH_CALL
# 581 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_PerkNews_Text_1
# 582 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 583 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_8:
# 585 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_2
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_9:
# 587 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_3
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_10:
# 589 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_4
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_11:
# 591 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_5
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_12:
# 593 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_6
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_13:
# 595 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_7
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_14:
# 597 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_8
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_15:
# 599 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_9
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_16:
# 601 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_10
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_17:
# 603 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_11
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_18:
# 605 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_12
	goto PinestampAllotments_EventScript_PerkNews_5

PinestampAllotments_EventScript_PerkNews_19:
# 607 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PerkNews_Text_13
	goto PinestampAllotments_EventScript_PerkNews_5


PinestampAllotments_EventScript_TakeTreat::
# 616 "data/maps/PinestampAllotments/scripts.pory"
	giveitem VAR_0x8005
# 617 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_TakeTreat_2
PinestampAllotments_EventScript_TakeTreat_1:
	return

PinestampAllotments_EventScript_TakeTreat_2:
# 618 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TookTreat
	goto PinestampAllotments_EventScript_TakeTreat_1


PinestampAllotments_EventScript_Swap:
# 625 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_0
# 626 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 627 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSwaps
# 628 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_Swap_2:
# 629 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_Swap_3
	return

PinestampAllotments_EventScript_Swap_3:
# 630 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 631 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_ITEM_ID, 1
# 632 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_SwapNeedsBerries
# 633 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Swap_6
PinestampAllotments_EventScript_Swap_5:
# 639 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_ITEM_ID, ITEM_NONE
	goto_if_eq PinestampAllotments_EventScript_Swap_9
# 642 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Swap
# 643 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 644 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_SWAP_DONE, PinestampAllotments_EventScript_Swap_13
# 647 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_SWAP_NOT_ENOUGH, PinestampAllotments_EventScript_Swap_14
# 650 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_5
PinestampAllotments_EventScript_Swap_8:
# 653 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 654 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSwaps
# 655 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_Swap_2

PinestampAllotments_EventScript_Swap_6:
# 634 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Swap_Text_1
# 635 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 636 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 637 "data/maps/PinestampAllotments/scripts.pory"
	special Bag_ChooseBerry
	goto PinestampAllotments_EventScript_Swap_5

PinestampAllotments_EventScript_Swap_9:
# 640 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_2
	goto PinestampAllotments_EventScript_Swap_8

PinestampAllotments_EventScript_Swap_13:
# 645 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 646 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_3
	goto PinestampAllotments_EventScript_Swap_8

PinestampAllotments_EventScript_Swap_14:
# 648 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Swap_Text_4
	goto PinestampAllotments_EventScript_Swap_8


PinestampAllotments_EventScript_TycoonTalk::
# 665 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOpinion
# 666 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 667 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_OPINION_FIRST, PinestampAllotments_EventScript_TycoonTalk_3
# 675 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_OPINION_DIRE, PinestampAllotments_EventScript_TycoonTalk_4
# 677 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_OPINION_AFTER, PinestampAllotments_EventScript_TycoonTalk_5
PinestampAllotments_EventScript_TycoonTalk_1:
	return

PinestampAllotments_EventScript_TycoonTalk_3:
# 668 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampAllotments_EventScript_TycoonTalk_6
# 670 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_ENDED
	goto_if_eq PinestampAllotments_EventScript_TycoonTalk_7
# 673 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonRefused
	goto PinestampAllotments_EventScript_TycoonTalk_1

PinestampAllotments_EventScript_TycoonTalk_4:
# 676 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonDire
	goto PinestampAllotments_EventScript_TycoonTalk_1

PinestampAllotments_EventScript_TycoonTalk_5:
# 678 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonAfter
	goto PinestampAllotments_EventScript_TycoonTalk_1

PinestampAllotments_EventScript_TycoonTalk_6:
# 669 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonHurt
	goto PinestampAllotments_EventScript_TycoonTalk_1

PinestampAllotments_EventScript_TycoonTalk_7:
# 671 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonEnded
	goto PinestampAllotments_EventScript_TycoonTalk_1


PinestampAllotments_EventScript_TycoonRefused:
# 684 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 685 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonRefused_3
# 687 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonRefused_4
# 689 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonRefused_5
# 691 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonRefused_6
# 693 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonRefused_7
# 695 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonRefused_8
# 697 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonRefused_9
# 700 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_7
PinestampAllotments_EventScript_TycoonRefused_1:
	return

PinestampAllotments_EventScript_TycoonRefused_3:
# 686 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_0
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_4:
# 688 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_1
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_5:
# 690 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_2
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_6:
# 692 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_3
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_7:
# 694 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_4
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_8:
# 696 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_5
	goto PinestampAllotments_EventScript_TycoonRefused_1

PinestampAllotments_EventScript_TycoonRefused_9:
# 698 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonRefused_Text_6
	goto PinestampAllotments_EventScript_TycoonRefused_1


PinestampAllotments_EventScript_TycoonHurt:
# 706 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 707 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonHurt_3
# 709 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonHurt_4
# 711 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonHurt_5
# 713 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonHurt_6
# 715 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonHurt_7
# 717 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonHurt_8
# 719 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonHurt_9
# 722 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_7
PinestampAllotments_EventScript_TycoonHurt_1:
	return

PinestampAllotments_EventScript_TycoonHurt_3:
# 708 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_0
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_4:
# 710 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_1
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_5:
# 712 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_2
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_6:
# 714 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_3
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_7:
# 716 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_4
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_8:
# 718 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_5
	goto PinestampAllotments_EventScript_TycoonHurt_1

PinestampAllotments_EventScript_TycoonHurt_9:
# 720 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonHurt_Text_6
	goto PinestampAllotments_EventScript_TycoonHurt_1


PinestampAllotments_EventScript_TycoonEnded:
# 729 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckFavour
# 730 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 731 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonEnded_3
# 733 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonEnded_4
# 735 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonEnded_5
# 737 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonEnded_6
# 739 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonEnded_7
# 741 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonEnded_8
# 743 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonEnded_9
# 746 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_7
PinestampAllotments_EventScript_TycoonEnded_1:
	return

PinestampAllotments_EventScript_TycoonEnded_3:
# 732 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_0
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_4:
# 734 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_1
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_5:
# 736 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_2
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_6:
# 738 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_3
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_7:
# 740 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_4
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_8:
# 742 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_5
	goto PinestampAllotments_EventScript_TycoonEnded_1

PinestampAllotments_EventScript_TycoonEnded_9:
# 744 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonEnded_Text_6
	goto PinestampAllotments_EventScript_TycoonEnded_1


PinestampAllotments_EventScript_TycoonDire:
# 752 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 753 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonDire_3
# 755 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonDire_4
# 757 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonDire_5
# 759 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonDire_6
# 761 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonDire_7
# 768 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonDire_8
# 770 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonDire_9
# 773 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_8
PinestampAllotments_EventScript_TycoonDire_1:
	return

PinestampAllotments_EventScript_TycoonDire_3:
# 754 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_0
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_4:
# 756 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_1
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_5:
# 758 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_2
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_6:
# 760 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_3
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_7:
# 762 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_4
# 763 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_STALL_BAKERY
# 764 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetStake
# 765 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STAKE_CO_OWNER
	goto_if_eq PinestampAllotments_EventScript_TycoonDire_11
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_8:
# 769 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_6
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_9:
# 771 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_7
	goto PinestampAllotments_EventScript_TycoonDire_1

PinestampAllotments_EventScript_TycoonDire_11:
# 766 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonDire_Text_5
	goto PinestampAllotments_EventScript_TycoonDire_1


PinestampAllotments_EventScript_TycoonAfter:
# 779 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 780 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_SENG, PinestampAllotments_EventScript_TycoonAfter_3
# 782 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_COLLECTOR, PinestampAllotments_EventScript_TycoonAfter_4
# 784 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_FAMILY, PinestampAllotments_EventScript_TycoonAfter_5
# 786 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_CARVER, PinestampAllotments_EventScript_TycoonAfter_6
# 788 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_TycoonAfter_7
# 790 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_TycoonAfter_8
# 792 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_MILLER, PinestampAllotments_EventScript_TycoonAfter_9
# 795 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_7
PinestampAllotments_EventScript_TycoonAfter_1:
	return

PinestampAllotments_EventScript_TycoonAfter_3:
# 781 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_0
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_4:
# 783 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_1
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_5:
# 785 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_2
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_6:
# 787 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_3
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_7:
# 789 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_4
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_8:
# 791 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_5
	goto PinestampAllotments_EventScript_TycoonAfter_1

PinestampAllotments_EventScript_TycoonAfter_9:
# 793 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TycoonAfter_Text_6
	goto PinestampAllotments_EventScript_TycoonAfter_1


PinestampAllotments_EventScript_Favour:
# 802 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckFavour
# 803 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_Favour_2
# 807 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_1, MSGBOX_YESNO
# 808 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Favour_5
# 812 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BringFavour
# 813 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowHearts
# 814 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 815 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_3
# 816 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 817 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BAKER, PinestampAllotments_EventScript_Favour_9
# 819 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_RESIDENT_BEEKEEPER, PinestampAllotments_EventScript_Favour_10
# 822 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_6
PinestampAllotments_EventScript_Favour_7:
	return

PinestampAllotments_EventScript_Favour_2:
# 804 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_0
	return

PinestampAllotments_EventScript_Favour_5:
# 809 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_2
	return

PinestampAllotments_EventScript_Favour_9:
# 818 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_4
	goto PinestampAllotments_EventScript_Favour_7

PinestampAllotments_EventScript_Favour_10:
# 820 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Favour_Text_5
	goto PinestampAllotments_EventScript_Favour_7


PinestampAllotments_EventScript_SengsAdvice:
# 829 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNextStep
# 830 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_READY
	goto_if_eq PinestampAllotments_EventScript_SengsAdvice_2
PinestampAllotments_EventScript_SengsAdvice_1:
# 834 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 835 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_FIND_OUT, PinestampAllotments_EventScript_SengsAdvice_6
# 842 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_AIRPORT, PinestampAllotments_EventScript_SengsAdvice_7
# 844 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_CONTRACT, PinestampAllotments_EventScript_SengsAdvice_8
# 846 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_FAVOURS, PinestampAllotments_EventScript_SengsAdvice_9
# 848 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STEP_CO_OP, PinestampAllotments_EventScript_SengsAdvice_10
# 856 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_7
PinestampAllotments_EventScript_SengsAdvice_4:
	return

PinestampAllotments_EventScript_SengsAdvice_2:
# 831 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PlanCoOp
# 832 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNextStep
	goto PinestampAllotments_EventScript_SengsAdvice_1

PinestampAllotments_EventScript_SengsAdvice_6:
# 836 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTycoon
# 837 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_CONTRACT_SIGNED
	goto_if_eq PinestampAllotments_EventScript_SengsAdvice_12
# 840 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_1
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_7:
# 843 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_2
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_8:
# 845 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_3
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_9:
# 847 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_4
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_10:
# 849 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOutsold
# 850 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_SengsAdvice_15
# 853 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_6
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_12:
# 838 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_0
	goto PinestampAllotments_EventScript_SengsAdvice_4

PinestampAllotments_EventScript_SengsAdvice_15:
# 851 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SengsAdvice_Text_5
	goto PinestampAllotments_EventScript_SengsAdvice_4


PinestampAllotments_EventScript_PlanCoOp:
# 862 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_0
# 863 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_1
# 864 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_2, MSGBOX_YESNO
# 865 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_PlanCoOp_2
# 869 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_AgreeCoOp
# 870 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckCoOp
# 871 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_4
	return

PinestampAllotments_EventScript_PlanCoOp_2:
# 866 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_PlanCoOp_Text_3
	return


PinestampAllotments_EventScript_NasiLemak:
# 876 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNasiLemak
# 877 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_NasiLemak_2
PinestampAllotments_EventScript_NasiLemak_1:
	return

PinestampAllotments_EventScript_NasiLemak_2:
# 878 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_NasiLemak_Text_0
# 879 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 880 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_NasiLemak_Text_1
# 881 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 882 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
	goto PinestampAllotments_EventScript_NasiLemak_1


PinestampAllotments_EventScript_LeftBehind:
# 889 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTycoon
# 890 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OVER
	goto_if_eq PinestampAllotments_EventScript_LeftBehind_3
PinestampAllotments_EventScript_LeftBehind_1:
	return

PinestampAllotments_EventScript_LeftBehind_2:
# 891 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_LeftBehind_Text_0
# 892 "data/maps/PinestampAllotments/scripts.pory"
	giveitem ITEM_CARD_KEY
	goto PinestampAllotments_EventScript_LeftBehind_1

PinestampAllotments_EventScript_LeftBehind_3:
	checkitem ITEM_CARD_KEY
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_LeftBehind_2
	goto PinestampAllotments_EventScript_LeftBehind_1


PinestampAllotments_EventScript_MakeThings::
# 902 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SCREEN_MAKE
# 903 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 904 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_OpenScreen
# 905 "data/maps/PinestampAllotments/scripts.pory"
	waitstate
	return


PinestampAllotments_EventScript_StallNews::
# 913 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CollectCut
# 914 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_2
PinestampAllotments_EventScript_StallNews_1:
# 918 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_LearnFromStall
# 919 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_5
PinestampAllotments_EventScript_StallNews_4:
PinestampAllotments_EventScript_StallNews_8:
# 931 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_StallNews_9
	return

PinestampAllotments_EventScript_StallNews_2:
# 915 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 916 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_0
	goto PinestampAllotments_EventScript_StallNews_1

PinestampAllotments_EventScript_StallNews_5:
# 920 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 921 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_StallNews_12
# 923 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_StallNews_13
# 925 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_StallNews_14
# 928 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_4
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_9:
# 932 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 933 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_TMHM
# 934 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_StallNews_Text_5
# 935 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 936 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 937 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 938 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_LearnFromStall
	goto PinestampAllotments_EventScript_StallNews_8

PinestampAllotments_EventScript_StallNews_12:
# 922 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_1
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_13:
# 924 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_2
	goto PinestampAllotments_EventScript_StallNews_4

PinestampAllotments_EventScript_StallNews_14:
# 926 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_StallNews_Text_3
	goto PinestampAllotments_EventScript_StallNews_4


PinestampAllotments_EventScript_Stake::
# 945 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 17, 0
# 946 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetStake
# 947 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 948 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampAllotments_EventScript_Stake_2
# 965 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 966 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_Stake_16
# 968 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_Stake_17
# 970 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_Stake_18
# 973 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_10
PinestampAllotments_EventScript_Stake_14:
# 975 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_11, MSGBOX_YESNO
PinestampAllotments_EventScript_Stake_1:
# 977 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_Stake_6
# 982 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuyStake
# 983 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_BUY_NO_MONEY
	goto_if_eq PinestampAllotments_EventScript_Stake_21
# 988 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 989 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 990 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 991 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 992 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_STAKE_NONE
	goto_if_eq PinestampAllotments_EventScript_Stake_27
# 995 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Stake_Text_15
PinestampAllotments_EventScript_Stake_26:
# 997 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 998 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 999 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1000 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 1001 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_StallNews
	return

PinestampAllotments_EventScript_Stake_2:
# 949 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 950 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_BAKERY, PinestampAllotments_EventScript_Stake_10
# 952 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_HONEY, PinestampAllotments_EventScript_Stake_11
# 954 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_STALL_KUEH, PinestampAllotments_EventScript_Stake_12
# 957 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_3
PinestampAllotments_EventScript_Stake_8:
# 959 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_4
# 960 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8004, ALLOTMENT_STALL_GREENGROCER
	goto_if_eq PinestampAllotments_EventScript_Stake_24
PinestampAllotments_EventScript_Stake_23:
# 963 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_6, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_Stake_1

PinestampAllotments_EventScript_Stake_6:
# 978 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 979 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_12
	return

PinestampAllotments_EventScript_Stake_10:
# 951 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_0
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_11:
# 953 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_1
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_12:
# 955 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_2
	goto PinestampAllotments_EventScript_Stake_8

PinestampAllotments_EventScript_Stake_16:
# 967 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_7
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_17:
# 969 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_8
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_18:
# 971 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_9
	goto PinestampAllotments_EventScript_Stake_14

PinestampAllotments_EventScript_Stake_21:
# 984 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
# 985 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_13
	return

PinestampAllotments_EventScript_Stake_24:
# 961 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Stake_Text_5
	goto PinestampAllotments_EventScript_Stake_23

PinestampAllotments_EventScript_Stake_27:
# 993 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Stake_Text_14
	goto PinestampAllotments_EventScript_Stake_26


PinestampAllotments_EventScript_Stall::
# 1008 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1009 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushStallMenu
# 1010 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1011 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_StallBusiness
	return


PinestampAllotments_EventScript_StallBusiness::
# 1017 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1018 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_KITCHEN, PinestampAllotments_EventScript_StallBusiness_3
# 1022 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_STAKE, PinestampAllotments_EventScript_StallBusiness_4
PinestampAllotments_EventScript_StallBusiness_1:
	return

PinestampAllotments_EventScript_StallBusiness_3:
# 1019 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_KITCHEN
# 1020 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
# 1021 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_RESULT, MULTI_B_PRESSED
	goto PinestampAllotments_EventScript_StallBusiness_1

PinestampAllotments_EventScript_StallBusiness_4:
# 1023 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Stake
# 1024 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_RESULT, MULTI_B_PRESSED
	goto PinestampAllotments_EventScript_StallBusiness_1


PinestampAllotments_EventScript_Grind:
# 1032 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGrindAmounts
# 1033 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Grind_2
# 1037 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Grind_Text_1
# 1038 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1039 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1040 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Grind_5
# 1043 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GrindWheat
# 1044 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_SWAP_NO_ROOM
	goto_if_eq PinestampAllotments_EventScript_Grind_8
# 1048 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_ROCK_THROW
# 1049 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_3
	return

PinestampAllotments_EventScript_Grind_2:
# 1034 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_0
	return

PinestampAllotments_EventScript_Grind_5:
	return

PinestampAllotments_EventScript_Grind_8:
# 1045 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Grind_Text_2
	return


PinestampAllotments_EventScript_Miller::
# 1054 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 1055 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 1056 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1057 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Miller_2
# 1062 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_MILLER
# 1063 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 1064 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 1065 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 1066 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 1067 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 1068 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Miller_6
# 1069 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Miller_7
# 1070 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_3
PinestampAllotments_EventScript_Miller_4:
# 1072 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 1073 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1074 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SWAP, PinestampAllotments_EventScript_Miller_11
# 1076 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_GRIND, PinestampAllotments_EventScript_Miller_12
PinestampAllotments_EventScript_Miller_9:
# 1079 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Miller_Text_4
# 1080 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Miller_2:
# 1058 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Miller_Text_0
# 1059 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Miller_6:
# 1068 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_1
	goto PinestampAllotments_EventScript_Miller_4

PinestampAllotments_EventScript_Miller_7:
# 1069 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Miller_Text_2
	goto PinestampAllotments_EventScript_Miller_4

PinestampAllotments_EventScript_Miller_11:
# 1075 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Swap
	goto PinestampAllotments_EventScript_Miller_9

PinestampAllotments_EventScript_Miller_12:
# 1077 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Grind
	goto PinestampAllotments_EventScript_Miller_9


PinestampAllotments_EventScript_SeedMerchant::
# 1085 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 1086 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 1087 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1088 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_SeedMerchant_2
# 1093 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_MERCHANT
# 1094 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_Chat
# 1095 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 1096 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 1097 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 1098 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8009
# 1099 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_SeedMerchant_6
# 1100 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_SeedMerchant_7
# 1101 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_3
PinestampAllotments_EventScript_SeedMerchant_4:
# 1103 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 1104 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1105 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_BUY, PinestampAllotments_EventScript_SeedMerchant_11
# 1110 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SELL, PinestampAllotments_EventScript_SeedMerchant_12
# 1119 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_TALK_SWAP, PinestampAllotments_EventScript_SeedMerchant_13
PinestampAllotments_EventScript_SeedMerchant_9:
# 1122 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_7
# 1123 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_SeedMerchant_2:
# 1089 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_0
# 1090 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_SeedMerchant_6:
# 1099 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_1
	goto PinestampAllotments_EventScript_SeedMerchant_4

PinestampAllotments_EventScript_SeedMerchant_7:
# 1100 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_2
	goto PinestampAllotments_EventScript_SeedMerchant_4

PinestampAllotments_EventScript_SeedMerchant_11:
# 1106 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_MERCHANT
# 1107 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 0, 0
# 1108 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedMerchant_Text_4
# 1109 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SeedShop
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_12:
# 1111 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_MERCHANT
# 1112 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 1113 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_SeedMerchant_14
# 1116 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_6
# 1117 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_13:
# 1120 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Swap
	goto PinestampAllotments_EventScript_SeedMerchant_9

PinestampAllotments_EventScript_SeedMerchant_14:
# 1114 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SeedMerchant_Text_5
	goto PinestampAllotments_EventScript_SeedMerchant_9


PinestampAllotments_EventScript_Combee::
# 1129 "data/maps/PinestampAllotments/scripts.pory"
	lock
# 1130 "data/maps/PinestampAllotments/scripts.pory"
	faceplayer
# 1131 "data/maps/PinestampAllotments/scripts.pory"
	waitse
# 1132 "data/maps/PinestampAllotments/scripts.pory"
	playmoncry SPECIES_COMBEE, CRY_MODE_NORMAL
# 1133 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Combee_Text_0
# 1134 "data/maps/PinestampAllotments/scripts.pory"
	waitmoncry
# 1135 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1136 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1137 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_PERK_HONEY
# 1138 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckTreat
# 1139 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Combee_2
# 1144 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Combee_Text_2
PinestampAllotments_EventScript_Combee_1:
# 1146 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1147 "data/maps/PinestampAllotments/scripts.pory"
	release
	end

PinestampAllotments_EventScript_Combee_2:
# 1140 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Combee_Text_1
# 1141 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8005, ITEM_HONEY
# 1142 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TakeTreat
	goto PinestampAllotments_EventScript_Combee_1


PinestampAllotments_EventScript_SeedShop::
# 1155 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1156 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeedShop
# 1157 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_SeedShop_2:
# 1158 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_SeedShop_3
# 1174 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_SeedShop_3:
# 1159 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuySeeds
# 1160 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1161 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_DONE, PinestampAllotments_EventScript_SeedShop_7
# 1165 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_NO_MONEY, PinestampAllotments_EventScript_SeedShop_8
# 1168 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_2
PinestampAllotments_EventScript_SeedShop_5:
# 1170 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1171 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeedShop
# 1172 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 14, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_SeedShop_2

PinestampAllotments_EventScript_SeedShop_7:
# 1162 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1163 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1164 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_0
	goto PinestampAllotments_EventScript_SeedShop_5

PinestampAllotments_EventScript_SeedShop_8:
# 1166 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SeedShop_Text_1
	goto PinestampAllotments_EventScript_SeedShop_5


PinestampAllotments_EventScript_FurnitureShop::
# 1180 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1181 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushFurniture
# 1182 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
PinestampAllotments_EventScript_FurnitureShop_2:
# 1183 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_FurnitureShop_3
# 1199 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_FurnitureShop_3:
# 1184 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_BuyFurniture
# 1185 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1186 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_DONE, PinestampAllotments_EventScript_FurnitureShop_7
# 1190 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_BUY_NO_MONEY, PinestampAllotments_EventScript_FurnitureShop_8
# 1193 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_2
PinestampAllotments_EventScript_FurnitureShop_5:
# 1195 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1196 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushFurniture
# 1197 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto PinestampAllotments_EventScript_FurnitureShop_2

PinestampAllotments_EventScript_FurnitureShop_7:
# 1187 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1188 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1189 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_0
	goto PinestampAllotments_EventScript_FurnitureShop_5

PinestampAllotments_EventScript_FurnitureShop_8:
# 1191 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_FurnitureShop_Text_1
	goto PinestampAllotments_EventScript_FurnitureShop_5


PinestampAllotments_EventScript_SellGoods::
# 1206 "data/maps/PinestampAllotments/scripts.pory"
	showmoneybox 0, 0
PinestampAllotments_EventScript_SellGoods_2:
# 1207 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_SellGoods_3
PinestampAllotments_EventScript_SellGoods_1:
# 1240 "data/maps/PinestampAllotments/scripts.pory"
	hidemoneybox
	return

PinestampAllotments_EventScript_SellGoods_3:
# 1208 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SellGoods_Text_0
# 1209 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1210 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGoodsToSell
# 1211 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 12, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1212 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_SellGoods_6
# 1215 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1216 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_SELL_EVERYTHING
	goto_if_eq PinestampAllotments_EventScript_SellGoods_9
# 1219 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_HowMany
PinestampAllotments_EventScript_SellGoods_8:
# 1221 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_SellGoods_14
PinestampAllotments_EventScript_SellGoods_12:
# 1238 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CountGoodsToSell
	goto PinestampAllotments_EventScript_SellGoods_2

PinestampAllotments_EventScript_SellGoods_6:
	goto PinestampAllotments_EventScript_SellGoods_1

PinestampAllotments_EventScript_SellGoods_9:
# 1217 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SellGoods_Text_1, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_SellGoods_8

PinestampAllotments_EventScript_SellGoods_13:
# 1222 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_SellGoods
# 1223 "data/maps/PinestampAllotments/scripts.pory"
	updatemoneybox
# 1224 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SHOP
# 1225 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SellGoods_Text_2
# 1226 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8004, ALLOTMENT_BUYER_MERCHANT
	goto_if_ne PinestampAllotments_EventScript_SellGoods_17
	goto PinestampAllotments_EventScript_SellGoods_12

PinestampAllotments_EventScript_SellGoods_14:
# 1221 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne PinestampAllotments_EventScript_SellGoods_13
	goto PinestampAllotments_EventScript_SellGoods_12

PinestampAllotments_EventScript_SellGoods_17:
# 1227 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckOutsold
# 1228 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_SellGoods_19
	goto PinestampAllotments_EventScript_SellGoods_12

PinestampAllotments_EventScript_SellGoods_19:
# 1229 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1230 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1231 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_SellGoods_Text_3
# 1232 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 1233 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1234 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SellGoods_Text_4
	goto PinestampAllotments_EventScript_SellGoods_12


PinestampAllotments_EventScript_HowMany:
# 1245 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMood
# 1246 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1247 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_WANTED, PinestampAllotments_EventScript_HowMany_3
# 1249 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_GLUT, PinestampAllotments_EventScript_HowMany_4
# 1251 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MOOD_ENOUGH, PinestampAllotments_EventScript_HowMany_5
# 1254 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_3
PinestampAllotments_EventScript_HowMany_1:
# 1256 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1257 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushAmounts
# 1258 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 16, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	return

PinestampAllotments_EventScript_HowMany_3:
# 1248 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_0
	goto PinestampAllotments_EventScript_HowMany_1

PinestampAllotments_EventScript_HowMany_4:
# 1250 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_1
	goto PinestampAllotments_EventScript_HowMany_1

PinestampAllotments_EventScript_HowMany_5:
# 1252 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_HowMany_Text_2
	goto PinestampAllotments_EventScript_HowMany_1


PinestampAllotments_EventScript_Plot::
# 1265 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1266 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1267 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1268 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_NOT_YOURS, PinestampAllotments_EventScript_Plot_3
# 1270 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_NO_SEEDS, PinestampAllotments_EventScript_Plot_4
# 1272 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_BARE, PinestampAllotments_EventScript_Plot_5
# 1274 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_DRY, PinestampAllotments_EventScript_Plot_6
# 1277 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_WET, PinestampAllotments_EventScript_Plot_7
# 1281 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLOT_RIPE, PinestampAllotments_EventScript_Plot_8
# 1303 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_8
PinestampAllotments_EventScript_Plot_1:
# 1305 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1306 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Plot_3:
# 1269 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_0
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_4:
# 1271 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_1
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_5:
# 1273 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Sow
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_6:
# 1275 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TimeLeft
# 1276 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferWater
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_7:
# 1278 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_TimeLeft
# 1279 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_2
# 1280 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferMulch
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_8:
# 1282 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, FALSE
# 1283 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CanUseTractor
# 1284 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_11
PinestampAllotments_EventScript_Plot_10:
# 1288 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HarvestPlot
# 1289 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_SUCCESS
# 1290 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1291 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_14
# 1293 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_15
# 1296 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_6
PinestampAllotments_EventScript_Plot_13:
# 1298 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq PinestampAllotments_EventScript_Plot_20
PinestampAllotments_EventScript_Plot_19:
# 1301 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Extras
	goto PinestampAllotments_EventScript_Plot_1

PinestampAllotments_EventScript_Plot_11:
# 1285 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_3, MSGBOX_YESNO
# 1286 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
	goto PinestampAllotments_EventScript_Plot_10

PinestampAllotments_EventScript_Plot_14:
# 1292 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_4
	goto PinestampAllotments_EventScript_Plot_13

PinestampAllotments_EventScript_Plot_15:
# 1294 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_5
	goto PinestampAllotments_EventScript_Plot_13

PinestampAllotments_EventScript_Plot_20:
# 1299 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Plot_Text_7
	goto PinestampAllotments_EventScript_Plot_19


PinestampAllotments_EventScript_TimeLeft:
# 1311 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, 1
	goto_if_le PinestampAllotments_EventScript_TimeLeft_2
# 1314 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_1
PinestampAllotments_EventScript_TimeLeft_1:
# 1316 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPlotMulch
# 1317 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_TimeLeft_6
PinestampAllotments_EventScript_TimeLeft_5:
	return

PinestampAllotments_EventScript_TimeLeft_2:
# 1312 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_0
	goto PinestampAllotments_EventScript_TimeLeft_1

PinestampAllotments_EventScript_TimeLeft_6:
# 1318 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_TimeLeft_Text_2
	goto PinestampAllotments_EventScript_TimeLeft_5


PinestampAllotments_EventScript_OfferMulch:
# 1325 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckMulch
# 1326 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_2
# 1329 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferMulch_Text_0, MSGBOX_YESNO
# 1330 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_5
# 1333 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_OfferMulch_Text_1
# 1334 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1335 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushMulches
# 1336 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1337 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_OfferMulch_8
# 1340 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1341 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SpreadMulch
	return

PinestampAllotments_EventScript_OfferMulch_2:
	return

PinestampAllotments_EventScript_OfferMulch_5:
	return

PinestampAllotments_EventScript_OfferMulch_8:
	return


PinestampAllotments_EventScript_SpreadMulch:
# 1347 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DescribeMulch
# 1348 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_SpreadMulch_2
# 1351 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_1, MSGBOX_YESNO
PinestampAllotments_EventScript_SpreadMulch_1:
# 1353 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_SpreadMulch_6
PinestampAllotments_EventScript_SpreadMulch_5:
	return

PinestampAllotments_EventScript_SpreadMulch_2:
# 1349 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_0, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_SpreadMulch_1

PinestampAllotments_EventScript_SpreadMulch_6:
# 1354 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_MulchRow
# 1355 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1356 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_DescribeMulch
# 1357 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_SpreadMulch_Text_2
	goto PinestampAllotments_EventScript_SpreadMulch_5


PinestampAllotments_EventScript_UseMulch::
# 1364 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1365 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1366 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_ITEM_ID
# 1367 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_SpreadMulch
# 1368 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1369 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


PinestampAllotments_EventScript_Extras:
# 1375 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetExtra
PinestampAllotments_EventScript_Extras_2:
# 1376 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_EXTRA_NONE
	goto_if_ne PinestampAllotments_EventScript_Extras_3
	return

PinestampAllotments_EventScript_Extras_3:
# 1377 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1378 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_SAVED_SEEDS, PinestampAllotments_EventScript_Extras_7
# 1380 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_SEEDS, PinestampAllotments_EventScript_Extras_8
# 1382 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_CROP, PinestampAllotments_EventScript_Extras_9
# 1384 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_EXTRA_GROWS_AGAIN, PinestampAllotments_EventScript_Extras_10
PinestampAllotments_EventScript_Extras_5:
# 1387 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetExtra
	goto PinestampAllotments_EventScript_Extras_2

PinestampAllotments_EventScript_Extras_7:
# 1379 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_0
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_8:
# 1381 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_1
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_9:
# 1383 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_2
	goto PinestampAllotments_EventScript_Extras_5

PinestampAllotments_EventScript_Extras_10:
# 1385 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Extras_Text_3
	goto PinestampAllotments_EventScript_Extras_5


PinestampAllotments_EventScript_Sow:
# 1393 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Sow_Text_0
# 1394 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1395 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushSeeds
# 1396 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1397 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Sow_2
# 1400 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1401 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, FALSE
# 1402 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CanUseTractor
# 1403 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Sow_5
PinestampAllotments_EventScript_Sow_4:
# 1407 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PlantPlot
# 1408 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1409 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_gt PinestampAllotments_EventScript_Sow_8
# 1412 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_3
PinestampAllotments_EventScript_Sow_7:
# 1414 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetCompost
# 1415 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampAllotments_EventScript_Sow_12
PinestampAllotments_EventScript_Sow_11:
# 1423 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1424 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PLOT_DRY
	goto_if_eq PinestampAllotments_EventScript_Sow_15
PinestampAllotments_EventScript_Sow_14:
	return

PinestampAllotments_EventScript_Sow_2:
	return

PinestampAllotments_EventScript_Sow_5:
# 1404 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_1, MSGBOX_YESNO
# 1405 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8007, VAR_RESULT
	goto PinestampAllotments_EventScript_Sow_4

PinestampAllotments_EventScript_Sow_8:
# 1410 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_2
	goto PinestampAllotments_EventScript_Sow_7

PinestampAllotments_EventScript_Sow_12:
# 1416 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_4, MSGBOX_YESNO
# 1417 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_Sow_17
	goto PinestampAllotments_EventScript_Sow_11

PinestampAllotments_EventScript_Sow_15:
# 1425 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_OfferWater
	goto PinestampAllotments_EventScript_Sow_14

PinestampAllotments_EventScript_Sow_17:
# 1418 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CompostPlot
# 1419 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1420 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Sow_Text_5
	goto PinestampAllotments_EventScript_Sow_11


PinestampAllotments_EventScript_OfferWater:
	checkitem ITEM_WAILMER_PAIL
# 0 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_OfferWater_2
# 1435 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_UPGRADE_SHED
# 1436 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckUpgrade
# 1437 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_OfferWater_5
# 1440 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_2, MSGBOX_YESNO
PinestampAllotments_EventScript_OfferWater_4:
# 1442 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_OfferWater_9
PinestampAllotments_EventScript_OfferWater_8:
	return

PinestampAllotments_EventScript_OfferWater_2:
# 1432 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_0
	return

PinestampAllotments_EventScript_OfferWater_5:
# 1438 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_OfferWater_Text_1, MSGBOX_YESNO
	goto PinestampAllotments_EventScript_OfferWater_4

PinestampAllotments_EventScript_OfferWater_9:
# 1443 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Water
	goto PinestampAllotments_EventScript_OfferWater_8


PinestampAllotments_EventScript_Water:
# 1449 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1450 "data/maps/PinestampAllotments/scripts.pory"
	special DoWateringBerryTreeAnim
# 1451 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_WaterPlot
	return


PinestampAllotments_EventScript_UsePail::
# 1457 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1458 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckPlot
# 1459 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Water
# 1460 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


PinestampAllotments_EventScript_Store::
# 1467 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1468 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1469 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Store_2
# 1474 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SCREEN_STORE
# 1475 "data/maps/PinestampAllotments/scripts.pory"
	fadescreen FADE_TO_BLACK
# 1476 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_OpenScreen
# 1477 "data/maps/PinestampAllotments/scripts.pory"
	waitstate
# 1478 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Store_2:
# 1470 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Store_Text_0
# 1471 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


PinestampAllotments_EventScript_Barn:
# 1483 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Barn_Text_0
# 1484 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1485 "data/maps/PinestampAllotments/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampAllotments_EventScript_Barn_Text_1, PinestampAllotments_EventScript_Barn_Text_2, PinestampAllotments_EventScript_Barn_Text_3
# 1486 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1487 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Barn_3
# 1490 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Barn_4
PinestampAllotments_EventScript_Barn_1:
	return

PinestampAllotments_EventScript_Barn_3:
# 1488 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1489 "data/maps/PinestampAllotments/scripts.pory"
	goto PinestampAllotments_EventScript_Store
	goto PinestampAllotments_EventScript_Barn_1

PinestampAllotments_EventScript_Barn_4:
# 1491 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1492 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_MILL
# 1493 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
	goto PinestampAllotments_EventScript_Barn_1


PinestampAllotments_EventScript_Overgrown::
# 1501 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1502 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetLand
# 1503 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 1504 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1505 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_Overgrown_3
# 1507 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_Overgrown_4
# 1509 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_Overgrown_5
# 1511 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_Overgrown_6
# 1514 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Rockfall
# 1515 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1516 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_1:
# 1519 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1520 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Overgrown_9
# 1524 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_FindHelper
# 1525 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1526 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_HELPER_READY, PinestampAllotments_EventScript_Overgrown_13
# 1531 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_HELPER_TOO_LOW, PinestampAllotments_EventScript_Overgrown_14
PinestampAllotments_EventScript_Overgrown_11:
# 1534 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1535 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_3:
# 1506 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_0
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_4:
# 1508 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_1
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_5:
# 1510 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_2
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_6:
# 1512 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_3
	goto PinestampAllotments_EventScript_Overgrown_1

PinestampAllotments_EventScript_Overgrown_9:
# 1521 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Overgrown_13:
# 1527 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_4, MSGBOX_YESNO
# 1528 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_Overgrown_15
	goto PinestampAllotments_EventScript_Overgrown_11

PinestampAllotments_EventScript_Overgrown_14:
# 1532 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Overgrown_Text_5
	goto PinestampAllotments_EventScript_Overgrown_11

PinestampAllotments_EventScript_Overgrown_15:
# 1529 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearLand
	goto PinestampAllotments_EventScript_Overgrown_11


PinestampAllotments_EventScript_Rockfall:
# 1542 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Rockfall_Text_0
# 1543 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1544 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Rockfall_2
# 1547 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckNorthPath
# 1548 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_PATH_READY
	goto_if_eq PinestampAllotments_EventScript_Rockfall_5
# 1555 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetFriendCount
# 1556 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_RESIDENT_COUNT
	goto_if_eq PinestampAllotments_EventScript_Rockfall_8
# 1560 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Rockfall_Text_3
# 1561 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowAllHearts
# 1562 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1563 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1564 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
	return

PinestampAllotments_EventScript_Rockfall_2:
	return

PinestampAllotments_EventScript_Rockfall_5:
# 1549 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Rockfall_Text_1, MSGBOX_YESNO
# 1550 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampAllotments_EventScript_Rockfall_11
PinestampAllotments_EventScript_Rockfall_10:
	return

PinestampAllotments_EventScript_Rockfall_8:
# 1557 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Rockfall_Text_2
	return

PinestampAllotments_EventScript_Rockfall_11:
# 1551 "data/maps/PinestampAllotments/scripts.pory"
	goto PinestampAllotments_EventScript_GatherEverybody
	goto PinestampAllotments_EventScript_Rockfall_10


PinestampAllotments_EventScript_GatherEverybody:
# 1570 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1571 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GatherEverybody
# 1572 "data/maps/PinestampAllotments/scripts.pory"
	warp MAP_PINESTAMP_ALLOTMENTS, 25, 13
# 1573 "data/maps/PinestampAllotments/scripts.pory"
	waitstate
# 1574 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


# 1578 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_FaceUp:
# 1578 "data/maps/PinestampAllotments/scripts.pory"
	face_up
	step_end

# 1579 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_TurnToPlayer:
# 1579 "data/maps/PinestampAllotments/scripts.pory"
	face_right
	step_end

# 1580 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Heave:
# 1581 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_fast_up
# 1581 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_fast_up
# 1582 "data/maps/PinestampAllotments/scripts.pory"
	delay_8
# 1583 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_faster_up
# 1583 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_faster_up
# 1583 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_faster_up
# 1583 "data/maps/PinestampAllotments/scripts.pory"
	walk_in_place_faster_up
	step_end

# 1585 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Cheer:
# 1586 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_up
# 1587 "data/maps/PinestampAllotments/scripts.pory"
	delay_4
# 1588 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_up
	step_end

PinestampAllotments_EventScript_AllTogether::
# 1592 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1593 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_TEMP_2, 0
# 1594 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampAllotments_Movement_FaceUp
# 1595 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1596 "data/maps/PinestampAllotments/scripts.pory"
	delay 30
# 1597 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_SENG, PinestampAllotments_Movement_TurnToPlayer
# 1598 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1599 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_0
# 1600 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1601 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_SENG, PinestampAllotments_Movement_FaceUp
# 1602 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1603 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_1
# 1604 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1605 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PLAYER, PinestampAllotments_Movement_Heave
# 1606 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_SENG, PinestampAllotments_Movement_Heave
# 1607 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_BAKER, PinestampAllotments_Movement_Heave
# 1608 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_BEEKEEPER, PinestampAllotments_Movement_Heave
# 1609 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_COLLECTOR, PinestampAllotments_Movement_Heave
# 1610 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_FAMILY, PinestampAllotments_Movement_Heave
# 1611 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_CARVER, PinestampAllotments_Movement_Heave
# 1612 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_MILLER, PinestampAllotments_Movement_Heave
# 1613 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_MERCHANT, PinestampAllotments_Movement_Heave
# 1614 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, 1
# 1615 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8005, 1
# 1616 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8006, 8
# 1617 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, 5
# 1618 "data/maps/PinestampAllotments/scripts.pory"
	special ShakeCamera
# 1619 "data/maps/PinestampAllotments/scripts.pory"
	waitstate
# 1620 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1621 "data/maps/PinestampAllotments/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 1622 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_ROCK_THROW
# 1623 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1624 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_STRENGTH
# 1625 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1626 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_ROCK_THROW
# 1627 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_LAND_ROCKFALL
# 1628 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ClearLandHere
# 1629 "data/maps/PinestampAllotments/scripts.pory"
	delay 30
# 1630 "data/maps/PinestampAllotments/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 1631 "data/maps/PinestampAllotments/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 1632 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_BAKER, PinestampAllotments_Movement_Cheer
# 1633 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_COLLECTOR, PinestampAllotments_Movement_Cheer
# 1634 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_FAMILY, PinestampAllotments_Movement_Cheer
# 1635 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_MERCHANT, PinestampAllotments_Movement_Cheer
# 1636 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_AllTogether_Text_2
# 1637 "data/maps/PinestampAllotments/scripts.pory"
	waitfanfare
# 1638 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1639 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1640 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPING_SENG, PinestampAllotments_Movement_TurnToPlayer
# 1641 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement 0
# 1642 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_3
# 1643 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_4
# 1644 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_AllTogether_Text_5
# 1645 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1646 "data/maps/PinestampAllotments/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 1647 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_SENG
# 1648 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_BAKER
# 1649 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_BEEKEEPER
# 1650 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_COLLECTOR
# 1651 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_FAMILY
# 1652 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_CARVER
# 1653 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_MILLER
# 1654 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPING_MERCHANT
# 1655 "data/maps/PinestampAllotments/scripts.pory"
	delay 16
# 1656 "data/maps/PinestampAllotments/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 1657 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end


# 1661 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_Movement_Helper:
# 1662 "data/maps/PinestampAllotments/scripts.pory"
	delay_16
# 1663 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_down
# 1664 "data/maps/PinestampAllotments/scripts.pory"
	delay_8
# 1665 "data/maps/PinestampAllotments/scripts.pory"
	jump_in_place_down
# 1666 "data/maps/PinestampAllotments/scripts.pory"
	delay_16
	step_end

PinestampAllotments_EventScript_ClearLand:
# 1671 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1672 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PrepareHelper
# 1673 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x800A, VAR_RESULT
# 1674 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_2
PinestampAllotments_EventScript_ClearLand_1:
# 1680 "data/maps/PinestampAllotments/scripts.pory"
	playmoncry VAR_0x8007, CRY_MODE_NORMAL
# 1681 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_5
PinestampAllotments_EventScript_ClearLand_4:
# 1685 "data/maps/PinestampAllotments/scripts.pory"
	waitmoncry
# 1686 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1687 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_ClearLand_9
# 1688 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_ClearLand_10
# 1689 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearLand_11
# 1690 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_3
PinestampAllotments_EventScript_ClearLand_7:
# 1692 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1693 "data/maps/PinestampAllotments/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 1694 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearingSound
# 1695 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1696 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_ClearingSound
# 1697 "data/maps/PinestampAllotments/scripts.pory"
	delay 24
# 1698 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ClearLandHere
# 1699 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x800A, TRUE
	goto_if_eq PinestampAllotments_EventScript_ClearLand_14
PinestampAllotments_EventScript_ClearLand_13:
# 1702 "data/maps/PinestampAllotments/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 1703 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1704 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_BRUSH, PinestampAllotments_EventScript_ClearLand_18
# 1706 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_YARD, PinestampAllotments_EventScript_ClearLand_19
# 1708 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearLand_20
# 1711 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_7
PinestampAllotments_EventScript_ClearLand_16:
	return

PinestampAllotments_EventScript_ClearLand_2:
# 1675 "data/maps/PinestampAllotments/scripts.pory"
	clearflag FLAG_TEMP_12
# 1676 "data/maps/PinestampAllotments/scripts.pory"
	setobjectxyperm LOCALID_PINESTAMP_HELPER, VAR_0x8008, VAR_0x8009
# 1677 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_BALL_OPEN
# 1678 "data/maps/PinestampAllotments/scripts.pory"
	addobject LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_1

PinestampAllotments_EventScript_ClearLand_5:
# 1682 "data/maps/PinestampAllotments/scripts.pory"
	applymovement LOCALID_PINESTAMP_HELPER, PinestampAllotments_Movement_Helper
# 1683 "data/maps/PinestampAllotments/scripts.pory"
	waitmovement LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_4

PinestampAllotments_EventScript_ClearLand_9:
# 1687 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_0
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_10:
# 1688 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_1
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_11:
# 1689 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_2
	goto PinestampAllotments_EventScript_ClearLand_7

PinestampAllotments_EventScript_ClearLand_14:
# 1700 "data/maps/PinestampAllotments/scripts.pory"
	removeobject LOCALID_PINESTAMP_HELPER
	goto PinestampAllotments_EventScript_ClearLand_13

PinestampAllotments_EventScript_ClearLand_18:
# 1705 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_4
	goto PinestampAllotments_EventScript_ClearLand_16

PinestampAllotments_EventScript_ClearLand_19:
# 1707 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_5
	goto PinestampAllotments_EventScript_ClearLand_16

PinestampAllotments_EventScript_ClearLand_20:
# 1709 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_ClearLand_Text_6
	goto PinestampAllotments_EventScript_ClearLand_16


PinestampAllotments_EventScript_ClearingSound:
# 1717 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_0x8004
# 1718 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_ROCKS, PinestampAllotments_EventScript_ClearingSound_3
# 1719 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_LAND_TREES, PinestampAllotments_EventScript_ClearingSound_4
# 1720 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_CUT
PinestampAllotments_EventScript_ClearingSound_1:
	return

PinestampAllotments_EventScript_ClearingSound_3:
# 1718 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_STRENGTH
	goto PinestampAllotments_EventScript_ClearingSound_1

PinestampAllotments_EventScript_ClearingSound_4:
# 1719 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_VITAL_THROW2
	goto PinestampAllotments_EventScript_ClearingSound_1


PinestampAllotments_EventScript_Place::
# 1728 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1729 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetPlace
# 1730 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1731 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BED2_MARKER, PinestampAllotments_EventScript_Place_3
# 1733 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BED3_MARKER, PinestampAllotments_EventScript_Place_4
# 1735 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BARN_SPOT, PinestampAllotments_EventScript_Place_5
# 1737 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_GREENHOUSE_SPOT, PinestampAllotments_EventScript_Place_6
# 1739 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_SHED, PinestampAllotments_EventScript_Place_7
# 1747 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_COMPOST, PinestampAllotments_EventScript_Place_8
# 1749 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_BARN, PinestampAllotments_EventScript_Place_9
# 1751 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_GREENHOUSE, PinestampAllotments_EventScript_Place_10
# 1753 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_PUMP, PinestampAllotments_EventScript_Place_11
# 1755 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_SCARECROW, PinestampAllotments_EventScript_Place_12
# 1757 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_PLACE_TRACTOR, PinestampAllotments_EventScript_Place_13
# 1760 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_WestRoad
PinestampAllotments_EventScript_Place_1:
# 1762 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1763 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Place_3:
# 1732 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_0
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_4:
# 1734 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_1
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_5:
# 1736 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_2
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_6:
# 1738 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_3
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_7:
# 1740 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_UPGRADE_SHED
# 1741 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckUpgrade
# 1742 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_Place_15
# 1745 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_5
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_8:
# 1748 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Compost
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_9:
# 1750 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_Barn
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_10:
# 1752 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_6
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_11:
# 1754 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_7
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_12:
# 1756 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_8
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_13:
# 1758 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_9
	goto PinestampAllotments_EventScript_Place_1

PinestampAllotments_EventScript_Place_15:
# 1743 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_4
	goto PinestampAllotments_EventScript_Place_1


PinestampAllotments_EventScript_WestRoad:
# 1769 "data/maps/PinestampAllotments/scripts.pory"
	callnative Ranch_GetRoad
# 1770 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1771 "data/maps/PinestampAllotments/scripts.pory"
	case RANCH_ROAD_LAND, PinestampAllotments_EventScript_WestRoad_3
# 1773 "data/maps/PinestampAllotments/scripts.pory"
	case RANCH_ROAD_HEARTS, PinestampAllotments_EventScript_WestRoad_4
# 1776 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_WestRoad_Text_2
PinestampAllotments_EventScript_WestRoad_1:
	return

PinestampAllotments_EventScript_WestRoad_3:
# 1772 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_WestRoad_Text_0
	goto PinestampAllotments_EventScript_WestRoad_1

PinestampAllotments_EventScript_WestRoad_4:
# 1774 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_WestRoad_Text_1
	goto PinestampAllotments_EventScript_WestRoad_1


PinestampAllotments_EventScript_Tractor::
# 1782 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Place_Text_9, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_Compost:
# 1786 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetCompost
# 1787 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_0
# 1788 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushGoodsToCompost
# 1789 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Compost_2
# 1793 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Compost_Text_2
# 1794 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1795 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1796 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Compost_5
# 1799 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 1800 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_PushCompostAmounts
# 1801 "data/maps/PinestampAllotments/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 1802 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq PinestampAllotments_EventScript_Compost_8
# 1805 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_TurnToCompost
# 1806 "data/maps/PinestampAllotments/scripts.pory"
	playse SE_M_DIG
# 1807 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampAllotments_EventScript_Compost_11
# 1810 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_4
PinestampAllotments_EventScript_Compost_10:
	return

PinestampAllotments_EventScript_Compost_2:
# 1790 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_1
	return

PinestampAllotments_EventScript_Compost_5:
	return

PinestampAllotments_EventScript_Compost_8:
	return

PinestampAllotments_EventScript_Compost_11:
# 1808 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Compost_Text_3
	goto PinestampAllotments_EventScript_Compost_10


PinestampAllotments_EventScript_NeighboursPlot::
# 1818 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_NeighboursPlot_Text_0, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_Board::
# 1822 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1823 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Board_Text_0
# 1824 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetTycoon
# 1825 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_SQUEEZE
	goto_if_eq PinestampAllotments_EventScript_Board_2
# 1825 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_CO_OP
	goto_if_eq PinestampAllotments_EventScript_Board_2
PinestampAllotments_EventScript_Board_1:
# 1828 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1829 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampAllotments_EventScript_Board_7
# 1835 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Board_Text_2
# 1836 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1837 "data/maps/PinestampAllotments/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, PinestampAllotments_EventScript_Board_Text_3, PinestampAllotments_EventScript_Board_Text_4, PinestampAllotments_EventScript_Board_Text_5, PinestampAllotments_EventScript_Barn_Text_3
# 1838 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1839 "data/maps/PinestampAllotments/scripts.pory"
	case 0, PinestampAllotments_EventScript_Board_11
# 1842 "data/maps/PinestampAllotments/scripts.pory"
	case 1, PinestampAllotments_EventScript_Board_12
# 1844 "data/maps/PinestampAllotments/scripts.pory"
	case 2, PinestampAllotments_EventScript_Board_13
PinestampAllotments_EventScript_Board_9:
# 1851 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1852 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Board_2:
# 1826 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Board_Text_1
	goto PinestampAllotments_EventScript_Board_1

PinestampAllotments_EventScript_Board_7:
# 1830 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardMarket
# 1831 "data/maps/PinestampAllotments/scripts.pory"
	closemessage
# 1832 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_Board_11:
# 1840 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardMarket
# 1841 "data/maps/PinestampAllotments/scripts.pory"
	call RanchShow_EventScript_Board
	goto PinestampAllotments_EventScript_Board_9

PinestampAllotments_EventScript_Board_12:
# 1843 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampAllotments_EventScript_BoardOrders
	goto PinestampAllotments_EventScript_Board_9

PinestampAllotments_EventScript_Board_13:
# 1845 "data/maps/PinestampAllotments/scripts.pory"
	message PinestampAllotments_EventScript_Board_Text_6
# 1846 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_ShowAllHearts
# 1847 "data/maps/PinestampAllotments/scripts.pory"
	waitmessage
# 1848 "data/maps/PinestampAllotments/scripts.pory"
	waitbuttonpress
# 1849 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_HideHearts
	goto PinestampAllotments_EventScript_Board_9


PinestampAllotments_EventScript_BoardMarket:
# 1857 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckFestival
# 1858 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 1859 "data/maps/PinestampAllotments/scripts.pory"
	callnative RanchTown_CheckClosing
# 1860 "data/maps/PinestampAllotments/scripts.pory"
	copyvar VAR_0x8007, VAR_0x8004
# 1861 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMarketNews
# 1862 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1863 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MARKET_TODAY, PinestampAllotments_EventScript_BoardMarket_3
# 1871 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_MARKET_TOMORROW, PinestampAllotments_EventScript_BoardMarket_4
# 1874 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, 24
	goto_if_eq PinestampAllotments_EventScript_BoardMarket_13
# 1877 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_4
PinestampAllotments_EventScript_BoardMarket_1:
# 1880 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetMarketNews
# 1881 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_5
# 1882 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CheckFestival
# 1883 "data/maps/PinestampAllotments/scripts.pory"
	switch VAR_RESULT
# 1884 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_FESTIVAL_TODAY, PinestampAllotments_EventScript_BoardMarket_8
# 1886 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_FESTIVAL_PLANNED, PinestampAllotments_EventScript_BoardMarket_9
# 1888 "data/maps/PinestampAllotments/scripts.pory"
	case ALLOTMENT_FESTIVAL_STAKES, PinestampAllotments_EventScript_BoardMarket_10
PinestampAllotments_EventScript_BoardMarket_6:
	return

PinestampAllotments_EventScript_BoardMarket_3:
# 1864 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8006, ALLOTMENT_FESTIVAL_TODAY
	goto_if_ne PinestampAllotments_EventScript_BoardMarket_11
	goto PinestampAllotments_EventScript_BoardMarket_1

PinestampAllotments_EventScript_BoardMarket_4:
# 1872 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_2
	goto PinestampAllotments_EventScript_BoardMarket_1

PinestampAllotments_EventScript_BoardMarket_8:
# 1885 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_6
	goto PinestampAllotments_EventScript_BoardMarket_6

PinestampAllotments_EventScript_BoardMarket_9:
# 1887 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_7
	goto PinestampAllotments_EventScript_BoardMarket_6

PinestampAllotments_EventScript_BoardMarket_10:
# 1889 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_CountStakesToGo
# 1890 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_8
	goto PinestampAllotments_EventScript_BoardMarket_6

PinestampAllotments_EventScript_BoardMarket_11:
# 1865 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, 24
	goto_if_eq PinestampAllotments_EventScript_BoardMarket_16
# 1868 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_1
	goto PinestampAllotments_EventScript_BoardMarket_1

PinestampAllotments_EventScript_BoardMarket_13:
# 1875 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_3
	goto PinestampAllotments_EventScript_BoardMarket_1

PinestampAllotments_EventScript_BoardMarket_16:
# 1866 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardMarket_Text_0
	goto PinestampAllotments_EventScript_BoardMarket_1


PinestampAllotments_EventScript_BoardOrders:
# 1896 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8005, 0
# 1897 "data/maps/PinestampAllotments/scripts.pory"
	setvar VAR_0x8007, 0
PinestampAllotments_EventScript_BoardOrders_2:
# 1898 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8005, ALLOTMENT_ORDER_COUNT
	goto_if_lt PinestampAllotments_EventScript_BoardOrders_3
# 1908 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, 0
	goto_if_ne PinestampAllotments_EventScript_BoardOrders_6
PinestampAllotments_EventScript_BoardOrders_5:
# 1911 "data/maps/PinestampAllotments/scripts.pory"
	call PinestampRanch_EventScript_BoardOrder
# 1912 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_0x8007, 0
	goto_if_eq PinestampAllotments_EventScript_BoardOrders_12
PinestampAllotments_EventScript_BoardOrders_11:
	return

PinestampAllotments_EventScript_BoardOrders_3:
# 1899 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetOrder
# 1900 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampAllotments_EventScript_BoardOrders_9
PinestampAllotments_EventScript_BoardOrders_8:
# 1906 "data/maps/PinestampAllotments/scripts.pory"
	addvar VAR_0x8005, 1
	goto PinestampAllotments_EventScript_BoardOrders_2

PinestampAllotments_EventScript_BoardOrders_6:
# 1909 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_2
	goto PinestampAllotments_EventScript_BoardOrders_5

PinestampAllotments_EventScript_BoardOrders_9:
# 1901 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_0
# 1902 "data/maps/PinestampAllotments/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8006
# 1903 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_1
# 1904 "data/maps/PinestampAllotments/scripts.pory"
	addvar VAR_0x8007, 1
	goto PinestampAllotments_EventScript_BoardOrders_8

PinestampAllotments_EventScript_BoardOrders_12:
# 1913 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BoardOrders_Text_3
	goto PinestampAllotments_EventScript_BoardOrders_11


PinestampAllotments_EventScript_Tools::
# 1919 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_Tools_Text_0, MSGBOX_SIGN
	return


PinestampAllotments_EventScript_BedMarker::
# 1923 "data/maps/PinestampAllotments/scripts.pory"
	lockall
# 1924 "data/maps/PinestampAllotments/scripts.pory"
	callnative Allotment_GetState
# 1925 "data/maps/PinestampAllotments/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_eq PinestampAllotments_EventScript_BedMarker_2
# 1928 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BedMarker_Text_1
PinestampAllotments_EventScript_BedMarker_1:
# 1930 "data/maps/PinestampAllotments/scripts.pory"
	releaseall
	end

PinestampAllotments_EventScript_BedMarker_2:
# 1926 "data/maps/PinestampAllotments/scripts.pory"
	msgbox PinestampAllotments_EventScript_BedMarker_Text_0
	goto PinestampAllotments_EventScript_BedMarker_1


# 46 "data/maps/PinestampAllotments/scripts.pory"
PinestampAllotments_EventScript_MeetSeng_Movement_0:
# 46 "data/maps/PinestampAllotments/scripts.pory"
	face_left
	step_end

PinestampAllotments_EventScript_MeetSeng_Text_0:
# 58 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, a visitor! Don't see many of those\n"
	.string "down here.\p"
	.string "Everyone calls me Uncle Seng. I look\n"
	.string "after the allotments.\n"
	.string "Well, I look after what's left of them.$"

PinestampAllotments_EventScript_MeetSeng_Text_1:
# 59 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the town used to grow something\n"
	.string "here. Then people got busy, and the\l"
	.string "weeds didn't.\p"
	.string "That bed behind me has been empty for\n"
	.string "years. Good soil, too.$"

PinestampAllotments_EventScript_OfferBed_Text_0:
# 74 "data/maps/PinestampAllotments/scripts.pory"
	.string "How about it? Would you like to grow\n"
	.string "something?$"

PinestampAllotments_EventScript_OfferBed_Text_1:
# 76 "data/maps/PinestampAllotments/scripts.pory"
	.string "No hurry. The soil isn't going anywhere.\p"
	.string "If you change your mind, I'm always\n"
	.string "here.$"

PinestampAllotments_EventScript_OfferBed_Text_2:
# 81 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ha! I knew it. You've got gardener's\n"
	.string "hands.\p"
	.string "You'll need something to water with.$"

PinestampAllotments_EventScript_OfferBed_Text_3:
# 84 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ha! I knew it. You've got gardener's\n"
	.string "hands.\n"
	.string "And you've brought your own pail!$"

PinestampAllotments_EventScript_OfferBed_Text_4:
# 86 "data/maps/PinestampAllotments/scripts.pory"
	.string "And seeds, of course. Pak choi and\n"
	.string "carrots, the easy ones.$"

PinestampAllotments_EventScript_OfferBed_Text_5:
# 88 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received six pak choi seeds\n"
	.string "and six carrot seeds!$"

PinestampAllotments_EventScript_OfferBed_Text_6:
# 92 "data/maps/PinestampAllotments/scripts.pory"
	.string "The gate's on the far side of the bed.\n"
	.string "Off you go!$"

PinestampAllotments_EventScript_HowItWorks_Text_0:
# 98 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's simple. Face a bare patch of soil\n"
	.string "and choose what to sow.\p"
	.string "Water it once, and again when it's grown\n"
	.string "a bit. The more you water, the more you\l"
	.string "pick.$"

PinestampAllotments_EventScript_HowItWorks_Text_1:
# 99 "data/maps/PinestampAllotments/scripts.pory"
	.string "If you ever come across somebody\n"
	.string "selling mulch, buy a bag. One bag does a\l"
	.string "whole row, and each sort does something\l"
	.string "different.$"

PinestampAllotments_EventScript_HowItWorks_Text_2:
# 100 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing dies if you forget. This is a\n"
	.string "garden, not a Gym.\p"
	.string "Whatever you pick goes into the farm\n"
	.string "store, over by the seed sacks.$"

PinestampAllotments_EventScript_HowItWorks_Text_3:
# 101 "data/maps/PinestampAllotments/scripts.pory"
	.string "The berry patch up behind the pond is\n"
	.string "yours as well.\n"
	.string "Ten trees, if you've got the Berries for\l"
	.string "it.$"

PinestampAllotments_EventScript_HowItWorks_Text_4:
# 102 "data/maps/PinestampAllotments/scripts.pory"
	.string "The town has a market on Wednesdays\n"
	.string "and Saturdays. Sell what you grow\l"
	.string "there, and buy better seeds.\p"
	.string "Any other day, try the seed merchant at\n"
	.string "the gate. And the miller likes a swap.\p"
	.string "Check the notice board first. It says\n"
	.string "what people want.$"

PinestampAllotments_EventScript_HowItWorks_Text_5:
# 103 "data/maps/PinestampAllotments/scripts.pory"
	.string "And use the cottage! It comes with the\n"
	.string "bed. The bed in the garden, I mean.\l"
	.string "Though there's one of the other sort\l"
	.string "inside, too.\p"
	.string "There's a work table as well, if you'd\n"
	.string "rather sell something made than\l"
	.string "something muddy.$"

PinestampAllotments_EventScript_HowItWorks_Text_6:
# 104 "data/maps/PinestampAllotments/scripts.pory"
	.string "Grow some wheat and the miller will grind\n"
	.string "it for you. The baker's mad for flour.\p"
	.string "And if you get on well with the market\n"
	.string "people, ask to be a partner. They've all\l"
	.string "got kitchens!$"

PinestampAllotments_EventScript_Seng_Text_0:
# 117 "data/maps/PinestampAllotments/scripts.pory"
	.string "That bed's still empty, you know.$"

PinestampAllotments_EventScript_Seng_Text_1:
# 147 "data/maps/PinestampAllotments/scripts.pory"
	.string "Then I'll get back to my tea.$"

PinestampAllotments_EventScript_Lessons_Text_0:
# 157 "data/maps/PinestampAllotments/scripts.pory"
	.string "Now that you've settled in, let me show\n"
	.string "you how it's all done.\p"
	.string "Just the basics. It won't take long.$"

PinestampAllotments_EventScript_Lessons_Text_1:
# 164 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got something in the ground!\n"
	.string "That bed's been waiting years for this.$"

PinestampAllotments_EventScript_Lessons_Text_2:
# 167 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nice and damp. You've a light touch with\n"
	.string "that pail.\p"
	.string "Have these. Cabbages take their time,\n"
	.string "so get them in early.$"

PinestampAllotments_EventScript_Lessons_Text_3:
# 170 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received six cabbage seeds\n"
	.string "and six carrot seeds!$"

PinestampAllotments_EventScript_Lessons_Text_4:
# 175 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your first harvest! Doesn't it look\n"
	.string "better than anything in a shop?$"

PinestampAllotments_EventScript_Lessons_Text_5:
# 178 "data/maps/PinestampAllotments/scripts.pory"
	.string "You made that? At that old table? My\n"
	.string "wife used to do her pickles there.\p"
	.string "Here. She'd want you to have this.$"

PinestampAllotments_EventScript_Lessons_Text_6:
# 182 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sown, grown and sold! That's all there is\n"
	.string "to it. The rest is weather.$"

PinestampAllotments_EventScript_Lessons_Text_7:
# 184 "data/maps/PinestampAllotments/scripts.pory"
	.string "You'd better have this, then. I'm too old\n"
	.string "to use it.$"

PinestampAllotments_EventScript_Lessons_Text_8:
# 188 "data/maps/PinestampAllotments/scripts.pory"
	.string "Teach Cut to one of your Pokémon, then\n"
	.string "walk down the road to where the brush\l"
	.string "starts.\p"
	.string "There's a lot more farm under there. If\n"
	.string "you clear it, it's yours.$"

PinestampAllotments_EventScript_Lessons_Text_9:
# 195 "data/maps/PinestampAllotments/scripts.pory"
	.string "Out of seeds? It happens to all of us.\p"
	.string "Here, have some of my pak choi. I always\n"
	.string "save too many.$"

PinestampAllotments_EventScript_Lessons_Text_10:
# 198 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received some pak choi\n"
	.string "seeds!$"

PinestampAllotments_EventScript_Lessons_Text_11:
# 211 "data/maps/PinestampAllotments/scripts.pory"
	.string "Have you seen your beds? There's\n"
	.string "something ready to pick!$"

PinestampAllotments_EventScript_Lessons_Text_12:
# 213 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your crops could do with a drink, I'd\n"
	.string "say.$"

PinestampAllotments_EventScript_Lessons_Text_13:
# 215 "data/maps/PinestampAllotments/scripts.pory"
	.string "The rice is ready to cut, up on the\n"
	.string "terraces. You can smell it from here!$"

PinestampAllotments_EventScript_Lessons_Text_14:
# 217 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing in the ground and a pocket full\n"
	.string "of seeds! What are you waiting for?$"

PinestampAllotments_EventScript_Lessons_Text_15:
# 219 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's all coming along nicely. Now we wait.\p"
	.string "That's the hard part.$"

PinestampAllotments_EventScript_LessonHint_Text_0:
# 240 "data/maps/PinestampAllotments/scripts.pory"
	.string "First things first. Walk up to your bed,\n"
	.string "face a bare patch and sow something.$"

PinestampAllotments_EventScript_LessonHint_Text_1:
# 242 "data/maps/PinestampAllotments/scripts.pory"
	.string "Next, give something a drink. Face a\n"
	.string "plant and use your Wailmer Pail.$"

PinestampAllotments_EventScript_LessonHint_Text_2:
# 244 "data/maps/PinestampAllotments/scripts.pory"
	.string "Now be patient. When something's ripe,\n"
	.string "go and pick it.\p"
	.string "Pak choi's the quickest. A night in the\n"
	.string "cottage helps, too.$"

PinestampAllotments_EventScript_LessonHint_Text_3:
# 246 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a work table in the cottage. Try\n"
	.string "making something to sell.\p"
	.string "Two carrots and a cabbage make a jar of\n"
	.string "pickles. And there's wheat seed at the\l"
	.string "gate, if you'd like straw for a basket.$"

PinestampAllotments_EventScript_LessonHint_Text_4:
# 248 "data/maps/PinestampAllotments/scripts.pory"
	.string "The market's in town on Wednesdays and\n"
	.string "Saturdays. Take something along and\l"
	.string "sell it!\p"
	.string "The notice board says when the next\n"
	.string "one is.$"

PinestampAllotments_EventScript_MetalCoat_Text_0:
# 254 "data/maps/PinestampAllotments/scripts.pory"
	.string "I had a look in the old tool shed, now\n"
	.string "that we can get to it.\p"
	.string "Mostly spiders. But this was in a drawer.$"

PinestampAllotments_EventScript_MetalCoat_Text_1:
# 257 "data/maps/PinestampAllotments/scripts.pory"
	.string "No room in your Bag? I'll hang on to it.$"

PinestampAllotments_EventScript_MetalCoat_Text_2:
# 261 "data/maps/PinestampAllotments/scripts.pory"
	.string "Try it on that Scyther of yours. I hear\n"
	.string "they take to it.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_0:
# 268 "data/maps/PinestampAllotments/scripts.pory"
	.string "If you've used that Metal Coat up, I\n"
	.string "could send off for another. They want\l"
	.string "¥3,000 for it. Shall I?$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_1:
# 276 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, you're a bit short. Ask me again\n"
	.string "after the market.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_2:
# 282 "data/maps/PinestampAllotments/scripts.pory"
	.string "Best make some room in your Bag first.$"

PinestampAllotments_EventScript_AnotherMetalCoat_Text_3:
# 288 "data/maps/PinestampAllotments/scripts.pory"
	.string "As luck would have it, the post's just\n"
	.string "been.$"

PinestampAllotments_EventScript_Improve_Text_0:
# 300 "data/maps/PinestampAllotments/scripts.pory"
	.string "I know people who'd build you all sorts.\n"
	.string "But where would we put it?\p"
	.string "Clear some more land first.$"

PinestampAllotments_EventScript_Improve_Text_1:
# 303 "data/maps/PinestampAllotments/scripts.pory"
	.string "Improve it? Look at it! I can't think of\n"
	.string "a single thing it needs.$"

PinestampAllotments_EventScript_Improve_Text_2:
# 307 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like? I know people.\n"
	.string "They'll have it up in no time.$"

PinestampAllotments_EventScript_Improve_Text_3:
# 317 "data/maps/PinestampAllotments/scripts.pory"
	.string "Wild Pokémon pinch a bite now and then.\n"
	.string "A scarecrow would put a stop to that.\l"
	.string "Shall I?$"

PinestampAllotments_EventScript_Improve_Text_4:
# 319 "data/maps/PinestampAllotments/scripts.pory"
	.string "If we fix up the old tool shed, there's a\n"
	.string "hose in there that'll water a whole row\l"
	.string "at once. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_5:
# 321 "data/maps/PinestampAllotments/scripts.pory"
	.string "A compost bay. Put in what you can't\n"
	.string "sell, and dig it in when you sow. Things\l"
	.string "grow a quarter faster! Shall I?$"

PinestampAllotments_EventScript_Improve_Text_6:
# 323 "data/maps/PinestampAllotments/scripts.pory"
	.string "A proper barn! You could keep 99 of\n"
	.string "everything, instead of 30. And there's a\l"
	.string "hand mill for your wheat. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_7:
# 325 "data/maps/PinestampAllotments/scripts.pory"
	.string "A pump, and sprinklers on every bed.\n"
	.string "You'd never carry a pail again. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_8:
# 327 "data/maps/PinestampAllotments/scripts.pory"
	.string "With a greenhouse, whatever you sow is\n"
	.string "a young plant already. Saves you half\l"
	.string "the wait. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_9:
# 329 "data/maps/PinestampAllotments/scripts.pory"
	.string "A kitchen for the cottage! A sink, a\n"
	.string "hob, and the old stove lit at last. You\l"
	.string "could cook anything you know, right at\l"
	.string "home. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_10:
# 331 "data/maps/PinestampAllotments/scripts.pory"
	.string "We'd open up the old wing. You'd have\n"
	.string "twice the room!\p"
	.string "They'll pack your furniture away first.\n"
	.string "Don't worry, it'll all be in the\l"
	.string "catalogue. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_11:
# 333 "data/maps/PinestampAllotments/scripts.pory"
	.string "A tractor! You could sow or harvest a\n"
	.string "whole bed in one go. Shall I?$"

PinestampAllotments_EventScript_Improve_Text_12:
# 337 "data/maps/PinestampAllotments/scripts.pory"
	.string "No hurry. It's not going anywhere, and\n"
	.string "neither am I.$"

PinestampAllotments_EventScript_Improve_Text_13:
# 343 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, you're a bit short. A good market or\n"
	.string "two should do it.$"

PinestampAllotments_EventScript_Improve_Text_14:
# 348 "data/maps/PinestampAllotments/scripts.pory"
	.string "Leave it to me!$"

PinestampAllotments_EventScript_Improve_Text_15:
# 364 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's by the second bed. I gave it\n"
	.string "one of my old hats.$"

PinestampAllotments_EventScript_Improve_Text_16:
# 366 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The shed's all yours, and the\n"
	.string "hose reaches every row.$"

PinestampAllotments_EventScript_Improve_Text_17:
# 368 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's next to the tool shed. You'll\n"
	.string "soon stop noticing the smell.$"

PinestampAllotments_EventScript_Improve_Text_18:
# 370 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! You can see it from the road.\n"
	.string "Everything in the store's been moved\l"
	.string "across, and the hand mill's by the door.$"

PinestampAllotments_EventScript_Improve_Text_19:
# 372 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The pump's by the barn, and the\n"
	.string "beds will water themselves.$"

PinestampAllotments_EventScript_Improve_Text_20:
# 374 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's down by the fourth bed. Mind\n"
	.string "the glass.$"

PinestampAllotments_EventScript_Improve_Text_21:
# 376 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! The stove's lit, and there's a\n"
	.string "kettle on it. I expect to be asked\l"
	.string "round.$"

PinestampAllotments_EventScript_Improve_Text_22:
# 378 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! Go and see. Your furniture's all\n"
	.string "packed away, so you can lay it out\l"
	.string "however you like.$"

PinestampAllotments_EventScript_Improve_Text_23:
# 380 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! It's parked in the yard. Don't\n"
	.string "ask me how it starts.$"

PinestampAllotments_EventScript_LandHint_Text_0:
# 388 "data/maps/PinestampAllotments/scripts.pory"
	.string "The rocks on the road west? There's a\n"
	.string "ranch behind those. It's been in my\l"
	.string "family for a hundred years.\p"
	.string "I'd want to know somebody a bit better\n"
	.string "before I opened that up. Two hearts,\l"
	.string "say.$"

PinestampAllotments_EventScript_LandHint_Text_1:
# 392 "data/maps/PinestampAllotments/scripts.pory"
	.string "Those rocks on the north path. I've had\n"
	.string "a word with everybody, and the whole\l"
	.string "town wants to help!\p"
	.string "Shall I get them all together?$"

PinestampAllotments_EventScript_LandHint_Text_2:
# 396 "data/maps/PinestampAllotments/scripts.pory"
	.string "Say the word when you're ready. They've\n"
	.string "been there this long.$"

PinestampAllotments_EventScript_LandHint_Text_3:
# 401 "data/maps/PinestampAllotments/scripts.pory"
	.string "The brush at the end of the road isn't\n"
	.string "too bad. A Pokémon that knows Cut would\l"
	.string "go right through it.\p"
	.string "I'm fairly sure there's another bed\n"
	.string "under there.$"

PinestampAllotments_EventScript_LandHint_Text_4:
# 403 "data/maps/PinestampAllotments/scripts.pory"
	.string "Up past the hedge there's a yard, with a\n"
	.string "tool shed. But Cut won't get through\l"
	.string "that. It's taller than I am!\p"
	.string "A Scyther, now. That'd do it.$"

PinestampAllotments_EventScript_LandHint_Text_5:
# 405 "data/maps/PinestampAllotments/scripts.pory"
	.string "West of the road it's brambles on top of\n"
	.string "rocks. You'd want something with\l"
	.string "pincers.\p"
	.string "A Scizor! Scyther turn into them, you\n"
	.string "know, if they're given a Metal Coat.$"

PinestampAllotments_EventScript_LandHint_Text_6:
# 411 "data/maps/PinestampAllotments/scripts.pory"
	.string "The old trees at the bottom are the\n"
	.string "last of it. They've been there longer\l"
	.string "than me.\p"
	.string "It'd take a strong Scizor. Level 50, I'd\n"
	.string "say.$"

PinestampAllotments_EventScript_LandHint_Text_7:
# 415 "data/maps/PinestampAllotments/scripts.pory"
	.string "Just the rocks on the north path now.\n"
	.string "That's a job for the whole town.\p"
	.string "Eight of us, if everybody came. The\n"
	.string "number who'd do it for you so far:\l"
	.string "{STR_VAR_1}$"

PinestampAllotments_EventScript_LandHint_Text_8:
# 416 "data/maps/PinestampAllotments/scripts.pory"
	.string "Four hearts each, that's what it'd take.\n"
	.string "There's a list pinned up by the rocks.$"

PinestampAllotments_EventScript_LandHint_Text_9:
# 421 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's all cleared, right up to the top\n"
	.string "terrace. I never thought I'd see it.$"

PinestampAllotments_EventScript_LandHint_Text_10:
# 423 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's nothing left to clear down here.\n"
	.string "But there's plenty to put back up on\l"
	.string "the terraces!\p"
	.string "Follow the north path. You'll find me\n"
	.string "there.$"

PinestampAllotments_EventScript_Neighbour_Text_0:
# 449 "data/maps/PinestampAllotments/scripts.pory"
	.string "Was there anything else?$"

PinestampAllotments_EventScript_Gift_Text_0:
# 464 "data/maps/PinestampAllotments/scripts.pory"
	.string "Give away one of what?$"

PinestampAllotments_EventScript_Gift_Text_1:
# 480 "data/maps/PinestampAllotments/scripts.pory"
	.string "A pumpkin, for me? Now that takes me\n"
	.string "back. There's nothing I like better!$"

PinestampAllotments_EventScript_Gift_Text_2:
# 482 "data/maps/PinestampAllotments/scripts.pory"
	.string "Strawberries! They're my favourite\n"
	.string "thing that isn't a stamp!$"

PinestampAllotments_EventScript_Gift_Text_3:
# 484 "data/maps/PinestampAllotments/scripts.pory"
	.string "A whole veg box! There's a lot of us to\n"
	.string "feed, you know. This is just what we\l"
	.string "needed.$"

PinestampAllotments_EventScript_Gift_Text_4:
# 486 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sweetcorn! I'd eat it every day if I\n"
	.string "could. How did you know?$"

PinestampAllotments_EventScript_Gift_Text_5:
# 488 "data/maps/PinestampAllotments/scripts.pory"
	.string "A basket! I never have enough for the\n"
	.string "bread. It's perfect!$"

PinestampAllotments_EventScript_Gift_Text_6:
# 490 "data/maps/PinestampAllotments/scripts.pory"
	.string "Pickles! Oh, you dear thing. These won't\n"
	.string "last the evening.$"

PinestampAllotments_EventScript_Gift_Text_7:
# 492 "data/maps/PinestampAllotments/scripts.pory"
	.string "An Eggant Berry! Flour, a hot pan and\n"
	.string "one of these. That's my idea of dinner.$"

PinestampAllotments_EventScript_Gift_Text_8:
# 494 "data/maps/PinestampAllotments/scripts.pory"
	.string "Tomatoes! I sell the seeds all day long\n"
	.string "and never get to eat one. Thank you!$"

PinestampAllotments_EventScript_Gift_Text_9:
# 497 "data/maps/PinestampAllotments/scripts.pory"
	.string "Did you make the {STR_VAR_2}\n"
	.string "yourself? That's so kind of you!$"

PinestampAllotments_EventScript_Gift_Text_10:
# 499 "data/maps/PinestampAllotments/scripts.pory"
	.string "Some of your own {STR_VAR_2}? Thank\n"
	.string "you! How lovely.$"

PinestampAllotments_EventScript_Order_Text_0:
# 507 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'm after {STR_VAR_1} by\n"
	.string "{STR_VAR_2}.\p"
	.string "You've got this many so far:\n"
	.string "{STR_VAR_3}$"

PinestampAllotments_EventScript_Order_Text_1:
# 510 "data/maps/PinestampAllotments/scripts.pory"
	.string "Is that my {STR_VAR_1}? Shall I take\n"
	.string "them off your hands?$"

PinestampAllotments_EventScript_Order_Text_2:
# 512 "data/maps/PinestampAllotments/scripts.pory"
	.string "Bring them by {STR_VAR_2}, then, if\n"
	.string "you can.$"

PinestampAllotments_EventScript_Order_Text_3:
# 519 "data/maps/PinestampAllotments/scripts.pory"
	.string "Just what I asked for! Here's\n"
	.string "¥{STR_VAR_1}.$"

PinestampAllotments_EventScript_Order_Text_4:
# 521 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} put a stamp in the stamp\n"
	.string "book.$"

PinestampAllotments_EventScript_Order_Text_5:
# 523 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} put two stamps in the stamp\n"
	.string "book.$"

PinestampAllotments_EventScript_Order_Text_6:
# 527 "data/maps/PinestampAllotments/scripts.pory"
	.string "And this is for you. It's only gathering\n"
	.string "dust here. It'd look better on your wall.$"

PinestampAllotments_EventScript_GotFurniture_Text_0:
# 536 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} received a\n"
	.string "{STR_VAR_1}!$"

PinestampAllotments_EventScript_GotFurniture_Text_1:
# 539 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's in the furniture catalogue at the\n"
	.string "cottage.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_0:
# 551 "data/maps/PinestampAllotments/scripts.pory"
	.string "My granddaughter's too old for this\n"
	.string "now, she says. Nobody's too old for it!\l"
	.string "You have it.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_1:
# 553 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've got two of these! So you can have\n"
	.string "one. The other one's mine, though.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_2:
# 555 "data/maps/PinestampAllotments/scripts.pory"
	.string "We bought a new television, and this old\n"
	.string "one still works. It's yours, if you've\l"
	.string "got the space.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_3:
# 557 "data/maps/PinestampAllotments/scripts.pory"
	.string "I had a go at something softer than\n"
	.string "pine. It was very strange. No splinters\l"
	.string "at all! Here.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_4:
# 559 "data/maps/PinestampAllotments/scripts.pory"
	.string "It looks like a bun before it goes in the\n"
	.string "oven, doesn't it? I saw it and thought\l"
	.string "of your cottage.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_5:
# 561 "data/maps/PinestampAllotments/scripts.pory"
	.string "I made this for you over the winter,\n"
	.string "dear. Combee kept sitting on it, so it's\l"
	.string "nicely worn in.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_6:
# 563 "data/maps/PinestampAllotments/scripts.pory"
	.string "This sat in the mill window for years.\n"
	.string "The flour never did it any harm. I'd like\l"
	.string "you to have it.$"

PinestampAllotments_EventScript_FriendsFurniture_Text_7:
# 565 "data/maps/PinestampAllotments/scripts.pory"
	.string "I won this at a fair, and it's taken up\n"
	.string "half the cart ever since. Please, take\l"
	.string "it. It's a gift!$"

PinestampAllotments_EventScript_PerkNews_Text_0:
# 578 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're one of us now, you know. You\n"
	.string "ought to have my number.\p"
	.string "My granddaughter bought me a phone.\n"
	.string "I'll look in on your beds, and you can\l"
	.string "call me from anywhere to hear how\l"
	.string "they're doing.$"

PinestampAllotments_EventScript_PerkNews_Text_1:
# 581 "data/maps/PinestampAllotments/scripts.pory"
	.string "Uncle Seng was added to the Rotom\n"
	.string "Phone's contacts!$"

PinestampAllotments_EventScript_PerkNews_Text_2:
# 585 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're nice. You can fill my second\n"
	.string "stamp book, if you want!\p"
	.string "Whenever you bring somebody an order,\n"
	.string "they'll put a stamp in it. Show me when\l"
	.string "you've got five!$"

PinestampAllotments_EventScript_PerkNews_Text_3:
# 587 "data/maps/PinestampAllotments/scripts.pory"
	.string "I told everyone to give you two stamps\n"
	.string "an order from now on. I'm in charge of\l"
	.string "stamps, so they have to.$"

PinestampAllotments_EventScript_PerkNews_Text_4:
# 589 "data/maps/PinestampAllotments/scripts.pory"
	.string "My grandmother's grandmother saved\n"
	.string "these seeds. Pak choi, carrots and\l"
	.string "cabbages. I'd like you to have some.\p"
	.string "You'll pick one more from every patch,\n"
	.string "just as we always have.$"

PinestampAllotments_EventScript_PerkNews_Text_5:
# 591 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've taken such good care of them.\n"
	.string "Here, have the rest. There's some of\l"
	.string "every crop.\p"
	.string "Five generations of seeds! You'll pick\n"
	.string "one more from every patch, whatever\l"
	.string "you grow.$"

PinestampAllotments_EventScript_PerkNews_Text_6:
# 593 "data/maps/PinestampAllotments/scripts.pory"
	.string "I went by your cottage. That work table\n"
	.string "of yours wobbles! So I made you a new\l"
	.string "one.\p"
	.string "Solid pine. You'll get everything done in\n"
	.string "half the time.$"

PinestampAllotments_EventScript_PerkNews_Text_7:
# 595 "data/maps/PinestampAllotments/scripts.pory"
	.string "You can't farm on an empty stomach.\n"
	.string "Come and see me any day, and there'll be\l"
	.string "some toast for you.$"

PinestampAllotments_EventScript_PerkNews_Text_8:
# 597 "data/maps/PinestampAllotments/scripts.pory"
	.string "One of my Combee has taken a liking to\n"
	.string "your berry patch, dear. I think it's\l"
	.string "moving in!\p"
	.string "Look in on it every day. It'll have some\n"
	.string "Honey for you.$"

PinestampAllotments_EventScript_PerkNews_Text_9:
# 599 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've been good to me. From now on,\n"
	.string "when we swap, I'll put in half as much\l"
	.string "again.$"

PinestampAllotments_EventScript_PerkNews_Text_10:
# 601 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've been thinking. A third's a lot to\n"
	.string "keep from a friend. From now on, I'll only\l"
	.string "take a sixth of your flour.$"

PinestampAllotments_EventScript_PerkNews_Text_11:
# 603 "data/maps/PinestampAllotments/scripts.pory"
	.string "I don't show these to just anyone.\n"
	.string "Cabbages, strawberries and tomatoes!\l"
	.string "You can buy them from me any day now.$"

PinestampAllotments_EventScript_PerkNews_Text_12:
# 605 "data/maps/PinestampAllotments/scripts.pory"
	.string "All right, here's the good stuff.\n"
	.string "Pumpkins, sweetcorn and Eggant\l"
	.string "Berries! That's every seed I have.\p"
	.string "And when we swap, I'll put in half as\n"
	.string "many again.$"

PinestampAllotments_EventScript_PerkNews_Text_13:
# 607 "data/maps/PinestampAllotments/scripts.pory"
	.string "Friends don't pay full price.\n"
	.string "Everything's a fifth off for you from\l"
	.string "now on.$"

PinestampAllotments_EventScript_Swap_Text_0:
# 625 "data/maps/PinestampAllotments/scripts.pory"
	.string "My swaps. What you give comes first,\n"
	.string "then what you get.$"

PinestampAllotments_EventScript_Swap_Text_1:
# 634 "data/maps/PinestampAllotments/scripts.pory"
	.string "Any kind will do, as long as it's five of\n"
	.string "the same. Which can you spare?$"

PinestampAllotments_EventScript_Swap_Text_2:
# 640 "data/maps/PinestampAllotments/scripts.pory"
	.string "Changed your mind? Something else,\n"
	.string "then?$"

PinestampAllotments_EventScript_Swap_Text_3:
# 646 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's a deal! Anything else?$"

PinestampAllotments_EventScript_Swap_Text_4:
# 648 "data/maps/PinestampAllotments/scripts.pory"
	.string "You haven't got enough of those.\n"
	.string "Something else?$"

PinestampAllotments_EventScript_Swap_Text_5:
# 650 "data/maps/PinestampAllotments/scripts.pory"
	.string "You haven't got room for any more of\n"
	.string "mine! Something else?$"

PinestampAllotments_EventScript_TycoonRefused_Text_0:
# 686 "data/maps/PinestampAllotments/scripts.pory"
	.string "So that's Grand Table. I've seen his\n"
	.string "sort before. Twenty years ago it was a\l"
	.string "golf course.\p"
	.string "You told him no, did you? Good. So did I.\n"
	.string "I've still got one of the balls.$"

PinestampAllotments_EventScript_TycoonRefused_Text_1:
# 688 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everything on that new stall's got a\n"
	.string "stamp on it! “Grown in Pinestamp.” I've\l"
	.string "never seen so many.\p"
	.string "I've never seen them so neat, either.$"

PinestampAllotments_EventScript_TycoonRefused_Text_2:
# 690 "data/maps/PinestampAllotments/scripts.pory"
	.string "That tycoon's been to see me. He wanted\n"
	.string "to know who owns the land out there,\l"
	.string "where the beds are.\p"
	.string "He brought a fruit basket. There wasn't\n"
	.string "one thing in it from round here.$"

PinestampAllotments_EventScript_TycoonRefused_Text_3:
# 692 "data/maps/PinestampAllotments/scripts.pory"
	.string "He wanted shelves for that stall of his.\n"
	.string "Good pine, he said, and never mind the\l"
	.string "price. I told him I'd run out.\p"
	.string "There's a whole forest behind me. He\n"
	.string "wrote it down.$"

PinestampAllotments_EventScript_TycoonRefused_Text_4:
# 694 "data/maps/PinestampAllotments/scripts.pory"
	.string "Have you seen what he's asking for a\n"
	.string "loaf? It's less than I pay for the\l"
	.string "flour! I don't know how he does it.\p"
	.string "Thank you for saying no to him. We've all\n"
	.string "had a word, and there's a tenth extra in\l"
	.string "it for you, at every stall.$"

PinestampAllotments_EventScript_TycoonRefused_Text_5:
# 696 "data/maps/PinestampAllotments/scripts.pory"
	.string "Such nice manners, that tycoon. He\n"
	.string "bought a jar of everything, dear.\p"
	.string "Combee won't go near his stall, though.\n"
	.string "All that fruit, and not one of them will\l"
	.string "land on it.$"

PinestampAllotments_EventScript_TycoonRefused_Text_6:
# 698 "data/maps/PinestampAllotments/scripts.pory"
	.string "Grand Table wants all the flour I can\n"
	.string "grind. It's the biggest order I've had in\l"
	.string "years.\p"
	.string "I ought to be pleased. I keep telling\n"
	.string "myself that.$"

PinestampAllotments_EventScript_TycoonRefused_Text_7:
# 700 "data/maps/PinestampAllotments/scripts.pory"
	.string "He bought every seed on the cart! Then\n"
	.string "he asked me what they grow into.\p"
	.string "It's my best week in years. So why does\n"
	.string "it feel as if I've done something wrong?$"

PinestampAllotments_EventScript_TycoonHurt_Text_0:
# 708 "data/maps/PinestampAllotments/scripts.pory"
	.string "I hear you've signed up with him. Well,\n"
	.string "it's your field.\p"
	.string "Twenty years ago it was a golf course.\n"
	.string "One of us signed for that, too. We don't\l"
	.string "see much of him.$"

PinestampAllotments_EventScript_TycoonHurt_Text_1:
# 710 "data/maps/PinestampAllotments/scripts.pory"
	.string "You work for Grand Table now? Do you\n"
	.string "get the stamps free?\p"
	.string "Everybody's a bit cross with you. I'm\n"
	.string "only cross on market days.$"

PinestampAllotments_EventScript_TycoonHurt_Text_2:
# 712 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your name's on his contract, I hear. I'm\n"
	.string "not going to say anything about it.\p"
	.string "I'm just going to stand here and not\n"
	.string "say it.$"

PinestampAllotments_EventScript_TycoonHurt_Text_3:
# 714 "data/maps/PinestampAllotments/scripts.pory"
	.string "So you've gone in with him. I was halfway\n"
	.string "through carving you a Zigzagoon.\p"
	.string "I'll find something else to do with it. It\n"
	.string "might make a spoon.$"

PinestampAllotments_EventScript_TycoonHurt_Text_4:
# 716 "data/maps/PinestampAllotments/scripts.pory"
	.string "Oh. It's you. I saw your vegetables on\n"
	.string "his stall. They looked very nice.\p"
	.string "No, no. It's only business. I do know\n"
	.string "that.$"

PinestampAllotments_EventScript_TycoonHurt_Text_5:
# 718 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'm sure you had your reasons, dear. I\n"
	.string "told Combee so.\p"
	.string "They went very quiet.$"

PinestampAllotments_EventScript_TycoonHurt_Text_6:
# 720 "data/maps/PinestampAllotments/scripts.pory"
	.string "I can't say much, can I? He's my biggest\n"
	.string "order in years.\p"
	.string "It doesn't feel very good, though. Does\n"
	.string "it?$"

PinestampAllotments_EventScript_TycoonHurt_Text_7:
# 722 "data/maps/PinestampAllotments/scripts.pory"
	.string "You signed up with him, too? He's bought\n"
	.string "every seed I had.\p"
	.string "That makes two of us who can't look the\n"
	.string "baker in the eye.$"

PinestampAllotments_EventScript_TycoonEnded_Text_0:
# 732 "data/maps/PinestampAllotments/scripts.pory"
	.string "You tore it up? That took some doing.\n"
	.string "Sit down. Have some tea.\p"
	.string "The baker took it hardest. The\n"
	.string "beekeeper did, too, and so did my old\l"
	.string "neighbour. Put things right with those\l"
	.string "three, and the rest will come round.$"

PinestampAllotments_EventScript_TycoonEnded_Text_1:
# 734 "data/maps/PinestampAllotments/scripts.pory"
	.string "You ripped it up? The whole contract?\n"
	.string "Can I have a corner?\p"
	.string "Just the corner with the stamp on.$"

PinestampAllotments_EventScript_TycoonEnded_Text_2:
# 736 "data/maps/PinestampAllotments/scripts.pory"
	.string "So that's over with. Good. There were\n"
	.string "eleven of us at dinner, and nobody\l"
	.string "would say your name.\p"
	.string "You can bring me {STR_VAR_1}.\p"
	.string "I'll make soup for the lot of them.\n"
	.string "Nobody stays cross over soup.$"

PinestampAllotments_EventScript_TycoonEnded_Text_3:
# 738 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've broken it off? Then I'd better\n"
	.string "finish that Zigzagoon of yours.\p"
	.string "It's a spoon at the moment. Give me a\n"
	.string "while.$"

PinestampAllotments_EventScript_TycoonEnded_Text_4:
# 740 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've broken it off? I knew you would!\n"
	.string "Well, I hoped you would.\p"
	.string "If you want to make it up to me, I could\n"
	.string "do with {STR_VAR_1}.\p"
	.string "I'm going to bake until that stall of his\n"
	.string "looks silly.$"

PinestampAllotments_EventScript_TycoonEnded_Text_5:
# 742 "data/maps/PinestampAllotments/scripts.pory"
	.string "There you are, dear. I knew you'd see\n"
	.string "sense. Combee did, too.\p"
	.string "There is one little thing. I'm making jam\n"
	.string "for everybody he's upset. Could you\l"
	.string "find me {STR_VAR_1}?$"

PinestampAllotments_EventScript_TycoonEnded_Text_6:
# 744 "data/maps/PinestampAllotments/scripts.pory"
	.string "You got out, then. Good for you. I've\n"
	.string "told him he can have what I've ground\l"
	.string "already, and not one sack more.$"

PinestampAllotments_EventScript_TycoonEnded_Text_7:
# 746 "data/maps/PinestampAllotments/scripts.pory"
	.string "You tore it up? Just like that? I didn't\n"
	.string "know you could do that!\p"
	.string "I'm going to have to think about this.$"

PinestampAllotments_EventScript_TycoonDire_Text_0:
# 754 "data/maps/PinestampAllotments/scripts.pory"
	.string "I walked round the green last market\n"
	.string "day. Half the stalls had nobody at them.\l"
	.string "I counted twice.\p"
	.string "He doesn't have to buy the town, you\n"
	.string "see. He only has to wait. So let's not\l"
	.string "make it easy for him.$"

PinestampAllotments_EventScript_TycoonDire_Text_1:
# 756 "data/maps/PinestampAllotments/scripts.pory"
	.string "The kueh cart's stopped coming. I'd\n"
	.string "saved a whole page for kueh wrappers!$"

PinestampAllotments_EventScript_TycoonDire_Text_2:
# 758 "data/maps/PinestampAllotments/scripts.pory"
	.string "My youngest grandchild asked me if\n"
	.string "we're moving to the city. Five\l"
	.string "generations here, and there's a bag\l"
	.string "packed by the door.\p"
	.string "I looked inside. It's got a carrot in it.$"

PinestampAllotments_EventScript_TycoonDire_Text_3:
# 760 "data/maps/PinestampAllotments/scripts.pory"
	.string "I haven't sold a thing in two markets.\n"
	.string "He's got plastic Zigzagoon over there\l"
	.string "now.\p"
	.string "They don't even have splinters.$"

PinestampAllotments_EventScript_TycoonDire_Text_4:
# 762 "data/maps/PinestampAllotments/scripts.pory"
	.string "He wants to buy me out. I've got his\n"
	.string "letter here, all filled in. It only needs\l"
	.string "my name, and I've picked up the pen\l"
	.string "twice today.\p"
	.string "Don't let me do it. Sell something at the\n"
	.string "stalls, or fill an order. Just let me see\l"
	.string "that somebody's still buying from us.$"

PinestampAllotments_EventScript_TycoonDire_Text_5:
# 766 "data/maps/PinestampAllotments/scripts.pory"
	.string "And half of it's yours! What would I\n"
	.string "have told you?$"

PinestampAllotments_EventScript_TycoonDire_Text_6:
# 769 "data/maps/PinestampAllotments/scripts.pory"
	.string "I took all my jam home again, dear. Every\n"
	.string "last jar.\p"
	.string "Combee aren't dancing. They always\n"
	.string "dance at this time of year.$"

PinestampAllotments_EventScript_TycoonDire_Text_7:
# 771 "data/maps/PinestampAllotments/scripts.pory"
	.string "He's dropped his price. Take it or leave\n"
	.string "it, he says. Who else is there?\p"
	.string "There used to be everybody else. That's\n"
	.string "who.$"

PinestampAllotments_EventScript_TycoonDire_Text_8:
# 773 "data/maps/PinestampAllotments/scripts.pory"
	.string "He doesn't want any more seeds. He\n"
	.string "never planted the first lot! They're\l"
	.string "still in the van.\p"
	.string "What sort of farm doesn't need seeds?$"

PinestampAllotments_EventScript_TycoonAfter_Text_0:
# 781 "data/maps/PinestampAllotments/scripts.pory"
	.string "That's him gone, then. The golf course\n"
	.string "took us three years. You're quicker\l"
	.string "than we were.\p"
	.string "That pitch across the lane's empty\n"
	.string "again. Somebody ought to do something\l"
	.string "with it, one of these days.$"

PinestampAllotments_EventScript_TycoonAfter_Text_1:
# 783 "data/maps/PinestampAllotments/scripts.pory"
	.string "I got one of his stamps before he left!\n"
	.string "It's a fake, so that makes it evidence.\p"
	.string "I've got two stamps now! One of them's a\n"
	.string "crime!$"

PinestampAllotments_EventScript_TycoonAfter_Text_2:
# 785 "data/maps/PinestampAllotments/scripts.pory"
	.string "He doesn't want the land any more.\n"
	.string "Nobody's going to put anything on\l"
	.string "those beds but muck.\p"
	.string "I've kept the fruit basket. It's a good\n"
	.string "basket.$"

PinestampAllotments_EventScript_TycoonAfter_Text_3:
# 787 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've carved him, look! That's his face\n"
	.string "when the Co-op sold more than he did. I\l"
	.string "think I got the eyebrows just right.$"

PinestampAllotments_EventScript_TycoonAfter_Text_4:
# 789 "data/maps/PinestampAllotments/scripts.pory"
	.string "I put his letter in the oven. It burned\n"
	.string "beautifully. I got two trays of buns\l"
	.string "out of it!\p"
	.string "Everybody's back at the stalls. Thank\n"
	.string "you. I mean it.$"

PinestampAllotments_EventScript_TycoonAfter_Text_5:
# 791 "data/maps/PinestampAllotments/scripts.pory"
	.string "Combee were all over that empty pitch\n"
	.string "this morning, dear. Dancing!\p"
	.string "I think they were being rude.$"

PinestampAllotments_EventScript_TycoonAfter_Text_6:
# 793 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'm back to grinding for people who eat\n"
	.string "the bread. It's a smaller order. I sleep\l"
	.string "better, though.$"

PinestampAllotments_EventScript_TycoonAfter_Text_7:
# 795 "data/maps/PinestampAllotments/scripts.pory"
	.string "He went off without his seeds, so I've\n"
	.string "sold them all over again. He's the best\l"
	.string "customer I've ever had!$"

PinestampAllotments_EventScript_Favour_Text_0:
# 804 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's {STR_VAR_1} I'm after. There's\n"
	.string "no hurry.\p"
	.string "You've got this many so far:\n"
	.string "{STR_VAR_3}$"

PinestampAllotments_EventScript_Favour_Text_1:
# 807 "data/maps/PinestampAllotments/scripts.pory"
	.string "Is that {STR_VAR_1}? For me?$"

PinestampAllotments_EventScript_Favour_Text_2:
# 809 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll keep. You know where I am.$"

PinestampAllotments_EventScript_Favour_Text_3:
# 815 "data/maps/PinestampAllotments/scripts.pory"
	.string "Here's ¥{STR_VAR_2}.\n"
	.string "I won't hear a word about it!$"

PinestampAllotments_EventScript_Favour_Text_4:
# 818 "data/maps/PinestampAllotments/scripts.pory"
	.string "Look at it all! As far as I'm concerned,\n"
	.string "you never signed a thing. I'm with you.$"

PinestampAllotments_EventScript_Favour_Text_5:
# 820 "data/maps/PinestampAllotments/scripts.pory"
	.string "Oh, aren't they lovely? You'll have the\n"
	.string "first jar, dear. Combee and I are right\l"
	.string "behind you.$"

PinestampAllotments_EventScript_Favour_Text_6:
# 822 "data/maps/PinestampAllotments/scripts.pory"
	.string "That'll do nicely. I'll tell them who\n"
	.string "brought it, too. All eleven of them. You\l"
	.string "can count on us.$"

PinestampAllotments_EventScript_SengsAdvice_Text_0:
# 838 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're in and out of that stall of his.\n"
	.string "If I were you, I'd want to see his books.$"

PinestampAllotments_EventScript_SengsAdvice_Text_1:
# 840 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nobody sells that cheap and grows it,\n"
	.string "too. Ask around town. Somebody must\l"
	.string "have noticed something.$"

PinestampAllotments_EventScript_SengsAdvice_Text_2:
# 843 "data/maps/PinestampAllotments/scripts.pory"
	.string "Crates by the trucks, over at Changu\n"
	.string "Airport? I'd go and have a look at\l"
	.string "those.$"

PinestampAllotments_EventScript_SengsAdvice_Text_3:
# 845 "data/maps/PinestampAllotments/scripts.pory"
	.string "So none of it's from here! Then you'd\n"
	.string "better tear up that contract, before\l"
	.string "we do anything else.$"

PinestampAllotments_EventScript_SengsAdvice_Text_4:
# 847 "data/maps/PinestampAllotments/scripts.pory"
	.string "The baker, the beekeeper and my old\n"
	.string "neighbour. Put things right with them,\l"
	.string "and we can make a start.$"

PinestampAllotments_EventScript_SengsAdvice_Text_5:
# 851 "data/maps/PinestampAllotments/scripts.pory"
	.string "We outsold him, and he's still there!\n"
	.string "Somebody had better go and tell him it's\l"
	.string "over.$"

PinestampAllotments_EventScript_SengsAdvice_Text_6:
# 853 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's the Co-op's turn, next market day.\n"
	.string "Fill up your store. We'll sell the lot!$"

PinestampAllotments_EventScript_SengsAdvice_Text_7:
# 856 "data/maps/PinestampAllotments/scripts.pory"
	.string "Anything you need?$"

PinestampAllotments_EventScript_PlanCoOp_Text_0:
# 862 "data/maps/PinestampAllotments/scripts.pory"
	.string "Let's see that label. “Product of\n"
	.string "Galar”! He's never grown so much as a\l"
	.string "bean sprout.\p"
	.string "It comes in by the crate, he sticks our\n"
	.string "name on it, and we're the ones going out\l"
	.string "of business.$"

PinestampAllotments_EventScript_PlanCoOp_Text_1:
# 863 "data/maps/PinestampAllotments/scripts.pory"
	.string "Well, I've had a word with the others.\n"
	.string "One market, with every stall together.\l"
	.string "The Pinestamp Co-op!\p"
	.string "If we outsell him with his own customers\n"
	.string "watching, what's he got left?$"

PinestampAllotments_EventScript_PlanCoOp_Text_2:
# 864 "data/maps/PinestampAllotments/scripts.pory"
	.string "We'll want plenty to sell, so fill that\n"
	.string "store of yours. Shall I tell them it's\l"
	.string "on?$"

PinestampAllotments_EventScript_PlanCoOp_Text_3:
# 866 "data/maps/PinestampAllotments/scripts.pory"
	.string "No hurry. They've waited this long.$"

PinestampAllotments_EventScript_PlanCoOp_Text_4:
# 871 "data/maps/PinestampAllotments/scripts.pory"
	.string "Next market day, then! Whatever you\n"
	.string "sell, at any of the stalls, counts for\l"
	.string "all of us.\p"
	.string "We need to sell: {STR_VAR_2}\p"
	.string "Golf course, my foot.$"

PinestampAllotments_EventScript_NasiLemak_Text_0:
# 878 "data/maps/PinestampAllotments/scripts.pory"
	.string "Deng tells me there are eggs now. Eggs!\n"
	.string "And you've got rice, and you can make\l"
	.string "the sambal.\p"
	.string "Then there's only one thing for it. My\n"
	.string "mother's nasi lemak. Sit down, and I'll\l"
	.string "tell you how it goes.$"

PinestampAllotments_EventScript_NasiLemak_Text_1:
# 880 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} learned how to make nasi\n"
	.string "lemak!$"

PinestampAllotments_EventScript_LeftBehind_Text_0:
# 891 "data/maps/PinestampAllotments/scripts.pory"
	.string "That tycoon dropped this on the green.\n"
	.string "You'd better have it.$"

PinestampAllotments_EventScript_StallNews_Text_0:
# 916 "data/maps/PinestampAllotments/scripts.pory"
	.string "Here's your share of the takings:\n"
	.string "¥{STR_VAR_1}.\p"
	.string "Don't spend it all on seeds!$"

PinestampAllotments_EventScript_StallNews_Text_1:
# 922 "data/maps/PinestampAllotments/scripts.pory"
	.string "Right, sleeves up! Watch closely, I'll\n"
	.string "only drop it once.$"

PinestampAllotments_EventScript_StallNews_Text_2:
# 924 "data/maps/PinestampAllotments/scripts.pory"
	.string "Come round here, dear, and I'll show you\n"
	.string "how it's done. Mind, it's hot.$"

PinestampAllotments_EventScript_StallNews_Text_3:
# 926 "data/maps/PinestampAllotments/scripts.pory"
	.string "Grandmother said never to tell anybody.\n"
	.string "But a partner isn't anybody!$"

PinestampAllotments_EventScript_StallNews_Text_4:
# 928 "data/maps/PinestampAllotments/scripts.pory"
	.string "People think I only sell vegetables. Let\n"
	.string "me show you what to do with them.$"

PinestampAllotments_EventScript_StallNews_Text_5:
# 934 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} learnt a recipe!\n"
	.string "{STR_VAR_1}$"

PinestampAllotments_EventScript_Stake_Text_0:
# 951 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? You know, I could use one.\n"
	.string "These ovens cost more than my house!$"

PinestampAllotments_EventScript_Stake_Text_1:
# 953 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner, dear? What a lovely idea. I've\n"
	.string "only got the one pair of hands.$"

PinestampAllotments_EventScript_Stake_Text_2:
# 955 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? Grandmother always said to\n"
	.string "find one who grows things.$"

PinestampAllotments_EventScript_Stake_Text_3:
# 957 "data/maps/PinestampAllotments/scripts.pory"
	.string "A partner? You do grow half of what's on\n"
	.string "here already.$"

PinestampAllotments_EventScript_Stake_Text_4:
# 959 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'd be ¥{STR_VAR_1}. You could use\n"
	.string "my kitchen, and I'd teach you a recipe.\p"
	.string "And I'd pay you a tenth more for\n"
	.string "whatever you bring me.$"

PinestampAllotments_EventScript_Stake_Text_5:
# 961 "data/maps/PinestampAllotments/scripts.pory"
	.string "You'd get a tenth off your seeds, too.$"

PinestampAllotments_EventScript_Stake_Text_6:
# 963 "data/maps/PinestampAllotments/scripts.pory"
	.string "Shall we shake on it?$"

PinestampAllotments_EventScript_Stake_Text_7:
# 967 "data/maps/PinestampAllotments/scripts.pory"
	.string "Go halves on the whole bakery? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market, and my pumpkin tart\l"
	.string "recipe. Nobody's ever had that one!$"

PinestampAllotments_EventScript_Stake_Text_8:
# 969 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the stall, dear? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "There'd be a share of the takings from\n"
	.string "every market. And I'd show you my\l"
	.string "strawberry jam. The real one.$"

PinestampAllotments_EventScript_Stake_Text_9:
# 971 "data/maps/PinestampAllotments/scripts.pory"
	.string "Half the cart? It'd be ¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market. You can have the left\l"
	.string "wheel, too.\p"
	.string "And Grandmother's pumpkin kueh! It\n"
	.string "wants rice flour, mind. Nothing else will\l"
	.string "do.$"

PinestampAllotments_EventScript_Stake_Text_10:
# 973 "data/maps/PinestampAllotments/scripts.pory"
	.string "Go halves on the stall? It'd be\n"
	.string "¥{STR_VAR_1}.\p"
	.string "You'd get a share of the takings from\n"
	.string "every market, rain or shine.\p"
	.string "And I'd show you how my family wraps\n"
	.string "rice dumplings. You'd need the rice, of\l"
	.string "course.$"

PinestampAllotments_EventScript_Stake_Text_11:
# 975 "data/maps/PinestampAllotments/scripts.pory"
	.string "What do you say?$"

PinestampAllotments_EventScript_Stake_Text_12:
# 979 "data/maps/PinestampAllotments/scripts.pory"
	.string "Well, think it over. I'm not going\n"
	.string "anywhere.$"

PinestampAllotments_EventScript_Stake_Text_13:
# 985 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah. That's a bit more than you've got on\n"
	.string "you. Another time!$"

PinestampAllotments_EventScript_Stake_Text_14:
# 993 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} is a partner now!$"

PinestampAllotments_EventScript_Stake_Text_15:
# 995 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} is a co-owner now!$"

PinestampAllotments_EventScript_Grind_Text_0:
# 1034 "data/maps/PinestampAllotments/scripts.pory"
	.string "Bring me some wheat and I'll grind it\n"
	.string "while you wait. It isn't worth starting\l"
	.string "the stones for less than three.$"

PinestampAllotments_EventScript_Grind_Text_1:
# 1037 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'll grind it while you wait, and keep a\n"
	.string "little for my trouble. How much?$"

PinestampAllotments_EventScript_Grind_Text_2:
# 1045 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got nowhere to put that much\n"
	.string "flour! Use some up first.$"

PinestampAllotments_EventScript_Grind_Text_3:
# 1049 "data/maps/PinestampAllotments/scripts.pory"
	.string "There! Fresh from the stones.\n"
	.string "Flour: {STR_VAR_1}\p"
	.string "The baker will want that, if you don't.$"

PinestampAllotments_EventScript_Miller_Text_0:
# 1058 "data/maps/PinestampAllotments/scripts.pory"
	.string "I run the mill, down the valley. I come up\n"
	.string "for the wheat, when there is any.$"

PinestampAllotments_EventScript_Miller_Text_1:
# 1068 "data/maps/PinestampAllotments/scripts.pory"
	.string "Don't mind the flour. It gets\n"
	.string "everywhere. I've found it in my shoes.$"

PinestampAllotments_EventScript_Miller_Text_2:
# 1069 "data/maps/PinestampAllotments/scripts.pory"
	.string "Straw, old Berries, all sorts. It goes on\n"
	.string "my heap and comes out as compost. Care\l"
	.string "to swap?$"

PinestampAllotments_EventScript_Miller_Text_3:
# 1070 "data/maps/PinestampAllotments/scripts.pory"
	.string "Fresh bread's all very well. But fried\n"
	.string "Eggant, now that's a meal.$"

PinestampAllotments_EventScript_Miller_Text_4:
# 1079 "data/maps/PinestampAllotments/scripts.pory"
	.string "Mind how you go.$"

PinestampAllotments_EventScript_SeedMerchant_Text_0:
# 1089 "data/maps/PinestampAllotments/scripts.pory"
	.string "Seeds, seeds, seeds! You look like\n"
	.string "somebody who needs a garden. Have a\l"
	.string "word with Uncle Seng.$"

PinestampAllotments_EventScript_SeedMerchant_Text_1:
# 1099 "data/maps/PinestampAllotments/scripts.pory"
	.string "Every one of these is a whole plant,\n"
	.string "folded up very small. Isn't that\l"
	.string "something?$"

PinestampAllotments_EventScript_SeedMerchant_Text_2:
# 1100 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've carried tomato seeds over three\n"
	.string "mountains. I've hardly ever tasted a\l"
	.string "tomato.$"

PinestampAllotments_EventScript_SeedMerchant_Text_3:
# 1101 "data/maps/PinestampAllotments/scripts.pory"
	.string "I buy as well as sell. It's only half what\n"
	.string "the market pays, but I'm here every day.$"

PinestampAllotments_EventScript_SeedMerchant_Text_4:
# 1108 "data/maps/PinestampAllotments/scripts.pory"
	.string "They come in packets of six. Which would\n"
	.string "you like?$"

PinestampAllotments_EventScript_SeedMerchant_Text_5:
# 1114 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's nothing in your store to sell!\n"
	.string "I'll take anything, for half what the\l"
	.string "market pays.$"

PinestampAllotments_EventScript_SeedMerchant_Text_6:
# 1116 "data/maps/PinestampAllotments/scripts.pory"
	.string "I'll take anything off your hands, but I\n"
	.string "only pay half what the market does.$"

PinestampAllotments_EventScript_SeedMerchant_Text_7:
# 1122 "data/maps/PinestampAllotments/scripts.pory"
	.string "Happy planting!$"

PinestampAllotments_EventScript_Combee_Text_0:
# 1133 "data/maps/PinestampAllotments/scripts.pory"
	.string "Combee: Bzzz! Bzz!$"

PinestampAllotments_EventScript_Combee_Text_1:
# 1140 "data/maps/PinestampAllotments/scripts.pory"
	.string "Combee has brought some Honey!$"

PinestampAllotments_EventScript_Combee_Text_2:
# 1144 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's busy with the berry trees. There'll\n"
	.string "be more Honey tomorrow.$"

PinestampAllotments_EventScript_SeedShop_Text_0:
# 1164 "data/maps/PinestampAllotments/scripts.pory"
	.string "Thank you! Anything else?$"

PinestampAllotments_EventScript_SeedShop_Text_1:
# 1166 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're a bit short for those. Something\n"
	.string "else?$"

PinestampAllotments_EventScript_SeedShop_Text_2:
# 1168 "data/maps/PinestampAllotments/scripts.pory"
	.string "You've got plenty of those already!\n"
	.string "Something else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_0:
# 1189 "data/maps/PinestampAllotments/scripts.pory"
	.string "It'll be in your catalogue at the\n"
	.string "cottage. Anything else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_1:
# 1191 "data/maps/PinestampAllotments/scripts.pory"
	.string "You're a bit short for that one.\n"
	.string "Something else?$"

PinestampAllotments_EventScript_FurnitureShop_Text_2:
# 1193 "data/maps/PinestampAllotments/scripts.pory"
	.string "Your catalogue hasn't got a page left\n"
	.string "for one of those! Something else?$"

PinestampAllotments_EventScript_SellGoods_Text_0:
# 1208 "data/maps/PinestampAllotments/scripts.pory"
	.string "What are you selling?$"

PinestampAllotments_EventScript_SellGoods_Text_1:
# 1217 "data/maps/PinestampAllotments/scripts.pory"
	.string "The whole lot? Are you sure?$"

PinestampAllotments_EventScript_SellGoods_Text_2:
# 1225 "data/maps/PinestampAllotments/scripts.pory"
	.string "That's ¥{STR_VAR_2}. Thank you!$"

PinestampAllotments_EventScript_SellGoods_Text_3:
# 1231 "data/maps/PinestampAllotments/scripts.pory"
	.string "The Pinestamp Co-op has outsold Grand\n"
	.string "Table!$"

PinestampAllotments_EventScript_SellGoods_Text_4:
# 1234 "data/maps/PinestampAllotments/scripts.pory"
	.string "Across the lane, a certain tycoon has\n"
	.string "stopped smiling.$"

PinestampAllotments_EventScript_HowMany_Text_0:
# 1248 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everybody's asking for {STR_VAR_2}\n"
	.string "today! I'll pay extra. How many?$"

PinestampAllotments_EventScript_HowMany_Text_1:
# 1250 "data/maps/PinestampAllotments/scripts.pory"
	.string "Every stall's full of {STR_VAR_2}\n"
	.string "today, so I can't pay much. How many?$"

PinestampAllotments_EventScript_HowMany_Text_2:
# 1252 "data/maps/PinestampAllotments/scripts.pory"
	.string "I've had a lot of {STR_VAR_2} today,\n"
	.string "so I can't pay as much now. How many?$"

PinestampAllotments_EventScript_HowMany_Text_3:
# 1254 "data/maps/PinestampAllotments/scripts.pory"
	.string "Ah, {STR_VAR_2}! How many?$"

PinestampAllotments_EventScript_Plot_Text_0:
# 1269 "data/maps/PinestampAllotments/scripts.pory"
	.string "Dark, crumbly soil, raked ready for\n"
	.string "somebody.$"

PinestampAllotments_EventScript_Plot_Text_1:
# 1271 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's ready, but you don't have any\n"
	.string "seeds.$"

PinestampAllotments_EventScript_Plot_Text_2:
# 1279 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's nice and damp.$"

PinestampAllotments_EventScript_Plot_Text_3:
# 1285 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's more ready to pick. Harvest the\n"
	.string "whole bed with the tractor?$"

PinestampAllotments_EventScript_Plot_Text_4:
# 1292 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested the whole bed,\n"
	.string "{STR_VAR_1} things in all!\p"
	.string "They all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_5:
# 1294 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested {STR_VAR_2}\n"
	.string "×{STR_VAR_1}, and some straw!\p"
	.string "It all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_6:
# 1296 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} harvested {STR_VAR_2}\n"
	.string "×{STR_VAR_1}!\p"
	.string "It all went into the farm store.$"

PinestampAllotments_EventScript_Plot_Text_7:
# 1299 "data/maps/PinestampAllotments/scripts.pory"
	.string "Something's been nibbling, though.\n"
	.string "There's a bite missing.$"

PinestampAllotments_EventScript_Plot_Text_8:
# 1303 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}, ready to pick. But\n"
	.string "there's no room for any more in the farm\l"
	.string "store.$"

PinestampAllotments_EventScript_TimeLeft_Text_0:
# 1312 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Ready to pick within\n"
	.string "the hour.$"

PinestampAllotments_EventScript_TimeLeft_Text_1:
# 1314 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1}. Ready to pick in about\n"
	.string "{STR_VAR_3} hours.$"

PinestampAllotments_EventScript_TimeLeft_Text_2:
# 1318 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's covered in {STR_VAR_1}.$"

PinestampAllotments_EventScript_OfferMulch_Text_0:
# 1329 "data/maps/PinestampAllotments/scripts.pory"
	.string "Spread some mulch along this row?$"

PinestampAllotments_EventScript_OfferMulch_Text_1:
# 1333 "data/maps/PinestampAllotments/scripts.pory"
	.string "Which would you like to use?$"

PinestampAllotments_EventScript_SpreadMulch_Text_0:
# 1349 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Spread a bag of {STR_VAR_1} along\n"
	.string "the whole row?$"

PinestampAllotments_EventScript_SpreadMulch_Text_1:
# 1351 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Patches still to cover: {STR_VAR_3}\n"
	.string "of 6.\p"
	.string "Use a bag of {STR_VAR_1}?$"

PinestampAllotments_EventScript_SpreadMulch_Text_2:
# 1357 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} spread the {STR_VAR_1}.$"

PinestampAllotments_EventScript_Extras_Text_0:
# 1379 "data/maps/PinestampAllotments/scripts.pory"
	.string "There were good seeds to keep, too.\n"
	.string "Seeds saved: {STR_VAR_1}$"

PinestampAllotments_EventScript_Extras_Text_1:
# 1381 "data/maps/PinestampAllotments/scripts.pory"
	.string "And something else had come up!\p"
	.string "It left {STR_VAR_1} {STR_VAR_2}\n"
	.string "seeds.$"

PinestampAllotments_EventScript_Extras_Text_2:
# 1383 "data/maps/PinestampAllotments/scripts.pory"
	.string "And something else had come up in among\n"
	.string "them!\p"
	.string "{PLAYER} found {STR_VAR_2}\n"
	.string "×{STR_VAR_1}!$"

PinestampAllotments_EventScript_Extras_Text_3:
# 1385 "data/maps/PinestampAllotments/scripts.pory"
	.string "The roots are still alive in the Gooey\n"
	.string "Mulch. It's coming up again!$"

PinestampAllotments_EventScript_Sow_Text_0:
# 1393 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to sow here?$"

PinestampAllotments_EventScript_Sow_Text_1:
# 1404 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sow the whole bed with the tractor?$"

PinestampAllotments_EventScript_Sow_Text_2:
# 1410 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} sowed {STR_VAR_2} in\n"
	.string "{STR_VAR_1} patches.$"

PinestampAllotments_EventScript_Sow_Text_3:
# 1412 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} sowed some {STR_VAR_2}.$"

PinestampAllotments_EventScript_Sow_Text_4:
# 1416 "data/maps/PinestampAllotments/scripts.pory"
	.string "Dig in some compost?\n"
	.string "You have: {STR_VAR_3}$"

PinestampAllotments_EventScript_Sow_Text_5:
# 1420 "data/maps/PinestampAllotments/scripts.pory"
	.string "{PLAYER} dug in some compost.$"

PinestampAllotments_EventScript_OfferWater_Text_0:
# 1432 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry.$"

PinestampAllotments_EventScript_OfferWater_Text_1:
# 1438 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry. Water the whole row?$"

PinestampAllotments_EventScript_OfferWater_Text_2:
# 1440 "data/maps/PinestampAllotments/scripts.pory"
	.string "The soil's dry. Water it with the Wailmer\n"
	.string "Pail?$"

PinestampAllotments_EventScript_Store_Text_0:
# 1470 "data/maps/PinestampAllotments/scripts.pory"
	.string "Sacks of seed, stacked up under a\n"
	.string "sheet.$"

PinestampAllotments_EventScript_Barn_Text_0:
# 1483 "data/maps/PinestampAllotments/scripts.pory"
	.string "The barn. It smells of hay and flour.$"

PinestampAllotments_EventScript_Barn_Text_1:
# 1485 "data/maps/PinestampAllotments/scripts.pory"
	.string "Farm store$"

PinestampAllotments_EventScript_Barn_Text_2:
# 1485 "data/maps/PinestampAllotments/scripts.pory"
	.string "Hand mill$"

PinestampAllotments_EventScript_Barn_Text_3:
# 1485 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nothing$"

PinestampAllotments_EventScript_Overgrown_Text_0:
# 1506 "data/maps/PinestampAllotments/scripts.pory"
	.string "Knee-high grass and brambles. There\n"
	.string "might be another bed under there.$"

PinestampAllotments_EventScript_Overgrown_Text_1:
# 1508 "data/maps/PinestampAllotments/scripts.pory"
	.string "The brush is taller than you are. You\n"
	.string "can just see the edge of a roof.$"

PinestampAllotments_EventScript_Overgrown_Text_2:
# 1510 "data/maps/PinestampAllotments/scripts.pory"
	.string "Brambles, and rocks under the brambles.\n"
	.string "It'd take somebody strong to clear\l"
	.string "this.$"

PinestampAllotments_EventScript_Overgrown_Text_3:
# 1512 "data/maps/PinestampAllotments/scripts.pory"
	.string "Old trees, grown right into each other.\n"
	.string "Nobody's been through here in years.$"

PinestampAllotments_EventScript_Overgrown_Text_4:
# 1527 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} looks ready to help. Ask\n"
	.string "{STR_VAR_1} to clear it?$"

PinestampAllotments_EventScript_Overgrown_Text_5:
# 1532 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} gives the biggest tree\n"
	.string "a shove, but it won't budge.\p"
	.string "It's at level {STR_VAR_2}. It might\n"
	.string "manage at level 50.$"

PinestampAllotments_EventScript_Rockfall_Text_0:
# 1542 "data/maps/PinestampAllotments/scripts.pory"
	.string "A rockfall. The path north is completely\n"
	.string "blocked.$"

PinestampAllotments_EventScript_Rockfall_Text_1:
# 1549 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everybody in town has said they'd help\n"
	.string "to shift it. Call them together?$"

PinestampAllotments_EventScript_Rockfall_Text_2:
# 1557 "data/maps/PinestampAllotments/scripts.pory"
	.string "Everybody in town would help to shift\n"
	.string "it. But there's nowhere for them to\l"
	.string "stand until the brush on the road has\l"
	.string "been cleared.$"

PinestampAllotments_EventScript_Rockfall_Text_3:
# 1560 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a list pinned to a post.\n"
	.string "“Many hands needed! Four hearts each.”$"

PinestampAllotments_EventScript_AllTogether_Text_0:
# 1599 "data/maps/PinestampAllotments/scripts.pory"
	.string "SENG: Look at that. All eight of us!\p"
	.string "I've known this town my whole life, and\n"
	.string "I've never seen it turn out for anybody\l"
	.string "like this.$"

PinestampAllotments_EventScript_AllTogether_Text_1:
# 1603 "data/maps/PinestampAllotments/scripts.pory"
	.string "SENG: Right! Find something to hold on\n"
	.string "to.\p"
	.string "All together now! One, two… HEAVE!$"

PinestampAllotments_EventScript_AllTogether_Text_2:
# 1636 "data/maps/PinestampAllotments/scripts.pory"
	.string "The north path is open!$"

PinestampAllotments_EventScript_AllTogether_Text_3:
# 1642 "data/maps/PinestampAllotments/scripts.pory"
	.string "SENG: There were rice terraces at the\n"
	.string "end of that, when I was a boy. Four of\l"
	.string "them, right up to the spring.\p"
	.string "My mother planted the bottom one every\n"
	.string "year.$"

PinestampAllotments_EventScript_AllTogether_Text_4:
# 1643 "data/maps/PinestampAllotments/scripts.pory"
	.string "They'll be in a state by now. But the\n"
	.string "water never stopped, and that's the\l"
	.string "hard part done.\p"
	.string "Come up when you're ready. I want to see\n"
	.string "them.$"

PinestampAllotments_EventScript_AllTogether_Text_5:
# 1644 "data/maps/PinestampAllotments/scripts.pory"
	.string "And thank you, all of you! Back to work!$"

PinestampAllotments_EventScript_ClearLand_Text_0:
# 1687 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} used Cut!$"

PinestampAllotments_EventScript_ClearLand_Text_1:
# 1688 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} whirled into the brush,\n"
	.string "blades first!$"

PinestampAllotments_EventScript_ClearLand_Text_2:
# 1689 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} crushed the rocks\n"
	.string "between its pincers!$"

PinestampAllotments_EventScript_ClearLand_Text_3:
# 1690 "data/maps/PinestampAllotments/scripts.pory"
	.string "{STR_VAR_1} took hold of the\n"
	.string "biggest tree and pulled!$"

PinestampAllotments_EventScript_ClearLand_Text_4:
# 1705 "data/maps/PinestampAllotments/scripts.pory"
	.string "There was another bed under there!\p"
	.string "And the road goes on, past the hedge\n"
	.string "and round to the south.$"

PinestampAllotments_EventScript_ClearLand_Text_5:
# 1707 "data/maps/PinestampAllotments/scripts.pory"
	.string "A yard, and a tool shed! There's plenty\n"
	.string "of room to build here.$"

PinestampAllotments_EventScript_ClearLand_Text_6:
# 1709 "data/maps/PinestampAllotments/scripts.pory"
	.string "A third bed! And the road carries on to\n"
	.string "the west.$"

PinestampAllotments_EventScript_ClearLand_Text_7:
# 1711 "data/maps/PinestampAllotments/scripts.pory"
	.string "A fourth bed, and a sunny corner that'd\n"
	.string "suit a greenhouse.$"

PinestampAllotments_EventScript_Place_Text_0:
# 1732 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 2: {PLAYER}”$"

PinestampAllotments_EventScript_Place_Text_1:
# 1734 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 3: {PLAYER}”$"

PinestampAllotments_EventScript_Place_Text_2:
# 1736 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a lot of flat ground here.\n"
	.string "Enough for a barn.\p"
	.string "Uncle Seng might know somebody who\n"
	.string "could build one.$"

PinestampAllotments_EventScript_Place_Text_3:
# 1738 "data/maps/PinestampAllotments/scripts.pory"
	.string "The sunniest corner of the farm. A\n"
	.string "greenhouse would do well here.$"

PinestampAllotments_EventScript_Place_Text_4:
# 1743 "data/maps/PinestampAllotments/scripts.pory"
	.string "The tool shed. Everything's on its own\n"
	.string "hook, and the hose is coiled up by the\l"
	.string "door.$"

PinestampAllotments_EventScript_Place_Text_5:
# 1745 "data/maps/PinestampAllotments/scripts.pory"
	.string "An old tool shed. The roof leaks, and\n"
	.string "the hose is full of holes.$"

PinestampAllotments_EventScript_Place_Text_6:
# 1752 "data/maps/PinestampAllotments/scripts.pory"
	.string "Rows and rows of seedlings. It's lovely\n"
	.string "and warm in there.$"

PinestampAllotments_EventScript_Place_Text_7:
# 1754 "data/maps/PinestampAllotments/scripts.pory"
	.string "The pump that feeds the sprinklers. It\n"
	.string "hums to itself.$"

PinestampAllotments_EventScript_Place_Text_8:
# 1756 "data/maps/PinestampAllotments/scripts.pory"
	.string "A scarecrow in Uncle Seng's old hat. It's\n"
	.string "doing a fine job.$"

PinestampAllotments_EventScript_Place_Text_9:
# 1758 "data/maps/PinestampAllotments/scripts.pory"
	.string "It's a tractor. It's very red.\p"
	.string "Face a bed to sow or harvest all of it at\n"
	.string "once.$"

PinestampAllotments_EventScript_WestRoad_Text_0:
# 1772 "data/maps/PinestampAllotments/scripts.pory"
	.string "Big rocks, all across the road. You can\n"
	.string "hear Tauros somewhere beyond them.\p"
	.string "Nobody could get at them without\n"
	.string "clearing the brambles on this side\l"
	.string "first.$"

PinestampAllotments_EventScript_WestRoad_Text_1:
# 1774 "data/maps/PinestampAllotments/scripts.pory"
	.string "Big rocks, all across the road. There's\n"
	.string "an old sign behind them: “Pinestamp\l"
	.string "Ranch”.\p"
	.string "It must belong to Uncle Seng's family.\n"
	.string "He might open it up for somebody he\l"
	.string "knew well. Two hearts' worth, say.$"

PinestampAllotments_EventScript_WestRoad_Text_2:
# 1776 "data/maps/PinestampAllotments/scripts.pory"
	.string "Big rocks, all across the road. There's\n"
	.string "an old sign behind them: “Pinestamp\l"
	.string "Ranch”.\p"
	.string "Uncle Seng said he had something to ask\n"
	.string "you. Maybe this is it.$"

PinestampAllotments_EventScript_Compost_Text_0:
# 1787 "data/maps/PinestampAllotments/scripts.pory"
	.string "The compost bay.\n"
	.string "Ready to dig in: {STR_VAR_3}$"

PinestampAllotments_EventScript_Compost_Text_1:
# 1790 "data/maps/PinestampAllotments/scripts.pory"
	.string "It takes two of something to make any\n"
	.string "more, and there's nothing spare in the\l"
	.string "store.$"

PinestampAllotments_EventScript_Compost_Text_2:
# 1793 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to put in? Every two\n"
	.string "make enough for one patch.$"

PinestampAllotments_EventScript_Compost_Text_3:
# 1808 "data/maps/PinestampAllotments/scripts.pory"
	.string "The bay's full to the top!$"

PinestampAllotments_EventScript_Compost_Text_4:
# 1810 "data/maps/PinestampAllotments/scripts.pory"
	.string "That's started to rot down nicely.\n"
	.string "Compost made: {STR_VAR_1}$"

PinestampAllotments_EventScript_NeighboursPlot_Text_0:
# 1818 "data/maps/PinestampAllotments/scripts.pory"
	.string "Cabbages and carrots, in very straight\n"
	.string "rows.\n"
	.string "Somebody takes this seriously.$"

PinestampAllotments_EventScript_Board_Text_0:
# 1823 "data/maps/PinestampAllotments/scripts.pory"
	.string "Pinestamp Allotments\n"
	.string "“Beds to let. Ask for Seng.”$"

PinestampAllotments_EventScript_Board_Text_1:
# 1826 "data/maps/PinestampAllotments/scripts.pory"
	.string "There's a smart new notice pinned over\n"
	.string "the top.\p"
	.string "“An offer has been received for this\n"
	.string "land. All enquiries to Grand Table.”$"

PinestampAllotments_EventScript_Board_Text_2:
# 1835 "data/maps/PinestampAllotments/scripts.pory"
	.string "What would you like to read?$"

PinestampAllotments_EventScript_Board_Text_3:
# 1837 "data/maps/PinestampAllotments/scripts.pory"
	.string "The next market$"

PinestampAllotments_EventScript_Board_Text_4:
# 1837 "data/maps/PinestampAllotments/scripts.pory"
	.string "Orders$"

PinestampAllotments_EventScript_Board_Text_5:
# 1837 "data/maps/PinestampAllotments/scripts.pory"
	.string "Neighbours$"

PinestampAllotments_EventScript_Board_Text_6:
# 1845 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Good neighbours, and how well\n"
	.string "{PLAYER} knows them”$"

PinestampAllotments_EventScript_BoardMarket_Text_0:
# 1866 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Market day today, until midnight!”$"

PinestampAllotments_EventScript_BoardMarket_Text_1:
# 1868 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Market day today, until 8 PM!”$"

PinestampAllotments_EventScript_BoardMarket_Text_2:
# 1872 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Market day tomorrow, from 6 AM!”$"

PinestampAllotments_EventScript_BoardMarket_Text_3:
# 1875 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Next market: {STR_VAR_3},\n"
	.string "6 AM to midnight.”$"

PinestampAllotments_EventScript_BoardMarket_Text_4:
# 1877 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Next market: {STR_VAR_3},\n"
	.string "6 AM to 8 PM.”$"

PinestampAllotments_EventScript_BoardMarket_Text_5:
# 1881 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Wanted: {STR_VAR_1}\n"
	.string "Too many: {STR_VAR_2}”$"

PinestampAllotments_EventScript_BoardMarket_Text_6:
# 1885 "data/maps/PinestampAllotments/scripts.pory"
	.string "“THE HARVEST FESTIVAL!\n"
	.string "On the green today, until midnight.”$"

PinestampAllotments_EventScript_BoardMarket_Text_7:
# 1887 "data/maps/PinestampAllotments/scripts.pory"
	.string "“THE HARVEST FESTIVAL!\n"
	.string "{STR_VAR_1}, on the green. Days to\l"
	.string "go: {STR_VAR_2}”$"

PinestampAllotments_EventScript_BoardMarket_Text_8:
# 1890 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Shall we have a harvest festival\n"
	.string "again? Not until {PLAYER} has a share\l"
	.string "in every stall, says the Co-op.”\p"
	.string "Somebody's added in pencil:\n"
	.string "“{STR_VAR_1} to go!”$"

PinestampAllotments_EventScript_BoardOrders_Text_0:
# 1901 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Wanted by {STR_VAR_3}:\n"
	.string "{STR_VAR_1}, for {STR_VAR_2}.”$"

PinestampAllotments_EventScript_BoardOrders_Text_1:
# 1903 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Pays ¥{STR_VAR_1}”$"

PinestampAllotments_EventScript_BoardOrders_Text_2:
# 1909 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Please deliver by hand!”$"

PinestampAllotments_EventScript_BoardOrders_Text_3:
# 1913 "data/maps/PinestampAllotments/scripts.pory"
	.string "Nobody's ordered anything at the\n"
	.string "moment.$"

PinestampAllotments_EventScript_Tools_Text_0:
# 1919 "data/maps/PinestampAllotments/scripts.pory"
	.string "A spade and a fork, worn smooth at the\n"
	.string "handles.$"

PinestampAllotments_EventScript_BedMarker_Text_0:
# 1926 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 1: {PLAYER}”$"

PinestampAllotments_EventScript_BedMarker_Text_1:
# 1928 "data/maps/PinestampAllotments/scripts.pory"
	.string "“Plot 1: to let”$"
