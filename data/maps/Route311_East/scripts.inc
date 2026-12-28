Route311_East_MapScripts::
	.byte 0


Route311_East_EventScript_Route1::
# 6 "data/maps/Route311_East/scripts.pory"
	msgbox Route311_East_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route311_East_EventScript_PeiShan::
# 11 "data/maps/Route311_East/scripts.pory"
	trainerbattle_single TRAINER_PEI_SHAN_ROUTE311_EAST, Route311_East_Text_PeiShanIntro, Route311_East_Text_PeiShanDefeat
# 12 "data/maps/Route311_East/scripts.pory"
	msgbox Route311_East_EventScript_PeiShan_Text_0, MSGBOX_AUTOCLOSE
	end


Route311_East_EventScript_Brook::
# 25 "data/maps/Route311_East/scripts.pory"
	msgbox Route311_East_EventScript_Brook_Text_0, MSGBOX_NPC
	return


Route311_East_EventScript_OldRoad::
# 29 "data/maps/Route311_East/scripts.pory"
	msgbox Route311_East_EventScript_OldRoad_Text_0, MSGBOX_NPC
	return


Route311_East_EventScript_CaveSign::
# 33 "data/maps/Route311_East/scripts.pory"
	msgbox Route311_East_EventScript_CaveSign_Text_0, MSGBOX_SIGN
	return


Route311_East_EventScript_RouteSign::
# 37 "data/maps/Route311_East/scripts.pory"
	msgbox Route311_East_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route311_East_EventScript_Route1_Text_0:
# 6 "data/maps/Route311_East/scripts.pory"
	.string "You came through the Damp Path? Brave.\n"
	.string "Or foolish.$"

Route311_East_EventScript_PeiShan_Text_0:
# 12 "data/maps/Route311_East/scripts.pory"
	.string "My brother went through on his bike\n"
	.string "once. They took the bike.$"

Route311_East_EventScript_Brook_Text_0:
# 25 "data/maps/Route311_East/scripts.pory"
	.string "I drop a leaf in on that side, then I run\n"
	.string "across and wait for it.\p"
	.string "It always wins.$"

Route311_East_EventScript_OldRoad_Text_0:
# 29 "data/maps/Route311_East/scripts.pory"
	.string "That cave used to be the short way to\n"
	.string "Wavebreak Town. We took our lunch\l"
	.string "through it.$"

Route311_East_EventScript_CaveSign_Text_0:
# 33 "data/maps/Route311_East/scripts.pory"
	.string "The Damp Path\n"
	.string "Through here to Wavebreak Town.$"

Route311_East_EventScript_RouteSign_Text_0:
# 37 "data/maps/Route311_East/scripts.pory"
	.string "Route 311\n"
	.string "West: Damp Path\l"
	.string "East: Telok Town$"

Route311_East_Text_PeiShanIntro::
# 16 "data/maps/Route311_East/scripts.pory"
	.string "Are you going to the cave? Battle me\n"
	.string "first, just in case!$"

Route311_East_Text_PeiShanDefeat::
# 20 "data/maps/Route311_East/scripts.pory"
	.string "You'll be all right, I think.$"
