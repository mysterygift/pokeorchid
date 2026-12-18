SevenIsland_SevaultCanyon_MapScripts::
# 2 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_LOAD
# 9 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_KEY
	goto_if_ge SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setmetatile 11, 2, 0x09F, TRUE
# 6 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setmetatile 11, 3, 0x0A7, FALSE
	return

SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 11 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 14 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_QUARRY
	goto_if_ne SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_6
	return

SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 12 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setvar VAR_SEVII_SEVEN, SEVII_SEVEN_QUARRY
	goto SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 11 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, 0
	goto_if_eq SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	goto SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

SevenIsland_SevaultCanyon_MapScripts_MAP_SCRIPT_ON_TRANSITION_6:
# 15 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setflag FLAG_TEMP_11
	return


SevenIsland_SevaultCanyon_EventScript_Quarry::
# 22 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	lockall
# 23 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	checktrainerflag TRAINER_BASTIAN
	goto_if 0, SevenIsland_SevaultCanyon_EventScript_Quarry_2
# 42 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_8
# 43 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	closemessage
SevenIsland_SevaultCanyon_EventScript_Quarry_1:
# 45 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	checktrainerflag TRAINER_WHITLOCK
	goto_if 0, SevenIsland_SevaultCanyon_EventScript_Quarry_6
SevenIsland_SevaultCanyon_EventScript_Quarry_5:
# 52 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	applymovement LOCALID_CANYON_WHITLOCK, Common_Movement_FacePlayer
# 53 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	applymovement LOCALID_CANYON_BASTIAN, Common_Movement_FacePlayer
# 54 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	waitmovement 0
# 55 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_11
# 56 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_12
# 57 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_13
# 58 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	closemessage
# 59 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 60 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	playse SE_EXIT
# 61 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	removeobject LOCALID_CANYON_WHITLOCK
# 62 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	removeobject LOCALID_CANYON_BASTIAN
# 63 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	removeobject LOCALID_CANYON_STONE1
# 64 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	removeobject LOCALID_CANYON_STONE2
# 65 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	delay 40
# 66 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 67 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	applymovement LOCALID_CANYON_CRAG, Common_Movement_FacePlayer
# 68 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	waitmovement 0
# 69 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_14
# 70 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	closemessage
# 71 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	playse SE_M_EARTHQUAKE
# 72 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setvar VAR_0x8004, 1
# 73 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setvar VAR_0x8005, 0
# 74 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setvar VAR_0x8006, 12
# 75 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setvar VAR_0x8007, 4
# 76 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	special ShakeCamera
# 77 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	waitstate
# 78 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_15
# 79 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_16
# 80 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	closemessage
# 81 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 82 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	removeobject LOCALID_CANYON_CRAG
# 83 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setflag FLAG_TEMP_11
# 84 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	setvar VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
# 85 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	delay 30
# 86 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 87 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	releaseall
	end

SevenIsland_SevaultCanyon_EventScript_Quarry_2:
# 24 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	applymovement LOCALID_CANYON_WHITLOCK, Common_Movement_FaceLeft
# 25 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	waitmovement 0
# 26 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_0
# 27 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_1
# 28 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_2
# 29 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	closemessage
# 30 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	applymovement LOCALID_CANYON_CRAG, Common_Movement_FacePlayer
# 31 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	waitmovement 0
# 32 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_3
# 33 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	applymovement LOCALID_CANYON_WHITLOCK, Common_Movement_FacePlayer
# 34 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	applymovement LOCALID_CANYON_BASTIAN, Common_Movement_FacePlayer
# 35 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	waitmovement 0
# 36 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_4
# 37 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_5
# 38 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_6
# 39 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	closemessage
# 40 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	trainerbattle_no_intro TRAINER_BASTIAN, SevenIsland_SevaultCanyon_EventScript_Quarry_Text_7
	goto SevenIsland_SevaultCanyon_EventScript_Quarry_1

SevenIsland_SevaultCanyon_EventScript_Quarry_6:
# 46 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	applymovement LOCALID_CANYON_WHITLOCK, Common_Movement_FacePlayer
# 47 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	waitmovement 0
# 48 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Quarry_Text_9
# 49 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	closemessage
# 50 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	trainerbattle_no_intro TRAINER_WHITLOCK, SevenIsland_SevaultCanyon_EventScript_Quarry_Text_10
	goto SevenIsland_SevaultCanyon_EventScript_Quarry_5


SevenIsland_SevaultCanyon_EventScript_CutStone::
# 92 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_CutStone_Text_0, MSGBOX_SIGN
	return


SevenIsland_SevaultCanyon_EventScript_Cyndy::
# 96 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Cyndy_Text_0, MSGBOX_NPC
	return


SevenIsland_SevaultCanyon_EventScript_Evan::
# 100 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
	goto_if_ge SevenIsland_SevaultCanyon_EventScript_Evan_1
# 103 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Evan_Text_1, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_EventScript_Evan_1:
# 101 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Evan_Text_0, MSGBOX_NPC
	return


