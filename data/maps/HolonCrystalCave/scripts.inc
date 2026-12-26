HolonCrystalCave_MapScripts::
# 3 "data/maps/HolonCrystalCave/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, HolonCrystalCave_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

HolonCrystalCave_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/HolonCrystalCave/scripts.pory"
	callnative HolonCrystal_Lay
	return


HolonCrystalCave_EventScript_Crystal1::
# 9 "data/maps/HolonCrystalCave/scripts.pory"
	setvar VAR_0x8004, 0
# 10 "data/maps/HolonCrystalCave/scripts.pory"
	goto HolonCrystalCave_EventScript_Crystal
	return


HolonCrystalCave_EventScript_Crystal2::
# 14 "data/maps/HolonCrystalCave/scripts.pory"
	setvar VAR_0x8004, 1
# 15 "data/maps/HolonCrystalCave/scripts.pory"
	goto HolonCrystalCave_EventScript_Crystal
	return


HolonCrystalCave_EventScript_Crystal3::
# 19 "data/maps/HolonCrystalCave/scripts.pory"
	setvar VAR_0x8004, 2
# 20 "data/maps/HolonCrystalCave/scripts.pory"
	goto HolonCrystalCave_EventScript_Crystal
	return


HolonCrystalCave_EventScript_Crystal4::
# 24 "data/maps/HolonCrystalCave/scripts.pory"
	setvar VAR_0x8004, 3
# 25 "data/maps/HolonCrystalCave/scripts.pory"
	goto HolonCrystalCave_EventScript_Crystal
	return


HolonCrystalCave_EventScript_Crystal::
# 29 "data/maps/HolonCrystalCave/scripts.pory"
	lock
# 30 "data/maps/HolonCrystalCave/scripts.pory"
	goto_if_set FLAG_HOLON_CRYSTAL_LIT, HolonCrystalCave_EventScript_Crystal_2
# 35 "data/maps/HolonCrystalCave/scripts.pory"
	goto_if_unset FLAG_TEMP_1, HolonCrystalCave_EventScript_Crystal_5
HolonCrystalCave_EventScript_Crystal_4:
# 39 "data/maps/HolonCrystalCave/scripts.pory"
	msgbox HolonCrystalCave_EventScript_Crystal_Text_2, MSGBOX_YESNO
# 40 "data/maps/HolonCrystalCave/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq HolonCrystalCave_EventScript_Crystal_8
# 44 "data/maps/HolonCrystalCave/scripts.pory"
	closemessage
# 45 "data/maps/HolonCrystalCave/scripts.pory"
	playse SE_M_STRENGTH
# 46 "data/maps/HolonCrystalCave/scripts.pory"
	callnative HolonCrystal_Turn
# 47 "data/maps/HolonCrystalCave/scripts.pory"
	waitse
# 48 "data/maps/HolonCrystalCave/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq HolonCrystalCave_EventScript_Crystal_11
HolonCrystalCave_EventScript_Crystal_10:
# 56 "data/maps/HolonCrystalCave/scripts.pory"
	release
	return

HolonCrystalCave_EventScript_Crystal_2:
# 31 "data/maps/HolonCrystalCave/scripts.pory"
	msgbox HolonCrystalCave_EventScript_Crystal_Text_0, MSGBOX_DEFAULT
# 32 "data/maps/HolonCrystalCave/scripts.pory"
	release
	end

HolonCrystalCave_EventScript_Crystal_5:
# 36 "data/maps/HolonCrystalCave/scripts.pory"
	setflag FLAG_TEMP_1
# 37 "data/maps/HolonCrystalCave/scripts.pory"
	msgbox HolonCrystalCave_EventScript_Crystal_Text_1, MSGBOX_DEFAULT
	goto HolonCrystalCave_EventScript_Crystal_4

HolonCrystalCave_EventScript_Crystal_8:
# 41 "data/maps/HolonCrystalCave/scripts.pory"
	release
	end

HolonCrystalCave_EventScript_Crystal_11:
# 49 "data/maps/HolonCrystalCave/scripts.pory"
	playse SE_M_REFLECT
# 50 "data/maps/HolonCrystalCave/scripts.pory"
	waitse
# 51 "data/maps/HolonCrystalCave/scripts.pory"
	msgbox HolonCrystalCave_EventScript_Crystal_Text_3, MSGBOX_DEFAULT
# 52 "data/maps/HolonCrystalCave/scripts.pory"
	giveitem ITEM_HOLON_FOSSIL
# 53 "data/maps/HolonCrystalCave/scripts.pory"
	setflag FLAG_HOLON_CRYSTAL_LIT
# 54 "data/maps/HolonCrystalCave/scripts.pory"
	setvar VAR_HOLON_LAKE_PILLARS, 4
	goto HolonCrystalCave_EventScript_Crystal_10


HolonCrystalCave_EventScript_BigCrystal::
# 60 "data/maps/HolonCrystalCave/scripts.pory"
	goto_if_set FLAG_HOLON_CRYSTAL_LIT, HolonCrystalCave_EventScript_BigCrystal_1
# 63 "data/maps/HolonCrystalCave/scripts.pory"
	msgbox HolonCrystalCave_EventScript_BigCrystal_Text_1, MSGBOX_SIGN
	return

HolonCrystalCave_EventScript_BigCrystal_1:
# 61 "data/maps/HolonCrystalCave/scripts.pory"
	msgbox HolonCrystalCave_EventScript_BigCrystal_Text_0, MSGBOX_SIGN
	return


HolonCrystalCave_EventScript_Carving::
# 68 "data/maps/HolonCrystalCave/scripts.pory"
	msgbox HolonCrystalCave_EventScript_Carving_Text_0, MSGBOX_SIGN
	return


HolonCrystalCave_EventScript_Crystal_Text_0:
# 31 "data/maps/HolonCrystalCave/scripts.pory"
	.string "The crystal is held fast in the light. It\n"
	.string "won't turn now.$"

HolonCrystalCave_EventScript_Crystal_Text_1:
# 37 "data/maps/HolonCrystalCave/scripts.pory"
	.string "A crystal on a stone stand. It looks as\n"
	.string "if it would turn.\p"
	.string "The light wants to go somewhere.$"

HolonCrystalCave_EventScript_Crystal_Text_2:
# 39 "data/maps/HolonCrystalCave/scripts.pory"
	.string "Turn the crystal?$"

HolonCrystalCave_EventScript_Crystal_Text_3:
# 51 "data/maps/HolonCrystalCave/scripts.pory"
	.string "The light reached the big crystal! It's\n"
	.string "glowing from the inside...\p"
	.string "Something came loose from its base.$"

HolonCrystalCave_EventScript_BigCrystal_Text_0:
# 61 "data/maps/HolonCrystalCave/scripts.pory"
	.string "The big crystal is full of light. It's\n"
	.string "pouring out of it, back towards the\l"
	.string "door.$"

HolonCrystalCave_EventScript_BigCrystal_Text_1:
# 63 "data/maps/HolonCrystalCave/scripts.pory"
	.string "A huge crystal, dull and grey. It's cold\n"
	.string "to the touch.$"

HolonCrystalCave_EventScript_Carving_Text_0:
# 68 "data/maps/HolonCrystalCave/scripts.pory"
	.string "Diamonds are carved all over the rock.\n"
	.string "In the middle, a great sphere, with lines\l"
	.string "running out of it to three pillars.$"
