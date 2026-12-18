SeviiSeaRouteC_MapScripts::
	.byte 0


SeviiSeaRouteC_EventScript_Swimmer1::
# 4 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_SEVII_RORY, SeviiSeaRouteC_Text_Swimmer1Intro, SeviiSeaRouteC_Text_Swimmer1Defeat
# 5 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Swimmer1_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC_EventScript_Swimmer2::
# 17 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_SEVII_LANA, SeviiSeaRouteC_Text_Swimmer2Intro, SeviiSeaRouteC_Text_Swimmer2Defeat
# 18 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Swimmer2_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC_EventScript_Swimmer3::
# 30 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Swimmer3_Text_0, MSGBOX_NPC
	return


SeviiSeaRouteC_EventScript_Amos::
# 34 "data/maps/SeviiSeaRouteC/scripts.pory"
	lock
# 35 "data/maps/SeviiSeaRouteC/scripts.pory"
	faceplayer
# 36 "data/maps/SeviiSeaRouteC/scripts.pory"
	goto_if_set FLAG_SEVII_SEA_DIVE_BALLS, SeviiSeaRouteC_EventScript_Amos_2
# 41 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Amos_Text_1
# 42 "data/maps/SeviiSeaRouteC/scripts.pory"
	giveitem ITEM_DIVE_BALL, 5
# 43 "data/maps/SeviiSeaRouteC/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SeviiSeaRouteC_EventScript_Amos_5
# 48 "data/maps/SeviiSeaRouteC/scripts.pory"
	setflag FLAG_SEVII_SEA_DIVE_BALLS
# 49 "data/maps/SeviiSeaRouteC/scripts.pory"
	release
	end

SeviiSeaRouteC_EventScript_Amos_2:
# 37 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Amos_Text_0
# 38 "data/maps/SeviiSeaRouteC/scripts.pory"
	release
	end

SeviiSeaRouteC_EventScript_Amos_5:
# 44 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Amos_Text_2
# 45 "data/maps/SeviiSeaRouteC/scripts.pory"
	release
	end


SeviiSeaRouteC_EventScript_Bran::
# 55 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_BRAN, SeviiSeaRouteC_Text_BranIntro, SeviiSeaRouteC_Text_BranDefeat
# 56 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Bran_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC_EventScript_Swimmer1_Text_0:
# 5 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "The currents are gentle today. Perfect\n"
	.string "for a long swim.$"

SeviiSeaRouteC_EventScript_Swimmer2_Text_0:
# 18 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "There's a garden under here, if you can\n"
	.string "Dive. It's all weed and Corsola. I go\l"
	.string "down when it rains.$"

SeviiSeaRouteC_EventScript_Swimmer3_Text_0:
# 30 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Four Island's north and Five Island's\n"
	.string "east. The sandbar's halfway, so that's\l"
	.string "where you have your lunch.$"

SeviiSeaRouteC_EventScript_Amos_Text_0:
# 37 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Nothing's biting. It's a perfect day.$"

SeviiSeaRouteC_EventScript_Amos_Text_1:
# 41 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Shh.\p"
	.string "…\p"
	.string "You came up the beach without\n"
	.string "splashing. People always splash.\p"
	.string "Here. I only ever need the one.$"

SeviiSeaRouteC_EventScript_Amos_Text_2:
# 44 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "No room? Never mind. They'll keep, and so\n"
	.string "will I.$"

SeviiSeaRouteC_EventScript_Bran_Text_0:
# 56 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "The fish in here have never seen a hook.\n"
	.string "Don't tell anybody where it is. Well, you\l"
	.string "know already.$"

SeviiSeaRouteC_Text_Swimmer1Intro::
# 8 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "These waters are mine. Let's go!$"

SeviiSeaRouteC_Text_Swimmer1Defeat::
# 12 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "I'm sunk!$"

SeviiSeaRouteC_Text_Swimmer2Intro::
# 21 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Swimming between the islands builds\n"
	.string "stamina!$"

SeviiSeaRouteC_Text_Swimmer2Defeat::
# 25 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "I need a rest…$"

SeviiSeaRouteC_Text_BranIntro::
# 59 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "I swam a rod and a picnic in under those\n"
	.string "rocks. You're not having my spot\l"
	.string "without a battle!$"

SeviiSeaRouteC_Text_BranDefeat::
# 63 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "All right, all right. There's room for two.$"
