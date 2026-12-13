ChanguAirport_TowerLift_MapScripts::
	.byte 0


ChanguAirport_TowerLift_EventScript_Buttons::
# 9 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	lockall
# 10 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	specialvar VAR_TEMP_1, GetDynamicWarpId
# 11 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	compare VAR_TEMP_1, 5
	goto_if_ge ChanguAirport_TowerLift_EventScript_Buttons_2
# 14 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setvar VAR_0x8005, DEPT_STORE_FLOORNUM_1F
ChanguAirport_TowerLift_EventScript_Buttons_1:
# 16 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	special ShowDeptStoreElevatorFloorSelect
# 17 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	message ChanguAirport_TowerLift_EventScript_Buttons_Text_0
# 18 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	waitmessage
# 19 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	compare VAR_0x8005, DEPT_STORE_FLOORNUM_9F
	goto_if_eq ChanguAirport_TowerLift_EventScript_Buttons_6
# 22 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 1, DYN_MULTICHOICE_CB_NONE, ChanguAirport_TowerLift_EventScript_Buttons_Text_1, ChanguAirport_TowerLift_EventScript_Buttons_Text_2, ChanguAirport_TowerLift_EventScript_Buttons_Text_3
ChanguAirport_TowerLift_EventScript_Buttons_5:
# 24 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	special CloseDeptStoreElevatorWindow
# 25 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	closemessage
# 26 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	switch VAR_RESULT
# 27 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 0, ChanguAirport_TowerLift_EventScript_Buttons_11
# 34 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	case 1, ChanguAirport_TowerLift_EventScript_Buttons_12
ChanguAirport_TowerLift_EventScript_Buttons_9:
# 42 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	releaseall
	return

ChanguAirport_TowerLift_EventScript_Buttons_2:
# 12 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setvar VAR_0x8005, DEPT_STORE_FLOORNUM_9F
	goto ChanguAirport_TowerLift_EventScript_Buttons_1

ChanguAirport_TowerLift_EventScript_Buttons_6:
# 20 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, ChanguAirport_TowerLift_EventScript_Buttons_Text_1, ChanguAirport_TowerLift_EventScript_Buttons_Text_2, ChanguAirport_TowerLift_EventScript_Buttons_Text_3
	goto ChanguAirport_TowerLift_EventScript_Buttons_5

ChanguAirport_TowerLift_EventScript_Buttons_11:
# 28 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setvar VAR_0x8006, DEPT_STORE_FLOORNUM_9F
# 29 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	compare VAR_0x8005, DEPT_STORE_FLOORNUM_9F
	goto_if_ne ChanguAirport_TowerLift_EventScript_Buttons_13
	goto ChanguAirport_TowerLift_EventScript_Buttons_9

ChanguAirport_TowerLift_EventScript_Buttons_12:
# 35 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setvar VAR_0x8006, DEPT_STORE_FLOORNUM_1F
# 36 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	compare VAR_0x8005, DEPT_STORE_FLOORNUM_1F
	goto_if_ne ChanguAirport_TowerLift_EventScript_Buttons_15
	goto ChanguAirport_TowerLift_EventScript_Buttons_9

ChanguAirport_TowerLift_EventScript_Buttons_13:
# 30 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER, 5
# 31 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	waitse
# 32 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	special MoveElevator
	goto ChanguAirport_TowerLift_EventScript_Buttons_9

ChanguAirport_TowerLift_EventScript_Buttons_15:
# 37 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	setdynamicwarp MAP_CHANGU_AIRPORT_TOWER, 2
# 38 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	waitse
# 39 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	special MoveElevator
	goto ChanguAirport_TowerLift_EventScript_Buttons_9


ChanguAirport_TowerLift_EventScript_Buttons_Text_0:
# 17 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "Which floor?$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_1:
# 20 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "9F  Control Room$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_2:
# 20 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "1F  Hall$"

ChanguAirport_TowerLift_EventScript_Buttons_Text_3:
# 20 "data/maps/ChanguAirport_TowerLift/scripts.pory"
	.string "Exit$"
