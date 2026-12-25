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


SeviiSeaRouteB_EventScript_Bryn::
# 41 "data/maps/SeviiSeaRouteB/scripts.pory"
	trainerbattle_single TRAINER_BRYN, SeviiSeaRouteB_Text_BrynIntro, SeviiSeaRouteB_Text_BrynDefeat
# 42 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Bryn_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteB_EventScript_Gareth::
# 54 "data/maps/SeviiSeaRouteB/scripts.pory"
	trainerbattle_single TRAINER_GARETH, SeviiSeaRouteB_Text_GarethIntro, SeviiSeaRouteB_Text_GarethDefeat
# 55 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Gareth_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteB_EventScript_Ffion::
# 67 "data/maps/SeviiSeaRouteB/scripts.pory"
	trainerbattle_single TRAINER_FFION, SeviiSeaRouteB_Text_FfionIntro, SeviiSeaRouteB_Text_FfionDefeat
# 68 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Ffion_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteB_EventScript_Owain::
# 80 "data/maps/SeviiSeaRouteB/scripts.pory"
	trainerbattle_single TRAINER_OWAIN, SeviiSeaRouteB_Text_OwainIntro, SeviiSeaRouteB_Text_OwainDefeat
# 81 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Owain_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteB_EventScript_Nia::
# 93 "data/maps/SeviiSeaRouteB/scripts.pory"
	trainerbattle_single TRAINER_NIA, SeviiSeaRouteB_Text_NiaIntro, SeviiSeaRouteB_Text_NiaDefeat
# 94 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Nia_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteB_EventScript_Rhian::
# 106 "data/maps/SeviiSeaRouteB/scripts.pory"
	trainerbattle_single TRAINER_RHIAN, SeviiSeaRouteB_Text_RhianIntro, SeviiSeaRouteB_Text_RhianDefeat
# 107 "data/maps/SeviiSeaRouteB/scripts.pory"
	msgbox SeviiSeaRouteB_EventScript_Rhian_Text_0, MSGBOX_AUTOCLOSE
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

SeviiSeaRouteB_EventScript_Bryn_Text_0:
# 42 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "The steps down the south cliff take\n"
	.string "you to the water, if you're off to Three\l"
	.string "Isle Port.$"

SeviiSeaRouteB_EventScript_Gareth_Text_0:
# 55 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Rock sticks up through the shallows\n"
	.string "along the foot of the cliffs. Mind your\l"
	.string "toes.$"

SeviiSeaRouteB_EventScript_Ffion_Text_0:
# 68 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "The port's south of here. The rocks\n"
	.string "make you work for it, that's all.$"

SeviiSeaRouteB_EventScript_Owain_Text_0:
# 81 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "The ferries stir the water up as they\n"
	.string "come in. The fish love it.$"

SeviiSeaRouteB_EventScript_Nia_Text_0:
# 94 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "That one's Biscuit. That one's Pebble.\n"
	.string "And that one's yours now.$"

SeviiSeaRouteB_EventScript_Rhian_Text_0:
# 107 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "They say it's called Kin Isle because\n"
	.string "everybody on Three Island has a cousin\l"
	.string "who got lost here.$"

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

SeviiSeaRouteB_Text_BrynIntro::
# 45 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "I've walked every bit of Kin Isle. Took\n"
	.string "all morning! Let's battle while I get my\l"
	.string "breath back.$"

SeviiSeaRouteB_Text_BrynDefeat::
# 49 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Right, that's me out of breath again.$"

SeviiSeaRouteB_Text_GarethIntro::
# 58 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "The cliffs keep the wind off the\n"
	.string "channel. Perfect swimming!$"

SeviiSeaRouteB_Text_GarethDefeat::
# 62 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Perfect losing, too.$"

SeviiSeaRouteB_Text_FfionIntro::
# 71 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "This bit's a maze of rocks! I've been\n"
	.string "round it ten times.$"

SeviiSeaRouteB_Text_FfionDefeat::
# 75 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Eleven, now.$"

SeviiSeaRouteB_Text_OwainIntro::
# 84 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Three Isle Port's right there! Fancy a\n"
	.string "battle before you land?$"

SeviiSeaRouteB_Text_OwainDefeat::
# 88 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Off you go, then!$"

SeviiSeaRouteB_Text_NiaIntro::
# 97 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Every islet round here has a name, and I\n"
	.string "named all of them myself!$"

SeviiSeaRouteB_Text_NiaDefeat::
# 101 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "I'll name that one after you.$"

SeviiSeaRouteB_Text_RhianIntro::
# 110 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "Kin Isle's so big I keep getting lost.\n"
	.string "Battle me while I work out which way's\l"
	.string "home?$"

SeviiSeaRouteB_Text_RhianDefeat::
# 114 "data/maps/SeviiSeaRouteB/scripts.pory"
	.string "I still don't know which way's home.$"
