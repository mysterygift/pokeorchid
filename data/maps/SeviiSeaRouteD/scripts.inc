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


SeviiSeaRouteD_EventScript_Corwen::
# 54 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_CORWEN, SeviiSeaRouteD_Text_CorwenIntro, SeviiSeaRouteD_Text_CorwenDefeat
# 55 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Corwen_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD_EventScript_Idris::
# 67 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_IDRIS, SeviiSeaRouteD_Text_IdrisIntro, SeviiSeaRouteD_Text_IdrisDefeat
# 68 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Idris_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD_EventScript_Elin::
# 80 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_ELIN, SeviiSeaRouteD_Text_ElinIntro, SeviiSeaRouteD_Text_ElinDefeat
# 81 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Elin_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD_EventScript_Iolo::
# 93 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_IOLO, SeviiSeaRouteD_Text_IoloIntro, SeviiSeaRouteD_Text_IoloDefeat
# 94 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Iolo_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD_EventScript_Seren::
# 106 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_SEREN, SeviiSeaRouteD_Text_SerenIntro, SeviiSeaRouteD_Text_SerenDefeat
# 107 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Seren_Text_0, MSGBOX_AUTOCLOSE
	return


SeviiSeaRouteD_EventScript_Emrys::
# 119 "data/maps/SeviiSeaRouteD/scripts.pory"
	trainerbattle_single TRAINER_EMRYS, SeviiSeaRouteD_Text_EmrysIntro, SeviiSeaRouteD_Text_EmrysDefeat
# 120 "data/maps/SeviiSeaRouteD/scripts.pory"
	msgbox SeviiSeaRouteD_EventScript_Emrys_Text_0, MSGBOX_AUTOCLOSE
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

SeviiSeaRouteD_EventScript_Corwen_Text_0:
# 55 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "The Murkrow here pinch my lunch every\n"
	.string "day. I've stopped bringing any.$"

SeviiSeaRouteD_EventScript_Idris_Text_0:
# 68 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Rookery Rocks, they call these. Noisy in\n"
	.string "the spring.$"

SeviiSeaRouteD_EventScript_Elin_Text_0:
# 81 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Between the rocks it's just shallow\n"
	.string "enough to walk. Your shoes'll get wet,\l"
	.string "mind.$"

SeviiSeaRouteD_EventScript_Iolo_Text_0:
# 94 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "The fish here bite best at night. It's a\n"
	.string "bit spooky, mind.$"

SeviiSeaRouteD_EventScript_Seren_Text_0:
# 107 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "On a clear night out here you can see\n"
	.string "every star there is.$"

SeviiSeaRouteD_EventScript_Emrys_Text_0:
# 120 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "There's a way through the wood if you\n"
	.string "look for it. I found it in the end.$"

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

SeviiSeaRouteD_Text_CorwenIntro::
# 58 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "I train in the dark wood on Raven Isle.\n"
	.string "Nobody comes to bother me. Well, nearly\l"
	.string "nobody.$"

SeviiSeaRouteD_Text_CorwenDefeat::
# 62 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Good! That's the most fun I've had all\n"
	.string "week.$"

SeviiSeaRouteD_Text_IdrisIntro::
# 71 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "The rocks round here are full of nests.\n"
	.string "Mind nothing dives on you!$"

SeviiSeaRouteD_Text_IdrisDefeat::
# 75 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "I think something just dived on me.$"

SeviiSeaRouteD_Text_ElinIntro::
# 84 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "The water barely moves out here. It's\n"
	.string "like swimming in a bath.$"

SeviiSeaRouteD_Text_ElinDefeat::
# 88 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "A warm bath, after that.$"

SeviiSeaRouteD_Text_IoloIntro::
# 97 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "I came out to Raven Isle to fish where\n"
	.string "it's quiet. You've found me anyway!$"

SeviiSeaRouteD_Text_IoloDefeat::
# 101 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "No more quiet for me.$"

SeviiSeaRouteD_Text_SerenIntro::
# 110 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "My name means star. Want to see me\n"
	.string "shine?$"

SeviiSeaRouteD_Text_SerenDefeat::
# 114 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Oh, I've gone dim.$"

SeviiSeaRouteD_Text_EmrysIntro::
# 123 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Raven Isle's darker than it looks. I\n"
	.string "keep walking into trees!$"

SeviiSeaRouteD_Text_EmrysDefeat::
# 127 "data/maps/SeviiSeaRouteD/scripts.pory"
	.string "Ow. That one felt like a tree too.$"
