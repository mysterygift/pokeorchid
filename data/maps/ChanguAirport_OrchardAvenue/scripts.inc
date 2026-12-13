ChanguAirport_OrchardAvenue_MapScripts::
# 6 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 15 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_LOAD
# 18 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_SetUpOwners
# 8 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetState
# 9 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, ORCHARD_STATE_NEW
	goto_if_eq ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 10 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_1, 1
# 11 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setobjectxyperm LOCALID_ORCHARD_LEE, 17, 6
# 12 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setobjectmovementtype LOCALID_ORCHARD_LEE, MOVEMENT_TYPE_FACE_DOWN
	return

ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_LOAD:
# 16 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_DrawShops
	return

ChanguAirport_OrchardAvenue_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 19 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, ChanguAirport_OrchardAvenue_EventScript_MeetLee
	.2byte 0


ChanguAirport_OrchardAvenue_EventScript_MeetLee::
# 27 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lockall
# 28 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_TEMP_1, 0
# 29 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_0
# 30 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement LOCALID_PLAYER
# 31 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_PIN
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_ORCHARD_LEE, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_1
# 33 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement LOCALID_ORCHARD_LEE
# 34 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_0
# 35 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_1
# 36 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_2
# 37 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_MeetLee
# 38 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_3, MSGBOX_YESNO
# 39 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_MeetLee_2
# 48 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_5
# 49 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_ORCHARD_LEE, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_3
# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_4
# 52 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement 0
# 53 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_ORCHARD_LEE, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_5
# 55 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement LOCALID_ORCHARD_LEE
# 56 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_LeeStaysHere
# 57 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	releaseall
	end

ChanguAirport_OrchardAvenue_EventScript_MeetLee_2:
# 40 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_4
# 41 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 42 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	applymovement LOCALID_ORCHARD_LEE, ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_2
# 43 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmovement LOCALID_ORCHARD_LEE
# 44 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_LeeStaysHere
# 45 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	releaseall
	end


ChanguAirport_OrchardAvenue_EventScript_LeeStaysHere:
# 63 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyobjectxytoperm LOCALID_ORCHARD_LEE
# 64 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setobjectmovementtype LOCALID_ORCHARD_LEE, MOVEMENT_TYPE_FACE_LEFT
	return


ChanguAirport_OrchardAvenue_EventScript_Lee::
# 69 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lock
# 70 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	faceplayer
# 71 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetState
# 72 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, ORCHARD_STATE_OPEN
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Lee_2
# 77 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Lee_Text_1, MSGBOX_YESNO
# 78 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_Lee_5
# 83 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Lee_Text_3
# 84 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops
# 85 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end

ChanguAirport_OrchardAvenue_EventScript_Lee_2:
# 73 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Lee_Text_0
# 74 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end

ChanguAirport_OrchardAvenue_EventScript_Lee_5:
# 79 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Lee_Text_2
# 80 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end


ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops:
# 91 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_0
# 92 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_1
# 93 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_PickShop
# 94 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 95 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_2
# 96 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_PickShop
ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_2:
# 97 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_0x8004, VAR_0x8006
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_3
# 101 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8007, VAR_0x8004
# 102 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_4
# 103 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
# 104 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreen FADE_TO_BLACK
# 105 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_AcceptOffer
# 106 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8006
# 107 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_OpenShop
# 108 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject VAR_0x8005
# 109 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8007
# 110 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_OpenShop
# 111 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addobject VAR_0x8005
# 112 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_DrawShops
# 113 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	special DrawWholeMapView
# 114 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_TRUCK_DOOR
# 115 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay 48
# 116 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playse SE_TRUCK_DOOR
# 117 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay 48
# 118 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 119 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 120 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_5
# 121 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitfanfare
# 122 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 123 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitbuttonpress
# 124 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_6
# 125 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_7
# 126 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	closemessage
	return

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_3:
# 98 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_3
# 99 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	call ChanguAirport_OrchardAvenue_EventScript_PickShop
	goto ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_2


ChanguAirport_OrchardAvenue_EventScript_PickShop:
# 132 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	setvar VAR_RESULT, NO
ChanguAirport_OrchardAvenue_EventScript_PickShop_2:
# 133 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChanguAirport_OrchardAvenue_EventScript_PickShop_3
	return

