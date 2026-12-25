BuraCity_TVStudio_Lift_MapScripts::
	.byte 0


BuraCity_TVStudio_Lift_EventScript_Buttons::
# 10 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	lockall
# 11 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	specialvar VAR_0x8005, GetDynamicWarpId
# 12 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	compare VAR_0x8005, 2
	goto_if_eq BuraCity_TVStudio_Lift_EventScript_Buttons_2
# 14 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq BuraCity_TVStudio_Lift_EventScript_Buttons_3
# 17 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	setvar VAR_0x8005, DEPT_STORE_FLOORNUM_3F
BuraCity_TVStudio_Lift_EventScript_Buttons_1:
# 19 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	special ShowDeptStoreElevatorFloorSelect
# 20 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	message BuraCity_TVStudio_Lift_EventScript_Buttons_Text_0
# 21 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	waitmessage
# 23 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	setvar VAR_TEMP_1, DEPT_STORE_FLOORNUM_3F
# 24 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	subvar VAR_TEMP_1, VAR_0x8005
# 25 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, VAR_TEMP_1, DYN_MULTICHOICE_CB_NONE, BuraCity_TVStudio_Lift_EventScript_Buttons_Text_1, BuraCity_TVStudio_Lift_EventScript_Buttons_Text_2, BuraCity_TVStudio_Lift_EventScript_Buttons_Text_3, BuraCity_TVStudio_Lift_EventScript_Buttons_Text_4
# 26 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	special CloseDeptStoreElevatorWindow
# 27 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	closemessage
# 28 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_gt BuraCity_TVStudio_Lift_EventScript_Buttons_8
# 28 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	compare VAR_RESULT, VAR_TEMP_1
	goto_if_eq BuraCity_TVStudio_Lift_EventScript_Buttons_8
# 32 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	setvar VAR_0x8006, DEPT_STORE_FLOORNUM_3F
# 33 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	subvar VAR_0x8006, VAR_RESULT
# 34 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	switch VAR_RESULT
# 35 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	case 0, BuraCity_TVStudio_Lift_EventScript_Buttons_14
# 37 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	case 1, BuraCity_TVStudio_Lift_EventScript_Buttons_15
# 39 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	case 2, BuraCity_TVStudio_Lift_EventScript_Buttons_16
BuraCity_TVStudio_Lift_EventScript_Buttons_12:
# 42 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	waitse
# 43 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	special MoveElevator
# 44 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	releaseall
	return

BuraCity_TVStudio_Lift_EventScript_Buttons_2:
# 13 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	setvar VAR_0x8005, DEPT_STORE_FLOORNUM_1F
	goto BuraCity_TVStudio_Lift_EventScript_Buttons_1

BuraCity_TVStudio_Lift_EventScript_Buttons_3:
# 15 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	setvar VAR_0x8005, DEPT_STORE_FLOORNUM_2F
	goto BuraCity_TVStudio_Lift_EventScript_Buttons_1

BuraCity_TVStudio_Lift_EventScript_Buttons_8:
# 29 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	releaseall
	end

BuraCity_TVStudio_Lift_EventScript_Buttons_14:
# 36 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	setdynamicwarp MAP_BURA_CITY_TV_STUDIO_3F, 1
	goto BuraCity_TVStudio_Lift_EventScript_Buttons_12

BuraCity_TVStudio_Lift_EventScript_Buttons_15:
# 38 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	setdynamicwarp MAP_BURA_CITY_TV_STUDIO_2F, 0
	goto BuraCity_TVStudio_Lift_EventScript_Buttons_12

BuraCity_TVStudio_Lift_EventScript_Buttons_16:
# 40 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	setdynamicwarp MAP_BURA_CITY_TV_STUDIO_1F, 2
	goto BuraCity_TVStudio_Lift_EventScript_Buttons_12


BuraCity_TVStudio_Lift_EventScript_Buttons_Text_0:
# 20 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	.string "Which floor?$"

BuraCity_TVStudio_Lift_EventScript_Buttons_Text_1:
# 25 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	.string "3F  Gallery$"

BuraCity_TVStudio_Lift_EventScript_Buttons_Text_2:
# 25 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	.string "2F  Studio$"

BuraCity_TVStudio_Lift_EventScript_Buttons_Text_3:
# 25 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	.string "1F  Reception$"

BuraCity_TVStudio_Lift_EventScript_Buttons_Text_4:
# 25 "data/maps/BuraCity_TVStudio_Lift/scripts.pory"
	.string "Exit$"
