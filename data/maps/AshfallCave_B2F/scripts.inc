AshfallCave_B2F_MapScripts::
	.byte 0


AshfallCave_EventScript_Kade::
# 4 "data/maps/AshfallCave_B2F/scripts.pory"
	trainerbattle_single TRAINER_ASHFALL_KADE, AshfallCave_Text_KadeIntro, AshfallCave_Text_KadeDefeat
# 5 "data/maps/AshfallCave_B2F/scripts.pory"
	msgbox AshfallCave_Text_KadePost, MSGBOX_AUTOCLOSE
	return


AshfallCave_EventScript_Gorran::
# 21 "data/maps/AshfallCave_B2F/scripts.pory"
	trainerbattle_single TRAINER_ASHFALL_GORRAN, AshfallCave_Text_GorranIntro, AshfallCave_Text_GorranDefeat
# 22 "data/maps/AshfallCave_B2F/scripts.pory"
	msgbox AshfallCave_Text_GorranPost, MSGBOX_AUTOCLOSE
	return


AshfallCave_EventScript_Sela::
# 38 "data/maps/AshfallCave_B2F/scripts.pory"
	trainerbattle_single TRAINER_ASHFALL_SELA, AshfallCave_Text_SelaIntro, AshfallCave_Text_SelaDefeat
# 39 "data/maps/AshfallCave_B2F/scripts.pory"
	msgbox AshfallCave_Text_SelaPost, MSGBOX_AUTOCLOSE
	return


AshfallCave_Text_KadeIntro::
# 8 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "Down here the rock fights back. So do I!$"

AshfallCave_Text_KadeDefeat::
# 12 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "The rock wins again.$"

AshfallCave_Text_KadePost::
# 16 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "I've been punching that wall for a week.\n"
	.string "It's a little bit smaller now.$"

AshfallCave_Text_GorranIntro::
# 25 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "Mind the lava! It doesn't mind you.$"

AshfallCave_Text_GorranDefeat::
# 29 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "I'll sit down a while.$"

AshfallCave_Text_GorranPost::
# 33 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "The lava only runs in the bends. Keep to\n"
	.string "the high rock and you'll be fine.$"

AshfallCave_Text_SelaIntro::
# 42 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "A picnic in a volcano! The sandwiches\n"
	.string "toast themselves!$"

AshfallCave_Text_SelaDefeat::
# 46 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "Crispy...$"

AshfallCave_Text_SelaPost::
# 50 "data/maps/AshfallCave_B2F/scripts.pory"
	.string "I'd go back up before your shoes melt.$"
