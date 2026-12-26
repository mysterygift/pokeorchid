SternHolon_EventScript_InviteDue::
# 9 "data/scripts/stern_holon.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, SternHolon_EventScript_InviteDue_4
SternHolon_EventScript_InviteDue_3:
# 12 "data/scripts/stern_holon.pory"
	setvar VAR_RESULT, FALSE
SternHolon_EventScript_InviteDue_1:
	return

SternHolon_EventScript_InviteDue_2:
# 10 "data/scripts/stern_holon.pory"
	setvar VAR_RESULT, TRUE
	goto SternHolon_EventScript_InviteDue_1

SternHolon_EventScript_InviteDue_4:
# 9 "data/scripts/stern_holon.pory"
	goto_if_unset FLAG_STERN_INVITED, SternHolon_EventScript_InviteDue_2
	goto SternHolon_EventScript_InviteDue_3


SternHolon_EventScript_Delta::
# 19 "data/scripts/stern_holon.pory"
	setvar VAR_0x8004, 0
# 20 "data/scripts/stern_holon.pory"
	special ScriptGetPartyMonSpecies
# 21 "data/scripts/stern_holon.pory"
	compare VAR_RESULT, SPECIES_EGG
	goto_if_eq SternHolon_EventScript_Delta_2
# 21 "data/scripts/stern_holon.pory"
	compare VAR_RESULT, SPECIES_NONE
	goto_if_eq SternHolon_EventScript_Delta_2
# 24 "data/scripts/stern_holon.pory"
	bufferspeciesname STR_VAR_1, VAR_RESULT
# 25 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Delta_Text_1
SternHolon_EventScript_Delta_1:
# 27 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Delta_Text_2
	return

SternHolon_EventScript_Delta_2:
# 22 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Delta_Text_0
	goto SternHolon_EventScript_Delta_1


SternHolon_EventScript_Invite::
# 34 "data/scripts/stern_holon.pory"
	call SternHolon_EventScript_Delta
# 35 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Invite_Text_0
# 36 "data/scripts/stern_holon.pory"
	closemessage
# 37 "data/scripts/stern_holon.pory"
	setflag FLAG_STERN_INVITED
# 38 "data/scripts/stern_holon.pory"
	playse SE_SHIP
# 39 "data/scripts/stern_holon.pory"
	fadescreen FADE_TO_BLACK
# 40 "data/scripts/stern_holon.pory"
	delay 60
# 41 "data/scripts/stern_holon.pory"
	warpsilent MAP_CORRAL_CITY_HOUSE2, 4, 6
# 42 "data/scripts/stern_holon.pory"
	waitstate
# 43 "data/scripts/stern_holon.pory"
	releaseall
	end


SternHolon_EventScript_Map::
# 49 "data/scripts/stern_holon.pory"
	setvar VAR_TEMP_1, 0
# 50 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Map_Text_0
# 51 "data/scripts/stern_holon.pory"
	closemessage
# 52 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Map_Text_1
# 53 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Map_Text_2
# 54 "data/scripts/stern_holon.pory"
	compare VAR_PAK_STORY, PAK_STORY_HOLON
	goto_if_ge SternHolon_EventScript_Map_2
# 57 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Map_Text_4
SternHolon_EventScript_Map_1:
# 59 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Map_Text_5
# 60 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Map_Text_6
# 61 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Map_Text_7
# 62 "data/scripts/stern_holon.pory"
	setflag FLAG_VOYAGE_HOLON
# 63 "data/scripts/stern_holon.pory"
	closemessage
# 64 "data/scripts/stern_holon.pory"
	applymovement LOCALID_PLAYER, SternHolon_EventScript_Map_Movement_0
# 65 "data/scripts/stern_holon.pory"
	applymovement LOCALID_CORRAL_STERN, SternHolon_EventScript_Map_Movement_1
# 66 "data/scripts/stern_holon.pory"
	waitmovement 0
