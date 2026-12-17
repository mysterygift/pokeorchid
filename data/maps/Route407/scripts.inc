Route407_MapScripts::
# 3 "data/maps/Route407/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, Route407_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

Route407_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/Route407/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, Route407_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

Route407_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/Route407/scripts.pory"
	setmetatile 10, 41, 0x0A9, TRUE
# 6 "data/maps/Route407/scripts.pory"
	setmetatile 10, 42, 0x091, TRUE
	return


Route407_EventScript_Sign::
# 13 "data/maps/Route407/scripts.pory"
	msgbox Route407_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route407_EventScript_Npc1::
# 17 "data/maps/Route407/scripts.pory"
	msgbox Route407_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route407_EventScript_Jory::
# 21 "data/maps/Route407/scripts.pory"
	trainerbattle_single TRAINER_JORY, Route407_Text_JoryIntro, Route407_Text_JoryDefeat
# 22 "data/maps/Route407/scripts.pory"
	msgbox Route407_Text_JoryPost, MSGBOX_AUTOCLOSE
	return


Route407_EventScript_Elke::
# 38 "data/maps/Route407/scripts.pory"
	trainerbattle_single TRAINER_ELKE, Route407_Text_ElkeIntro, Route407_Text_ElkeDefeat
# 39 "data/maps/Route407/scripts.pory"
	msgbox Route407_Text_ElkePost, MSGBOX_AUTOCLOSE
	return


Route407_EventScript_Osric::
# 55 "data/maps/Route407/scripts.pory"
	trainerbattle_single TRAINER_OSRIC, Route407_Text_OsricIntro, Route407_Text_OsricDefeat
# 56 "data/maps/Route407/scripts.pory"
	msgbox Route407_Text_OsricPost, MSGBOX_AUTOCLOSE
	return


Route407_EventScript_Casimir::
# 72 "data/maps/Route407/scripts.pory"
	trainerbattle_single TRAINER_CASIMIR, Route407_Text_CasimirIntro, Route407_Text_CasimirDefeat
# 73 "data/maps/Route407/scripts.pory"
	msgbox Route407_Text_CasimirPost, MSGBOX_AUTOCLOSE
	return


Route407_EventScript_Radek::
# 89 "data/maps/Route407/scripts.pory"
	trainerbattle_single TRAINER_RADEK, Route407_Text_RadekIntro, Route407_Text_RadekDefeat
# 90 "data/maps/Route407/scripts.pory"
	msgbox Route407_Text_RadekPost, MSGBOX_AUTOCLOSE
	return


Route407_EventScript_Sign_Text_0:
# 13 "data/maps/Route407/scripts.pory"
	.string "Route 407\n"
	.string "West: Ube City\p"
	.string "South: Route 401$"

Route407_EventScript_Npc1_Text_0:
# 17 "data/maps/Route407/scripts.pory"
	.string "Ube City's to the west, Outsider, and\n"
	.string "Furong Village is south. This road joins\l"
	.string "the two.$"

Route407_Text_JoryIntro::
# 25 "data/maps/Route407/scripts.pory"
	.string "Three nights I've camped here,\n"
	.string "Outsider. You're the first to come up\l"
	.string "the road.$"

Route407_Text_JoryDefeat::
# 29 "data/maps/Route407/scripts.pory"
	.string "You came a long way to do that.$"

Route407_Text_JoryPost::
# 33 "data/maps/Route407/scripts.pory"
	.string "That stair over the rise looks like the\n"
	.string "quick way. Thorns have grown right\l"
	.string "across the foot of it. You'd have to cut\l"
	.string "them.$"

Route407_Text_ElkeIntro::
# 42 "data/maps/Route407/scripts.pory"
	.string "Sit down, Outsider. No? A battle, then.$"

Route407_Text_ElkeDefeat::
# 46 "data/maps/Route407/scripts.pory"
	.string "You should have sat down.$"

Route407_Text_ElkePost::
# 50 "data/maps/Route407/scripts.pory"
	.string "The river comes down from a tarn up on\n"
	.string "the shelf. It's the only water I know of\l"
	.string "between here and Ube.$"

Route407_Text_OsricIntro::
# 59 "data/maps/Route407/scripts.pory"
	.string "Mind the edge, Outsider. My Golem didn't,\n"
	.string "and it's still telling people about it.$"

Route407_Text_OsricDefeat::
# 63 "data/maps/Route407/scripts.pory"
	.string "Over the edge again.$"

Route407_Text_OsricPost::
# 67 "data/maps/Route407/scripts.pory"
	.string "This rock's older than any road on it.\n"
	.string "The road goes where the rock lets it.$"

Route407_Text_CasimirIntro::
# 76 "data/maps/Route407/scripts.pory"
	.string "I trained by this tarn all through the\n"
	.string "dry months. Show me what Tosa teaches,\l"
	.string "Outsider.$"

Route407_Text_CasimirDefeat::
# 80 "data/maps/Route407/scripts.pory"
	.string "So that's what Tosa teaches.$"

Route407_Text_CasimirPost::
# 84 "data/maps/Route407/scripts.pory"
	.string "The dog by my side is the old kind, with\n"
	.string "stone in its coat. There are still a few\l"
	.string "wild ones in the grass here.$"

Route407_Text_RadekIntro::
# 93 "data/maps/Route407/scripts.pory"
	.string "I climb this road every morning, down\n"
	.string "and up again. Are you fit enough to stop\l"
	.string "me, Outsider?$"

Route407_Text_RadekDefeat::
# 97 "data/maps/Route407/scripts.pory"
	.string "Hah! I'll climb it twice tomorrow.$"

Route407_Text_RadekPost::
# 101 "data/maps/Route407/scripts.pory"
	.string "Legs first, then lungs, then fists. Mt.\n"
	.string "Drake will ask you for all three.$"
