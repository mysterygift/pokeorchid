FerrumShrine_Room3_MapScripts::
# 2 "data/maps/FerrumShrine_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FerrumShrine_Room3_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/FerrumShrine_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FerrumShrine_Room3_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

FerrumShrine_Room3_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FerrumShrine_Room3/scripts.pory"
	call FerrumShrine_EventScript_OnTransition
	end

FerrumShrine_Room3_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/FerrumShrine_Room3/scripts.pory"
	call FerrumShrine_EventScript_OnLoad
	end


# 12 "data/maps/FerrumShrine_Room3/scripts.pory"

# 13 "data/maps/FerrumShrine_Room3/scripts.pory"
@ Oda and Varg stand at the foot of the climb. Bram fights them beside the player.
# 14 "data/maps/FerrumShrine_Room3/scripts.pory"
FerrumShrine_Room3_EventScript_Pair::
# 15 "data/maps/FerrumShrine_Room3/scripts.pory"
	lockall
# 16 "data/maps/FerrumShrine_Room3/scripts.pory"
	faceplayer
# 17 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_Text_PairIntro, MSGBOX_YESNO
# 18 "data/maps/FerrumShrine_Room3/scripts.pory"
	goto_if_eq VAR_RESULT, NO, FerrumShrine_Room3_EventScript_PairNotYet
# 19 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_Text_BramJoins, MSGBOX_DEFAULT
# 20 "data/maps/FerrumShrine_Room3/scripts.pory"
	closemessage
# 21 "data/maps/FerrumShrine_Room3/scripts.pory"
	special SavePlayerParty
# 22 "data/maps/FerrumShrine_Room3/scripts.pory"
	fadescreen FADE_TO_BLACK
# 23 "data/maps/FerrumShrine_Room3/scripts.pory"
	special ChooseHalfPartyForBattle
# 24 "data/maps/FerrumShrine_Room3/scripts.pory"
	goto_if_ne VAR_RESULT, 0, FerrumShrine_Room3_EventScript_PairBattle
# 25 "data/maps/FerrumShrine_Room3/scripts.pory"
	special LoadPlayerParty
# 26 "data/maps/FerrumShrine_Room3/scripts.pory"
FerrumShrine_Room3_EventScript_PairNotYet::
# 27 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_Text_PairNotYet, MSGBOX_DEFAULT
# 28 "data/maps/FerrumShrine_Room3/scripts.pory"
	releaseall
# 29 "data/maps/FerrumShrine_Room3/scripts.pory"
	end
# 30 "data/maps/FerrumShrine_Room3/scripts.pory"

# 31 "data/maps/FerrumShrine_Room3/scripts.pory"
FerrumShrine_Room3_EventScript_PairBattle::
# 32 "data/maps/FerrumShrine_Room3/scripts.pory"
	multi_2_vs_2 TRAINER_ODA, FerrumShrine_Room3_Text_OdaDefeat, TRAINER_VARG, FerrumShrine_Room3_Text_VargDefeat, PARTNER_BRAM
# 33 "data/maps/FerrumShrine_Room3/scripts.pory"
	switch VAR_RESULT
# 34 "data/maps/FerrumShrine_Room3/scripts.pory"
	case 1, FerrumShrine_Room3_EventScript_PairBeaten
# 35 "data/maps/FerrumShrine_Room3/scripts.pory"
	fadescreen FADE_TO_BLACK
# 36 "data/maps/FerrumShrine_Room3/scripts.pory"
	special SetCB2WhiteOut
# 37 "data/maps/FerrumShrine_Room3/scripts.pory"
	waitstate
# 38 "data/maps/FerrumShrine_Room3/scripts.pory"
	end

FerrumShrine_Room3_EventScript_PairBeaten::
# 42 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_EventScript_PairBeaten_Text_0
# 43 "data/maps/FerrumShrine_Room3/scripts.pory"
	closemessage
# 44 "data/maps/FerrumShrine_Room3/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 45 "data/maps/FerrumShrine_Room3/scripts.pory"
	setflag FLAG_HIDE_FERRUM_SHRINE_PAIR
# 46 "data/maps/FerrumShrine_Room3/scripts.pory"
	removeobject LOCALID_FERRUM_ODA
# 47 "data/maps/FerrumShrine_Room3/scripts.pory"
	removeobject LOCALID_FERRUM_VARG
# 48 "data/maps/FerrumShrine_Room3/scripts.pory"
	special HealPlayerParty
# 49 "data/maps/FerrumShrine_Room3/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 50 "data/maps/FerrumShrine_Room3/scripts.pory"
	call FerrumShrine_Room3_EventScript_LendSneasler
# 51 "data/maps/FerrumShrine_Room3/scripts.pory"
	releaseall
	end


FerrumShrine_Room3_EventScript_LendSneasler::
# 56 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_EventScript_LendSneasler_Text_0
# 57 "data/maps/FerrumShrine_Room3/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 58 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_EventScript_LendSneasler_Text_1
# 59 "data/maps/FerrumShrine_Room3/scripts.pory"
	waitfanfare
