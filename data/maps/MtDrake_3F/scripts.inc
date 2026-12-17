MtDrake_3F_MapScripts::
	.byte 0


MtDrake_3F_EventScript_Npc1::
# 6 "data/maps/MtDrake_3F/scripts.pory"
	msgbox MtDrake_3F_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


MtDrake_3F_EventScript_Grunt6::
# 10 "data/maps/MtDrake_3F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_6, MtDrake_3F_Text_Grunt6Intro, MtDrake_3F_Text_Grunt6Defeat
# 11 "data/maps/MtDrake_3F/scripts.pory"
	msgbox MtDrake_3F_Text_Grunt6Post, MSGBOX_AUTOCLOSE
	return


MtDrake_3F_EventScript_Grunt7::
# 27 "data/maps/MtDrake_3F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_7, MtDrake_3F_Text_Grunt7Intro, MtDrake_3F_Text_Grunt7Defeat
# 28 "data/maps/MtDrake_3F/scripts.pory"
	msgbox MtDrake_3F_Text_Grunt7Post, MSGBOX_AUTOCLOSE
	return


MtDrake_3F_EventScript_Grunt8::
# 44 "data/maps/MtDrake_3F/scripts.pory"
	trainerbattle_single TRAINER_TORRENT_DRAKE_8, MtDrake_3F_Text_Grunt8Intro, MtDrake_3F_Text_Grunt8Defeat
# 45 "data/maps/MtDrake_3F/scripts.pory"
	msgbox MtDrake_3F_Text_Grunt8Post, MSGBOX_AUTOCLOSE
	return


MtDrake_3F_EventScript_Npc1_Text_0:
# 6 "data/maps/MtDrake_3F/scripts.pory"
	.string "I've climbed this mountain thirty times,\n"
	.string "Outsider. The rocks are never where I\l"
	.string "left them.\p"
	.string "If you make a mess of it, go down the\n"
	.string "ladder and come back up. They roll home\l"
	.string "again. Don't ask me how.$"

MtDrake_3F_Text_Grunt6Intro::
# 14 "data/maps/MtDrake_3F/scripts.pory"
	.string "It took four of us a whole day to push\n"
	.string "those rocks about. And you just MOVED\l"
	.string "them?$"

MtDrake_3F_Text_Grunt6Defeat::
# 18 "data/maps/MtDrake_3F/scripts.pory"
	.string "That was a whole day.$"

MtDrake_3F_Text_Grunt6Post::
# 22 "data/maps/MtDrake_3F/scripts.pory"
	.string "My back still hurts. Don't tell me you\n"
	.string "enjoyed it.$"

MtDrake_3F_Text_Grunt7Intro::
# 31 "data/maps/MtDrake_3F/scripts.pory"
	.string "You're on our list, you know. Right at\n"
	.string "the top. Underlined twice!$"

MtDrake_3F_Text_Grunt7Defeat::
# 35 "data/maps/MtDrake_3F/scripts.pory"
	.string "Underline it again.$"

MtDrake_3F_Text_Grunt7Post::
# 39 "data/maps/MtDrake_3F/scripts.pory"
	.string "The boss talks about you. Not angry.\n"
	.string "Pleased. That's what worries me.$"

MtDrake_3F_Text_Grunt8Intro::
# 48 "data/maps/MtDrake_3F/scripts.pory"
	.string "This ladder goes up to the fourth floor.\n"
	.string "I'm what's between you and it.$"

MtDrake_3F_Text_Grunt8Defeat::
# 52 "data/maps/MtDrake_3F/scripts.pory"
	.string "All right. It's only a ladder.$"

MtDrake_3F_Text_Grunt8Post::
# 56 "data/maps/MtDrake_3F/scripts.pory"
	.string "Hop off that ledge if you want to run\n"
	.string "for it. I've thought about it myself.$"
