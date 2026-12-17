MtDrake_SouthFace_MapScripts::
	.byte 0


MtDrake_SouthFace_EventScript_Sign::
# 5 "data/maps/MtDrake_SouthFace/scripts.pory"
	msgbox MtDrake_SouthFace_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


MtDrake_SouthFace_EventScript_Npc1::
# 9 "data/maps/MtDrake_SouthFace/scripts.pory"
	msgbox MtDrake_SouthFace_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


MtDrake_SouthFace_EventScript_Yorick::
# 13 "data/maps/MtDrake_SouthFace/scripts.pory"
	trainerbattle_single TRAINER_YORICK, MtDrake_SouthFace_Text_YorickIntro, MtDrake_SouthFace_Text_YorickDefeat
# 14 "data/maps/MtDrake_SouthFace/scripts.pory"
	msgbox MtDrake_SouthFace_Text_YorickPost, MSGBOX_AUTOCLOSE
	return


MtDrake_SouthFace_EventScript_Anton::
# 30 "data/maps/MtDrake_SouthFace/scripts.pory"
	trainerbattle_single TRAINER_ANTON, MtDrake_SouthFace_Text_AntonIntro, MtDrake_SouthFace_Text_AntonDefeat
# 31 "data/maps/MtDrake_SouthFace/scripts.pory"
	msgbox MtDrake_SouthFace_Text_AntonPost, MSGBOX_AUTOCLOSE
	return


MtDrake_SouthFace_EventScript_Sign_Text_0:
# 5 "data/maps/MtDrake_SouthFace/scripts.pory"
	.string "Mt. Drake\n"
	.string "South Face. The trail into the mountain\l"
	.string "starts here.$"

MtDrake_SouthFace_EventScript_Npc1_Text_0:
# 9 "data/maps/MtDrake_SouthFace/scripts.pory"
	.string "Mt. Drake's peaks were carved by beams\n"
	.string "of light from an ancient Pokémon's maw.\p"
	.string "That's what my grandmother said,\n"
	.string "anyway.$"

MtDrake_SouthFace_Text_YorickIntro::
# 17 "data/maps/MtDrake_SouthFace/scripts.pory"
	.string "I dig, Outsider. The mountain keeps\n"
	.string "what it likes and throws the rest at me!$"

MtDrake_SouthFace_Text_YorickDefeat::
# 21 "data/maps/MtDrake_SouthFace/scripts.pory"
	.string "Buried again.$"

MtDrake_SouthFace_Text_YorickPost::
# 25 "data/maps/MtDrake_SouthFace/scripts.pory"
	.string "There's a gully in the middle of this\n"
	.string "face. It's where everything that falls\l"
	.string "ends up.$"

MtDrake_SouthFace_Text_AntonIntro::
# 34 "data/maps/MtDrake_SouthFace/scripts.pory"
	.string "Feel that, Outsider? Hot air going\n"
	.string "straight up. My birds never have to\l"
	.string "land!$"

MtDrake_SouthFace_Text_AntonDefeat::
# 38 "data/maps/MtDrake_SouthFace/scripts.pory"
	.string "They landed.$"

MtDrake_SouthFace_Text_AntonPost::
# 42 "data/maps/MtDrake_SouthFace/scripts.pory"
	.string "Keep to the west stair for the cave.\n"
	.string "East just looks nicer.$"
