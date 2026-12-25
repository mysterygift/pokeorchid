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


SeviiSeaRouteC_EventScript_Poppy::
# 70 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_POPPY, SeviiSeaRouteC_Text_PoppyIntro, SeviiSeaRouteC_Text_PoppyDefeat
# 71 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Poppy_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC_EventScript_Ewan::
# 83 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_EWAN, SeviiSeaRouteC_Text_EwanIntro, SeviiSeaRouteC_Text_EwanDefeat
# 84 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Ewan_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC_EventScript_Isla::
# 96 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_ISLA, SeviiSeaRouteC_Text_IslaIntro, SeviiSeaRouteC_Text_IslaDefeat
# 97 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Isla_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC_EventScript_Alfie::
# 109 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_ALFIE, SeviiSeaRouteC_Text_AlfieIntro, SeviiSeaRouteC_Text_AlfieDefeat
# 110 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Alfie_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC_EventScript_Hamish::
# 122 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_HAMISH, SeviiSeaRouteC_Text_HamishIntro, SeviiSeaRouteC_Text_HamishDefeat
# 123 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Hamish_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteC_EventScript_Callum::
# 135 "data/maps/SeviiSeaRouteC/scripts.pory"
	trainerbattle_single TRAINER_CALLUM, SeviiSeaRouteC_Text_CallumIntro, SeviiSeaRouteC_Text_CallumDefeat
# 136 "data/maps/SeviiSeaRouteC/scripts.pory"
	msgbox SeviiSeaRouteC_EventScript_Callum_Text_0, MSGBOX_AUTOCLOSE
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

SeviiSeaRouteC_EventScript_Poppy_Text_0:
# 71 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "When the wind gets up they all float off\n"
	.string "again, towards Five Island.$"

SeviiSeaRouteC_EventScript_Ewan_Text_0:
# 84 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "The spit goes most of the way east. At\n"
	.string "the end the water's deep enough to\l"
	.string "swim.$"

SeviiSeaRouteC_EventScript_Isla_Text_0:
# 97 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "The second half's the hard half. Keep an\n"
	.string "eye out for the reefs.$"

SeviiSeaRouteC_EventScript_Alfie_Text_0:
# 110 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "My big sister's out here somewhere.\n"
	.string "She's meant to be looking after me.$"

SeviiSeaRouteC_EventScript_Hamish_Text_0:
# 123 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "I've climbed every hill on Four Island,\n"
	.string "so now it's the little islands. This one's\l"
	.string "the flattest yet.$"

SeviiSeaRouteC_EventScript_Callum_Text_0:
# 136 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "The water past here goes on for ages.\n"
	.string "You're only halfway to Five Island.$"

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

SeviiSeaRouteC_Text_PoppyIntro::
# 74 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Hoppip Isle's where all the Hoppip land\n"
	.string "when the wind drops. Isn't it lovely?$"

SeviiSeaRouteC_Text_PoppyDefeat::
# 78 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Lovely, but you're too strong!$"

SeviiSeaRouteC_Text_EwanIntro::
# 87 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "I walked out along the spit to get away\n"
	.string "from everybody. Then you turned up!$"

SeviiSeaRouteC_Text_EwanDefeat::
# 91 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "That's what I get for being friendly.$"

SeviiSeaRouteC_Text_IslaIntro::
# 100 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "You've come a long way from Four Island!\n"
	.string "Five's still a long way off, mind.$"

SeviiSeaRouteC_Text_IslaDefeat::
# 104 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "You'll get there, going like that.$"

SeviiSeaRouteC_Text_AlfieIntro::
# 113 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "I'm not lost. I'm exploring!$"

SeviiSeaRouteC_Text_AlfieDefeat::
# 117 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Exploring's hard work.$"

SeviiSeaRouteC_Text_HamishIntro::
# 126 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "I came all this way to see the Hoppip,\n"
	.string "and there's a Trainer in my way. That's\l"
	.string "you!$"

SeviiSeaRouteC_Text_HamishDefeat::
# 130 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Fine, fine. Back to the Hoppip.$"

SeviiSeaRouteC_Text_CallumIntro::
# 139 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "The flats are lovely and warm. Have a\n"
	.string "battle, then have a paddle!$"

SeviiSeaRouteC_Text_CallumDefeat::
# 143 "data/maps/SeviiSeaRouteC/scripts.pory"
	.string "Have a paddle, then. You've earned it.$"
