DampPath_MapScripts::
# 2 "data/maps/DampPath/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DampPath_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

DampPath_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/DampPath/scripts.pory"
	call PalmQuests_EventScript_PlaceStunfisk
# 4 "data/maps/DampPath/scripts.pory"
	call DampPath_EventScript_PlaceGang
	return


DampPath_EventScript_Route1::
# 11 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Route1_Text_0, MSGBOX_NPC
	return


DampPath_EventScript_PlaceGang::
# 19 "data/maps/DampPath/scripts.pory"
	compare VAR_RAILWAY_TUNNELS_STATE, 3
	goto_if_lt DampPath_EventScript_PlaceGang_2
# 23 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_PlaceGang_5
# 26 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_KUMAR_DAMP_PATH
	goto_if 0, DampPath_EventScript_PlaceGang_8
DampPath_EventScript_PlaceGang_7:
# 29 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_HAFIZ_DAMP_PATH
	goto_if 0, DampPath_EventScript_PlaceGang_11
DampPath_EventScript_PlaceGang_10:
	return

DampPath_EventScript_PlaceGang_2:
# 20 "data/maps/DampPath/scripts.pory"
	setflag FLAG_TEMP_2
	return

DampPath_EventScript_PlaceGang_5:
	return

DampPath_EventScript_PlaceGang_8:
# 27 "data/maps/DampPath/scripts.pory"
	setvar VAR_TEMP_A, 1
	goto DampPath_EventScript_PlaceGang_7

DampPath_EventScript_PlaceGang_11:
# 30 "data/maps/DampPath/scripts.pory"
	setvar VAR_TEMP_B, 1
	goto DampPath_EventScript_PlaceGang_10


DampPath_EventScript_TollWest::
# 36 "data/maps/DampPath/scripts.pory"
	lockall
# 37 "data/maps/DampPath/scripts.pory"
	setvar VAR_TEMP_A, 0
# 38 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_KUMAR_DAMP_PATH
	goto_if 0, DampPath_EventScript_TollWest_2
DampPath_EventScript_TollWest_1:
# 45 "data/maps/DampPath/scripts.pory"
	closemessage
# 46 "data/maps/DampPath/scripts.pory"
	releaseall
	end

DampPath_EventScript_TollWest_2:
# 39 "data/maps/DampPath/scripts.pory"
	call DampPath_EventScript_AskToll
# 40 "data/maps/DampPath/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq DampPath_EventScript_TollWest_4
	goto DampPath_EventScript_TollWest_1

DampPath_EventScript_TollWest_4:
# 41 "data/maps/DampPath/scripts.pory"
	trainerbattle_no_intro TRAINER_KUMAR_DAMP_PATH, DampPath_Text_KumarDefeat
# 42 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_TollWest_Text_0
	goto DampPath_EventScript_TollWest_1


DampPath_EventScript_TollEast::
# 51 "data/maps/DampPath/scripts.pory"
	lockall
# 52 "data/maps/DampPath/scripts.pory"
	setvar VAR_TEMP_B, 0
# 53 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_HAFIZ_DAMP_PATH
	goto_if 0, DampPath_EventScript_TollEast_2
DampPath_EventScript_TollEast_1:
# 60 "data/maps/DampPath/scripts.pory"
	closemessage
# 61 "data/maps/DampPath/scripts.pory"
	releaseall
	end

DampPath_EventScript_TollEast_2:
# 54 "data/maps/DampPath/scripts.pory"
	call DampPath_EventScript_AskToll
# 55 "data/maps/DampPath/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq DampPath_EventScript_TollEast_4
	goto DampPath_EventScript_TollEast_1

DampPath_EventScript_TollEast_4:
# 56 "data/maps/DampPath/scripts.pory"
	trainerbattle_no_intro TRAINER_HAFIZ_DAMP_PATH, DampPath_Text_HafizDefeat
# 57 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_TollWest_Text_0
	goto DampPath_EventScript_TollEast_1


