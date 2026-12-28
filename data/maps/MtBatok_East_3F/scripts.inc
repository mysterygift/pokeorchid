MtBatok_East_3F_MapScripts::
# 3 "data/maps/MtBatok_East_3F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_East_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_East_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtBatok_East_3F/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
	return


MtBatok_East_3F_EventScript_Bala::
# 11 "data/maps/MtBatok_East_3F/scripts.pory"
	trainerbattle_single TRAINER_BALA_BATOK, MtBatok_East_3F_Text_BalaIntro, MtBatok_East_3F_Text_BalaDefeat
# 12 "data/maps/MtBatok_East_3F/scripts.pory"
	msgbox MtBatok_East_3F_EventScript_Bala_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_3F_EventScript_WeiMing::
# 25 "data/maps/MtBatok_East_3F/scripts.pory"
	trainerbattle_single TRAINER_WEI_MING_BATOK, MtBatok_East_3F_Text_WeiMingIntro, MtBatok_East_3F_Text_WeiMingDefeat
# 26 "data/maps/MtBatok_East_3F/scripts.pory"
	msgbox MtBatok_East_3F_EventScript_WeiMing_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_3F_EventScript_Tan::
# 39 "data/maps/MtBatok_East_3F/scripts.pory"
	trainerbattle_single TRAINER_TAN_BATOK, MtBatok_East_3F_Text_TanIntro, MtBatok_East_3F_Text_TanDefeat
# 40 "data/maps/MtBatok_East_3F/scripts.pory"
	msgbox MtBatok_East_3F_EventScript_Tan_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_3F_EventScript_Nadia::
# 53 "data/maps/MtBatok_East_3F/scripts.pory"
	trainerbattle_single TRAINER_NADIA, MtBatok_East_3F_Text_NadiaIntro, MtBatok_East_3F_Text_NadiaDefeat
# 54 "data/maps/MtBatok_East_3F/scripts.pory"
	msgbox MtBatok_East_3F_EventScript_Nadia_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_3F_EventScript_Rosnah::
# 67 "data/maps/MtBatok_East_3F/scripts.pory"
	trainerbattle_single TRAINER_ROSNAH, MtBatok_East_3F_Text_RosnahIntro, MtBatok_East_3F_Text_RosnahDefeat
# 68 "data/maps/MtBatok_East_3F/scripts.pory"
	msgbox MtBatok_East_3F_EventScript_Rosnah_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_East_3F_EventScript_Bala_Text_0:
# 12 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "Outside it's windy. Hold on to your hat.$"

MtBatok_East_3F_EventScript_WeiMing_Text_0:
# 26 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "The spring falls from somewhere up top.$"

MtBatok_East_3F_EventScript_Tan_Text_0:
# 40 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "With Surf you could cut across. I like\n"
	.string "the walk.$"

MtBatok_East_3F_EventScript_Nadia_Text_0:
# 54 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "Save some of the view for me, okay?$"

MtBatok_East_3F_EventScript_Rosnah_Text_0:
# 68 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "Up the west hall, then the light.$"

MtBatok_East_3F_Text_BalaIntro::
# 16 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "You found the way out? Not past me you\n"
	.string "won't!$"

MtBatok_East_3F_Text_BalaDefeat::
# 20 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "Fine, fine, past me you go.$"

MtBatok_East_3F_Text_WeiMingIntro::
# 30 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "I set up camp by the spring! Battle me\n"
	.string "here!$"

MtBatok_East_3F_Text_WeiMingDefeat::
# 34 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "My camp, my loss...$"

MtBatok_East_3F_Text_TanIntro::
# 44 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "The long way round the lake. Good.\n"
	.string "Patience!$"

MtBatok_East_3F_Text_TanDefeat::
# 48 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "Patience and strength, both.$"

MtBatok_East_3F_Text_NadiaIntro::
# 58 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "I'm climbing to the top. Are you? Prove\n"
	.string "it!$"

MtBatok_East_3F_Text_NadiaDefeat::
# 62 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "You'll get there before me.$"

MtBatok_East_3F_Text_RosnahIntro::
# 72 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "Fresh from East 2F? Let's see how\n"
	.string "fresh.$"

MtBatok_East_3F_Text_RosnahDefeat::
# 76 "data/maps/MtBatok_East_3F/scripts.pory"
	.string "Very fresh indeed.$"
