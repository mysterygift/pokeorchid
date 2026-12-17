Kitakami_EventScript_Hunt::
# 7 "data/scripts/kitakami.pory"
	callnative Kitakami_GetHunt
# 8 "data/scripts/kitakami.pory"
	switch VAR_RESULT
# 9 "data/scripts/kitakami.pory"
	case KITAKAMI_HUNT_LET_GO, Kitakami_EventScript_Hunt_3
# 11 "data/scripts/kitakami.pory"
	case KITAKAMI_HUNT_RUMOUR, Kitakami_EventScript_Hunt_4
# 20 "data/scripts/kitakami.pory"
	case KITAKAMI_HUNT_RESTING, Kitakami_EventScript_Hunt_5
# 23 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_5
Kitakami_EventScript_Hunt_1:
	return

Kitakami_EventScript_Hunt_3:
# 10 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_0
	goto Kitakami_EventScript_Hunt_1

Kitakami_EventScript_Hunt_4:
# 12 "data/scripts/kitakami.pory"
	switch VAR_0x8004
# 13 "data/scripts/kitakami.pory"
	case 0, Kitakami_EventScript_Hunt_8
# 15 "data/scripts/kitakami.pory"
	case 1, Kitakami_EventScript_Hunt_9
# 18 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_3
	goto Kitakami_EventScript_Hunt_1

Kitakami_EventScript_Hunt_5:
# 21 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_4
	goto Kitakami_EventScript_Hunt_1

Kitakami_EventScript_Hunt_8:
# 14 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_1
	goto Kitakami_EventScript_Hunt_1

Kitakami_EventScript_Hunt_9:
# 16 "data/scripts/kitakami.pory"
	msgbox Kitakami_EventScript_Hunt_Text_2
	goto Kitakami_EventScript_Hunt_1


Kitakami_EventScript_Hunt_Text_0:
# 10 "data/scripts/kitakami.pory"
	.string "{STR_VAR_1}'s loose again?\n"
	.string "But you had it!\p"
	.string "What do you mean, you let it go?\p"
	.string "Somebody's already seen it around\n"
	.string "{STR_VAR_2}.\p"
	.string "Go on, then! Go and get it back!$"

Kitakami_EventScript_Hunt_Text_1:
# 14 "data/scripts/kitakami.pory"
	.string "There've been boulders flying about at\n"
	.string "{STR_VAR_2} today.\p"
	.string "Somebody big and green, in a very bad\n"
	.string "mood. That's Okidogi. It's never been\l"
	.string "subtle.$"

Kitakami_EventScript_Hunt_Text_2:
# 16 "data/scripts/kitakami.pory"
	.string "A whole picnic's gone missing today at\n"
	.string "{STR_VAR_2}.\p"
	.string "Everybody there thinks that somebody\n"
	.string "else ate it. That'll be Munkidori. It\l"
	.string "gets into your head.$"

Kitakami_EventScript_Hunt_Text_3:
# 18 "data/scripts/kitakami.pory"
	.string "Something pink flew over today, at\n"
	.string "{STR_VAR_2}.\p"
	.string "Everybody stopped to look at it, and\n"
	.string "now they're all in love. That's\l"
	.string "Fezandipiti. Hold your nose.$"

Kitakami_EventScript_Hunt_Text_4:
# 21 "data/scripts/kitakami.pory"
	.string "You knocked {STR_VAR_1} out cold?\n"
	.string "Good. It had it coming.\p"
	.string "But it's no use to us flat on its back.\n"
	.string "Give it a day, and it'll be about again.$"

Kitakami_EventScript_Hunt_Text_5:
# 23 "data/scripts/kitakami.pory"
	.string "You've got all three of them? …All right.\n"
	.string "I'm impressed. Don't let it go to your\l"
	.string "head.\p"
	.string "Take them up to the water, then. All\n"
	.string "three, and all at once.$"
