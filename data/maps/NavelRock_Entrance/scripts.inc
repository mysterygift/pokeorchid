NavelRock_Entrance_MapScripts::
	.byte 0


NavelRock_Entrance_EventScript_Guide::
# 4 "data/maps/NavelRock_Entrance/scripts.pory"
	lock
# 5 "data/maps/NavelRock_Entrance/scripts.pory"
	faceplayer
# 6 "data/maps/NavelRock_Entrance/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_ge NavelRock_Entrance_EventScript_Guide_2
# 9 "data/maps/NavelRock_Entrance/scripts.pory"
	msgbox NavelRock_Entrance_EventScript_Guide_Text_1
NavelRock_Entrance_EventScript_Guide_1:
# 11 "data/maps/NavelRock_Entrance/scripts.pory"
	release
	end

NavelRock_Entrance_EventScript_Guide_2:
# 7 "data/maps/NavelRock_Entrance/scripts.pory"
	msgbox NavelRock_Entrance_EventScript_Guide_Text_0
	goto NavelRock_Entrance_EventScript_Guide_1


NavelRock_Entrance_EventScript_Boy::
# 16 "data/maps/NavelRock_Entrance/scripts.pory"
	msgbox NavelRock_Entrance_EventScript_Boy_Text_0, MSGBOX_NPC
	return


NavelRock_Entrance_EventScript_Mother::
# 20 "data/maps/NavelRock_Entrance/scripts.pory"
	msgbox NavelRock_Entrance_EventScript_Mother_Text_0, MSGBOX_NPC
	return


NavelRock_Entrance_EventScript_Guide_Text_0:
# 7 "data/maps/NavelRock_Entrance/scripts.pory"
	.string "After that shake? I'm not taking\n"
	.string "anybody up today. Or down. I'm staying\l"
	.string "exactly here.$"

NavelRock_Entrance_EventScript_Guide_Text_1:
# 9 "data/maps/NavelRock_Entrance/scripts.pory"
	.string "Welcome to the Rock! The ladder goes up\n"
	.string "to Ho-Oh's nest, then down to Lugia's.\p"
	.string "All our nests are guaranteed authentic.\n"
	.string "Please don't ask whether anything is in\l"
	.string "them.$"

NavelRock_Entrance_EventScript_Boy_Text_0:
# 16 "data/maps/NavelRock_Entrance/scripts.pory"
	.string "We went to the top and it was empty!\n"
	.string "Then we went to the bottom and that\l"
	.string "was empty too! Mum says that's the best\l"
	.string "kind of nest. Nobody's using it.$"

NavelRock_Entrance_EventScript_Mother_Text_0:
# 20 "data/maps/NavelRock_Entrance/scripts.pory"
	.string "Eleven ladders down, with him. I'm having\n"
	.string "a sit-down and an ice cream, in that\l"
	.string "order.$"
