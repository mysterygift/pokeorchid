SevenIsland_SevaultCanyon_TanobyKey_MapScripts::
# 4 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_SevaultCanyon_TanobyKey_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SevenIsland_SevaultCanyon_TanobyKey_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

SevenIsland_SevaultCanyon_TanobyKey_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_ne SevenIsland_SevaultCanyon_TanobyKey_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 9 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setflag FLAG_SYS_USE_STRENGTH
	return

SevenIsland_SevaultCanyon_TanobyKey_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setflag FLAG_TEMP_11
	return

SevenIsland_SevaultCanyon_TanobyKey_MapScripts_MAP_SCRIPT_ON_RESUME:
# 13 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_eq SevenIsland_SevaultCanyon_TanobyKey_MapScripts_MAP_SCRIPT_ON_RESUME_1
	return

SevenIsland_SevaultCanyon_TanobyKey_MapScripts_MAP_SCRIPT_ON_RESUME_1:
# 14 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setflag FLAG_SYS_USE_STRENGTH
	return


SevenIsland_SevaultCanyon_TanobyKey_EventScript_Crag::
# 20 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	lock
# 21 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	faceplayer
# 22 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_TanobyKey_EventScript_Crag_Text_0
# 23 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	release
	end


SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled::
# 29 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	lockall
# 30 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	playse SE_M_EARTHQUAKE
# 31 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setvar VAR_0x8004, 1
# 32 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setvar VAR_0x8005, 1
# 33 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setvar VAR_0x8006, 16
# 34 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setvar VAR_0x8007, 4
# 35 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	special ShakeCamera
# 36 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	waitstate
# 37 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_lt SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_2
# 42 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_gt SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_5
# 47 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setvar VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
# 48 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	setflag FLAG_SEVII_TANOBY_OPEN
# 49 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_Text_2
# 50 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	closemessage
# 51 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	delay 20
# 52 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	applymovement LOCALID_TANOBY_KEY_CRAG, Common_Movement_FacePlayer
# 53 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	waitmovement 0
# 54 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_Text_3
# 55 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	closemessage
# 56 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 57 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	removeobject LOCALID_TANOBY_KEY_CRAG
# 58 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	playse SE_EXIT
# 59 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	delay 30
# 60 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 61 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_2:
# 38 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_Text_0
# 39 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	releaseall
	end

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_5:
# 43 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_Text_1
# 44 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	releaseall
	end


SevenIsland_SevaultCanyon_TanobyKey_EventScript_Crag_Text_0:
# 22 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	.string "This is the Key. Seven stones, and\n"
	.string "seven hollows in the floor to put them\l"
	.string "in. You don't turn it. You fill it.\p"
	.string "I've been round and loosened them all,\n"
	.string "so you won't need Strength. They're\l"
	.string "heavy, but they're willing.\p"
	.string "If you shut yourself in, hop down off\n"
	.string "the ledge. Whoever cut this floor\l"
	.string "thought of that. I like them for it.\p"
	.string "If you get in a muddle, go outside and\n"
	.string "come back. I'll have put them where they\l"
	.string "were.$"

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_Text_0:
# 38 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	.string "Every hollow has a stone in it.\n"
	.string "Something hummed, deep under the floor,\l"
	.string "and then it stopped.\p"
	.string "It felt as if it was waiting for\n"
	.string "somebody who knows the stone.$"

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_Text_1:
# 43 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	.string "Every hollow has a stone in it. The floor\n"
	.string "hummed, as if it were pleased.$"

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_Text_2:
# 49 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	.string "Every hollow has a stone in it. A long\n"
	.string "way off, something heavy slid open.\l"
	.string "Then another, and another…$"

SevenIsland_SevaultCanyon_TanobyKey_EventScript_Filled_Text_3:
# 54 "data/maps/SevenIsland_SevaultCanyon_TanobyKey/scripts.pory"
	.string "Shh. Count them.\p"
	.string "…\p"
	.string "Seven. That's the lot. Well, now. I'd have\n"
	.string "put a clean shirt on.\p"
	.string "The doors are down in Tanoby Ruins, at\n"
	.string "the bottom of the canyon. Monean's the\l"
	.string "furthest east, and Viapois is the\l"
	.string "furthest west.\p"
	.string "Read them in that order, if you can. I'll\n"
	.string "go on ahead to Viapois and see how it\l"
	.string "ends. I always read the last page first.$"
