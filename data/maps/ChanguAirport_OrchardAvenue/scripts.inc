ChanguAirport_OrchardAvenue_MapScripts::
# 8 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 19 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_LOAD
# 22 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_2, 0
# 10 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_SetUpOwners
# 11 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_NewCrowd
# 12 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetState
# 13 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, ORCHARD_STATE_NEW
	goto_if_eq ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 14 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_1, 1
# 15 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setobjectxyperm LOCALID_ORCHARD_LEE, 17, 6
# 16 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setobjectmovementtype LOCALID_ORCHARD_LEE, MOVEMENT_TYPE_FACE_DOWN
	return

ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_LOAD:
# 20 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_DrawShops
	return

ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 23 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, ChanguAirport_OrchardAvenue_EventScript_MeetLee
# 24 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, ChanguAirport_OrchardAvenue_EventScript_NewFlight
	.2byte 0


ChanguAirport_OrchardAvenue_EventScript_MeetLee::
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lockall
# 33 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_1, 0
# 34 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_0
# 35 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement LOCALID_PLAYER
# 36 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_PIN
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_ORCHARD_LEE, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_1
# 38 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement LOCALID_ORCHARD_LEE
# 39 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_0
# 40 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_1
# 41 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_2
# 42 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_MeetLee
# 43 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_3, MSGBOX_YESNO
# 44 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_MeetLee_2
# 53 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_5
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_ORCHARD_LEE, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_3
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_4
# 57 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement 0
# 58 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops
# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_ORCHARD_LEE, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_5
# 60 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement LOCALID_ORCHARD_LEE
# 61 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_LeeStaysHere
# 62 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	releaseall
	end

ChanguAirport_OrchardAvenue_EventScript_MeetLee_2:
# 45 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_4
# 46 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 47 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_ORCHARD_LEE, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_2
# 48 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement LOCALID_ORCHARD_LEE
# 49 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_LeeStaysHere
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	releaseall
	end


ChanguAirport_OrchardAvenue_EventScript_LeeStaysHere:
# 68 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyobjectxytoperm LOCALID_ORCHARD_LEE
# 69 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setobjectmovementtype LOCALID_ORCHARD_LEE, MOVEMENT_TYPE_FACE_LEFT
	return


ChanguAirport_OrchardAvenue_EventScript_Lee::
# 74 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lock
# 75 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	faceplayer
# 76 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetState
# 77 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, ORCHARD_STATE_OPEN
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Lee_2
# 83 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Lee_Text_0, MSGBOX_YESNO
# 84 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Lee_5
# 89 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Lee_Text_2
# 90 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops
# 91 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end

ChanguAirport_OrchardAvenue_EventScript_Lee_2:
# 78 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_LeeRewards
# 79 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_LeeMenu
# 80 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end

ChanguAirport_OrchardAvenue_EventScript_Lee_5:
# 85 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Lee_Text_1
# 86 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end


ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops:
# 97 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_0
# 98 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_1
# 99 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_PickShop
# 100 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 101 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_2
# 102 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_PickShop
ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_2:
# 103 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8004, VAR_0x8006
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_3
# 107 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8007, VAR_0x8004
# 108 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_4
# 109 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 110 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 111 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_AcceptOffer
# 112 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 113 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_OpenShop
# 114 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject VAR_0x8005
# 115 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8007
# 116 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_OpenShop
# 117 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject VAR_0x8005
# 118 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_DrawShops
# 119 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_NewCrowd
# 120 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_AddShoppers
# 121 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	special DrawWholeMapView
# 122 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_TRUCK_DOOR
# 123 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay 48
# 124 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_TRUCK_DOOR
# 125 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay 48
# 126 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 127 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 128 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_5
# 129 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitfanfare
# 130 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 131 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitbuttonpress
# 132 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_6
# 133 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_7
# 134 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
	return

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_3:
# 104 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_3
# 105 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_PickShop
	goto ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_2


ChanguAirport_OrchardAvenue_EventScript_PickShop:
# 140 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_RESULT, NO
ChanguAirport_OrchardAvenue_EventScript_PickShop_2:
# 141 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_PickShop_3
	return

ChanguAirport_OrchardAvenue_EventScript_PickShop_3:
# 142 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_0
# 143 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultichoice 0, 0, TRUE, 5, 0, DYN_MULTICHOICE_CB_NONE, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_1, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_2, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_3, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_4, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_5, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_6, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_7
# 145 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 146 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addvar VAR_0x8004, ORCHARD_SHOP_RAFFLE
# 147 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_0x8004
# 148 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_RAFFLE, ChanguAirport_OrchardAvenue_EventScript_PickShop_6
# 150 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_SALON, ChanguAirport_OrchardAvenue_EventScript_PickShop_7
# 152 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_DOJO, ChanguAirport_OrchardAvenue_EventScript_PickShop_8
# 154 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_MARKET, ChanguAirport_OrchardAvenue_EventScript_PickShop_9
# 156 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_FLORIST, ChanguAirport_OrchardAvenue_EventScript_PickShop_10
# 158 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_ANTIQUES, ChanguAirport_OrchardAvenue_EventScript_PickShop_11
# 160 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_CAFE, ChanguAirport_OrchardAvenue_EventScript_PickShop_12
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_6:
# 149 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_8, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_7:
# 151 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_9, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_8:
# 153 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_10, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_9:
# 155 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_11, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_10:
# 157 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_12, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_11:
# 159 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_13, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_12:
# 161 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_14, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2


ChanguAirport_OrchardAvenue_EventScript_LeeRewards:
# 169 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetReward
ChanguAirport_OrchardAvenue_EventScript_LeeRewards_2:
# 170 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne ChanguAirport_OrchardAvenue_EventScript_LeeRewards_3
	return

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_3:
# 171 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_TEMP_4, VAR_RESULT
# 172 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_TEMP_4
# 173 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 10, ChanguAirport_OrchardAvenue_EventScript_LeeRewards_7
# 177 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 15, ChanguAirport_OrchardAvenue_EventScript_LeeRewards_8
# 179 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 25, ChanguAirport_OrchardAvenue_EventScript_LeeRewards_9
# 181 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 30, ChanguAirport_OrchardAvenue_EventScript_LeeRewards_10
# 183 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 60, ChanguAirport_OrchardAvenue_EventScript_LeeRewards_11
# 187 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_8
ChanguAirport_OrchardAvenue_EventScript_LeeRewards_5:
# 189 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	giveitem VAR_0x8005
# 190 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_LeeRewards_14
# 194 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetReward
# 195 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8006, TRUE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_LeeRewards_17
ChanguAirport_OrchardAvenue_EventScript_LeeRewards_16:
# 198 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_TakeReward
# 199 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_TEMP_4, 60
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_LeeRewards_20
ChanguAirport_OrchardAvenue_EventScript_LeeRewards_19:
# 203 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetReward
	goto ChanguAirport_OrchardAvenue_EventScript_LeeRewards_2

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_7:
# 174 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_0
# 175 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_1
# 176 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_LeeRewards_5

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_8:
# 178 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_LeeRewards_5

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_9:
# 180 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_4
	goto ChanguAirport_OrchardAvenue_EventScript_LeeRewards_5

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_10:
# 182 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_LeeRewards_5

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_11:
# 184 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_6
# 185 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_LeeRewards_5

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_14:
# 191 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_9
	return

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_17:
# 196 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_10
	goto ChanguAirport_OrchardAvenue_EventScript_LeeRewards_16

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_20:
# 200 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_11
# 201 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_12
	goto ChanguAirport_OrchardAvenue_EventScript_LeeRewards_19


