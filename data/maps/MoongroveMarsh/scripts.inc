MoongroveMarsh_MapScripts::
# 5 "data/maps/MoongroveMarsh/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MoongroveMarsh_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/MoongroveMarsh/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MoongroveMarsh_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MoongroveMarsh_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/MoongroveMarsh/scripts.pory"
	special MoongroveMarsh_ReadTide
	return

MoongroveMarsh_MapScripts_MAP_SCRIPT_ON_LOAD:
# 9 "data/maps/MoongroveMarsh/scripts.pory"
	special MoongroveMarsh_Flood
	return


MoongroveMarsh_EventScript_Boat::
# 14 "data/maps/MoongroveMarsh/scripts.pory"
	lockall
# 15 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_Boat_Text_0, MSGBOX_YESNO
# 16 "data/maps/MoongroveMarsh/scripts.pory"
	closemessage
# 17 "data/maps/MoongroveMarsh/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq MoongroveMarsh_EventScript_Boat_2
MoongroveMarsh_EventScript_Boat_1:
# 21 "data/maps/MoongroveMarsh/scripts.pory"
	releaseall
	return

MoongroveMarsh_EventScript_Boat_2:
# 18 "data/maps/MoongroveMarsh/scripts.pory"
	dofieldeffect FLDEFF_USE_SURF
# 19 "data/maps/MoongroveMarsh/scripts.pory"
	waitfieldeffect FLDEFF_USE_SURF
	goto MoongroveMarsh_EventScript_Boat_1


MoongroveMarsh_EventScript_Sign::
# 25 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


MoongroveMarsh_EventScript_TideBoard::
# 29 "data/maps/MoongroveMarsh/scripts.pory"
	lockall
# 30 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_TideBoard_Text_0, MSGBOX_DEFAULT
# 31 "data/maps/MoongroveMarsh/scripts.pory"
	goto_if_set FLAG_TEMP_MARSH_LOW_TIDE, MoongroveMarsh_EventScript_TideBoard_2
# 34 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_TideBoard_Text_2, MSGBOX_DEFAULT
MoongroveMarsh_EventScript_TideBoard_1:
# 36 "data/maps/MoongroveMarsh/scripts.pory"
	releaseall
	return

MoongroveMarsh_EventScript_TideBoard_2:
# 32 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_TideBoard_Text_1, MSGBOX_DEFAULT
	goto MoongroveMarsh_EventScript_TideBoard_1


MoongroveMarsh_EventScript_Route1::
# 40 "data/maps/MoongroveMarsh/scripts.pory"
	lock
# 41 "data/maps/MoongroveMarsh/scripts.pory"
	faceplayer
# 42 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_Route1_Text_0, MSGBOX_DEFAULT
# 43 "data/maps/MoongroveMarsh/scripts.pory"
	goto_if_set FLAG_TEMP_MARSH_LOW_TIDE, MoongroveMarsh_EventScript_Route1_2
# 46 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_Route1_Text_2, MSGBOX_DEFAULT
MoongroveMarsh_EventScript_Route1_1:
# 48 "data/maps/MoongroveMarsh/scripts.pory"
	release
	return

MoongroveMarsh_EventScript_Route1_2:
# 44 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_Route1_Text_1, MSGBOX_DEFAULT
	goto MoongroveMarsh_EventScript_Route1_1


MoongroveMarsh_EventScript_Route2::
# 52 "data/maps/MoongroveMarsh/scripts.pory"
	lock
# 53 "data/maps/MoongroveMarsh/scripts.pory"
	faceplayer
# 54 "data/maps/MoongroveMarsh/scripts.pory"
	gettimeofday
# 55 "data/maps/MoongroveMarsh/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq MoongroveMarsh_EventScript_Route2_2
# 58 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_Route2_Text_1, MSGBOX_DEFAULT
MoongroveMarsh_EventScript_Route2_1:
# 60 "data/maps/MoongroveMarsh/scripts.pory"
	release
	return

MoongroveMarsh_EventScript_Route2_2:
# 56 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_EventScript_Route2_Text_0, MSGBOX_DEFAULT
	goto MoongroveMarsh_EventScript_Route2_1


MoongroveMarsh_EventScript_Kelvin::
# 64 "data/maps/MoongroveMarsh/scripts.pory"
	trainerbattle_single TRAINER_KELVIN_MARSH, MoongroveMarsh_Text_KelvinIntro, MoongroveMarsh_Text_KelvinDefeat
# 65 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_Text_KelvinPost, MSGBOX_AUTOCLOSE
	end


