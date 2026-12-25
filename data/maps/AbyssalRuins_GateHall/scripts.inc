AbyssalRuins_GateHall_MapScripts::
# 4 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_LOAD
# 10 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_LOAD:
# 5 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto_if_set FLAG_RUINS_LAMP_RUBBLE, AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_LOAD_3
	return

AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 6 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setmetatile 10, 1, 0x20c, TRUE
# 7 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setmetatile 10, 2, 0x26f, FALSE
	return

AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 5 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto_if_set FLAG_RUINS_LAMP_DARK, AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_LOAD_3:
# 5 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto_if_set FLAG_RUINS_LAMP_STILL, AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_LOAD_2
	return

AbyssalRuins_GateHall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 11 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setflag FLAG_RUINS_ENTERED
# 12 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	callnative AbyssalRuins_Scatter
	return


AbyssalRuins_GateHall_EventScript_PlaqueBreath::
# 17 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	lockall
# 18 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	msgbox AbyssalRuins_GateHall_EventScript_PlaqueBreath_Text_0
# 19 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Breath
# 20 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	releaseall
	return


AbyssalRuins_GateHall_EventScript_PlaqueLamps::
# 24 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	lockall
# 25 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	msgbox AbyssalRuins_GateHall_EventScript_PlaqueBreath_Text_0
# 26 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Lamps
# 27 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	releaseall
	return


AbyssalRuins_GateHall_EventScript_PlaqueWhere::
# 31 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	lockall
# 32 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	msgbox AbyssalRuins_GateHall_EventScript_PlaqueBreath_Text_0
# 33 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Where
# 34 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	releaseall
	return


AbyssalRuins_EventScript_Tug::
# 39 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	lockall
# 40 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	msgbox AbyssalRuins_EventScript_Tug_Text_0
# 41 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	releaseall
	return


AbyssalRuins_EventScript_OutOfAir::
# 45 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	lockall
# 46 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	msgbox AbyssalRuins_EventScript_OutOfAir_Text_0
# 47 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	closemessage
# 48 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_SEVII_AIR, RUINS_OUT_OF_AIR
# 49 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	warp MAP_EIGHT_ISLAND, 45, 27
# 50 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	waitstate
# 51 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	releaseall
	return


AbyssalRuins_EventScript_LampLit::
# 55 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto_if_set FLAG_RUINS_LAMP_RUBBLE, AbyssalRuins_EventScript_LampLit_4
AbyssalRuins_EventScript_LampLit_1:
	return

AbyssalRuins_EventScript_LampLit_2:
# 56 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	msgbox AbyssalRuins_EventScript_LampLit_Text_0
	goto AbyssalRuins_EventScript_LampLit_1

AbyssalRuins_EventScript_LampLit_3:
# 55 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto_if_set FLAG_RUINS_LAMP_DARK, AbyssalRuins_EventScript_LampLit_2
	goto AbyssalRuins_EventScript_LampLit_1

AbyssalRuins_EventScript_LampLit_4:
# 55 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto_if_set FLAG_RUINS_LAMP_STILL, AbyssalRuins_EventScript_LampLit_3
	goto AbyssalRuins_EventScript_LampLit_1


AbyssalRuins_EventScript_Spot::
# 63 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	callnative AbyssalRuins_SpotItem
# 64 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	finditem VAR_0x8005
	return


AbyssalRuins_EventScript_Spot1::
# 68 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 1
# 69 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot2::
# 73 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 2
# 74 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot3::
# 78 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 3
# 79 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot4::
# 83 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 4
# 84 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot5::
# 88 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 5
# 89 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot6::
# 93 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 6
# 94 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot7::
# 98 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 7
# 99 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot8::
# 103 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 8
# 104 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot9::
# 108 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 9
# 109 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot10::
# 113 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 10
# 114 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot11::
# 118 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 11
# 119 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


AbyssalRuins_EventScript_Spot12::
# 123 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	setvar VAR_0x8004, 12
# 124 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	goto AbyssalRuins_EventScript_Spot
	return


# 127 "data/maps/AbyssalRuins_GateHall/scripts.pory"

# 128 "data/maps/AbyssalRuins_GateHall/scripts.pory"
AbyssalRuins_Braille_Breath:
# 129 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 130 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "THE SEA LENDS\n"
# 131 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "YOU BREATH.\n"
# 132 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "IT WILL ASK\n"
# 133 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "FOR IT BACK.$"
# 134 "data/maps/AbyssalRuins_GateHall/scripts.pory"
AbyssalRuins_Braille_Lamps:
# 135 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 136 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "THREE LAMPS\n"
# 137 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "WAKE THE\n"
# 138 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "DEEP DOOR.$"
# 139 "data/maps/AbyssalRuins_GateHall/scripts.pory"
AbyssalRuins_Braille_Where:
# 140 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 141 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "WEST: STONE.\n"
# 142 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "EAST: STILL.\n"
# 143 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.braille "BEYOND: DARK.$"

AbyssalRuins_GateHall_EventScript_PlaqueBreath_Text_0:
# 18 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"

AbyssalRuins_EventScript_Tug_Text_0:
# 40 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.string "Your Pokémon tugs at you. It wants to\n"
	.string "go up.$"

AbyssalRuins_EventScript_OutOfAir_Text_0:
# 46 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.string "You're out of breath! Your Pokémon\n"
	.string "carries you up to the surface.$"

AbyssalRuins_EventScript_LampLit_Text_0:
# 56 "data/maps/AbyssalRuins_GateHall/scripts.pory"
	.string "Somewhere far off, stone grinds on\n"
	.string "stone.$"