DampPath_EventScript_AskToll:
# 67 "data/maps/DampPath/scripts.pory"
	playse SE_PIN
# 68 "data/maps/DampPath/scripts.pory"
	showmoneybox 0, 0
# 69 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_AskToll_Text_0, MSGBOX_YESNO
# 70 "data/maps/DampPath/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq DampPath_EventScript_AskToll_2
# 86 "data/maps/DampPath/scripts.pory"
	hidemoneybox
# 87 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_AskToll_Text_3
# 88 "data/maps/DampPath/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

DampPath_EventScript_AskToll_2:
# 71 "data/maps/DampPath/scripts.pory"
	checkmoney 200
# 72 "data/maps/DampPath/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq DampPath_EventScript_AskToll_5
# 81 "data/maps/DampPath/scripts.pory"
	hidemoneybox
# 82 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_AskToll_Text_2
# 83 "data/maps/DampPath/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

DampPath_EventScript_AskToll_5:
# 73 "data/maps/DampPath/scripts.pory"
	removemoney 200
# 74 "data/maps/DampPath/scripts.pory"
	updatemoneybox
# 75 "data/maps/DampPath/scripts.pory"
	playse SE_SHOP
# 76 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_AskToll_Text_1
# 77 "data/maps/DampPath/scripts.pory"
	hidemoneybox
# 78 "data/maps/DampPath/scripts.pory"
	setvar VAR_RESULT, TRUE
	return


DampPath_EventScript_ZulBeaten::
# 93 "data/maps/DampPath/scripts.pory"
	settrainerflag TRAINER_KUMAR_DAMP_PATH
# 94 "data/maps/DampPath/scripts.pory"
	settrainerflag TRAINER_JAMAL_DAMP_PATH
# 95 "data/maps/DampPath/scripts.pory"
	settrainerflag TRAINER_DESMOND_DAMP_PATH
# 96 "data/maps/DampPath/scripts.pory"
	settrainerflag TRAINER_BIG_TAN_DAMP_PATH
# 97 "data/maps/DampPath/scripts.pory"
	settrainerflag TRAINER_MARCUS_DAMP_PATH
# 98 "data/maps/DampPath/scripts.pory"
	settrainerflag TRAINER_RICKY_DAMP_PATH
# 99 "data/maps/DampPath/scripts.pory"
	settrainerflag TRAINER_HAFIZ_DAMP_PATH
# 100 "data/maps/DampPath/scripts.pory"
	setvar VAR_TEMP_A, 0
# 101 "data/maps/DampPath/scripts.pory"
	setvar VAR_TEMP_B, 0
# 102 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_ZulBeaten_Text_0
# 103 "data/maps/DampPath/scripts.pory"
	closemessage
# 104 "data/maps/DampPath/scripts.pory"
	release
	end


DampPath_EventScript_Auntie::
# 113 "data/maps/DampPath/scripts.pory"
	lock
# 114 "data/maps/DampPath/scripts.pory"
	faceplayer
# 115 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 0, DampPath_EventScript_Auntie_2
# 117 "data/maps/DampPath/scripts.pory"
	goto_if_unset FLAG_DAMP_PATH_AUNTIE_THANKS, DampPath_EventScript_Auntie_3
# 126 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Auntie_Text_3, MSGBOX_NPC
DampPath_EventScript_Auntie_1:
# 128 "data/maps/DampPath/scripts.pory"
	release
	end

DampPath_EventScript_Auntie_2:
# 116 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Auntie_Text_0, MSGBOX_NPC
	goto DampPath_EventScript_Auntie_1

DampPath_EventScript_Auntie_3:
# 118 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Auntie_Text_1
# 119 "data/maps/DampPath/scripts.pory"
	giveitem ITEM_LAVA_COOKIE, 3
# 120 "data/maps/DampPath/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq DampPath_EventScript_Auntie_7
# 123 "data/maps/DampPath/scripts.pory"
	setflag FLAG_DAMP_PATH_AUNTIE_THANKS
	goto DampPath_EventScript_Auntie_1

