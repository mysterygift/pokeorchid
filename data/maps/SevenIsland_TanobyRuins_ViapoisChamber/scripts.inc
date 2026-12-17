SevenIsland_TanobyRuins_ViapoisChamber_MapScripts::
# 2 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_ne SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

SevenIsland_TanobyRuins_ViapoisChamber_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	setflag FLAG_TEMP_11
	return


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Wall::
# 10 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Wall_Text_0, MSGBOX_SIGN
	return


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag::
# 15 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	lock
# 16 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	faceplayer
# 17 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_0
# 18 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_1
# 19 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_2
# 20 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	giveitem ITEM_EVIOLITE
# 21 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	setvar VAR_SEVII_SEVEN, SEVII_SEVEN_DONE
# 22 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	msgbox SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_3
# 23 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	closemessage
# 24 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 25 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	removeobject LOCALID_VIAPOIS_CRAG
# 26 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	playse SE_EXIT
# 27 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	delay 30
# 28 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 29 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	release
	end


SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Wall_Text_0:
# 10 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "There's a picture carved in the stone.\n"
	.string "The two are awake again, side by side,\l"
	.string "and nobody's standing between them.\p"
	.string "There are no islands in this one.$"

SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_0:
# 17 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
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
# 18 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "I took this last one for a warning. Now\n"
	.string "I'm not sure. Put your hand on it.\p"
	.string "…\p"
	.string "That's the same hum as the canyon. The\n"
	.string "same as my Gym, when a battle ends.\p"
	.string "I don't think it's the stone that's\n"
	.string "humming. I think the stone's listening.\l"
	.string "Somebody's turning over in their sleep.$"

SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_2:
# 19 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "Tell Celio what's on these walls, would\n"
	.string "you? I'd write, but by the time I've cut\l"
	.string "a letter, he'll be old.\p"
	.string "And have this. It turned up in the dust\n"
	.string "by the door. Somebody left it for\l"
	.string "whoever came next, and that's you.$"

SevenIsland_TanobyRuins_ViapoisChamber_EventScript_Crag_Text_3:
# 22 "data/maps/SevenIsland_TanobyRuins_ViapoisChamber/scripts.pory"
	.string "I'll stop here a minute, then go home.\n"
	.string "The Gym's always open to you. Mind the\l"
	.string "step. It's older than it looks.$"