ChanguAirport_OrchardAvenue_EventScript_LeeMenu:
# 209 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_3, 1
ChanguAirport_OrchardAvenue_EventScript_LeeMenu_2:
# 210 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_TEMP_3, 1
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_LeeMenu_3
# 237 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeMenu_Text_3
	return

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_3:
# 211 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_LeeMenu_Text_0
# 212 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 213 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PushLeeMenu
# 214 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 215 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 216 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 0, ChanguAirport_OrchardAvenue_EventScript_LeeMenu_6
# 218 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 1, ChanguAirport_OrchardAvenue_EventScript_LeeMenu_7
# 220 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 2, ChanguAirport_OrchardAvenue_EventScript_LeeMenu_8
# 222 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 3, ChanguAirport_OrchardAvenue_EventScript_LeeMenu_9
# 231 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 4, ChanguAirport_OrchardAvenue_EventScript_LeeMenu_10
# 234 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_3, 0
	goto ChanguAirport_OrchardAvenue_EventScript_LeeMenu_2

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_6:
# 217 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Takings
	goto ChanguAirport_OrchardAvenue_EventScript_LeeMenu_2

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_7:
# 219 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Shops
	goto ChanguAirport_OrchardAvenue_EventScript_LeeMenu_2

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_8:
# 221 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Word
	goto ChanguAirport_OrchardAvenue_EventScript_LeeMenu_2

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_9:
# 223 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeMenu_Text_1
# 224 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 225 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 226 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	special HealPlayerParty
# 227 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playfanfare MUS_HEAL
# 228 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitfanfare
# 229 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 230 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_LeeMenu_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_LeeMenu_2

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_10:
# 232 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting
	goto ChanguAirport_OrchardAvenue_EventScript_LeeMenu_2


ChanguAirport_OrchardAvenue_EventScript_Takings:
# 242 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_CollectTakings
# 243 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Takings_2
# 251 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_SHOP
# 252 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Takings_Text_2
# 253 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Takings_5
ChanguAirport_OrchardAvenue_EventScript_Takings_4:
	return

ChanguAirport_OrchardAvenue_EventScript_Takings_2:
# 244 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Takings_8
# 247 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Takings_Text_1
ChanguAirport_OrchardAvenue_EventScript_Takings_7:
	return

ChanguAirport_OrchardAvenue_EventScript_Takings_5:
# 254 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Takings_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_Takings_4

ChanguAirport_OrchardAvenue_EventScript_Takings_8:
# 245 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Takings_Text_0
	goto ChanguAirport_OrchardAvenue_EventScript_Takings_7


ChanguAirport_OrchardAvenue_EventScript_Word:
# 261 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetStatus
# 262 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8004, ORCHARD_MAX_LEVEL
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Word_2
# 265 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_1
ChanguAirport_OrchardAvenue_EventScript_Word_1:
# 267 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Word_6
ChanguAirport_OrchardAvenue_EventScript_Word_5:
# 270 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_ne ChanguAirport_OrchardAvenue_EventScript_Word_9
ChanguAirport_OrchardAvenue_EventScript_Word_8:
# 274 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetTrend
# 275 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Word_12
# 279 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_TEMP_4, VAR_RESULT
# 280 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_TEMP_4
# 281 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 1, ChanguAirport_OrchardAvenue_EventScript_Word_16
# 282 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 5, ChanguAirport_OrchardAvenue_EventScript_Word_16
# 284 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 2, ChanguAirport_OrchardAvenue_EventScript_Word_17
# 285 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 6, ChanguAirport_OrchardAvenue_EventScript_Word_17
# 287 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 3, ChanguAirport_OrchardAvenue_EventScript_Word_18
# 288 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 7, ChanguAirport_OrchardAvenue_EventScript_Word_18
ChanguAirport_OrchardAvenue_EventScript_Word_14:
# 291 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_TEMP_4, ORCHARD_HEARD_QUIET
	goto_if_ge ChanguAirport_OrchardAvenue_EventScript_Word_20
ChanguAirport_OrchardAvenue_EventScript_Word_19:
	return

ChanguAirport_OrchardAvenue_EventScript_Word_2:
# 263 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_0
	goto ChanguAirport_OrchardAvenue_EventScript_Word_1

ChanguAirport_OrchardAvenue_EventScript_Word_6:
# 268 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_Word_5

ChanguAirport_OrchardAvenue_EventScript_Word_9:
# 271 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8006
# 272 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_Word_8

ChanguAirport_OrchardAvenue_EventScript_Word_12:
# 276 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_4
	return

ChanguAirport_OrchardAvenue_EventScript_Word_16:
# 283 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_Word_14

ChanguAirport_OrchardAvenue_EventScript_Word_17:
# 286 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_6
	goto ChanguAirport_OrchardAvenue_EventScript_Word_14

ChanguAirport_OrchardAvenue_EventScript_Word_18:
# 289 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_Word_14

ChanguAirport_OrchardAvenue_EventScript_Word_20:
# 292 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Word_Text_8
	goto ChanguAirport_OrchardAvenue_EventScript_Word_19


ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting:
# 298 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_BufferName
# 299 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_0
# 300 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_1, MSGBOX_YESNO
# 301 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_2
ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_1:
# 309 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_3
# 310 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 311 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PushGreetings
# 312 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 313 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_ne ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_5
ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_4:
	return

ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_2:
# 302 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 303 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreen FADE_TO_BLACK
# 304 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_EnterName
# 305 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitstate
# 306 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_BufferName
# 307 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_1

ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_5:
# 314 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_SetGreeting
# 315 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_4
	goto ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_4


ChanguAirport_OrchardAvenue_EventScript_Shops:
# 323 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Shops_Text_0
# 324 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 325 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PushShops
# 326 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 327 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 328 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case MULTI_B_PRESSED, ChanguAirport_OrchardAvenue_EventScript_Shops_3
# 330 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_MENU_OPEN_SHOP, ChanguAirport_OrchardAvenue_EventScript_Shops_4
# 334 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 335 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetShopInfo
# 336 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_TEMP_4, VAR_RESULT
# 337 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8006, ORCHARD_MAX_SHOP_RANK
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shops_6
# 340 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shops_Text_2
ChanguAirport_OrchardAvenue_EventScript_Shops_5:
# 342 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetShopInfo
# 343 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_0x8007
# 344 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_PRICES_NORMAL, ChanguAirport_OrchardAvenue_EventScript_Shops_11
# 346 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_PRICES_LOW, ChanguAirport_OrchardAvenue_EventScript_Shops_12
# 348 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_PRICES_HIGH, ChanguAirport_OrchardAvenue_EventScript_Shops_13
ChanguAirport_OrchardAvenue_EventScript_Shops_9:
# 351 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Shops_Text_6
# 352 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 353 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, ChanguAirport_OrchardAvenue_EventScript_Shops_Text_7, ChanguAirport_OrchardAvenue_EventScript_Shops_Text_8, ChanguAirport_OrchardAvenue_EventScript_Shops_Text_9
# 354 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 355 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 0, ChanguAirport_OrchardAvenue_EventScript_Shops_16
# 357 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 1, ChanguAirport_OrchardAvenue_EventScript_Shops_17
ChanguAirport_OrchardAvenue_EventScript_Shops_14:
	return

ChanguAirport_OrchardAvenue_EventScript_Shops_3:
	return

ChanguAirport_OrchardAvenue_EventScript_Shops_4:
# 331 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_OpenAnother
	return

ChanguAirport_OrchardAvenue_EventScript_Shops_6:
# 338 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shops_Text_1
	goto ChanguAirport_OrchardAvenue_EventScript_Shops_5

ChanguAirport_OrchardAvenue_EventScript_Shops_11:
# 345 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shops_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_Shops_9

ChanguAirport_OrchardAvenue_EventScript_Shops_12:
# 347 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shops_Text_4
	goto ChanguAirport_OrchardAvenue_EventScript_Shops_9

ChanguAirport_OrchardAvenue_EventScript_Shops_13:
# 349 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shops_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_Shops_9

ChanguAirport_OrchardAvenue_EventScript_Shops_16:
# 356 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Prices
	goto ChanguAirport_OrchardAvenue_EventScript_Shops_14

ChanguAirport_OrchardAvenue_EventScript_Shops_17:
# 358 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_ChangeShop
	goto ChanguAirport_OrchardAvenue_EventScript_Shops_14


