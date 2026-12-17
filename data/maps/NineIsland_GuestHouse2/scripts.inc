NineIsland_GuestHouse2_MapScripts::
	.byte 0


NineIsland_GuestHouse2_EventScript_Host::
# 4 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	lock
# 5 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	faceplayer
# 6 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	msgbox NineIsland_GuestHouse2_EventScript_Host_Text_0, MSGBOX_YESNO
# 7 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NineIsland_GuestHouse2_EventScript_Host_2
# 12 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	closemessage
# 13 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 14 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	playfanfare MUS_HEAL
# 15 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	special HealPlayerParty
# 16 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	waitfanfare
# 17 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 18 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	msgbox NineIsland_GuestHouse2_EventScript_Host_Text_2
# 19 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	release
	end

NineIsland_GuestHouse2_EventScript_Host_2:
# 8 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	msgbox NineIsland_GuestHouse2_EventScript_Host_Text_1
# 9 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	release
	end


NineIsland_GuestHouse2_EventScript_Guest::
# 24 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	msgbox NineIsland_GuestHouse2_EventScript_Guest_Text_0, MSGBOX_NPC
	return


NineIsland_GuestHouse2_EventScript_Host_Text_0:
# 6 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	.string "Welcome, welcome! All our beds have a\n"
	.string "view of the sea, if you lean. Would you\l"
	.string "like a rest?$"

NineIsland_GuestHouse2_EventScript_Host_Text_1:
# 8 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	.string "No hurry! The beds aren't going\n"
	.string "anywhere. I've screwed them down.$"

NineIsland_GuestHouse2_EventScript_Host_Text_2:
# 18 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	.string "Good sleep? You snored like a Snorlax.\n"
	.string "Nobody minded. We took it in turns to\l"
	.string "listen.$"

NineIsland_GuestHouse2_EventScript_Guest_Text_0:
# 24 "data/maps/NineIsland_GuestHouse2/scripts.pory"
	.string "Resort Gorgeous has a pool, a spa and a\n"
	.string "man who folds your towels. I left after\l"
	.string "a day. Here they asked me my name.$"
