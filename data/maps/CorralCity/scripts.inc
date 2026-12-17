CorralCity_MapScripts::
# 5 "data/maps/CorralCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, CorralCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

CorralCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/CorralCity/scripts.pory"
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
# 7 "data/maps/CorralCity/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, CorralCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

CorralCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/CorralCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	return


CorralCity_EventScript_TownSign::
# 14 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


CorralCity_EventScript_GymSign::
# 18 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


CorralCity_EventScript_Npc1::
# 22 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_Npc2::
# 26 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_Npc3::
# 30 "data/maps/CorralCity/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, CorralCity_EventScript_Npc3_2
# 34 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc3_Text_1, MSGBOX_NPC
	return

CorralCity_EventScript_Npc3_2:
# 31 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	end


CorralCity_EventScript_Npc4::
# 38 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_Npc5::
# 42 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_NightSafariSign::
# 46 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_NightSafariSign_Text_0, MSGBOX_SIGN
	return


CorralCity_EventScript_UncleRaj::
# 51 "data/maps/CorralCity/scripts.pory"
	lock
# 52 "data/maps/CorralCity/scripts.pory"
	faceplayer
# 53 "data/maps/CorralCity/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_DIVE, CorralCity_EventScript_UncleRaj_2
CorralCity_EventScript_UncleRaj_1:
# 63 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_2
# 64 "data/maps/CorralCity/scripts.pory"
	release
	return

CorralCity_EventScript_UncleRaj_2:
# 54 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_0
# 55 "data/maps/CorralCity/scripts.pory"
	giveitem ITEM_HM_DIVE
# 56 "data/maps/CorralCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq CorralCity_EventScript_UncleRaj_5
# 61 "data/maps/CorralCity/scripts.pory"
	setflag FLAG_RECEIVED_HM_DIVE
	goto CorralCity_EventScript_UncleRaj_1

CorralCity_EventScript_UncleRaj_5:
# 57 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_1
# 58 "data/maps/CorralCity/scripts.pory"
	release
	end


CorralCity_EventScript_BoardwalkShut::
# 68 "data/maps/CorralCity/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 69 "data/maps/CorralCity/scripts.pory"
	compare VAR_RESULT, DIR_EAST
	goto_if_ne CorralCity_EventScript_BoardwalkShut_2
# 72 "data/maps/CorralCity/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, CorralCity_EventScript_BoardwalkShut_5
# 76 "data/maps/CorralCity/scripts.pory"
	lockall
# 77 "data/maps/CorralCity/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 78 "data/maps/CorralCity/scripts.pory"
	compare VAR_0x8005, 36
	goto_if_ge CorralCity_EventScript_BoardwalkShut_8
# 81 "data/maps/CorralCity/scripts.pory"
	applymovement LOCALID_CORRAL_BOARDWALK_ATTENDANT, Common_Movement_ExclamationMark
# 82 "data/maps/CorralCity/scripts.pory"
	waitmovement 0
# 83 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_BoardwalkShut_Text_1
CorralCity_EventScript_BoardwalkShut_7:
# 85 "data/maps/CorralCity/scripts.pory"
	closemessage
# 86 "data/maps/CorralCity/scripts.pory"
	applymovement LOCALID_PLAYER, CorralCity_EventScript_BoardwalkShut_Movement_0
# 87 "data/maps/CorralCity/scripts.pory"
	waitmovement 0
# 88 "data/maps/CorralCity/scripts.pory"
	releaseall
	return

CorralCity_EventScript_BoardwalkShut_2:
	end

CorralCity_EventScript_BoardwalkShut_5:
# 73 "data/maps/CorralCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	end

CorralCity_EventScript_BoardwalkShut_8:
# 79 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_BoardwalkShut_Text_0
	goto CorralCity_EventScript_BoardwalkShut_7


CorralCity_EventScript_BoardwalkAttendant::
# 92 "data/maps/CorralCity/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, CorralCity_EventScript_BoardwalkAttendant_2
# 96 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_BoardwalkAttendant_Text_1, MSGBOX_NPC
	return

CorralCity_EventScript_BoardwalkAttendant_2:
# 93 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_BoardwalkAttendant_Text_0, MSGBOX_NPC
	end


# 86 "data/maps/CorralCity/scripts.pory"
CorralCity_EventScript_BoardwalkShut_Movement_0:
# 86 "data/maps/CorralCity/scripts.pory"
	walk_left
	step_end

