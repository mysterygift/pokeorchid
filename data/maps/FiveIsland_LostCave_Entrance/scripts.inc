FiveIsland_LostCave_Entrance_MapScripts::
	.byte 0


FiveIsland_LostCave_EventScript_Lawson::
# 6 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	trainerbattle_single TRAINER_LAWSON, FiveIsland_LostCave_Text_LawsonIntro, FiveIsland_LostCave_Text_LawsonDefeat
# 7 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	msgbox FiveIsland_LostCave_EventScript_Lawson_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_LostCave_EventScript_Mavis::
# 20 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	trainerbattle_single TRAINER_MAVIS, FiveIsland_LostCave_Text_MavisIntro, FiveIsland_LostCave_Text_MavisDefeat
# 21 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	msgbox FiveIsland_LostCave_EventScript_Mavis_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_LostCave_EventScript_Morty::
# 35 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lock
# 36 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	faceplayer
# 37 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	msgbox FiveIsland_LostCave_EventScript_Morty_Text_0
# 38 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	msgbox FiveIsland_LostCave_EventScript_Morty_Text_1
# 39 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	msgbox FiveIsland_LostCave_EventScript_Morty_Text_2
# 40 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	setvar VAR_SEVII_FIVE, SEVII_FIVE_CAVE
# 41 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	msgbox FiveIsland_LostCave_EventScript_Morty_Text_3, MSGBOX_YESNO
# 42 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq FiveIsland_LostCave_EventScript_Morty_2
# 49 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	msgbox FiveIsland_LostCave_EventScript_Morty_Text_4
# 50 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	closemessage
# 51 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 52 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	setflag FLAG_TEMP_11
# 53 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	removeobject LOCALID_LOST_CAVE_MORTY
# 54 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	removeobject LOCALID_LOST_CAVE_WISP_1
# 55 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	removeobject LOCALID_LOST_CAVE_WISP_2
# 56 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 57 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	release
	end

FiveIsland_LostCave_EventScript_Morty_2:
# 43 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	closemessage
# 44 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_M_CONFUSE_RAY
# 45 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_RESORT_GORGEOUS, 64, 14
# 46 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_EastToRoom1::
# 63 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lockall
# 64 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_EXIT
# 65 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_LOST_CAVE_ROOM1, 2, 5
# 66 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_EastToRoom2::
# 71 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lockall
# 72 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_EXIT
# 73 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_LOST_CAVE_ROOM2, 2, 5
# 74 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_EastToRoom6::
# 79 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lockall
# 80 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_EXIT
# 81 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_LOST_CAVE_ROOM6, 2, 5
# 82 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_EastToRoom9::
# 87 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lockall
# 88 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_EXIT
# 89 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_LOST_CAVE_ROOM9, 2, 5
# 90 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_EastToRoom13::
# 95 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lockall
# 96 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_EXIT
# 97 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_LOST_CAVE_ROOM13, 2, 5
# 98 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_WestToRoom1::
# 103 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lockall
# 104 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_EXIT
# 105 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_LOST_CAVE_ROOM1, 8, 5
# 106 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_WestToRoom7::
# 111 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lockall
# 112 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_EXIT
# 113 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_LOST_CAVE_ROOM7, 8, 5
# 114 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_WestToRoom14::
# 119 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	lockall
# 120 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	playse SE_EXIT
# 121 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	warp MAP_FIVE_ISLAND_LOST_CAVE_ROOM14, 8, 5
# 122 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	waitstate
	end


FiveIsland_LostCave_EventScript_Lawson_Text_0:
# 7 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "Four doors, and three of them bring you\n"
	.string "straight back to me. I've been round\l"
	.string "nine times!\p"
	.string "There are three rocks in this room.\n"
	.string "There are twelve in the next one. I\l"
	.string "thought it was just untidy.$"

FiveIsland_LostCave_EventScript_Mavis_Text_0:
# 21 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "It isn't four o'clock. It isn't, is it?\n"
	.string "It's six, in here. It's always six, in\l"
	.string "here.$"

FiveIsland_LostCave_EventScript_Morty_Text_0:
# 37 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "…Oh. You're real.\p"
	.string "I'm sorry. I've been down here long\n"
	.string "enough to have to ask.$"

FiveIsland_LostCave_EventScript_Morty_Text_1:
# 38 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "I'm Morty. I look after the Gym on Five\n"
	.string "Island. And the ones who live at the\l"
	.string "Memorial Pillar, when they let me.\p"
	.string "Something pulled them away. I followed\n"
	.string "them this far. I think it's the last\l"
	.string "place they could hold on to.$"

FiveIsland_LostCave_EventScript_Morty_Text_2:
# 39 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "These two waited for me. The others\n"
	.string "have gone.\p"
	.string "…\p"
	.string "Put your hand on the floor. There. Do\n"
	.string "you feel that? It's a hum, and it's\l"
	.string "coming from the west. There's only one\l"
	.string "thing west of here.\p"
	.string "Resort Gorgeous. I'll meet you there, by\n"
	.string "the cellar stairs.$"

FiveIsland_LostCave_EventScript_Morty_Text_3:
# 41 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "These two know the quick way out. Would\n"
	.string "you like to come with us?$"

FiveIsland_LostCave_EventScript_Morty_Text_4:
# 49 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "Then mind how you go. If it all starts to\n"
	.string "look the same, sit down for a bit. It's\l"
	.string "only a cave.$"

FiveIsland_LostCave_Text_LawsonIntro::
# 11 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "You again! Oh. No, you're somebody else.\n"
	.string "I'm so sorry. Everybody looks like\l"
	.string "somebody, down here.$"

FiveIsland_LostCave_Text_LawsonDefeat::
# 15 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "Well, that passed the time.$"

FiveIsland_LostCave_Text_MavisIntro::
# 25 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "What time do you make it? Quick!$"

FiveIsland_LostCave_Text_MavisDefeat::
# 29 "data/maps/FiveIsland_LostCave_Entrance/scripts.pory"
	.string "Too late, whatever it is.$"
