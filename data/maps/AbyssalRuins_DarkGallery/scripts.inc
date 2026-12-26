AbyssalRuins_DarkGallery_MapScripts::
# 3 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_DarkGallery_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AbyssalRuins_DarkGallery_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

AbyssalRuins_DarkGallery_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	callnative AbyssalRuins_Scatter
# 5 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	goto_if_unset FLAG_RUINS_LAMP_DARK, AbyssalRuins_DarkGallery_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

AbyssalRuins_DarkGallery_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	setflag FLAG_TEMP_1
	return

AbyssalRuins_DarkGallery_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 10 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, AbyssalRuins_DarkGallery_EventScript_Light
	.2byte 0


AbyssalRuins_DarkGallery_EventScript_Light::
# 15 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	setvar VAR_TEMP_1, 1
# 16 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	callnative AbyssalRuins_LightMon
# 17 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_lt AbyssalRuins_DarkGallery_EventScript_Light_1
	return

AbyssalRuins_DarkGallery_EventScript_Light_1:
# 18 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	lockall
# 19 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	bufferpartymonnick STR_VAR_1, VAR_RESULT
# 20 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	msgbox AbyssalRuins_DarkGallery_EventScript_Light_Text_0
# 21 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	releaseall
	return


AbyssalRuins_DarkGallery_EventScript_Plaque::
# 26 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	lockall
# 27 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	msgbox AbyssalRuins_DarkGallery_EventScript_Plaque_Text_0
# 28 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Dark
# 29 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	releaseall
	return


AbyssalRuins_DarkGallery_EventScript_Lamp::
# 33 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	lockall
# 34 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	goto_if_set FLAG_RUINS_LAMP_DARK, AbyssalRuins_DarkGallery_EventScript_Lamp_2
# 39 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	clearflag FLAG_TEMP_1
# 40 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	addobject LOCALID_RUINS_DARK_LAMP
# 41 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	msgbox AbyssalRuins_DarkGallery_EventScript_Lamp_Text_1
# 42 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	setflag FLAG_RUINS_LAMP_DARK
# 43 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	call AbyssalRuins_EventScript_LampLit
# 44 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	releaseall
	return

AbyssalRuins_DarkGallery_EventScript_Lamp_2:
# 35 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	msgbox AbyssalRuins_DarkGallery_EventScript_Lamp_Text_0
# 36 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	releaseall
	end


# 47 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"

# 48 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
AbyssalRuins_Braille_Dark:
# 49 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 50 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	.braille "NO SUN\n"
# 51 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	.braille "REACHES HERE.\n"
# 52 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	.braille "BRING A LIGHT\n"
# 53 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	.braille "THAT SWIMS.$"

AbyssalRuins_DarkGallery_EventScript_Light_Text_0:
# 20 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	.string "{STR_VAR_1}'s light fills the\n"
	.string "gallery.$"

AbyssalRuins_DarkGallery_EventScript_Plaque_Text_0:
# 27 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"

AbyssalRuins_DarkGallery_EventScript_Lamp_Text_0:
# 35 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	.string "The old lamp burns blue.$"

AbyssalRuins_DarkGallery_EventScript_Lamp_Text_1:
# 41 "data/maps/AbyssalRuins_DarkGallery/scripts.pory"
	.string "The old lamp flickers, then burns blue.$"
