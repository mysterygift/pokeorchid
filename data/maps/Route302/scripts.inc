Route302_MapScripts::
	.byte 0


Route302_EventScript_Route1::
# 6 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route302_EventScript_Route2::
# 10 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_Route2_Text_0, MSGBOX_NPC
	return


Route302_EventScript_ShelfHiker::
# 15 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_ShelfHiker_Text_0, MSGBOX_NPC
	return


Route302_EventScript_Haziq::
# 19 "data/maps/Route302/scripts.pory"
	trainerbattle_single TRAINER_HAZIQ_ROUTE302, Route302_Text_HaziqIntro, Route302_Text_HaziqDefeat
# 20 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_Haziq_Text_0, MSGBOX_AUTOCLOSE
	end


Route302_EventScript_ZhiHao::
# 33 "data/maps/Route302/scripts.pory"
	trainerbattle_single TRAINER_ZHI_HAO_ROUTE302, Route302_Text_ZhiHaoIntro, Route302_Text_ZhiHaoDefeat
# 34 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_ZhiHao_Text_0, MSGBOX_AUTOCLOSE
	end


Route302_EventScript_Nadia::
# 47 "data/maps/Route302/scripts.pory"
	trainerbattle_single TRAINER_NADIA_ROUTE302, Route302_Text_NadiaIntro, Route302_Text_NadiaDefeat
# 48 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_Nadia_Text_0, MSGBOX_AUTOCLOSE
	end


Route302_EventScript_UncleSeng::
# 61 "data/maps/Route302/scripts.pory"
	trainerbattle_single TRAINER_UNCLE_SENG_ROUTE302, Route302_Text_UncleSengIntro, Route302_Text_UncleSengDefeat
# 62 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_UncleSeng_Text_0, MSGBOX_AUTOCLOSE
	end


Route302_EventScript_Priya::
# 75 "data/maps/Route302/scripts.pory"
	trainerbattle_single TRAINER_PRIYA_ROUTE302, Route302_Text_PriyaIntro, Route302_Text_PriyaDefeat
# 76 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_Priya_Text_0, MSGBOX_AUTOCLOSE
	end


Route302_EventScript_Tan::
# 89 "data/maps/Route302/scripts.pory"
	trainerbattle_single TRAINER_TAN_ROUTE302, Route302_Text_TanIntro, Route302_Text_TanDefeat
# 90 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_Tan_Text_0, MSGBOX_AUTOCLOSE
	end


Route302_EventScript_Ethan::
# 103 "data/maps/Route302/scripts.pory"
	trainerbattle_single TRAINER_ETHAN_ROUTE302, Route302_Text_EthanIntro, Route302_Text_EthanDefeat
# 104 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_Ethan_Text_0, MSGBOX_AUTOCLOSE
	end


Route302_EventScript_PondMan::
# 117 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_PondMan_Text_0, MSGBOX_NPC
	return


Route302_EventScript_RouteSign::
# 121 "data/maps/Route302/scripts.pory"
	msgbox Route302_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route302_EventScript_Route1_Text_0:
# 6 "data/maps/Route302/scripts.pory"
	.string "Mt. Batok's just east of here. The climb\n"
	.string "to Faber Town is no joke!$"

Route302_EventScript_Route2_Text_0:
# 10 "data/maps/Route302/scripts.pory"
	.string "Route 302's my favourite place to train.\n"
	.string "The wild Pokémon here are gentle.$"

Route302_EventScript_ShelfHiker_Text_0:
# 15 "data/maps/Route302/scripts.pory"
	.string "I crossed the lake inside the mountain,\n"
	.string "and I came out up here. There's more to\l"
	.string "Mt. Batok than the way through.$"

Route302_EventScript_Haziq_Text_0:
# 20 "data/maps/Route302/scripts.pory"
	.string "Hana's Gym is hard, isn't it? This is the\n"
	.string "first time I've breathed out since.$"

