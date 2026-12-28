Route306_MapScripts::
	.byte 0


Route306_EventScript_Route1::
# 6 "data/maps/Route306/scripts.pory"
	msgbox Route306_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route306_EventScript_Route2::
# 10 "data/maps/Route306/scripts.pory"
	msgbox Route306_EventScript_Route2_Text_0, MSGBOX_NPC
	return


Route306_EventScript_Joanne::
# 15 "data/maps/Route306/scripts.pory"
	trainerbattle_single TRAINER_JOANNE_ROUTE306, Route306_Text_JoanneIntro, Route306_Text_JoanneDefeat
# 16 "data/maps/Route306/scripts.pory"
	msgbox Route306_EventScript_Joanne_Text_0, MSGBOX_AUTOCLOSE
	end


Route306_EventScript_Adrian::
# 29 "data/maps/Route306/scripts.pory"
	trainerbattle_single TRAINER_ADRIAN_ROUTE306, Route306_Text_AdrianIntro, Route306_Text_AdrianDefeat
# 30 "data/maps/Route306/scripts.pory"
	msgbox Route306_EventScript_Adrian_Text_0, MSGBOX_AUTOCLOSE
	end


Route306_EventScript_Zara::
# 43 "data/maps/Route306/scripts.pory"
	trainerbattle_single TRAINER_ZARA_ROUTE306, Route306_Text_ZaraIntro, Route306_Text_ZaraDefeat
# 44 "data/maps/Route306/scripts.pory"
	msgbox Route306_EventScript_Zara_Text_0, MSGBOX_AUTOCLOSE
	end


Route306_EventScript_Pond::
# 57 "data/maps/Route306/scripts.pory"
	msgbox Route306_EventScript_Pond_Text_0, MSGBOX_NPC
	return


Route306_EventScript_RouteSign::
# 61 "data/maps/Route306/scripts.pory"
	msgbox Route306_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route306_EventScript_Route1_Text_0:
# 6 "data/maps/Route306/scripts.pory"
	.string "I walk to the airport every morning.\n"
	.string "It's a short, pleasant commute.$"

Route306_EventScript_Route2_Text_0:
# 10 "data/maps/Route306/scripts.pory"
	.string "Is this the way to Changu City? My\n"
	.string "map's all in kilometres!$"

Route306_EventScript_Joanne_Text_0:
# 16 "data/maps/Route306/scripts.pory"
	.string "I always leave early so I can walk. Then\n"
	.string "I always meet somebody.$"

Route306_EventScript_Adrian_Text_0:
# 30 "data/maps/Route306/scripts.pory"
	.string "The big one at ten past goes to Paldea.\n"
	.string "I've never been. I just like knowing.$"

Route306_EventScript_Zara_Text_0:
# 44 "data/maps/Route306/scripts.pory"
	.string "People with suitcases take the paving.\n"
	.string "I take the grass.$"

Route306_EventScript_Pond_Text_0:
# 57 "data/maps/Route306/scripts.pory"
	.string "Daddy's plane is late, so we've come to\n"
	.string "see the pond. I hope it's really, really\l"
	.string "late.$"

Route306_EventScript_RouteSign_Text_0:
# 61 "data/maps/Route306/scripts.pory"
	.string "Route 306\n"
	.string "North: Changu City\l"
	.string "South: Changu Airport$"

Route306_Text_JoanneIntro::
# 20 "data/maps/Route306/scripts.pory"
	.string "I've got eleven minutes before my\n"
	.string "flight's called. That's plenty.$"

Route306_Text_JoanneDefeat::
# 24 "data/maps/Route306/scripts.pory"
	.string "Nine minutes. I'll run.$"

Route306_Text_AdrianIntro::
# 34 "data/maps/Route306/scripts.pory"
	.string "You can watch the aeroplanes from up\n"
	.string "here. Or you can battle. I do both.$"

Route306_Text_AdrianDefeat::
# 38 "data/maps/Route306/scripts.pory"
	.string "Cleared for take-off, you are.$"

Route306_Text_ZaraIntro::
# 48 "data/maps/Route306/scripts.pory"
	.string "Round the pond, up the bank, back again.\n"
	.string "You're in my lane!$"

Route306_Text_ZaraDefeat::
# 52 "data/maps/Route306/scripts.pory"
	.string "Take the lane. You've earned it.$"
