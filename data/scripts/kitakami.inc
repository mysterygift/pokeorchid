Kitakami_EventScript_Talk::
# 7 "data/scripts/kitakami.pory"
	callnative Kitakami_CheckTalk
# 8 "data/scripts/kitakami.pory"
	switch VAR_RESULT
# 9 "data/scripts/kitakami.pory"
	case KITAKAMI_TALK_TRUTH, Kitakami_EventScript_Talk_3
# 11 "data/scripts/kitakami.pory"
	case KITAKAMI_TALK_GO_UP, Kitakami_EventScript_Talk_4
# 13 "data/scripts/kitakami.pory"
	case KITAKAMI_TALK_HUNT_BEGUN, Kitakami_EventScript_Talk_5
# 17 "data/scripts/kitakami.pory"
	case KITAKAMI_TALK_HUNT, Kitakami_EventScript_Talk_6
# 19 "data/scripts/kitakami.pory"
	case KITAKAMI_TALK_THANKS, Kitakami_EventScript_Talk_7
# 25 "data/scripts/kitakami.pory"
	setvar VAR_RESULT, FALSE
	return

Kitakami_EventScript_Talk_1:
# 28 "data/scripts/kitakami.pory"
	setvar VAR_RESULT, TRUE
	return

Kitakami_EventScript_Talk_3:
# 10 "data/scripts/kitakami.pory"
	call Kitakami_EventScript_Truth
	goto Kitakami_EventScript_Talk_1

Kitakami_EventScript_Talk_4:
# 12 "data/scripts/kitakami.pory"
	call Kitakami_EventScript_GoUp
	goto Kitakami_EventScript_Talk_1

Kitakami_EventScript_Talk_5:
# 14 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Talk_Text_0
# 15 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Talk_Text_1
# 16 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Talk_Text_2
	goto Kitakami_EventScript_Talk_1

Kitakami_EventScript_Talk_6:
# 18 "data/scripts/kitakami.pory"
	call Kitakami_EventScript_Hunt
	goto Kitakami_EventScript_Talk_1

Kitakami_EventScript_Talk_7:
# 20 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Talk_Text_3
# 21 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Talk_Text_4
# 22 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Talk_Text_5
# 23 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Talk_Text_6
	goto Kitakami_EventScript_Talk_1


Kitakami_EventScript_Truth:
# 33 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Truth_Text_0
# 34 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Truth_Text_1
# 35 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Truth_Text_2
# 36 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Truth_Text_3
# 37 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Truth_Text_4
# 38 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Truth_Text_5
# 39 "data/scripts/kitakami.pory"
	callnative Kitakami_Tell
# 40 "data/scripts/kitakami.pory"
	playfanfare MUS_OBTAIN_ITEM
# 41 "data/scripts/kitakami.pory"
	message Kitakami_EventScript_Truth_Text_6
# 42 "data/scripts/kitakami.pory"
	waitfanfare
# 43 "data/scripts/kitakami.pory"
	waitbuttonpress
# 44 "data/scripts/kitakami.pory"
	closemessage
# 45 "data/scripts/kitakami.pory"
	playse SE_SELECT
# 46 "data/scripts/kitakami.pory"
	removeobject VAR_0x8007
# 47 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Truth_Text_7
# 48 "data/scripts/kitakami.pory"
	callnative Kitakami_CheckTalk
# 49 "data/scripts/kitakami.pory"
	call Kitakami_EventScript_GoUp
	return


Kitakami_EventScript_GoUp:
# 55 "data/scripts/kitakami.pory"
	compare VAR_0x8004, 0
	goto_if_eq Kitakami_EventScript_GoUp_2
# 57 "data/scripts/kitakami.pory"
	compare VAR_0x8004, 1
	goto_if_eq Kitakami_EventScript_GoUp_3
# 59 "data/scripts/kitakami.pory"
	compare VAR_0x8004, 2
	goto_if_eq Kitakami_EventScript_GoUp_4
# 62 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_GoUp_Text_3
Kitakami_EventScript_GoUp_1:
	return

Kitakami_EventScript_GoUp_2:
# 56 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_GoUp_Text_0
	goto Kitakami_EventScript_GoUp_1

Kitakami_EventScript_GoUp_3:
# 58 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_GoUp_Text_1
	goto Kitakami_EventScript_GoUp_1

Kitakami_EventScript_GoUp_4:
# 60 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_GoUp_Text_2
	goto Kitakami_EventScript_GoUp_1


Kitakami_EventScript_Hunt::
# 70 "data/scripts/kitakami.pory"
	callnative Kitakami_GetHunt
