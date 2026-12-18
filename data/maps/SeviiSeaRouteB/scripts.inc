SeviiSeaRouteB_MapScripts::
	.byte 0


SeviiSeaRouteB_EventScript_Swimmer1::
# 4 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Swimmer1_Text_0, MSGBOX_NPC
	return


SeviiSeaRouteB_EventScript_Mirela::
# 8 "data/maps/SeviiSeaRouteB/scripts.pory"
	trainerbattle_single TRAINER_MIRELA, SeviiSeaRouteB_Text_MirelaIntro, SeviiSeaRouteB_Text_MirelaDefeat
# 9 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Mirela_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteB_EventScript_Swimmer3::
# 21 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Swimmer3_Text_0, MSGBOX_NPC
	return


SeviiSeaRouteB_EventScript_Nerissa::
# 26 "data/maps/SeviiSeaRouteB/scripts.pory"
	trainerbattle_single TRAINER_NERISSA, SeviiSeaRouteB_Text_NerissaIntro, SeviiSeaRouteB_Text_NerissaDefeat
# 27 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Nerissa_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteB_EventScript_Swimmer1_Text_0:
# 4 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Sometimes Lapras swim past these\n"
	.string "islands. It's beautiful.\p"
	.string "Tread water and keep quiet, and they\n"
	.string "come quite close.$"

SeviiSeaRouteB_EventScript_Mirela_Text_0:
# 9 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "You can go round the rocks, or you can\n"
	.string "Dive and go under them. Under's\l"
	.string "prettier.$"

SeviiSeaRouteB_EventScript_Swimmer3_Text_0:
# 21 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Three Isle Port's just along the cliff.\n"
	.string "If you hear engines, it's only the\l"
	.string "bikers.\p"
	.string "Wave at them. They love it.$"

SeviiSeaRouteB_EventScript_Nerissa_Text_0:
# 27 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Nobody comes in here unless they swim\n"
	.string "under the rocks. I found it on my\l"
	.string "honeymoon, and I've come back every\l"
	.string "year since.$"

SeviiSeaRouteB_Text_MirelaIntro::
# 12 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "I came here for a week, and that was in\n"
	.string "spring! Come on, show me what you've\l"
	.string "got!$"

SeviiSeaRouteB_Text_MirelaDefeat::
# 16 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Lovely. That beats a week at the\n"
	.string "office.$"

SeviiSeaRouteB_Text_NerissaIntro::
# 30 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Oh! Did you come under the rocks too?\n"
	.string "Then you've earned a battle!$"

SeviiSeaRouteB_Text_NerissaDefeat::
# 34 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Well done! You've earned the view as\n"
	.string "well.$"
