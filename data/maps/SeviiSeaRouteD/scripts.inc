SeviiSeaRouteD_MapScripts::
	.byte 0


SeviiSeaRouteD_EventScript_Swimmer1::
# 4 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Swimmer1_Text_0, MSGBOX_NPC
	return


SeviiSeaRouteD_EventScript_Swimmer2::
# 8 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Swimmer2_Text_0, MSGBOX_NPC
	return


SeviiSeaRouteD_EventScript_Cadoc::
# 12 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_CADOC, SeviiSeaRouteD_Text_CadocIntro, SeviiSeaRouteD_Text_CadocDefeat
# 13 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Cadoc_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD_EventScript_Thalassa::
# 25 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_THALASSA, SeviiSeaRouteD_Text_ThalassaIntro, SeviiSeaRouteD_Text_ThalassaDefeat
# 26 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Thalassa_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD_EventScript_Morwenna::
# 39 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_MORWENNA, SeviiSeaRouteD_Text_MorwennaIntro, SeviiSeaRouteD_Text_MorwennaDefeat
# 40 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Morwenna_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD_EventScript_Swimmer1_Text_0:
# 4 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Seven Island's west and Six Island's\n"
	.string "east. It's a long way, but the water's\l"
	.string "lovely.$"

SeviiSeaRouteD_EventScript_Swimmer2_Text_0:
# 8 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "That dark water's Soval Trench. It goes\n"
	.string "down further than anybody's been.\p"
	.string "I float over it sometimes and look. It's\n"
	.string "like being in a plane.$"

SeviiSeaRouteD_EventScript_Cadoc_Text_0:
# 13 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "There's a cave at the north end of the\n"
	.string "trench, right at the bottom. A boulder\l"
	.string "came down over it years ago, and\l"
	.string "nobody's shifted it since.$"

SeviiSeaRouteD_EventScript_Thalassa_Text_0:
# 26 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "There are two trenches here, did you\n"
	.string "know? The little one's just east of us,\l"
	.string "and hardly anybody bothers with it.$"

SeviiSeaRouteD_EventScript_Morwenna_Text_0:
# 40 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "The water's warm here, straight up from\n"
	.string "the trench. My Pokémon say it hums. I\l"
	.string "can't hear it.$"

SeviiSeaRouteD_Text_CadocIntro::
# 16 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "There's nothing under us but sea!\n"
	.string "Doesn't that make you want to battle?$"

SeviiSeaRouteD_Text_CadocDefeat::
# 20 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Now it makes me want a towel.$"

SeviiSeaRouteD_Text_ThalassaIntro::
# 29 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "You came all this way south? Nobody\n"
	.string "comes south! Let's make it worth your\l"
	.string "while.$"

SeviiSeaRouteD_Text_ThalassaDefeat::
# 33 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Oh, that was worth mine!$"

SeviiSeaRouteD_Text_MorwennaIntro::
# 43 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "You came up from the deep water? So did\n"
	.string "I. Let's see what else we've got in\l"
	.string "common!$"

SeviiSeaRouteD_Text_MorwennaDefeat::
# 47 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Not that, then.$"