DampPath_EventScript_Auntie_7:
# 121 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Auntie_Text_2
	goto DampPath_EventScript_Auntie_1


DampPath_EventScript_Hawker::
# 133 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Hawker_2
# 136 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Hawker_Text_1, MSGBOX_NPC
DampPath_EventScript_Hawker_1:
	end

DampPath_EventScript_Hawker_2:
# 134 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Hawker_Text_0, MSGBOX_NPC
	goto DampPath_EventScript_Hawker_1


DampPath_EventScript_Nabil::
# 142 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Nabil_2
# 145 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Nabil_Text_1, MSGBOX_NPC
DampPath_EventScript_Nabil_1:
	end

DampPath_EventScript_Nabil_2:
# 143 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Nabil_Text_0, MSGBOX_NPC
	goto DampPath_EventScript_Nabil_1


DampPath_EventScript_Fatty::
# 151 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Fatty_2
# 154 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Fatty_Text_1, MSGBOX_NPC
DampPath_EventScript_Fatty_1:
	end

DampPath_EventScript_Fatty_2:
# 152 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Fatty_Text_0, MSGBOX_NPC
	goto DampPath_EventScript_Fatty_1


DampPath_EventScript_Kumar::
# 160 "data/maps/DampPath/scripts.pory"
	trainerbattle_single TRAINER_KUMAR_DAMP_PATH, DampPath_Text_KumarIntro, DampPath_Text_KumarDefeat
# 161 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Kumar_2
# 165 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Kumar_Text_1, MSGBOX_AUTOCLOSE
	end

DampPath_EventScript_Kumar_2:
# 162 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Kumar_Text_0, MSGBOX_AUTOCLOSE
	end


DampPath_EventScript_Jamal::
# 178 "data/maps/DampPath/scripts.pory"
	trainerbattle_single TRAINER_JAMAL_DAMP_PATH, DampPath_Text_JamalIntro, DampPath_Text_JamalDefeat
# 179 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Jamal_2
# 183 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Jamal_Text_1, MSGBOX_AUTOCLOSE
	end

DampPath_EventScript_Jamal_2:
# 180 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Jamal_Text_0, MSGBOX_AUTOCLOSE
	end


DampPath_EventScript_Desmond::
# 196 "data/maps/DampPath/scripts.pory"
	trainerbattle_single TRAINER_DESMOND_DAMP_PATH, DampPath_Text_DesmondIntro, DampPath_Text_DesmondDefeat
# 197 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Desmond_2
# 201 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Desmond_Text_1, MSGBOX_AUTOCLOSE
	end

DampPath_EventScript_Desmond_2:
# 198 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Desmond_Text_0, MSGBOX_AUTOCLOSE
	end


DampPath_EventScript_BigTan::
# 214 "data/maps/DampPath/scripts.pory"
	trainerbattle_single TRAINER_BIG_TAN_DAMP_PATH, DampPath_Text_BigTanIntro, DampPath_Text_BigTanDefeat
# 215 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_BigTan_2
# 219 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_BigTan_Text_1, MSGBOX_AUTOCLOSE
	end

DampPath_EventScript_BigTan_2:
# 216 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_BigTan_Text_0, MSGBOX_AUTOCLOSE
	end


DampPath_EventScript_Marcus::
# 232 "data/maps/DampPath/scripts.pory"
	trainerbattle_single TRAINER_MARCUS_DAMP_PATH, DampPath_Text_MarcusIntro, DampPath_Text_MarcusDefeat
# 233 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Marcus_2
# 237 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Marcus_Text_1, MSGBOX_AUTOCLOSE
	end

DampPath_EventScript_Marcus_2:
# 234 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Marcus_Text_0, MSGBOX_AUTOCLOSE
	end


DampPath_EventScript_Ricky::
# 250 "data/maps/DampPath/scripts.pory"
	trainerbattle_single TRAINER_RICKY_DAMP_PATH, DampPath_Text_RickyIntro, DampPath_Text_RickyDefeat
