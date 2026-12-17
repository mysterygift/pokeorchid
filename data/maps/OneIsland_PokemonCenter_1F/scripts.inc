OneIsland_PokemonCenter_1F_MapScripts::
# 2 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
# 3 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setrespawn HEAL_LOCATION_ONE_ISLAND
# 6 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_ge OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 8 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	return

OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 7 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	clearflag FLAG_SEVII_HIDE_CELIO_CENTER
	return

OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 9 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_HIDE_CELIO_CENTER
	return

OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 6 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	goto OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_3

OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 13 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, OneIsland_PokemonCenter_1F_EventScript_Quake
	.2byte 0


OneIsland_PokemonCenter_1F_EventScript_Quake::
# 19 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_TEMP_1, 1
# 20 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_ne OneIsland_PokemonCenter_1F_EventScript_Quake_2
# 20 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_CELIO_QUAKE, OneIsland_PokemonCenter_1F_EventScript_Quake_2
# 23 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	lockall
# 24 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playse SE_PIN
# 25 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_ExclamationMark
# 26 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
# 27 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Quake_Text_0
# 28 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	releaseall
	end

OneIsland_PokemonCenter_1F_EventScript_Quake_2:
	end


OneIsland_PokemonCenter_1F_EventScript_CelioQuake::
# 33 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_CelioQuake_Text_0
# 34 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, OneIsland_PokemonCenter_1F_EventScript_CelioQuake_2
# 37 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_CelioQuake_Text_2
OneIsland_PokemonCenter_1F_EventScript_CelioQuake_1:
# 39 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_CELIO_QUAKE
	return

OneIsland_PokemonCenter_1F_EventScript_CelioQuake_2:
# 35 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_CelioQuake_Text_1
	goto OneIsland_PokemonCenter_1F_EventScript_CelioQuake_1


OneIsland_PokemonCenter_1F_EventScript_NetTech::
# 44 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_NetTech_Text_0, MSGBOX_NPC
	return


OneIsland_PokemonCenter_1F_EventScript_Celio::
# 49 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	lock
# 50 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	faceplayer
# 51 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_ge OneIsland_PokemonCenter_1F_EventScript_Celio_2
# 60 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_PokemonCenter_1F_EventScript_Celio_5
# 62 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_MET_CELIO, OneIsland_PokemonCenter_1F_EventScript_Celio_6
# 65 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_MET_CELIO
# 66 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Celio_Text_2, MSGBOX_DEFAULT
# 67 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playse SE_PIN
# 68 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_ExclamationMark
# 69 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
# 70 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Celio_Text_3, MSGBOX_DEFAULT
OneIsland_PokemonCenter_1F_EventScript_Celio_4:
# 72 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_FaceUp
# 73 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
# 74 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	release
	end

OneIsland_PokemonCenter_1F_EventScript_Celio_2:
# 52 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_unset FLAG_SEVII_CELIO_QUAKE, OneIsland_PokemonCenter_1F_EventScript_Celio_11
# 55 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Celio_Text_0
OneIsland_PokemonCenter_1F_EventScript_Celio_10:
# 57 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	release
	end

OneIsland_PokemonCenter_1F_EventScript_Celio_5:
# 61 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto OneIsland_PokemonCenter_1F_EventScript_CelioSigned
	goto OneIsland_PokemonCenter_1F_EventScript_Celio_4

OneIsland_PokemonCenter_1F_EventScript_Celio_6:
# 63 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Celio_Text_1, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_Celio_4

OneIsland_PokemonCenter_1F_EventScript_Celio_11:
# 53 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call OneIsland_PokemonCenter_1F_EventScript_CelioQuake
	goto OneIsland_PokemonCenter_1F_EventScript_Celio_10


OneIsland_PokemonCenter_1F_EventScript_CelioSigned::
# 80 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_CelioSigned_Text_0, MSGBOX_DEFAULT
# 81 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 82 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 83 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playse SE_EXIT
# 84 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	removeobject LOCALID_ONE_ISLAND_CELIO
# 85 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_HIDE_CELIO_CENTER
# 86 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_GYM_OPEN
# 87 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	delay 30
# 88 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 89 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	releaseall
	end


