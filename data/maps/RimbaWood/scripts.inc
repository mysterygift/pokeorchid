RimbaWood_MapScripts::
# 3 "data/maps/RimbaWood/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_HIDE_RIMBA_WOOD_SECOND_PAIR, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 6 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_HIDE_RIMBA_WOOD_FIRST_PAIR, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 8 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_RIMBA_WOOD_MET_MELATI, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
	return

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/RimbaWood/scripts.pory"
	setobjectxyperm LOCALID_RIMBA_MELATI, 35, 10
	return

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 7 "data/maps/RimbaWood/scripts.pory"
	setobjectxyperm LOCALID_RIMBA_MELATI, 34, 16
	return

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 9 "data/maps/RimbaWood/scripts.pory"
	setobjectxyperm LOCALID_RIMBA_MELATI, 20, 31
	return


RimbaWood_EventScript_Melati::
# 15 "data/maps/RimbaWood/scripts.pory"
	lock
# 16 "data/maps/RimbaWood/scripts.pory"
	faceplayer
# 17 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_HIDE_RIMBA_WOOD_SECOND_PAIR, RimbaWood_EventScript_Melati_2
# 23 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_HIDE_RIMBA_WOOD_FIRST_PAIR, RimbaWood_EventScript_Melati_5
# 30 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_RIMBA_WOOD_MET_MELATI, RimbaWood_EventScript_Melati_8
# 37 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_5
# 38 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_Heal
# 39 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_6
# 40 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 41 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_RIMBA_WOOD_MET_MELATI
# 42 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8004, 20
# 43 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8005, 31
# 44 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_MelatiGoesOn
# 45 "data/maps/RimbaWood/scripts.pory"
	release
	return

RimbaWood_EventScript_Melati_2:
# 18 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_0
# 19 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_Heal
# 20 "data/maps/RimbaWood/scripts.pory"
	release
	end

RimbaWood_EventScript_Melati_5:
# 24 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_1
# 25 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_Heal
# 26 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_2
# 27 "data/maps/RimbaWood/scripts.pory"
	release
	end

RimbaWood_EventScript_Melati_8:
# 31 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_3
# 32 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_Heal
# 33 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_4
# 34 "data/maps/RimbaWood/scripts.pory"
	release
	end


RimbaWood_EventScript_Heal::
# 49 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 50 "data/maps/RimbaWood/scripts.pory"
	call Common_EventScript_OutOfCenterPartyHeal
	return


RimbaWood_EventScript_MelatiGoesOn::
# 56 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 57 "data/maps/RimbaWood/scripts.pory"
	setobjectxyperm LOCALID_RIMBA_MELATI, VAR_0x8004, VAR_0x8005
# 58 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_MELATI
# 59 "data/maps/RimbaWood/scripts.pory"
	playse SE_M_POISON_POWDER
# 60 "data/maps/RimbaWood/scripts.pory"
	delay 30
# 61 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
	return


# 65 "data/maps/RimbaWood/scripts.pory"

# 66 "data/maps/RimbaWood/scripts.pory"
@ Both pairs stand across a gap. Melati fights them beside the player.
# 67 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_FirstPair::
# 68 "data/maps/RimbaWood/scripts.pory"
	lockall
# 69 "data/maps/RimbaWood/scripts.pory"
	faceplayer
# 70 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_FirstPairIntro, MSGBOX_YESNO
# 71 "data/maps/RimbaWood/scripts.pory"
	goto_if_eq VAR_RESULT, NO, RimbaWood_EventScript_PairNotYet
# 72 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_ChooseThree
# 73 "data/maps/RimbaWood/scripts.pory"
	goto_if_eq VAR_RESULT, 0, RimbaWood_EventScript_PairNotYet
# 74 "data/maps/RimbaWood/scripts.pory"
	multi_2_vs_2 TRAINER_SUNNIVA, RimbaWood_Text_SunnivaDefeat, TRAINER_EBBE, RimbaWood_Text_EbbeDefeat, PARTNER_MELATI
# 75 "data/maps/RimbaWood/scripts.pory"
	switch VAR_RESULT
# 76 "data/maps/RimbaWood/scripts.pory"
	case 1, RimbaWood_EventScript_FirstPairBeaten
# 77 "data/maps/RimbaWood/scripts.pory"
	goto RimbaWood_EventScript_PairLost
# 78 "data/maps/RimbaWood/scripts.pory"

# 79 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_SecondPair::
# 80 "data/maps/RimbaWood/scripts.pory"
	lockall
# 81 "data/maps/RimbaWood/scripts.pory"
	faceplayer
# 82 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_SecondPairIntro, MSGBOX_YESNO
# 83 "data/maps/RimbaWood/scripts.pory"
	goto_if_eq VAR_RESULT, NO, RimbaWood_EventScript_PairNotYet
