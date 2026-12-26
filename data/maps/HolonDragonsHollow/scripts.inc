HolonDragonsHollow_MapScripts::
# 4 "data/maps/HolonDragonsHollow/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, HolonDragonsHollow_MapScripts_MAP_SCRIPT_ON_LOAD
# 7 "data/maps/HolonDragonsHollow/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, HolonDragonsHollow_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

HolonDragonsHollow_MapScripts_MAP_SCRIPT_ON_LOAD:
# 5 "data/maps/HolonDragonsHollow/scripts.pory"
	callnative HolonHollow_Lay
	return

HolonDragonsHollow_MapScripts_MAP_SCRIPT_ON_RESUME:
# 8 "data/maps/HolonDragonsHollow/scripts.pory"
	callnative HolonHollow_Lay
	return


HolonDragonsHollow_EventScript_Nosepass::
# 14 "data/maps/HolonDragonsHollow/scripts.pory"
	lock
# 15 "data/maps/HolonDragonsHollow/scripts.pory"
	goto_if_unset FLAG_TEMP_1, HolonDragonsHollow_EventScript_Nosepass_2
HolonDragonsHollow_EventScript_Nosepass_1:
# 19 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Nosepass_Text_1, MSGBOX_YESNO
# 20 "data/maps/HolonDragonsHollow/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq HolonDragonsHollow_EventScript_Nosepass_5
# 24 "data/maps/HolonDragonsHollow/scripts.pory"
	closemessage
# 25 "data/maps/HolonDragonsHollow/scripts.pory"
	playse SE_M_STRENGTH
# 26 "data/maps/HolonDragonsHollow/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq HolonDragonsHollow_EventScript_Nosepass_8
# 29 "data/maps/HolonDragonsHollow/scripts.pory"
	applymovement VAR_LAST_TALKED, HolonDragonsHollow_Movement_TurnNorth
HolonDragonsHollow_EventScript_Nosepass_7:
# 31 "data/maps/HolonDragonsHollow/scripts.pory"
	waitmovement 0
# 32 "data/maps/HolonDragonsHollow/scripts.pory"
	callnative HolonHollow_Flip
# 33 "data/maps/HolonDragonsHollow/scripts.pory"
	waitse
# 34 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Nosepass_Text_2, MSGBOX_DEFAULT
# 35 "data/maps/HolonDragonsHollow/scripts.pory"
	release
	return

HolonDragonsHollow_EventScript_Nosepass_2:
# 16 "data/maps/HolonDragonsHollow/scripts.pory"
	setflag FLAG_TEMP_1
# 17 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Nosepass_Text_0, MSGBOX_DEFAULT
	goto HolonDragonsHollow_EventScript_Nosepass_1

HolonDragonsHollow_EventScript_Nosepass_5:
# 21 "data/maps/HolonDragonsHollow/scripts.pory"
	release
	end

HolonDragonsHollow_EventScript_Nosepass_8:
# 27 "data/maps/HolonDragonsHollow/scripts.pory"
	applymovement VAR_LAST_TALKED, HolonDragonsHollow_Movement_TurnSouth
	goto HolonDragonsHollow_EventScript_Nosepass_7


# 38 "data/maps/HolonDragonsHollow/scripts.pory"
HolonDragonsHollow_Movement_TurnSouth:
# 39 "data/maps/HolonDragonsHollow/scripts.pory"
	face_right
# 40 "data/maps/HolonDragonsHollow/scripts.pory"
	delay_8
# 41 "data/maps/HolonDragonsHollow/scripts.pory"
	face_down
	step_end

# 44 "data/maps/HolonDragonsHollow/scripts.pory"
HolonDragonsHollow_Movement_TurnNorth:
# 45 "data/maps/HolonDragonsHollow/scripts.pory"
	face_left
# 46 "data/maps/HolonDragonsHollow/scripts.pory"
	delay_8
# 47 "data/maps/HolonDragonsHollow/scripts.pory"
	face_up
	step_end

HolonDragonsHollow_EventScript_Carving::
# 51 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Carving_Text_0, MSGBOX_SIGN
	return


HolonDragonsHollow_EventScript_Cable::
# 55 "data/maps/HolonDragonsHollow/scripts.pory"
	lock
# 56 "data/maps/HolonDragonsHollow/scripts.pory"
	msgbox HolonDragonsHollow_EventScript_Cable_Text_0, MSGBOX_DEFAULT
# 57 "data/maps/HolonDragonsHollow/scripts.pory"
	setflag FLAG_HOLON_HOLLOW_CABLE_FOUND
# 58 "data/maps/HolonDragonsHollow/scripts.pory"
	release
	return


HolonDragonsHollow_EventScript_Nosepass_Text_0:
# 17 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "A Nosepass carved from the iron rock.\n"
	.string "It looks as if it would turn.\p"
	.string "The iron seems to follow its nose.$"

HolonDragonsHollow_EventScript_Nosepass_Text_1:
# 19 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "Turn the statue round?$"

HolonDragonsHollow_EventScript_Nosepass_Text_2:
# 34 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "Clunk! Every Nosepass in the hollow\n"
	.string "turned with it, and the iron in the floor\l"
	.string "shifted all at once.$"

HolonDragonsHollow_EventScript_Carving_Text_0:
# 51 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "Dragons are carved into the rock, and\n"
	.string "above them a tower, with a bolt of light\l"
	.string "coming down from its top.$"

HolonDragonsHollow_EventScript_Cable_Text_0:
# 56 "data/maps/HolonDragonsHollow/scripts.pory"
	.string "A thick cable runs up out of the rock,\n"
	.string "towards the tower. It's warm, and it\l"
	.string "buzzes faintly.$"
