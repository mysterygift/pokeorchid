MtBatok_3F_MapScripts::
# 2 "data/maps/MtBatok_3F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/MtBatok_3F/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
	return


MtBatok_3F_EventScript_Route1::
# 11 "data/maps/MtBatok_3F/scripts.pory"
	msgbox MtBatok_3F_EventScript_Route1_Text_0, MSGBOX_NPC
	return


MtBatok_3F_EventScript_Gopal::
# 18 "data/maps/MtBatok_3F/scripts.pory"
	trainerbattle_single TRAINER_GOPAL, MtBatok_3F_Text_GopalIntro, MtBatok_3F_Text_GopalDefeat
# 19 "data/maps/MtBatok_3F/scripts.pory"
	msgbox MtBatok_3F_EventScript_Gopal_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_3F_EventScript_JunHao::
# 32 "data/maps/MtBatok_3F/scripts.pory"
	trainerbattle_single TRAINER_JUN_HAO_BATOK, MtBatok_3F_Text_JunHaoIntro, MtBatok_3F_Text_JunHaoDefeat
# 33 "data/maps/MtBatok_3F/scripts.pory"
	msgbox MtBatok_3F_EventScript_JunHao_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_3F_EventScript_Faizal::
# 46 "data/maps/MtBatok_3F/scripts.pory"
	trainerbattle_single TRAINER_FAIZAL_BATOK, MtBatok_3F_Text_FaizalIntro, MtBatok_3F_Text_FaizalDefeat
# 47 "data/maps/MtBatok_3F/scripts.pory"
	msgbox MtBatok_3F_EventScript_Faizal_Text_0, MSGBOX_AUTOCLOSE
	end


MtBatok_3F_EventScript_Route1_Text_0:
# 11 "data/maps/MtBatok_3F/scripts.pory"
	.string "Faber Town's just ahead. Meru climbs\n"
	.string "this every morning, you know.$"

MtBatok_3F_EventScript_Gopal_Text_0:
# 19 "data/maps/MtBatok_3F/scripts.pory"
	.string "Faber Town's just down the slope.$"

MtBatok_3F_EventScript_JunHao_Text_0:
# 33 "data/maps/MtBatok_3F/scripts.pory"
	.string "This room's a dead end, but I like it.$"

MtBatok_3F_EventScript_Faizal_Text_0:
# 47 "data/maps/MtBatok_3F/scripts.pory"
	.string "Meru's Pokémon hit hard. Bring\n"
	.string "something that flies.$"

MtBatok_3F_Text_GopalIntro::
# 23 "data/maps/MtBatok_3F/scripts.pory"
	.string "Nearly out! One more battle for the\n"
	.string "road.$"

MtBatok_3F_Text_GopalDefeat::
# 27 "data/maps/MtBatok_3F/scripts.pory"
	.string "Ha! Strong legs, strong Pokémon.$"

MtBatok_3F_Text_JunHaoIntro::
# 37 "data/maps/MtBatok_3F/scripts.pory"
	.string "Found a quiet corner, now you found me!$"

MtBatok_3F_Text_JunHaoDefeat::
# 41 "data/maps/MtBatok_3F/scripts.pory"
	.string "Quiet corner, loud loss.$"

MtBatok_3F_Text_FaizalIntro::
# 51 "data/maps/MtBatok_3F/scripts.pory"
	.string "Meru climbs past here every morning.\n"
	.string "Every morning!$"

MtBatok_3F_Text_FaizalDefeat::
# 55 "data/maps/MtBatok_3F/scripts.pory"
	.string "Hmph. Meru would have won.$"
