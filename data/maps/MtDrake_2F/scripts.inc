MtDrake_2F_MapScripts::
# 3 "data/maps/MtDrake_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtDrake_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtDrake_2F/scripts.pory"
	setflag FLAG_HIDE_DRAKE_NORTH_GUARD
	return


MtDrake_2F_EventScript_Npc1::
# 9 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


MtDrake_2F_EventScript_Grunt3::
# 13 "data/maps/MtDrake_2F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_3, MtDrake_2F_Text_Grunt3Intro, MtDrake_2F_Text_Grunt3Defeat
# 14 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_Text_Grunt3Post, MSGBOX_AUTOCLOSE
	return


MtDrake_2F_EventScript_Grunt4::
# 30 "data/maps/MtDrake_2F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_4, MtDrake_2F_Text_Grunt4Intro, MtDrake_2F_Text_Grunt4Defeat
# 31 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_Text_Grunt4Post, MSGBOX_AUTOCLOSE
	return


MtDrake_2F_EventScript_Grunt5::
# 47 "data/maps/MtDrake_2F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_5, MtDrake_2F_Text_Grunt5Intro, MtDrake_2F_Text_Grunt5Defeat
# 48 "data/maps/MtDrake_2F/scripts.pory"
	msgbox MtDrake_2F_Text_Grunt5Post, MSGBOX_AUTOCLOSE
	return


MtDrake_2F_EventScript_Npc1_Text_0:
# 9 "data/maps/MtDrake_2F/scripts.pory"
	.string "That opening leads out onto the north\n"
	.string "face, Outsider. Drake Base Camp is just\l"
	.string "down the slope.\p"
	.string "Go out, sleep, come back. The mountain\n"
	.string "doesn't mind. It's the people in here\l"
	.string "who are in a hurry.$"

MtDrake_2F_Text_Grunt3Intro::
# 17 "data/maps/MtDrake_2F/scripts.pory"
	.string "You got the ladder down? That ladder\n"
	.string "weighs more than I do!$"

MtDrake_2F_Text_Grunt3Defeat::
# 21 "data/maps/MtDrake_2F/scripts.pory"
	.string "I should have sat on it.$"

MtDrake_2F_Text_Grunt3Post::
# 25 "data/maps/MtDrake_2F/scripts.pory"
	.string "We were told nobody would get past the\n"
	.string "lake. We were told a lot of things.$"

MtDrake_2F_Text_Grunt4Intro::
# 34 "data/maps/MtDrake_2F/scripts.pory"
	.string "This side of the lake is closed. That\n"
	.string "side's closed too. Try the middle!$"

MtDrake_2F_Text_Grunt4Defeat::
# 38 "data/maps/MtDrake_2F/scripts.pory"
	.string "You were meant to sink.$"

MtDrake_2F_Text_Grunt4Post::
# 42 "data/maps/MtDrake_2F/scripts.pory"
	.string "There's a way out to Base Camp past the\n"
	.string "handholds. That's a hint. Take it.$"

MtDrake_2F_Text_Grunt5Intro::
# 51 "data/maps/MtDrake_2F/scripts.pory"
	.string "I said it would come up here by itself\n"
	.string "sooner or later, {PLAYER}. They all\l"
	.string "laughed.$"

MtDrake_2F_Text_Grunt5Defeat::
# 55 "data/maps/MtDrake_2F/scripts.pory"
	.string "Nobody's laughing now.$"

MtDrake_2F_Text_Grunt5Post::
# 59 "data/maps/MtDrake_2F/scripts.pory"
	.string "Go up the falls. Everyone does. Nobody's\n"
	.string "come back down to say what's up there.$"