ChanguAirport_OrchardAvenue_EventScript_Prices:
# 365 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_TEMP_4, TRUE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Prices_2
# 369 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Prices_Text_1
# 370 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 372 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, ChanguAirport_OrchardAvenue_EventScript_Prices_Text_2, ChanguAirport_OrchardAvenue_EventScript_Prices_Text_3, ChanguAirport_OrchardAvenue_EventScript_Prices_Text_4, ChanguAirport_OrchardAvenue_EventScript_Prices_Text_5
# 373 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, ORCHARD_PRICES_HIGH
	goto_if_gt ChanguAirport_OrchardAvenue_EventScript_Prices_5
# 376 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_SetPrices
# 377 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetShopInfo
# 378 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Prices_Text_6
	return

ChanguAirport_OrchardAvenue_EventScript_Prices_2:
# 366 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Prices_Text_0
	return

ChanguAirport_OrchardAvenue_EventScript_Prices_5:
	return


ChanguAirport_OrchardAvenue_EventScript_ChangeShop:
# 383 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_0, MSGBOX_YESNO
# 384 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ChangeShop_2
# 387 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	checkmoney 10000
# 388 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ChangeShop_5
# 392 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_2
# 393 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 394 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PushShopTypes
# 395 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 396 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ChangeShop_8
# 399 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 400 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_BufferTypeName
# 401 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_3, MSGBOX_YESNO
# 402 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ChangeShop_11
# 405 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	removemoney 10000
# 406 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 407 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 408 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8007, VAR_0x8005
# 409 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addvar VAR_0x8007, LOCALID_ORCHARD_OWNER_0
# 410 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	removeobject VAR_0x8007
# 411 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_ChangeShop
# 412 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_ShutterGoesUp
# 413 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_4
	return

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_2:
	return

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_5:
# 389 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_1
	return

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_8:
	return

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_11:
	return


ChanguAirport_OrchardAvenue_EventScript_OpenAnother:
# 418 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenAnother_Text_0, MSGBOX_YESNO
# 419 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OpenAnother_2
# 422 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	checkmoney 5000
# 423 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OpenAnother_5
# 427 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_OpenAnother_Text_2
# 428 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 429 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_0x8005, ORCHARD_PLOT_COUNT
# 430 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PushShopTypes
# 431 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 432 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OpenAnother_8
# 435 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 436 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	removemoney 5000
# 437 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 438 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 439 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_OpenShop
# 440 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_ShutterGoesUp
# 441 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_BufferTypeName
# 442 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenAnother_Text_3
	return

ChanguAirport_OrchardAvenue_EventScript_OpenAnother_2:
	return

ChanguAirport_OrchardAvenue_EventScript_OpenAnother_5:
# 424 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenAnother_Text_1
	return

ChanguAirport_OrchardAvenue_EventScript_OpenAnother_8:
	return


ChanguAirport_OrchardAvenue_EventScript_ShutterGoesUp:
# 448 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject VAR_0x8005
# 449 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_DrawShops
# 450 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	special DrawWholeMapView
# 451 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_TRUCK_DOOR
# 452 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay 48
# 453 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
	return


ChanguAirport_OrchardAvenue_EventScript_NewFlight::
# 461 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lockall
# 462 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_2, 0
# 463 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_DING_DONG
# 464 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_NewFlight_Text_0
# 465 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 466 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay 60
# 467 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 468 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 469 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	removeobject LOCALID_ORCHARD_SHOPPER_0
# 470 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	removeobject LOCALID_ORCHARD_SHOPPER_1
# 471 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	removeobject LOCALID_ORCHARD_SHOPPER_2
# 472 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	removeobject LOCALID_ORCHARD_SHOPPER_3
# 473 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_NewCrowd
# 474 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_AddShoppers
# 475 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 476 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	releaseall
	end


ChanguAirport_OrchardAvenue_EventScript_AddShoppers:
# 481 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	goto_if_unset FLAG_TEMP_19, ChanguAirport_OrchardAvenue_EventScript_AddShoppers_2
ChanguAirport_OrchardAvenue_EventScript_AddShoppers_1:
# 484 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	goto_if_unset FLAG_TEMP_1A, ChanguAirport_OrchardAvenue_EventScript_AddShoppers_5
ChanguAirport_OrchardAvenue_EventScript_AddShoppers_4:
# 487 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	goto_if_unset FLAG_TEMP_1B, ChanguAirport_OrchardAvenue_EventScript_AddShoppers_8
ChanguAirport_OrchardAvenue_EventScript_AddShoppers_7:
# 490 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	goto_if_unset FLAG_TEMP_1C, ChanguAirport_OrchardAvenue_EventScript_AddShoppers_11
ChanguAirport_OrchardAvenue_EventScript_AddShoppers_10:
	return

ChanguAirport_OrchardAvenue_EventScript_AddShoppers_2:
# 482 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject LOCALID_ORCHARD_SHOPPER_0
	goto ChanguAirport_OrchardAvenue_EventScript_AddShoppers_1

ChanguAirport_OrchardAvenue_EventScript_AddShoppers_5:
# 485 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject LOCALID_ORCHARD_SHOPPER_1
	goto ChanguAirport_OrchardAvenue_EventScript_AddShoppers_4

ChanguAirport_OrchardAvenue_EventScript_AddShoppers_8:
# 488 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject LOCALID_ORCHARD_SHOPPER_2
	goto ChanguAirport_OrchardAvenue_EventScript_AddShoppers_7

ChanguAirport_OrchardAvenue_EventScript_AddShoppers_11:
# 491 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject LOCALID_ORCHARD_SHOPPER_3
	goto ChanguAirport_OrchardAvenue_EventScript_AddShoppers_10


ChanguAirport_OrchardAvenue_EventScript_Shopper::
# 498 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lock
# 499 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	faceplayer
# 500 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetShopperChat
# 501 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 502 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_DONE, ChanguAirport_OrchardAvenue_EventScript_Shopper_3
# 506 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_WANTS, ChanguAirport_OrchardAvenue_EventScript_Shopper_4
# 508 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_FACE, ChanguAirport_OrchardAvenue_EventScript_Shopper_5
# 510 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_LOVED, ChanguAirport_OrchardAvenue_EventScript_Shopper_6
# 516 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_WORTH_IT, ChanguAirport_OrchardAvenue_EventScript_Shopper_7
# 522 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_BARGAIN, ChanguAirport_OrchardAvenue_EventScript_Shopper_8
# 528 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_NICE, ChanguAirport_OrchardAvenue_EventScript_Shopper_9
# 534 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_TOO_DEAR, ChanguAirport_OrchardAvenue_EventScript_Shopper_10
# 540 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_QUIET, ChanguAirport_OrchardAvenue_EventScript_Shopper_11
# 546 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_EMPTY, ChanguAirport_OrchardAvenue_EventScript_Shopper_12
# 552 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_CHAT_DUPLICATE, ChanguAirport_OrchardAvenue_EventScript_Shopper_13
ChanguAirport_OrchardAvenue_EventScript_Shopper_1:
# 559 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_AfterChat
# 560 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end

ChanguAirport_OrchardAvenue_EventScript_Shopper_3:
# 503 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_0
# 504 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end

ChanguAirport_OrchardAvenue_EventScript_Shopper_4:
# 507 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_ShopperWants
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_5:
# 509 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_GymLeader
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_6:
# 511 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shopper_14
# 514 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_7:
# 517 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shopper_17
# 520 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_4
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_8:
# 523 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shopper_20
# 526 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_6
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_9:
# 529 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shopper_23
# 532 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_8
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_10:
# 535 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shopper_26
# 538 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_10
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_11:
# 541 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shopper_29
# 544 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_12
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_12:
# 547 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shopper_32
# 550 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_14
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_13:
# 553 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Shopper_35
# 556 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_16
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_14:
# 512 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_1
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_17:
# 518 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_20:
# 524 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_23:
# 530 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_26:
# 536 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_9
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_29:
# 542 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_11
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_32:
# 548 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_13
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1

ChanguAirport_OrchardAvenue_EventScript_Shopper_35:
# 554 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_15
	goto ChanguAirport_OrchardAvenue_EventScript_Shopper_1