# 71 "data/scripts/kitakami.pory"
	switch VAR_RESULT
# 72 "data/scripts/kitakami.pory"
	case KITAKAMI_HUNT_LET_GO, Kitakami_EventScript_Hunt_3
# 74 "data/scripts/kitakami.pory"
	case KITAKAMI_HUNT_RUMOUR, Kitakami_EventScript_Hunt_4
# 83 "data/scripts/kitakami.pory"
	case KITAKAMI_HUNT_RESTING, Kitakami_EventScript_Hunt_5
# 86 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_5
Kitakami_EventScript_Hunt_1:
	return

Kitakami_EventScript_Hunt_3:
# 73 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_0
	goto Kitakami_EventScript_Hunt_1

Kitakami_EventScript_Hunt_4:
# 75 "data/scripts/kitakami.pory"
	switch VAR_0x8004
# 76 "data/scripts/kitakami.pory"
	case 0, Kitakami_EventScript_Hunt_8
# 78 "data/scripts/kitakami.pory"
	case 1, Kitakami_EventScript_Hunt_9
# 81 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_3
	goto Kitakami_EventScript_Hunt_1

Kitakami_EventScript_Hunt_5:
# 84 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_4
	goto Kitakami_EventScript_Hunt_1

Kitakami_EventScript_Hunt_8:
# 77 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_1
	goto Kitakami_EventScript_Hunt_1

Kitakami_EventScript_Hunt_9:
# 79 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_2
	goto Kitakami_EventScript_Hunt_1


Kitakami_EventScript_Talk_Text_0:
# 14 "data/scripts/kitakami.pory"
	.string "You found them? All of them? And they\n"
	.string "ran off in three directions. Typical.\l"
	.string "They only ever work together when\l"
	.string "there's food.$"

Kitakami_EventScript_Talk_Text_1:
# 15 "data/scripts/kitakami.pory"
	.string "It's behind the water, isn't it? It won't\n"
	.string "come out for me, and it won't come out\l"
	.string "for you. But it's never once managed\l"
	.string "without those three.$"

Kitakami_EventScript_Talk_Text_2:
# 16 "data/scripts/kitakami.pory"
	.string "So catch them! Then take them all up\n"
	.string "there with you, and let it see who\l"
	.string "they're with now.\p"
	.string "I'll keep my ears open. People tell you\n"
	.string "all sorts over a tray of mochi.$"

Kitakami_EventScript_Talk_Text_3:
# 20 "data/scripts/kitakami.pory"
	.string "You've got it. You've really got it. In\n"
	.string "there? With the lid shut?\p"
	.string "…Good. That's that, then.$"

Kitakami_EventScript_Talk_Text_4:
# 21 "data/scripts/kitakami.pory"
	.string "I've been chasing that thing since\n"
	.string "before I could cook. I had a whole\l"
	.string "speech ready for it.\p"
	.string "…Thank you. There. I've said it, and I'm\n"
	.string "not saying it again.$"

Kitakami_EventScript_Talk_Text_5:
# 22 "data/scripts/kitakami.pory"
	.string "Kieran's going to want to hear about\n"
	.string "this. He'll want to hear about you, which\l"
	.string "is worse.$"

Kitakami_EventScript_Talk_Text_6:
# 23 "data/scripts/kitakami.pory"
	.string "I could go home now, I suppose. I've got\n"
	.string "an order for Saturday, though. And\l"
	.string "somebody has to hit all this rice.$"

Kitakami_EventScript_Truth_Text_0:
# 33 "data/scripts/kitakami.pory"
	.string "Don't touch that! The purple one. I\n"
	.string "found it here this morning.\p"
	.string "I didn't make it.$"

Kitakami_EventScript_Truth_Text_1:
# 34 "data/scripts/kitakami.pory"
	.string "…All right. I'm not on holiday. I never\n"
	.string "was.$"

Kitakami_EventScript_Truth_Text_2:
# 35 "data/scripts/kitakami.pory"
	.string "Back home, something had the whole\n"
	.string "town eating out of its hand. It gives\l"
	.string "you a mochi, and once you've eaten it,\l"
	.string "you do whatever it likes.\p"
	.string "I ate one. Everybody did. We danced. If\n"
	.string "you laugh, I'll hit you with the mortar.$"

Kitakami_EventScript_Truth_Text_3:
# 36 "data/scripts/kitakami.pory"
	.string "It's called Pecharunt. It got away, and\n"
	.string "the Loyal Three went with it. Some\l"
	.string "heroes they turned out to be.\p"
	.string "I've been one port behind them ever\n"
	.string "since.$"

