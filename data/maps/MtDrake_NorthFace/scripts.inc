MtDrake_NorthFace_MapScripts::
	.byte 0


MtDrake_NorthFace_EventScript_Sign::
# 5 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


MtDrake_NorthFace_EventScript_Npc1::
# 9 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


MtDrake_NorthFace_EventScript_Grigor::
# 13 "data/maps/MtDrake_NorthFace/scripts.pory"
	trainerbattle_single TRAINER_GRIGOR, MtDrake_NorthFace_Text_GrigorIntro, MtDrake_NorthFace_Text_GrigorDefeat
# 14 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_Text_GrigorPost, MSGBOX_AUTOCLOSE
	return


MtDrake_NorthFace_EventScript_Guard::
# 31 "data/maps/MtDrake_NorthFace/scripts.pory"
	msgbox MtDrake_NorthFace_EventScript_Guard_Text_0, MSGBOX_NPC
	return


MtDrake_NorthFace_EventScript_Sign_Text_0:
# 5 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Mt. Drake\n"
	.string "North Face. Drake Base Camp is just\l"
	.string "ahead.$"

MtDrake_NorthFace_EventScript_Npc1_Text_0:
# 9 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Climbers rest at Drake Base Camp before\n"
	.string "trying for the peak. Smart ones, anyway.\l"
	.string "Are you a smart one, Outsider?$"

MtDrake_NorthFace_EventScript_Guard_Text_0:
# 31 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "Cave's shut! Nobody goes in this way\n"
	.string "and nobody comes out.\p"
	.string "There's a lake on the ground floor, if\n"
	.string "you want to get wet. Not that it'll help\l"
	.string "you, {PLAYER}. We've got the ladder.$"

MtDrake_NorthFace_Text_GrigorIntro::
# 17 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "The wind gets up this side and it never\n"
	.string "sits down, Outsider. Neither do I!$"

MtDrake_NorthFace_Text_GrigorDefeat::
# 21 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "I'm sitting.$"

MtDrake_NorthFace_Text_GrigorPost::
# 25 "data/maps/MtDrake_NorthFace/scripts.pory"
	.string "That ridge to the west? Folk used to\n"
	.string "climb over it to the shrine. The\l"
	.string "handholds are still there.$"
