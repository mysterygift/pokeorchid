CorralCity_MapScripts::
# 2 "data/maps/CorralCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, CorralCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

CorralCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/CorralCity/scripts.pory"
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	return


CorralCity_EventScript_TownSign::
# 8 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


CorralCity_EventScript_GymSign::
# 12 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


CorralCity_EventScript_Npc1::
# 16 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_Npc2::
# 20 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_Npc3::
# 24 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_Npc4::
# 28 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_Npc5::
# 32 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


CorralCity_EventScript_NightSafariSign::
# 36 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_NightSafariSign_Text_0, MSGBOX_SIGN
	return


CorralCity_EventScript_UncleRaj::
# 41 "data/maps/CorralCity/scripts.pory"
	lock
# 42 "data/maps/CorralCity/scripts.pory"
	faceplayer
# 43 "data/maps/CorralCity/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_DIVE, CorralCity_EventScript_UncleRaj_2
CorralCity_EventScript_UncleRaj_1:
# 53 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_2
# 54 "data/maps/CorralCity/scripts.pory"
	release
	return

CorralCity_EventScript_UncleRaj_2:
# 44 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_0
# 45 "data/maps/CorralCity/scripts.pory"
	giveitem ITEM_HM_DIVE
# 46 "data/maps/CorralCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq CorralCity_EventScript_UncleRaj_5
# 51 "data/maps/CorralCity/scripts.pory"
	setflag FLAG_RECEIVED_HM_DIVE
	goto CorralCity_EventScript_UncleRaj_1

CorralCity_EventScript_UncleRaj_5:
# 47 "data/maps/CorralCity/scripts.pory"
	msgbox CorralCity_EventScript_UncleRaj_Text_1
# 48 "data/maps/CorralCity/scripts.pory"
	release
	end


CorralCity_EventScript_TownSign_Text_0:
# 8 "data/maps/CorralCity/scripts.pory"
	.string "Corral City\n"
	.string "“Sun, sea and Pokétopia.”$"

CorralCity_EventScript_GymSign_Text_0:
# 12 "data/maps/CorralCity/scripts.pory"
	.string "Corral City Pokémon Gym\n"
	.string "Leader: Marina. Water-type Pokémon.$"

CorralCity_EventScript_Npc1_Text_0:
# 16 "data/maps/CorralCity/scripts.pory"
	.string "Marina's Gym is right by the water. They\n"
	.string "say she's mastered the seas\l"
	.string "themselves.$"

CorralCity_EventScript_Npc2_Text_0:
# 20 "data/maps/CorralCity/scripts.pory"
	.string "I'm going to swim to the little islands!\n"
	.string "Mum says I need a boat first. And to\l"
	.string "learn to swim.$"

CorralCity_EventScript_Npc3_Text_0:
# 24 "data/maps/CorralCity/scripts.pory"
	.string "Follow the beach east and you'll come to\n"
	.string "the boardwalk. It goes all the way out\l"
	.string "to Battle Resort, over the water.$"

CorralCity_EventScript_Npc4_Text_0:
# 28 "data/maps/CorralCity/scripts.pory"
	.string "The Night Safari is at Pokétopia Gate,\n"
	.string "along the coast road. After dark, the\l"
	.string "Pokémon wake up!$"

CorralCity_EventScript_Npc5_Text_0:
# 32 "data/maps/CorralCity/scripts.pory"
	.string "I came to Pokétopia for a quiet holiday.\n"
	.string "Then I found the ice cream stall.$"

CorralCity_EventScript_NightSafariSign_Text_0:
# 36 "data/maps/CorralCity/scripts.pory"
	.string "Pokétopia Night Safari\n"
	.string "Entrance at Pokétopia Gate. Follow the\l"
	.string "coast road west.$"

CorralCity_EventScript_UncleRaj_Text_0:
# 44 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Off to see Marina? You won't\n"
	.string "get far on the surface.\p"
	.string "I dived for pearls off this coast for\n"
	.string "thirty years. My knees say no now, so\l"
	.string "you have this.$"

CorralCity_EventScript_UncleRaj_Text_1:
# 47 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Your Bag's full, lah. Make\n"
	.string "some room first.$"

CorralCity_EventScript_UncleRaj_Text_2:
# 53 "data/maps/CorralCity/scripts.pory"
	.string "Uncle Raj: Dive where the water's dark,\n"
	.string "and come up where the sand's pale.\l"
	.string "You'll need five Badges before your\l"
	.string "Pokémon will try it.$"
