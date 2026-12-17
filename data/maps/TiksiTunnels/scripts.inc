TiksiTunnels_MapScripts::
	.byte 0


TiksiTunnels_EventScript_Dig::
# 5 "data/maps/TiksiTunnels/scripts.pory"
	lock
# 6 "data/maps/TiksiTunnels/scripts.pory"
	msgbox TiksiTunnels_EventScript_Dig_Text_0, MSGBOX_YESNO
# 7 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TiksiTunnels_EventScript_Dig_2
# 12 "data/maps/TiksiTunnels/scripts.pory"
	closemessage
# 13 "data/maps/TiksiTunnels/scripts.pory"
	random 100
# 14 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 14
	goto_if_lt TiksiTunnels_EventScript_Dig_5
# 16 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 24
	goto_if_lt TiksiTunnels_EventScript_Dig_6
# 18 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 32
	goto_if_lt TiksiTunnels_EventScript_Dig_7
# 20 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 40
	goto_if_lt TiksiTunnels_EventScript_Dig_8
# 22 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 48
	goto_if_lt TiksiTunnels_EventScript_Dig_9
# 24 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 55
	goto_if_lt TiksiTunnels_EventScript_Dig_10
# 26 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 62
	goto_if_lt TiksiTunnels_EventScript_Dig_11
# 28 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 68
	goto_if_lt TiksiTunnels_EventScript_Dig_12
# 30 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 74
	goto_if_lt TiksiTunnels_EventScript_Dig_13
# 32 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 80
	goto_if_lt TiksiTunnels_EventScript_Dig_14
# 34 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 85
	goto_if_lt TiksiTunnels_EventScript_Dig_15
# 36 "data/maps/TiksiTunnels/scripts.pory"
	compare VAR_RESULT, 89
	goto_if_lt TiksiTunnels_EventScript_Dig_16
# 39 "data/maps/TiksiTunnels/scripts.pory"
	random 11
# 40 "data/maps/TiksiTunnels/scripts.pory"
	switch VAR_RESULT
# 41 "data/maps/TiksiTunnels/scripts.pory"
	case 0, TiksiTunnels_EventScript_Dig_31
# 42 "data/maps/TiksiTunnels/scripts.pory"
	case 1, TiksiTunnels_EventScript_Dig_32
# 43 "data/maps/TiksiTunnels/scripts.pory"
	case 2, TiksiTunnels_EventScript_Dig_33
# 44 "data/maps/TiksiTunnels/scripts.pory"
	case 3, TiksiTunnels_EventScript_Dig_34
# 45 "data/maps/TiksiTunnels/scripts.pory"
	case 4, TiksiTunnels_EventScript_Dig_35
# 46 "data/maps/TiksiTunnels/scripts.pory"
	case 5, TiksiTunnels_EventScript_Dig_36
# 47 "data/maps/TiksiTunnels/scripts.pory"
	case 6, TiksiTunnels_EventScript_Dig_37
# 48 "data/maps/TiksiTunnels/scripts.pory"
	case 7, TiksiTunnels_EventScript_Dig_38
# 49 "data/maps/TiksiTunnels/scripts.pory"
	case 8, TiksiTunnels_EventScript_Dig_39
# 50 "data/maps/TiksiTunnels/scripts.pory"
	case 9, TiksiTunnels_EventScript_Dig_40
# 51 "data/maps/TiksiTunnels/scripts.pory"
	case 10, TiksiTunnels_EventScript_Dig_41
TiksiTunnels_EventScript_Dig_4:
# 54 "data/maps/TiksiTunnels/scripts.pory"
	playse SE_M_ROCK_THROW
# 55 "data/maps/TiksiTunnels/scripts.pory"
	applymovement VAR_LAST_TALKED, TiksiTunnels_EventScript_Dig_Movement_0
# 56 "data/maps/TiksiTunnels/scripts.pory"
	waitmovement 0
# 57 "data/maps/TiksiTunnels/scripts.pory"
	removeobject VAR_LAST_TALKED
# 58 "data/maps/TiksiTunnels/scripts.pory"
	giveitem VAR_0x8006
