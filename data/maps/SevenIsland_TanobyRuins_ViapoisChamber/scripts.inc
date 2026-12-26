SevenIsland_TanobyRuins_ViapoisChamber_MapScripts::
# 4 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_LOAD
# 7 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 13 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_RESUME
# 16 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_LOAD:
# 5 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	special Tanoby_DrawChamber
	return

SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_ne SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	call UnownStory_EventScript_ChamberTransition
	return

SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 9 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	setflag FLAG_TEMP_11
	goto SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_RESUME:
# 14 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	call UnownStory_EventScript_ChamberResume
	return

SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 17 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Wake
	.2byte 0


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Wall::
# 22 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Wall_Text_0, MSGBOX_SIGN
	return


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag::
# 27 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	lock
# 28 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	faceplayer
# 29 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_0
# 30 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_1
# 31 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_2
# 32 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	giveitem ITEM_EVIOLITE
# 33 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	setvar VAR_SEVII_SEVEN, SEVII_SEVEN_DONE
# 34 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_3
# 35 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	closemessage
# 36 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 37 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	removeobject LOCALID_VIAPOIS_CRAG
# 38 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	playse SE_EXIT
# 39 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	delay 30
# 40 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 41 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	release
	end


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Wake::
# 46 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	setvar VAR_0x8004, LOCALID_VIAPOIS_CYNTHIA
# 47 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	setvar VAR_0x8006, TRUE
# 48 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	goto UnownStory_EventScript_Wake
	return


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Cynthia::
# 52 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	setvar VAR_0x8004, LOCALID_VIAPOIS_CYNTHIA
# 53 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	goto UnownStory_EventScript_ChamberCynthia
	return


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_WayDown::
# 58 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	special Tanoby_CountAwake
# 59 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	compare VAR_RESULT, 7
	goto_if_eq SevenIsland_TanobyRuins_ViapoisChamber_EventScript_WayDown_1
	return

SevenIsland_TanobyRuins_ViapoisChamber_EventScript_WayDown_1:
# 60 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_HEART, 0
	return


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Wall_Text_0:
# 22 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "There's a picture carved in the stone.\n"
	.string "The two are awake again, side by side,\l"
	.string "and nobody's standing between them.\p"
	.string "There are no islands in this one.$"

SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_0:
# 29 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "You read them all? Good. So did I, in the\n"
	.string "wrong order. It doesn't cheer up either\l"
	.string "way round.\p"
	.string "Two sleepers. One under the fire, one\n"
	.string "under the sea. They woke up once, and\l"
	.string "there was no room left for anybody.\p"
	.string "Then somebody stood between them. My\n"
	.string "grandmother said it was a person. My\l"
	.string "grandfather said it was a Pokémon. They\l"
	.string "were married for fifty years and they\l"
	.string "never settled it.\p"
	.string "The stone doesn't say, either. It only\n"
	.string "says that somebody did.$"

SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_1:
# 30 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "I took this last one for a warning. Now\n"
	.string "I'm not sure. Put your hand on it.\p"
	.string "…\p"
	.string "That's the same hum as the canyon. The\n"
	.string "same as my Gym, when a battle ends.\p"
	.string "I don't think it's the stone that's\n"
	.string "humming. I think the stone's listening.\l"
	.string "Somebody's turning over in their sleep.$"

SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_2:
# 31 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "Tell Celio what's on these walls, would\n"
	.string "you? I'd write, but by the time I've cut\l"
	.string "a letter, he'll be old.\p"
	.string "And have this. It turned up in the dust\n"
	.string "by the door. Somebody left it for\l"
	.string "whoever came next, and that's you.$"

SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_3:
# 34 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "I'll stop here a minute, then go home.\n"
	.string "The Gym's always open to you. Mind the\l"
	.string "step. It's older than it looks.$"
