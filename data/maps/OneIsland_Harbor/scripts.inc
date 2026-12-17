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
	call SeviiFerry_EventScript_CheckNine
# 8 "data/maps/OneIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, OneIsland_Harbor_EventScript_SailorNine
# 9 "data/maps/OneIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 10 "data/maps/OneIsland_Harbor/scripts.pory"
	waitmessage
# 11 "data/maps/OneIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, OneIsland_Harbor_Text_OtherVoyages, SeviiFerry_Text_Stay_Option
# 12 "data/maps/OneIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 13 "data/maps/OneIsland_Harbor/scripts.pory"
	case 0, OneIsland_Harbor_EventScript_ToTwoIsland
# 14 "data/maps/OneIsland_Harbor/scripts.pory"
	case 1, OneIsland_Harbor_EventScript_ToThreeIsland
# 15 "data/maps/OneIsland_Harbor/scripts.pory"
	case 2, OneIsland_Harbor_EventScript_ToFourIsland
# 16 "data/maps/OneIsland_Harbor/scripts.pory"
	case 3, OneIsland_Harbor_EventScript_ToFiveIsland
# 17 "data/maps/OneIsland_Harbor/scripts.pory"
	case 4, OneIsland_Harbor_EventScript_ToSixIsland
# 18 "data/maps/OneIsland_Harbor/scripts.pory"
	case 5, OneIsland_Harbor_EventScript_ToSevenIsland
# 19 "data/maps/OneIsland_Harbor/scripts.pory"
	case 6, OneIsland_Harbor_EventScript_OtherVoyages
# 20 "data/maps/OneIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 21 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 22 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 23 "data/maps/OneIsland_Harbor/scripts.pory"

# 24 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_SailorNine::
# 25 "data/maps/OneIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 26 "data/maps/OneIsland_Harbor/scripts.pory"
	waitmessage
# 27 "data/maps/OneIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_NineIsland, OneIsland_Harbor_Text_OtherVoyages, SeviiFerry_Text_Stay_Option
# 28 "data/maps/OneIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 29 "data/maps/OneIsland_Harbor/scripts.pory"
	case 0, OneIsland_Harbor_EventScript_ToTwoIsland
# 30 "data/maps/OneIsland_Harbor/scripts.pory"
	case 1, OneIsland_Harbor_EventScript_ToThreeIsland
# 31 "data/maps/OneIsland_Harbor/scripts.pory"
	case 2, OneIsland_Harbor_EventScript_ToFourIsland
# 32 "data/maps/OneIsland_Harbor/scripts.pory"
	case 3, OneIsland_Harbor_EventScript_ToFiveIsland
# 33 "data/maps/OneIsland_Harbor/scripts.pory"
	case 4, OneIsland_Harbor_EventScript_ToSixIsland
# 34 "data/maps/OneIsland_Harbor/scripts.pory"
	case 5, OneIsland_Harbor_EventScript_ToSevenIsland
# 35 "data/maps/OneIsland_Harbor/scripts.pory"
	case 6, OneIsland_Harbor_EventScript_ToNineIsland
# 36 "data/maps/OneIsland_Harbor/scripts.pory"
	case 7, OneIsland_Harbor_EventScript_OtherVoyages
# 37 "data/maps/OneIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 38 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 39 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 40 "data/maps/OneIsland_Harbor/scripts.pory"

# 41 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToNineIsland::
# 42 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 43 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 44 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 45 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_NINE_ISLAND_HARBOR, 8, 4
# 46 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 47 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 48 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 49 "data/maps/OneIsland_Harbor/scripts.pory"

# 50 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_OtherVoyages::
# 51 "data/maps/OneIsland_Harbor/scripts.pory"
	goto Voyage_EventScript_SailorMenu
# 52 "data/maps/OneIsland_Harbor/scripts.pory"

# 53 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_Text_OtherVoyages:
# 54 "data/maps/OneIsland_Harbor/scripts.pory"
	.string "Wavebreak & beyond$"
# 55 "data/maps/OneIsland_Harbor/scripts.pory"

# 56 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToTwoIsland::
# 57 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 58 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 59 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 60 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 61 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 62 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 63 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 64 "data/maps/OneIsland_Harbor/scripts.pory"

# 65 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToThreeIsland::
# 66 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 67 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 68 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 69 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 70 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 71 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 72 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 73 "data/maps/OneIsland_Harbor/scripts.pory"

# 74 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToFourIsland::
# 75 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 76 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 77 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 78 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 79 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 80 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 81 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 82 "data/maps/OneIsland_Harbor/scripts.pory"

# 83 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToFiveIsland::
# 84 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 85 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 86 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 87 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 88 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 89 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 90 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 91 "data/maps/OneIsland_Harbor/scripts.pory"

# 92 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToSixIsland::
# 93 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 94 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 95 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 96 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 97 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 98 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 99 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 100 "data/maps/OneIsland_Harbor/scripts.pory"

# 101 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToSevenIsland::
# 102 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 103 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 104 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 105 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_SEVEN_ISLAND_HARBOR, 8, 4
# 106 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 107 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 108 "data/maps/OneIsland_Harbor/scripts.pory"
	end