Route302_EventScript_ZhiHao_Text_0:
# 34 "data/maps/Route302/scripts.pory"
	.string "Everybody rushes off down the road.\n"
	.string "They don't know what they're missing.$"

Route302_EventScript_Nadia_Text_0:
# 48 "data/maps/Route302/scripts.pory"
	.string "It looks even bigger when you're\n"
	.string "standing next to it.$"

Route302_EventScript_UncleSeng_Text_0:
# 62 "data/maps/Route302/scripts.pory"
	.string "My wife thinks I come out here to fish.\n"
	.string "I come out here to sit down.$"

Route302_EventScript_Priya_Text_0:
# 76 "data/maps/Route302/scripts.pory"
	.string "There's a nice quiet spot by the pond,\n"
	.string "if yours has better manners.$"

Route302_EventScript_Tan_Text_0:
# 90 "data/maps/Route302/scripts.pory"
	.string "There's a bit of ground south of here\n"
	.string "where people train for the climb. Good\l"
	.string "place to sort yourself out.$"

Route302_EventScript_Ethan_Text_0:
# 104 "data/maps/Route302/scripts.pory"
	.string "It went over that rock. Or possibly over\n"
	.string "the mountain.$"

Route302_EventScript_PondMan_Text_0:
# 117 "data/maps/Route302/scripts.pory"
	.string "I've sat by this pond every morning for\n"
	.string "thirty years. The mountain hasn't moved\l"
	.string "once.$"

Route302_EventScript_RouteSign_Text_0:
# 121 "data/maps/Route302/scripts.pory"
	.string "Route 302\n"
	.string "West: Timah City\l"
	.string "East: Mt. Batok, for Faber Town\l"
	.string "South: Route 316$"

Route302_Text_HaziqIntro::
# 24 "data/maps/Route302/scripts.pory"
	.string "I've only just got out of Timah City,\n"
	.string "and I've already found a battle!$"

Route302_Text_HaziqDefeat::
# 28 "data/maps/Route302/scripts.pory"
	.string "And I've already lost one.$"

Route302_Text_ZhiHaoIntro::
# 38 "data/maps/Route302/scripts.pory"
	.string "You found my clearing! Nobody ever\n"
	.string "looks behind the gatehouse.$"

Route302_Text_ZhiHaoDefeat::
# 42 "data/maps/Route302/scripts.pory"
	.string "It's still a good clearing.$"

Route302_Text_NadiaIntro::
# 52 "data/maps/Route302/scripts.pory"
	.string "I can see Mt. Batok from up here. I can\n"
	.string "see you, too!$"

Route302_Text_NadiaDefeat::
# 56 "data/maps/Route302/scripts.pory"
	.string "I didn't see that coming.$"

Route302_Text_UncleSengIntro::
# 66 "data/maps/Route302/scripts.pory"
	.string "Six hours, and not one bite. You'll do!$"

Route302_Text_UncleSengDefeat::
# 70 "data/maps/Route302/scripts.pory"
	.string "Back to the pond, then.$"

Route302_Text_PriyaIntro::
# 80 "data/maps/Route302/scripts.pory"
	.string "My Skiddo ate the sandwiches, so we've\n"
	.string "got time for a battle.$"

Route302_Text_PriyaDefeat::
# 84 "data/maps/Route302/scripts.pory"
	.string "It's having the cake now.$"

Route302_Text_TanIntro::
# 94 "data/maps/Route302/scripts.pory"
	.string "Hold on! Nobody goes up Mt. Batok\n"
	.string "without warming up first.$"

Route302_Text_TanDefeat::
# 98 "data/maps/Route302/scripts.pory"
	.string "You're warm enough.$"

Route302_Text_EthanIntro::
# 108 "data/maps/Route302/scripts.pory"
	.string "I pitched my tent, and the wind took it.\n"
	.string "Battle me while I wait for it to come\l"
	.string "back!$"

Route302_Text_EthanDefeat::
# 112 "data/maps/Route302/scripts.pory"
	.string "Still no tent.$"
