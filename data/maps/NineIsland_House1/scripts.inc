NineIsland_House1_MapScripts::
	.byte 0


NineIsland_House1_EventScript_Mother::
# 4 "data/maps/NineIsland_House1/scripts.pory"
	msgbox NineIsland_House1_EventScript_Mother_Text_0, MSGBOX_NPC
	return


NineIsland_House1_EventScript_Son::
# 8 "data/maps/NineIsland_House1/scripts.pory"
	compare VAR_SEVII_NINE, SEVII_NINE_GYM_OPEN
	goto_if_ge NineIsland_House1_EventScript_Son_2
# 12 "data/maps/NineIsland_House1/scripts.pory"
	msgbox NineIsland_House1_EventScript_Son_Text_1, MSGBOX_NPC
	return

NineIsland_House1_EventScript_Son_2:
# 9 "data/maps/NineIsland_House1/scripts.pory"
	msgbox NineIsland_House1_EventScript_Son_Text_0, MSGBOX_NPC
	end


NineIsland_House1_EventScript_Mother_Text_0:
# 4 "data/maps/NineIsland_House1/scripts.pory"
	.string "We moved here from Seven Island. It's\n"
	.string "quieter there, believe it or not. Here\l"
	.string "everybody knocks to see if you need\l"
	.string "anything.\p"
	.string "Do you need anything?$"

NineIsland_House1_EventScript_Son_Text_0:
# 9 "data/maps/NineIsland_House1/scripts.pory"
	.string "The man in the cape came down off the\n"
	.string "Rock on a Dragonite! Mum says she knew\l"
	.string "it wasn't a flag all along.$"

NineIsland_House1_EventScript_Son_Text_1:
# 12 "data/maps/NineIsland_House1/scripts.pory"
	.string "There's someone in a cape on top of the\n"
	.string "Rock. I've seen it through Dad's\l"
	.string "telescope!\p"
	.string "Mum says it's a flag. Flags don't have a\n"
	.string "Dragonite.$"
