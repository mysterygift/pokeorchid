Route409_MapScripts::
	.byte 0


Route409_EventScript_Sign::
# 4 "data/maps/Route409/scripts.pory"
	msgbox Route409_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route409_EventScript_SignLodge::
# 8 "data/maps/Route409/scripts.pory"
	msgbox Route409_EventScript_SignLodge_Text_0, MSGBOX_SIGN
	return


Route409_EventScript_Npc1::
# 12 "data/maps/Route409/scripts.pory"
	msgbox Route409_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route409_EventScript_IceRock::
# 18 "data/maps/Route409/scripts.pory"
	msgbox Route409_EventScript_IceRock_Text_0, MSGBOX_SIGN
	return


Route409_EventScript_Tracks::
# 24 "data/maps/Route409/scripts.pory"
	msgbox Route409_EventScript_Tracks_Text_0, MSGBOX_SIGN
	return


Route409_EventScript_Arvid::
# 28 "data/maps/Route409/scripts.pory"
	trainerbattle_single TRAINER_ARVID, Route409_Text_ArvidIntro, Route409_Text_ArvidDefeat
# 29 "data/maps/Route409/scripts.pory"
	msgbox Route409_Text_ArvidPost, MSGBOX_AUTOCLOSE
	return


Route409_EventScript_Frida::
# 45 "data/maps/Route409/scripts.pory"
	trainerbattle_single TRAINER_FRIDA, Route409_Text_FridaIntro, Route409_Text_FridaDefeat
# 46 "data/maps/Route409/scripts.pory"
	msgbox Route409_Text_FridaPost, MSGBOX_AUTOCLOSE
	return


Route409_EventScript_Linnea::
# 62 "data/maps/Route409/scripts.pory"
	trainerbattle_single TRAINER_LINNEA, Route409_Text_LinneaIntro, Route409_Text_LinneaDefeat
# 63 "data/maps/Route409/scripts.pory"
	msgbox Route409_Text_LinneaPost, MSGBOX_AUTOCLOSE
	return


Route409_EventScript_Gerd::
# 79 "data/maps/Route409/scripts.pory"
	trainerbattle_single TRAINER_GERD, Route409_Text_GerdIntro, Route409_Text_GerdDefeat
# 80 "data/maps/Route409/scripts.pory"
	msgbox Route409_Text_GerdPost, MSGBOX_AUTOCLOSE
	return


Route409_EventScript_Sign_Text_0:
# 4 "data/maps/Route409/scripts.pory"
	.string "Route 409\n"
	.string "A strangely frozen route, despite\l"
	.string "Tiksi's generally warm arid climate.$"

Route409_EventScript_SignLodge_Text_0:
# 8 "data/maps/Route409/scripts.pory"
	.string "The Snowbound Lodge\p"
	.string "Come in. Shut the door. Shut it properly.$"

Route409_EventScript_Npc1_Text_0:
# 12 "data/maps/Route409/scripts.pory"
	.string "Feel that chill, Outsider? Tiksi is warm\n"
	.string "everywhere else. The cold comes from\l"
	.string "the cave at the end of this route…$"

Route409_EventScript_IceRock_Text_0:
# 18 "data/maps/Route409/scripts.pory"
	.string "A rock of solid ice. It's far colder than\n"
	.string "the snow round it.\p"
	.string "An Eevee would feel something stir, if\n"
	.string "it grew stronger near here.$"

Route409_EventScript_Tracks_Text_0:
# 24 "data/maps/Route409/scripts.pory"
	.string "Boot prints. Six or seven people went\n"
	.string "east, all in step.\p"
	.string "Further on, the same boots come back\n"
	.string "the other way. The strides are much\l"
	.string "longer.$"

Route409_Text_ArvidIntro::
# 32 "data/maps/Route409/scripts.pory"
	.string "If you stop moving here you don't start\n"
	.string "again, Outsider. So MOVE!$"

Route409_Text_ArvidDefeat::
# 36 "data/maps/Route409/scripts.pory"
	.string "Good. I'm warm.$"

Route409_Text_ArvidPost::
# 40 "data/maps/Route409/scripts.pory"
	.string "The deep snow takes your legs. Go round\n"
	.string "it if you can see it, and if you can't, go\l"
	.string "slowly.$"

Route409_Text_FridaIntro::
# 49 "data/maps/Route409/scripts.pory"
	.string "People come here to train in the snow,\n"
	.string "Outsider. There isn't any other snow.\l"
	.string "Not in all of Tiksi.$"

Route409_Text_FridaDefeat::
# 53 "data/maps/Route409/scripts.pory"
	.string "Cold comfort.$"

Route409_Text_FridaPost::
# 57 "data/maps/Route409/scripts.pory"
	.string "Ask yourself where it comes from. It\n"
	.string "doesn't fall from the sky. It blows out\l"
	.string "of that cave.$"

Route409_Text_LinneaIntro::
# 66 "data/maps/Route409/scripts.pory"
	.string "Shh! Outsider. There's somebody singing\n"
	.string "under the wind. Can't you hear?$"

Route409_Text_LinneaDefeat::
# 70 "data/maps/Route409/scripts.pory"
	.string "It's stopped. You frightened them.$"

Route409_Text_LinneaPost::
# 74 "data/maps/Route409/scripts.pory"
	.string "I followed the singing here from\n"
	.string "Tanglyn. I don't think I chose to.$"

Route409_Text_GerdIntro::
# 83 "data/maps/Route409/scripts.pory"
	.string "Was that your boots I followed here,\n"
	.string "Outsider? No? Yours are smaller. Then\l"
	.string "whose were they?$"

Route409_Text_GerdDefeat::
# 87 "data/maps/Route409/scripts.pory"
	.string "Not you, then.$"

Route409_Text_GerdPost::
# 91 "data/maps/Route409/scripts.pory"
	.string "Six or seven people, all in step. They\n"
	.string "went to the cave, and they came back\l"
	.string "running.$"
