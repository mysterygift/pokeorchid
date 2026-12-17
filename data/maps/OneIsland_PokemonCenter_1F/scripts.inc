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
	goto OneIsland_PokemonCenter_1F_EventScript_CelioSigned
	goto OneIsland_PokemonCenter_1F_EventScript_Celio_1

OneIsland_PokemonCenter_1F_EventScript_Celio_3:
# 19 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_Celio_Text_0, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_Celio_1


OneIsland_PokemonCenter_1F_EventScript_CelioSigned::
# 36 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_CelioSigned_Text_0, MSGBOX_DEFAULT
# 37 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 38 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 39 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playse SE_EXIT
# 40 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	removeobject LOCALID_ONE_ISLAND_CELIO
# 41 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_HIDE_CELIO_CENTER
# 42 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_GYM_OPEN
# 43 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	delay 30
# 44 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 45 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	releaseall
	end


OneIsland_PokemonCenter_1F_EventScript_LeagueBook::
# 51 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	lockall
# 52 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, OneIsland_PokemonCenter_1F_EventScript_LeagueBook_2
# 62 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_MET_CELIO, OneIsland_PokemonCenter_1F_EventScript_LeagueBook_3
# 82 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_6, MSGBOX_DEFAULT
OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1:
# 84 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	releaseall
	end

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_2:
# 53 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call OneIsland_PokemonCenter_1F_EventScript_CountBadges
# 54 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_7
# 56 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_8
# 59 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_0x8004
# 60 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_2, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_3:
# 63 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_3, MSGBOX_YESNO
# 64 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq OneIsland_PokemonCenter_1F_EventScript_LeagueBook_12
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_7:
# 55 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_0, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_8:
# 57 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_1, MSGBOX_DEFAULT
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_12:
# 65 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 66 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	delay 20
# 67 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playse SE_PIN
# 68 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setflag FLAG_SEVII_LEAGUE_SIGNED
# 69 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_SEVII_STORY, SEVII_STORY_SIGNED
# 70 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 71 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	message OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_4
# 72 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitfanfare
# 73 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmessage
# 74 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 75 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	closemessage
# 76 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	applymovement LOCALID_ONE_ISLAND_CELIO, Common_Movement_FaceLeft
# 77 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmovement 0
# 78 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_5, MSGBOX_DEFAULT
# 79 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto OneIsland_PokemonCenter_1F_EventScript_CelioSigned
	goto OneIsland_PokemonCenter_1F_EventScript_LeagueBook_1


OneIsland_PokemonCenter_1F_EventScript_CountBadges::
# 89 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x8004, 0
# 90 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_2
OneIsland_PokemonCenter_1F_EventScript_CountBadges_1:
# 91 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE02_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_5
OneIsland_PokemonCenter_1F_EventScript_CountBadges_4:
# 92 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE03_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_8
OneIsland_PokemonCenter_1F_EventScript_CountBadges_7:
# 93 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_11
OneIsland_PokemonCenter_1F_EventScript_CountBadges_10:
# 94 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE05_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_14
OneIsland_PokemonCenter_1F_EventScript_CountBadges_13:
# 95 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_17
OneIsland_PokemonCenter_1F_EventScript_CountBadges_16:
# 96 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE07_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_20
OneIsland_PokemonCenter_1F_EventScript_CountBadges_19:
# 97 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, OneIsland_PokemonCenter_1F_EventScript_CountBadges_23
OneIsland_PokemonCenter_1F_EventScript_CountBadges_22:
	return

OneIsland_PokemonCenter_1F_EventScript_CountBadges_2:
# 90 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_1

OneIsland_PokemonCenter_1F_EventScript_CountBadges_5:
# 91 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_4

OneIsland_PokemonCenter_1F_EventScript_CountBadges_8:
# 92 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_7

OneIsland_PokemonCenter_1F_EventScript_CountBadges_11:
# 93 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_10

OneIsland_PokemonCenter_1F_EventScript_CountBadges_14:
# 94 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_13

OneIsland_PokemonCenter_1F_EventScript_CountBadges_17:
# 95 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_16

OneIsland_PokemonCenter_1F_EventScript_CountBadges_20:
# 96 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_19

OneIsland_PokemonCenter_1F_EventScript_CountBadges_23:
# 97 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	addvar VAR_0x8004, 1
	goto OneIsland_PokemonCenter_1F_EventScript_CountBadges_22


OneIsland_PokemonCenter_1F_EventScript_NetworkMachine::
# 103 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	msgbox OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_Text_0, MSGBOX_SIGN
	return


# 106 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"

# 107 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
OneIsland_PokemonCenter_1F_EventScript_Nurse::
# 108 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_ONE_ISLAND_NURSE
# 109 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 110 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitmessage
# 111 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 112 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	release
# 113 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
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
# 36 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "Your name's in the book, {PLAYER}, so\n"
	.string "it's official!\p"
	.string "Mine's the first Gym. It's the big\n"
	.string "building up the steps, to the left as\l"
	.string "you go out. I wired it myself.\p"
	.string "I'd better go and switch it on. Sorry,\n"
	.string "I'll only be a minute ahead of you!$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_0:
# 55 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "{PLAYER}'s name is there, with eight\n"
	.string "empty boxes beside it.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_1:
# 57 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "All eight boxes beside {PLAYER}'s\n"
	.string "name have been stamped!$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_2:
# 60 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book.\p"
	.string "Boxes stamped beside {PLAYER}'s\n"
	.string "name: {STR_VAR_1} of 8.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_3:
# 63 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "It's the Sevii League's book. The first\n"
	.string "page is still blank.\p"
	.string "Write your name in it?$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_4:
# 71 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "{PLAYER} signed the Sevii League's\n"
	.string "book!$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_5:
# 78 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The very first name! And such neat\n"
	.string "handwriting.\p"
	.string "Sorry, I couldn't help looking.$"

OneIsland_PokemonCenter_1F_EventScript_LeagueBook_Text_6:
# 82 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "A new book lies open on the stool.\n"
	.string "“Sevii League” is written at the top,\l"
	.string "and there's nothing below it.\p"
	.string "The person at the machine might know\n"
	.string "more.$"

OneIsland_PokemonCenter_1F_EventScript_NetworkMachine_Text_0:
# 103 "data/maps/OneIsland_PokemonCenter_1F/scripts.pory"
	.string "The network machine hums. Behind the\n"
	.string "glass, a Ruby and a Sapphire take turns\l"
	.string "to glow.$"
