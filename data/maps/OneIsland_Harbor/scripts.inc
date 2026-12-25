OneIsland_Harbor_MapScripts::
	.byte 0


# 3 "data/maps/OneIsland_Harbor/scripts.pory"

# 4 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_Sailor::
# 5 "data/maps/OneIsland_Harbor/scripts.pory"
	lock
# 6 "data/maps/OneIsland_Harbor/scripts.pory"
	faceplayer
# 7 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_CheckEight
# 8 "data/maps/OneIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, OneIsland_Harbor_EventScript_SailorEight
# 9 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_CheckNine
# 10 "data/maps/OneIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, OneIsland_Harbor_EventScript_SailorNine
# 11 "data/maps/OneIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 12 "data/maps/OneIsland_Harbor/scripts.pory"
	waitmessage
# 13 "data/maps/OneIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, OneIsland_Harbor_Text_OtherVoyages, SeviiFerry_Text_Stay_Option
# 14 "data/maps/OneIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 15 "data/maps/OneIsland_Harbor/scripts.pory"
	case 0, OneIsland_Harbor_EventScript_ToTwoIsland
# 16 "data/maps/OneIsland_Harbor/scripts.pory"
	case 1, OneIsland_Harbor_EventScript_ToThreeIsland
# 17 "data/maps/OneIsland_Harbor/scripts.pory"
	case 2, OneIsland_Harbor_EventScript_ToFourIsland
# 18 "data/maps/OneIsland_Harbor/scripts.pory"
	case 3, OneIsland_Harbor_EventScript_ToFiveIsland
# 19 "data/maps/OneIsland_Harbor/scripts.pory"
	case 4, OneIsland_Harbor_EventScript_ToSixIsland
# 20 "data/maps/OneIsland_Harbor/scripts.pory"
	case 5, OneIsland_Harbor_EventScript_ToSevenIsland
# 21 "data/maps/OneIsland_Harbor/scripts.pory"
	case 6, OneIsland_Harbor_EventScript_OtherVoyages
# 22 "data/maps/OneIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 23 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 24 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 25 "data/maps/OneIsland_Harbor/scripts.pory"

# 26 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_SailorNine::
# 27 "data/maps/OneIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 28 "data/maps/OneIsland_Harbor/scripts.pory"
	waitmessage
# 29 "data/maps/OneIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_NineIsland, OneIsland_Harbor_Text_OtherVoyages, SeviiFerry_Text_Stay_Option
# 30 "data/maps/OneIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 31 "data/maps/OneIsland_Harbor/scripts.pory"
	case 0, OneIsland_Harbor_EventScript_ToTwoIsland
# 32 "data/maps/OneIsland_Harbor/scripts.pory"
	case 1, OneIsland_Harbor_EventScript_ToThreeIsland
# 33 "data/maps/OneIsland_Harbor/scripts.pory"
	case 2, OneIsland_Harbor_EventScript_ToFourIsland
# 34 "data/maps/OneIsland_Harbor/scripts.pory"
	case 3, OneIsland_Harbor_EventScript_ToFiveIsland
# 35 "data/maps/OneIsland_Harbor/scripts.pory"
	case 4, OneIsland_Harbor_EventScript_ToSixIsland
# 36 "data/maps/OneIsland_Harbor/scripts.pory"
	case 5, OneIsland_Harbor_EventScript_ToSevenIsland
# 37 "data/maps/OneIsland_Harbor/scripts.pory"
	case 6, OneIsland_Harbor_EventScript_ToNineIsland
# 38 "data/maps/OneIsland_Harbor/scripts.pory"
	case 7, OneIsland_Harbor_EventScript_OtherVoyages
# 39 "data/maps/OneIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 40 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 41 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 42 "data/maps/OneIsland_Harbor/scripts.pory"

# 43 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToNineIsland::
# 44 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 45 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 46 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 47 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_NINE_ISLAND_HARBOR, 8, 4
# 48 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 49 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 50 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 51 "data/maps/OneIsland_Harbor/scripts.pory"

# 52 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_OtherVoyages::
# 53 "data/maps/OneIsland_Harbor/scripts.pory"
	goto Voyage_EventScript_SailorMenu
# 54 "data/maps/OneIsland_Harbor/scripts.pory"

# 55 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_Text_OtherVoyages:
# 56 "data/maps/OneIsland_Harbor/scripts.pory"
	.string "Wavebreak & beyond$"
# 57 "data/maps/OneIsland_Harbor/scripts.pory"

# 58 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToTwoIsland::
# 59 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 60 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 61 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 62 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 63 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 64 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 65 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 66 "data/maps/OneIsland_Harbor/scripts.pory"

# 67 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToThreeIsland::
# 68 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 69 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 70 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 71 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 72 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 73 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 74 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 75 "data/maps/OneIsland_Harbor/scripts.pory"

# 76 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToFourIsland::
# 77 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 78 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 79 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 80 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 81 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 82 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 83 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 84 "data/maps/OneIsland_Harbor/scripts.pory"

# 85 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToFiveIsland::
# 86 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 87 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 88 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 89 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 90 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 91 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 92 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 93 "data/maps/OneIsland_Harbor/scripts.pory"

# 94 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToSixIsland::
# 95 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 96 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 97 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 98 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 99 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 100 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 101 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 102 "data/maps/OneIsland_Harbor/scripts.pory"

# 103 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToSevenIsland::
# 104 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 105 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 106 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 107 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_SEVEN_ISLAND_HARBOR, 8, 4
# 108 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 109 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 110 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 111 "data/maps/OneIsland_Harbor/scripts.pory"

# 112 "data/maps/OneIsland_Harbor/scripts.pory"

# 113 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_SailorEight::
# 114 "data/maps/OneIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 115 "data/maps/OneIsland_Harbor/scripts.pory"
	waitmessage
# 116 "data/maps/OneIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_NineIsland, SeviiFerry_Text_EightIsland, SeviiFerry_Text_Stay_Option
# 117 "data/maps/OneIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 118 "data/maps/OneIsland_Harbor/scripts.pory"
	case 0, OneIsland_Harbor_EventScript_ToTwoIsland
# 119 "data/maps/OneIsland_Harbor/scripts.pory"
	case 1, OneIsland_Harbor_EventScript_ToThreeIsland
# 120 "data/maps/OneIsland_Harbor/scripts.pory"
	case 2, OneIsland_Harbor_EventScript_ToFourIsland
# 121 "data/maps/OneIsland_Harbor/scripts.pory"
	case 3, OneIsland_Harbor_EventScript_ToFiveIsland
# 122 "data/maps/OneIsland_Harbor/scripts.pory"
	case 4, OneIsland_Harbor_EventScript_ToSixIsland
# 123 "data/maps/OneIsland_Harbor/scripts.pory"
	case 5, OneIsland_Harbor_EventScript_ToSevenIsland
# 124 "data/maps/OneIsland_Harbor/scripts.pory"
	case 6, OneIsland_Harbor_EventScript_ToNineIsland
# 125 "data/maps/OneIsland_Harbor/scripts.pory"
	case 7, OneIsland_Harbor_EventScript_ToEightIsland
# 126 "data/maps/OneIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 127 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 128 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 129 "data/maps/OneIsland_Harbor/scripts.pory"

# 130 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToEightIsland::
# 131 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 132 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 133 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 134 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_EIGHT_ISLAND_HARBOR, 8, 4
# 135 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 136 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 137 "data/maps/OneIsland_Harbor/scripts.pory"
	end
