Route408_MapScripts::
	.byte 0


Route408_EventScript_Sign::
# 4 "data/maps/Route408/scripts.pory"
	msgbox Route408_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route408_EventScript_SignPoint::
# 8 "data/maps/Route408/scripts.pory"
	msgbox Route408_EventScript_SignPoint_Text_0, MSGBOX_SIGN
	return


Route408_EventScript_SignHouse::
# 12 "data/maps/Route408/scripts.pory"
	msgbox Route408_EventScript_SignHouse_Text_0, MSGBOX_SIGN
	return


Route408_EventScript_Npc1::
# 16 "data/maps/Route408/scripts.pory"
	msgbox Route408_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route408_EventScript_Npc2::
# 20 "data/maps/Route408/scripts.pory"
	msgbox Route408_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


Route408_EventScript_Nils::
# 24 "data/maps/Route408/scripts.pory"
	trainerbattle_single TRAINER_NILS, Route408_Text_NilsIntro, Route408_Text_NilsDefeat
# 25 "data/maps/Route408/scripts.pory"
	msgbox Route408_Text_NilsPost, MSGBOX_AUTOCLOSE
	return


Route408_EventScript_Britta::
# 41 "data/maps/Route408/scripts.pory"
	trainerbattle_single TRAINER_BRITTA, Route408_Text_BrittaIntro, Route408_Text_BrittaDefeat
# 42 "data/maps/Route408/scripts.pory"
	msgbox Route408_Text_BrittaPost, MSGBOX_AUTOCLOSE
	return


Route408_EventScript_Sten::
# 58 "data/maps/Route408/scripts.pory"
	trainerbattle_single TRAINER_STEN, Route408_Text_StenIntro, Route408_Text_StenDefeat
# 59 "data/maps/Route408/scripts.pory"
	msgbox Route408_Text_StenPost, MSGBOX_AUTOCLOSE
	return


Route408_EventScript_Astrid::
# 75 "data/maps/Route408/scripts.pory"
	trainerbattle_single TRAINER_ASTRID, Route408_Text_AstridIntro, Route408_Text_AstridDefeat
# 76 "data/maps/Route408/scripts.pory"
	msgbox Route408_Text_AstridPost, MSGBOX_AUTOCLOSE
	return


Route408_EventScript_Jorun::
# 92 "data/maps/Route408/scripts.pory"
	trainerbattle_single TRAINER_JORUN, Route408_Text_JorunIntro, Route408_Text_JorunDefeat
# 93 "data/maps/Route408/scripts.pory"
	msgbox Route408_Text_JorunPost, MSGBOX_AUTOCLOSE
	return


Route408_EventScript_Sign_Text_0:
# 4 "data/maps/Route408/scripts.pory"
	.string "Route 408\p"
	.string "North: Tanglyn Town.\n"
	.string "South and east: the coast.$"

Route408_EventScript_SignPoint_Text_0:
# 8 "data/maps/Route408/scripts.pory"
	.string "Route 408\p"
	.string "West: Tanglyn Town.\p"
	.string "East: somebody has painted over the\n"
	.string "rest.$"

Route408_EventScript_SignHouse_Text_0:
# 12 "data/maps/Route408/scripts.pory"
	.string "The last house.\p"
	.string "If you have to go on, knock first.$"

Route408_EventScript_Npc1_Text_0:
# 16 "data/maps/Route408/scripts.pory"
	.string "This road follows the shore of the bay.\n"
	.string "On a calm day, Outsider, you can see\l"
	.string "right across the water.\p"
	.string "There's been fog over there since\n"
	.string "summer. Fog doesn't glitter, though,\l"
	.string "does it?$"

Route408_EventScript_Npc2_Text_0:
# 20 "data/maps/Route408/scripts.pory"
	.string "I've put my washing out. It dries in ten\n"
	.string "minutes here.\p"
	.string "If I hang it at that end of the garden,\n"
	.string "it freezes. At THIS end, ten minutes.\l"
	.string "Don't ask me to explain it, Outsider.$"

Route408_Text_NilsIntro::
# 28 "data/maps/Route408/scripts.pory"
	.string "Forty years I've fished off this beach,\n"
	.string "Outsider, and never a bite before noon.\l"
	.string "Pass the time with me?$"

Route408_Text_NilsDefeat::
# 32 "data/maps/Route408/scripts.pory"
	.string "That's the biggest thing I've landed all\n"
	.string "week, and it landed me.$"

Route408_Text_NilsPost::
# 36 "data/maps/Route408/scripts.pory"
	.string "The water comes in cold lately. From the\n"
	.string "east. Fish don't like it, and nor do I.$"

Route408_Text_BrittaIntro::
# 45 "data/maps/Route408/scripts.pory"
	.string "The road goes up over every headland\n"
	.string "and down to every beach, Outsider. I've\l"
	.string "to know you won't fall off one.$"

Route408_Text_BrittaDefeat::
# 49 "data/maps/Route408/scripts.pory"
	.string "You won't.$"

Route408_Text_BrittaPost::
# 53 "data/maps/Route408/scripts.pory"
	.string "Stay off the edges. The rock's baked\n"
	.string "through, and it breaks like bread.$"

Route408_Text_StenIntro::
# 62 "data/maps/Route408/scripts.pory"
	.string "I can see every ship in the bay from\n"
	.string "here, Outsider. You know how many I've\l"
	.string "seen this month? None. So, you'll have\l"
	.string "to do.$"

Route408_Text_StenDefeat::
# 66 "data/maps/Route408/scripts.pory"
	.string "Sunk.$"

Route408_Text_StenPost::
# 70 "data/maps/Route408/scripts.pory"
	.string "They used to come round this point into\n"
	.string "Wavebreak. Now the captains say\l"
	.string "there's ice out there. Ice! Here!$"

Route408_Text_AstridIntro::
# 79 "data/maps/Route408/scripts.pory"
	.string "Sand in my boots, salt in my eyes, and\n"
	.string "now an Outsider in my way. It's been\l"
	.string "that sort of day!$"

Route408_Text_AstridDefeat::
# 83 "data/maps/Route408/scripts.pory"
	.string "And it isn't getting better.$"

Route408_Text_AstridPost::
# 87 "data/maps/Route408/scripts.pory"
	.string "I turn round here. Nobody walks past\n"
	.string "the last house without a reason.$"

Route408_Text_JorunIntro::
# 96 "data/maps/Route408/scripts.pory"
	.string "Look down there, Outsider. Sun on the\n"
	.string "sand. Now look east. Do you see where\l"
	.string "the light changes? Let me see what\l"
	.string "you're made of before you go that way.$"

Route408_Text_JorunDefeat::
# 100 "data/maps/Route408/scripts.pory"
	.string "Enough. More than enough.$"

Route408_Text_JorunPost::
# 104 "data/maps/Route408/scripts.pory"
	.string "When I was a boy there was sand all the\n"
	.string "way round this coast. I don't know when\l"
	.string "it stopped. One morning it had.$"