# 84 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_ChooseThree
# 85 "data/maps/RimbaWood/scripts.pory"
	goto_if_eq VAR_RESULT, 0, RimbaWood_EventScript_PairNotYet
# 86 "data/maps/RimbaWood/scripts.pory"
	multi_2_vs_2 TRAINER_ELKA, RimbaWood_Text_ElkaDefeat, TRAINER_JOREN, RimbaWood_Text_JorenDefeat, PARTNER_MELATI
# 87 "data/maps/RimbaWood/scripts.pory"
	switch VAR_RESULT
# 88 "data/maps/RimbaWood/scripts.pory"
	case 1, RimbaWood_EventScript_SecondPairBeaten
# 89 "data/maps/RimbaWood/scripts.pory"
	goto RimbaWood_EventScript_PairLost
# 90 "data/maps/RimbaWood/scripts.pory"

# 91 "data/maps/RimbaWood/scripts.pory"
@ VAR_RESULT is 0 if the player backs out
# 92 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_ChooseThree::
# 93 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_MelatiJoins, MSGBOX_DEFAULT
# 94 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 95 "data/maps/RimbaWood/scripts.pory"
	special SavePlayerParty
# 96 "data/maps/RimbaWood/scripts.pory"
	fadescreen FADE_TO_BLACK
# 97 "data/maps/RimbaWood/scripts.pory"
	special ChooseHalfPartyForBattle
# 98 "data/maps/RimbaWood/scripts.pory"
	goto_if_ne VAR_RESULT, 0, RimbaWood_EventScript_Chosen
# 99 "data/maps/RimbaWood/scripts.pory"
	special LoadPlayerParty
# 100 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_Chosen::
# 101 "data/maps/RimbaWood/scripts.pory"
	return
# 102 "data/maps/RimbaWood/scripts.pory"

# 103 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_PairNotYet::
# 104 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_PairNotYet, MSGBOX_DEFAULT
# 105 "data/maps/RimbaWood/scripts.pory"
	releaseall
# 106 "data/maps/RimbaWood/scripts.pory"
	end
# 107 "data/maps/RimbaWood/scripts.pory"

# 108 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_PairLost::
# 109 "data/maps/RimbaWood/scripts.pory"
	fadescreen FADE_TO_BLACK
# 110 "data/maps/RimbaWood/scripts.pory"
	special SetCB2WhiteOut
# 111 "data/maps/RimbaWood/scripts.pory"
	waitstate
# 112 "data/maps/RimbaWood/scripts.pory"
	end

RimbaWood_EventScript_FirstPairBeaten::
# 116 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_FirstPairBeaten_Text_0
# 117 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 118 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_HIDE_RIMBA_WOOD_FIRST_PAIR
# 119 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 120 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_SUNNIVA
# 121 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_EBBE
# 122 "data/maps/RimbaWood/scripts.pory"
	special HealPlayerParty
# 123 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 124 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_FirstPairBeaten_Text_1
# 125 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 126 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8004, 34
# 127 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8005, 16
# 128 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_MelatiGoesOn
# 129 "data/maps/RimbaWood/scripts.pory"
	releaseall
	return


RimbaWood_EventScript_SecondPairBeaten::
# 133 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_SecondPairBeaten_Text_0
# 134 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 135 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_HIDE_RIMBA_WOOD_SECOND_PAIR
# 136 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 137 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_ELKA
# 138 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_JOREN
# 139 "data/maps/RimbaWood/scripts.pory"
	special HealPlayerParty
# 140 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 141 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_SecondPairBeaten_Text_1
# 142 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 143 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8004, 35
# 144 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8005, 10
# 145 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_MelatiGoesOn
# 146 "data/maps/RimbaWood/scripts.pory"
	releaseall
	return


RimbaWood_EventScript_MossRock::
# 182 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_MossRock_Text_0, MSGBOX_SIGN
	return


RimbaWood_EventScript_Thora::
# 186 "data/maps/RimbaWood/scripts.pory"
	trainerbattle_double TRAINER_THORA, RimbaWood_Text_ThoraIntro, RimbaWood_Text_ThoraDefeat, RimbaWood_Text_ThoraNeedTwo
# 187 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_ThoraPost, MSGBOX_AUTOCLOSE
	return


RimbaWood_EventScript_Melati_Text_0:
# 18 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Listen. Water! It's the only\n"
	.string "spring for miles, Outsider.\p"
	.string "That rock with the moss on it is why\n"
	.string "people come. They say an Eevee that\l"
	.string "grows up beside it grows leaves.\p"
	.string "Sit down. Let me see to your Pokémon.$"

RimbaWood_EventScript_Melati_Text_1:
# 24 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: It's lighter this way. There are\n"
	.string "two more at the next gap, and they're\l"
	.string "good.\p"
	.string "Hold still, all of you.$"

RimbaWood_EventScript_Melati_Text_2:
# 26 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Speak to them when you're\n"
	.string "ready. I'm right behind you.$"

