SixIsland_House_MapScripts::
	.byte 0


SixIsland_House_EventScript_OldMan::
# 4 "data/maps/SixIsland_House/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, SixIsland_House_EventScript_OldMan_1
# 7 "data/maps/SixIsland_House/scripts.pory"
	msgbox SixIsland_House_EventScript_OldMan_Text_1, MSGBOX_NPC
	return

SixIsland_House_EventScript_OldMan_1:
# 5 "data/maps/SixIsland_House/scripts.pory"
	msgbox SixIsland_House_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


SixIsland_House_EventScript_OldMan_Text_0:
# 5 "data/maps/SixIsland_House/scripts.pory"
	.string "A man from Grand Table told me there's a\n"
	.string "fortune in Fortune Island. I said, sit\l"
	.string "down, then, and I'll fetch you a rod. He\l"
	.string "had a ferry to catch.$"

SixIsland_House_EventScript_OldMan_Text_1:
# 7 "data/maps/SixIsland_House/scripts.pory"
	.string "They call this Fortune Island. The\n"
	.string "fortune is in the fishing, I say.$"
