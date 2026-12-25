SevenIsland_Harbor_MapScripts::
	.byte 0


# 3 "data/maps/SevenIsland_Harbor/scripts.pory"

# 4 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_Sailor::
# 5 "data/maps/SevenIsland_Harbor/scripts.pory"
	lock
# 6 "data/maps/SevenIsland_Harbor/scripts.pory"
	faceplayer
# 7 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_CheckEight
# 8 "data/maps/SevenIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, SevenIsland_Harbor_EventScript_SailorEight
# 9 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_CheckNine
# 10 "data/maps/SevenIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, SevenIsland_Harbor_EventScript_SailorNine
# 11 "data/maps/SevenIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 12 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitmessage
# 13 "data/maps/SevenIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_SixIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_Stay_Option
# 14 "data/maps/SevenIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 15 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 0, SevenIsland_Harbor_EventScript_ToSixIsland
# 16 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 1, SevenIsland_Harbor_EventScript_ToOneIsland
# 17 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 2, SevenIsland_Harbor_EventScript_ToTwoIsland
# 18 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 3, SevenIsland_Harbor_EventScript_ToThreeIsland
# 19 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 4, SevenIsland_Harbor_EventScript_ToFourIsland
# 20 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 5, SevenIsland_Harbor_EventScript_ToFiveIsland
# 21 "data/maps/SevenIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 22 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 23 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 24 "data/maps/SevenIsland_Harbor/scripts.pory"

# 25 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_SailorNine::
# 26 "data/maps/SevenIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 27 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitmessage
# 28 "data/maps/SevenIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_SixIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_NineIsland, SeviiFerry_Text_Stay_Option
# 29 "data/maps/SevenIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 30 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 0, SevenIsland_Harbor_EventScript_ToSixIsland
# 31 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 1, SevenIsland_Harbor_EventScript_ToOneIsland
# 32 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 2, SevenIsland_Harbor_EventScript_ToTwoIsland
# 33 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 3, SevenIsland_Harbor_EventScript_ToThreeIsland
# 34 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 4, SevenIsland_Harbor_EventScript_ToFourIsland
# 35 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 5, SevenIsland_Harbor_EventScript_ToFiveIsland
# 36 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 6, SevenIsland_Harbor_EventScript_ToNineIsland
# 37 "data/maps/SevenIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 38 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 39 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 40 "data/maps/SevenIsland_Harbor/scripts.pory"

# 41 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToNineIsland::
# 42 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 43 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 44 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 45 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_NINE_ISLAND_HARBOR, 8, 4
# 46 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 47 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 48 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 49 "data/maps/SevenIsland_Harbor/scripts.pory"

# 50 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToSixIsland::
# 51 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 52 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 53 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 54 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 55 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 56 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 57 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 58 "data/maps/SevenIsland_Harbor/scripts.pory"

# 59 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToOneIsland::
# 60 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 61 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 62 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 63 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_ONE_ISLAND_HARBOR, 8, 4
# 64 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 65 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 66 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 67 "data/maps/SevenIsland_Harbor/scripts.pory"

# 68 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToTwoIsland::
# 69 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 70 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 71 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 72 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 73 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 74 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 75 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 76 "data/maps/SevenIsland_Harbor/scripts.pory"

# 77 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToThreeIsland::
# 78 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 79 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 80 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 81 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 82 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 83 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 84 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 85 "data/maps/SevenIsland_Harbor/scripts.pory"

# 86 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToFourIsland::
# 87 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 88 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 89 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 90 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 91 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 92 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 93 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 94 "data/maps/SevenIsland_Harbor/scripts.pory"

# 95 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToFiveIsland::
# 96 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 97 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 98 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 99 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 100 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 101 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 102 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 103 "data/maps/SevenIsland_Harbor/scripts.pory"

# 104 "data/maps/SevenIsland_Harbor/scripts.pory"

# 105 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_SailorEight::
# 106 "data/maps/SevenIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 107 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitmessage
# 108 "data/maps/SevenIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_SixIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_NineIsland, SeviiFerry_Text_EightIsland, SeviiFerry_Text_Stay_Option
# 109 "data/maps/SevenIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 110 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 0, SevenIsland_Harbor_EventScript_ToSixIsland
# 111 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 1, SevenIsland_Harbor_EventScript_ToOneIsland
# 112 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 2, SevenIsland_Harbor_EventScript_ToTwoIsland
# 113 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 3, SevenIsland_Harbor_EventScript_ToThreeIsland
# 114 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 4, SevenIsland_Harbor_EventScript_ToFourIsland
# 115 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 5, SevenIsland_Harbor_EventScript_ToFiveIsland
# 116 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 6, SevenIsland_Harbor_EventScript_ToNineIsland
# 117 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 7, SevenIsland_Harbor_EventScript_ToEightIsland
# 118 "data/maps/SevenIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 119 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 120 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 121 "data/maps/SevenIsland_Harbor/scripts.pory"

# 122 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToEightIsland::
# 123 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 124 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 125 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 126 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_EIGHT_ISLAND_HARBOR, 8, 4
# 127 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 128 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 129 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
