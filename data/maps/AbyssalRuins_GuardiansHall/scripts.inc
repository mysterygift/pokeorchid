AbyssalRuins_GuardiansHall_MapScripts::
# 3 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AbyssalRuins_GuardiansHall_MapScripts_MAP_SCRIPT_ON_LOAD
# 9 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_GuardiansHall_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbyssalRuins_GuardiansHall_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	goto_if_set FLAG_RUINS_GUARDIANS, AbyssalRuins_GuardiansHall_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

AbyssalRuins_GuardiansHall_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	setmetatile 10, 1, 0x20c, TRUE
# 6 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	setmetatile 10, 2, 0x26f, FALSE
	return

AbyssalRuins_GuardiansHall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 10 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	setvar VAR_SEVII_ECHO, 0
# 11 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	callnative AbyssalRuins_Scatter
# 12 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	goto_if_set FLAG_RUINS_GUARDIANS, AbyssalRuins_GuardiansHall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

AbyssalRuins_GuardiansHall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 13 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	setobjectxyperm LOCALID_RUINS_GUARDIAN_1, 6, 8
# 14 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	setobjectxyperm LOCALID_RUINS_GUARDIAN_2, 14, 8
	return


AbyssalRuins_GuardiansHall_EventScript_Plaque::
# 20 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	lockall
# 21 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	msgbox AbyssalRuins_GuardiansHall_EventScript_Plaque_Text_0
# 22 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Guardians
# 23 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	releaseall
	return


AbyssalRuins_GuardiansHall_EventScript_Open::
# 27 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	lockall
# 28 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	playse SE_M_STRENGTH
# 29 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	msgbox AbyssalRuins_GuardiansHall_EventScript_Open_Text_0
# 30 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	closemessage
# 31 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	setflag FLAG_RUINS_GUARDIANS
# 32 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	setmetatile 10, 1, 0x20c, TRUE
# 33 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	setmetatile 10, 2, 0x26f, FALSE
# 34 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	special DrawWholeMapView
# 35 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	releaseall
	return


# 38 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"

# 39 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
AbyssalRuins_Braille_Guardians:
# 40 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 41 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	.braille "THE GUARDIANS\n"
# 42 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	.braille "SIT ON THEIR\n"
# 43 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	.braille "STONES. THEN\n"
# 44 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	.braille "WE OPEN.$"

AbyssalRuins_GuardiansHall_EventScript_Plaque_Text_0:
# 21 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"

AbyssalRuins_GuardiansHall_EventScript_Open_Text_0:
# 29 "data/maps/AbyssalRuins_GuardiansHall/scripts.pory"
	.string "The guardians are home. The door opens.$"
