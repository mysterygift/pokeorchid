Route410_MapScripts::
	.byte 0


Route410_EventScript_Npc1::
# 4 "data/maps/Route410/scripts.pory"
	msgbox Route410_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route410_EventScript_Idunn::
# 8 "data/maps/Route410/scripts.pory"
	trainerbattle_single TRAINER_IDUNN, Route410_Text_IdunnIntro, Route410_Text_IdunnDefeat
# 9 "data/maps/Route410/scripts.pory"
	msgbox Route410_Text_IdunnPost, MSGBOX_AUTOCLOSE
	return


Route410_EventScript_Npc1_Text_0:
# 4 "data/maps/Route410/scripts.pory"
	.string "Hm? There's no path here, Outsider.\n"
	.string "You're standing in a wood.\p"
	.string "If there were a path, it'd go down to\n"
	.string "the delta, and I'd be very surprised\l"
	.string "that you'd found it.$"

Route410_Text_IdunnIntro::
# 12 "data/maps/Route410/scripts.pory"
	.string "You didn't see me, did you, Outsider?\n"
	.string "I've been standing here the whole time!$"

Route410_Text_IdunnDefeat::
# 16 "data/maps/Route410/scripts.pory"
	.string "You saw THAT, though.$"

Route410_Text_IdunnPost::
# 20 "data/maps/Route410/scripts.pory"
	.string "Nothing in this wood is what it looks\n"
	.string "like. The trees are trees. Mostly.$"
