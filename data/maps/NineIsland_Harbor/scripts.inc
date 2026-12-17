NineIsland_Harbor_MapScripts::
	.byte 0


# 3 "data/maps/NineIsland_Harbor/scripts.pory"

# 4 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_Sailor::
# 5 "data/maps/NineIsland_Harbor/scripts.pory"
	lock
# 6 "data/maps/NineIsland_Harbor/scripts.pory"
	faceplayer
# 7 "data/maps/NineIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 8 "data/maps/NineIsland_Harbor/scripts.pory"
	waitmessage
# 9 "data/maps/NineIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_Stay_Option
# 10 "data/maps/NineIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 11 "data/maps/NineIsland_Harbor/scripts.pory"
	case 0, NineIsland_Harbor_EventScript_ToOneIsland
# 12 "data/maps/NineIsland_Harbor/scripts.pory"
	case 1, NineIsland_Harbor_EventScript_ToTwoIsland
# 13 "data/maps/NineIsland_Harbor/scripts.pory"
	case 2, NineIsland_Harbor_EventScript_ToThreeIsland
# 14 "data/maps/NineIsland_Harbor/scripts.pory"
	case 3, NineIsland_Harbor_EventScript_ToFourIsland
# 15 "data/maps/NineIsland_Harbor/scripts.pory"
	case 4, NineIsland_Harbor_EventScript_ToFiveIsland
# 16 "data/maps/NineIsland_Harbor/scripts.pory"
	case 5, NineIsland_Harbor_EventScript_ToSixIsland
# 17 "data/maps/NineIsland_Harbor/scripts.pory"
	case 6, NineIsland_Harbor_EventScript_ToSevenIsland
# 18 "data/maps/NineIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 19 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 20 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 21 "data/maps/NineIsland_Harbor/scripts.pory"

# 22 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToOneIsland::
# 23 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 24 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 25 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 26 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_ONE_ISLAND_HARBOR, 8, 4
# 27 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 28 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 29 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 30 "data/maps/NineIsland_Harbor/scripts.pory"

# 31 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToTwoIsland::
# 32 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 33 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 34 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 35 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 36 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 37 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 38 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 39 "data/maps/NineIsland_Harbor/scripts.pory"

# 40 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToThreeIsland::
# 41 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 42 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 43 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 44 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 45 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 46 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 47 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 48 "data/maps/NineIsland_Harbor/scripts.pory"

# 49 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToFourIsland::
# 50 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 51 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 52 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 53 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 54 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 55 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 56 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 57 "data/maps/NineIsland_Harbor/scripts.pory"

# 58 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToFiveIsland::
# 59 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 60 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 61 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 62 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 63 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 64 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 65 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 66 "data/maps/NineIsland_Harbor/scripts.pory"

# 67 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToSixIsland::
# 68 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 69 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 70 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 71 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 72 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 73 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 74 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 75 "data/maps/NineIsland_Harbor/scripts.pory"

# 76 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToSevenIsland::
# 77 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 78 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 79 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 80 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_SEVEN_ISLAND_HARBOR, 8, 4
# 81 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 82 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 83 "data/maps/NineIsland_Harbor/scripts.pory"
	end
