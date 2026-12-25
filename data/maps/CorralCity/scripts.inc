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
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq CorralCity_EventScript_Npc2_1
# 28 "data/maps/CorralCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq CorralCity_EventScript_Npc2_2
# 30 "data/maps/CorralCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge CorralCity_EventScript_Npc2_3
# 33 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc2_Text_3, MSGBOX_NPC
	return

CorralCity_EventScript_Npc2_1:
# 27 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

CorralCity_EventScript_Npc2_2:
# 29 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc2_Text_1, MSGBOX_NPC
	return

CorralCity_EventScript_Npc2_3:
# 31 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc2_Text_2, MSGBOX_NPC
	return


CorralCity_EventScript_Npc3::
# 38 "data/maps/CorralCity/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, CorralCity_EventScript_Npc3_2
# 42 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc3_Text_1, MSGBOX_NPC
	return

CorralCity_EventScript_Npc3_2:
# 39 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	end


CorralCity_EventScript_Npc4::
# 46 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_Npc5::
# 50 "data/maps/CorralCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq CorralCity_EventScript_Npc5_1
# 50 "data/maps/CorralCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq CorralCity_EventScript_Npc5_1
# 52 "data/maps/CorralCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge CorralCity_EventScript_Npc5_2
# 55 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc5_Text_2, MSGBOX_NPC
	return

CorralCity_EventScript_Npc5_1:
# 51 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return

CorralCity_EventScript_Npc5_2:
# 53 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc5_Text_1, MSGBOX_NPC
	return


CorralCity_EventScript_NightSafariSign::
# 60 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_NightSafariSign_Text_0, MSGBOX_SIGN
	return


CorralCity_EventScript_UncleRaj::
# 65 "data/maps/CorralCity/scripts.pory"
	lock
# 66 "data/maps/CorralCity/scripts.pory"
	faceplayer
# 67 "data/maps/CorralCity/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_DIVE, CorralCity_EventScript_UncleRaj_2
CorralCity_EventScript_UncleRaj_1:
# 77 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_2
# 78 "data/maps/CorralCity/scripts.pory"
	release
	return

CorralCity_EventScript_UncleRaj_2:
# 68 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_0
# 69 "data/maps/CorralCity/scripts.pory"
	giveitem ITEM_HM_DIVE
# 70 "data/maps/CorralCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq CorralCity_EventScript_UncleRaj_5
# 75 "data/maps/CorralCity/scripts.pory"
	setflag FLAG_RECEIVED_HM_DIVE
	goto CorralCity_EventScript_UncleRaj_1

CorralCity_EventScript_UncleRaj_5:
# 71 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_1
# 72 "data/maps/CorralCity/scripts.pory"
	release
	end


CorralCity_EventScript_BoardwalkShut::
# 82 "data/maps/CorralCity/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 83 "data/maps/CorralCity/scripts.pory"
	compare VAR_RESULT, DIR_EAST
	goto_if_ne CorralCity_EventScript_BoardwalkShut_2
# 86 "data/maps/CorralCity/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, CorralCity_EventScript_BoardwalkShut_5
# 90 "data/maps/CorralCity/scripts.pory"
	lockall
# 91 "data/maps/CorralCity/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 92 "data/maps/CorralCity/scripts.pory"
	compare VAR_0x8005, 36
	goto_if_ge CorralCity_EventScript_BoardwalkShut_8
# 95 "data/maps/CorralCity/scripts.pory"
	applymovement LOCALID_CORRAL_BOARDWALK_ATTENDANT, Common_Movement_ExclamationMark
# 96 "data/maps/CorralCity/scripts.pory"
	waitmovement 0
# 97 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_BoardwalkShut_Text_1
CorralCity_EventScript_BoardwalkShut_7:
# 99 "data/maps/CorralCity/scripts.pory"
	closemessage
# 100 "data/maps/CorralCity/scripts.pory"
	applymovement LOCALID_PLAYER, CorralCity_EventScript_BoardwalkShut_Movement_0
# 101 "data/maps/CorralCity/scripts.pory"
	waitmovement 0
# 102 "data/maps/CorralCity/scripts.pory"
	releaseall
	return

CorralCity_EventScript_BoardwalkShut_2:
	end

CorralCity_EventScript_BoardwalkShut_5:
# 87 "data/maps/CorralCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	end

CorralCity_EventScript_BoardwalkShut_8:
# 93 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_BoardwalkShut_Text_0
	goto CorralCity_EventScript_BoardwalkShut_7


CorralCity_EventScript_BoardwalkAttendant::
# 106 "data/maps/CorralCity/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, CorralCity_EventScript_BoardwalkAttendant_2
# 110 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_BoardwalkAttendant_Text_1, MSGBOX_NPC
	return

CorralCity_EventScript_BoardwalkAttendant_2:
# 107 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_BoardwalkAttendant_Text_0, MSGBOX_NPC
	end