ChanguAirport_OrchardAvenue_EventScript_ShopperWants:
# 565 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_0x8004
# 566 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_RAFFLE, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_3
# 572 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_SALON, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_4
# 578 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_DOJO, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_5
# 584 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_MARKET, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_6
# 590 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_FLORIST, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_7
# 596 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_ANTIQUES, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_8
# 602 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_CAFE, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_9
# 608 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_NURSERY, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_10
ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1:
# 615 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 616 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitbuttonpress
# 617 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_16
# 618 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 619 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PushOpenTypes
# 621 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, TRUE, 6, FALSE, MULTI_B_PRESSED, DYN_MULTICHOICE_CB_NONE
# 622 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_Recommend
# 623 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 624 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_ADVICE_RIGHT, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_13
# 627 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_ADVICE_WRONG, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_14
# 629 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_ADVICE_NONE_TRUE, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_15
# 631 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_ADVICE_NONE_FALSE, ChanguAirport_OrchardAvenue_EventScript_ShopperWants_16
ChanguAirport_OrchardAvenue_EventScript_ShopperWants_11:
	return

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_3:
# 567 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ShopperWants_17
# 570 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_1
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_4:
# 573 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ShopperWants_20
# 576 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_5:
# 579 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ShopperWants_23
# 582 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_6:
# 585 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ShopperWants_26
# 588 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_7:
# 591 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ShopperWants_29
# 594 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_9
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_8:
# 597 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ShopperWants_32
# 600 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_11
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_9:
# 603 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ShopperWants_35
# 606 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_13
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_10:
# 609 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_ShopperWants_38
# 612 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_15
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_13:
# 625 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_SUCCESS
# 626 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_17
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_11

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_14:
# 628 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_18
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_11

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_15:
# 630 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_19
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_11

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_16:
# 632 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_20
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_11

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_17:
# 568 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_0
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_20:
# 574 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_23:
# 580 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_4
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_26:
# 586 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_6
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_29:
# 592 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_8
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_32:
# 598 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_10
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_35:
# 604 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_12
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_38:
# 610 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_14
	goto ChanguAirport_OrchardAvenue_EventScript_ShopperWants_1


ChanguAirport_OrchardAvenue_EventScript_GymLeader:
# 639 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_0x8004
# 640 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 0, ChanguAirport_OrchardAvenue_EventScript_GymLeader_3
# 642 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 1, ChanguAirport_OrchardAvenue_EventScript_GymLeader_4
# 644 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 2, ChanguAirport_OrchardAvenue_EventScript_GymLeader_5
# 646 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 3, ChanguAirport_OrchardAvenue_EventScript_GymLeader_6
# 648 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 4, ChanguAirport_OrchardAvenue_EventScript_GymLeader_7
# 650 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 5, ChanguAirport_OrchardAvenue_EventScript_GymLeader_8
# 652 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 6, ChanguAirport_OrchardAvenue_EventScript_GymLeader_9
# 654 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 7, ChanguAirport_OrchardAvenue_EventScript_GymLeader_10
ChanguAirport_OrchardAvenue_EventScript_GymLeader_1:
	return

ChanguAirport_OrchardAvenue_EventScript_GymLeader_3:
# 641 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_0
	goto ChanguAirport_OrchardAvenue_EventScript_GymLeader_1

ChanguAirport_OrchardAvenue_EventScript_GymLeader_4:
# 643 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_1
	goto ChanguAirport_OrchardAvenue_EventScript_GymLeader_1

ChanguAirport_OrchardAvenue_EventScript_GymLeader_5:
# 645 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_GymLeader_1

ChanguAirport_OrchardAvenue_EventScript_GymLeader_6:
# 647 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_GymLeader_1

ChanguAirport_OrchardAvenue_EventScript_GymLeader_7:
# 649 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_4
	goto ChanguAirport_OrchardAvenue_EventScript_GymLeader_1

ChanguAirport_OrchardAvenue_EventScript_GymLeader_8:
# 651 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_GymLeader_1

ChanguAirport_OrchardAvenue_EventScript_GymLeader_9:
# 653 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_6
	goto ChanguAirport_OrchardAvenue_EventScript_GymLeader_1

ChanguAirport_OrchardAvenue_EventScript_GymLeader_10:
# 655 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_GymLeader_1


ChanguAirport_OrchardAvenue_EventScript_AfterChat:
# 662 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_EndChat
# 663 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_TEMP_4, VAR_RESULT
# 664 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_ne ChanguAirport_OrchardAvenue_EventScript_AfterChat_2
ChanguAirport_OrchardAvenue_EventScript_AfterChat_1:
# 672 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_TEMP_4, TRUE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_AfterChat_5
ChanguAirport_OrchardAvenue_EventScript_AfterChat_4:
# 675 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_ne ChanguAirport_OrchardAvenue_EventScript_AfterChat_8
ChanguAirport_OrchardAvenue_EventScript_AfterChat_7:
# 690 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
	return

ChanguAirport_OrchardAvenue_EventScript_AfterChat_2:
# 665 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	buffernumberstring STR_VAR_3, VAR_0x8004
# 666 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playfanfare MUS_LEVEL_UP
# 667 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_0
# 668 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitfanfare
# 669 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 670 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitbuttonpress
	goto ChanguAirport_OrchardAvenue_EventScript_AfterChat_1

ChanguAirport_OrchardAvenue_EventScript_AfterChat_5:
# 673 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_1
	goto ChanguAirport_OrchardAvenue_EventScript_AfterChat_4

ChanguAirport_OrchardAvenue_EventScript_AfterChat_8:
# 676 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_BufferName
# 677 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	buffernumberstring STR_VAR_2, VAR_0x8005
# 678 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 679 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_2
# 680 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitfanfare
# 681 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 682 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitbuttonpress
# 683 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8006, TRUE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_AfterChat_11
ChanguAirport_OrchardAvenue_EventScript_AfterChat_10:
# 686 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_AfterChat_13
	goto ChanguAirport_OrchardAvenue_EventScript_AfterChat_7

ChanguAirport_OrchardAvenue_EventScript_AfterChat_11:
# 684 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_AfterChat_10

ChanguAirport_OrchardAvenue_EventScript_AfterChat_13:
# 687 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_4
	goto ChanguAirport_OrchardAvenue_EventScript_AfterChat_7


ChanguAirport_OrchardAvenue_EventScript_Arrivals::
# 695 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lockall
# 696 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_HearArrivals
# 697 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Arrivals_Text_0
# 698 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	releaseall
	end


ChanguAirport_OrchardAvenue_EventScript_Owner::
# 705 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lock
# 706 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	faceplayer
# 707 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_BufferName
# 708 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetTalkedToShop
# 709 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_TEMP_5, VAR_RESULT
# 710 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_TEMP_5
# 711 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_RAFFLE, ChanguAirport_OrchardAvenue_EventScript_Owner_3
# 714 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_SALON, ChanguAirport_OrchardAvenue_EventScript_Owner_4
# 718 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_DOJO, ChanguAirport_OrchardAvenue_EventScript_Owner_5
# 729 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_MARKET, ChanguAirport_OrchardAvenue_EventScript_Owner_6
# 733 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_FLORIST, ChanguAirport_OrchardAvenue_EventScript_Owner_7
# 737 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_ANTIQUES, ChanguAirport_OrchardAvenue_EventScript_Owner_8
# 748 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_CAFE, ChanguAirport_OrchardAvenue_EventScript_Owner_9
# 759 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_NURSERY, ChanguAirport_OrchardAvenue_EventScript_Owner_10
ChanguAirport_OrchardAvenue_EventScript_Owner_1:
# 764 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end