Kitakami_EventScript_Truth_Text_4:
# 37 "data/scripts/kitakami.pory"
	.string "The water from the top of that hill goes\n"
	.string "into every bowl of rice in Pinestamp. I\l"
	.string "think it's noticed.$"

Kitakami_EventScript_Truth_Text_5:
# 38 "data/scripts/kitakami.pory"
	.string "I can't ask just anybody. But you're the\n"
	.string "Champion, so you'll have to do.\p"
	.string "Give me your Pokédex a minute. It's only\n"
	.string "ever heard of Tosa.$"

Kitakami_EventScript_Truth_Text_6:
# 41 "data/scripts/kitakami.pory"
	.string "{PLAYER}'s Pokédex now has the\n"
	.string "National Mode!$"

Kitakami_EventScript_Truth_Text_7:
# 47 "data/scripts/kitakami.pory"
	.string "Carmine wrapped up the purple mochi,\n"
	.string "and put it where nobody can eat it.$"

Kitakami_EventScript_GoUp_Text_0:
# 56 "data/scripts/kitakami.pory"
	.string "It'll be right at the top of the\n"
	.string "terraces, where the water comes out of\l"
	.string "the rock. Go up and have a look.\p"
	.string "And don't eat anything!$"

Kitakami_EventScript_GoUp_Text_1:
# 58 "data/scripts/kitakami.pory"
	.string "It'll be right at the top, where the\n"
	.string "water comes out of the rock. But\l"
	.string "there's still a terrace in ruins, and\l"
	.string "nobody can climb over that.\p"
	.string "Get it rebuilt, and then go up and have\n"
	.string "a look.$"

Kitakami_EventScript_GoUp_Text_2:
# 60 "data/scripts/kitakami.pory"
	.string "It'll be right at the top, where the\n"
	.string "water comes out of the rock. But two of\l"
	.string "the terraces are still in ruins, and\l"
	.string "nobody can climb over those.\p"
	.string "Get them rebuilt, and then go up and\n"
	.string "have a look.$"

Kitakami_EventScript_GoUp_Text_3:
# 62 "data/scripts/kitakami.pory"
	.string "It'll be right at the top, where the\n"
	.string "water comes out of the rock. But most\l"
	.string "of the terraces are still in ruins, and\l"
	.string "nobody can climb over those.\p"
	.string "Get them rebuilt, and then go up and\n"
	.string "have a look.$"

Kitakami_EventScript_Hunt_Text_0:
# 73 "data/scripts/kitakami.pory"
	.string "{STR_VAR_1}'s loose again?\n"
	.string "But you had it!\p"
	.string "What do you mean, you let it go?\p"
	.string "Somebody's already seen it around\n"
	.string "{STR_VAR_2}.\p"
	.string "Go on, then! Go and get it back!$"

Kitakami_EventScript_Hunt_Text_1:
# 77 "data/scripts/kitakami.pory"
	.string "There've been boulders flying about at\n"
	.string "{STR_VAR_2} today.\p"
	.string "Somebody big and green, in a very bad\n"
	.string "mood. That's Okidogi. It's never been\l"
	.string "subtle.$"

Kitakami_EventScript_Hunt_Text_2:
# 79 "data/scripts/kitakami.pory"
	.string "A whole picnic's gone missing today at\n"
	.string "{STR_VAR_2}.\p"
	.string "Everybody there thinks that somebody\n"
	.string "else ate it. That'll be Munkidori. It\l"
	.string "gets into your head.$"

Kitakami_EventScript_Hunt_Text_3:
# 81 "data/scripts/kitakami.pory"
	.string "Something pink flew over today, at\n"
	.string "{STR_VAR_2}.\p"
	.string "Everybody stopped to look at it, and\n"
	.string "now they're all in love. That's\l"
	.string "Fezandipiti. Hold your nose.$"

Kitakami_EventScript_Hunt_Text_4:
# 84 "data/scripts/kitakami.pory"
	.string "You knocked {STR_VAR_1} out cold?\n"
	.string "Good. It had it coming.\p"
	.string "But it's no use to us flat on its back.\n"
	.string "Give it a day, and it'll be about again.$"

Kitakami_EventScript_Hunt_Text_5:
# 86 "data/scripts/kitakami.pory"
	.string "You've got all three of them? …All right.\n"
	.string "I'm impressed. Don't let it go to your\l"
	.string "head.\p"
	.string "Take them up to the water, then. All\n"
	.string "three, and all at once.$"
