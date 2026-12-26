MtDrake_2F_MapScripts::
# 3 "data/maps/MtDrake_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 7 "data/maps/MtDrake_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MtDrake_2F_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MtDrake_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtDrake_2F/scripts.pory"
	setflag FLAG_HIDE_DRAKE_NORTH_GUARD
	return

MtDrake_2F_MapScripts_MAP_SCRIPT_ON_LOAD:
# 8 "data/maps/MtDrake_2F/scripts.pory"
	goto_if_unset FLAG_HIDE_MT_DRAKE_1F_GRUNTS, MtDrake_2F_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

MtDrake_2F_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 9 "data/maps/MtDrake_2F/scripts.pory"
	setmetatile 7, 26, METATILE_MtDrake_Floor, FALSE
	return


MtDrake_2F_EventScript_Npc1::
# 15 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


MtDrake_2F_EventScript_Grunt3::
# 19 "data/maps/MtDrake_2F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_3, MtDrake_2F_Text_Grunt3Intro, MtDrake_2F_Text_Grunt3Defeat
# 20 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_Text_Grunt3Post, MSGBOX_AUTOCLOSE
	return


MtDrake_2F_EventScript_Grunt4::
# 36 "data/maps/MtDrake_2F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_4, MtDrake_2F_Text_Grunt4Intro, MtDrake_2F_Text_Grunt4Defeat
# 37 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_Text_Grunt4Post, MSGBOX_AUTOCLOSE
	return


MtDrake_2F_EventScript_Grunt5::
# 53 "data/maps/MtDrake_2F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_5, MtDrake_2F_Text_Grunt5Intro, MtDrake_2F_Text_Grunt5Defeat
# 54 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_Text_Grunt5Post, MSGBOX_AUTOCLOSE
	return


MtDrake_2F_EventScript_SatDown::
# 71 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_EventScript_SatDown_Text_0, MSGBOX_NPC
	return


MtDrake_2F_EventScript_Npc1_Text_0:
# 15 "data/maps/MtDrake_2F/scripts.pory"
	.string "That opening leads out onto the north\n"
	.string "face, Outsider. Drake Base Camp is just\l"
	.string "down the slope.\p"
	.string "Go out, sleep, come back. The mountain\n"
	.string "doesn't mind. It's the people in here\l"
	.string "who are in a hurry.$"

MtDrake_2F_EventScript_SatDown_Text_0:
# 71 "data/maps/MtDrake_2F/scripts.pory"
	.string "I'm not going any further, {PLAYER}.\n"
	.string "Nobody's said what we're carrying up\l"
	.string "there, and I've stopped asking.\p"
	.string "I joined to save the sea. There's no sea\n"
	.string "up a mountain.$"

MtDrake_2F_Text_Grunt3Intro::
# 23 "data/maps/MtDrake_2F/scripts.pory"
	.string "You came in past the guards on the\n"
	.string "north face? There were two of them on\l"
	.string "that door!$"

MtDrake_2F_Text_Grunt3Defeat::
# 27 "data/maps/MtDrake_2F/scripts.pory"
	.string "There should have been three.$"

MtDrake_2F_Text_Grunt3Post::
# 31 "data/maps/MtDrake_2F/scripts.pory"
	.string "We were told nobody would get past the\n"
	.string "lake. We were told a lot of things.$"

MtDrake_2F_Text_Grunt4Intro::
# 40 "data/maps/MtDrake_2F/scripts.pory"
	.string "This side of the lake is closed. That\n"
	.string "side's closed too. Try the middle!$"

MtDrake_2F_Text_Grunt4Defeat::
# 44 "data/maps/MtDrake_2F/scripts.pory"
	.string "You were meant to sink.$"

MtDrake_2F_Text_Grunt4Post::
# 48 "data/maps/MtDrake_2F/scripts.pory"
	.string "There's a way out to Base Camp past the\n"
	.string "handholds. That's a hint. Take it.$"

MtDrake_2F_Text_Grunt5Intro::
# 57 "data/maps/MtDrake_2F/scripts.pory"
	.string "I said it would come up here by itself\n"
	.string "sooner or later, {PLAYER}. They all\l"
	.string "laughed.$"

MtDrake_2F_Text_Grunt5Defeat::
# 61 "data/maps/MtDrake_2F/scripts.pory"
	.string "Nobody's laughing now.$"

MtDrake_2F_Text_Grunt5Post::
# 65 "data/maps/MtDrake_2F/scripts.pory"
	.string "Go up the falls. Everyone does. Nobody's\n"
	.string "come back down to say what's up there.$"