# 60 "data/maps/FerrumShrine_Room3/scripts.pory"
	setflag FLAG_TIKSI_LENT_SNEASLER
# 61 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_EventScript_LendSneasler_Text_2
# 62 "data/maps/FerrumShrine_Room3/scripts.pory"
	closemessage
	return


FerrumShrine_Room3_EventScript_Bram::
# 67 "data/maps/FerrumShrine_Room3/scripts.pory"
	lock
# 68 "data/maps/FerrumShrine_Room3/scripts.pory"
	faceplayer
# 69 "data/maps/FerrumShrine_Room3/scripts.pory"
	goto_if_unset FLAG_HIDE_FERRUM_SHRINE_PAIR, FerrumShrine_Room3_EventScript_Bram_2
# 74 "data/maps/FerrumShrine_Room3/scripts.pory"
	goto_if_unset FLAG_TIKSI_LENT_SNEASLER, FerrumShrine_Room3_EventScript_Bram_5
# 79 "data/maps/FerrumShrine_Room3/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGISTEEL, FerrumShrine_Room3_EventScript_Bram_8
# 84 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_EventScript_Bram_Text_2
# 85 "data/maps/FerrumShrine_Room3/scripts.pory"
	release
	return

FerrumShrine_Room3_EventScript_Bram_2:
# 70 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_EventScript_Bram_Text_0
# 71 "data/maps/FerrumShrine_Room3/scripts.pory"
	release
	end

FerrumShrine_Room3_EventScript_Bram_5:
# 75 "data/maps/FerrumShrine_Room3/scripts.pory"
	call FerrumShrine_Room3_EventScript_LendSneasler
# 76 "data/maps/FerrumShrine_Room3/scripts.pory"
	release
	end

FerrumShrine_Room3_EventScript_Bram_8:
# 80 "data/maps/FerrumShrine_Room3/scripts.pory"
	msgbox FerrumShrine_Room3_EventScript_Bram_Text_1
# 81 "data/maps/FerrumShrine_Room3/scripts.pory"
	release
	end


FerrumShrine_Room3_EventScript_PairBeaten_Text_0:
# 42 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Oda: Two against two, and we still lost.\n"
	.string "The wall's yours, Outsider.\p"
	.string "Varg: It was never ours. Come on. Home.$"

FerrumShrine_Room3_EventScript_LendSneasler_Text_0:
# 56 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Bram: You fight well beside somebody,\n"
	.string "Outsider. That's rarer than fighting\l"
	.string "well.\p"
	.string "The steel giant is at the top of that\n"
	.string "wall, and you haven't the arms for it.\l"
	.string "Take my Sneasler. She'll come when you\l"
	.string "find handholds.$"

FerrumShrine_Room3_EventScript_LendSneasler_Text_1:
# 58 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Bram lent you a Sneasler! It isn't in\n"
	.string "your team, but it'll climb handholds with\l"
	.string "you on its back, anywhere in Tiksi.$"

FerrumShrine_Room3_EventScript_LendSneasler_Text_2:
# 61 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Bram: She likes the cracks in a cliff\n"
	.string "better than any path. Let her choose\l"
	.string "the way.$"

FerrumShrine_Room3_EventScript_Bram_Text_0:
# 70 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Bram: See those two at the wall,\n"
	.string "Outsider? Oda and Varg. They've tried\l"
	.string "to climb it since before you were born,\l"
	.string "and they won't let anybody else.\p"
	.string "Two of them. Two of us. Speak to them\n"
	.string "when you're ready.$"

FerrumShrine_Room3_EventScript_Bram_Text_1:
# 80 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Bram: The humming has changed,\n"
	.string "Outsider. The giant has met you, then.\l"
	.string "Keep the Sneasler. She's decided.$"

FerrumShrine_Room3_EventScript_Bram_Text_2:
# 84 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Bram: Up the wall. Can you hear it\n"
	.string "humming, Outsider? That's the steel\l"
	.string "giant.$"

FerrumShrine_Room3_Text_PairIntro::
# 88 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Oda: This wall is ours, Outsider.\p"
	.string "Varg: Forty years we've been climbing\n"
	.string "it.\p"
	.string "Oda: Forty years we've been falling off\n"
	.string "it. Nobody goes up before us. Do you\l"
	.string "want to argue?$"

FerrumShrine_Room3_Text_BramJoins::
# 92 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Bram: Then the Outsider argues with me\n"
	.string "beside them. Choose three Pokémon,\l"
	.string "Outsider. I'll bring three.$"

FerrumShrine_Room3_Text_PairNotYet::
# 96 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Varg: Good. Sit down. Listen to the iron.$"

FerrumShrine_Room3_Text_OdaDefeat::
# 100 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Oda: Off the wall again!$"

FerrumShrine_Room3_Text_VargDefeat::
# 104 "data/maps/FerrumShrine_Room3/scripts.pory"
	.string "Varg: Same as ever.$"
