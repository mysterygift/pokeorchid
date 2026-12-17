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
	message SeviiFerry_Text_WhereTo
# 8 "data/maps/OneIsland_Harbor/scripts.pory"
	waitmessage
# 9 "data/maps/OneIsland_Harbor/scripts.pory"
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, SeviiFerry_Text_TwoIsland, SeviiFerry_Text_ThreeIsland, SeviiFerry_Text_FourIsland, SeviiFerry_Text_FiveIsland, SeviiFerry_Text_SixIsland, SeviiFerry_Text_SevenIsland, OneIsland_Harbor_Text_OtherVoyages, SeviiFerry_Text_Stay_Option
# 10 "data/maps/OneIsland_Harbor/scripts.pory"
	switch VAR_RESULT
# 11 "data/maps/OneIsland_Harbor/scripts.pory"
	case 0, OneIsland_Harbor_EventScript_ToTwoIsland
# 12 "data/maps/OneIsland_Harbor/scripts.pory"
	case 1, OneIsland_Harbor_EventScript_ToThreeIsland
# 13 "data/maps/OneIsland_Harbor/scripts.pory"
	case 2, OneIsland_Harbor_EventScript_ToFourIsland
# 14 "data/maps/OneIsland_Harbor/scripts.pory"
	case 3, OneIsland_Harbor_EventScript_ToFiveIsland
# 15 "data/maps/OneIsland_Harbor/scripts.pory"
	case 4, OneIsland_Harbor_EventScript_ToSixIsland
# 16 "data/maps/OneIsland_Harbor/scripts.pory"
	case 5, OneIsland_Harbor_EventScript_ToSevenIsland
# 17 "data/maps/OneIsland_Harbor/scripts.pory"
	case 6, OneIsland_Harbor_EventScript_OtherVoyages
# 18 "data/maps/OneIsland_Harbor/scripts.pory"
	msgbox SeviiFerry_Text_Stay, MSGBOX_DEFAULT
# 19 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 20 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 21 "data/maps/OneIsland_Harbor/scripts.pory"

# 22 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_OtherVoyages::
# 23 "data/maps/OneIsland_Harbor/scripts.pory"
	goto Voyage_EventScript_SailorMenu
# 24 "data/maps/OneIsland_Harbor/scripts.pory"

# 25 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_Text_OtherVoyages:
# 26 "data/maps/OneIsland_Harbor/scripts.pory"
	.string "Wavebreak & beyond$"
# 27 "data/maps/OneIsland_Harbor/scripts.pory"

# 28 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToTwoIsland::
# 29 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 30 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 31 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 32 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_TWO_ISLAND_HARBOR, 8, 4
# 33 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 34 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 35 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 36 "data/maps/OneIsland_Harbor/scripts.pory"

# 37 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToThreeIsland::
# 38 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 39 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 40 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 41 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_THREE_ISLAND_HARBOR, 8, 4
# 42 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 43 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 44 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 45 "data/maps/OneIsland_Harbor/scripts.pory"

# 46 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToFourIsland::
# 47 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 48 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 49 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 50 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_FOUR_ISLAND_HARBOR, 8, 4
# 51 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 52 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 53 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 54 "data/maps/OneIsland_Harbor/scripts.pory"

# 55 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToFiveIsland::
# 56 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 57 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 58 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 59 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_FIVE_ISLAND_HARBOR, 8, 4
# 60 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 61 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 62 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 63 "data/maps/OneIsland_Harbor/scripts.pory"

# 64 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToSixIsland::
# 65 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 66 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 67 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 68 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_SIX_ISLAND_HARBOR, 8, 4
# 69 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 70 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 71 "data/maps/OneIsland_Harbor/scripts.pory"
	end
# 72 "data/maps/OneIsland_Harbor/scripts.pory"

# 73 "data/maps/OneIsland_Harbor/scripts.pory"
OneIsland_Harbor_EventScript_ToSevenIsland::
# 74 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8004, LOCALID_ONE_ISLAND_HARBOR_BOAT
# 75 "data/maps/OneIsland_Harbor/scripts.pory"
	setvar VAR_0x8005, LOCALID_ONE_ISLAND_HARBOR_SAILOR
# 76 "data/maps/OneIsland_Harbor/scripts.pory"
	call SeviiFerry_EventScript_Board
# 77 "data/maps/OneIsland_Harbor/scripts.pory"
	warp MAP_SEVEN_ISLAND_HARBOR, 8, 4
# 78 "data/maps/OneIsland_Harbor/scripts.pory"
	waitstate
# 79 "data/maps/OneIsland_Harbor/scripts.pory"
	release
# 80 "data/maps/OneIsland_Harbor/scripts.pory"
	end
