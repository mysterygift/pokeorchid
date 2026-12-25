BuraCity_TVStudio_1F_MapScripts::
	.byte 0


BuraCity_TVStudio_1F_EventScript_Receptionist::
# 5 "data/maps/BuraCity_TVStudio_1F/scripts.pory"
	msgbox BuraCity_TVStudio_1F_EventScript_Receptionist_Text_0, MSGBOX_NPC
	return


BuraCity_TVStudio_1F_EventScript_Guest::
# 9 "data/maps/BuraCity_TVStudio_1F/scripts.pory"
	msgbox BuraCity_TVStudio_1F_EventScript_Guest_Text_0, MSGBOX_NPC
	return


BuraCity_TVStudio_1F_EventScript_SecurityGuard::
# 13 "data/maps/BuraCity_TVStudio_1F/scripts.pory"
	msgbox BuraCity_TVStudio_1F_EventScript_SecurityGuard_Text_0, MSGBOX_NPC
	return


BuraCity_TVStudio_1F_EventScript_Receptionist_Text_0:
# 5 "data/maps/BuraCity_TVStudio_1F/scripts.pory"
	.string "Welcome to the studio! We're live right\n"
	.string "now, so please keep your voice down\l"
	.string "near the studio door. If you're a guest,\l"
	.string "take a seat and someone will come and\l"
	.string "fetch you.$"

BuraCity_TVStudio_1F_EventScript_Guest_Text_0:
# 9 "data/maps/BuraCity_TVStudio_1F/scripts.pory"
	.string "I'm on tomorrow's programme to talk\n"
	.string "about my Skitty's sailing club. They\l"
	.string "gave me a script, but I keep reading it\l"
	.string "to the sofa. I just hope I don't freeze\l"
	.string "when the camera turns my way.$"

BuraCity_TVStudio_1F_EventScript_SecurityGuard_Text_0:
# 13 "data/maps/BuraCity_TVStudio_1F/scripts.pory"
	.string "I'm the security guard. Everyone who\n"
	.string "comes in signs in at the desk, and I walk\l"
	.string "guests up when they're called.\p"
	.string "Mostly I stop people's Pokémon from\n"
	.string "wandering into the lift.$"
