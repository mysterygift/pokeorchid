AbyssalRuins_EchoHalls_MapScripts::
# 4 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	callnative AbyssalRuins_Scatter
# 6 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_SEVII_ECHO, 3
	goto_if_ne AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 6 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	goto_if_set FLAG_ITEM_ABYSSAL_RUINS_ECHO_GOLD, AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 9 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_SEVII_ECHO, 3
	goto_if_ne AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
# 9 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	goto_if_set FLAG_ITEM_ABYSSAL_RUINS_ECHO_AMBER, AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_6:
# 12 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_SEVII_ECHO, 3
	goto_if_ne AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_11
# 12 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	goto_if_set FLAG_ITEM_ABYSSAL_RUINS_ECHO_SILVER, AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_11
	return

AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 7 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setflag FLAG_TEMP_1
	goto AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 10 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setflag FLAG_TEMP_2
	goto AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_6

AbyssalRuins_EchoHalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_11:
# 13 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setflag FLAG_TEMP_3
	return


AbyssalRuins_EchoHalls_EventScript_Plaque::
# 19 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	lockall
# 20 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	msgbox AbyssalRuins_EchoHalls_EventScript_Plaque_Text_0
# 21 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Echo
# 22 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	releaseall
	return


AbyssalRuins_EchoHalls_EventScript_West::
# 26 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setvar VAR_0x8004, 0
# 27 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	goto AbyssalRuins_EchoHalls_EventScript_Turn
	return


AbyssalRuins_EchoHalls_EventScript_North::
# 31 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setvar VAR_0x8004, 1
# 32 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	goto AbyssalRuins_EchoHalls_EventScript_Turn
	return


AbyssalRuins_EchoHalls_EventScript_East::
# 36 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setvar VAR_0x8004, 2
# 37 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	goto AbyssalRuins_EchoHalls_EventScript_Turn
	return


AbyssalRuins_EchoHalls_EventScript_Turn::
# 41 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	lockall
# 42 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	goto_if_set FLAG_RUINS_ECHO, AbyssalRuins_EchoHalls_EventScript_Turn_3
AbyssalRuins_EchoHalls_EventScript_Turn_1:
# 46 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_SEVII_ECHO, 0
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_21
AbyssalRuins_EchoHalls_EventScript_Turn_19:
# 48 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_SEVII_ECHO, 1
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_18
AbyssalRuins_EchoHalls_EventScript_Turn_16:
# 50 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_SEVII_ECHO, 2
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_15
AbyssalRuins_EchoHalls_EventScript_Turn_13:
# 52 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_SEVII_ECHO, 3
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_12
AbyssalRuins_EchoHalls_EventScript_Turn_11:
# 57 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setvar VAR_SEVII_ECHO, 0
AbyssalRuins_EchoHalls_EventScript_Turn_6:
# 59 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	warpsilent MAP_ABYSSAL_RUINS_ECHO_HALLS, 8, 11
# 60 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	waitstate
# 61 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	releaseall
	return

AbyssalRuins_EchoHalls_EventScript_Turn_2:
# 43 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	warp MAP_ABYSSAL_RUINS_OLDEST_DOOR, 0
# 44 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	waitstate
	goto AbyssalRuins_EchoHalls_EventScript_Turn_1

AbyssalRuins_EchoHalls_EventScript_Turn_3:
# 42 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_0x8004, 1
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_2
	goto AbyssalRuins_EchoHalls_EventScript_Turn_1

AbyssalRuins_EchoHalls_EventScript_Turn_7:
# 47 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setvar VAR_SEVII_ECHO, 1
	goto AbyssalRuins_EchoHalls_EventScript_Turn_6

AbyssalRuins_EchoHalls_EventScript_Turn_8:
# 49 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setvar VAR_SEVII_ECHO, 2
	goto AbyssalRuins_EchoHalls_EventScript_Turn_6

AbyssalRuins_EchoHalls_EventScript_Turn_9:
# 51 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setvar VAR_SEVII_ECHO, 3
	goto AbyssalRuins_EchoHalls_EventScript_Turn_6

AbyssalRuins_EchoHalls_EventScript_Turn_10:
# 53 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setflag FLAG_RUINS_ECHO
# 54 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	warp MAP_ABYSSAL_RUINS_OLDEST_DOOR, 0
# 55 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	waitstate
	goto AbyssalRuins_EchoHalls_EventScript_Turn_6

AbyssalRuins_EchoHalls_EventScript_Turn_12:
# 52 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_0x8004, 1
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_10
	goto AbyssalRuins_EchoHalls_EventScript_Turn_11

AbyssalRuins_EchoHalls_EventScript_Turn_15:
# 50 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_0x8004, 2
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_9
	goto AbyssalRuins_EchoHalls_EventScript_Turn_13

AbyssalRuins_EchoHalls_EventScript_Turn_18:
# 48 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_0x8004, 1
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_8
	goto AbyssalRuins_EchoHalls_EventScript_Turn_16

AbyssalRuins_EchoHalls_EventScript_Turn_21:
# 46 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Turn_7
	goto AbyssalRuins_EchoHalls_EventScript_Turn_19


AbyssalRuins_EchoHalls_EventScript_Gold::
# 65 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	finditem ITEM_RELIC_GOLD
# 66 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Gold_1
	return

AbyssalRuins_EchoHalls_EventScript_Gold_1:
# 67 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setflag FLAG_ITEM_ABYSSAL_RUINS_ECHO_GOLD
	return


AbyssalRuins_EchoHalls_EventScript_Amber::
# 72 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	finditem ITEM_OLD_AMBER
# 73 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Amber_1
	return

AbyssalRuins_EchoHalls_EventScript_Amber_1:
# 74 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setflag FLAG_ITEM_ABYSSAL_RUINS_ECHO_AMBER
	return


AbyssalRuins_EchoHalls_EventScript_Silver::
# 79 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	finditem ITEM_RELIC_SILVER
# 80 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq AbyssalRuins_EchoHalls_EventScript_Silver_1
	return

AbyssalRuins_EchoHalls_EventScript_Silver_1:
# 81 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	setflag FLAG_ITEM_ABYSSAL_RUINS_ECHO_SILVER
	return


# 85 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"

# 86 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
AbyssalRuins_Braille_Echo:
# 87 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 88 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	.braille "LEFT. AHEAD.\n"
# 89 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	.braille "RIGHT. AHEAD.$"

AbyssalRuins_EchoHalls_EventScript_Plaque_Text_0:
# 20 "data/maps/AbyssalRuins_EchoHalls/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"
