FiveIsland_MapScripts::
# 2 "data/maps/FiveIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FiveIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FiveIsland/scripts.pory"
	setflag FLAG_VISITED_FIVE_ISLAND
	return


FiveIsland_EventScript_GymNotice::
# 9 "data/maps/FiveIsland/scripts.pory"
	lockall
# 10 "data/maps/FiveIsland/scripts.pory"
	msgbox FiveIsland_EventScript_GymNotice_Text_0
# 11 "data/maps/FiveIsland/scripts.pory"
	releaseall
	end


FiveIsland_EventScript_Girl::
# 16 "data/maps/FiveIsland/scripts.pory"
	lock
# 17 "data/maps/FiveIsland/scripts.pory"
	faceplayer
# 18 "data/maps/FiveIsland/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_ge FiveIsland_EventScript_Girl_2
# 21 "data/maps/FiveIsland/scripts.pory"
	msgbox FiveIsland_EventScript_Girl_Text_1
FiveIsland_EventScript_Girl_1:
# 23 "data/maps/FiveIsland/scripts.pory"
	release
	end

FiveIsland_EventScript_Girl_2:
# 19 "data/maps/FiveIsland/scripts.pory"
	msgbox FiveIsland_EventScript_Girl_Text_0
	goto FiveIsland_EventScript_Girl_1


FiveIsland_EventScript_Fisher::
# 28 "data/maps/FiveIsland/scripts.pory"
	msgbox FiveIsland_EventScript_Fisher_Text_0, MSGBOX_NPC
	return


FiveIsland_EventScript_BugCatcher::
# 32 "data/maps/FiveIsland/scripts.pory"
	msgbox FiveIsland_EventScript_BugCatcher_Text_0, MSGBOX_NPC
	return


FiveIsland_EventScript_IslandSign::
# 36 "data/maps/FiveIsland/scripts.pory"
	msgbox FiveIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


FiveIsland_EventScript_GymNotice_Text_0:
# 10 "data/maps/FiveIsland/scripts.pory"
	.string "There's a note tied to the door handle\n"
	.string "with a bit of purple wool.\p"
	.string "“Gone after somebody. The lanterns are\n"
	.string "out, so mind the stairs. If it's urgent,\l"
	.string "ask at the Memorial Pillar. Morty”$"

FiveIsland_EventScript_Girl_Text_0:
# 19 "data/maps/FiveIsland/scripts.pory"
	.string "Morty's back! He let me hold a lantern.\n"
	.string "It tickled.$"

FiveIsland_EventScript_Girl_Text_1:
# 21 "data/maps/FiveIsland/scripts.pory"
	.string "There used to be little lights at the\n"
	.string "pillar, and now there aren't. Morty said\l"
	.string "he'd bring them home.\p"
	.string "He went out in a boat. Well, on a\n"
	.string "Drifblim. He waved.$"

FiveIsland_EventScript_Fisher_Text_0:
# 28 "data/maps/FiveIsland/scripts.pory"
	.string "Best fishing in the Sevii Islands, right\n"
	.string "here! North of us it's all rocks. They\l"
	.string "call it the Water Labyrinth.\p"
	.string "Keep going and you'll come out at\n"
	.string "Resort Gorgeous. Visitors love it. I've\l"
	.string "never been in. I'm always fishing.$"

FiveIsland_EventScript_BugCatcher_Text_0:
# 32 "data/maps/FiveIsland/scripts.pory"
	.string "The meadow's just east of here. I've\n"
	.string "seen a Heracross as big as my bag!\p"
	.string "There's an old warehouse as well. Team\n"
	.string "Rocket built it, and now it's full of\l"
	.string "punks. They're loud, but they did help\l"
	.string "me look for my net.$"

FiveIsland_EventScript_IslandSign_Text_0:
# 36 "data/maps/FiveIsland/scripts.pory"
	.string "FIVE ISLAND\n"
	.string "Chrono Island: where time stands still.\p"
	.string "East: Five Isle Meadow and the Memorial\n"
	.string "Pillar\n"
	.string "North, by sea: Resort Gorgeous and\l"
	.string "Lost Cave$"
