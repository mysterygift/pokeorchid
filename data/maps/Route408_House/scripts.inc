Route408_House_MapScripts::
	.byte 0


Route408_House_EventScript_Alva::
# 5 "data/maps/Route408_House/scripts.pory"
	lock
# 6 "data/maps/Route408_House/scripts.pory"
	faceplayer
# 7 "data/maps/Route408_House/scripts.pory"
	goto_if_set FLAG_RECEIVED_CHARCOAL_ROUTE408, Route408_House_EventScript_Alva_2
# 12 "data/maps/Route408_House/scripts.pory"
	msgbox Route408_House_EventScript_Alva_Text_1
# 13 "data/maps/Route408_House/scripts.pory"
	giveitem ITEM_CHARCOAL
# 14 "data/maps/Route408_House/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Route408_House_EventScript_Alva_5
# 19 "data/maps/Route408_House/scripts.pory"
	setflag FLAG_RECEIVED_CHARCOAL_ROUTE408
# 20 "data/maps/Route408_House/scripts.pory"
	msgbox Route408_House_EventScript_Alva_Text_3
# 21 "data/maps/Route408_House/scripts.pory"
	release
	return

Route408_House_EventScript_Alva_2:
# 8 "data/maps/Route408_House/scripts.pory"
	msgbox Route408_House_EventScript_Alva_Text_0
# 9 "data/maps/Route408_House/scripts.pory"
	release
	end

Route408_House_EventScript_Alva_5:
# 15 "data/maps/Route408_House/scripts.pory"
	msgbox Route408_House_EventScript_Alva_Text_2
# 16 "data/maps/Route408_House/scripts.pory"
	release
	end


Route408_House_EventScript_Einar::
# 25 "data/maps/Route408_House/scripts.pory"
	lock
# 26 "data/maps/Route408_House/scripts.pory"
	faceplayer
# 27 "data/maps/Route408_House/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGICE, Route408_House_EventScript_Einar_2
# 32 "data/maps/Route408_House/scripts.pory"
	msgbox Route408_House_EventScript_Einar_Text_1
# 33 "data/maps/Route408_House/scripts.pory"
	release
	return

Route408_House_EventScript_Einar_2:
# 28 "data/maps/Route408_House/scripts.pory"
	msgbox Route408_House_EventScript_Einar_Text_0
# 29 "data/maps/Route408_House/scripts.pory"
	release
	end


Route408_House_EventScript_Boy::
# 37 "data/maps/Route408_House/scripts.pory"
	msgbox Route408_House_EventScript_Boy_Text_0, MSGBOX_NPC
	return


Route408_House_EventScript_Alva_Text_0:
# 8 "data/maps/Route408_House/scripts.pory"
	.string "Keep that charcoal dry, Outsider. And\n"
	.string "keep moving.\p"
	.string "There's a lodge halfway along. They'll\n"
	.string "let you in, if you knock like you mean it.$"

Route408_House_EventScript_Alva_Text_1:
# 12 "data/maps/Route408_House/scripts.pory"
	.string "You're going on, aren't you? You have\n"
	.string "the look. Sit a moment, Outsider.\p"
	.string "This is the last house. Past my garden\n"
	.string "wall there's no sand, no grass and no\l"
	.string "sun. One step. It isn't weather. Weather\l"
	.string "doesn't have an edge.\p"
	.string "I can't tell you why. Nobody can. I can\n"
	.string "only tell you to turn round, and give\l"
	.string "you this when you don't.$"

Route408_House_EventScript_Alva_Text_2:
# 15 "data/maps/Route408_House/scripts.pory"
	.string "You've no room for it? Then make some.\n"
	.string "I'm not having you go without.$"

Route408_House_EventScript_Alva_Text_3:
# 20 "data/maps/Route408_House/scripts.pory"
	.string "I burned it from driftwood. There won't\n"
	.string "be any more. The driftwood comes in\l"
	.string "frozen.$"

Route408_House_EventScript_Einar_Text_0:
# 28 "data/maps/Route408_House/scripts.pory"
	.string "It's eased off, Outsider. I had the\n"
	.string "window open last night! First time in\l"
	.string "years.\p"
	.string "The snow's still there, mind. It only\n"
	.string "stopped creeping. Was that you?$"

Route408_House_EventScript_Einar_Text_1:
# 32 "data/maps/Route408_House/scripts.pory"
	.string "When I built this house the snow was a\n"
	.string "morning's walk away. Now it's twenty\l"
	.string "paces.\p"
	.string "It doesn't melt and it doesn't drift. It\n"
	.string "just comes a little closer, every night.$"

Route408_House_EventScript_Boy_Text_0:
# 37 "data/maps/Route408_House/scripts.pory"
	.string "Grandpa says you can't go and play in\n"
	.string "the snow. I only wanted to see if it's\l"
	.string "real.\p"
	.string "It IS real, Outsider. I've got some in a\n"
	.string "jar. It hasn't melted.$"
