LakeTekad_MapScripts::
	.byte 0


LakeTekad_EventScript_Visitor::
# 4 "data/maps/LakeTekad/scripts.pory"
	lock
# 5 "data/maps/LakeTekad/scripts.pory"
	faceplayer
# 6 "data/maps/LakeTekad/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, LakeTekad_EventScript_Visitor_2
# 9 "data/maps/LakeTekad/scripts.pory"
	msgbox LakeTekad_EventScript_Visitor_Text_1
LakeTekad_EventScript_Visitor_1:
# 11 "data/maps/LakeTekad/scripts.pory"
	release
	return

LakeTekad_EventScript_Visitor_2:
# 7 "data/maps/LakeTekad/scripts.pory"
	msgbox LakeTekad_EventScript_Visitor_Text_0
	goto LakeTekad_EventScript_Visitor_1


LakeTekad_EventScript_Visitor_Text_0:
# 7 "data/maps/LakeTekad/scripts.pory"
	.string "I swam it! There and back! I just got up\n"
	.string "and did it, Outsider. Everything I've\l"
	.string "put off all year.\p"
	.string "Something went past me on the way. It\n"
	.string "was blue. It looked pleased.$"

LakeTekad_EventScript_Visitor_Text_1:
# 9 "data/maps/LakeTekad/scripts.pory"
	.string "I was going to swim to the island. I said\n"
	.string "so to everyone. Then I got here, and I\l"
	.string "sat down.\p"
	.string "It's the lake, I think. It's waiting for\n"
	.string "something, so I am too.$"
