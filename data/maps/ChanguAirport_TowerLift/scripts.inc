ChanguAirport_TowerLift_MapScripts::
	.byte 0


ChanguAirport_TowerLift_EventScript_Buttons::
# 11 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	lockall
# 12 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	specialvar VAR_0x8005, GetDynamicWarpId
# 13 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	compare VAR_0x8005, 2
	goto_if_eq ChanguAirport_TowerLift_EventScript_Buttons_2
# 15 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	compare VAR_0x8005, 4
	goto_if_eq ChanguAirport_TowerLift_EventScript_Buttons_3
# 18 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	subvar VAR_0x8005, 14 - DEPT_STORE_FLOORNUM_2F
ChanguAirport_TowerLift_EventScript_Buttons_1:
# 20 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	special ShowDeptStoreElevatorFloorSelect
# 21 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	message ChanguAirport_TowerLift_EventScript_Buttons_Text_0
# 22 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	waitmessage
# 24 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setvar VAR_TEMP_1, DEPT_STORE_FLOORNUM_9F
# 25 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	subvar VAR_TEMP_1, VAR_0x8005
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, VAR_TEMP_1, DYN_MULTICHOICE_CB_NONE, ChanguAirport_TowerLift_EventScript_Buttons_Text_1, ChanguAirport_TowerLift_EventScript_Buttons_Text_2, ChanguAirport_TowerLift_EventScript_Buttons_Text_3, ChanguAirport_TowerLift_EventScript_Buttons_Text_4, ChanguAirport_TowerLift_EventScript_Buttons_Text_5, ChanguAirport_TowerLift_EventScript_Buttons_Text_6, ChanguAirport_TowerLift_EventScript_Buttons_Text_7, ChanguAirport_TowerLift_EventScript_Buttons_Text_8, ChanguAirport_TowerLift_EventScript_Buttons_Text_9, ChanguAirport_TowerLift_EventScript_Buttons_Text_10
# 27 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	special CloseDeptStoreElevatorWindow
# 28 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	closemessage
# 29 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	compare VAR_RESULT, 8
	goto_if_gt ChanguAirport_TowerLift_EventScript_Buttons_8
# 29 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	compare VAR_RESULT, VAR_TEMP_1
	goto_if_eq ChanguAirport_TowerLift_EventScript_Buttons_8
# 33 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setvar VAR_0x8006, DEPT_STORE_FLOORNUM_9F
# 34 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	subvar VAR_0x8006, VAR_RESULT
# 35 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	switch VAR_RESULT
# 36 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 0, ChanguAirport_TowerLift_EventScript_Buttons_14
# 38 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 1, ChanguAirport_TowerLift_EventScript_Buttons_15
# 40 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 2, ChanguAirport_TowerLift_EventScript_Buttons_16
# 42 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 3, ChanguAirport_TowerLift_EventScript_Buttons_17
# 44 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 4, ChanguAirport_TowerLift_EventScript_Buttons_18
# 46 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 5, ChanguAirport_TowerLift_EventScript_Buttons_19
# 48 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 6, ChanguAirport_TowerLift_EventScript_Buttons_20
# 50 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 7, ChanguAirport_TowerLift_EventScript_Buttons_21
# 52 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 8, ChanguAirport_TowerLift_EventScript_Buttons_22
ChanguAirport_TowerLift_EventScript_Buttons_12:
# 55 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	waitse
# 56 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	special MoveElevator
# 57 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	releaseall
	return

ChanguAirport_TowerLift_EventScript_Buttons_2:
# 14 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setvar VAR_0x8005, DEPT_STORE_FLOORNUM_1F
	goto ChanguAirport_TowerLift_EventScript_Buttons_1

ChanguAirport_TowerLift_EventScript_Buttons_3:
# 16 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setvar VAR_0x8005, DEPT_STORE_FLOORNUM_9F
	goto ChanguAirport_TowerLift_EventScript_Buttons_1

ChanguAirport_TowerLift_EventScript_Buttons_8:
# 30 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	releaseall
	end

ChanguAirport_TowerLift_EventScript_Buttons_14:
# 37 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER, 4
	goto ChanguAirport_TowerLift_EventScript_Buttons_12

ChanguAirport_TowerLift_EventScript_Buttons_15:
# 39 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER_FLOORS, 14 + 6
	goto ChanguAirport_TowerLift_EventScript_Buttons_12

ChanguAirport_TowerLift_EventScript_Buttons_16:
# 41 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER_FLOORS, 14 + 5
	goto ChanguAirport_TowerLift_EventScript_Buttons_12

ChanguAirport_TowerLift_EventScript_Buttons_17:
# 43 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER_FLOORS, 14 + 4
	goto ChanguAirport_TowerLift_EventScript_Buttons_12

ChanguAirport_TowerLift_EventScript_Buttons_18:
# 45 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER_FLOORS, 14 + 3
	goto ChanguAirport_TowerLift_EventScript_Buttons_12

ChanguAirport_TowerLift_EventScript_Buttons_19:
# 47 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER_FLOORS, 14 + 2
	goto ChanguAirport_TowerLift_EventScript_Buttons_12

ChanguAirport_TowerLift_EventScript_Buttons_20:
# 49 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER_FLOORS, 14 + 1
	goto ChanguAirport_TowerLift_EventScript_Buttons_12

ChanguAirport_TowerLift_EventScript_Buttons_21:
# 51 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER_FLOORS, 14
	goto ChanguAirport_TowerLift_EventScript_Buttons_12

ChanguAirport_TowerLift_EventScript_Buttons_22:
# 53 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER, 2
	goto ChanguAirport_TowerLift_EventScript_Buttons_12


ChanguAirport_TowerLift_EventScript_Buttons_Text_0:
# 21 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "Which floor?$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_1:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "9F  Control Room$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_2:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "8F  Equipment$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_3:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "7F  Radar Room$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_4:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "6F  Weather Office$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_5:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "5F  Training Room$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_6:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "4F  Break Room$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_7:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "3F  Offices$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_8:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "2F  Visitor Gallery$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_9:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "1F  Hall$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_10:
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "Exit$"