CorralCity_EventScript_TownSign_Text_0:
# 14 "data/maps/CorralCity/scripts.pory"
	.string "Corral City\n"
	.string "“Sun, sea and Pokétopia.”$"

CorralCity_EventScript_GymSign_Text_0:
# 18 "data/maps/CorralCity/scripts.pory"
	.string "Corral City Pokémon Gym\n"
	.string "Leader: Marina. Water-type Pokémon.$"

CorralCity_EventScript_Npc1_Text_0:
# 22 "data/maps/CorralCity/scripts.pory"
	.string "Marina's Gym is right by the water. They\n"
	.string "say she's mastered the seas\l"
	.string "themselves.$"

CorralCity_EventScript_Npc2_Text_0:
# 26 "data/maps/CorralCity/scripts.pory"
	.string "I'm going to swim to the little islands!\n"
	.string "Mum says I need a boat first. And to\l"
	.string "learn to swim.$"

CorralCity_EventScript_Npc3_Text_0:
# 31 "data/maps/CorralCity/scripts.pory"
	.string "There's a boardwalk at the east end of\n"
	.string "the beach. It goes all the way out to\l"
	.string "Battle Resort, over the water.\p"
	.string "It isn't open yet, though. I've been to\n"
	.string "look three times.$"

CorralCity_EventScript_Npc3_Text_1:
# 34 "data/maps/CorralCity/scripts.pory"
	.string "Follow the beach east and you'll come to\n"
	.string "the boardwalk. It goes all the way out\l"
	.string "to Battle Resort, over the water.$"

CorralCity_EventScript_Npc4_Text_0:
# 38 "data/maps/CorralCity/scripts.pory"
	.string "The Night Safari is at Pokétopia Gate,\n"
	.string "along the coast road. After dark, the\l"
	.string "Pokémon wake up!$"

CorralCity_EventScript_Npc5_Text_0:
# 42 "data/maps/CorralCity/scripts.pory"
	.string "I came to Pokétopia for a quiet holiday.\n"
	.string "Then I found the ice cream stall.$"

CorralCity_EventScript_NightSafariSign_Text_0:
# 46 "data/maps/CorralCity/scripts.pory"
	.string "Pokétopia Night Safari\n"
	.string "Entrance at Pokétopia Gate. Follow the\l"
	.string "coast road west.$"

CorralCity_EventScript_UncleRaj_Text_0:
# 54 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Off to see Marina? You won't\n"
	.string "get far on the surface.\p"
	.string "I dived for pearls off this coast for\n"
	.string "thirty years. My knees say no now, so\l"
	.string "you have this.$"

CorralCity_EventScript_UncleRaj_Text_1:
# 57 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Your Bag's full, lah. Make\n"
	.string "some room first.$"

CorralCity_EventScript_UncleRaj_Text_2:
# 63 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Dive where the water's dark,\n"
	.string "and come up where the sand's pale.\l"
	.string "You'll need five Badges before your\l"
	.string "Pokémon will try it.$"

CorralCity_EventScript_BoardwalkShut_Text_0:
# 79 "data/maps/CorralCity/scripts.pory"
	.string "Somebody's blowing a whistle on the\n"
	.string "beach!\p"
	.string "“Come back, please! Battle Resort isn't\n"
	.string "open yet, and that goes for the water\l"
	.string "too!”$"

CorralCity_EventScript_BoardwalkShut_Text_1:
# 83 "data/maps/CorralCity/scripts.pory"
	.string "Sorry, the boardwalk's shut! Battle\n"
	.string "Resort opens on the same day as the\l"
	.string "Battle Park.\p"
	.string "Nobody's told us which day that is.$"

CorralCity_EventScript_BoardwalkAttendant_Text_0:
# 93 "data/maps/CorralCity/scripts.pory"
	.string "The boardwalk's open! Keep going east,\n"
	.string "and you'll walk over the sea all the way\l"
	.string "to Battle Resort.$"

CorralCity_EventScript_BoardwalkAttendant_Text_1:
# 96 "data/maps/CorralCity/scripts.pory"
	.string "Battle Resort isn't open yet. It opens\n"
	.string "on the same day as the Battle Park.\p"
	.string "Until then I stand here and tell people\n"
	.string "it isn't open yet. I'm getting very good\l"
	.string "at it.$"