# 251 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Ricky_2
# 255 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Ricky_Text_1, MSGBOX_AUTOCLOSE
	end

DampPath_EventScript_Ricky_2:
# 252 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Ricky_Text_0, MSGBOX_AUTOCLOSE
	end


DampPath_EventScript_Hafiz::
# 268 "data/maps/DampPath/scripts.pory"
	trainerbattle_single TRAINER_HAFIZ_DAMP_PATH, DampPath_Text_HafizIntro, DampPath_Text_HafizDefeat
# 269 "data/maps/DampPath/scripts.pory"
	checktrainerflag TRAINER_ZUL_DAMP_PATH
	goto_if 1, DampPath_EventScript_Hafiz_2
# 273 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Hafiz_Text_1, MSGBOX_AUTOCLOSE
	end

DampPath_EventScript_Hafiz_2:
# 270 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_EventScript_Hafiz_Text_0, MSGBOX_AUTOCLOSE
	end


DampPath_EventScript_Zul::
# 286 "data/maps/DampPath/scripts.pory"
	trainerbattle_single TRAINER_ZUL_DAMP_PATH, DampPath_Text_ZulIntro, DampPath_Text_ZulDefeat, DampPath_EventScript_ZulBeaten
# 287 "data/maps/DampPath/scripts.pory"
	msgbox DampPath_Text_ZulStraight, MSGBOX_AUTOCLOSE
	end


DampPath_EventScript_Route1_Text_0:
# 11 "data/maps/DampPath/scripts.pory"
	.string "Oi, this is our path! Pay the toll or turn\n"
	.string "back!\p"
	.string "…Just kidding. The Zubat are the real\n"
	.string "problem down here.$"

DampPath_EventScript_TollWest_Text_0:
# 42 "data/maps/DampPath/scripts.pory"
	.string "Go on, then. Go through. Don't tell Zul.$"

DampPath_EventScript_AskToll_Text_0:
# 69 "data/maps/DampPath/scripts.pory"
	.string "Oi! This is Drainpipes' ground. It's ¥200\n"
	.string "to walk on it.\p"
	.string "Are you paying?$"

DampPath_EventScript_AskToll_Text_1:
# 76 "data/maps/DampPath/scripts.pory"
	.string "Pleasure doing business. See you on the\n"
	.string "way back!$"

DampPath_EventScript_AskToll_Text_2:
# 82 "data/maps/DampPath/scripts.pory"
	.string "That's not two hundred! Are you having\n"
	.string "me on?$"

DampPath_EventScript_AskToll_Text_3:
# 87 "data/maps/DampPath/scripts.pory"
	.string "Then we'll take it out of your Pokémon!$"

DampPath_EventScript_ZulBeaten_Text_0:
# 102 "data/maps/DampPath/scripts.pory"
	.string "ZUL: The boss used to say nobody gives\n"
	.string "people like us a job. We never asked. We\l"
	.string "just believed him.\p"
	.string "There's a lady down there with no\n"
	.string "shopping, and a man with no takings. I\l"
	.string "did that.\p"
	.string "Right. Everybody! It all goes back,\n"
	.string "tonight. And no more tolls!$"

DampPath_EventScript_Auntie_Text_0:
# 116 "data/maps/DampPath/scripts.pory"
	.string "I only went to Telok Town for fish.\n"
	.string "They've had my purse, and they've had\l"
	.string "the fish.\p"
	.string "The one in charge is up the steps. He\n"
	.string "looks hungrier than I am.$"

DampPath_EventScript_Auntie_Text_1:
# 118 "data/maps/DampPath/scripts.pory"
	.string "That big lad brought my purse back\n"
	.string "himself! He'd ironed the notes.\p"
	.string "I've been baking. Take some of these,\n"
	.string "and don't argue.$"

DampPath_EventScript_Auntie_Text_2:
# 121 "data/maps/DampPath/scripts.pory"
	.string "Your Bag's full! Come back for them.$"