OneIsland_PokemonCenter_1F_EventScript_LeagueBook::
# 95 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	lockall
# 96 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_PokemonCenter_1F_EventScript_LeagueBook_2
# 106 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_MET_CELIO, OneIsland_PokemonCenter_1F_EventScript_LeagueBook_3
# 126 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_6, MSGBOX_DEFAULT
OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1:
# 128 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	releaseall
	end

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_2:
# 97 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call OneIsland_PokemonCenter_1F_EventScript_CountBadges
# 98 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_7
# 100 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_8
# 103 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8004
# 104 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_2, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_3:
# 107 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_3, MSGBOX_YESNO
# 108 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_12
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_7:
# 99 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_0, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_8:
# 101 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_1, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_12:
# 109 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 110 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	delay 20
# 111 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playse SE_PIN
# 112 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_LEAGUE_SIGNED
# 113 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_SEVII_STORY, SEVII_STORY_SIGNED
# 114 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 115 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	message OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_4
# 116 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitfanfare
# 117 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmessage
# 118 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 119 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 120 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_FaceLeft
# 121 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
# 122 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_5, MSGBOX_DEFAULT
# 123 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto OneIsland_PokemonCenter_1F_EventScript_CelioSigned
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1


OneIsland_PokemonCenter_1F_EventScript_CountBadges::
# 133 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x8004, 0
# 134 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_2
OneIsland_PokemonCenter_1F_EventScript_CountBadges_1:
# 135 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE02_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_5
OneIsland_PokemonCenter_1F_EventScript_CountBadges_4:
# 136 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_8
OneIsland_PokemonCenter_1F_EventScript_CountBadges_7:
# 137 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_11
OneIsland_PokemonCenter_1F_EventScript_CountBadges_10:
# 138 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE05_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_14
OneIsland_PokemonCenter_1F_EventScript_CountBadges_13:
# 139 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_17
OneIsland_PokemonCenter_1F_EventScript_CountBadges_16:
# 140 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE07_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_20
OneIsland_PokemonCenter_1F_EventScript_CountBadges_19:
# 141 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_23
OneIsland_PokemonCenter_1F_EventScript_CountBadges_22:
	return

OneIsland_PokemonCenter_1F_EventScript_CountBadges_2:
# 134 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_1

OneIsland_PokemonCenter_1F_EventScript_CountBadges_5:
# 135 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_4

OneIsland_PokemonCenter_1F_EventScript_CountBadges_8:
# 136 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_7

OneIsland_PokemonCenter_1F_EventScript_CountBadges_11:
# 137 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_10

OneIsland_PokemonCenter_1F_EventScript_CountBadges_14:
# 138 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_13

OneIsland_PokemonCenter_1F_EventScript_CountBadges_17:
# 139 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_16

OneIsland_PokemonCenter_1F_EventScript_CountBadges_20:
# 140 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_19

OneIsland_PokemonCenter_1F_EventScript_CountBadges_23:
# 141 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_22


OneIsland_PokemonCenter_1F_EventScript_NetworkMachine::
# 147 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_ge OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_3
OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_2:
# 150 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_Text_1, MSGBOX_SIGN
	return

OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_1:
# 148 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_Text_0, MSGBOX_SIGN
	return

OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_3:
# 147 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_1
	goto OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_2


# 154 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"

# 155 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
OneIsland_PokemonCenter_1F_EventScript_Nurse::
# 156 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_ONE_ISLAND_NURSE
# 157 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 158 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmessage
# 159 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 160 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	release
# 161 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	end

OneIsland_PokemonCenter_1F_EventScript_Quake_Text_0:
# 27 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "{PLAYER}! Over here, please. Sorry.\n"
	.string "Would you come and look at this?$"

OneIsland_PokemonCenter_1F_EventScript_CelioQuake_Text_0:
# 33 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "Everything went off at once, all over\n"
	.string "the island. When the lights came back,\l"
	.string "the machine was still humming. But look\l"
	.string "behind the glass.\p"
	.string "The Ruby and the Sapphire are gone. The\n"
	.string "glass isn't broken, and the door's still\l"
	.string "locked. It's as if they were never\l"
	.string "there.\p"
	.string "And at the same moment, every Gym's\n"
	.string "counter went into the red. I can see\l"
	.string "them all from here, on the network.\p"
	.string "The counters are joined to this\n"
	.string "machine. I joined them myself, because\l"
	.string "Grand Table asked so nicely.$"

