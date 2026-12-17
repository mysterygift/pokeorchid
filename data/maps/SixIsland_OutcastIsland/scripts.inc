SixIsland_OutcastIsland_MapScripts::
	.byte 0


SixIsland_OutcastIsland_EventScript_Selwyn::
# 5 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	trainerbattle_single TRAINER_SELWYN, SixIsland_OutcastIsland_Text_SelwynIntro, SixIsland_OutcastIsland_Text_SelwynDefeat
# 6 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	msgbox SixIsland_OutcastIsland_EventScript_Selwyn_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_OutcastIsland_EventScript_Caspian::
# 19 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	trainerbattle_single TRAINER_CASPIAN, SixIsland_OutcastIsland_Text_CaspianIntro, SixIsland_OutcastIsland_Text_CaspianDefeat
# 20 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	msgbox SixIsland_OutcastIsland_EventScript_Caspian_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_OutcastIsland_EventScript_Nerys::
# 33 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	trainerbattle_single TRAINER_NERYS, SixIsland_OutcastIsland_Text_NerysIntro, SixIsland_OutcastIsland_Text_NerysDefeat
# 34 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	msgbox SixIsland_OutcastIsland_EventScript_Nerys_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_OutcastIsland_EventScript_Selwyn_Text_0:
# 6 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "It's only called Outcast Island because\n"
	.string "the tide kept casting things out onto\l"
	.string "it. Boots, mostly. I've found nine, and\l"
	.string "no two the same.$"

SixIsland_OutcastIsland_EventScript_Caspian_Text_0:
# 20 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "There's a cave on the island. I've heard\n"
	.string "it has a different sort of Pokémon in it\l"
	.string "every time anybody tells the story.$"

SixIsland_OutcastIsland_EventScript_Nerys_Text_0:
# 34 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "If you swim here after dark, the\n"
	.string "Lanturn light the way between the\l"
	.string "rocks. It's the prettiest road on Six\l"
	.string "Island, and nobody had to build it.$"

SixIsland_OutcastIsland_Text_SelwynIntro::
# 10 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "Oh, company! Pull up some sand. I'd\n"
	.string "offer you a sandwich, but I used it.$"

SixIsland_OutcastIsland_Text_SelwynDefeat::
# 14 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "The one that got away!$"

SixIsland_OutcastIsland_Text_CaspianIntro::
# 24 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "Keep to the middle! There are rocks on\n"
	.string "the left, rocks on the right, and me!$"

SixIsland_OutcastIsland_Text_CaspianDefeat::
# 28 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "Run aground!$"

SixIsland_OutcastIsland_Text_NerysIntro::
# 38 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "You're going all the way to the island?\n"
	.string "Good for you! Have a battle first. It'll\l"
	.string "warm you up.$"

SixIsland_OutcastIsland_Text_NerysDefeat::
# 42 "data/maps/SixIsland_OutcastIsland/scripts.pory"
	.string "That was bracing!$"
