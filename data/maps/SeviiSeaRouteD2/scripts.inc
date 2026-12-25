SeviiSeaRouteD2_MapScripts::
	.byte 0


SeviiSeaRouteD2_EventScript_Wren::
# 6 "data/maps/SeviiSeaRouteD2/scripts.pory"
	trainerbattle_single TRAINER_WREN, SeviiSeaRouteD2_Text_WrenIntro, SeviiSeaRouteD2_Text_WrenDefeat
# 7 "data/maps/SeviiSeaRouteD2/scripts.pory"
	msgbox SeviiSeaRouteD2_EventScript_Wren_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD2_EventScript_Ollie::
# 19 "data/maps/SeviiSeaRouteD2/scripts.pory"
	trainerbattle_single TRAINER_OLLIE, SeviiSeaRouteD2_Text_OllieIntro, SeviiSeaRouteD2_Text_OllieDefeat
# 20 "data/maps/SeviiSeaRouteD2/scripts.pory"
	msgbox SeviiSeaRouteD2_EventScript_Ollie_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD2_EventScript_Bryony::
# 32 "data/maps/SeviiSeaRouteD2/scripts.pory"
	trainerbattle_single TRAINER_BRYONY, SeviiSeaRouteD2_Text_BryonyIntro, SeviiSeaRouteD2_Text_BryonyDefeat
# 33 "data/maps/SeviiSeaRouteD2/scripts.pory"
	msgbox SeviiSeaRouteD2_EventScript_Bryony_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD2_EventScript_Gethin::
# 45 "data/maps/SeviiSeaRouteD2/scripts.pory"
	trainerbattle_single TRAINER_GETHIN, SeviiSeaRouteD2_Text_GethinIntro, SeviiSeaRouteD2_Text_GethinDefeat
# 46 "data/maps/SeviiSeaRouteD2/scripts.pory"
	msgbox SeviiSeaRouteD2_EventScript_Gethin_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD2_EventScript_Ronan::
# 58 "data/maps/SeviiSeaRouteD2/scripts.pory"
	trainerbattle_single TRAINER_RONAN, SeviiSeaRouteD2_Text_RonanIntro, SeviiSeaRouteD2_Text_RonanDefeat
# 59 "data/maps/SeviiSeaRouteD2/scripts.pory"
	msgbox SeviiSeaRouteD2_EventScript_Ronan_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD2_EventScript_Brennan::
# 71 "data/maps/SeviiSeaRouteD2/scripts.pory"
	trainerbattle_single TRAINER_BRENNAN, SeviiSeaRouteD2_Text_BrennanIntro, SeviiSeaRouteD2_Text_BrennanDefeat
# 72 "data/maps/SeviiSeaRouteD2/scripts.pory"
	msgbox SeviiSeaRouteD2_EventScript_Brennan_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD2_EventScript_Wren_Text_0:
# 7 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Further east it gets wilder. There are\n"
	.string "reefs right across the sound.$"

SeviiSeaRouteD2_EventScript_Ollie_Text_0:
# 20 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "My dad says Seven Island's the end of\n"
	.string "the world. It isn't, though. Six Island's\l"
	.string "over there.$"

SeviiSeaRouteD2_EventScript_Bryony_Text_0:
# 33 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Have you seen the Miltank? They wander\n"
	.string "about on the grass in the evening.$"

SeviiSeaRouteD2_EventScript_Gethin_Text_0:
# 46 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Skarmory nest on the cliffs here. Don't\n"
	.string "look them in the eye.$"

SeviiSeaRouteD2_EventScript_Ronan_Text_0:
# 59 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "The dark water out here goes right\n"
	.string "down. There's a cave under it.$"

SeviiSeaRouteD2_EventScript_Brennan_Text_0:
# 72 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "The driftwood all comes from Six\n"
	.string "Island's woods. That's a long way to\l"
	.string "float, isn't it?$"

SeviiSeaRouteD2_Text_WrenIntro::
# 10 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Seven Island keeps the swell off, so\n"
	.string "it's always calm here. Lovely, isn't it?$"

SeviiSeaRouteD2_Text_WrenDefeat::
# 14 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Calm water, rough battle.$"

SeviiSeaRouteD2_Text_OllieIntro::
# 23 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "I'm guarding this sandbar. It's my\n"
	.string "sandbar.$"

SeviiSeaRouteD2_Text_OllieDefeat::
# 27 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "You can share my sandbar.$"

SeviiSeaRouteD2_Text_BryonyIntro::
# 36 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Tern Isle's my favourite picnic spot.\n"
	.string "The Pokémon here are ever so friendly.$"

SeviiSeaRouteD2_Text_BryonyDefeat::
# 40 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Ever so strong, too!$"

SeviiSeaRouteD2_Text_GethinIntro::
# 49 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "This is the only high ground between\n"
	.string "Seven and Six. I had to climb it!$"

SeviiSeaRouteD2_Text_GethinDefeat::
# 53 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Well, I've climbed it now.$"

SeviiSeaRouteD2_Text_RonanIntro::
# 62 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "I swim the sound every morning. Right\n"
	.string "round all the reefs, there and back!$"

SeviiSeaRouteD2_Text_RonanDefeat::
# 66 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "Shall we call that a draw? No? Fair\n"
	.string "enough.$"

SeviiSeaRouteD2_Text_BrennanIntro::
# 75 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "All sorts wash up on these flats. Today\n"
	.string "it's a Trainer!$"

SeviiSeaRouteD2_Text_BrennanDefeat::
# 79 "data/maps/SeviiSeaRouteD2/scripts.pory"
	.string "I'll throw you back, then.$"