DampPath_EventScript_Auntie_Text_3:
# 126 "data/maps/DampPath/scripts.pory"
	.string "They carry my bags through now, both\n"
	.string "ways. I still count the fish.$"

DampPath_EventScript_Hawker_Text_0:
# 134 "data/maps/DampPath/scripts.pory"
	.string "I got every coin back, and an apology.\n"
	.string "One of them's asked me how you make a\l"
	.string "good laksa.$"

DampPath_EventScript_Hawker_Text_1:
# 136 "data/maps/DampPath/scripts.pory"
	.string "I push my cart to Wavebreak Town every\n"
	.string "day. It's two hundred there, and two\l"
	.string "hundred back! I'm selling noodles to pay\l"
	.string "for selling noodles.$"

DampPath_EventScript_Nabil_Text_0:
# 143 "data/maps/DampPath/scripts.pory"
	.string "I've been told to make the sign after\n"
	.string "all. It's going to say, Mind Your Head.$"

DampPath_EventScript_Nabil_Text_1:
# 145 "data/maps/DampPath/scripts.pory"
	.string "I don't battle. I do the hair.$"

DampPath_EventScript_Fatty_Text_0:
# 152 "data/maps/DampPath/scripts.pory"
	.string "That's the store up there. We're giving\n"
	.string "it all back, but nobody's come for the\l"
	.string "shiny things. Help yourself.$"

DampPath_EventScript_Fatty_Text_1:
# 154 "data/maps/DampPath/scripts.pory"
	.string "I'm guarding the store. What store?\n"
	.string "There's no store. Don't look up those\l"
	.string "steps.$"

DampPath_EventScript_Kumar_Text_0:
# 162 "data/maps/DampPath/scripts.pory"
	.string "No toll. Not any more. Mind the step, it's\n"
	.string "slippery.$"

DampPath_EventScript_Kumar_Text_1:
# 165 "data/maps/DampPath/scripts.pory"
	.string "The boss took my fuel money as well. Do\n"
	.string "you know how far I've had to push this\l"
	.string "bike?$"

DampPath_EventScript_Jamal_Text_0:
# 180 "data/maps/DampPath/scripts.pory"
	.string "Zul says we're going straight. I'd only\n"
	.string "just learnt to go crooked!$"

DampPath_EventScript_Jamal_Text_1:
# 183 "data/maps/DampPath/scripts.pory"
	.string "I joined up last week. Nobody told me\n"
	.string "it'd be this wet.$"

DampPath_EventScript_Desmond_Text_0:
# 198 "data/maps/DampPath/scripts.pory"
	.string "I'm carrying shopping through for\n"
	.string "people now. Grimer isn't allowed to help.$"

DampPath_EventScript_Desmond_Text_1:
# 201 "data/maps/DampPath/scripts.pory"
	.string "Grimer's having a lovely time. I'm the\n"
	.string "only one who minds.$"

DampPath_EventScript_BigTan_Text_0:
# 216 "data/maps/DampPath/scripts.pory"
	.string "They want me to clear the rocks out, so\n"
	.string "people can get a pram through. Me! I\l"
	.string "said yes.$"

DampPath_EventScript_BigTan_Text_1:
# 219 "data/maps/DampPath/scripts.pory"
	.string "I've got the biggest bike on the whole\n"
	.string "coast, and I can't get it up those\l"
	.string "steps.$"

DampPath_EventScript_Marcus_Text_0:
# 234 "data/maps/DampPath/scripts.pory"
	.string "If the boss comes back, he can pay the\n"
	.string "toll. Just him.$"

DampPath_EventScript_Marcus_Text_1:
# 237 "data/maps/DampPath/scripts.pory"
	.string "The boss rode off from the tunnels with\n"
	.string "all the money. He waved, too.$"

DampPath_EventScript_Ricky_Text_0:
# 252 "data/maps/DampPath/scripts.pory"
	.string "I'm playing in Wavebreak Town on\n"
	.string "Saturday. I've been told to keep it\l"
	.string "down.$"