# 59 "data/maps/TiksiTunnels/scripts.pory"
	release
	return

TiksiTunnels_EventScript_Dig_2:
# 8 "data/maps/TiksiTunnels/scripts.pory"
	closemessage
# 9 "data/maps/TiksiTunnels/scripts.pory"
	release
	end

TiksiTunnels_EventScript_Dig_5:
# 15 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_HARD_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_6:
# 17 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_EVERSTONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_7:
# 19 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_FIRE_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_8:
# 21 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_WATER_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_9:
# 23 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_THUNDER_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_10:
# 25 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_MOON_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_11:
# 27 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_SUN_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_12:
# 29 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_DUSK_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_13:
# 31 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_DAWN_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_14:
# 33 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_SHINY_STONE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_15:
# 35 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_NUGGET
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_16:
# 37 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_STAR_PIECE
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_31:
# 41 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_HELIX_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_32:
# 42 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_DOME_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_33:
# 43 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_OLD_AMBER
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_34:
# 44 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_ROOT_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_35:
# 45 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_CLAW_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_36:
# 46 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_SKULL_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_37:
# 47 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_ARMOR_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_38:
# 48 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_COVER_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_39:
# 49 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_PLUME_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_40:
# 50 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_JAW_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4

TiksiTunnels_EventScript_Dig_41:
# 51 "data/maps/TiksiTunnels/scripts.pory"
	setvar VAR_0x8006, ITEM_SAIL_FOSSIL
	goto TiksiTunnels_EventScript_Dig_4


TiksiTunnels_EventScript_Digger::
# 63 "data/maps/TiksiTunnels/scripts.pory"
	lock
# 64 "data/maps/TiksiTunnels/scripts.pory"
	faceplayer
# 65 "data/maps/TiksiTunnels/scripts.pory"
	msgbox TiksiTunnels_EventScript_Digger_Text_0
# 66 "data/maps/TiksiTunnels/scripts.pory"
	msgbox TiksiTunnels_EventScript_Digger_Text_1
# 67 "data/maps/TiksiTunnels/scripts.pory"
	release
	return


TiksiTunnels_EventScript_Gorm::
# 71 "data/maps/TiksiTunnels/scripts.pory"
	trainerbattle_single TRAINER_GORM, TiksiTunnels_Text_GormIntro, TiksiTunnels_Text_GormDefeat
# 72 "data/maps/TiksiTunnels/scripts.pory"
	msgbox TiksiTunnels_Text_GormPost, MSGBOX_AUTOCLOSE
	return


TiksiTunnels_EventScript_Halvar::
# 88 "data/maps/TiksiTunnels/scripts.pory"
	trainerbattle_single TRAINER_HALVAR, TiksiTunnels_Text_HalvarIntro, TiksiTunnels_Text_HalvarDefeat
# 89 "data/maps/TiksiTunnels/scripts.pory"
	msgbox TiksiTunnels_Text_HalvarPost, MSGBOX_AUTOCLOSE
	return


TiksiTunnels_EventScript_Yrsa::
# 105 "data/maps/TiksiTunnels/scripts.pory"
	trainerbattle_single TRAINER_YRSA, TiksiTunnels_Text_YrsaIntro, TiksiTunnels_Text_YrsaDefeat
# 106 "data/maps/TiksiTunnels/scripts.pory"
	msgbox TiksiTunnels_Text_YrsaPost, MSGBOX_AUTOCLOSE
	return


TiksiTunnels_EventScript_Oddny::
# 122 "data/maps/TiksiTunnels/scripts.pory"
	trainerbattle_single TRAINER_ODDNY, TiksiTunnels_Text_OddnyIntro, TiksiTunnels_Text_OddnyDefeat
# 123 "data/maps/TiksiTunnels/scripts.pory"
	msgbox TiksiTunnels_Text_OddnyPost, MSGBOX_AUTOCLOSE
	return


# 55 "data/maps/TiksiTunnels/scripts.pory"
TiksiTunnels_EventScript_Dig_Movement_0:
# 55 "data/maps/TiksiTunnels/scripts.pory"
	rock_smash_break
	step_end

