HolonResearchTower_1F_MapScripts::
# 5 "data/maps/HolonResearchTower_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, HolonResearchTower_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

HolonResearchTower_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/HolonResearchTower_1F/scripts.pory"
	compare VAR_HOLON_TOWER, 1
	goto_if_ge HolonResearchTower_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 6 "data/maps/HolonResearchTower_1F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

HolonResearchTower_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 7 "data/maps/HolonResearchTower_1F/scripts.pory"
	setobjectxyperm LOCALID_HOLON_TOWER_STAIRS, 18, 3
# 8 "data/maps/HolonResearchTower_1F/scripts.pory"
	setobjectmovementtype LOCALID_HOLON_TOWER_STAIRS, MOVEMENT_TYPE_FACE_LEFT
	return


HolonResearchTower_1F_EventScript_StairsResearcher::
# 14 "data/maps/HolonResearchTower_1F/scripts.pory"
	lock
# 15 "data/maps/HolonResearchTower_1F/scripts.pory"
	faceplayer
# 16 "data/maps/HolonResearchTower_1F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_1F_EventScript_StairsResearcher_2
# 18 "data/maps/HolonResearchTower_1F/scripts.pory"
	compare VAR_HOLON_TOWER, 1
	goto_if_ge HolonResearchTower_1F_EventScript_StairsResearcher_3
# 20 "data/maps/HolonResearchTower_1F/scripts.pory"
	goto_if_unset FLAG_HOLON_HOLLOW_CABLE_FOUND, HolonResearchTower_1F_EventScript_StairsResearcher_4
# 23 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_StairsResearcher_Text_3, MSGBOX_DEFAULT
# 24 "data/maps/HolonResearchTower_1F/scripts.pory"
	closemessage
# 25 "data/maps/HolonResearchTower_1F/scripts.pory"
	setvar VAR_HOLON_TOWER, 1
# 26 "data/maps/HolonResearchTower_1F/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 27 "data/maps/HolonResearchTower_1F/scripts.pory"
	compare VAR_0x8004, 18
	goto_if_eq HolonResearchTower_1F_EventScript_StairsResearcher_10
# 30 "data/maps/HolonResearchTower_1F/scripts.pory"
	applymovement LOCALID_HOLON_TOWER_STAIRS, HolonResearchTower_1F_EventScript_StairsResearcher_Movement_1
HolonResearchTower_1F_EventScript_StairsResearcher_9:
# 32 "data/maps/HolonResearchTower_1F/scripts.pory"
	waitmovement 0
# 33 "data/maps/HolonResearchTower_1F/scripts.pory"
	setobjectxyperm LOCALID_HOLON_TOWER_STAIRS, 18, 3
# 34 "data/maps/HolonResearchTower_1F/scripts.pory"
	setobjectmovementtype LOCALID_HOLON_TOWER_STAIRS, MOVEMENT_TYPE_FACE_LEFT
HolonResearchTower_1F_EventScript_StairsResearcher_1:
# 36 "data/maps/HolonResearchTower_1F/scripts.pory"
	release
	return

HolonResearchTower_1F_EventScript_StairsResearcher_2:
# 17 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_StairsResearcher_Text_0, MSGBOX_DEFAULT
	goto HolonResearchTower_1F_EventScript_StairsResearcher_1

HolonResearchTower_1F_EventScript_StairsResearcher_3:
# 19 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_StairsResearcher_Text_1, MSGBOX_DEFAULT
	goto HolonResearchTower_1F_EventScript_StairsResearcher_1

HolonResearchTower_1F_EventScript_StairsResearcher_4:
# 21 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_StairsResearcher_Text_2, MSGBOX_DEFAULT
	goto HolonResearchTower_1F_EventScript_StairsResearcher_1

HolonResearchTower_1F_EventScript_StairsResearcher_10:
# 28 "data/maps/HolonResearchTower_1F/scripts.pory"
	applymovement LOCALID_HOLON_TOWER_STAIRS, HolonResearchTower_1F_EventScript_StairsResearcher_Movement_0
	goto HolonResearchTower_1F_EventScript_StairsResearcher_9


HolonResearchTower_1F_EventScript_Desk::
# 40 "data/maps/HolonResearchTower_1F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_1F_EventScript_Desk_1
# 43 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Desk_Text_1, MSGBOX_NPC
	return

HolonResearchTower_1F_EventScript_Desk_1:
# 41 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Desk_Text_0, MSGBOX_NPC
	return


HolonResearchTower_1F_EventScript_Farmer::
# 48 "data/maps/HolonResearchTower_1F/scripts.pory"
	goto_if_set FLAG_HOLON_POWER_SPOTS_HEALED, HolonResearchTower_1F_EventScript_Farmer_1
# 51 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Farmer_Text_1, MSGBOX_NPC
	return

