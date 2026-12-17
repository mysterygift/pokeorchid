ChanguAirport_Cargo_MapScripts::
# 7 "data/maps/ChanguAirport_Cargo/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 10 "data/maps/ChanguAirport_Cargo/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/ChanguAirport_Cargo/scripts.pory"
	call PakStory_EventScript_PlaceCargo
	return

ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_LOAD:
# 11 "data/maps/ChanguAirport_Cargo/scripts.pory"
	goto_if_set FLAG_CHANGU_CARGO_DOOR_OPEN, ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

ChanguAirport_Cargo_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 12 "data/maps/ChanguAirport_Cargo/scripts.pory"
	call ChanguAirport_Cargo_EventScript_OpenDoor
	return


ChanguAirport_Cargo_EventScript_OpenDoor::
# 18 "data/maps/ChanguAirport_Cargo/scripts.pory"
	setmetatile 16, 1 - 1, METATILE_ChanguCargo_SlidingPanel_Top, TRUE
# 19 "data/maps/ChanguAirport_Cargo/scripts.pory"
	setmetatile 16, 1, METATILE_ChanguCargo_SlidingPanel, FALSE
	return


ChanguAirport_Cargo_EventScript_Grunt::
# 25 "data/maps/ChanguAirport_Cargo/scripts.pory"
	trainerbattle_single TRAINER_CHANGU_CARGO_GRUNT, ChanguAirport_Cargo_Text_GruntIntro, ChanguAirport_Cargo_Text_GruntDefeat, ChanguAirport_Cargo_EventScript_GruntDefeated
	return


ChanguAirport_Cargo_EventScript_GruntDefeated::
# 29 "data/maps/ChanguAirport_Cargo/scripts.pory"
	lockall
# 30 "data/maps/ChanguAirport_Cargo/scripts.pory"
	msgbox ChanguAirport_Cargo_EventScript_GruntDefeated_Text_0
# 31 "data/maps/ChanguAirport_Cargo/scripts.pory"
	closemessage
# 32 "data/maps/ChanguAirport_Cargo/scripts.pory"
	applymovement LOCALID_CHANGU_CARGO_GRUNT, Common_Movement_WalkInPlaceFasterUp
# 33 "data/maps/ChanguAirport_Cargo/scripts.pory"
	waitmovement 0
# 34 "data/maps/ChanguAirport_Cargo/scripts.pory"
	playse SE_UNLOCK
# 35 "data/maps/ChanguAirport_Cargo/scripts.pory"
	call ChanguAirport_Cargo_EventScript_OpenDoor
# 36 "data/maps/ChanguAirport_Cargo/scripts.pory"
	special DrawWholeMapView
# 37 "data/maps/ChanguAirport_Cargo/scripts.pory"
	waitse
# 38 "data/maps/ChanguAirport_Cargo/scripts.pory"
	applymovement LOCALID_CHANGU_CARGO_GRUNT, ChanguAirport_Cargo_EventScript_GruntDefeated_Movement_0
# 39 "data/maps/ChanguAirport_Cargo/scripts.pory"
	waitmovement 0
# 40 "data/maps/ChanguAirport_Cargo/scripts.pory"
	removeobject LOCALID_CHANGU_CARGO_GRUNT
# 41 "data/maps/ChanguAirport_Cargo/scripts.pory"
	setflag FLAG_CHANGU_CARGO_DOOR_OPEN
# 42 "data/maps/ChanguAirport_Cargo/scripts.pory"
	releaseall
	end


# 38 "data/maps/ChanguAirport_Cargo/scripts.pory"
ChanguAirport_Cargo_EventScript_GruntDefeated_Movement_0:
# 38 "data/maps/ChanguAirport_Cargo/scripts.pory"
	walk_up
# 38 "data/maps/ChanguAirport_Cargo/scripts.pory"
	set_invisible
	step_end

ChanguAirport_Cargo_EventScript_GruntDefeated_Text_0:
# 30 "data/maps/ChanguAirport_Cargo/scripts.pory"
	.string "Grunt: Grr... The boss needs to hear\n"
	.string "about this!$"

ChanguAirport_Cargo_Text_GruntIntro::
# 46 "data/maps/ChanguAirport_Cargo/scripts.pory"
	.string "Grunt: Hey! Staff only back here, kid.\n"
	.string "And I'm the staff. Get lost!$"

ChanguAirport_Cargo_Text_GruntDefeat::
# 50 "data/maps/ChanguAirport_Cargo/scripts.pory"
	.string "Grunt: No way! You weren't supposed to\n"
	.string "get past the tower!$"
