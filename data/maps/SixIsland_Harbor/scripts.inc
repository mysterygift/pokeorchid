SixIsland_Harbor_MapScripts::
	.byte 0


# 3 "data/maps/SixIsland_Harbor/scripts.pory"

# 4 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_Sailor::
# 5 "data/maps/SixIsland_Harbor/scripts.pory"
	lock
# 6 "data/maps/SixIsland_Harbor/scripts.pory"
	faceplayer
# 7 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_CheckEight
# 8 "data/maps/SixIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, SixIsland_Harbor_EventScript_SailorEight
# 9 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_CheckNine
# 10 "data/maps/SixIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, SixIsland_Harbor_EventScript_SailorNine
# 11 "data/maps/SixIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 12 "data/maps/SixIsland_Harbor/scripts.pory"
	waitmessage
# 13 "data/maps/SixIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_Stay_Option
# 14 "data/maps/SixIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 15 "data/maps/SixIsland_Harbor/scripts.pory"
	case 0, SixIsland_Harbor_EventScript_ToSevenIsland
# 16 "data/maps/SixIsland_Harbor/scripts.pory"
	case 1, SixIsland_Harbor_EventScript_ToOneIsland
# 17 "data/maps/SixIsland_Harbor/scripts.pory"
	case 2, SixIsland_Harbor_EventScript_ToTwoIsland
# 18 "data/maps/SixIsland_Harbor/scripts.pory"
	case 3, SixIsland_Harbor_EventScript_ToThreeIsland
# 19 "data/maps/SixIsland_Harbor/scripts.pory"
	case 4, SixIsland_Harbor_EventScript_ToFourIsland
# 20 "data/maps/SixIsland_Harbor/scripts.pory"
	case 5, SixIsland_Harbor_EventScript_ToFiveIsland
# 21 "data/maps/SixIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 22 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 23 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 24 "data/maps/SixIsland_Harbor/scripts.pory"

# 25 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_SailorNine::
# 26 "data/maps/SixIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 27 "data/maps/SixIsland_Harbor/scripts.pory"
	waitmessage
# 28 "data/maps/SixIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_NineIsland, SeviiFerry_Text_Stay_Option
# 29 "data/maps/SixIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 30 "data/maps/SixIsland_Harbor/scripts.pory"
	case 0, SixIsland_Harbor_EventScript_ToSevenIsland
# 31 "data/maps/SixIsland_Harbor/scripts.pory"
	case 1, SixIsland_Harbor_EventScript_ToOneIsland
# 32 "data/maps/SixIsland_Harbor/scripts.pory"
	case 2, SixIsland_Harbor_EventScript_ToTwoIsland
# 33 "data/maps/SixIsland_Harbor/scripts.pory"
	case 3, SixIsland_Harbor_EventScript_ToThreeIsland
# 34 "data/maps/SixIsland_Harbor/scripts.pory"
	case 4, SixIsland_Harbor_EventScript_ToFourIsland
# 35 "data/maps/SixIsland_Harbor/scripts.pory"
	case 5, SixIsland_Harbor_EventScript_ToFiveIsland
# 36 "data/maps/SixIsland_Harbor/scripts.pory"
	case 6, SixIsland_Harbor_EventScript_ToNineIsland
# 37 "data/maps/SixIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 38 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 39 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 40 "data/maps/SixIsland_Harbor/scripts.pory"

# 41 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_ToNineIsland::
# 42 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SIX_ISLAND_HARBOR_BOAT
# 43 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SIX_ISLAND_HARBOR_SAILOR
# 44 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 45 "data/maps/SixIsland_Harbor/scripts.pory"
	warp MAP_NINE_ISLAND_HARBOR, 8, 4
# 46 "data/maps/SixIsland_Harbor/scripts.pory"
	waitstate
# 47 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 48 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 49 "data/maps/SixIsland_Harbor/scripts.pory"

# 50 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_ToSevenIsland::
# 51 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SIX_ISLAND_HARBOR_BOAT
# 52 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SIX_ISLAND_HARBOR_SAILOR
# 53 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 54 "data/maps/SixIsland_Harbor/scripts.pory"
	warp MAP_SEVEN_ISLAND_HARBOR, 8, 4
# 55 "data/maps/SixIsland_Harbor/scripts.pory"
	waitstate
# 56 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 57 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 58 "data/maps/SixIsland_Harbor/scripts.pory"

