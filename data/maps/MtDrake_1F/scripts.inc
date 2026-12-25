MtDrake_1F_MapScripts::
# 3 "data/maps/MtDrake_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/MtDrake_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtDrake_1F/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGIELEKI, MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
	return

MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/MtDrake_1F/scripts.pory"
	setflag FLAG_HIDE_MT_DRAKE_1F_GRUNTS
	return

MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 4 "data/maps/MtDrake_1F/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGIROCK, MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_6
	return

MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 4 "data/maps/MtDrake_1F/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGISTEEL, MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	return

MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_6:
# 4 "data/maps/MtDrake_1F/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGICE, MtDrake_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD:
# 9 "data/maps/MtDrake_1F/scripts.pory"
	goto_if_unset FLAG_HIDE_MT_DRAKE_1F_GRUNTS, MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD_2
MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 13 "data/maps/MtDrake_1F/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD_5
MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD_4:
	end

MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 10 "data/maps/MtDrake_1F/scripts.pory"
	setmetatile 20, 15, METATILE_MtDrake_Floor, FALSE
	goto MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD_1

MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD_5:
# 14 "data/maps/MtDrake_1F/scripts.pory"
	setmetatile 26, 5, METATILE_MtDrake_Floor, FALSE
	goto MtDrake_1F_MapScripts_MAP_SCRIPT_ON_LOAD_4


MtDrake_1F_EventScript_Npc1::
# 22 "data/maps/MtDrake_1F/scripts.pory"
	msgbox MtDrake_1F_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


MtDrake_1F_EventScript_Npc2::
# 26 "data/maps/MtDrake_1F/scripts.pory"
	msgbox MtDrake_1F_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


MtDrake_1F_EventScript_Morwen::
# 30 "data/maps/MtDrake_1F/scripts.pory"
	trainerbattle_single TRAINER_MORWEN, MtDrake_1F_Text_MorwenIntro, MtDrake_1F_Text_MorwenDefeat
# 31 "data/maps/MtDrake_1F/scripts.pory"
	msgbox MtDrake_1F_Text_MorwenPost, MSGBOX_AUTOCLOSE
	return


MtDrake_1F_EventScript_Grunt1::
# 47 "data/maps/MtDrake_1F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_1, MtDrake_1F_Text_Grunt1Intro, MtDrake_1F_Text_Grunt1Defeat
# 48 "data/maps/MtDrake_1F/scripts.pory"
	msgbox MtDrake_1F_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	return


MtDrake_1F_EventScript_Grunt2::
# 64 "data/maps/MtDrake_1F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_2, MtDrake_1F_Text_Grunt2Intro, MtDrake_1F_Text_Grunt2Defeat
# 65 "data/maps/MtDrake_1F/scripts.pory"
	msgbox MtDrake_1F_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	return


MtDrake_1F_EventScript_Npc1_Text_0:
# 22 "data/maps/MtDrake_1F/scripts.pory"
	.string "That passage comes out on the west\n"
	.string "face. Ferrum Shrine is out there, and a\l"
	.string "drop down to Route 403.$"

MtDrake_1F_EventScript_Npc2_Text_0:
# 26 "data/maps/MtDrake_1F/scripts.pory"
	.string "The way up is steep. Don't push your\n"
	.string "Pokémon too hard.$"

MtDrake_1F_Text_MorwenIntro::
# 34 "data/maps/MtDrake_1F/scripts.pory"
	.string "The stones are older than the lake,\n"
	.string "Outsider. The lake is older than the\l"
	.string "mist. How old are you?$"

MtDrake_1F_Text_MorwenDefeat::
# 38 "data/maps/MtDrake_1F/scripts.pory"
	.string "Old enough, then.$"

MtDrake_1F_Text_MorwenPost::
# 42 "data/maps/MtDrake_1F/scripts.pory"
	.string "Someone's been shouting across the\n"
	.string "water. Two of them, dressed like the\l"
	.string "sea. The lake doesn't like it.$"

MtDrake_1F_Text_Grunt1Intro::
# 51 "data/maps/MtDrake_1F/scripts.pory"
	.string "Oi! You swam here? The boss said nobody\n"
	.string "swims here!$"

MtDrake_1F_Text_Grunt1Defeat::
# 55 "data/maps/MtDrake_1F/scripts.pory"
	.string "Should've stayed on the boat.$"

MtDrake_1F_Text_Grunt1Post::
# 59 "data/maps/MtDrake_1F/scripts.pory"
	.string "Beat us all you like. The ladder's up, and\n"
	.string "it stays up until the giants are all\l"
	.string "awake. Boss's orders.\p"
	.string "Wonder if the others are done at the\n"
	.string "Silph office in Ube yet.$"

MtDrake_1F_Text_Grunt2Intro::
# 68 "data/maps/MtDrake_1F/scripts.pory"
	.string "The ladder? What ladder? There's never\n"
	.string "been a ladder!$"

MtDrake_1F_Text_Grunt2Defeat::
# 72 "data/maps/MtDrake_1F/scripts.pory"
	.string "Fine. There was a ladder.$"

MtDrake_1F_Text_Grunt2Post::
# 76 "data/maps/MtDrake_1F/scripts.pory"
	.string "Keep your voice down about Ube! Not\n"
	.string "you. Him.\p"
	.string "It's a big mountain. Go and bother\n"
	.string "somebody else's island.$"