HolonResearchTower_1F_EventScript_Farmer_1:
# 49 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Farmer_Text_0, MSGBOX_NPC
	return


HolonResearchTower_1F_EventScript_Lass::
# 56 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Lass_Text_0, MSGBOX_NPC
	return


HolonResearchTower_1F_EventScript_Model::
# 60 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Model_Text_0, MSGBOX_SIGN
	return


HolonResearchTower_1F_EventScript_Chart::
# 64 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Chart_Text_0, MSGBOX_SIGN
	return


HolonResearchTower_1F_EventScript_Map::
# 68 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Map_Text_0, MSGBOX_SIGN
	return


HolonResearchTower_1F_EventScript_Notices::
# 72 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Notices_Text_0, MSGBOX_SIGN
	return


HolonResearchTower_1F_EventScript_Books::
# 76 "data/maps/HolonResearchTower_1F/scripts.pory"
	msgbox HolonResearchTower_1F_EventScript_Books_Text_0, MSGBOX_SIGN
	return


# 28 "data/maps/HolonResearchTower_1F/scripts.pory"
HolonResearchTower_1F_EventScript_StairsResearcher_Movement_0:
# 28 "data/maps/HolonResearchTower_1F/scripts.pory"
	walk_left
# 28 "data/maps/HolonResearchTower_1F/scripts.pory"
	walk_down
# 28 "data/maps/HolonResearchTower_1F/scripts.pory"
	face_right
	step_end

# 30 "data/maps/HolonResearchTower_1F/scripts.pory"
HolonResearchTower_1F_EventScript_StairsResearcher_Movement_1:
# 30 "data/maps/HolonResearchTower_1F/scripts.pory"
	walk_right
# 30 "data/maps/HolonResearchTower_1F/scripts.pory"
	walk_down
# 30 "data/maps/HolonResearchTower_1F/scripts.pory"
	face_left
	step_end

HolonResearchTower_1F_EventScript_StairsResearcher_Text_0:
# 17 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "Faba's floor is ours again. We're going\n"
	.string "through what he left behind. Most of\l"
	.string "it's sums.$"

HolonResearchTower_1F_EventScript_StairsResearcher_Text_1:
# 19 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "Go on up. Whatever he's doing up there,\n"
	.string "I want to know too.$"

HolonResearchTower_1F_EventScript_StairsResearcher_Text_2:
# 21 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "Sorry. Upstairs is Faba's floor, and\n"
	.string "nobody goes up without his say. Not\l"
	.string "even me, these days.$"

HolonResearchTower_1F_EventScript_StairsResearcher_Text_3:
# 23 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "You've been down under the east dome?\n"
	.string "A cable, coming up here?\p"
	.string "So that's where his power comes from. He\n"
	.string "told us it came out of the air.\p"
	.string "Go on up.$"

HolonResearchTower_1F_EventScript_Desk_Text_0:
# 41 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "Welcome to the Holon Research Tower.\n"
	.string "Both floors are open to visitors again.$"

HolonResearchTower_1F_EventScript_Desk_Text_1:
# 43 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "Welcome to the Holon Research Tower. We\n"
	.string "study Holon's Power Spots and the Delta\l"
	.string "Species that appear round them.\p"
	.string "Visitors are welcome on the ground\n"
	.string "floor.$"

HolonResearchTower_1F_EventScript_Farmer_Text_0:
# 49 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "My field's come back green! I only came\n"
	.string "in to say thank you, and they've given\l"
	.string "me a form for that too.$"

HolonResearchTower_1F_EventScript_Farmer_Text_1:
# 51 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "I came to ask why my field's gone grey.\n"
	.string "They told me to fill in a form.$"

HolonResearchTower_1F_EventScript_Lass_Text_0:
# 56 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "Some Delta Pokémon have a Steel type\n"
	.string "that their kind never had. They say it's\l"
	.string "the tower's doing.$"

HolonResearchTower_1F_EventScript_Model_Text_0:
# 60 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "It's a model of a Delta Pokémon. It's\n"
	.string "eerily realistic!$"

HolonResearchTower_1F_EventScript_Chart_Text_0:
# 64 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "A chart of the Power Spots' readings,\n"
	.string "season by season. Every line on it goes\l"
	.string "down.$"

HolonResearchTower_1F_EventScript_Map_Text_0:
# 68 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "A map of Holon with its Power Spots\n"
	.string "marked. Lines are drawn from each one\l"
	.string "to this tower.$"

HolonResearchTower_1F_EventScript_Notices_Text_0:
# 72 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "A notice board. Most of the notices are\n"
	.string "about the canteen.$"

HolonResearchTower_1F_EventScript_Books_Text_0:
# 76 "data/maps/HolonResearchTower_1F/scripts.pory"
	.string "Thick binders of field readings, one for\n"
	.string "every season.$"