# 67 "data/scripts/stern_holon.pory"
	playse SE_EXIT
# 68 "data/scripts/stern_holon.pory"
	removeobject LOCALID_CORRAL_STERN
	return

SternHolon_EventScript_Map_2:
# 55 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Map_Text_3
	goto SternHolon_EventScript_Map_1


SternHolon_EventScript_WhereTo::
# 74 "data/scripts/stern_holon.pory"
	message SternHolon_EventScript_WhereTo_Text_0
# 75 "data/scripts/stern_holon.pory"
	waitmessage
# 76 "data/scripts/stern_holon.pory"
	dynmultichoice 18, 6, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, SternHolon_EventScript_WhereTo_Text_1, SternHolon_EventScript_WhereTo_Text_2, SternHolon_EventScript_WhereTo_Text_3
# 77 "data/scripts/stern_holon.pory"
	switch VAR_RESULT
# 78 "data/scripts/stern_holon.pory"
	case 0, SternHolon_EventScript_WhereTo_3
# 86 "data/scripts/stern_holon.pory"
	case 1, SternHolon_EventScript_WhereTo_4
# 101 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_WhereTo_Text_7
SternHolon_EventScript_WhereTo_1:
# 103 "data/scripts/stern_holon.pory"
	releaseall
	end

SternHolon_EventScript_WhereTo_3:
# 79 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_WhereTo_Text_4
# 80 "data/scripts/stern_holon.pory"
	closemessage
# 81 "data/scripts/stern_holon.pory"
	playse SE_SHIP
# 82 "data/scripts/stern_holon.pory"
	fadescreen FADE_TO_BLACK
# 83 "data/scripts/stern_holon.pory"
	delay 60
# 84 "data/scripts/stern_holon.pory"
	warpsilent MAP_FURONG_VILLAGE, 22, 11
# 85 "data/scripts/stern_holon.pory"
	waitstate
	goto SternHolon_EventScript_WhereTo_1

SternHolon_EventScript_WhereTo_4:
# 87 "data/scripts/stern_holon.pory"
	checkitem ITEM_IMPORT_LICENSE
# 88 "data/scripts/stern_holon.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SternHolon_EventScript_WhereTo_7
# 93 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_WhereTo_Text_6
# 94 "data/scripts/stern_holon.pory"
	closemessage
# 95 "data/scripts/stern_holon.pory"
	playse SE_SHIP
# 96 "data/scripts/stern_holon.pory"
	fadescreen FADE_TO_BLACK
# 97 "data/scripts/stern_holon.pory"
	delay 90
# 98 "data/scripts/stern_holon.pory"
	warpsilent MAP_HOLON_MIRAGE_FOREST, 5, 36
# 99 "data/scripts/stern_holon.pory"
	waitstate
	goto SternHolon_EventScript_WhereTo_1

SternHolon_EventScript_WhereTo_7:
# 89 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_WhereTo_Text_5
# 90 "data/scripts/stern_holon.pory"
	releaseall
	end


SternHolon_EventScript_Jetty::
# 109 "data/scripts/stern_holon.pory"
	lock
# 110 "data/scripts/stern_holon.pory"
	faceplayer
# 111 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Jetty_Text_0, MSGBOX_YESNO
# 112 "data/scripts/stern_holon.pory"
	compare VAR_RESULT, NO
	goto_if_eq SternHolon_EventScript_Jetty_2
# 117 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Jetty_Text_2
# 118 "data/scripts/stern_holon.pory"
	closemessage
# 119 "data/scripts/stern_holon.pory"
	playse SE_SHIP
# 120 "data/scripts/stern_holon.pory"
	fadescreen FADE_TO_BLACK
# 121 "data/scripts/stern_holon.pory"
	delay 90
# 122 "data/scripts/stern_holon.pory"
	warpsilent MAP_WAVEBREAK_TOWN, 5, 29
# 123 "data/scripts/stern_holon.pory"
	waitstate
