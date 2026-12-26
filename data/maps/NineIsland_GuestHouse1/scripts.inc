NineIsland_GuestHouse1_MapScripts::
	.byte 0


NineIsland_GuestHouse1_EventScript_Host::
# 4 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	lock
# 5 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	faceplayer
# 6 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	msgbox NineIsland_GuestHouse1_EventScript_Host_Text_0, MSGBOX_YESNO
# 7 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NineIsland_GuestHouse1_EventScript_Host_2
# 12 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	closemessage
# 13 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 14 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	playfanfare MUS_HEAL
# 15 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	special HealPlayerParty
# 16 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	waitfanfare
# 17 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 18 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	msgbox NineIsland_GuestHouse1_EventScript_Host_Text_2
# 19 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	release
	end

NineIsland_GuestHouse1_EventScript_Host_2:
# 8 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	msgbox NineIsland_GuestHouse1_EventScript_Host_Text_1
# 9 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	release
	end


NineIsland_GuestHouse1_EventScript_Guest::
# 24 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	msgbox NineIsland_GuestHouse1_EventScript_Guest_Text_0, MSGBOX_NPC
	return


NineIsland_GuestHouse1_EventScript_Host_Text_0:
# 6 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	.string "You've come at the right time, dear.\n"
	.string "There's a bed made up and something on\l"
	.string "the stove. Will you lie down for a bit?$"

NineIsland_GuestHouse1_EventScript_Host_Text_1:
# 8 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	.string "Then have a look round, and come back\n"
	.string "when your feet hurt.$"

NineIsland_GuestHouse1_EventScript_Host_Text_2:
# 18 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	.string "There. You've got some colour back, and\n"
	.string "so have your Pokémon. No, no, put your\l"
	.string "money away.$"

NineIsland_GuestHouse1_EventScript_Guest_Text_0:
# 24 "data/maps/NineIsland_GuestHouse1/scripts.pory"
	.string "I booked one night. This is my ninth. It\n"
	.string "seemed like the right number for the\l"
	.string "island.$"