ChanguAirport_OrchardAvenue_EventScript_Owner_3:
# 712 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_0
# 713 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Raffle
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_4:
# 715 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_1
# 716 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Services
# 717 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_5:
# 719 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Owner_Text_3
# 720 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 721 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_4, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_5, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_6
# 722 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 723 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 0, ChanguAirport_OrchardAvenue_EventScript_Owner_13
# 725 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 1, ChanguAirport_OrchardAvenue_EventScript_Owner_14
ChanguAirport_OrchardAvenue_EventScript_Owner_11:
# 728 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_6:
# 730 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Owner_Text_8
# 731 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Stock
# 732 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_9
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_7:
# 734 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Owner_Text_10
# 735 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Stock
# 736 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_11
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_8:
# 738 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Owner_Text_12
# 739 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 740 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_13, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_14, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_6
# 741 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 742 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 0, ChanguAirport_OrchardAvenue_EventScript_Owner_16
# 745 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 1, ChanguAirport_OrchardAvenue_EventScript_Owner_17
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_9:
# 749 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Owner_Text_16
# 750 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 751 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_17, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_18, ChanguAirport_OrchardAvenue_EventScript_Owner_Text_6
# 752 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 753 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 0, ChanguAirport_OrchardAvenue_EventScript_Owner_20
# 755 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 1, ChanguAirport_OrchardAvenue_EventScript_Owner_21
ChanguAirport_OrchardAvenue_EventScript_Owner_18:
# 758 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_19
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_10:
# 760 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_20
# 761 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Services
# 762 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_21
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_13:
# 724 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Services
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_11

ChanguAirport_OrchardAvenue_EventScript_Owner_14:
# 726 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Stock
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_11

ChanguAirport_OrchardAvenue_EventScript_Owner_16:
# 743 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_15
# 744 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Boxes
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_17:
# 746 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_SellRelics
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_20:
# 754 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Services
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_18

ChanguAirport_OrchardAvenue_EventScript_Owner_21:
# 756 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_Stock
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_18


ChanguAirport_OrchardAvenue_EventScript_Stock:
# 770 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 771 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_StartSelling
# 772 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitstate
# 773 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_StopSelling
	return


ChanguAirport_OrchardAvenue_EventScript_Services:
# 779 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_3, 1
ChanguAirport_OrchardAvenue_EventScript_Services_2:
# 780 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_TEMP_3, 1
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Services_3
	return

ChanguAirport_OrchardAvenue_EventScript_Services_3:
# 781 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_OneService
	goto ChanguAirport_OrchardAvenue_EventScript_Services_2


ChanguAirport_OrchardAvenue_EventScript_OneService:
# 787 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_3, 0
# 788 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PushServices
# 789 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OneService_2
# 793 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_OneService_Text_1
# 794 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 795 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 796 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OneService_5
# 799 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 800 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PickService
# 801 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OneService_8
# 805 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_3, MSGBOX_YESNO
# 806 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_3, 1
# 807 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OneService_11
# 810 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_4
# 811 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 812 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	special ChoosePartyMon
# 813 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitstate
# 814 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8004, PARTY_SIZE
	goto_if_ge ChanguAirport_OrchardAvenue_EventScript_OneService_14
# 817 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_UseService
# 818 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 819 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SERVICE_DONE, ChanguAirport_OrchardAvenue_EventScript_OneService_18
# 831 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SERVICE_NO_EFFECT, ChanguAirport_OrchardAvenue_EventScript_OneService_19
# 833 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SERVICE_IS_EGG, ChanguAirport_OrchardAvenue_EventScript_OneService_20
# 835 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SERVICE_NOT_EGG, ChanguAirport_OrchardAvenue_EventScript_OneService_21
ChanguAirport_OrchardAvenue_EventScript_OneService_16:
	return

ChanguAirport_OrchardAvenue_EventScript_OneService_2:
# 790 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_0
	return

ChanguAirport_OrchardAvenue_EventScript_OneService_5:
	return

ChanguAirport_OrchardAvenue_EventScript_OneService_8:
# 802 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_2
	return

ChanguAirport_OrchardAvenue_EventScript_OneService_11:
	return

ChanguAirport_OrchardAvenue_EventScript_OneService_14:
	return

ChanguAirport_OrchardAvenue_EventScript_OneService_18:
# 820 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_EXP_MAX
# 821 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_TEMP_5
# 822 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_SALON, ChanguAirport_OrchardAvenue_EventScript_OneService_23
# 824 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_DOJO, ChanguAirport_OrchardAvenue_EventScript_OneService_24
# 826 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_CAFE, ChanguAirport_OrchardAvenue_EventScript_OneService_25
# 828 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_NURSERY, ChanguAirport_OrchardAvenue_EventScript_OneService_26
	goto ChanguAirport_OrchardAvenue_EventScript_OneService_16

ChanguAirport_OrchardAvenue_EventScript_OneService_19:
# 832 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_9
	goto ChanguAirport_OrchardAvenue_EventScript_OneService_16

ChanguAirport_OrchardAvenue_EventScript_OneService_20:
# 834 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_10
	goto ChanguAirport_OrchardAvenue_EventScript_OneService_16

ChanguAirport_OrchardAvenue_EventScript_OneService_21:
# 836 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_11
	goto ChanguAirport_OrchardAvenue_EventScript_OneService_16

ChanguAirport_OrchardAvenue_EventScript_OneService_23:
# 823 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_OneService_16

ChanguAirport_OrchardAvenue_EventScript_OneService_24:
# 825 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_6
	goto ChanguAirport_OrchardAvenue_EventScript_OneService_16

ChanguAirport_OrchardAvenue_EventScript_OneService_25:
# 827 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_OneService_16

ChanguAirport_OrchardAvenue_EventScript_OneService_26:
# 829 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_8
	goto ChanguAirport_OrchardAvenue_EventScript_OneService_16


ChanguAirport_OrchardAvenue_EventScript_SellRelics:
# 843 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_0x8004, EIGHT_LIST_RELICS
# 844 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative EightIsland_PushHeld
# 845 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_SellRelics_2
# 849 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_1
# 850 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 851 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 852 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_SellRelics_5
# 856 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 857 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_0x8004, TRUE
# 858 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative EightIsland_RelicPrice
# 859 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	bufferitemname STR_VAR_1, VAR_0x8008
# 860 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_3, MSGBOX_YESNO
# 861 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_SellRelics_8
# 865 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_0x8004, TRUE
# 866 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative EightIsland_SellRelic
# 867 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_SHOP
# 868 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_4
	return

ChanguAirport_OrchardAvenue_EventScript_SellRelics_2:
# 846 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_0
	return

ChanguAirport_OrchardAvenue_EventScript_SellRelics_5:
# 853 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_2
	return

ChanguAirport_OrchardAvenue_EventScript_SellRelics_8:
# 862 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_2
	return


ChanguAirport_OrchardAvenue_EventScript_Boxes:
# 873 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PushServices
# 874 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Boxes_2
# 878 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_1
# 879 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 880 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 881 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Boxes_5
# 885 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8006, VAR_RESULT
# 886 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PickService
# 887 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Boxes_8
# 891 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_3, MSGBOX_YESNO
# 892 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Boxes_11
# 896 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_OpenBox
# 897 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	checkitemspace VAR_0x8004, VAR_0x8005
# 898 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Boxes_14
# 902 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_PayForBox
# 903 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_SHOP
# 904 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_4
# 905 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	giveitem VAR_0x8004, VAR_0x8005
# 906 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_5
	return

ChanguAirport_OrchardAvenue_EventScript_Boxes_2:
# 875 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_0
	return

ChanguAirport_OrchardAvenue_EventScript_Boxes_5:
# 882 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_2
	return

ChanguAirport_OrchardAvenue_EventScript_Boxes_8:
# 888 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OneService_Text_2
	return

ChanguAirport_OrchardAvenue_EventScript_Boxes_11:
# 893 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_2
	return

ChanguAirport_OrchardAvenue_EventScript_Boxes_14:
# 899 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_3
	return