# 124 "data/scripts/stern_holon.pory"
	release
	return

SternHolon_EventScript_Jetty_2:
# 113 "data/scripts/stern_holon.pory"
	msgbox SternHolon_EventScript_Jetty_Text_1
# 114 "data/scripts/stern_holon.pory"
	release
	end


# 64 "data/scripts/stern_holon.pory"
SternHolon_EventScript_Map_Movement_0:
# 64 "data/scripts/stern_holon.pory"
	face_right
	step_end

# 65 "data/scripts/stern_holon.pory"
SternHolon_EventScript_Map_Movement_1:
# 65 "data/scripts/stern_holon.pory"
	walk_right
# 65 "data/scripts/stern_holon.pory"
	walk_down
# 65 "data/scripts/stern_holon.pory"
	walk_down
# 65 "data/scripts/stern_holon.pory"
	walk_down
	step_end

SternHolon_EventScript_Delta_Text_0:
# 22 "data/scripts/stern_holon.pory"
	.string "Captain Stern was watching your\n"
	.string "Pokémon, and not saying anything.$"

SternHolon_EventScript_Delta_Text_1:
# 25 "data/scripts/stern_holon.pory"
	.string "Captain Stern was watching your\n"
	.string "{STR_VAR_1}, and not saying\l"
	.string "anything.$"

SternHolon_EventScript_Delta_Text_2:
# 27 "data/scripts/stern_holon.pory"
	.string "Stern: I saw one like that once. A long\n"
	.string "way from anywhere.\p"
	.string "It was the wrong colours all over. And it\n"
	.string "wasn't the type it ought to have been,\l"
	.string "not by a long way.\p"
	.string "…Never mind. Old sailors see things.$"

SternHolon_EventScript_Invite_Text_0:
# 35 "data/scripts/stern_holon.pory"
	.string "Stern: Thirty years I've kept something\n"
	.string "to myself, {PLAYER}. I'd made up my\l"
	.string "mind I'd take it with me.\p"
	.string "Then you went and sorted out Tiksi.\n"
	.string "That changes things.\p"
	.string "I've a house in Corral City. We'll put in\n"
	.string "there, if you don't mind the detour.\l"
	.string "There's something I want you to see.$"

SternHolon_EventScript_Map_Text_0:
# 50 "data/scripts/stern_holon.pory"
	.string "Stern: Don't mind the mess. I'm hardly\n"
	.string "ever here. The ship's more of a home\l"
	.string "than this is.$"

SternHolon_EventScript_Map_Text_1:
# 52 "data/scripts/stern_holon.pory"
	.string "Captain Stern took a tube down from\n"
	.string "the shelf, and unrolled an old map on\l"
	.string "the table.\p"
	.string "The paper was soft with age. It showed\n"
	.string "an island nobody had ever put on a\l"
	.string "chart, ringed with forest and a line of\l"
	.string "reefs.$"

SternHolon_EventScript_Map_Text_2:
# 53 "data/scripts/stern_holon.pory"
	.string "Stern: I found this when I was\n"
	.string "seventeen, a cabin boy, in the lining of\l"
	.string "a sea chest I'd bought off a dead man's\l"
	.string "crew. Nobody would tell me how old it\l"
	.string "was. Older than any of them.$"

SternHolon_EventScript_Map_Text_3:
# 55 "data/scripts/stern_holon.pory"
	.string "Stern: Nobody believed in it, me least\n"
	.string "of all. Then came the typhoon I told you\l"
	.string "about. When we put in, the reefs were\l"
	.string "the ones on this map, every one.$"

SternHolon_EventScript_Map_Text_4:
# 57 "data/scripts/stern_holon.pory"
	.string "Stern: Nobody believed in it, me least\n"
	.string "of all. Then a typhoon blew us off\l"
	.string "course for six days, and when we put in,\l"
	.string "the reefs were the ones on this map,\l"
	.string "every one.\p"
	.string "The island grew its own food and minded\n"
	.string "its own business. They mended our mast\l"
	.string "and fed us, and asked only one thing:\l"
	.string "that we'd never bring anybody back.$"

