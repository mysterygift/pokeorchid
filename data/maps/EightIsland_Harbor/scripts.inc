EightIsland_Harbor_MapScripts::
# 2 "data/maps/EightIsland_Harbor/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EightIsland_Harbor_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

EightIsland_Harbor_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 3 "data/maps/EightIsland_Harbor/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, EightIsland_Harbor_EventScript_Welcome
	.2byte 0


EightIsland_Harbor_EventScript_Welcome::
# 8 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_TEMP_1, 1
# 9 "data/maps/EightIsland_Harbor/scripts.pory"
	goto_if_set FLAG_EIGHT_HARBOR_WELCOME, EightIsland_Harbor_EventScript_Welcome_2
# 10 "data/maps/EightIsland_Harbor/scripts.pory"
	setflag FLAG_EIGHT_HARBOR_WELCOME
# 11 "data/maps/EightIsland_Harbor/scripts.pory"
	lock
# 12 "data/maps/EightIsland_Harbor/scripts.pory"
	msgbox EightIsland_Harbor_EventScript_Welcome_Text_0
# 13 "data/maps/EightIsland_Harbor/scripts.pory"
	release
	return

EightIsland_Harbor_EventScript_Welcome_2:
	end


# 16 "data/maps/EightIsland_Harbor/scripts.pory"

# 17 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_Sailor::
# 18 "data/maps/EightIsland_Harbor/scripts.pory"
	lock
# 19 "data/maps/EightIsland_Harbor/scripts.pory"
	faceplayer
# 20 "data/maps/EightIsland_Harbor/scripts.pory"
	goto EightIsland_Harbor_EventScript_Menu
# 21 "data/maps/EightIsland_Harbor/scripts.pory"

# 22 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_Menu::
# 23 "data/maps/EightIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 24 "data/maps/EightIsland_Harbor/scripts.pory"
	waitmessage
# 25 "data/maps/EightIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_NineIsland, SeviiFerry_Text_Stay_Option
# 26 "data/maps/EightIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 27 "data/maps/EightIsland_Harbor/scripts.pory"
	case 0, EightIsland_Harbor_EventScript_ToOneIsland
# 28 "data/maps/EightIsland_Harbor/scripts.pory"
	case 1, EightIsland_Harbor_EventScript_ToTwoIsland
# 29 "data/maps/EightIsland_Harbor/scripts.pory"
	case 2, EightIsland_Harbor_EventScript_ToThreeIsland
# 30 "data/maps/EightIsland_Harbor/scripts.pory"
	case 3, EightIsland_Harbor_EventScript_ToFourIsland
# 31 "data/maps/EightIsland_Harbor/scripts.pory"
	case 4, EightIsland_Harbor_EventScript_ToFiveIsland
# 32 "data/maps/EightIsland_Harbor/scripts.pory"
	case 5, EightIsland_Harbor_EventScript_ToSixIsland
# 33 "data/maps/EightIsland_Harbor/scripts.pory"
	case 6, EightIsland_Harbor_EventScript_ToSevenIsland
# 34 "data/maps/EightIsland_Harbor/scripts.pory"
	case 7, EightIsland_Harbor_EventScript_ToNineIsland
# 35 "data/maps/EightIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 36 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 37 "data/maps/EightIsland_Harbor/scripts.pory"
	end
# 38 "data/maps/EightIsland_Harbor/scripts.pory"

# 39 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_ToOneIsland::
# 40 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_EIGHT_ISLAND_HARBOR_BOAT
# 41 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_EIGHT_ISLAND_HARBOR_SAILOR
# 42 "data/maps/EightIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 43 "data/maps/EightIsland_Harbor/scripts.pory"
	warp MAP_ONE_ISLAND_HARBOR, 8, 4
# 44 "data/maps/EightIsland_Harbor/scripts.pory"
	waitstate
# 45 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 46 "data/maps/EightIsland_Harbor/scripts.pory"
	end
# 47 "data/maps/EightIsland_Harbor/scripts.pory"

