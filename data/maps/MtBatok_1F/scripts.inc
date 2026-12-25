MtBatok_1F_MapScripts::
	.byte 0


MtBatok_1F_EventScript_Route1::
# 7 "data/maps/MtBatok_1F/scripts.pory"
	msgbox MtBatok_1F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


MtBatok_1F_EventScript_Darren::
# 14 "data/maps/MtBatok_1F/scripts.pory"
	trainerbattle_single TRAINER_DARREN_BATOK, MtBatok_1F_Text_DarrenIntro, MtBatok_1F_Text_DarrenDefeat
# 15 "data/maps/MtBatok_1F/scripts.pory"
	msgbox MtBatok_1F_EventScript_Darren_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_1F_EventScript_Rahim::
# 28 "data/maps/MtBatok_1F/scripts.pory"
	trainerbattle_single TRAINER_RAHIM, MtBatok_1F_Text_RahimIntro, MtBatok_1F_Text_RahimDefeat
# 29 "data/maps/MtBatok_1F/scripts.pory"
	msgbox MtBatok_1F_EventScript_Rahim_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_1F_EventScript_MeiLing::
# 42 "data/maps/MtBatok_1F/scripts.pory"
	trainerbattle_single TRAINER_MEI_LING_BATOK, MtBatok_1F_Text_MeiLingIntro, MtBatok_1F_Text_MeiLingDefeat
# 43 "data/maps/MtBatok_1F/scripts.pory"
	msgbox MtBatok_1F_EventScript_MeiLing_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_1F_EventScript_Route1_Text_0:
# 7 "data/maps/MtBatok_1F/scripts.pory"
	.string "Mt. Batok goes up three floors to Faber\n"
	.string "Town. Mind the loose rocks!$"

MtBatok_1F_EventScript_Darren_Text_0:
# 15 "data/maps/MtBatok_1F/scripts.pory"
	.string "Cave air is nice and cool, right?$"

MtBatok_1F_EventScript_Rahim_Text_0:
# 29 "data/maps/MtBatok_1F/scripts.pory"
	.string "Faber Town's up the ladders. Three\n"
	.string "floors.$"

MtBatok_1F_EventScript_MeiLing_Text_0:
# 43 "data/maps/MtBatok_1F/scripts.pory"
	.string "The lake's so pretty. Shame I can't swim\n"
	.string "it.$"

MtBatok_1F_Text_DarrenIntro::
# 19 "data/maps/MtBatok_1F/scripts.pory"
	.string "I camp up here every school holiday!$"

MtBatok_1F_Text_DarrenDefeat::
# 23 "data/maps/MtBatok_1F/scripts.pory"
	.string "Aiyoh, my tent pegs are shaking.$"

MtBatok_1F_Text_RahimIntro::
# 33 "data/maps/MtBatok_1F/scripts.pory"
	.string "Mind your step! Batok's floor is all\n"
	.string "loose stones.$"

MtBatok_1F_Text_RahimDefeat::
# 37 "data/maps/MtBatok_1F/scripts.pory"
	.string "Steady on, you've got good footing.$"

MtBatok_1F_Text_MeiLingIntro::
# 47 "data/maps/MtBatok_1F/scripts.pory"
	.string "Packed my lunch, now I need a battle!$"

MtBatok_1F_Text_MeiLingDefeat::
# 51 "data/maps/MtBatok_1F/scripts.pory"
	.string "Okay, okay, you win. Want a curry puff?$"