DampPath_EventScript_Ricky_Text_1:
# 255 "data/maps/DampPath/scripts.pory"
	.string "I write songs about being let down. The\n"
	.string "boss gave me an album's worth.$"

DampPath_EventScript_Hafiz_Text_0:
# 270 "data/maps/DampPath/scripts.pory"
	.string "I'm respraying the bike. White, so it\n"
	.string "looks honest.$"

DampPath_EventScript_Hafiz_Text_1:
# 273 "data/maps/DampPath/scripts.pory"
	.string "The damp's got into my paint. I'll never\n"
	.string "get it out.$"

DampPath_Text_ZulStraight::
# 108 "data/maps/DampPath/scripts.pory"
	.string "ZUL: Tosa Rail need people who know the\n"
	.string "tunnels. I went and asked. They said\l"
	.string "they'd think about it, which isn't no.\p"
	.string "The boss once got paid to tip a crate\n"
	.string "out in the mud here, and not ask what\l"
	.string "was in it. If anybody asks you about\l"
	.string "that, tell them it wasn't us. It was him.$"

DampPath_Text_KumarIntro::
# 169 "data/maps/DampPath/scripts.pory"
	.string "No tresspassers! That's what it says on\n"
	.string "the sign I haven't made yet!$"

DampPath_Text_KumarDefeat::
# 173 "data/maps/DampPath/scripts.pory"
	.string "I've stalled again!$"

DampPath_Text_JamalIntro::
# 187 "data/maps/DampPath/scripts.pory"
	.string "This is Drainpipes' ground! I've got a\n"
	.string "badge that says so!$"

DampPath_Text_JamalDefeat::
# 191 "data/maps/DampPath/scripts.pory"
	.string "I made the badge myself.$"

DampPath_Text_DesmondIntro::
# 205 "data/maps/DampPath/scripts.pory"
	.string "The water's ours, the bank's ours, and\n"
	.string "that puddle's ours!$"

DampPath_Text_DesmondDefeat::
# 209 "data/maps/DampPath/scripts.pory"
	.string "All right, have the puddle.$"

DampPath_Text_BigTanIntro::
# 223 "data/maps/DampPath/scripts.pory"
	.string "Beep beep! You're in the fast lane!$"

DampPath_Text_BigTanDefeat::
# 227 "data/maps/DampPath/scripts.pory"
	.string "I'll have that on my licence.$"

DampPath_Text_MarcusIntro::
# 241 "data/maps/DampPath/scripts.pory"
	.string "Up the steps without knocking? That's\n"
	.string "how you meet Marcus!$"

DampPath_Text_MarcusDefeat::
# 245 "data/maps/DampPath/scripts.pory"
	.string "Spun out again.$"

DampPath_Text_RickyIntro::
# 259 "data/maps/DampPath/scripts.pory"
	.string "Hear that echo? Best stage in Tosa! And\n"
	.string "you're the crowd!$"

DampPath_Text_RickyDefeat::
# 263 "data/maps/DampPath/scripts.pory"
	.string "Boo. That's what the crowd said.$"

DampPath_Text_HafizIntro::
# 277 "data/maps/DampPath/scripts.pory"
	.string "Two hundred, or you go home the long\n"
	.string "way. There isn't a long way!$"

DampPath_Text_HafizDefeat::
# 281 "data/maps/DampPath/scripts.pory"
	.string "Fine. I hate it down here anyway.$"

DampPath_Text_ZulIntro::
# 291 "data/maps/DampPath/scripts.pory"
	.string "You again! We lost the tunnels because\n"
	.string "of you. Then the boss took the money\l"
	.string "and left us in a drain!\p"
	.string "We've got to eat somehow. So we take a\n"
	.string "toll. What are you going to do about it?$"

DampPath_Text_ZulDefeat::
# 295 "data/maps/DampPath/scripts.pory"
	.string "That's it. We're finished.$"
