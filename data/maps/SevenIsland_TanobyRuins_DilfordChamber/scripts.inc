SevenIsland_TanobyRuins_DilfordChamber_MapScripts::
# 4 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SevenIsland_TanobyRuins_DilfordChamber_MapScripts_MAP_SCRIPT_ON_LOAD
# 7 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TanobyRuins_DilfordChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 10 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SevenIsland_TanobyRuins_DilfordChamber_MapScripts_MAP_SCRIPT_ON_RESUME
# 13 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SevenIsland_TanobyRuins_DilfordChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SevenIsland_TanobyRuins_DilfordChamber_MapScripts_MAP_SCRIPT_ON_LOAD:
# 5 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	special Tanoby_DrawChamber
	return

SevenIsland_TanobyRuins_DilfordChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	call UnownStory_EventScript_ChamberTransition
	return

SevenIsland_TanobyRuins_DilfordChamber_MapScripts_MAP_SCRIPT_ON_RESUME:
# 11 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	call UnownStory_EventScript_ChamberResume
	return

SevenIsland_TanobyRuins_DilfordChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 14 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SevenIsland_TanobyRuins_DilfordChamber_EventScript_Wake
	.2byte 0


SevenIsland_TanobyRuins_DilfordChamber_EventScript_Wall::
# 19 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_DilfordChamber_EventScript_Wall_Text_0, MSGBOX_SIGN
	return


SevenIsland_TanobyRuins_DilfordChamber_EventScript_Wake::
# 23 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	setvar VAR_0x8004, LOCALID_DILFORD_CYNTHIA
# 24 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	setvar VAR_0x8006, FALSE
# 25 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	goto UnownStory_EventScript_Wake
	return


SevenIsland_TanobyRuins_DilfordChamber_EventScript_Cynthia::
# 29 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	setvar VAR_0x8004, LOCALID_DILFORD_CYNTHIA
# 30 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	goto UnownStory_EventScript_ChamberCynthia
	return


SevenIsland_TanobyRuins_DilfordChamber_EventScript_Wall_Text_0:
# 19 "data/maps/SevenIsland_TanobyRuins_DilfordChamber/scripts.pory"
	.string "There's a picture carved in the stone.\n"
	.string "Fire on one side, water on the other,\l"
	.string "and a small figure coming down between\l"
	.string "them.\p"
	.string "It's been cut so lightly that you can't\n"
	.string "say whose shape it is. It might be a\l"
	.string "person. It might not.$"
