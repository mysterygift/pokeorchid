MtBatok_1F_MapScripts::
# 2 "data/maps/MtBatok_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/MtBatok_1F/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
	return


MtBatok_1F_EventScript_Route1::
# 11 "data/maps/MtBatok_1F/scripts.pory"
	msgbox MtBatok_1F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


MtBatok_1F_EventScript_Darren::
# 18 "data/maps/MtBatok_1F/scripts.pory"
	trainerbattle_single TRAINER_DARREN_BATOK, MtBatok_1F_Text_DarrenIntro, MtBatok_1F_Text_DarrenDefeat
# 19 "data/maps/MtBatok_1F/scripts.pory"
	msgbox MtBatok_1F_EventScript_Darren_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_1F_EventScript_Rahim::
# 32 "data/maps/MtBatok_1F/scripts.pory"
	trainerbattle_single TRAINER_RAHIM, MtBatok_1F_Text_RahimIntro, MtBatok_1F_Text_RahimDefeat
# 33 "data/maps/MtBatok_1F/scripts.pory"
	msgbox MtBatok_1F_EventScript_Rahim_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_1F_EventScript_MeiLing::
# 46 "data/maps/MtBatok_1F/scripts.pory"
	trainerbattle_single TRAINER_MEI_LING_BATOK, MtBatok_1F_Text_MeiLingIntro, MtBatok_1F_Text_MeiLingDefeat
# 47 "data/maps/MtBatok_1F/scripts.pory"
	msgbox MtBatok_1F_EventScript_MeiLing_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_1F_EventScript_Route1_Text_0:
# 11 "data/maps/MtBatok_1F/scripts.pory"
	.string "Mt. Batok goes up three floors to Faber\n"
	.string "Town. Mind the loose rocks!$"

MtBatok_1F_EventScript_Darren_Text_0:
# 19 "data/maps/MtBatok_1F/scripts.pory"
	.string "Cave air is nice and cool, right?$"

MtBatok_1F_EventScript_Rahim_Text_0:
# 33 "data/maps/MtBatok_1F/scripts.pory"
	.string "Faber Town's up the ladders. Three\n"
	.string "floors.$"

MtBatok_1F_EventScript_MeiLing_Text_0:
# 47 "data/maps/MtBatok_1F/scripts.pory"
	.string "The lake's so pretty. Shame I can't swim\n"
	.string "it.$"

MtBatok_1F_Text_DarrenIntro::
# 23 "data/maps/MtBatok_1F/scripts.pory"
	.string "I camp up here every school holiday!$"

MtBatok_1F_Text_DarrenDefeat::
# 27 "data/maps/MtBatok_1F/scripts.pory"
	.string "Aiyoh, my tent pegs are shaking.$"

MtBatok_1F_Text_RahimIntro::
# 37 "data/maps/MtBatok_1F/scripts.pory"
	.string "Mind your step! Batok's floor is all\n"
	.string "loose stones.$"

MtBatok_1F_Text_RahimDefeat::
# 41 "data/maps/MtBatok_1F/scripts.pory"
	.string "Steady on, you've got good footing.$"

MtBatok_1F_Text_MeiLingIntro::
# 51 "data/maps/MtBatok_1F/scripts.pory"
	.string "Packed my lunch, now I need a battle!$"

MtBatok_1F_Text_MeiLingDefeat::
# 55 "data/maps/MtBatok_1F/scripts.pory"
	.string "Okay, okay, you win. Want a curry puff?$"