ChanguAirport_OrchardAvenue_EventScript_Raffle:
# 911 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_DrawRaffle
# 912 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Raffle_2
# 916 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_TEMP_4, VAR_RESULT
# 917 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_1, MSGBOX_YESNO
# 918 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Raffle_5
# 922 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	checkitemspace VAR_0x8004, VAR_0x8005
# 923 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Raffle_8
# 927 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_4
# 928 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_PIN
# 929 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_TEMP_4
# 930 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 1, ChanguAirport_OrchardAvenue_EventScript_Raffle_12
# 932 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 2, ChanguAirport_OrchardAvenue_EventScript_Raffle_13
# 934 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 3, ChanguAirport_OrchardAvenue_EventScript_Raffle_14
# 936 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 4, ChanguAirport_OrchardAvenue_EventScript_Raffle_15
# 938 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case 5, ChanguAirport_OrchardAvenue_EventScript_Raffle_16
ChanguAirport_OrchardAvenue_EventScript_Raffle_10:
# 941 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_FinishRaffle
# 942 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	giveitem VAR_0x8004, VAR_0x8005
	return

ChanguAirport_OrchardAvenue_EventScript_Raffle_2:
# 913 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_0
	return

ChanguAirport_OrchardAvenue_EventScript_Raffle_5:
# 919 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_2
	return

ChanguAirport_OrchardAvenue_EventScript_Raffle_8:
# 924 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_3
	return

ChanguAirport_OrchardAvenue_EventScript_Raffle_12:
# 931 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_Raffle_10

ChanguAirport_OrchardAvenue_EventScript_Raffle_13:
# 933 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_6
	goto ChanguAirport_OrchardAvenue_EventScript_Raffle_10

ChanguAirport_OrchardAvenue_EventScript_Raffle_14:
# 935 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_Raffle_10

ChanguAirport_OrchardAvenue_EventScript_Raffle_15:
# 937 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_8
	goto ChanguAirport_OrchardAvenue_EventScript_Raffle_10

ChanguAirport_OrchardAvenue_EventScript_Raffle_16:
# 939 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_9
	goto ChanguAirport_OrchardAvenue_EventScript_Raffle_10


# 34 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_0:
# 34 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
	step_end

# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_1:
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	emote_exclamation_mark
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay_16
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay_16
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
	step_end

# 47 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_2:
# 47 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_right
# 47 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_right
# 47 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	face_left
	step_end

# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_3:
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_right
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	face_left
	step_end

# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_4:
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	face_right
	step_end

# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_5:
# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_right
# 59 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	face_left
	step_end

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_0:
# 39 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Ah! You'll be the one who beat Larry.\n"
	.string "He's talked of nothing else.\p"
	.string "Well, he's talked of lunch.\n"
	.string "But then, you!$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_1:
# 40 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Lee Commerce. Shops, mostly.\p"
	.string "If you've bought it, I've probably sold\n"
	.string "it.$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_2:
# 41 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I built all this from one market stall,\n"
	.string "and I can't run it for ever.\p"
	.string "I need a protégé.\n"
	.string "Someone who listens.$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_3:
# 43 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Eight empty units, and planes full of\n"
	.string "people with nothing to do but spend.\p"
	.string "How would you like to run it,\n"
	.string "{PLAYER}?$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_4:
# 45 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Ha! Never say yes to the first offer. I\n"
	.string "like you already.\p"
	.string "Have a look round, and come and find me\n"
	.string "if you change your mind.$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_5:
# 53 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Splendid! Come on, then.\p"
	.string "Let me show you what you've let\n"
	.string "yourself in for.$"

ChanguAirport_OrchardAvenue_EventScript_Lee_Text_0:
# 83 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Eight empty units, {PLAYER}, and the\n"
	.string "offer still stands.\p"
	.string "Will you run the place for me?$"

ChanguAirport_OrchardAvenue_EventScript_Lee_Text_1:
# 85 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "No rush. They've been empty this long.$"

ChanguAirport_OrchardAvenue_EventScript_Lee_Text_2:
# 89 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Splendid! I knew you'd come round.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_0:
# 97 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Two units are ready to go, and I'll pay\n"
	.string "for the fitting out.\p"
	.string "The rest will follow as word gets round.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_1:
# 98 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "So! What shall we open first?$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_2:
# 101 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A fine start. And what about next door?$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_3:
# 104 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Two the same, with only two open? Let's\n"
	.string "give people a choice.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_4:
# 108 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Then we're in business! Mind the\n"
	.string "shutters.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_5:
# 128 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Orchard Avenue is open for business!$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_6:
# 132 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Just look at that! And here come the\n"
	.string "first customers.\p"
	.string "The secret to shops is listening.\p"
	.string "People will always tell you what they\n"
	.string "want, and what they don't.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_7:
# 133 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I'll be down by the entrance if you need\n"
	.string "me. It's all yours, {PLAYER}!$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_0:
# 142 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Which shop would you like?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_1:
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Raffle$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_2:
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Beauty Salon$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_3:
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Dojo$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_4:
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Market$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_5:
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Florist$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_6:
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Antiques$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_7:
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Café$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_8:
# 149 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The Raffle? One free draw a day. Nobody\n"
	.string "walks past a free draw. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_9:
# 151 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Beauty Salon? Pokémon go in scruffy\n"
	.string "and come out adoring you. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_10:
# 153 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Dojo? Proper training, in the time it\n"
	.string "takes to board a plane. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_11:
# 155 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Market? Potions, Repels, the sensible\n"
	.string "things. Never out of fashion. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_12:
# 157 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Florist? Fresh Berries, picked this\n"
	.string "morning. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_13:
# 159 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Antiques? Dusty old boxes, and nobody\n"
	.string "knows what's inside. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_14:
# 161 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Café? Hungry Pokémon, happy Trainers.\n"
	.string "Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_0:
# 174 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Level 10, {PLAYER}! The airport's\n"
	.string "noticed, too.\p"
	.string "They're sending us more flights.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_1:
# 175 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "And here's a secret. I used to be a\n"
	.string "Nurse's assistant.\p"
	.string "If your Pokémon need a rest, just ask.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_2:
# 176 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "It's about time this place had a name of\n"
	.string "your own, as well.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_3:
# 178 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Level 15! Word's got round the Gyms.\p"
	.string "Don't be surprised if a Leader or two\n"
	.string "drops in.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_4:
# 180 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Level 25! I know someone who'd love to\n"
	.string "run a Nursery here.\p"
	.string "She only works for Champions, mind you.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_5:
# 182 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Level 30! The shopkeepers have had a\n"
	.string "word with me.\p"
	.string "From now on, it's ten per cent off for\n"
	.string "the boss. That's you!$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_6:
# 184 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{PLAYER}. Come here a moment.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_7:
# 185 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "When I had that market stall, I kept\n"
	.string "back one thing I'd never sell.\p"
	.string "I think you've earned it.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_8:
# 187 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The avenue's really coming along,\n"
	.string "{PLAYER}!\p"
	.string "Here, a little something from me.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_9:
# 191 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I'll hold on to it for you. Come back\n"
	.string "when your Bag's lighter.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_10:
# 196 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "There's a bonus as well. I've put\n"
	.string "¥{STR_VAR_1} in with your takings.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_11:
# 200 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I said I was looking for a protégé. I was\n"
	.string "wrong.\p"
	.string "I was looking for someone better than\n"
	.string "me.$"

ChanguAirport_OrchardAvenue_EventScript_LeeRewards_Text_12:
# 201 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Orchard Avenue's yours now, for good.\p"
	.string "I'll stay on to count the money, if\n"
	.string "you'll have me!$"

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_Text_0:
# 211 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "What can I do for you, {PLAYER}?$"

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_Text_1:
# 223 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Of course! Sit them down here a moment.$"

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_Text_2:
# 230 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "There we are. Good as new!$"

ChanguAirport_OrchardAvenue_EventScript_LeeMenu_Text_3:
# 237 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Keep listening to those customers!$"

ChanguAirport_OrchardAvenue_EventScript_Takings_Text_0:
# 245 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "You can't carry any more money! I'll look\n"
	.string "after it until you can.$"

ChanguAirport_OrchardAvenue_EventScript_Takings_Text_1:
# 247 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Nothing in the till yet. The shops\n"
	.string "settle up at midnight.$"

ChanguAirport_OrchardAvenue_EventScript_Takings_Text_2:
# 252 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Here are your takings.\p"
	.string "{PLAYER} received ¥{STR_VAR_1}!$"

