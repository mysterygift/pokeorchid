MtBatok_2F_MapScripts::
# 2 "data/maps/MtBatok_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/MtBatok_2F/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
	return


MtBatok_2F_EventScript_Route1::
# 11 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


MtBatok_2F_EventScript_Ravi::
# 18 "data/maps/MtBatok_2F/scripts.pory"
	trainerbattle_single TRAINER_RAVI_BATOK, MtBatok_2F_Text_RaviIntro, MtBatok_2F_Text_RaviDefeat
# 19 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_Ravi_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_2F_EventScript_HockSeng::
# 32 "data/maps/MtBatok_2F/scripts.pory"
	trainerbattle_single TRAINER_HOCK_SENG, MtBatok_2F_Text_HockSengIntro, MtBatok_2F_Text_HockSengDefeat
# 33 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_HockSeng_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_2F_EventScript_Azman::
# 46 "data/maps/MtBatok_2F/scripts.pory"
	trainerbattle_single TRAINER_AZMAN, MtBatok_2F_Text_AzmanIntro, MtBatok_2F_Text_AzmanDefeat
# 47 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_Azman_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_2F_EventScript_Priya::
# 60 "data/maps/MtBatok_2F/scripts.pory"
	trainerbattle_single TRAINER_PRIYA_BATOK, MtBatok_2F_Text_PriyaIntro, MtBatok_2F_Text_PriyaDefeat
# 61 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_Priya_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_2F_EventScript_Route1_Text_0:
# 11 "data/maps/MtBatok_2F/scripts.pory"
	.string "I think I'm lost. Is up this way?$"

MtBatok_2F_EventScript_Ravi_Text_0:
# 19 "data/maps/MtBatok_2F/scripts.pory"
	.string "Deep inside, the rock is warmer still.$"

MtBatok_2F_EventScript_HockSeng_Text_0:
# 33 "data/maps/MtBatok_2F/scripts.pory"
	.string "Somebody climbed this mountain long\n"
	.string "before us.$"

MtBatok_2F_EventScript_Azman_Text_0:
# 47 "data/maps/MtBatok_2F/scripts.pory"
	.string "If you're going to Meru's Gym, punch\n"
	.string "harder than me.$"

MtBatok_2F_EventScript_Priya_Text_0:
# 61 "data/maps/MtBatok_2F/scripts.pory"
	.string "There's a little room above the falls. No\n"
	.string "way up for me.$"

MtBatok_2F_Text_RaviIntro::
# 23 "data/maps/MtBatok_2F/scripts.pory"
	.string "It's warm in here. My Pokémon like it\n"
	.string "warm!$"

MtBatok_2F_Text_RaviDefeat::
# 27 "data/maps/MtBatok_2F/scripts.pory"
	.string "Fizzled out...$"

MtBatok_2F_Text_HockSengIntro::
# 37 "data/maps/MtBatok_2F/scripts.pory"
	.string "Old marks on these walls! Don't step on\n"
	.string "my notes!$"

MtBatok_2F_Text_HockSengDefeat::
# 41 "data/maps/MtBatok_2F/scripts.pory"
	.string "My notes! Never mind, I'll redo them.$"

MtBatok_2F_Text_AzmanIntro::
# 51 "data/maps/MtBatok_2F/scripts.pory"
	.string "Meru's students train on these slopes.\n"
	.string "Hup!$"

MtBatok_2F_Text_AzmanDefeat::
# 55 "data/maps/MtBatok_2F/scripts.pory"
	.string "Hup... ow.$"

MtBatok_2F_Text_PriyaIntro::
# 65 "data/maps/MtBatok_2F/scripts.pory"
	.string "The waterfall's so loud! Let's battle\n"
	.string "over it!$"

MtBatok_2F_Text_PriyaDefeat::
# 69 "data/maps/MtBatok_2F/scripts.pory"
	.string "You win! I couldn't hear myself think.$"
