ChanguAirport_Cargo_MapScripts::
# 7 "data/maps/ChanguAirport_Cargo/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_LOAD:
# 8 "data/maps/ChanguAirport_Cargo/scripts.pory"
	goto_if_set FLAG_CHANGU_CARGO_DOOR_OPEN, ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 9 "data/maps/ChanguAirport_Cargo/scripts.pory"
	call ChanguAirport_Cargo_EventScript_OpenDoor
	return


ChanguAirport_Cargo_EventScript_OpenDoor::
# 15 "data/maps/ChanguAirport_Cargo/scripts.pory"
	setmetatile 16, 1 - 1, METATILE_ChanguCargo_SlidingPanel_Top, TRUE
# 16 "data/maps/ChanguAirport_Cargo/scripts.pory"
	setmetatile 16, 1, METATILE_ChanguCargo_SlidingPanel, FALSE
	return


ChanguAirport_Cargo_EventScript_Grunt::
# 22 "data/maps/ChanguAirport_Cargo/scripts.pory"
	trainerbattle_single TRAINER_CHANGU_CARGO_GRUNT, ChanguAirport_Cargo_Text_GruntIntro, ChanguAirport_Cargo_Text_GruntDefeat, ChanguAirport_Cargo_EventScript_GruntDefeated
	return


ChanguAirport_Cargo_EventScript_GruntDefeated::
# 26 "data/maps/ChanguAirport_Cargo/scripts.pory"
	lockall
# 27 "data/maps/ChanguAirport_Cargo/scripts.pory"
	msgbox ChanguAirport_Cargo_EventScript_GruntDefeated_Text_0
# 28 "data/maps/ChanguAirport_Cargo/scripts.pory"
	closemessage
# 29 "data/maps/ChanguAirport_Cargo/scripts.pory"
	applymovement LOCALID_CHANGU_CARGO_GRUNT, Common_Movement_WalkInPlaceFasterUp
# 30 "data/maps/ChanguAirport_Cargo/scripts.pory"
	waitmovement 0
# 31 "data/maps/ChanguAirport_Cargo/scripts.pory"
	playse SE_UNLOCK
# 32 "data/maps/ChanguAirport_Cargo/scripts.pory"
	call ChanguAirport_Cargo_EventScript_OpenDoor
# 33 "data/maps/ChanguAirport_Cargo/scripts.pory"
	special DrawWholeMapView
# 34 "data/maps/ChanguAirport_Cargo/scripts.pory"
	waitse
# 35 "data/maps/ChanguAirport_Cargo/scripts.pory"
	applymovement LOCALID_CHANGU_CARGO_GRUNT, ChanguAirport_Cargo_EventScript_GruntDefeated_Movement_0
# 36 "data/maps/ChanguAirport_Cargo/scripts.pory"
	waitmovement 0
# 37 "data/maps/ChanguAirport_Cargo/scripts.pory"
	removeobject LOCALID_CHANGU_CARGO_GRUNT
# 38 "data/maps/ChanguAirport_Cargo/scripts.pory"
	setflag FLAG_CHANGU_CARGO_DOOR_OPEN
# 39 "data/maps/ChanguAirport_Cargo/scripts.pory"
	releaseall
	end


# 35 "data/maps/ChanguAirport_Cargo/scripts.pory"
ChanguAirport_Cargo_EventScript_GruntDefeated_Movement_0:
# 35 "data/maps/ChanguAirport_Cargo/scripts.pory"
	walk_up
# 35 "data/maps/ChanguAirport_Cargo/scripts.pory"
	set_invisible
	step_end

ChanguAirport_Cargo_EventScript_GruntDefeated_Text_0:
# 27 "data/maps/ChanguAirport_Cargo/scripts.pory"
	.string "Grunt: Grr... The boss needs to hear\n"
	.string "about this!$"

ChanguAirport_Cargo_Text_GruntIntro::
# 43 "data/maps/ChanguAirport_Cargo/scripts.pory"
	.string "Grunt: Hey! Staff only back here, kid.\n"
	.string "And I'm the staff. Get lost!$"

ChanguAirport_Cargo_Text_GruntDefeat::
# 47 "data/maps/ChanguAirport_Cargo/scripts.pory"
	.string "Grunt: No way! You weren't supposed to\n"
	.string "get past the tower!$"
