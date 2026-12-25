MtBatok_UpperFace_MapScripts::
	.byte 0


MtBatok_UpperFace_EventScript_Faridah::
# 7 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_FARIDAH, MtBatok_UpperFace_Text_FaridahIntro, MtBatok_UpperFace_Text_FaridahDefeat
# 8 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Faridah_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Shanti::
# 21 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_SHANTI, MtBatok_UpperFace_Text_ShantiIntro, MtBatok_UpperFace_Text_ShantiDefeat
# 22 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Shanti_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Goh::
# 35 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_GOH_BATOK, MtBatok_UpperFace_Text_GohIntro, MtBatok_UpperFace_Text_GohDefeat
# 36 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Goh_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Zainal::
# 49 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_ZAINAL, MtBatok_UpperFace_Text_ZainalIntro, MtBatok_UpperFace_Text_ZainalDefeat
# 50 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Zainal_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_Rajan::
# 63 "data/maps/MtBatok_UpperFace/scripts.pory"
	trainerbattle_single TRAINER_RAJAN_BATOK, MtBatok_UpperFace_Text_RajanIntro, MtBatok_UpperFace_Text_RajanDefeat
# 64 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_Rajan_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_UpperFace_EventScript_WhiteRock::
# 78 "data/maps/MtBatok_UpperFace/scripts.pory"
	msgbox MtBatok_UpperFace_EventScript_WhiteRock_Text_0, MSGBOX_SIGN
	return


MtBatok_UpperFace_EventScript_Faridah_Text_0:
# 8 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Go on, the summit's just ahead.$"

MtBatok_UpperFace_EventScript_Shanti_Text_0:
# 22 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Have you seen the white rock? People\n"
	.string "make wishes there.$"

MtBatok_UpperFace_EventScript_Goh_Text_0:
# 36 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The summit is just past the last stairs.$"

MtBatok_UpperFace_EventScript_Zainal_Text_0:
# 50 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "There's a quiet spot at the east end of\n"
	.string "the top shelf.$"

MtBatok_UpperFace_EventScript_Rajan_Text_0:
# 64 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The path ducks into the rock twice\n"
	.string "more.$"

MtBatok_UpperFace_EventScript_WhiteRock_Text_0:
# 78 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "A small white rock, smooth and oddly\n"
	.string "warm to the touch.$"

MtBatok_UpperFace_Text_FaridahIntro::
# 12 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "The top of Batok! Almost. One more\n"
	.string "battle.$"

MtBatok_UpperFace_Text_FaridahDefeat::
# 16 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "You've earned the view.$"

MtBatok_UpperFace_Text_ShantiIntro::
# 26 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Last shelf before the top. Last chance\n"
	.string "to stop you!$"

MtBatok_UpperFace_Text_ShantiDefeat::
# 30 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "No stopping you, then.$"

MtBatok_UpperFace_Text_GohIntro::
# 40 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Few people make it this high. Show me\n"
	.string "why you did.$"

MtBatok_UpperFace_Text_GohDefeat::
# 44 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Now I know why.$"

MtBatok_UpperFace_Text_ZainalIntro::
# 54 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Rangers patrol all the way to the\n"
	.string "summit. Ready?$"

MtBatok_UpperFace_Text_ZainalDefeat::
# 58 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Ready, and then some.$"

MtBatok_UpperFace_Text_RajanIntro::
# 68 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Thin air up here! Breathe deep and\n"
	.string "battle!$"

MtBatok_UpperFace_Text_RajanDefeat::
# 72 "data/maps/MtBatok_UpperFace/scripts.pory"
	.string "Out of breath. You?$"
