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
	call SeviiFerry_EventScript_CheckNine
# 8 "data/maps/SevenIsland_Harbor/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, SevenIsland_Harbor_EventScript_SailorNine
# 9 "data/maps/SevenIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 10 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitmessage
# 11 "data/maps/SevenIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_SixIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_Stay_Option
# 12 "data/maps/SevenIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 13 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 0, SevenIsland_Harbor_EventScript_ToSixIsland
# 14 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 1, SevenIsland_Harbor_EventScript_ToOneIsland
# 15 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 2, SevenIsland_Harbor_EventScript_ToTwoIsland
# 16 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 3, SevenIsland_Harbor_EventScript_ToThreeIsland
# 17 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 4, SevenIsland_Harbor_EventScript_ToFourIsland
# 18 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 5, SevenIsland_Harbor_EventScript_ToFiveIsland
# 19 "data/maps/SevenIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 20 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 21 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 22 "data/maps/SevenIsland_Harbor/scripts.pory"

# 23 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_SailorNine::
# 24 "data/maps/SevenIsland_Harbor/scripts.pory"
	message SeviiFerry_Text_WhereTo
# 25 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitmessage
# 26 "data/maps/SevenIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_SixIsland, SeviiFerry_Text_OneIsland, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_NineIsland, SeviiFerry_Text_Stay_Option
# 27 "data/maps/SevenIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 28 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 0, SevenIsland_Harbor_EventScript_ToSixIsland
# 29 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 1, SevenIsland_Harbor_EventScript_ToOneIsland
# 30 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 2, SevenIsland_Harbor_EventScript_ToTwoIsland
# 31 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 3, SevenIsland_Harbor_EventScript_ToThreeIsland
# 32 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 4, SevenIsland_Harbor_EventScript_ToFourIsland
# 33 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 5, SevenIsland_Harbor_EventScript_ToFiveIsland
# 34 "data/maps/SevenIsland_Harbor/scripts.pory"
	case 6, SevenIsland_Harbor_EventScript_ToNineIsland
# 35 "data/maps/SevenIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 36 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 37 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 38 "data/maps/SevenIsland_Harbor/scripts.pory"

# 39 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToNineIsland::
# 40 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 41 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 42 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 43 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_NINE_ISLAND_HARBOR, 8, 4
# 44 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 45 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 46 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 47 "data/maps/SevenIsland_Harbor/scripts.pory"

# 48 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToSixIsland::
# 49 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 50 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 51 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 52 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 53 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 54 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 55 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 56 "data/maps/SevenIsland_Harbor/scripts.pory"

# 57 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToOneIsland::
# 58 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 59 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 60 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 61 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_ONE_ISLAND_HARBOR, 8, 4
# 62 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 63 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 64 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 65 "data/maps/SevenIsland_Harbor/scripts.pory"

# 66 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToTwoIsland::
# 67 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 68 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 69 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 70 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 71 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 72 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 73 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 74 "data/maps/SevenIsland_Harbor/scripts.pory"

# 75 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToThreeIsland::
# 76 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 77 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 78 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 79 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 80 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 81 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 82 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 83 "data/maps/SevenIsland_Harbor/scripts.pory"

# 84 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToFourIsland::
# 85 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 86 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 87 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 88 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 89 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 90 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 91 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
# 92 "data/maps/SevenIsland_Harbor/scripts.pory"

# 93 "data/maps/SevenIsland_Harbor/scripts.pory"
SevenIsland_Harbor_EventScript_ToFiveIsland::
# 94 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_SEVEN_ISLAND_HARBOR_BOAT
# 95 "data/maps/SevenIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_SEVEN_ISLAND_HARBOR_SAILOR
# 96 "data/maps/SevenIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 97 "data/maps/SevenIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 98 "data/maps/SevenIsland_Harbor/scripts.pory"
	waitstate
# 99 "data/maps/SevenIsland_Harbor/scripts.pory"
	release
# 100 "data/maps/SevenIsland_Harbor/scripts.pory"
	end
