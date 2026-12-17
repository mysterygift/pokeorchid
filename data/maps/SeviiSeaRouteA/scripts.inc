SeviiSeaRouteA_MapScripts::
	.byte 0


SeviiSeaRouteA_EventScript_Swimmer1::
# 4 "data/maps/SeviiSeaRouteA/scripts.pory"
	trainerbattle_single TRAINER_SEVII_DYLAN, SeviiSeaRouteA_Text_Swimmer1Intro, SeviiSeaRouteA_Text_Swimmer1Defeat
# 5 "data/maps/SeviiSeaRouteA/scripts.pory"
	msgbox SeviiSeaRouteA_EventScript_Swimmer1_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteA_EventScript_Swimmer2::
# 17 "data/maps/SeviiSeaRouteA/scripts.pory"
	msgbox SeviiSeaRouteA_EventScript_Swimmer2_Text_0, MSGBOX_NPC
	return


SeviiSeaRouteA_EventScript_Posy::
# 21 "data/maps/SeviiSeaRouteA/scripts.pory"
	trainerbattle_single TRAINER_POSY, SeviiSeaRouteA_Text_PosyIntro, SeviiSeaRouteA_Text_PosyDefeat
# 22 "data/maps/SeviiSeaRouteA/scripts.pory"
	msgbox SeviiSeaRouteA_EventScript_Posy_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteA_EventScript_Kip::
# 34 "data/maps/SeviiSeaRouteA/scripts.pory"
	trainerbattle_single TRAINER_KIP, SeviiSeaRouteA_Text_KipIntro, SeviiSeaRouteA_Text_KipDefeat
# 35 "data/maps/SeviiSeaRouteA/scripts.pory"
	msgbox SeviiSeaRouteA_EventScript_Kip_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteA_EventScript_Swimmer1_Text_0:
# 5 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "Two Island's that way, past the\n"
	.string "sandbar. Stop for a minute when you get\l"
	.string "there. Everybody does.$"

SeviiSeaRouteA_EventScript_Swimmer2_Text_0:
# 17 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "My gran says nobody would swim here\n"
	.string "when she was little. The sea was grey,\l"
	.string "and it smelled.\p"
	.string "Then there was that accident in Hoenn,\n"
	.string "years ago, and it's been blue ever since.\l"
	.string "You won't hear anybody here\l"
	.string "complaining!$"

SeviiSeaRouteA_EventScript_Posy_Text_0:
# 22 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "There's a dark bit of water over there.\n"
	.string "Kip says it goes all the way down.\p"
	.string "I'm not putting my head in it to find\n"
	.string "out.$"

SeviiSeaRouteA_EventScript_Kip_Text_0:
# 35 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "If you can Dive, will you look in the\n"
	.string "dark water for me? Then come back and\l"
	.string "tell me what's there!$"

SeviiSeaRouteA_Text_Swimmer1Intro::
# 8 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "Crossing the strait? Race you… in\n"
	.string "battle!$"

SeviiSeaRouteA_Text_Swimmer1Defeat::
# 12 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "You're faster than the current!$"

SeviiSeaRouteA_Text_PosyIntro::
# 25 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "This is our sandbar! You can stay if\n"
	.string "you're good at battling.$"

SeviiSeaRouteA_Text_PosyDefeat::
# 29 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "Okay. You can stay.$"

SeviiSeaRouteA_Text_KipIntro::
# 38 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "I found a Krabby here, and now it's\n"
	.string "bigger than my head!$"

SeviiSeaRouteA_Text_KipDefeat::
# 42 "data/maps/SeviiSeaRouteA/scripts.pory"
	.string "It's still bigger than my head.$"