SevenIsland_SevaultCanyon_EventScript_Jackson::
# 108 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	trainerbattle_single TRAINER_SEVII_JACKSON, SevenIsland_SevaultCanyon_Text_JacksonIntro, SevenIsland_SevaultCanyon_Text_JacksonDefeat
# 109 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Text_JacksonPost, MSGBOX_AUTOCLOSE
	return


SevenIsland_SevaultCanyon_EventScript_Katelyn::
# 125 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_ge SevenIsland_SevaultCanyon_EventScript_Katelyn_1
# 128 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Katelyn_Text_1, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_EventScript_Katelyn_1:
# 126 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Katelyn_Text_0, MSGBOX_NPC
	return


SevenIsland_SevaultCanyon_EventScript_Leroy::
# 133 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	trainerbattle_single TRAINER_SEVII_LEROY, SevenIsland_SevaultCanyon_Text_LeroyIntro, SevenIsland_SevaultCanyon_Text_LeroyDefeat
# 134 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Text_LeroyPost, MSGBOX_AUTOCLOSE
	return


SevenIsland_SevaultCanyon_EventScript_Michelle::
# 150 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	trainerbattle_single TRAINER_SEVII_MICHELLE, SevenIsland_SevaultCanyon_Text_MichelleIntro, SevenIsland_SevaultCanyon_Text_MichelleDefeat
# 151 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_Text_MichellePost, MSGBOX_AUTOCLOSE
	return


SevenIsland_SevaultCanyon_EventScript_Lex::
# 167 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_QUARRY
	goto_if_eq SevenIsland_SevaultCanyon_EventScript_Lex_1
# 169 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
	goto_if_ge SevenIsland_SevaultCanyon_EventScript_Lex_2
# 172 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Lex_Text_2, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_EventScript_Lex_1:
# 168 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Lex_Text_0, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_EventScript_Lex_2:
# 170 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Lex_Text_1, MSGBOX_NPC
	return


SevenIsland_SevaultCanyon_EventScript_Nya::
# 177 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_QUARRY
	goto_if_eq SevenIsland_SevaultCanyon_EventScript_Nya_1
# 179 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
	goto_if_ge SevenIsland_SevaultCanyon_EventScript_Nya_2
# 182 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Nya_Text_2, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_EventScript_Nya_1:
# 178 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Nya_Text_0, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_EventScript_Nya_2:
# 180 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_Nya_Text_1, MSGBOX_NPC
	return


SevenIsland_SevaultCanyon_EventScript_BlackBelt::
# 187 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_ge SevenIsland_SevaultCanyon_EventScript_BlackBelt_1
# 190 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_BlackBelt_Text_1, MSGBOX_NPC
	return

SevenIsland_SevaultCanyon_EventScript_BlackBelt_1:
# 188 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_BlackBelt_Text_0, MSGBOX_NPC
	return


SevenIsland_SevaultCanyon_EventScript_RouteSign::
# 195 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	msgbox SevenIsland_SevaultCanyon_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


SevenIsland_SevaultCanyon_EventScript_Quarry_Text_0:
# 26 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "We've been more than patient. It's one\n"
	.string "cliff! Tycoon Lee wants a lobby that\l"
	.string "people will remember, and he'll pay this\l"
	.string "island more than the whole canyon's\l"
	.string "worth.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_1:
# 27 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "I don't mind waiting. I've nowhere else\n"
	.string "to be, and the rock's got even less on.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_2:
# 28 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Crag's been stood there since Tuesday,\n"
	.string "boss. I can't cut round a person. I've\l"
	.string "measured.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_3:
# 32 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Hello. You'll have come for the Gym.\n"
	.string "Sorry about the walk.\p"
	.string "If I step away, the Excadrill start\n"
	.string "digging. So I haven't stepped away.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_4:
# 36 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "A Trainer? Good. Then let's settle this\n"
	.string "the way you people settle things, and I\l"
	.string "can still catch the four o'clock ferry.\p"
	.string "Beat the two of us, and we'll pack up. If\n"
	.string "you can't, Crag steps aside. Agreed?$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_5:
# 37 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Suits me. The rock's in no hurry. Would\n"
	.string "you mind?$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_6:
# 38 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "I'm first, then. Nothing personal. I only\n"
	.string "tell the Excadrill where to dig!$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_7:
# 40 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Well, that's me out of puff.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_8:
# 42 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Back again? I've still got one battle in\n"
	.string "me, and one ferry to catch.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_9:
# 48 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Fine. Once more, and from somebody\n"
	.string "who's read the contract.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_10:
# 50 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "There was nothing about this in the\n"
	.string "contract!$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_11:
# 55 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "So I'm to tell Tycoon Lee that it isn't\n"
	.string "for sale. I don't believe I've ever had\l"
	.string "to say that to him. I'm not sure he\l"
	.string "knows the words.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_12:
# 56 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Tell him it was here before money was.\n"
	.string "He might like that. It's a good line for a\l"
	.string "lobby.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_13:
# 57 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "To be honest, I'm glad. It's a lovely\n"
	.string "cliff. My dad cut stone, and he'd have\l"
	.string "stood there too.\p"
	.string "Sorry for the noise, Crag. I'll clear up\n"
	.string "on the way out.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_14:
