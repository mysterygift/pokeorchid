FiveIsland_ResortGorgeous_MapScripts::
# 2 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_ResortGorgeous_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FiveIsland_ResortGorgeous_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, FiveIsland_ResortGorgeous_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

FiveIsland_ResortGorgeous_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	setflag FLAG_TEMP_11
	return


FiveIsland_ResortGorgeous_EventScript_Sign::
# 11 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_EventScript_Gillian::
# 15 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	trainerbattle_single TRAINER_GILLIAN, FiveIsland_ResortGorgeous_Text_GillianIntro, FiveIsland_ResortGorgeous_Text_GillianDefeat
# 16 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Gillian_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_ResortGorgeous_EventScript_Tobin::
# 29 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	trainerbattle_single TRAINER_TOBIN, FiveIsland_ResortGorgeous_Text_TobinIntro, FiveIsland_ResortGorgeous_Text_TobinDefeat
# 30 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Tobin_Text_0, MSGBOX_AUTOCLOSE
	end


FiveIsland_ResortGorgeous_EventScript_Celina::
# 43 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Celina_Text_0, MSGBOX_NPC
	return


FiveIsland_ResortGorgeous_EventScript_Rayna::
# 47 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Rayna_Text_0, MSGBOX_NPC
	return


FiveIsland_ResortGorgeous_EventScript_Destin::
# 51 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	lock
# 52 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	faceplayer
# 53 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_ge FiveIsland_ResortGorgeous_EventScript_Destin_2
# 56 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Destin_Text_1
FiveIsland_ResortGorgeous_EventScript_Destin_1:
# 58 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	release
	end

FiveIsland_ResortGorgeous_EventScript_Destin_2:
# 54 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Destin_Text_0
	goto FiveIsland_ResortGorgeous_EventScript_Destin_1


FiveIsland_ResortGorgeous_EventScript_Marina::
# 64 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	lock
# 65 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	faceplayer
# 66 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	goto_if_set FLAG_SEVII_GOT_WHIRLPOOL, FiveIsland_ResortGorgeous_EventScript_Marina_2
# 71 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Marina_Text_1
# 72 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	giveitem ITEM_HM05
# 73 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	setflag FLAG_SEVII_GOT_WHIRLPOOL
# 74 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Marina_Text_2
# 75 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	release
	end

FiveIsland_ResortGorgeous_EventScript_Marina_2:
# 67 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_EventScript_Marina_Text_0
# 68 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	release
	end


FiveIsland_ResortGorgeous_EventScript_Sign_Text_0:
# 11 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "RESORT GORGEOUS\n"
	.string "A house for guests.\p"
	.string "“Under new management. Grand Table\n"
	.string "welcomes you to the best view in the\l"
	.string "Sevii Islands.”$"

FiveIsland_ResortGorgeous_EventScript_Gillian_Text_0:
# 16 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "I've stayed here every summer since I\n"
	.string "was six. It used to have a harp in the\l"
	.string "hall.\p"
	.string "I don't play the harp. It's only that I\n"
	.string "liked to know it was there.$"

FiveIsland_ResortGorgeous_EventScript_Tobin_Text_0:
# 30 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "That cave on the next island? My sister\n"
	.string "went in for five minutes, and came out\l"
	.string "on Thursday.\p"
	.string "Now she says you've got to count the\n"
	.string "rocks. She won't say any more. She's\l"
	.string "still cross.$"

FiveIsland_ResortGorgeous_EventScript_Celina_Text_0:
# 43 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "The light's perfect from here. I only\n"
	.string "wish the house would keep still.\p"
	.string "It hums. You can't hear it, but my\n"
	.string "water's got rings in it. Look at the jar!$"

FiveIsland_ResortGorgeous_EventScript_Rayna_Text_0:
# 47 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "My sister paints the house, my other\n"
	.string "sister paints the rocks, and I've got\l"
	.string "the sea. I've run out of blue.$"

FiveIsland_ResortGorgeous_EventScript_Destin_Text_0:
# 54 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Men in white coats went past in a boat,\n"
	.string "ever so early. They had a thing with a\l"
	.string "sheet on it as big as a van!\p"
	.string "Nobody at breakfast believed me.$"

FiveIsland_ResortGorgeous_EventScript_Destin_Text_1:
# 56 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "We're on holiday! Our room's warm even\n"
	.string "at night, and they haven't got a fire on.\l"
	.string "I checked.$"

FiveIsland_ResortGorgeous_EventScript_Marina_Text_0:
# 67 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Marina: The whirlpools up past Seven\n"
	.string "Island turn the other way at night. I\l"
	.string "timed them. It's my holiday, I can do\l"
	.string "what I like.$"

FiveIsland_ResortGorgeous_EventScript_Marina_Text_1:
# 71 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Marina: {PLAYER}! Of all the beaches.\n"
	.string "I came here for a week of doing nothing,\l"
	.string "and I've been diving every morning.\p"
	.string "There's a ring of whirlpools out in the\n"
	.string "strait, north of the way between Six\l"
	.string "and Seven Island, round an island\l"
	.string "nobody can reach. The fishermen say\l"
	.string "something big comes and goes there now.\p"
	.string "You'll want this. It calms a whirlpool\n"
	.string "long enough to slip through.$"

FiveIsland_ResortGorgeous_EventScript_Marina_Text_2:
# 74 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Marina: Teach it to a Water type and\n"
	.string "face the whirlpool. It calms as long as\l"
	.string "you're on that stretch of sea, then it\l"
	.string "starts up again.\p"
	.string "The sea always gives back what you put\n"
	.string "into it. Go and see what it gives you.$"

FiveIsland_ResortGorgeous_Text_GillianIntro::
# 20 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Oh, how nice, somebody new! Breakfast\n"
	.string "isn't until nine. We've plenty of time.$"

FiveIsland_ResortGorgeous_Text_GillianDefeat::
# 24 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "Goodness! I feel wide awake.$"

FiveIsland_ResortGorgeous_Text_TobinIntro::
# 34 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "I swam here from the town! I'm hardly\n"
	.string "tired at all. Look!$"

FiveIsland_ResortGorgeous_Text_TobinDefeat::
# 38 "data/maps/FiveIsland_ResortGorgeous/scripts.pory"
	.string "All right. A bit tired.$"
