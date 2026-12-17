NavelRock_Bottom_MapScripts::
	.byte 0


NavelRock_Bottom_EventScript_Climber::
# 4 "data/maps/NavelRock_Bottom/scripts.pory"
	msgbox NavelRock_Bottom_EventScript_Climber_Text_0, MSGBOX_NPC
	return


NavelRock_Bottom_EventScript_Nest::
# 8 "data/maps/NavelRock_Bottom/scripts.pory"
	msgbox NavelRock_Bottom_EventScript_Nest_Text_0, MSGBOX_SIGN
	return


NavelRock_Bottom_EventScript_Climber_Text_0:
# 4 "data/maps/NavelRock_Bottom/scripts.pory"
	.string "Eleven ladders. Nobody said it was\n"
	.string "empty at the bottom too.\p"
	.string "Still, listen to that sea. You can hear\n"
	.string "it through the rock. It's like the whole\l"
	.string "island's breathing.$"

NavelRock_Bottom_EventScript_Nest_Text_0:
# 8 "data/maps/NavelRock_Bottom/scripts.pory"
	.string "It's a hollow in the rock, worn smooth as\n"
	.string "glass. The sea comes and goes\l"
	.string "underneath it.\p"
	.string "There's nothing in it but a little silver\n"
	.string "dust.$"