# 100 "data/maps/CorralCity/scripts.pory"
CorralCity_EventScript_BoardwalkShut_Movement_0:
# 100 "data/maps/CorralCity/scripts.pory"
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
# 27 "data/maps/CorralCity/scripts.pory"
	.string "I had a shower for a whole HOUR. Don't\n"
	.string "tell Marina.$"

CorralCity_EventScript_Npc2_Text_1:
# 29 "data/maps/CorralCity/scripts.pory"
	.string "We picked up all the rubbish on the\n"
	.string "beach! The Krabby watched us do it.$"

CorralCity_EventScript_Npc2_Text_2:
# 31 "data/maps/CorralCity/scripts.pory"
	.string "I only get two minutes in the shower!\n"
	.string "I've still got half the beach on me.$"

CorralCity_EventScript_Npc2_Text_3:
# 33 "data/maps/CorralCity/scripts.pory"
	.string "I'm going to swim to the little islands!\n"
	.string "Mum says I need a boat first. And to\l"
	.string "learn to swim.$"

CorralCity_EventScript_Npc3_Text_0:
# 39 "data/maps/CorralCity/scripts.pory"
	.string "There's a boardwalk at the east end of\n"
	.string "the beach. It goes all the way out to\l"
	.string "Battle Resort, over the water.\p"
	.string "It isn't open yet, though. I've been to\n"
	.string "look three times.$"

CorralCity_EventScript_Npc3_Text_1:
# 42 "data/maps/CorralCity/scripts.pory"
	.string "Follow the beach east and you'll come to\n"
	.string "the boardwalk. It goes all the way out\l"
	.string "to Battle Resort, over the water.$"

CorralCity_EventScript_Npc4_Text_0:
# 46 "data/maps/CorralCity/scripts.pory"
	.string "The Night Safari is at Pokétopia Gate,\n"
	.string "along the coast road. After dark, the\l"
	.string "Pokémon wake up!$"

CorralCity_EventScript_Npc5_Text_0:
# 51 "data/maps/CorralCity/scripts.pory"
	.string "I came to Pokétopia for a quiet holiday.\n"
	.string "Then I found the ice cream stall.$"

CorralCity_EventScript_Npc5_Text_1:
# 53 "data/maps/CorralCity/scripts.pory"
	.string "I've had ice cream for every meal this\n"
	.string "week. I dream about soup.$"

CorralCity_EventScript_Npc5_Text_2:
# 55 "data/maps/CorralCity/scripts.pory"
	.string "There's hardly any water, so I'm living\n"
	.string "on ice cream. It's a hard life.$"

CorralCity_EventScript_NightSafariSign_Text_0:
# 60 "data/maps/CorralCity/scripts.pory"
	.string "Pokétopia Night Safari\n"
	.string "Entrance at Pokétopia Gate. Follow the\l"
	.string "coast road west.$"

CorralCity_EventScript_UncleRaj_Text_0:
# 68 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Off to see Marina? You won't\n"
	.string "get far on the surface.\p"
	.string "I dived for pearls off this coast for\n"
	.string "thirty years. My knees say no now, so\l"
	.string "you have this.$"

CorralCity_EventScript_UncleRaj_Text_1:
# 71 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Your Bag's full, lah. Make\n"
	.string "some room first.$"

CorralCity_EventScript_UncleRaj_Text_2:
# 77 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Dive where the water's dark,\n"
	.string "and come up where the sand's pale.\l"
	.string "Marina's Gym lends you a licence.\l"
	.string "Anywhere else, you'll need her Badge.$"

CorralCity_EventScript_BoardwalkShut_Text_0:
# 93 "data/maps/CorralCity/scripts.pory"
	.string "Somebody's blowing a whistle on the\n"
	.string "beach!\p"
	.string "“Come back, please! Battle Resort isn't\n"
	.string "open yet, and that goes for the water\l"
	.string "too!”$"

CorralCity_EventScript_BoardwalkShut_Text_1:
# 97 "data/maps/CorralCity/scripts.pory"
	.string "Sorry, the boardwalk's shut! Battle\n"
	.string "Resort opens on the same day as the\l"
	.string "Battle Park.\p"
	.string "Nobody's told us which day that is.$"

CorralCity_EventScript_BoardwalkAttendant_Text_0:
# 107 "data/maps/CorralCity/scripts.pory"
	.string "The boardwalk's open! Keep going east,\n"
	.string "and you'll walk over the sea all the way\l"
	.string "to Battle Resort.$"

CorralCity_EventScript_BoardwalkAttendant_Text_1:
# 110 "data/maps/CorralCity/scripts.pory"
	.string "Battle Resort isn't open yet. It opens\n"
	.string "on the same day as the Battle Park.\p"
	.string "Until then I stand here and tell people\n"
	.string "it isn't open yet. I'm getting very good\l"
	.string "at it.$"