OneIsland_PokemonCenter_1F_EventScript_CelioQuake_Text_1:
# 35 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "I opened one of them last week. The\n"
	.string "parts inside said HOLON. I didn't know\l"
	.string "what that meant.\p"
	.string "You do, don't you? I can see it on your\n"
	.string "face.\p"
	.string "I need to find out where all that power\n"
	.string "went. Sorry, this might take a little\l"
	.string "while. I'll ring you the minute I know\l"
	.string "anything.$"

OneIsland_PokemonCenter_1F_EventScript_CelioQuake_Text_2:
# 37 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "I don't understand it yet. Sorry. I'm not\n"
	.string "sure I've ever said that about my own\l"
	.string "machine.\p"
	.string "I'll need time to work out what\n"
	.string "happened, and where it all went. I'll ring\l"
	.string "you the minute I know anything.$"

OneIsland_PokemonCenter_1F_EventScript_NetTech_Text_0:
# 44 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "This is the Pokémon Net Center. That\n"
	.string "big machine links the Sevii Islands with\l"
	.string "the mainland, and with Tosa too. It's\l"
	.string "older than it looks, so we try not to\l"
	.string "lean on it!$"

OneIsland_PokemonCenter_1F_EventScript_Celio_Text_0:
# 55 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "I'm tracing every wire in the islands.\n"
	.string "Sorry, it's a lot of wires. I'll ring you, I\l"
	.string "promise.$"

OneIsland_PokemonCenter_1F_EventScript_Celio_Text_1:
# 63 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The book's on the stool, just left of\n"
	.string "the machine.\p"
	.string "Take your time. Sorry, I'm not hurrying\n"
	.string "you!$"

OneIsland_PokemonCenter_1F_EventScript_Celio_Text_2:
# 66 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "Hello! Sorry, one moment, I'm just…\n"
	.string "There. Sorry about that.\p"
	.string "I'm Celio. I look after the Net Center,\n"
	.string "and that's the…\p"
	.string "Wait. I know your face. You're\n"
	.string "{PLAYER}!$"

OneIsland_PokemonCenter_1F_EventScript_Celio_Text_3:
# 70 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "You're the Champion of Tosa! Your Hall\n"
	.string "of Fame record came through this very\l"
	.string "machine. I watched it arrive.\p"
	.string "It took four seconds. Well, four point\n"
	.string "two.\p"
	.string "Sorry, I should explain. The islands\n"
	.string "have started a League of their own.\l"
	.string "Eight Gyms, and eight Badges.\p"
	.string "Visitors used to see One Island, take a\n"
	.string "photo and sail home. Now they have a\l"
	.string "reason to see all the others.\p"
	.string "It would mean a great deal to everyone\n"
	.string "here if you took part.\p"
	.string "If you'd like to, just write your name in\n"
	.string "the book on that stool.$"

OneIsland_PokemonCenter_1F_EventScript_CelioSigned_Text_0:
# 80 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "Your name's in the book, {PLAYER}, so\n"
	.string "it's official!\p"
	.string "Mine's the first Gym. It's the big\n"
	.string "building up the steps, to the left as\l"
	.string "you go out. I wired it myself.\p"
	.string "I'd better go and switch it on. Sorry,\n"
	.string "I'll only be a minute ahead of you!$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_0:
# 99 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "{PLAYER}'s name is there, with eight\n"
	.string "empty boxes beside it.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_1:
# 101 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "All eight boxes beside {PLAYER}'s\n"
	.string "name have been stamped!$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_2:
# 104 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "Boxes stamped beside {PLAYER}'s\n"
	.string "name: {STR_VAR_1} of 8.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_3:
# 107 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book. The first\n"
	.string "page is still blank.\p"
	.string "Write your name in it?$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_4:
# 115 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "{PLAYER} signed the Sevii League's\n"
	.string "book!$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_5:
# 122 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The very first name! And such neat\n"
	.string "handwriting.\p"
	.string "Sorry, I couldn't help looking.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_6:
# 126 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "A new book lies open on the stool.\n"
	.string "“Sevii League” is written at the top,\l"
	.string "and there's nothing below it.\p"
	.string "The person at the machine might know\n"
	.string "more.$"

OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_Text_0:
# 148 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The network machine hums. Behind the\n"
	.string "glass are two empty hollows, one round\l"
	.string "and one long.$"

OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_Text_1:
# 150 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The network machine hums. Behind the\n"
	.string "glass, a Ruby and a Sapphire take turns\l"
	.string "to glow.$"
