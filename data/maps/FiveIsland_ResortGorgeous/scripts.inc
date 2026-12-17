FiveIsland_ResortGorgeous_MapScripts::
	.byte 0


FiveIsland_ResortGorgeous_EventScript_Sign::
# 4 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_EventScript_Gillian::
# 8 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	trainerbattle_single TRAINER_GILLIAN, FiveIsland_ResortGorgeous_Text_GillianIntro, FiveIsland_ResortGorgeous_Text_GillianDefeat
# 9 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Gillian_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_ResortGorgeous_EventScript_Tobin::
# 22 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	trainerbattle_single TRAINER_TOBIN, FiveIsland_ResortGorgeous_Text_TobinIntro, FiveIsland_ResortGorgeous_Text_TobinDefeat
# 23 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Tobin_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_ResortGorgeous_EventScript_Celina::
# 36 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Celina_Text_0, MSGBOX_NPC
	return


FiveIsland_ResortGorgeous_EventScript_Rayna::
# 40 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Rayna_Text_0, MSGBOX_NPC
	return


FiveIsland_ResortGorgeous_EventScript_Destin::
# 44 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	lock
# 45 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	faceplayer
# 46 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_ge FiveIsland_ResortGorgeous_EventScript_Destin_2
# 49 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Destin_Text_1
FiveIsland_ResortGorgeous_EventScript_Destin_1:
# 51 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	release
	end

FiveIsland_ResortGorgeous_EventScript_Destin_2:
# 47 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Destin_Text_0
	goto FiveIsland_ResortGorgeous_EventScript_Destin_1


FiveIsland_ResortGorgeous_EventScript_Sign_Text_0:
# 4 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "RESORT GORGEOUS\n"
	.string "A house for guests.\p"
	.string "“Under new management. Grand Table\n"
	.string "welcomes you to the best view in the\l"
	.string "Sevii Islands.”$"

FiveIsland_ResortGorgeous_EventScript_Gillian_Text_0:
# 9 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "I've stayed here every summer since I\n"
	.string "was six. It used to have a harp in the\l"
	.string "hall.\p"
	.string "I don't play the harp. It's only that I\n"
	.string "liked to know it was there.$"

FiveIsland_ResortGorgeous_EventScript_Tobin_Text_0:
# 23 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "That cave on the next island? My sister\n"
	.string "went in for five minutes, and came out\l"
	.string "on Thursday.\p"
	.string "Now she says you've got to count the\n"
	.string "rocks. She won't say any more. She's\l"
	.string "still cross.$"

FiveIsland_ResortGorgeous_EventScript_Celina_Text_0:
# 36 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "The light's perfect from here. I only\n"
	.string "wish the house would keep still.\p"
	.string "It hums. You can't hear it, but my\n"
	.string "water's got rings in it. Look at the jar!$"

FiveIsland_ResortGorgeous_EventScript_Rayna_Text_0:
# 40 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "My sister paints the house, my other\n"
	.string "sister paints the rocks, and I've got\l"
	.string "the sea. I've run out of blue.$"

FiveIsland_ResortGorgeous_EventScript_Destin_Text_0:
# 47 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Men in white coats went past in a boat,\n"
	.string "ever so early. They had a thing with a\l"
	.string "sheet on it as big as a van!\p"
	.string "Nobody at breakfast believed me.$"

FiveIsland_ResortGorgeous_EventScript_Destin_Text_1:
# 49 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "We're on holiday! Our room's warm even\n"
	.string "at night, and they haven't got a fire on.\l"
	.string "I checked.$"

FiveIsland_ResortGorgeous_Text_GillianIntro::
# 13 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Oh, how nice, somebody new! Breakfast\n"
	.string "isn't until nine. We've plenty of time.$"

FiveIsland_ResortGorgeous_Text_GillianDefeat::
# 17 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Goodness! I feel wide awake.$"

FiveIsland_ResortGorgeous_Text_TobinIntro::
# 27 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "I swam here from the town! I'm hardly\n"
	.string "tired at all. Look!$"

FiveIsland_ResortGorgeous_Text_TobinDefeat::
# 31 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "All right. A bit tired.$"