# 69 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Well. Thank you. I'm Crag. I'd shake your\n"
	.string "hand, but mine's gone to sleep. The rest\l"
	.string "of me isn't far behind.\p"
	.string "Tell me something before we go. Put your\n"
	.string "palm on the rock there. Flat. Now wait.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_15:
# 78 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "The cliff is humming. It's so low that\n"
	.string "{PLAYER} can feel it more than hear\l"
	.string "it.$"

SevenIsland_SevaultCanyon_EventScript_Quarry_Text_16:
# 79 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "You've got it too, then. I hoped it was\n"
	.string "only my knees.\p"
	.string "Stone settles and it creaks, and that's\n"
	.string "just weather. This isn't weather. It\l"
	.string "started the week Grand Table put their\l"
	.string "counting box in my Gym.\p"
	.string "I'll think about it on the way home. Give\n"
	.string "me time to get there. The Gym will be\l"
	.string "open when you are.$"

SevenIsland_SevaultCanyon_EventScript_CutStone_Text_0:
# 92 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "It's a lump of the cliff, freshly cut.\n"
	.string "Somebody has chalked a number on it.$"

SevenIsland_SevaultCanyon_EventScript_Cyndy_Text_0:
# 96 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "The hot springs here are the best for\n"
	.string "sore muscles.$"

SevenIsland_SevaultCanyon_EventScript_Evan_Text_0:
# 101 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Crag taught me to look at rock. You\n"
	.string "start at the bottom, because the\l"
	.string "bottom was there first.$"

SevenIsland_SevaultCanyon_EventScript_Evan_Text_1:
# 103 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "It's lovely to meet a traveller from\n"
	.string "Tosa.$"

SevenIsland_SevaultCanyon_EventScript_Katelyn_Text_0:
# 126 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "We're walking down to see the seven\n"
	.string "chambers. We'd have gone by boat, but\l"
	.string "then you miss the canyon!$"

SevenIsland_SevaultCanyon_EventScript_Katelyn_Text_1:
# 128 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Hiking all day is tiring, but the views\n"
	.string "make it worth it.$"

SevenIsland_SevaultCanyon_EventScript_Lex_Text_0:
# 168 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Did you see them, up on the ledge?\n"
	.string "They've brought Excadrill to cut the\l"
	.string "cliff up with.\p"
	.string "Crag hasn't said a word against them.\n"
	.string "Crag's just standing there. It's the\l"
	.string "politest fight I've ever seen.$"

SevenIsland_SevaultCanyon_EventScript_Lex_Text_1:
# 170 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "The Excadrill went home on the ferry.\n"
	.string "They had to have their own tickets!$"

SevenIsland_SevaultCanyon_EventScript_Lex_Text_2:
# 172 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Each island has its own character. Have\n"
	.string "you visited them all?$"

SevenIsland_SevaultCanyon_EventScript_Nya_Text_0:
# 178 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "They told us they'd only take the one\n"
	.string "cliff. I've heard that about biscuits.$"

SevenIsland_SevaultCanyon_EventScript_Nya_Text_1:
# 180 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "You can hear the wind in the canyon\n"
	.string "again. I'd missed it.$"

SevenIsland_SevaultCanyon_EventScript_Nya_Text_2:
# 182 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "A ferry hops between the islands from\n"
	.string "every harbour.$"

SevenIsland_SevaultCanyon_EventScript_BlackBelt_Text_0:
# 188 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "The ruins are south of here, and they're\n"
	.string "open! I ran there and back. Twice!$"

SevenIsland_SevaultCanyon_EventScript_BlackBelt_Text_1:
# 190 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "The ruins are south of here, past the\n"
	.string "canyon.$"

SevenIsland_SevaultCanyon_EventScript_RouteSign_Text_0:
# 195 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "SEVAULT CANYON\n"
	.string "Falling rocks. Climb with care.$"

SevenIsland_SevaultCanyon_Text_JacksonIntro::
# 112 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Only the strong make it through Sevault\n"
	.string "Canyon!$"

SevenIsland_SevaultCanyon_Text_JacksonDefeat::
# 116 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "You're strong, all right.$"

SevenIsland_SevaultCanyon_Text_JacksonPost::
# 120 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "I packed so many snacks for this trip!$"

SevenIsland_SevaultCanyon_Text_LeroyIntro::
# 137 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "I came all the way here to train. Face\n"
	.string "me!$"

SevenIsland_SevaultCanyon_Text_LeroyDefeat::
# 141 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "My training isn't over.$"

SevenIsland_SevaultCanyon_Text_LeroyPost::
# 145 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "The sunsets out here are something\n"
	.string "special.$"

SevenIsland_SevaultCanyon_Text_MichelleIntro::
# 154 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "Only elite Trainers come this far.\n"
	.string "Battle!$"

SevenIsland_SevaultCanyon_Text_MichelleDefeat::
# 158 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "You're elite too.$"

SevenIsland_SevaultCanyon_Text_MichellePost::
# 162 "data/maps/SevenIsland_SevaultCanyon/scripts.pory"
	.string "A ferry hops between the islands from\n"
	.string "every harbour.$"
