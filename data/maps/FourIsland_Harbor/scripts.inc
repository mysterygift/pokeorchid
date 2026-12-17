FourIsland_Harbor_MapScripts::
	.byte 0


# 3 "data/maps/FourIsland_Harbor/scripts.pory"

# 4 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_Sailor::
# 5 "data/maps/FourIsland_Harbor/scripts.pory"
	lock
# 6 "data/maps/FourIsland_Harbor/scripts.pory"
	faceplayer
# 7 "data/maps/FourIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_CheckNine
# 8 "data/maps/FourIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, FourIsland_Harbor_EventScript_SailorNine
# 9 "data/maps/FourIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 10 "data/maps/FourIsland_Harbor/scripts.pory"
	waitmessage
# 11 "data/maps/FourIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_Stay_Option
# 12 "data/maps/FourIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 13 "data/maps/FourIsland_Harbor/scripts.pory"
	case 0, FourIsland_Harbor_EventScript_ToFiveIsland
# 14 "data/maps/FourIsland_Harbor/scripts.pory"
	case 1, FourIsland_Harbor_EventScript_ToOneIsland
# 15 "data/maps/FourIsland_Harbor/scripts.pory"
	case 2, FourIsland_Harbor_EventScript_ToTwoIsland
# 16 "data/maps/FourIsland_Harbor/scripts.pory"
	case 3, FourIsland_Harbor_EventScript_ToThreeIsland
# 17 "data/maps/FourIsland_Harbor/scripts.pory"
	case 4, FourIsland_Harbor_EventScript_ToSixIsland
# 18 "data/maps/FourIsland_Harbor/scripts.pory"
	case 5, FourIsland_Harbor_EventScript_ToSevenIsland
# 19 "data/maps/FourIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 20 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 21 "data/maps/FourIsland_Harbor/scripts.pory"
	end
# 22 "data/maps/FourIsland_Harbor/scripts.pory"

# 23 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_SailorNine::
# 24 "data/maps/FourIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 25 "data/maps/FourIsland_Harbor/scripts.pory"
	waitmessage
# 26 "data/maps/FourIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, SeviiFerry_Text_NineIsland, SeviiFerry_Text_Stay_Option
# 27 "data/maps/FourIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 28 "data/maps/FourIsland_Harbor/scripts.pory"
	case 0, FourIsland_Harbor_EventScript_ToFiveIsland
# 29 "data/maps/FourIsland_Harbor/scripts.pory"
	case 1, FourIsland_Harbor_EventScript_ToOneIsland
# 30 "data/maps/FourIsland_Harbor/scripts.pory"
	case 2, FourIsland_Harbor_EventScript_ToTwoIsland
# 31 "data/maps/FourIsland_Harbor/scripts.pory"
	case 3, FourIsland_Harbor_EventScript_ToThreeIsland
# 32 "data/maps/FourIsland_Harbor/scripts.pory"
	case 4, FourIsland_Harbor_EventScript_ToSixIsland
# 33 "data/maps/FourIsland_Harbor/scripts.pory"
	case 5, FourIsland_Harbor_EventScript_ToSevenIsland
# 34 "data/maps/FourIsland_Harbor/scripts.pory"
	case 6, FourIsland_Harbor_EventScript_ToNineIsland
# 35 "data/maps/FourIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 36 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 37 "data/maps/FourIsland_Harbor/scripts.pory"
	end
# 38 "data/maps/FourIsland_Harbor/scripts.pory"

# 39 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_ToNineIsland::
# 40 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_FOUR_ISLAND_HARBOR_BOAT
# 41 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_FOUR_ISLAND_HARBOR_SAILOR
# 42 "data/maps/FourIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 43 "data/maps/FourIsland_Harbor/scripts.pory"
	warp MAP_NINE_ISLAND_HARBOR, 8, 4
# 44 "data/maps/FourIsland_Harbor/scripts.pory"
	waitstate
# 45 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 46 "data/maps/FourIsland_Harbor/scripts.pory"
	end
# 47 "data/maps/FourIsland_Harbor/scripts.pory"

# 48 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_ToFiveIsland::
# 49 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_FOUR_ISLAND_HARBOR_BOAT
# 50 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_FOUR_ISLAND_HARBOR_SAILOR
# 51 "data/maps/FourIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 52 "data/maps/FourIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 53 "data/maps/FourIsland_Harbor/scripts.pory"
	waitstate
# 54 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 55 "data/maps/FourIsland_Harbor/scripts.pory"
	end
# 56 "data/maps/FourIsland_Harbor/scripts.pory"

# 57 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_ToOneIsland::
# 58 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_FOUR_ISLAND_HARBOR_BOAT
# 59 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_FOUR_ISLAND_HARBOR_SAILOR
# 60 "data/maps/FourIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 61 "data/maps/FourIsland_Harbor/scripts.pory"
	warp MAP_ONE_ISLAND_HARBOR, 8, 4
# 62 "data/maps/FourIsland_Harbor/scripts.pory"
	waitstate
# 63 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 64 "data/maps/FourIsland_Harbor/scripts.pory"
	end
# 65 "data/maps/FourIsland_Harbor/scripts.pory"

# 66 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_ToTwoIsland::
# 67 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_FOUR_ISLAND_HARBOR_BOAT
# 68 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_FOUR_ISLAND_HARBOR_SAILOR
# 69 "data/maps/FourIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 70 "data/maps/FourIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 71 "data/maps/FourIsland_Harbor/scripts.pory"
	waitstate
# 72 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 73 "data/maps/FourIsland_Harbor/scripts.pory"
	end
# 74 "data/maps/FourIsland_Harbor/scripts.pory"

# 75 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_ToThreeIsland::
# 76 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_FOUR_ISLAND_HARBOR_BOAT
# 77 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_FOUR_ISLAND_HARBOR_SAILOR
# 78 "data/maps/FourIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 79 "data/maps/FourIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 80 "data/maps/FourIsland_Harbor/scripts.pory"
	waitstate
# 81 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 82 "data/maps/FourIsland_Harbor/scripts.pory"
	end
# 83 "data/maps/FourIsland_Harbor/scripts.pory"

# 84 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_ToSixIsland::
# 85 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_FOUR_ISLAND_HARBOR_BOAT
# 86 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_FOUR_ISLAND_HARBOR_SAILOR
# 87 "data/maps/FourIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 88 "data/maps/FourIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 89 "data/maps/FourIsland_Harbor/scripts.pory"
	waitstate
# 90 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 91 "data/maps/FourIsland_Harbor/scripts.pory"
	end
# 92 "data/maps/FourIsland_Harbor/scripts.pory"

# 93 "data/maps/FourIsland_Harbor/scripts.pory"
FourIsland_Harbor_EventScript_ToSevenIsland::
# 94 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_FOUR_ISLAND_HARBOR_BOAT
# 95 "data/maps/FourIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_FOUR_ISLAND_HARBOR_SAILOR
# 96 "data/maps/FourIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 97 "data/maps/FourIsland_Harbor/scripts.pory"
	warp MAP_SEVEN_ISLAND_HARBOR, 8, 4
# 98 "data/maps/FourIsland_Harbor/scripts.pory"
	waitstate
# 99 "data/maps/FourIsland_Harbor/scripts.pory"
	release
# 100 "data/maps/FourIsland_Harbor/scripts.pory"
	end