ChanguAirport_OrchardAvenue_EventScript_PickShop_3:
# 134 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	message ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_0
# 135 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	waitmessage
# 136 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	dynmultichoice 0, 0, TRUE, 5, 0, DYN_MULTICHOICE_CB_NONE, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_1, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_2, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_3, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_4, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_5, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_6, ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_7
# 137 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 138 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	addvar VAR_0x8004, ORCHARD_SHOP_RAFFLE
# 139 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_0x8004
# 140 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_RAFFLE, ChanguAirport_OrchardAvenue_EventScript_PickShop_6
# 142 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_SALON, ChanguAirport_OrchardAvenue_EventScript_PickShop_7
# 144 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_DOJO, ChanguAirport_OrchardAvenue_EventScript_PickShop_8
# 146 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_MARKET, ChanguAirport_OrchardAvenue_EventScript_PickShop_9
# 148 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_FLORIST, ChanguAirport_OrchardAvenue_EventScript_PickShop_10
# 150 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_ANTIQUES, ChanguAirport_OrchardAvenue_EventScript_PickShop_11
# 152 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_CAFE, ChanguAirport_OrchardAvenue_EventScript_PickShop_12
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_6:
# 141 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_8, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_7:
# 143 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_9, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_8:
# 145 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_10, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_9:
# 147 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_11, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_10:
# 149 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_12, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_11:
# 151 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_13, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2

ChanguAirport_OrchardAvenue_EventScript_PickShop_12:
# 153 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_14, MSGBOX_YESNO
	goto ChanguAirport_OrchardAvenue_EventScript_PickShop_2


ChanguAirport_OrchardAvenue_EventScript_Owner::
# 163 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	lock
# 164 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	faceplayer
# 165 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	callnative OrchardAvenue_GetTalkedToShop
# 166 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	switch VAR_RESULT
# 167 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_RAFFLE, ChanguAirport_OrchardAvenue_EventScript_Owner_3
# 169 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_SALON, ChanguAirport_OrchardAvenue_EventScript_Owner_4
# 171 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_DOJO, ChanguAirport_OrchardAvenue_EventScript_Owner_5
# 173 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_MARKET, ChanguAirport_OrchardAvenue_EventScript_Owner_6
# 175 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_FLORIST, ChanguAirport_OrchardAvenue_EventScript_Owner_7
# 177 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_ANTIQUES, ChanguAirport_OrchardAvenue_EventScript_Owner_8
# 179 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_CAFE, ChanguAirport_OrchardAvenue_EventScript_Owner_9
# 181 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	case ORCHARD_SHOP_NURSERY, ChanguAirport_OrchardAvenue_EventScript_Owner_10
ChanguAirport_OrchardAvenue_EventScript_Owner_1:
# 184 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	release
	end

ChanguAirport_OrchardAvenue_EventScript_Owner_3:
# 168 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_0
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_4:
# 170 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_1
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_5:
# 172 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_2
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_6:
# 174 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_3
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_7:
# 176 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_4
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_8:
# 178 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_5
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_9:
# 180 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_6
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1

ChanguAirport_OrchardAvenue_EventScript_Owner_10:
# 182 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	msgbox ChanguAirport_OrchardAvenue_EventScript_Owner_Text_7
	goto ChanguAirport_OrchardAvenue_EventScript_Owner_1


# 29 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_0:
# 29 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
	step_end

# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_1:
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	emote_exclamation_mark
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay_16
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	delay_16
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 32 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
	step_end

# 42 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_2:
# 42 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_right
# 42 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_right
# 42 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	face_left
	step_end

# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_3:
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_right
# 50 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	face_left
	step_end

# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_4:
# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_up
# 51 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	face_right
	step_end

# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
ChanguAirport_OrchardAvenue_EventScript_MeetLee_Movement_5:
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_down
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	walk_right
# 54 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	face_left
	step_end

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_0:
# 34 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Ah! You'll be the one who beat Larry.\n"
	.string "He's talked of nothing else.\p"
	.string "Well, he's talked of lunch.\n"
	.string "But then, you!$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_1:
# 35 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Lee Commerce. Shops, mostly.\p"
	.string "If you've bought it, I've probably sold\n"
	.string "it.$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_2:
# 36 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I built all this from one market stall,\n"
	.string "and I can't run it for ever.\p"
	.string "I need a protégé.\n"
	.string "Someone who listens.$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_3:
# 38 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Eight empty units, and planes full of\n"
	.string "people with nothing to do but spend.\p"
	.string "How would you like to run it,\n"
	.string "{PLAYER}?$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_4:
# 40 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Ha! Never say yes to the first offer. I\n"
	.string "like you already.\p"
	.string "Have a look round, and come and find me\n"
	.string "if you change your mind.$"

ChanguAirport_OrchardAvenue_EventScript_MeetLee_Text_5:
# 48 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Splendid! Come on, then.\p"
	.string "Let me show you what you've let\n"
	.string "yourself in for.$"

ChanguAirport_OrchardAvenue_EventScript_Lee_Text_0:
# 73 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Your shopkeepers are still unpacking.\n"
	.string "Give them a little while.\p"
	.string "Then the customers will find us. They\n"
	.string "always do.$"

ChanguAirport_OrchardAvenue_EventScript_Lee_Text_1:
# 77 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Eight empty units, {PLAYER}, and the\n"
	.string "offer still stands. Will you run the\l"
	.string "place for me?$"

ChanguAirport_OrchardAvenue_EventScript_Lee_Text_2:
# 79 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "No rush. They've been empty this long.$"

ChanguAirport_OrchardAvenue_EventScript_Lee_Text_3:
# 83 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Splendid! I knew you'd come round.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_0:
# 91 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Two units are ready to go, and I'll pay\n"
	.string "for the fitting out.\p"
	.string "The rest will follow as word gets round.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_1:
# 92 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "So! What shall we open first?$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_2:
# 95 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A fine start. And what about next door?$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_3:
# 98 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Two the same, with only two open? Let's\n"
	.string "give people a choice.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_4:
# 102 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Then we're in business! Mind the\n"
	.string "shutters.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_5:
# 120 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Orchard Avenue is open for business!$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_6:
# 124 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Just look at that! Now, the secret to\n"
	.string "shops is listening.\p"
	.string "People will always tell you what they\n"
	.string "want, and what they don't.$"

ChanguAirport_OrchardAvenue_EventScript_OpenFirstShops_Text_7:
# 125 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I'll be down by the entrance if you need\n"
	.string "me. It's all yours, {PLAYER}!$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_0:
# 134 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Which shop would you like?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_1:
# 136 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Raffle$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_2:
# 136 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Beauty Salon$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_3:
# 136 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Dojo$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_4:
# 136 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Market$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_5:
# 136 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Florist$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_6:
# 136 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Antiques$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_7:
# 136 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Café$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_8:
# 141 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The Raffle? One free draw a day. Nobody\n"
	.string "walks past a free draw. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_9:
# 143 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Beauty Salon? Pokémon go in scruffy\n"
	.string "and come out adoring you. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_10:
# 145 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Dojo? Proper training, in the time it\n"
	.string "takes to board a plane. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_11:
# 147 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Market? Potions, Repels, the sensible\n"
	.string "things. Never out of fashion. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_12:
# 149 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Florist? Berries, and the mulch to\n"
	.string "grow your own. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_13:
# 151 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Antiques? Dusty old boxes, and nobody\n"
	.string "knows what's inside. Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_PickShop_Text_14:
# 153 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "A Café? Hungry Pokémon, happy Trainers.\n"
	.string "Shall we?$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_0:
# 168 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "I've got the tickets and I've got the\n"
	.string "drum. I'm just waiting on the prizes!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_1:
# 170 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The chairs haven't arrived yet, darling.\n"
	.string "Come back when I can do your Pokémon\l"
	.string "justice.$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_2:
# 172 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "First lesson: patience! The mats are\n"
	.string "still on a plane somewhere.$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_3:
# 174 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Still unpacking! There's a crate of\n"
	.string "Potions here somewhere. I can hear it\l"
	.string "clinking.$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_4:
# 176 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The Berries are still ripening. You can't\n"
	.string "rush a Berry, dear.$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_5:
# 178 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "These boxes have stayed shut for a\n"
	.string "thousand years. They'll keep for\l"
	.string "another day or two.$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_6:
# 180 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "The kettle's on, but the kitchen isn't.\n"
	.string "We'll be open before you know it!$"

ChanguAirport_OrchardAvenue_EventScript_Owner_Text_7:
# 182 "data/maps/ChanguAirport_OrchardAvenue/scripts.pory"
	.string "Shh! I'm getting the nests warm. We'll\n"
	.string "open soon.$"
