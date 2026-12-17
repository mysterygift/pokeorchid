GavaniPath_Room1_MapScripts::
# 2 "data/maps/GavaniPath_Room1/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, GavaniPath_Room1_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

GavaniPath_Room1_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/GavaniPath_Room1/scripts.pory"
	special GavaniPath_SetCrystals
	end


GavaniPath_EventScript_RedCrystal::
# 11 "data/maps/GavaniPath_Room1/scripts.pory"
	lockall
# 12 "data/maps/GavaniPath_Room1/scripts.pory"
	compare VAR_GAVANI_CRYSTALS, 0
	goto_if_eq GavaniPath_EventScript_RedCrystal_2
# 17 "data/maps/GavaniPath_Room1/scripts.pory"
	setvar VAR_GAVANI_CRYSTALS, 0
# 18 "data/maps/GavaniPath_Room1/scripts.pory"
	call GavaniPath_EventScript_Swap
# 19 "data/maps/GavaniPath_Room1/scripts.pory"
	releaseall
	return

GavaniPath_EventScript_RedCrystal_2:
# 13 "data/maps/GavaniPath_Room1/scripts.pory"
	msgbox GavaniPath_EventScript_RedCrystal_Text_0
# 14 "data/maps/GavaniPath_Room1/scripts.pory"
	releaseall
	end


GavaniPath_EventScript_BlueCrystal::
# 23 "data/maps/GavaniPath_Room1/scripts.pory"
	lockall
# 24 "data/maps/GavaniPath_Room1/scripts.pory"
	compare VAR_GAVANI_CRYSTALS, 1
	goto_if_eq GavaniPath_EventScript_BlueCrystal_2
# 29 "data/maps/GavaniPath_Room1/scripts.pory"
	setvar VAR_GAVANI_CRYSTALS, 1
# 30 "data/maps/GavaniPath_Room1/scripts.pory"
	call GavaniPath_EventScript_Swap
# 31 "data/maps/GavaniPath_Room1/scripts.pory"
	releaseall
	return

GavaniPath_EventScript_BlueCrystal_2:
# 25 "data/maps/GavaniPath_Room1/scripts.pory"
	msgbox GavaniPath_EventScript_BlueCrystal_Text_0
# 26 "data/maps/GavaniPath_Room1/scripts.pory"
	releaseall
	end


GavaniPath_EventScript_Swap::
# 35 "data/maps/GavaniPath_Room1/scripts.pory"
	playse SE_M_CHARGE
# 36 "data/maps/GavaniPath_Room1/scripts.pory"
	delay 24
# 37 "data/maps/GavaniPath_Room1/scripts.pory"
	special GavaniPath_TouchCrystal
# 38 "data/maps/GavaniPath_Room1/scripts.pory"
	waitstate
# 39 "data/maps/GavaniPath_Room1/scripts.pory"
	goto_if_unset FLAG_TOUCHED_GAVANI_CRYSTAL, GavaniPath_EventScript_Swap_2
GavaniPath_EventScript_Swap_1:
	return

GavaniPath_EventScript_Swap_2:
# 40 "data/maps/GavaniPath_Room1/scripts.pory"
	setflag FLAG_TOUCHED_GAVANI_CRYSTAL
# 41 "data/maps/GavaniPath_Room1/scripts.pory"
	msgbox GavaniPath_EventScript_Swap_Text_0
	goto GavaniPath_EventScript_Swap_1


GavaniPath_Room1_EventScript_Bogdan::
# 47 "data/maps/GavaniPath_Room1/scripts.pory"
	trainerbattle_single TRAINER_BOGDAN, GavaniPath_Room1_Text_BogdanIntro, GavaniPath_Room1_Text_BogdanDefeat
# 48 "data/maps/GavaniPath_Room1/scripts.pory"
	msgbox GavaniPath_Room1_Text_BogdanPost, MSGBOX_AUTOCLOSE
	return


GavaniPath_EventScript_RedCrystal_Text_0:
# 13 "data/maps/GavaniPath_Room1/scripts.pory"
	.string "The red crystal hums like a kettle. The\n"
	.string "red walls are already down.$"

GavaniPath_EventScript_BlueCrystal_Text_0:
# 25 "data/maps/GavaniPath_Room1/scripts.pory"
	.string "The blue crystal hums like a kettle. The\n"
	.string "blue walls are already down.$"

GavaniPath_EventScript_Swap_Text_0:
# 41 "data/maps/GavaniPath_Room1/scripts.pory"
	.string "The whole cave shook! One colour's walls\n"
	.string "slid into the floor, and the other\l"
	.string "colour's rose out of it.$"

GavaniPath_Room1_Text_BogdanIntro::
# 51 "data/maps/GavaniPath_Room1/scripts.pory"
	.string "I left my pack, my boots and my lunch\n"
	.string "outside, Outsider. Nothing made by\l"
	.string "hands comes in here. Pokémon are fine!$"

GavaniPath_Room1_Text_BogdanDefeat::
# 55 "data/maps/GavaniPath_Room1/scripts.pory"
	.string "I should've kept the lunch.$"

GavaniPath_Room1_Text_BogdanPost::
# 59 "data/maps/GavaniPath_Room1/scripts.pory"
	.string "The dark ones are asleep. Put a hand on\n"
	.string "one and its walls lie down. The other\l"
	.string "colour gets up, though. They never\l"
	.string "agree.$"