# 48 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_ToTwoIsland::
# 49 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_EIGHT_ISLAND_HARBOR_BOAT
# 50 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_EIGHT_ISLAND_HARBOR_SAILOR
# 51 "data/maps/EightIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 52 "data/maps/EightIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 53 "data/maps/EightIsland_Harbor/scripts.pory"
	waitstate
# 54 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 55 "data/maps/EightIsland_Harbor/scripts.pory"
	end
# 56 "data/maps/EightIsland_Harbor/scripts.pory"

# 57 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_ToThreeIsland::
# 58 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_EIGHT_ISLAND_HARBOR_BOAT
# 59 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_EIGHT_ISLAND_HARBOR_SAILOR
# 60 "data/maps/EightIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 61 "data/maps/EightIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 62 "data/maps/EightIsland_Harbor/scripts.pory"
	waitstate
# 63 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 64 "data/maps/EightIsland_Harbor/scripts.pory"
	end
# 65 "data/maps/EightIsland_Harbor/scripts.pory"

# 66 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_ToFourIsland::
# 67 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_EIGHT_ISLAND_HARBOR_BOAT
# 68 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_EIGHT_ISLAND_HARBOR_SAILOR
# 69 "data/maps/EightIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 70 "data/maps/EightIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 71 "data/maps/EightIsland_Harbor/scripts.pory"
	waitstate
# 72 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 73 "data/maps/EightIsland_Harbor/scripts.pory"
	end
# 74 "data/maps/EightIsland_Harbor/scripts.pory"

# 75 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_ToFiveIsland::
# 76 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_EIGHT_ISLAND_HARBOR_BOAT
# 77 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_EIGHT_ISLAND_HARBOR_SAILOR
# 78 "data/maps/EightIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 79 "data/maps/EightIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 80 "data/maps/EightIsland_Harbor/scripts.pory"
	waitstate
# 81 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 82 "data/maps/EightIsland_Harbor/scripts.pory"
	end
# 83 "data/maps/EightIsland_Harbor/scripts.pory"

# 84 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_ToSixIsland::
# 85 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_EIGHT_ISLAND_HARBOR_BOAT
# 86 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_EIGHT_ISLAND_HARBOR_SAILOR
# 87 "data/maps/EightIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 88 "data/maps/EightIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 89 "data/maps/EightIsland_Harbor/scripts.pory"
	waitstate
# 90 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 91 "data/maps/EightIsland_Harbor/scripts.pory"
	end
# 92 "data/maps/EightIsland_Harbor/scripts.pory"

# 93 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_ToSevenIsland::
# 94 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_EIGHT_ISLAND_HARBOR_BOAT
# 95 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_EIGHT_ISLAND_HARBOR_SAILOR
# 96 "data/maps/EightIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 97 "data/maps/EightIsland_Harbor/scripts.pory"
	warp MAP_SEVEN_ISLAND_HARBOR, 8, 4
# 98 "data/maps/EightIsland_Harbor/scripts.pory"
	waitstate
# 99 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 100 "data/maps/EightIsland_Harbor/scripts.pory"
	end
# 101 "data/maps/EightIsland_Harbor/scripts.pory"

# 102 "data/maps/EightIsland_Harbor/scripts.pory"
EightIsland_Harbor_EventScript_ToNineIsland::
# 103 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_EIGHT_ISLAND_HARBOR_BOAT
# 104 "data/maps/EightIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_EIGHT_ISLAND_HARBOR_SAILOR
# 105 "data/maps/EightIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 106 "data/maps/EightIsland_Harbor/scripts.pory"
	warp MAP_NINE_ISLAND_HARBOR, 8, 4
# 107 "data/maps/EightIsland_Harbor/scripts.pory"
	waitstate
# 108 "data/maps/EightIsland_Harbor/scripts.pory"
	release
# 109 "data/maps/EightIsland_Harbor/scripts.pory"
	end

EightIsland_Harbor_EventScript_Welcome_Text_0:
# 12 "data/maps/EightIsland_Harbor/scripts.pory"
	.string "Here we are. Small, isn't it? It's got a\n"
	.string "Pokémon Center, a Lab full of old bones,\l"
	.string "and a fellow called Billy who'll talk your\l"
	.string "ear off.$"