TiksiTunnels_EventScript_Dig_Text_0:
# 6 "data/maps/TiksiTunnels/scripts.pory"
	.string "The rock's soft here, and there's\n"
	.string "something shining in the crack. Dig it\l"
	.string "out?$"

TiksiTunnels_EventScript_Digger_Text_0:
# 65 "data/maps/TiksiTunnels/scripts.pory"
	.string "Lost, Outsider? Good. That's how you\n"
	.string "find things.\p"
	.string "My people dug these in the war, so that\n"
	.string "Tiksi could walk from end to end without\l"
	.string "showing its head. Then the mountain\l"
	.string "shut them. When the storm stopped, it\l"
	.string "let go.$"

TiksiTunnels_EventScript_Digger_Text_1:
# 66 "data/maps/TiksiTunnels/scripts.pory"
	.string "North and west, you come up by Drake\n"
	.string "Base Camp. North and east is Tanglyn.\l"
	.string "Ube City is close, down to the\l"
	.string "south-west, and Furong's the long one,\l"
	.string "right down in the south-east.\p"
	.string "Soft rocks grow back overnight. If you\n"
	.string "dig out something with a face on it,\l"
	.string "they say Silph Co. in Ube can wake it up.$"

TiksiTunnels_Text_GormIntro::
# 75 "data/maps/TiksiTunnels/scripts.pory"
	.string "Shh! Hear that? No? That's forty\n"
	.string "fathoms of rock not falling on us,\l"
	.string "Outsider. Lovely. Let's shake it!$"

TiksiTunnels_Text_GormDefeat::
# 79 "data/maps/TiksiTunnels/scripts.pory"
	.string "It held! I told you it would hold!$"

TiksiTunnels_Text_GormPost::
# 83 "data/maps/TiksiTunnels/scripts.pory"
	.string "I've eaten my dinner down here every\n"
	.string "day since the doors opened. My wife\l"
	.string "says she's noticed.$"

TiksiTunnels_Text_HalvarIntro::
# 92 "data/maps/TiksiTunnels/scripts.pory"
	.string "Bones! Old bones! Everything in my bag\n"
	.string "was dead for a hundred million years,\l"
	.string "Outsider, and it's cross about it.$"

TiksiTunnels_Text_HalvarDefeat::
# 96 "data/maps/TiksiTunnels/scripts.pory"
	.string "Back to sleep, all of you.$"

TiksiTunnels_Text_HalvarPost::
# 100 "data/maps/TiksiTunnels/scripts.pory"
	.string "I never dig where somebody else is\n"
	.string "digging. It's manners. Also, they throw\l"
	.string "things.$"

TiksiTunnels_Text_YrsaIntro::
# 109 "data/maps/TiksiTunnels/scripts.pory"
	.string "The soldiers who dug this never all came\n"
	.string "up, you know. I've been counting them.\l"
	.string "Are you one?$"

TiksiTunnels_Text_YrsaDefeat::
# 113 "data/maps/TiksiTunnels/scripts.pory"
	.string "No. You're much too warm.$"

TiksiTunnels_Text_YrsaPost::
# 117 "data/maps/TiksiTunnels/scripts.pory"
	.string "Two hundred and six went down. Two\n"
	.string "hundred and five came out. I talk to the\l"
	.string "other one. He says you battle well,\l"
	.string "Outsider.$"

TiksiTunnels_Text_OddnyIntro::
# 126 "data/maps/TiksiTunnels/scripts.pory"
	.string "I can feel the sea through this wall,\n"
	.string "and the mountain through that one.\l"
	.string "Between the two of them they've taught\l"
	.string "me patience. Come on, then.$"

TiksiTunnels_Text_OddnyDefeat::
# 130 "data/maps/TiksiTunnels/scripts.pory"
	.string "Not enough of it.$"

TiksiTunnels_Text_OddnyPost::
# 134 "data/maps/TiksiTunnels/scripts.pory"
	.string "Salt keeps, Outsider. Anger doesn't. My\n"
	.string "mother said that, and then she hit me\l"
	.string "with a ladle.$"
