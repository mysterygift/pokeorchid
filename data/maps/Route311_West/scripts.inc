Route311_West_MapScripts::
	.byte 0


Route311_West_EventScript_Route1::
# 6 "data/maps/Route311_West/scripts.pory"
	msgbox Route311_West_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route311_West_EventScript_Rafael::
# 11 "data/maps/Route311_West/scripts.pory"
	trainerbattle_single TRAINER_RAFAEL_ROUTE311_WEST, Route311_West_Text_RafaelIntro, Route311_West_Text_RafaelDefeat
# 12 "data/maps/Route311_West/scripts.pory"
	msgbox Route311_West_EventScript_Rafael_Text_0, MSGBOX_AUTOCLOSE
	end


Route311_West_EventScript_Lagoon::
# 25 "data/maps/Route311_West/scripts.pory"
	msgbox Route311_West_EventScript_Lagoon_Text_0, MSGBOX_NPC
	return


Route311_West_EventScript_Lookout::
# 29 "data/maps/Route311_West/scripts.pory"
	msgbox Route311_West_EventScript_Lookout_Text_0, MSGBOX_NPC
	return


Route311_West_EventScript_RouteSign::
# 33 "data/maps/Route311_West/scripts.pory"
	msgbox Route311_West_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route311_West_EventScript_CaveSign::
# 37 "data/maps/Route311_West/scripts.pory"
	msgbox Route311_West_EventScript_CaveSign_Text_0, MSGBOX_SIGN
	return


Route311_West_EventScript_Route1_Text_0:
# 6 "data/maps/Route311_West/scripts.pory"
	.string "The Damp Path's crawling with thugs\n"
	.string "these days. Go round if you can.$"

Route311_West_EventScript_Rafael_Text_0:
# 12 "data/maps/Route311_West/scripts.pory"
	.string "They want money to let you through,\n"
	.string "those thugs. Money! It's a cave!$"

Route311_West_EventScript_Lagoon_Text_0:
# 25 "data/maps/Route311_West/scripts.pory"
	.string "The sea gets in under the rocks\n"
	.string "somewhere. The fish get in as well, and\l"
	.string "then they can't find the way out.\p"
	.string "I know how they feel.$"

Route311_West_EventScript_Lookout_Text_0:
# 29 "data/maps/Route311_West/scripts.pory"
	.string "On a clear day you can see all of\n"
	.string "Wavebreak Town from up here. It doesn't\l"
	.string "take long.$"

Route311_West_EventScript_RouteSign_Text_0:
# 33 "data/maps/Route311_West/scripts.pory"
	.string "Route 311\n"
	.string "West: Wavebreak Town\l"
	.string "East: Damp Path$"

Route311_West_EventScript_CaveSign_Text_0:
# 37 "data/maps/Route311_West/scripts.pory"
	.string "The Damp Path\n"
	.string "Through here to Telok Town.$"

Route311_West_Text_RafaelIntro::
# 16 "data/maps/Route311_West/scripts.pory"
	.string "I'd have camped nearer the cave, but\n"
	.string "have you heard what goes on in there?$"

Route311_West_Text_RafaelDefeat::
# 20 "data/maps/Route311_West/scripts.pory"
	.string "I'm better at tents.$"
