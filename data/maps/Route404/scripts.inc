Route404_MapScripts::
	.byte 0


Route404_EventScript_Sign::
# 4 "data/maps/Route404/scripts.pory"
	msgbox Route404_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route404_EventScript_SignWest::
# 8 "data/maps/Route404/scripts.pory"
	msgbox Route404_EventScript_SignWest_Text_0, MSGBOX_SIGN
	return


Route404_EventScript_SignSouth::
# 12 "data/maps/Route404/scripts.pory"
	msgbox Route404_EventScript_SignSouth_Text_0, MSGBOX_SIGN
	return


Route404_EventScript_SignEast::
# 16 "data/maps/Route404/scripts.pory"
	msgbox Route404_EventScript_SignEast_Text_0, MSGBOX_SIGN
	return


Route404_EventScript_Npc1::
# 20 "data/maps/Route404/scripts.pory"
	msgbox Route404_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route404_EventScript_Runa::
# 24 "data/maps/Route404/scripts.pory"
	trainerbattle_single TRAINER_RUNA, Route404_Text_RunaIntro, Route404_Text_RunaDefeat
# 25 "data/maps/Route404/scripts.pory"
	msgbox Route404_Text_RunaPost, MSGBOX_AUTOCLOSE
	return


Route404_EventScript_Eskil::
# 41 "data/maps/Route404/scripts.pory"
	trainerbattle_single TRAINER_ESKIL, Route404_Text_EskilIntro, Route404_Text_EskilDefeat
# 42 "data/maps/Route404/scripts.pory"
	msgbox Route404_Text_EskilPost, MSGBOX_AUTOCLOSE
	return


Route404_EventScript_Magda::
# 58 "data/maps/Route404/scripts.pory"
	trainerbattle_single TRAINER_MAGDA, Route404_Text_MagdaIntro, Route404_Text_MagdaDefeat
# 59 "data/maps/Route404/scripts.pory"
	msgbox Route404_Text_MagdaPost, MSGBOX_AUTOCLOSE
	return


Route404_EventScript_Ivor::
# 75 "data/maps/Route404/scripts.pory"
	trainerbattle_single TRAINER_IVOR, Route404_Text_IvorIntro, Route404_Text_IvorDefeat
# 76 "data/maps/Route404/scripts.pory"
	msgbox Route404_Text_IvorPost, MSGBOX_AUTOCLOSE
	return


Route404_EventScript_Sign_Text_0:
# 4 "data/maps/Route404/scripts.pory"
	.string "Route 404\p"
	.string "South: Drake Base Camp. Beds, stew and\n"
	.string "bandages.$"

Route404_EventScript_SignWest_Text_0:
# 8 "data/maps/Route404/scripts.pory"
	.string "Route 404\p"
	.string "West: the desert, Outsider. Are you\n"
	.string "sure?$"

Route404_EventScript_SignSouth_Text_0:
# 12 "data/maps/Route404/scripts.pory"
	.string "Route 404\p"
	.string "South: Route 405 and Ube City.$"

Route404_EventScript_SignEast_Text_0:
# 16 "data/maps/Route404/scripts.pory"
	.string "Route 404\p"
	.string "East: Route 406 and Tanglyn Town.\n"
	.string "Cover your eyes.$"

Route404_EventScript_Npc1_Text_0:
# 20 "data/maps/Route404/scripts.pory"
	.string "Drake Base Camp is where climbers rest\n"
	.string "before Mt. Drake. Warm stew, hard beds.\l"
	.string "You'll be glad of both, Outsider.$"

Route404_Text_RunaIntro::
# 28 "data/maps/Route404/scripts.pory"
	.string "You've come up out of the desert,\n"
	.string "Outsider? Nobody does that. Show me\l"
	.string "you're real.$"

Route404_Text_RunaDefeat::
# 32 "data/maps/Route404/scripts.pory"
	.string "Real enough.$"

Route404_Text_RunaPost::
# 36 "data/maps/Route404/scripts.pory"
	.string "The plateau looks flat from below. It\n"
	.string "isn't, Outsider. It's all edges.$"

Route404_Text_EskilIntro::
# 45 "data/maps/Route404/scripts.pory"
	.string "Stand still, Outsider! They dive at\n"
	.string "anything that moves. Oh, you moved.$"

Route404_Text_EskilDefeat::
# 49 "data/maps/Route404/scripts.pory"
	.string "Grounded. All of us.$"

Route404_Text_EskilPost::
# 53 "data/maps/Route404/scripts.pory"
	.string "The wind comes up those gullies like a\n"
	.string "fist. My birds lean on it and wait.$"

Route404_Text_MagdaIntro::
# 62 "data/maps/Route404/scripts.pory"
	.string "Sixty years I've walked this plateau,\n"
	.string "Outsider, and the cracks get longer\l"
	.string "every one of them. Come. Keep an old\l"
	.string "woman busy.$"

Route404_Text_MagdaDefeat::
# 66 "data/maps/Route404/scripts.pory"
	.string "Hah! That'll do me until next year.$"

Route404_Text_MagdaPost::
# 70 "data/maps/Route404/scripts.pory"
	.string "It rained here once. I'd have been four.$"

Route404_Text_IvorIntro::
# 79 "data/maps/Route404/scripts.pory"
	.string "From here you can see Mt. Drake and the\n"
	.string "dust over 406 at once, Outsider. One of\l"
	.string "them's where dragons live. Guess which.$"

Route404_Text_IvorDefeat::
# 83 "data/maps/Route404/scripts.pory"
	.string "Both, then. You live in both.$"

Route404_Text_IvorPost::
# 87 "data/maps/Route404/scripts.pory"
	.string "They nest on the mountain and feed on\n"
	.string "the plateau. I just follow them back\l"
	.string "and forth.$"
