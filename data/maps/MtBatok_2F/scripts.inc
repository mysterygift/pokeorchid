MtBatok_2F_MapScripts::
	.byte 0


MtBatok_2F_EventScript_Route1::
# 7 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


MtBatok_2F_EventScript_Ravi::
# 14 "data/maps/MtBatok_2F/scripts.pory"
	trainerbattle_single TRAINER_RAVI_BATOK, MtBatok_2F_Text_RaviIntro, MtBatok_2F_Text_RaviDefeat
# 15 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_Ravi_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_2F_EventScript_HockSeng::
# 28 "data/maps/MtBatok_2F/scripts.pory"
	trainerbattle_single TRAINER_HOCK_SENG, MtBatok_2F_Text_HockSengIntro, MtBatok_2F_Text_HockSengDefeat
# 29 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_HockSeng_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_2F_EventScript_Azman::
# 42 "data/maps/MtBatok_2F/scripts.pory"
	trainerbattle_single TRAINER_AZMAN, MtBatok_2F_Text_AzmanIntro, MtBatok_2F_Text_AzmanDefeat
# 43 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_Azman_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_2F_EventScript_Priya::
# 56 "data/maps/MtBatok_2F/scripts.pory"
	trainerbattle_single TRAINER_PRIYA_BATOK, MtBatok_2F_Text_PriyaIntro, MtBatok_2F_Text_PriyaDefeat
# 57 "data/maps/MtBatok_2F/scripts.pory"
	msgbox MtBatok_2F_EventScript_Priya_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_2F_EventScript_Route1_Text_0:
# 7 "data/maps/MtBatok_2F/scripts.pory"
	.string "I think I'm lost. Is up this way?$"

MtBatok_2F_EventScript_Ravi_Text_0:
# 15 "data/maps/MtBatok_2F/scripts.pory"
	.string "Deep inside, the rock is warmer still.$"

MtBatok_2F_EventScript_HockSeng_Text_0:
# 29 "data/maps/MtBatok_2F/scripts.pory"
	.string "Somebody climbed this mountain long\n"
	.string "before us.$"

MtBatok_2F_EventScript_Azman_Text_0:
# 43 "data/maps/MtBatok_2F/scripts.pory"
	.string "If you're going to Meru's Gym, punch\n"
	.string "harder than me.$"

MtBatok_2F_EventScript_Priya_Text_0:
# 57 "data/maps/MtBatok_2F/scripts.pory"
	.string "There's a little room above the falls. No\n"
	.string "way up for me.$"

MtBatok_2F_Text_RaviIntro::
# 19 "data/maps/MtBatok_2F/scripts.pory"
	.string "It's warm in here. My Pokémon like it\n"
	.string "warm!$"

MtBatok_2F_Text_RaviDefeat::
# 23 "data/maps/MtBatok_2F/scripts.pory"
	.string "Fizzled out...$"

MtBatok_2F_Text_HockSengIntro::
# 33 "data/maps/MtBatok_2F/scripts.pory"
	.string "Old marks on these walls! Don't step on\n"
	.string "my notes!$"

MtBatok_2F_Text_HockSengDefeat::
# 37 "data/maps/MtBatok_2F/scripts.pory"
	.string "My notes! Never mind, I'll redo them.$"

MtBatok_2F_Text_AzmanIntro::
# 47 "data/maps/MtBatok_2F/scripts.pory"
	.string "Meru's students train on these slopes.\n"
	.string "Hup!$"

MtBatok_2F_Text_AzmanDefeat::
# 51 "data/maps/MtBatok_2F/scripts.pory"
	.string "Hup... ow.$"

MtBatok_2F_Text_PriyaIntro::
# 61 "data/maps/MtBatok_2F/scripts.pory"
	.string "The waterfall's so loud! Let's battle\n"
	.string "over it!$"

MtBatok_2F_Text_PriyaDefeat::
# 65 "data/maps/MtBatok_2F/scripts.pory"
	.string "You win! I couldn't hear myself think.$"
