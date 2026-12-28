Route314_MapScripts::
	.byte 0


Route314_EventScript_Route1::
# 6 "data/maps/Route314/scripts.pory"
	msgbox Route314_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route314_EventScript_HockLam::
# 11 "data/maps/Route314/scripts.pory"
	trainerbattle_single TRAINER_HOCK_LAM_ROUTE314, Route314_Text_HockLamIntro, Route314_Text_HockLamDefeat
# 12 "data/maps/Route314/scripts.pory"
	msgbox Route314_EventScript_HockLam_Text_0, MSGBOX_AUTOCLOSE
	end


Route314_EventScript_XinYi::
# 25 "data/maps/Route314/scripts.pory"
	trainerbattle_single TRAINER_XIN_YI_ROUTE314, Route314_Text_XinYiIntro, Route314_Text_XinYiDefeat
# 26 "data/maps/Route314/scripts.pory"
	msgbox Route314_EventScript_XinYi_Text_0, MSGBOX_AUTOCLOSE
	end


Route314_EventScript_Shells::
# 39 "data/maps/Route314/scripts.pory"
	msgbox Route314_EventScript_Shells_Text_0, MSGBOX_NPC
	return


Route314_EventScript_Shade::
# 43 "data/maps/Route314/scripts.pory"
	msgbox Route314_EventScript_Shade_Text_0, MSGBOX_NPC
	return


Route314_EventScript_HighIsle::
# 47 "data/maps/Route314/scripts.pory"
	msgbox Route314_EventScript_HighIsle_Text_0, MSGBOX_NPC
	return


Route314_EventScript_Dig::
# 51 "data/maps/Route314/scripts.pory"
	msgbox Route314_EventScript_Dig_Text_0, MSGBOX_NPC
	return


Route314_EventScript_Seawall::
# 55 "data/maps/Route314/scripts.pory"
	msgbox Route314_EventScript_Seawall_Text_0, MSGBOX_NPC
	return


Route314_EventScript_Route1_Text_0:
# 6 "data/maps/Route314/scripts.pory"
	.string "Ahoy! Tosa's waters are full of Pokémon\n"
	.string "you won't see anywhere else.$"

Route314_EventScript_HockLam_Text_0:
# 12 "data/maps/Route314/scripts.pory"
	.string "They'll be back for me by tea time. They\n"
	.string "need me. I do the tea.$"

Route314_EventScript_XinYi_Text_0:
# 26 "data/maps/Route314/scripts.pory"
	.string "The Seawall's just along there. You'll\n"
	.string "hear the city before you see it.$"

Route314_EventScript_Shells_Text_0:
# 39 "data/maps/Route314/scripts.pory"
	.string "I've got ninety-nine shells. If I find\n"
	.string "one more I'm allowed to stop and have\l"
	.string "lunch.$"

Route314_EventScript_Shade_Text_0:
# 43 "data/maps/Route314/scripts.pory"
	.string "It took us all morning to get here, and\n"
	.string "now nobody wants to carry the umbrella\l"
	.string "back.$"

Route314_EventScript_HighIsle_Text_0:
# 47 "data/maps/Route314/scripts.pory"
	.string "I climbed all the way up here for the\n"
	.string "view.\p"
	.string "It's trees. The view's trees.$"

Route314_EventScript_Dig_Text_0:
# 51 "data/maps/Route314/scripts.pory"
	.string "I'm digging to the other side of the\n"
	.string "world. It's mostly wet.$"

Route314_EventScript_Seawall_Text_0:
# 55 "data/maps/Route314/scripts.pory"
	.string "I swim out from the Seawall after work.\n"
	.string "By the time I get back, I've stopped\l"
	.string "being cross.$"

Route314_Text_HockLamIntro::
# 16 "data/maps/Route314/scripts.pory"
	.string "I've lost my ship! It was here this\n"
	.string "morning, I swear!$"

Route314_Text_HockLamDefeat::
# 20 "data/maps/Route314/scripts.pory"
	.string "And now I've lost this as well.$"

Route314_Text_XinYiIntro::
# 30 "data/maps/Route314/scripts.pory"
	.string "You're standing in my sun.$"

Route314_Text_XinYiDefeat::
# 34 "data/maps/Route314/scripts.pory"
	.string "Fine. I was about to turn over anyway.$"