SternHolon_EventScript_Map_Text_5:
# 59 "data/scripts/stern_holon.pory"
	.string "Stern: The place is called Holon.\p"
	.string "It's kept itself apart from the\n"
	.string "troubles of the world for longer than\l"
	.string "anybody knows. There's an energy that\l"
	.string "wells up out of the ground there, from\l"
	.string "places they call Power Spots, and it\l"
	.string "keeps the island to itself.\p"
	.string "The Pokémon there are different,\n"
	.string "{PLAYER}. Wrong colours. Wrong types.\l"
	.string "Like the one I was telling you about.$"

SternHolon_EventScript_Map_Text_6:
# 60 "data/scripts/stern_holon.pory"
	.string "Stern: I promised them I'd never bring\n"
	.string "anybody, and I've told nobody in thirty\l"
	.string "years. I knew what people would do: go\l"
	.string "there with nets, and sell what they\l"
	.string "caught.\p"
	.string "But I trust you. I think they'd make an\n"
	.string "exception for somebody who looks after\l"
	.string "things.$"

SternHolon_EventScript_Map_Text_7:
# 61 "data/scripts/stern_holon.pory"
	.string "Stern: I'll take you myself. It's no trip\n"
	.string "for the old sailor's little boat, and I'm\l"
	.string "the only one who knows the reefs.\p"
	.string "Come and find me at the ship in\n"
	.string "Wavebreak Town whenever you're ready.$"

SternHolon_EventScript_WhereTo_Text_0:
# 74 "data/scripts/stern_holon.pory"
	.string "Stern: Where to, {PLAYER}?$"

SternHolon_EventScript_WhereTo_Text_1:
# 76 "data/scripts/stern_holon.pory"
	.string "Tiksi$"

SternHolon_EventScript_WhereTo_Text_2:
# 76 "data/scripts/stern_holon.pory"
	.string "Holon$"

SternHolon_EventScript_WhereTo_Text_3:
# 76 "data/scripts/stern_holon.pory"
	.string "Not now$"

SternHolon_EventScript_WhereTo_Text_4:
# 79 "data/scripts/stern_holon.pory"
	.string "Then come aboard. Mind the third plank.$"

SternHolon_EventScript_WhereTo_Text_5:
# 89 "data/scripts/stern_holon.pory"
	.string "Stern: Holon's not Tosa, {PLAYER}.\n"
	.string "Anything you catch there can't come\l"
	.string "home with you without an Import\l"
	.string "License.\p"
	.string "The Permit desk at Changu City Hall\n"
	.string "gives them out. Fetch yours, and we'll\l"
	.string "go.$"

SternHolon_EventScript_WhereTo_Text_6:
# 93 "data/scripts/stern_holon.pory"
	.string "Stern: Holon it is. Keep your eyes on\n"
	.string "the water. There's a gap in the reefs,\l"
	.string "and I'm the only one who knows it.$"

SternHolon_EventScript_WhereTo_Text_7:
# 101 "data/scripts/stern_holon.pory"
	.string "Take your time. I'll see to her engine.$"

SternHolon_EventScript_Jetty_Text_0:
# 111 "data/scripts/stern_holon.pory"
	.string "Stern: It hasn't changed a bit. Except\n"
	.string "for that tower.\p"
	.string "Sail back to Wavebreak Town?$"

SternHolon_EventScript_Jetty_Text_1:
# 113 "data/scripts/stern_holon.pory"
	.string "I'll wait. I've waited thirty years.\n"
	.string "Another hour won't hurt.$"

SternHolon_EventScript_Jetty_Text_2:
# 117 "data/scripts/stern_holon.pory"
	.string "Back to Tosa it is.$"