MoongroveMarsh_EventScript_Suria::
# 70 "data/maps/MoongroveMarsh/scripts.pory"
	trainerbattle_single TRAINER_SURIA_MARSH, MoongroveMarsh_Text_SuriaIntro, MoongroveMarsh_Text_SuriaDefeat
# 71 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_Text_SuriaPost, MSGBOX_AUTOCLOSE
	end


MoongroveMarsh_EventScript_Bakar::
# 76 "data/maps/MoongroveMarsh/scripts.pory"
	trainerbattle_single TRAINER_BAKAR_MARSH, MoongroveMarsh_Text_BakarIntro, MoongroveMarsh_Text_BakarDefeat
# 77 "data/maps/MoongroveMarsh/scripts.pory"
	msgbox MoongroveMarsh_Text_BakarPost, MSGBOX_AUTOCLOSE
	end


MoongroveMarsh_EventScript_Boat_Text_0:
# 15 "data/maps/MoongroveMarsh/scripts.pory"
	.string "A little wooden rowboat, tied to a root.\p"
	.string "Get in?$"

MoongroveMarsh_EventScript_Sign_Text_0:
# 25 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Moongrove Marsh\p"
	.string "Please bring the boat back.$"

MoongroveMarsh_EventScript_TideBoard_Text_0:
# 30 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Tide table\p"
	.string "High water: 9 AM to 3 PM, and 9 PM to 3\n"
	.string "AM.\n"
	.string "Low water: 3 to 9, morning and evening.$"

MoongroveMarsh_EventScript_TideBoard_Text_1:
# 32 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Underneath, somebody has chalked\n"
	.string "“OUT”.$"

MoongroveMarsh_EventScript_TideBoard_Text_2:
# 34 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Underneath, somebody has chalked “IN”.$"

MoongroveMarsh_EventScript_Route1_Text_0:
# 42 "data/maps/MoongroveMarsh/scripts.pory"
	.string "The catfish here are elusive. Tork says\n"
	.string "patience is everything.$"

MoongroveMarsh_EventScript_Route1_Text_1:
# 44 "data/maps/MoongroveMarsh/scripts.pory"
	.string "The water's out, so there's mud where\n"
	.string "I'd usually row. You can walk on it, if\l"
	.string "you don't mind losing a shoe.$"

MoongroveMarsh_EventScript_Route1_Text_2:
# 46 "data/maps/MoongroveMarsh/scripts.pory"
	.string "The water's in. There are places I can\n"
	.string "only get to when it's like this, and\l"
	.string "others only when it isn't.$"

MoongroveMarsh_EventScript_Route2_Text_0:
# 56 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Listen. That's the marsh ghosts, out to\n"
	.string "play.\p"
	.string "They come and go between the willows,\n"
	.string "where the leaves hang darkest.$"

MoongroveMarsh_EventScript_Route2_Text_1:
# 58 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Come back after dark… that's when the\n"
	.string "marsh ghosts come out to play.$"

MoongroveMarsh_Text_KelvinIntro::
# 81 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Nothing's biting. You'll have to do.$"

MoongroveMarsh_Text_KelvinDefeat::
# 85 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Off the hook again.$"

MoongroveMarsh_Text_KelvinPost::
# 89 "data/maps/MoongroveMarsh/scripts.pory"
	.string "I've fished here for thirty years, and I\n"
	.string "still couldn't draw you a map.$"

MoongroveMarsh_Text_SuriaIntro::
# 93 "data/maps/MoongroveMarsh/scripts.pory"
	.string "You're a long way in. Show me you can get\n"
	.string "yourself out again.$"

MoongroveMarsh_Text_SuriaDefeat::
# 97 "data/maps/MoongroveMarsh/scripts.pory"
	.string "All right. I won't send out a search\n"
	.string "party.$"

MoongroveMarsh_Text_SuriaPost::
# 101 "data/maps/MoongroveMarsh/scripts.pory"
	.string "If you see a gap in the willows, look\n"
	.string "twice. Some of them go somewhere.$"

MoongroveMarsh_Text_BakarIntro::
# 105 "data/maps/MoongroveMarsh/scripts.pory"
	.string "I came in on foot when the water was\n"
	.string "out. Then it came back.$"

MoongroveMarsh_Text_BakarDefeat::
# 109 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Sunk!$"

MoongroveMarsh_Text_BakarPost::
# 113 "data/maps/MoongroveMarsh/scripts.pory"
	.string "Somebody lent me this boat. They didn't\n"
	.string "say which way was out.$"