# 59 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_ToOneIsland::
# 60 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SIX_ISLAND_HARBOR_BOAT
# 61 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SIX_ISLAND_HARBOR_SAILOR
# 62 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 63 "data/maps/SixIsland_Harbor/scripts.pory"
	warp MAP_ONE_ISLAND_HARBOR, 8, 4
# 64 "data/maps/SixIsland_Harbor/scripts.pory"
	waitstate
# 65 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 66 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 67 "data/maps/SixIsland_Harbor/scripts.pory"

# 68 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_ToTwoIsland::
# 69 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SIX_ISLAND_HARBOR_BOAT
# 70 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SIX_ISLAND_HARBOR_SAILOR
# 71 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 72 "data/maps/SixIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 73 "data/maps/SixIsland_Harbor/scripts.pory"
	waitstate
# 74 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 75 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 76 "data/maps/SixIsland_Harbor/scripts.pory"

# 77 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_ToThreeIsland::
# 78 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SIX_ISLAND_HARBOR_BOAT
# 79 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SIX_ISLAND_HARBOR_SAILOR
# 80 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 81 "data/maps/SixIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 82 "data/maps/SixIsland_Harbor/scripts.pory"
	waitstate
# 83 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 84 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 85 "data/maps/SixIsland_Harbor/scripts.pory"

# 86 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_ToFourIsland::
# 87 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SIX_ISLAND_HARBOR_BOAT
# 88 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SIX_ISLAND_HARBOR_SAILOR
# 89 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 90 "data/maps/SixIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 91 "data/maps/SixIsland_Harbor/scripts.pory"
	waitstate
# 92 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 93 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 94 "data/maps/SixIsland_Harbor/scripts.pory"

# 95 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_ToFiveIsland::
# 96 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SIX_ISLAND_HARBOR_BOAT
# 97 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SIX_ISLAND_HARBOR_SAILOR
# 98 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 99 "data/maps/SixIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 100 "data/maps/SixIsland_Harbor/scripts.pory"
	waitstate
# 101 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 102 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 103 "data/maps/SixIsland_Harbor/scripts.pory"

# 104 "data/maps/SixIsland_Harbor/scripts.pory"

# 105 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_SailorEight::
# 106 "data/maps/SixIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 107 "data/maps/SixIsland_Harbor/scripts.pory"
	waitmessage
# 108 "data/maps/SixIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_NineIsland, SeviiFerry_Text_EightIsland, SeviiFerry_Text_Stay_Option
# 109 "data/maps/SixIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 110 "data/maps/SixIsland_Harbor/scripts.pory"
	case 0, SixIsland_Harbor_EventScript_ToSevenIsland
# 111 "data/maps/SixIsland_Harbor/scripts.pory"
	case 1, SixIsland_Harbor_EventScript_ToOneIsland
# 112 "data/maps/SixIsland_Harbor/scripts.pory"
	case 2, SixIsland_Harbor_EventScript_ToTwoIsland
# 113 "data/maps/SixIsland_Harbor/scripts.pory"
	case 3, SixIsland_Harbor_EventScript_ToThreeIsland
# 114 "data/maps/SixIsland_Harbor/scripts.pory"
	case 4, SixIsland_Harbor_EventScript_ToFourIsland
# 115 "data/maps/SixIsland_Harbor/scripts.pory"
	case 5, SixIsland_Harbor_EventScript_ToFiveIsland
# 116 "data/maps/SixIsland_Harbor/scripts.pory"
	case 6, SixIsland_Harbor_EventScript_ToNineIsland
# 117 "data/maps/SixIsland_Harbor/scripts.pory"
	case 7, SixIsland_Harbor_EventScript_ToEightIsland
# 118 "data/maps/SixIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 119 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 120 "data/maps/SixIsland_Harbor/scripts.pory"
	end
# 121 "data/maps/SixIsland_Harbor/scripts.pory"

# 122 "data/maps/SixIsland_Harbor/scripts.pory"
SixIsland_Harbor_EventScript_ToEightIsland::
# 123 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SIX_ISLAND_HARBOR_BOAT
# 124 "data/maps/SixIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SIX_ISLAND_HARBOR_SAILOR
# 125 "data/maps/SixIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 126 "data/maps/SixIsland_Harbor/scripts.pory"
	warp MAP_EIGHT_ISLAND_HARBOR, 8, 4
# 127 "data/maps/SixIsland_Harbor/scripts.pory"
	waitstate
# 128 "data/maps/SixIsland_Harbor/scripts.pory"
	release
# 129 "data/maps/SixIsland_Harbor/scripts.pory"
	end
