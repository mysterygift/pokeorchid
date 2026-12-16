PoketopiaCoastRoad_MapScripts::
	.byte 0


PoketopiaCoastRoad_EventScript_Sign::
# 5 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


PoketopiaCoastRoad_EventScript_KimHock::
# 9 "data/maps/PoketopiaCoastRoad/scripts.pory"
	trainerbattle_single TRAINER_KIM_HOCK, PoketopiaCoastRoad_Text_KimHockIntro, PoketopiaCoastRoad_Text_KimHockDefeat
# 10 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_Text_KimHockPost, MSGBOX_AUTOCLOSE
	return


PoketopiaCoastRoad_EventScript_Shalini::
# 26 "data/maps/PoketopiaCoastRoad/scripts.pory"
	trainerbattle_single TRAINER_SHALINI, PoketopiaCoastRoad_Text_ShaliniIntro, PoketopiaCoastRoad_Text_ShaliniDefeat
# 27 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_Text_ShaliniPost, MSGBOX_AUTOCLOSE
	return


PoketopiaCoastRoad_EventScript_Irfan::
# 43 "data/maps/PoketopiaCoastRoad/scripts.pory"
	trainerbattle_single TRAINER_IRFAN, PoketopiaCoastRoad_Text_IrfanIntro, PoketopiaCoastRoad_Text_IrfanDefeat
# 44 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_Text_IrfanPost, MSGBOX_AUTOCLOSE
	return


PoketopiaCoastRoad_EventScript_MeiQi::
# 60 "data/maps/PoketopiaCoastRoad/scripts.pory"
	trainerbattle_single TRAINER_MEI_QI, PoketopiaCoastRoad_Text_MeiQiIntro, PoketopiaCoastRoad_Text_MeiQiDefeat
# 61 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_Text_MeiQiPost, MSGBOX_AUTOCLOSE
	return


PoketopiaCoastRoad_EventScript_TouristF::
# 77 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_EventScript_TouristF_Text_0, MSGBOX_NPC
	return


PoketopiaCoastRoad_EventScript_TouristM::
# 81 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_EventScript_TouristM_Text_0, MSGBOX_NPC
	return


PoketopiaCoastRoad_EventScript_Walker::
# 85 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_EventScript_Walker_Text_0, MSGBOX_NPC
	return


PoketopiaCoastRoad_EventScript_Lass::
# 89 "data/maps/PoketopiaCoastRoad/scripts.pory"
	msgbox PoketopiaCoastRoad_EventScript_Lass_Text_0, MSGBOX_NPC
	return


PoketopiaCoastRoad_EventScript_Sign_Text_0:
# 5 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "North: Tosa Battle Park\n"
	.string "West: Pokétopia Gate\p"
	.string "East: Corral City$"

PoketopiaCoastRoad_EventScript_TouristF_Text_0:
# 77 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "Is that the Battle Spire? I can see why\n"
	.string "they put it up there. You'd never miss\l"
	.string "it.$"

PoketopiaCoastRoad_EventScript_TouristM_Text_0:
# 81 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "We only came for the beach. Now she\n"
	.string "wants to see the whole park.$"

PoketopiaCoastRoad_EventScript_Walker_Text_0:
# 85 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "I walk the avenue every morning. Down is\n"
	.string "easy. It's the steps back up that keep\l"
	.string "me young.$"

PoketopiaCoastRoad_EventScript_Lass_Text_0:
# 89 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "Corral City's beach is lovely, but this\n"
	.string "end is quieter.$"

PoketopiaCoastRoad_Text_KimHockIntro::
# 13 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "Two weeks' leave, and my Pokémon still\n"
	.string "want to battle every morning!$"

PoketopiaCoastRoad_Text_KimHockDefeat::
# 17 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "So much for a rest.$"

PoketopiaCoastRoad_Text_KimHockPost::
# 21 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "The train's quicker, but you don't get\n"
	.string "this breeze on the train.$"

PoketopiaCoastRoad_Text_ShaliniIntro::
# 30 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "I'm warming up for the Battle Park.\n"
	.string "You'll do nicely.$"

PoketopiaCoastRoad_Text_ShaliniDefeat::
# 34 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "Oh! I'm not as warm as I thought.$"

PoketopiaCoastRoad_Text_ShaliniPost::
# 38 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "The Battle Park has six attractions.\n"
	.string "I've been thrown out of none of them,\l"
	.string "so far.$"

PoketopiaCoastRoad_Text_IrfanIntro::
# 47 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "This is my bit of beach! I marked it with\n"
	.string "a stick!$"

PoketopiaCoastRoad_Text_IrfanDefeat::
# 51 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "The sea took my stick.$"

PoketopiaCoastRoad_Text_IrfanPost::
# 55 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "You can share my bit of beach. It's\n"
	.string "bigger than I need.$"

PoketopiaCoastRoad_Text_MeiQiIntro::
# 64 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "I swam here from Corral City. I'm not\n"
	.string "even tired!$"

PoketopiaCoastRoad_Text_MeiQiDefeat::
# 68 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "All right. Now I'm tired.$"

PoketopiaCoastRoad_Text_MeiQiPost::
# 72 "data/maps/PoketopiaCoastRoad/scripts.pory"
	.string "Marina says the sea tells you when to\n"
	.string "turn back. I never hear it.$"
