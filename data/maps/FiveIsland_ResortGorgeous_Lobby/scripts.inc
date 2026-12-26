FiveIsland_ResortGorgeous_Lobby_MapScripts::
# 6 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 15 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_ne FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_WEATHER
	goto_if_ge FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	return

FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	setflag FLAG_TEMP_11
	goto FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 12 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	setflag FLAG_TEMP_12
	return

FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 11 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_LAB, SEVII_LAB_OFF
	goto_if_lt FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_LOAD:
# 16 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_lt FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_LOAD_2
FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 19 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	goto_if_unset FLAG_SEVII_RESORT_ROOM, FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 17 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	setmetatile 2, 1, 0x3A3, TRUE
	goto FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_LOAD_1

FiveIsland_ResortGorgeous_Lobby_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 20 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	setmetatile 12, 1, 0x3A5, TRUE
	return


FiveIsland_ResortGorgeous_Lobby_EventScript_Desk::
# 26 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	lockall
# 27 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_WEATHER
	goto_if_ge FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_3
FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_1:
# 32 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_eq FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_7
# 34 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_ge FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_8
# 37 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_Text_3
FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_6:
# 39 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_2:
# 28 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_Text_0
# 29 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_3:
# 27 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_LAB, SEVII_LAB_OFF
	goto_if_lt FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_2
	goto FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_1

FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_7:
# 33 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_Text_1
	goto FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_6

FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_8:
# 35 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_Text_2
	goto FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_6


FiveIsland_ResortGorgeous_Lobby_EventScript_Papers::
# 44 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Papers_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_Lobby_EventScript_CellarDoor::
# 48 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_lt FiveIsland_ResortGorgeous_Lobby_EventScript_CellarDoor_2
FiveIsland_ResortGorgeous_Lobby_EventScript_CellarDoor_1:
	end

FiveIsland_ResortGorgeous_Lobby_EventScript_CellarDoor_2:
# 49 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_CellarDoor_Text_0, MSGBOX_SIGN
	goto FiveIsland_ResortGorgeous_Lobby_EventScript_CellarDoor_1


FiveIsland_ResortGorgeous_Lobby_EventScript_FreeRoomDoor::
# 55 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	goto_if_unset FLAG_SEVII_RESORT_ROOM, FiveIsland_ResortGorgeous_Lobby_EventScript_FreeRoomDoor_2
FiveIsland_ResortGorgeous_Lobby_EventScript_FreeRoomDoor_1:
	end

FiveIsland_ResortGorgeous_Lobby_EventScript_FreeRoomDoor_2:
# 56 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_FreeRoomDoor_Text_0, MSGBOX_SIGN
	goto FiveIsland_ResortGorgeous_Lobby_EventScript_FreeRoomDoor_1


FiveIsland_ResortGorgeous_Lobby_EventScript_Selphy::
# 62 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Selphy_Text_0, MSGBOX_NPC
	return


FiveIsland_ResortGorgeous_Lobby_EventScript_Guest::
# 66 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Guest_Text_0, MSGBOX_NPC
	return


FiveIsland_ResortGorgeous_Lobby_EventScript_Morty::
# 70 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	lock
# 71 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	faceplayer
# 72 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Morty_Text_0, MSGBOX_YESNO
# 73 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FiveIsland_ResortGorgeous_Lobby_EventScript_Morty_2
# 78 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	closemessage
# 79 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	playse SE_EXIT
# 80 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	warp MAP_FIVE_ISLAND_RESORT_GORGEOUS_CELLAR, 7, 11
# 81 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	waitstate
	end

FiveIsland_ResortGorgeous_Lobby_EventScript_Morty_2:
# 74 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Lobby_EventScript_Morty_Text_1
# 75 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	release
	end


FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_Text_0:
# 28 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "Good evening! You can have any room you\n"
	.string "like. You can have all of them.\p"
	.string "The guests went home on the last boat.\n"
	.string "The owner's upstairs. He says he's\l"
	.string "expecting you.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_Text_1:
# 33 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "Good evening! The gentleman by the\n"
	.string "cellar stairs isn't one of our guests,\l"
	.string "I'm afraid. He came in through the\l"
	.string "garden.\p"
	.string "He asked if I could hear crying. I told\n"
	.string "him it was the boiler. It's only towels\l"
	.string "down there!\p"
	.string "…\p"
	.string "That's what I was told to say. I've\n"
	.string "never been down.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_Text_2:
# 35 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "Welcome back to Resort Gorgeous! I'm so\n"
	.string "sorry if the rooms are cooler today.\l"
	.string "They've taken the new boiler away.\p"
	.string "At five in the morning, with a sheet\n"
	.string "over it. Nobody signed the book.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_Desk_Text_3:
# 37 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "Welcome to Resort Gorgeous! Every room\n"
	.string "has a view of the sea, and every room's\l"
	.string "warm.\p"
	.string "The owner's in the best suite, through\n"
	.string "the big doors. He likes to meet people.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_Papers_Text_0:
# 44 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "It's a price list. The sea view costs\n"
	.string "extra. There's no room without one.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_CellarDoor_Text_0:
# 49 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "“Staff only. Towels.”\p"
	.string "It's locked. The handle's as warm as a\n"
	.string "teacup.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_FreeRoomDoor_Text_0:
# 56 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "It's a guest's room, and it's locked.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_Selphy_Text_0:
# 62 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "Hello! I'm Selphy. This was my family's\n"
	.string "house. Daddy sold it last spring, and Mr.\l"
	.string "Lee kept the name, and a room for me. I'm\l"
	.string "not to call it a hotel.\p"
	.string "When I was younger I got lost in Lost\n"
	.string "Cave, and a Trainer had to come and\l"
	.string "fetch me. I was dreadful about it.\p"
	.string "I've learned it since. Look at the\n"
	.string "rocks! Twelve is north, three is east,\l"
	.string "six is south and nine is west. It's only\l"
	.string "a clock.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_Guest_Text_0:
# 66 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "I've come all the way from Vermilion for\n"
	.string "the quiet. And it is quiet! Only I keep\l"
	.string "waking at three, quite sure that\l"
	.string "somebody has said my name.$"

FiveIsland_ResortGorgeous_Lobby_EventScript_Morty_Text_0:
# 72 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "There you are.\p"
	.string "They went through this door. I don't\n"
	.string "mean they opened it.\p"
	.string "…\p"
	.string "The lady at the desk says it's towels.\n"
	.string "I've known a lot of towels.\p"
	.string "It isn't locked any more. One of them\n"
	.string "still likes me. Shall we?$"

FiveIsland_ResortGorgeous_Lobby_EventScript_Morty_Text_1:
# 74 "data/maps/FiveIsland_ResortGorgeous_Lobby/scripts.pory"
	.string "No, you're right. Let's be ready. I'll\n"
	.string "listen at the door.$"