ChanguAirport_OrchardAvenue_EventScript_Takings_Text_3:
# 254 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "That's all you can carry. I'll look after\n"
	.string "the rest.$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_0:
# 263 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The avenue's at level {STR_VAR_1}.\n"
	.string "You can't do better than that!$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_1:
# 265 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The avenue's at level {STR_VAR_1}.\p"
	.string "Popularity until the next level:\n"
	.string "{STR_VAR_2}.$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_2:
# 268 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "You've had a word with plenty of people\n"
	.string "today.\p"
	.string "Give the gossip until tomorrow to get\n"
	.string "round.$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_3:
# 272 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "It's half price everywhere! Days left:\n"
	.string "{STR_VAR_1}.$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_4:
# 276 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "As for what people want this week, I\n"
	.string "haven't heard a thing.\p"
	.string "Have you read the arrivals board?$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_5:
# 283 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "What people want this week:\n"
	.string "{STR_VAR_1}.$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_6:
# 286 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "What people want this week:\n"
	.string "{STR_VAR_2}.$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_7:
# 289 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "What people want this week:\n"
	.string "{STR_VAR_1} and {STR_VAR_2}.$"

ChanguAirport_OrchardAvenue_EventScript_Word_Text_8:
# 292 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "And what nobody's bothered about:\n"
	.string "{STR_VAR_3}.$"

ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_0:
# 299 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The sign outside says this:\p"
	.string "{STR_VAR_1}\n"
	.string "{STR_VAR_2}$"

ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_1:
# 300 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Would you like to change the name?$"

ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_2:
# 307 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_1}! Now that's a name with\n"
	.string "some weight to it.$"

ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_3:
# 309 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "And how should the shopkeepers greet\n"
	.string "people?$"

ChanguAirport_OrchardAvenue_EventScript_NameAndGreeting_Text_4:
# 315 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I'll pass that on.$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_0:
# 323 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Which shop would you like to talk\n"
	.string "about?$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_1:
# 338 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}? It's at the top\n"
	.string "rank!$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_2:
# 340 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}?\p"
	.string "Happy customers until its next rank:\n"
	.string "{STR_VAR_3}.$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_3:
# 345 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Prices are normal, and it's making\n"
	.string "¥{STR_VAR_2} a day.$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_4:
# 347 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Prices are low, and it's making\n"
	.string "¥{STR_VAR_2} a day.$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_5:
# 349 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Prices are high, and it's making\n"
	.string "¥{STR_VAR_2} a day.$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_6:
# 351 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "What shall we do with it?$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_7:
# 353 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Set prices$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_8:
# 353 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Change shop$"

ChanguAirport_OrchardAvenue_EventScript_Shops_Text_9:
# 353 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Leave it alone$"

ChanguAirport_OrchardAvenue_EventScript_Prices_Text_0:
# 366 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "You've already changed those prices\n"
	.string "today. Give people a chance to notice!$"

ChanguAirport_OrchardAvenue_EventScript_Prices_Text_1:
# 369 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Low prices please people. High prices\n"
	.string "please the bank. What'll it be?$"

ChanguAirport_OrchardAvenue_EventScript_Prices_Text_2:
# 372 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Normal prices$"

ChanguAirport_OrchardAvenue_EventScript_Prices_Text_3:
# 372 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Low prices$"

ChanguAirport_OrchardAvenue_EventScript_Prices_Text_4:
# 372 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "High prices$"

ChanguAirport_OrchardAvenue_EventScript_Prices_Text_5:
# 372 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Never mind$"

ChanguAirport_OrchardAvenue_EventScript_Prices_Text_6:
# 378 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Done! The {STR_VAR_1} should make\n"
	.string "¥{STR_VAR_2} a day like that.$"

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_0:
# 383 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Change it for a different shop?\p"
	.string "That'll be ¥10,000, and the new one\n"
	.string "keeps half the rank.$"

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_1:
# 389 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Ah. You'll need ¥10,000 for the builders,\n"
	.string "I'm afraid.$"

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_2:
# 392 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "What would you like there instead?$"

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_3:
# 401 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Out with the old, and in with the\n"
	.string "{STR_VAR_1}? There's no going back!$"

ChanguAirport_OrchardAvenue_EventScript_ChangeShop_Text_4:
# 413 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "There! You'd never know it had been\n"
	.string "anything else.$"

ChanguAirport_OrchardAvenue_EventScript_OpenAnother_Text_0:
# 418 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "There's a unit free! The fitting out\n"
	.string "comes to ¥5,000. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_OpenAnother_Text_1:
# 424 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Ah. You'll need ¥5,000 for the builders,\n"
	.string "I'm afraid.$"

ChanguAirport_OrchardAvenue_EventScript_OpenAnother_Text_2:
# 427 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "What shall we open?$"

ChanguAirport_OrchardAvenue_EventScript_OpenAnother_Text_3:
# 442 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}'s\n"
	.string "open for business!$"

ChanguAirport_OrchardAvenue_EventScript_NewFlight_Text_0:
# 464 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The next flight has landed!$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_0:
# 503 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Thanks for stopping to chat! I'd better\n"
	.string "keep an eye on the time.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_1:
# 512 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}! Everyone on our\n"
	.string "flight was talking about it.\p"
	.string "I'm so glad I went.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_2:
# 514 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I could spend all day in the\n"
	.string "{STR_VAR_1}. Don't change a thing!$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_3:
# 518 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1} isn't cheap, is it?\n"
	.string "Worth every bit, though!$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_4:
# 520 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "They know what they've got at the\n"
	.string "{STR_VAR_1}.\p"
	.string "I paid up, and I'd do it again.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_5:
# 524 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Have you seen the prices at the\n"
	.string "{STR_VAR_1}? I'm going round again!$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_6:
# 526 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}'s a bargain! I'll\n"
	.string "have to buy another suitcase.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_7:
# 530 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I had a nice look round the\n"
	.string "{STR_VAR_1}.\p"
	.string "What everybody back home wants is a\n"
	.string "good {STR_VAR_2}, though.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_8:
# 532 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}? Yes, very\n"
	.string "pleasant.\p"
	.string "My friends won't stop talking about\n"
	.string "finding a good {STR_VAR_2}.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_9:
# 536 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}? At those prices?\n"
	.string "I'm only passing through!$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_10:
# 538 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I had a look in the {STR_VAR_1}. Then\n"
	.string "I had a look at the price, and left.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_11:
# 542 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "There wasn't a soul in the\n"
	.string "{STR_VAR_1}.\p"
	.string "Nobody's after that sort of thing at\n"
	.string "the moment.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_12:
# 544 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}? It's not really my\n"
	.string "thing.\p"
	.string "I might have gone in if it were cheaper.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_13:
# 548 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "There's hardly anything on the shelves\n"
	.string "at the {STR_VAR_1}.\p"
	.string "An avenue like this deserves better!$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_14:
# 550 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1} could do with a few\n"
	.string "more customers.\p"
	.string "Then it might have a bit more to offer.$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_15:
# 554 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I went past one {STR_VAR_1}, and\n"
	.string "then there was another.\p"
	.string "Did I walk in a circle?$"

ChanguAirport_OrchardAvenue_EventScript_Shopper_Text_16:
# 556 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "More than one {STR_VAR_1}? Here?\p"
	.string "I'd have liked something different.$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_0:
# 568 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I'm feeling lucky today! Is there\n"
	.string "anywhere here I could win something?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_1:
# 570 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I never win a thing. But this time, I can\n"
	.string "feel it! Where do I get a ticket?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_2:
# 574 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Twelve hours in the hold, and just look\n"
	.string "at my Pokémon's fur!\p"
	.string "Who can sort that out?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_3:
# 576 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "We're in a contest tomorrow. Does\n"
	.string "anyone here do a wash and brush-up?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_4:
# 580 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I lost to a six-year-old last week.\n"
	.string "Where can we go to toughen up?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_5:
# 582 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Is there anywhere my Pokémon can get\n"
	.string "some proper training before our flight?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_6:
# 586 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I've run clean out of Potions. Where\n"
	.string "would I get some more?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_7:
# 588 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "There's a long, dark cave waiting for me,\n"
	.string "and I haven't got a single Repel!$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_8:
# 592 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I've a little garden at home. Does\n"
	.string "anybody here sell Berries?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_9:
# 594 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I want to brighten up my kitchen. Where\n"
	.string "can I find some nice fresh Berries?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_10:
# 598 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I collect old things. The dustier, the\n"
	.string "better! Where should I look?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_11:
# 600 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Somebody told me you can buy a box here\n"
	.string "with a real fossil in it!$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_12:
# 604 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Twelve hours of plane food! Where can\n"
	.string "we sit down to a proper meal?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_13:
# 606 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I can't think straight until I've had a\n"
	.string "kopi. Which way?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_14:
# 610 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I've been given an Egg, and I haven't a\n"
	.string "clue how to hatch it.\p"
	.string "Can anyone here help?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_15:
# 612 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "It was freezing on that plane. Where\n"
	.string "can I get my Egg warmed up?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_16:
# 617 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Where will you send them?$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_17:
# 626 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}? Perfect! That's\n"
	.string "just what I'm after.$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_18:
# 628 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1}? Hmm. That's not\n"
	.string "really it, but it's kind of you to try.$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_19:
# 630 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "You haven't? That's a pity. You'd do well\n"
	.string "with one, you know.$"

ChanguAirport_OrchardAvenue_EventScript_ShopperWants_Text_20:
# 632 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "You haven't? That's funny. I'm sure I\n"
	.string "walked past one...$"

ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_0:
# 641 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Hana: {PLAYER}! I only came in to get\n"
	.string "out of the sun.\p"
	.string "Now I've got three bags.$"

ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_1:
# 643 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Meru: So this is what you've been up to!\n"
	.string "Hard work suits you, {PLAYER}.$"

ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_2:
# 645 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Maria: Hello, dear! I've told everyone in\n"
	.string "Bura City to come and see this place.$"

ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_3:
# 647 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Tork: Not much of a one for shops, me.\p"
	.string "But I've been here two hours. Make of\n"
	.string "that what you will.$"

ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_4:
# 649 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Mo: {PLAYER}! Champion battler, and\n"
	.string "now this? Save some for the rest of us!$"

ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_5:
# 651 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Marina: I missed my flight, and do you\n"
	.string "know, I don't mind a bit.\p"
	.string "Lovely place, {PLAYER}.$"

ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_6:
# 653 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Larry: Oh. {PLAYER}. Lee said I should\n"
	.string "look in. I was going to lunch anyway.$"

ChanguAirport_OrchardAvenue_EventScript_GymLeader_Text_7:
# 655 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Frea: I came all the way from Inka City\n"
	.string "for this.\p"
	.string "Yes, {PLAYER}, it was worth it!$"

ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_0:
# 667 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The {STR_VAR_1} is\n"
	.string "now rank {STR_VAR_3}!$"

ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_1:
# 673 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Every shop on the avenue is at the top\n"
	.string "rank!\p"
	.string "It's half price everywhere for seven\n"
	.string "days!$"

ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_2:
# 679 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_1}\n"
	.string "is now level {STR_VAR_2}!$"

ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_3:
# 684 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "There's room for another shop. Lee\n"
	.string "Commerce can open one.$"

ChanguAirport_OrchardAvenue_EventScript_AfterChat_Text_4:
# 687 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Lee Commerce has something for you.$"

ChanguAirport_OrchardAvenue_EventScript_Arrivals_Text_0:
# 697 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "ARRIVALS\n"
	.string "This week: {STR_VAR_3}\p"
	.string "Visitors from there like these best:\n"
	.string "{STR_VAR_1} and {STR_VAR_2}.$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_0:
# 712 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "It's one free draw a day, and somebody\n"
	.string "has to win!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_1:
# 715 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Who are we making beautiful today?$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_2:
# 717 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Come back soon, darling!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_3:
# 719 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Are you here to train?$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_4:
# 721 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Train a Pokémon$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_5:
# 721 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Buy Exp. Candies$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_6:
# 721 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Cancel$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_7:
# 728 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Train hard, and eat your greens!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_8:
# 730 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "What do you need?$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_9:
# 732 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Mind how you go!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_10:
# 734 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Everything was picked this morning,\n"
	.string "dear.$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_11:
# 736 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Don't forget to water them!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_12:
# 738 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Buying or selling?$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_13:
# 740 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Buy a box$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_14:
# 740 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Sell relics$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_15:
# 743 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Pay for the box, and whatever's inside\n"
	.string "is yours. No peeking!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_16:
# 749 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Are you eating in?$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_17:
# 751 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Feed a Pokémon$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_18:
# 751 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Buy food to go$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_19:
# 758 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "See you at the next meal!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_20:
# 760 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_2}\p"
	.string "Shh! Not so loud. Have you brought me an\n"
	.string "Egg?$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_21:
# 762 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Keep it wrapped up, now.$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_0:
# 790 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "That's everything I can do today. Come\n"
	.string "and see me tomorrow!$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_1:
# 793 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "What would you like?$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_2:
# 802 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "That's ¥{STR_VAR_2}. I'm afraid you\n"
	.string "haven't got enough.$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_3:
# 805 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_1}?\n"
	.string "That'll be ¥{STR_VAR_2}.$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_4:
# 810 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "And who's it for?$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_5:
# 823 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_3} feels like a new\n"
	.string "Pokémon!$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_6:
# 825 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_3} worked up quite a\n"
	.string "sweat. Well done!$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_7:
# 827 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_3} licked the plate clean!$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_8:
# 829 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The Egg's nice and warm now. I think\n"
	.string "something moved in there!$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_9:
# 832 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "That wouldn't do anything for\n"
	.string "{STR_VAR_3}.\p"
	.string "I can't take your money for nothing.$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_10:
# 834 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "That's an Egg! Bring it back when it's\n"
	.string "hatched.$"

ChanguAirport_OrchardAvenue_EventScript_OneService_Text_11:
# 836 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_3}'s a little old for this. I\n"
	.string "only look after Eggs.$"

ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_0:
# 846 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Relics? You haven't got any on you.\n"
	.string "Come back when you do.$"

ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_1:
# 849 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Ooh, something old! Which one?$"

ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_2:
# 853 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Suit yourself. Old things keep.$"

ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_3:
# 860 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "{STR_VAR_1}?\n"
	.string "I'll give you ¥{STR_VAR_2} for it.$"

ChanguAirport_OrchardAvenue_EventScript_SellRelics_Text_4:
# 868 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Pleasure doing business! It'll look\n"
	.string "lovely in the window.$"

ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_0:
# 875 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "You've had every box I've got! There'll\n"
	.string "be more tomorrow.$"

ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_1:
# 878 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Which one's calling to you?$"

ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_2:
# 882 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "They've waited this long. They'll wait\n"
	.string "for you.$"

ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_3:
# 899 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Your Bag's too full! Make some room\n"
	.string "first, and I'll keep it here for you.$"

ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_4:
# 904 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Let's see what we've got...$"

ChanguAirport_OrchardAvenue_EventScript_Boxes_Text_5:
# 906 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Well, well! They don't make them like\n"
	.string "that any more.$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_0:
# 913 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "You've had today's draw! Try your luck\n"
	.string "again tomorrow.$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_1:
# 917 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Would you like to draw a ticket?$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_2:
# 919 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "It'll still be free when you change your\n"
	.string "mind!$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_3:
# 924 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Hold on! Your Bag's full. Where would you\n"
	.string "put your prize?$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_4:
# 927 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Round and round it goes...$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_5:
# 931 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "It's... FIRST PRIZE! I don't believe it!$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_6:
# 933 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Second prize! Oh, well drawn!$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_7:
# 935 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Third prize! That's a good one.$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_8:
# 937 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Fourth prize! Not bad at all.$"

ChanguAirport_OrchardAvenue_EventScript_Raffle_Text_9:
# 939 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Fifth prize! Better luck tomorrow.$"
