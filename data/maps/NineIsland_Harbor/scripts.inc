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
	call SeviiFerry_EventScript_CheckEight
# 8 "data/maps/NineIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, NineIsland_Harbor_EventScript_SailorEight
# 9 "data/maps/NineIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 10 "data/maps/NineIsland_Harbor/scripts.pory"
	waitmessage
# 11 "data/maps/NineIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_Stay_Option
# 12 "data/maps/NineIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 13 "data/maps/NineIsland_Harbor/scripts.pory"
	case 0, NineIsland_Harbor_EventScript_ToOneIsland
# 14 "data/maps/NineIsland_Harbor/scripts.pory"
	case 1, NineIsland_Harbor_EventScript_ToTwoIsland
# 15 "data/maps/NineIsland_Harbor/scripts.pory"
	case 2, NineIsland_Harbor_EventScript_ToThreeIsland
# 16 "data/maps/NineIsland_Harbor/scripts.pory"
	case 3, NineIsland_Harbor_EventScript_ToFourIsland
# 17 "data/maps/NineIsland_Harbor/scripts.pory"
	case 4, NineIsland_Harbor_EventScript_ToFiveIsland
# 18 "data/maps/NineIsland_Harbor/scripts.pory"
	case 5, NineIsland_Harbor_EventScript_ToSixIsland
# 19 "data/maps/NineIsland_Harbor/scripts.pory"
	case 6, NineIsland_Harbor_EventScript_ToSevenIsland
# 20 "data/maps/NineIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 21 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 22 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 23 "data/maps/NineIsland_Harbor/scripts.pory"

# 24 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToOneIsland::
# 25 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 26 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 27 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 28 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_ONE_ISLAND_HARBOR, 8, 4
# 29 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 30 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 31 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 32 "data/maps/NineIsland_Harbor/scripts.pory"

# 33 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToTwoIsland::
# 34 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 35 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 36 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 37 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 38 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 39 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 40 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 41 "data/maps/NineIsland_Harbor/scripts.pory"

# 42 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToThreeIsland::
# 43 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 44 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 45 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 46 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 47 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 48 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 49 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 50 "data/maps/NineIsland_Harbor/scripts.pory"

# 51 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToFourIsland::
# 52 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 53 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 54 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 55 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 56 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 57 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 58 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 59 "data/maps/NineIsland_Harbor/scripts.pory"

# 60 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToFiveIsland::
# 61 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 62 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 63 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 64 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 65 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 66 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 67 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 68 "data/maps/NineIsland_Harbor/scripts.pory"

# 69 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToSixIsland::
# 70 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 71 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 72 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 73 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 74 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 75 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 76 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 77 "data/maps/NineIsland_Harbor/scripts.pory"

# 78 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToSevenIsland::
# 79 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 80 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 81 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 82 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_SEVEN_ISLAND_HARBOR, 8, 4
# 83 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 84 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 85 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 86 "data/maps/NineIsland_Harbor/scripts.pory"

# 87 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_SailorEight::
# 88 "data/maps/NineIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 89 "data/maps/NineIsland_Harbor/scripts.pory"
	waitmessage
# 90 "data/maps/NineIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_EightIsland, SeviiFerry_Text_Stay_Option
# 91 "data/maps/NineIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 92 "data/maps/NineIsland_Harbor/scripts.pory"
	case 0, NineIsland_Harbor_EventScript_ToOneIsland
# 93 "data/maps/NineIsland_Harbor/scripts.pory"
	case 1, NineIsland_Harbor_EventScript_ToTwoIsland
# 94 "data/maps/NineIsland_Harbor/scripts.pory"
	case 2, NineIsland_Harbor_EventScript_ToThreeIsland
# 95 "data/maps/NineIsland_Harbor/scripts.pory"
	case 3, NineIsland_Harbor_EventScript_ToFourIsland
# 96 "data/maps/NineIsland_Harbor/scripts.pory"
	case 4, NineIsland_Harbor_EventScript_ToFiveIsland
# 97 "data/maps/NineIsland_Harbor/scripts.pory"
	case 5, NineIsland_Harbor_EventScript_ToSixIsland
# 98 "data/maps/NineIsland_Harbor/scripts.pory"
	case 6, NineIsland_Harbor_EventScript_ToSevenIsland
# 99 "data/maps/NineIsland_Harbor/scripts.pory"
	case 7, NineIsland_Harbor_EventScript_ToEightIsland
# 100 "data/maps/NineIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 101 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 102 "data/maps/NineIsland_Harbor/scripts.pory"
	end
# 103 "data/maps/NineIsland_Harbor/scripts.pory"

# 104 "data/maps/NineIsland_Harbor/scripts.pory"
NineIsland_Harbor_EventScript_ToEightIsland::
# 105 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_NINE_ISLAND_HARBOR_BOAT
# 106 "data/maps/NineIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_NINE_ISLAND_HARBOR_SAILOR
# 107 "data/maps/NineIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 108 "data/maps/NineIsland_Harbor/scripts.pory"
	warp MAP_EIGHT_ISLAND_HARBOR, 8, 4
# 109 "data/maps/NineIsland_Harbor/scripts.pory"
	waitstate
# 110 "data/maps/NineIsland_Harbor/scripts.pory"
	release
# 111 "data/maps/NineIsland_Harbor/scripts.pory"
	end
