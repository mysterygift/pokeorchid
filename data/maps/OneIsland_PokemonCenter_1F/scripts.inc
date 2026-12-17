OneIsland_PokemonCenter_1F_MapScripts::
# 2 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
# 3 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

OneIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setrespawn HEAL_LOCATION_ONE_ISLAND
	return


OneIsland_PokemonCenter_1F_EventScript_NetTech::
# 9 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_NetTech_Text_0, MSGBOX_NPC
	return


OneIsland_PokemonCenter_1F_EventScript_Celio::
# 14 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	lock
# 15 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	faceplayer
# 16 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_PokemonCenter_1F_EventScript_Celio_2
# 18 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_MET_CELIO, OneIsland_PokemonCenter_1F_EventScript_Celio_3
# 21 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_MET_CELIO
# 22 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Celio_Text_1, MSGBOX_DEFAULT
# 23 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playse SE_PIN
# 24 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_ExclamationMark
# 25 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
# 26 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Celio_Text_2, MSGBOX_DEFAULT
OneIsland_PokemonCenter_1F_EventScript_Celio_1:
# 28 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_FaceUp
# 29 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
# 30 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	release
	end

OneIsland_PokemonCenter_1F_EventScript_Celio_2:
# 17 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call OneIsland_PokemonCenter_1F_EventScript_CelioSigned
	goto OneIsland_PokemonCenter_1F_EventScript_Celio_1

OneIsland_PokemonCenter_1F_EventScript_Celio_3:
# 19 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Celio_Text_0, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_Celio_1


OneIsland_PokemonCenter_1F_EventScript_CelioSigned::
# 35 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_CelioSigned_Text_0, MSGBOX_DEFAULT
	return


OneIsland_PokemonCenter_1F_EventScript_LeagueBook::
# 41 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	lockall
# 42 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_PokemonCenter_1F_EventScript_LeagueBook_2
# 52 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_MET_CELIO, OneIsland_PokemonCenter_1F_EventScript_LeagueBook_3
# 75 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_6, MSGBOX_DEFAULT
OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1:
# 77 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	releaseall
	end

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_2:
# 43 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call OneIsland_PokemonCenter_1F_EventScript_CountBadges
# 44 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_7
# 46 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_8
# 49 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8004
# 50 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_2, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_3:
# 53 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_3, MSGBOX_YESNO
# 54 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_12
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_7:
# 45 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_0, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_8:
# 47 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_1, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_12:
# 55 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 56 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	delay 20
# 57 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playse SE_PIN
# 58 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_LEAGUE_SIGNED
# 59 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_SEVII_STORY, SEVII_STORY_SIGNED
# 60 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 61 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	message OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_4
# 62 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitfanfare
# 63 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmessage
# 64 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 65 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 66 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_FaceLeft
# 67 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
# 68 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_5, MSGBOX_DEFAULT
# 69 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call OneIsland_PokemonCenter_1F_EventScript_CelioSigned
# 70 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 71 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_FaceUp
# 72 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1


OneIsland_PokemonCenter_1F_EventScript_CountBadges::
# 82 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x8004, 0
# 83 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_2
OneIsland_PokemonCenter_1F_EventScript_CountBadges_1:
# 84 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE02_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_5
OneIsland_PokemonCenter_1F_EventScript_CountBadges_4:
# 85 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_8
OneIsland_PokemonCenter_1F_EventScript_CountBadges_7:
# 86 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_11
OneIsland_PokemonCenter_1F_EventScript_CountBadges_10:
# 87 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE05_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_14
OneIsland_PokemonCenter_1F_EventScript_CountBadges_13:
# 88 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_17
OneIsland_PokemonCenter_1F_EventScript_CountBadges_16:
# 89 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE07_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_20
OneIsland_PokemonCenter_1F_EventScript_CountBadges_19:
# 90 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_23
OneIsland_PokemonCenter_1F_EventScript_CountBadges_22:
	return

OneIsland_PokemonCenter_1F_EventScript_CountBadges_2:
# 83 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_1

OneIsland_PokemonCenter_1F_EventScript_CountBadges_5:
# 84 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_4

OneIsland_PokemonCenter_1F_EventScript_CountBadges_8:
# 85 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_7

OneIsland_PokemonCenter_1F_EventScript_CountBadges_11:
# 86 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_10

OneIsland_PokemonCenter_1F_EventScript_CountBadges_14:
# 87 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_13

OneIsland_PokemonCenter_1F_EventScript_CountBadges_17:
# 88 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_16

OneIsland_PokemonCenter_1F_EventScript_CountBadges_20:
# 89 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_19

OneIsland_PokemonCenter_1F_EventScript_CountBadges_23:
# 90 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_22


OneIsland_PokemonCenter_1F_EventScript_NetworkMachine::
# 96 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_Text_0, MSGBOX_SIGN
	return


# 99 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"

# 100 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
OneIsland_PokemonCenter_1F_EventScript_Nurse::
# 101 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_ONE_ISLAND_NURSE
# 102 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 103 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmessage
# 104 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 105 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	release
# 106 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	end

OneIsland_PokemonCenter_1F_EventScript_NetTech_Text_0:
# 9 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "This is the Pokémon Net Center. That\n"
	.string "big machine links the Sevii Islands with\l"
	.string "the mainland, and with Tosa too. It's\l"
	.string "older than it looks, so we try not to\l"
	.string "lean on it!$"

OneIsland_PokemonCenter_1F_EventScript_Celio_Text_0:
# 19 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The book's on the stool, just left of\n"
	.string "the machine.\p"
	.string "Take your time. Sorry, I'm not hurrying\n"
	.string "you!$"

OneIsland_PokemonCenter_1F_EventScript_Celio_Text_1:
# 22 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "Hello! Sorry, one moment, I'm just…\n"
	.string "There. Sorry about that.\p"
	.string "I'm Celio. I look after the Net Center,\n"
	.string "and that's the…\p"
	.string "Wait. I know your face. You're\n"
	.string "{PLAYER}!$"

OneIsland_PokemonCenter_1F_EventScript_Celio_Text_2:
# 26 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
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
# 35 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "Your name's in the book, {PLAYER}, so\n"
	.string "it's official!\p"
	.string "The Gyms aren't quite open yet. I'm still\n"
	.string "connecting them all, and I'd like to get\l"
	.string "it right. Sorry!\p"
	.string "Please enjoy the islands while you wait.\n"
	.string "Kindle Road is lovely at this time of\l"
	.string "year.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_0:
# 45 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "{PLAYER}'s name is there, with eight\n"
	.string "empty boxes beside it.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_1:
# 47 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "All eight boxes beside {PLAYER}'s\n"
	.string "name have been stamped!$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_2:
# 50 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "Boxes stamped beside {PLAYER}'s\n"
	.string "name: {STR_VAR_1} of 8.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_3:
# 53 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book. The first\n"
	.string "page is still blank.\p"
	.string "Write your name in it?$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_4:
# 61 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "{PLAYER} signed the Sevii League's\n"
	.string "book!$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_5:
# 68 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The very first name! And such neat\n"
	.string "handwriting.\p"
	.string "Sorry, I couldn't help looking.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_6:
# 75 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "A new book lies open on the stool.\n"
	.string "“Sevii League” is written at the top,\l"
	.string "and there's nothing below it.\p"
	.string "The person at the machine might know\n"
	.string "more.$"

OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_Text_0:
# 96 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The network machine hums. Behind the\n"
	.string "glass, a Ruby and a Sapphire take turns\l"
	.string "to glow.$"
