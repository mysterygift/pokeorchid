ChanguAirport_MapScripts::
# 2 "data/maps/ChanguAirport/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_1
	return


ChanguAirport_EventScript_TownSign::
# 11 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign0::
# 15 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_Sign0_1
# 18 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_1, MSGBOX_SIGN
	return

ChanguAirport_EventScript_Sign0_1:
# 16 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign1::
# 23 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Npc1::
# 27 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Npc2::
# 31 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Npc3::
# 35 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Npc4::
# 39 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_Npc4_1
# 42 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc4_Text_1, MSGBOX_NPC
	return

ChanguAirport_EventScript_Npc4_1:
# 40 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_TerminalWorker::
# 48 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TerminalWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_TownSign_Text_0:
# 11 "data/maps/ChanguAirport/scripts.pory"
	.string "Changu Airport\n"
	.string "“Tosa's door to the world.”$"

ChanguAirport_EventScript_Sign0_Text_0:
# 16 "data/maps/ChanguAirport/scripts.pory"
	.string "CHANGU AIRPORT TERMINAL\n"
	.string "Orchard Avenue shops. Step inside!$"

ChanguAirport_EventScript_Sign0_Text_1:
# 18 "data/maps/ChanguAirport/scripts.pory"
	.string "CHANGU AIRPORT TERMINAL\n"
	.string "Closed for refurbishment. Please use\l"
	.string "the train.$"

ChanguAirport_EventScript_Sign1_Text_0:
# 23 "data/maps/ChanguAirport/scripts.pory"
	.string "AIR CARGO\n"
	.string "Authorised personnel only.$"

ChanguAirport_EventScript_Npc1_Text_0:
# 27 "data/maps/ChanguAirport/scripts.pory"
	.string "Flights from Hoenn, Johto and Paldea all\n"
	.string "land here. Customs checks every single\l"
	.string "Poké Ball.$"

ChanguAirport_EventScript_Npc2_Text_0:
# 31 "data/maps/ChanguAirport/scripts.pory"
	.string "All imported Pokémon need a PokéPermit.\n"
	.string "No permit, no entry. We've caught a lot\l"
	.string "of smugglers lately.$"

ChanguAirport_EventScript_Npc3_Text_0:
# 35 "data/maps/ChanguAirport/scripts.pory"
	.string "I just flew in from Paldea! Is it always\n"
	.string "this humid?$"

ChanguAirport_EventScript_Npc4_Text_0:
# 40 "data/maps/ChanguAirport/scripts.pory"
	.string "The terminal's open again! There's a\n"
	.string "whole row of shops in there, all waiting\l"
	.string "for someone to run them.$"

ChanguAirport_EventScript_Npc4_Text_1:
# 42 "data/maps/ChanguAirport/scripts.pory"
	.string "The terminal's being refurbished, so\n"
	.string "everyone's taking the train into the\l"
	.string "city.$"

ChanguAirport_EventScript_TerminalWorker_Text_0:
# 48 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, the terminal's still a building\n"
	.string "site. The boss is waiting on a word from\l"
	.string "Larry, over at the Gym in Changu City.$"
