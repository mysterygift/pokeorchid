MtBatok_LowerFace_MapScripts::
# 3 "data/maps/MtBatok_LowerFace/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_LowerFace_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_LowerFace_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtBatok_LowerFace/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
	return


MtBatok_LowerFace_EventScript_Daniel::
# 11 "data/maps/MtBatok_LowerFace/scripts.pory"
	trainerbattle_single TRAINER_DANIEL, MtBatok_LowerFace_Text_DanielIntro, MtBatok_LowerFace_Text_DanielDefeat
# 12 "data/maps/MtBatok_LowerFace/scripts.pory"
	msgbox MtBatok_LowerFace_EventScript_Daniel_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_LowerFace_EventScript_Joanne::
# 25 "data/maps/MtBatok_LowerFace/scripts.pory"
	trainerbattle_single TRAINER_JOANNE, MtBatok_LowerFace_Text_JoanneIntro, MtBatok_LowerFace_Text_JoanneDefeat
# 26 "data/maps/MtBatok_LowerFace/scripts.pory"
	msgbox MtBatok_LowerFace_EventScript_Joanne_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_LowerFace_EventScript_Irfan::
# 39 "data/maps/MtBatok_LowerFace/scripts.pory"
	trainerbattle_single TRAINER_IRFAN_BATOK, MtBatok_LowerFace_Text_IrfanIntro, MtBatok_LowerFace_Text_IrfanDefeat
# 40 "data/maps/MtBatok_LowerFace/scripts.pory"
	msgbox MtBatok_LowerFace_EventScript_Irfan_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_LowerFace_EventScript_Samy::
# 53 "data/maps/MtBatok_LowerFace/scripts.pory"
	trainerbattle_single TRAINER_SAMY, MtBatok_LowerFace_Text_SamyIntro, MtBatok_LowerFace_Text_SamyDefeat
# 54 "data/maps/MtBatok_LowerFace/scripts.pory"
	msgbox MtBatok_LowerFace_EventScript_Samy_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_LowerFace_EventScript_Hiker::
# 67 "data/maps/MtBatok_LowerFace/scripts.pory"
	msgbox MtBatok_LowerFace_EventScript_Hiker_Text_0, MSGBOX_NPC
	return


MtBatok_LowerFace_EventScript_Daniel_Text_0:
# 12 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "It's darker inside. Your eyes will\n"
	.string "adjust.$"

MtBatok_LowerFace_EventScript_Joanne_Text_0:
# 26 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "Don't feed the wild Pokémon, they get\n"
	.string "bold.$"

MtBatok_LowerFace_EventScript_Irfan_Text_0:
# 40 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "The stream on the left falls all the way\n"
	.string "down.$"

MtBatok_LowerFace_EventScript_Samy_Text_0:
# 54 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "Switchbacks all the way up. Mind the\n"
	.string "edges.$"

MtBatok_LowerFace_EventScript_Hiker_Text_0:
# 67 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "Out in the open at last! After all those\n"
	.string "tunnels, the wind feels wonderful.\p"
	.string "From here it's switchbacks most of the\n"
	.string "way. Then back into the rock for a bit.$"

MtBatok_LowerFace_Text_DanielIntro::
# 16 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "The cave above is the next stop.\n"
	.string "Through me first!$"

MtBatok_LowerFace_Text_DanielDefeat::
# 20 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "Through you go.$"

MtBatok_LowerFace_Text_JoanneIntro::
# 30 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "Rangers keep an eye on this slope. And\n"
	.string "on you!$"

MtBatok_LowerFace_Text_JoanneDefeat::
# 34 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "You can look after yourself.$"

MtBatok_LowerFace_Text_IrfanIntro::
# 44 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "From up here you can see Faber Town!\n"
	.string "Battle!$"

MtBatok_LowerFace_Text_IrfanDefeat::
# 48 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "And now Faber Town saw me lose.$"

MtBatok_LowerFace_Text_SamyIntro::
# 58 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "Daylight! First time out of the rock?\n"
	.string "Battle me!$"

MtBatok_LowerFace_Text_SamyDefeat::
# 62 "data/maps/MtBatok_LowerFace/scripts.pory"
	.string "Sun in my eyes. That's my excuse.$"
