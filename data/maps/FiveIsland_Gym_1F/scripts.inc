FiveIsland_Gym_1F_MapScripts::
	.byte 0


FiveIsland_Gym_1F_EventScript_Guide::
# 5 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	lock
# 6 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	faceplayer
# 7 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE05_GET, FiveIsland_Gym_1F_EventScript_Guide_2
# 20 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	msgbox FiveIsland_Gym_1F_EventScript_Guide_Text_3
# 21 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	release
	end

FiveIsland_Gym_1F_EventScript_Guide_2:
# 8 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	msgbox FiveIsland_Gym_1F_EventScript_Guide_Text_0, MSGBOX_YESNO
# 9 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq FiveIsland_Gym_1F_EventScript_Guide_5
# 15 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	msgbox FiveIsland_Gym_1F_EventScript_Guide_Text_2
FiveIsland_Gym_1F_EventScript_Guide_4:
# 17 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	release
	end

FiveIsland_Gym_1F_EventScript_Guide_5:
# 10 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	callnative SeviiVault_Reset
# 11 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	playse SE_M_CONFUSE_RAY
# 12 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	waitse
# 13 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	msgbox FiveIsland_Gym_1F_EventScript_Guide_Text_1
	goto FiveIsland_Gym_1F_EventScript_Guide_4


FiveIsland_Gym_1F_EventScript_Statue::
# 26 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	lockall
# 27 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE05_GET, FiveIsland_Gym_1F_EventScript_Statue_2
# 30 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	msgbox FiveIsland_Gym_1F_EventScript_Statue_Text_1
FiveIsland_Gym_1F_EventScript_Statue_1:
# 32 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	releaseall
	end

FiveIsland_Gym_1F_EventScript_Statue_2:
# 28 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	msgbox FiveIsland_Gym_1F_EventScript_Statue_Text_0
	goto FiveIsland_Gym_1F_EventScript_Statue_1


FiveIsland_Gym_1F_EventScript_Lantern::
# 37 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	msgbox FiveIsland_Gym_1F_EventScript_Lantern_Text_0, MSGBOX_SIGN
	return


FiveIsland_Gym_1F_EventScript_Guide_Text_0:
# 8 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	.string "You did it! And you came back up, too. I\n"
	.string "never know which to be happier about.\p"
	.string "Shall I ask the wisps to go back where\n"
	.string "they were? Some people like another go.$"

FiveIsland_Gym_1F_EventScript_Guide_Text_1:
# 13 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	.string "There they go. Mind the stairs!$"

FiveIsland_Gym_1F_EventScript_Guide_Text_2:
# 15 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	.string "Leave the lights on, then. I'll sleep\n"
	.string "better.$"

FiveIsland_Gym_1F_EventScript_Guide_Text_3:
# 20 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	.string "Hello! Welcome to the Vault. It's\n"
	.string "downstairs, and it's dark.\p"
	.string "There are wisps down there. They're shy.\n"
	.string "Look at one and it won't move. Turn your\l"
	.string "back and it comes after you.\p"
	.string "Every lantern wants a wisp in it. So\n"
	.string "don't chase them. Walk away, and mind\l"
	.string "which way you're walking.\p"
	.string "If one goes wrong, just touch it. It'll\n"
	.string "jump, and run home, and take its friends\l"
	.string "along.\p"
	.string "Morty's on Ghost types. Dark moves are\n"
	.string "good. Normal and Fighting moves go\l"
	.string "straight through.$"

FiveIsland_Gym_1F_EventScript_Statue_Text_0:
# 28 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	.string "FIVE ISLAND POKéMON GYM\n"
	.string "Leader: Morty\p"
	.string "“Some things only come closer when\n"
	.string "you've stopped looking.”\p"
	.string "Winning Trainers: {PLAYER}$"

FiveIsland_Gym_1F_EventScript_Statue_Text_1:
# 30 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	.string "FIVE ISLAND POKéMON GYM\n"
	.string "Leader: Morty\p"
	.string "“Some things only come closer when\n"
	.string "you've stopped looking.”$"

FiveIsland_Gym_1F_EventScript_Lantern_Text_0:
# 37 "data/maps/FiveIsland_Gym_1F/scripts.pory"
	.string "A stone lantern. The flame in it isn't\n"
	.string "hot at all, and it's looking at you.$"
