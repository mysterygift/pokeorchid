SeviiSeaRouteC2_MapScripts::
	.byte 0


SeviiSeaRouteC2_EventScript_Bonnie::
# 6 "data/maps/SeviiSeaRouteC2/scripts.pory"
	trainerbattle_single TRAINER_BONNIE, SeviiSeaRouteC2_Text_BonnieIntro, SeviiSeaRouteC2_Text_BonnieDefeat
# 7 "data/maps/SeviiSeaRouteC2/scripts.pory"
	msgbox SeviiSeaRouteC2_EventScript_Bonnie_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC2_EventScript_Heather::
# 19 "data/maps/SeviiSeaRouteC2/scripts.pory"
	trainerbattle_single TRAINER_HEATHER, SeviiSeaRouteC2_Text_HeatherIntro, SeviiSeaRouteC2_Text_HeatherDefeat
# 20 "data/maps/SeviiSeaRouteC2/scripts.pory"
	msgbox SeviiSeaRouteC2_EventScript_Heather_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC2_EventScript_Fergus::
# 32 "data/maps/SeviiSeaRouteC2/scripts.pory"
	trainerbattle_single TRAINER_FERGUS, SeviiSeaRouteC2_Text_FergusIntro, SeviiSeaRouteC2_Text_FergusDefeat
# 33 "data/maps/SeviiSeaRouteC2/scripts.pory"
	msgbox SeviiSeaRouteC2_EventScript_Fergus_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC2_EventScript_Angus::
# 45 "data/maps/SeviiSeaRouteC2/scripts.pory"
	trainerbattle_single TRAINER_ANGUS, SeviiSeaRouteC2_Text_AngusIntro, SeviiSeaRouteC2_Text_AngusDefeat
# 46 "data/maps/SeviiSeaRouteC2/scripts.pory"
	msgbox SeviiSeaRouteC2_EventScript_Angus_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC2_EventScript_Lachlan::
# 58 "data/maps/SeviiSeaRouteC2/scripts.pory"
	trainerbattle_single TRAINER_LACHLAN, SeviiSeaRouteC2_Text_LachlanIntro, SeviiSeaRouteC2_Text_LachlanDefeat
# 59 "data/maps/SeviiSeaRouteC2/scripts.pory"
	msgbox SeviiSeaRouteC2_EventScript_Lachlan_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC2_EventScript_Morag::
# 71 "data/maps/SeviiSeaRouteC2/scripts.pory"
	trainerbattle_single TRAINER_MORAG, SeviiSeaRouteC2_Text_MoragIntro, SeviiSeaRouteC2_Text_MoragDefeat
# 72 "data/maps/SeviiSeaRouteC2/scripts.pory"
	msgbox SeviiSeaRouteC2_EventScript_Morag_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC2_EventScript_Bonnie_Text_0:
# 7 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Where you can't touch the bottom, you\n"
	.string "swim. That's the rule.$"

SeviiSeaRouteC2_EventScript_Heather_Text_0:
# 20 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "There's a channel between the two.\n"
	.string "You'll have to swim it.$"

SeviiSeaRouteC2_EventScript_Fergus_Text_0:
# 33 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Heracross like the trees on this isle.\n"
	.string "Pinsir like the grass. They don't get on.$"

SeviiSeaRouteC2_EventScript_Angus_Text_0:
# 46 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "The kelp's east of here. The fish there\n"
	.string "are bigger, but they're cleverer too.$"

SeviiSeaRouteC2_EventScript_Lachlan_Text_0:
# 59 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "There's something shiny down at the end\n"
	.string "of the kelp. I ran out of breath before\l"
	.string "I got to it.$"

SeviiSeaRouteC2_EventScript_Morag_Text_0:
# 72 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Swim round under the cliffs and you'll\n"
	.string "come to Five Island.$"

SeviiSeaRouteC2_Text_BonnieIntro::
# 10 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "I can touch the bottom here! Can you?$"

SeviiSeaRouteC2_Text_BonnieDefeat::
# 14 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "I could touch the bottom, but I\n"
	.string "couldn't win.$"

SeviiSeaRouteC2_Text_HeatherIntro::
# 23 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Welcome to the Twin Isles! This is the\n"
	.string "west one. The east one's just the same,\l"
	.string "only backwards.$"

SeviiSeaRouteC2_Text_HeatherDefeat::
# 27 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Backwards, like that battle.$"

SeviiSeaRouteC2_Text_FergusIntro::
# 36 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "The east isle has the biggest Bug\n"
	.string "Pokémon in Sevii. I've caught the proof!$"

SeviiSeaRouteC2_Text_FergusDefeat::
# 40 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Proof's not much good if it loses.$"

SeviiSeaRouteC2_Text_AngusIntro::
# 49 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Hush! You'll scare the fish. Battle me\n"
	.string "quietly.$"

SeviiSeaRouteC2_Text_AngusDefeat::
# 53 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "That wasn't very quiet.$"

SeviiSeaRouteC2_Text_LachlanIntro::
# 62 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "The kelp down there goes on for ages.\n"
	.string "I've been diving all day!$"

SeviiSeaRouteC2_Text_LachlanDefeat::
# 66 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "I'm all puffed out.$"

SeviiSeaRouteC2_Text_MoragIntro::
# 75 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Nearly at Five Island! Just me to get\n"
	.string "past first.$"

SeviiSeaRouteC2_Text_MoragDefeat::
# 79 "data/maps/SeviiSeaRouteC2/scripts.pory"
	.string "Go on, then. You're nearly there.$"