RimbaWood_EventScript_Melati_Text_3:
# 31 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: There you are, Outsider. These\n"
	.string "two stand in the gap and won't have\l"
	.string "anybody pass on their own. So we won't\l"
	.string "be on our own.$"

RimbaWood_EventScript_Melati_Text_4:
# 33 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Speak to them when you're\n"
	.string "ready.$"

RimbaWood_EventScript_Melati_Text_5:
# 37 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Stop there, Outsider. You were\n"
	.string "going to walk into Rimba Wood by\l"
	.string "yourself, weren't you?\p"
	.string "People do, and then I have to go and\n"
	.string "fetch them. I'm Melati. I grow herbs, and\l"
	.string "everything I grow comes out of this\l"
	.string "wood.\p"
	.string "They fight in twos in here. It's an old\n"
	.string "custom, from when it wasn't safe to do\l"
	.string "it any other way. So let's be two. I'll\l"
	.string "look after your Pokémon, and you look\l"
	.string "after the fighting.$"

RimbaWood_EventScript_Melati_Text_6:
# 39 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: The path doubles back on itself.\n"
	.string "I'll go on to the first gap and wait for\l"
	.string "you there.$"

RimbaWood_EventScript_FirstPairBeaten_Text_0:
# 116 "data/maps/RimbaWood/scripts.pory"
	.string "Sunniva: Two and two. The wood likes it\n"
	.string "when the numbers are even.\p"
	.string "Ebbe: Let them by. My bugs want their\n"
	.string "supper.$"

RimbaWood_EventScript_FirstPairBeaten_Text_1:
# 124 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: That was lovely, Outsider. I've\n"
	.string "seen to your Pokémon. There's one more\l"
	.string "gap before the spring, so I'll go on and\l"
	.string "wait there.$"

RimbaWood_EventScript_SecondPairBeaten_Text_0:
# 133 "data/maps/RimbaWood/scripts.pory"
	.string "Elka: Good. We're only here to see that\n"
	.string "nobody drinks it dry.\p"
	.string "Joren: Take a mouthful, Outsider. Take\n"
	.string "two. We're going home.$"

RimbaWood_EventScript_SecondPairBeaten_Text_1:
# 141 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Come and see the spring. Come\n"
	.string "on!$"

RimbaWood_EventScript_MossRock_Text_0:
# 182 "data/maps/RimbaWood/scripts.pory"
	.string "The rock is thick with cool, damp moss.\n"
	.string "It smells of rain.$"

RimbaWood_Text_FirstPairIntro::
# 149 "data/maps/RimbaWood/scripts.pory"
	.string "Sunniva: It's dark past here, Outsider.\n"
	.string "We keep it that way.\p"
	.string "Ebbe: You'll need two to get by two. Will\n"
	.string "you fight us?$"

RimbaWood_Text_SecondPairIntro::
# 153 "data/maps/RimbaWood/scripts.pory"
	.string "Elka: The spring's behind us. It's the\n"
	.string "only clean water between Ube and\l"
	.string "Tanglyn.\p"
	.string "Joren: So we're careful who we let near\n"
	.string "it. Will you fight us, Outsider?$"

RimbaWood_Text_MelatiJoins::
# 157 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: I'm here, Outsider. Choose\n"
	.string "three, and I'll bring three.$"

RimbaWood_Text_PairNotYet::
# 161 "data/maps/RimbaWood/scripts.pory"
	.string "Then go back the way you came. Mind the\n"
	.string "thorns.$"

RimbaWood_Text_SunnivaDefeat::
# 165 "data/maps/RimbaWood/scripts.pory"
	.string "Back into the dark with us…$"

RimbaWood_Text_EbbeDefeat::
# 169 "data/maps/RimbaWood/scripts.pory"
	.string "My poor wings!$"

RimbaWood_Text_ElkaDefeat::
# 173 "data/maps/RimbaWood/scripts.pory"
	.string "The spring's yours.$"

RimbaWood_Text_JorenDefeat::
# 177 "data/maps/RimbaWood/scripts.pory"
	.string "Fair. Two against two.$"

RimbaWood_Text_ThoraIntro::
# 190 "data/maps/RimbaWood/scripts.pory"
	.string "Two at a time in this wood, Outsider.\n"
	.string "That's the custom. I've nobody with me,\l"
	.string "so I'll be both.$"

RimbaWood_Text_ThoraDefeat::
# 194 "data/maps/RimbaWood/scripts.pory"
	.string "Both of me lose, then.$"

RimbaWood_Text_ThoraPost::
# 198 "data/maps/RimbaWood/scripts.pory"
	.string "The wood was here before the desert. It\n"
	.string "grew thorns because it meant to stay.$"

RimbaWood_Text_ThoraNeedTwo::
# 202 "data/maps/RimbaWood/scripts.pory"
	.string "Come back with two that can stand,\n"
	.string "Outsider. Fair is fair.$"
