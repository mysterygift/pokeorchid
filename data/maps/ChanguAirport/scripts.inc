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
# 20 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_1, MSGBOX_SIGN
	return

ChanguAirport_EventScript_Sign0_1:
# 17 "data/maps/ChanguAirport/scripts.pory"
	callnative OrchardAvenue_BufferName
# 18 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign1::
# 25 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Npc1::
# 29 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Npc2::
# 33 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Npc3::
# 37 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Npc4::
# 41 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_Npc4_1
# 44 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc4_Text_1, MSGBOX_NPC
	return

ChanguAirport_EventScript_Npc4_1:
# 42 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_TerminalWorker::
# 50 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TerminalWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_TownSign_Text_0:
# 11 "data/maps/ChanguAirport/scripts.pory"
	.string "Changu Airport\n"
	.string "“Tosa's door to the world.”$"

ChanguAirport_EventScript_Sign0_Text_0:
# 18 "data/maps/ChanguAirport/scripts.pory"
	.string "{STR_VAR_1}\n"
	.string "{STR_VAR_2}$"

ChanguAirport_EventScript_Sign0_Text_1:
# 20 "data/maps/ChanguAirport/scripts.pory"
	.string "ORCHARD AVENUE\n"
	.string "Closed for refurbishment.$"

ChanguAirport_EventScript_Sign1_Text_0:
# 25 "data/maps/ChanguAirport/scripts.pory"
	.string "AIR CARGO\n"
	.string "Authorised personnel only.$"

ChanguAirport_EventScript_Npc1_Text_0:
# 29 "data/maps/ChanguAirport/scripts.pory"
	.string "Flights from Hoenn, Johto and Paldea all\n"
	.string "land here. Customs checks every single\l"
	.string "Poké Ball.$"

ChanguAirport_EventScript_Npc2_Text_0:
# 33 "data/maps/ChanguAirport/scripts.pory"
	.string "All imported Pokémon need a PokéPermit.\n"
	.string "No permit, no entry. We've caught a lot\l"
	.string "of smugglers lately.$"

ChanguAirport_EventScript_Npc3_Text_0:
# 37 "data/maps/ChanguAirport/scripts.pory"
	.string "I just flew in from Paldea! Is it always\n"
	.string "this humid?$"

ChanguAirport_EventScript_Npc4_Text_0:
# 42 "data/maps/ChanguAirport/scripts.pory"
	.string "Orchard Avenue's open! There's a whole\n"
	.string "row of shops in there, all waiting for\l"
	.string "someone to run them.$"

ChanguAirport_EventScript_Npc4_Text_1:
# 44 "data/maps/ChanguAirport/scripts.pory"
	.string "They're doing up that building by the\n"
	.string "cobbles. Shops, I heard. I hope they do\l"
	.string "sandwiches.$"

ChanguAirport_EventScript_TerminalWorker_Text_0:
# 50 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, Orchard Avenue's still a building\n"
	.string "site. The boss is waiting on a word from\l"
	.string "Larry, over at the Gym in Changu City.$"
