SixIsland_Gym_MapScripts::
# 5 "data/maps/SixIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SixIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/SixIsland_Gym/scripts.pory"
	callnative SeviiSilkCurtains_Enter
# 7 "data/maps/SixIsland_Gym/scripts.pory"
	callnative SeviiSilkCurtains_GetHint
# 8 "data/maps/SixIsland_Gym/scripts.pory"
	call SixIsland_Gym_EventScript_YanmaSquare
# 9 "data/maps/SixIsland_Gym/scripts.pory"
	setobjectxyperm LOCALID_SILK_YANMA, VAR_TEMP_4, 4
	return


SixIsland_Gym_EventScript_YanmaSquare::
# 15 "data/maps/SixIsland_Gym/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq SixIsland_Gym_EventScript_YanmaSquare_2
# 17 "data/maps/SixIsland_Gym/scripts.pory"
	compare VAR_0x8004, 1
	goto_if_eq SixIsland_Gym_EventScript_YanmaSquare_3
# 20 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_4, 11
SixIsland_Gym_EventScript_YanmaSquare_1:
	return

SixIsland_Gym_EventScript_YanmaSquare_2:
# 16 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_4, 3
	goto SixIsland_Gym_EventScript_YanmaSquare_1

SixIsland_Gym_EventScript_YanmaSquare_3:
# 18 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_4, 7
	goto SixIsland_Gym_EventScript_YanmaSquare_1


SixIsland_Gym_EventScript_Curtain1::
# 26 "data/maps/SixIsland_Gym/scripts.pory"
	lockall
# 27 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_2, 0
# 28 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_3, 2
# 29 "data/maps/SixIsland_Gym/scripts.pory"
	goto SixIsland_Gym_EventScript_Curtain
	return


SixIsland_Gym_EventScript_Curtain2::
# 33 "data/maps/SixIsland_Gym/scripts.pory"
	lockall
# 34 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_2, 1
# 35 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_3, 6
# 36 "data/maps/SixIsland_Gym/scripts.pory"
	goto SixIsland_Gym_EventScript_Curtain
	return


SixIsland_Gym_EventScript_Curtain3::
# 40 "data/maps/SixIsland_Gym/scripts.pory"
	lockall
# 41 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_2, 2
# 42 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_3, 10
# 43 "data/maps/SixIsland_Gym/scripts.pory"
	goto SixIsland_Gym_EventScript_Curtain
	return


SixIsland_Gym_EventScript_Curtain::
# 48 "data/maps/SixIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, SixIsland_Gym_EventScript_Curtain_2
# 51 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Curtain_Text_1, MSGBOX_YESNO
SixIsland_Gym_EventScript_Curtain_1:
# 53 "data/maps/SixIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq SixIsland_Gym_EventScript_Curtain_6
# 57 "data/maps/SixIsland_Gym/scripts.pory"
	closemessage
# 58 "data/maps/SixIsland_Gym/scripts.pory"
	copyvar VAR_0x8005, VAR_TEMP_3
# 59 "data/maps/SixIsland_Gym/scripts.pory"
	call SixIsland_Gym_EventScript_DrawBack
# 60 "data/maps/SixIsland_Gym/scripts.pory"
	applymovement LOCALID_PLAYER, SixIsland_Gym_EventScript_Curtain_Movement_0
# 61 "data/maps/SixIsland_Gym/scripts.pory"
	waitmovement 0
# 62 "data/maps/SixIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, SixIsland_Gym_EventScript_Curtain_9
# 65 "data/maps/SixIsland_Gym/scripts.pory"
	copyvar VAR_0x8004, VAR_TEMP_2
# 66 "data/maps/SixIsland_Gym/scripts.pory"
	callnative SeviiSilkCurtains_Choose
# 67 "data/maps/SixIsland_Gym/scripts.pory"
	warp MAP_SIX_ISLAND_GYM_BEHIND_CURTAIN, 4, 9
SixIsland_Gym_EventScript_Curtain_8:
# 69 "data/maps/SixIsland_Gym/scripts.pory"
	waitstate
# 70 "data/maps/SixIsland_Gym/scripts.pory"
	releaseall
	end

SixIsland_Gym_EventScript_Curtain_2:
# 49 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Curtain_Text_0, MSGBOX_YESNO
	goto SixIsland_Gym_EventScript_Curtain_1

SixIsland_Gym_EventScript_Curtain_6:
# 54 "data/maps/SixIsland_Gym/scripts.pory"
	releaseall
	end

SixIsland_Gym_EventScript_Curtain_9:
# 63 "data/maps/SixIsland_Gym/scripts.pory"
	warp MAP_SIX_ISLAND_GYM_STAGE, 5, 11
	goto SixIsland_Gym_EventScript_Curtain_8


SixIsland_Gym_EventScript_DrawBack::
# 76 "data/maps/SixIsland_Gym/scripts.pory"
	playse SE_PIKE_CURTAIN_OPEN
# 77 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_0x8006, 1
# 78 "data/maps/SixIsland_Gym/scripts.pory"
	callnative SeviiSilkCurtains_Draw
# 79 "data/maps/SixIsland_Gym/scripts.pory"
	special DrawWholeMapView
# 80 "data/maps/SixIsland_Gym/scripts.pory"
	delay 6
# 81 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_0x8006, 0
# 82 "data/maps/SixIsland_Gym/scripts.pory"
	callnative SeviiSilkCurtains_Draw
# 83 "data/maps/SixIsland_Gym/scripts.pory"
	special DrawWholeMapView
# 84 "data/maps/SixIsland_Gym/scripts.pory"
	delay 6
	return


SixIsland_Gym_EventScript_TurnNorth::
# 89 "data/maps/SixIsland_Gym/scripts.pory"
	setvar VAR_TEMP_8, 1
# 90 "data/maps/SixIsland_Gym/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
	end


SixIsland_Gym_EventScript_Yanma::
# 95 "data/maps/SixIsland_Gym/scripts.pory"
	lockall
# 96 "data/maps/SixIsland_Gym/scripts.pory"
	playmoncry SPECIES_YANMA, CRY_MODE_NORMAL
# 97 "data/maps/SixIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, SixIsland_Gym_EventScript_Yanma_2
# 100 "data/maps/SixIsland_Gym/scripts.pory"
	callnative SeviiSilkCurtains_GetHint
# 101 "data/maps/SixIsland_Gym/scripts.pory"
	switch VAR_RESULT
# 102 "data/maps/SixIsland_Gym/scripts.pory"
	case SILK_CURTAIN_BATTLE, SixIsland_Gym_EventScript_Yanma_6
# 104 "data/maps/SixIsland_Gym/scripts.pory"
	case SILK_CURTAIN_PAIR, SixIsland_Gym_EventScript_Yanma_7
# 106 "data/maps/SixIsland_Gym/scripts.pory"
	case SILK_CURTAIN_POWDER, SixIsland_Gym_EventScript_Yanma_8
# 108 "data/maps/SixIsland_Gym/scripts.pory"
	case SILK_CURTAIN_REST, SixIsland_Gym_EventScript_Yanma_9
# 111 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Yanma_Text_5
SixIsland_Gym_EventScript_Yanma_1:
# 114 "data/maps/SixIsland_Gym/scripts.pory"
	waitmoncry
# 115 "data/maps/SixIsland_Gym/scripts.pory"
	releaseall
	end

SixIsland_Gym_EventScript_Yanma_2:
# 98 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Yanma_Text_0
	goto SixIsland_Gym_EventScript_Yanma_1

SixIsland_Gym_EventScript_Yanma_6:
# 103 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Yanma_Text_1
	goto SixIsland_Gym_EventScript_Yanma_1

SixIsland_Gym_EventScript_Yanma_7:
# 105 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Yanma_Text_2
	goto SixIsland_Gym_EventScript_Yanma_1

SixIsland_Gym_EventScript_Yanma_8:
# 107 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Yanma_Text_3
	goto SixIsland_Gym_EventScript_Yanma_1

SixIsland_Gym_EventScript_Yanma_9:
# 109 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Yanma_Text_4
	goto SixIsland_Gym_EventScript_Yanma_1


SixIsland_Gym_EventScript_Guide::
# 120 "data/maps/SixIsland_Gym/scripts.pory"
	lock
# 121 "data/maps/SixIsland_Gym/scripts.pory"
	faceplayer
# 122 "data/maps/SixIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, SixIsland_Gym_EventScript_Guide_2
# 125 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Guide_Text_1
SixIsland_Gym_EventScript_Guide_1:
# 127 "data/maps/SixIsland_Gym/scripts.pory"
	release
	end

SixIsland_Gym_EventScript_Guide_2:
# 123 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Guide_Text_0
	goto SixIsland_Gym_EventScript_Guide_1


SixIsland_Gym_EventScript_Statue::
# 132 "data/maps/SixIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, SixIsland_Gym_EventScript_Statue_1
# 135 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

SixIsland_Gym_EventScript_Statue_1:
# 133 "data/maps/SixIsland_Gym/scripts.pory"
	msgbox SixIsland_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


# 60 "data/maps/SixIsland_Gym/scripts.pory"
SixIsland_Gym_EventScript_Curtain_Movement_0:
# 60 "data/maps/SixIsland_Gym/scripts.pory"
	walk_up
	step_end

SixIsland_Gym_EventScript_Curtain_Text_0:
# 49 "data/maps/SixIsland_Gym/scripts.pory"
	.string "It's a silk curtain. Lucy had them all\n"
	.string "rehung, so any of them leads to her now.\l"
	.string "Go through?$"

SixIsland_Gym_EventScript_Curtain_Text_1:
# 51 "data/maps/SixIsland_Gym/scripts.pory"
	.string "It's a silk curtain, heavy and quite\n"
	.string "still. Go through?$"

SixIsland_Gym_EventScript_Yanma_Text_0:
# 98 "data/maps/SixIsland_Gym/scripts.pory"
	.string "The Yanma flies once round {PLAYER}'s\n"
	.string "head and goes back to its curtain. It's\l"
	.string "off duty.$"

SixIsland_Gym_EventScript_Yanma_Text_1:
# 103 "data/maps/SixIsland_Gym/scripts.pory"
	.string "The Yanma's wings are beating hard. It\n"
	.string "won't take its eyes off the curtain.$"

SixIsland_Gym_EventScript_Yanma_Text_2:
# 105 "data/maps/SixIsland_Gym/scripts.pory"
	.string "The Yanma looks at the left of the\n"
	.string "curtain. Then at the right. Then at the\l"
	.string "left again.$"

SixIsland_Gym_EventScript_Yanma_Text_3:
# 107 "data/maps/SixIsland_Gym/scripts.pory"
	.string "The Yanma sneezes.$"

SixIsland_Gym_EventScript_Yanma_Text_4:
# 109 "data/maps/SixIsland_Gym/scripts.pory"
	.string "The Yanma is nearly asleep. It drops a\n"
	.string "little, remembers, and flaps back up.$"

SixIsland_Gym_EventScript_Yanma_Text_5:
# 111 "data/maps/SixIsland_Gym/scripts.pory"
	.string "The Yanma isn't interested in the\n"
	.string "curtain at all. It's looking at you.$"

SixIsland_Gym_EventScript_Guide_Text_0:
# 123 "data/maps/SixIsland_Gym/scripts.pory"
	.string "The Chitin Badge! Lucy asked me to\n"
	.string "write down how you did it. It's the\l"
	.string "longest conversation we've ever had.\p"
	.string "She's had the curtains rehung, by the\n"
	.string "way. Pick any of them if you want to see\l"
	.string "her.$"

SixIsland_Gym_EventScript_Guide_Text_1:
# 125 "data/maps/SixIsland_Gym/scripts.pory"
	.string "Hey, Champion! Welcome to the Silk\n"
	.string "Curtains. Three sets of three, and\l"
	.string "Lucy's at the far end.\p"
	.string "Behind one curtain there might be a\n"
	.string "battle, or two people at once. There\l"
	.string "might be a cloud of powder, somewhere\l"
	.string "to rest, or nothing whatsoever. She's\l"
	.string "very proud of the nothing.\p"
	.string "Watch the Yanma! It can feel what's\n"
	.string "behind its curtain through the silk. If\l"
	.string "its wings are going hard, that's a\l"
	.string "battle. If it can't decide where to look,\l"
	.string "that's two. Sneezing is powder. Dozing\l"
	.string "is a rest. And if it would sooner look at\l"
	.string "you, there's nothing there.\p"
	.string "It only tells you about the one curtain,\n"
	.string "mind. The others are up to you. If you\l"
	.string "walk out, they all get shuffled.\p"
	.string "Lucy uses Bug-type Pokémon. Fire,\n"
	.string "Flying and Rock moves are your friends!$"

SixIsland_Gym_EventScript_Statue_Text_0:
# 133 "data/maps/SixIsland_Gym/scripts.pory"
	.string "Six Island Pokémon Gym\p"
	.string "Lucy's certified Trainers:\n"
	.string "{PLAYER}$"

SixIsland_Gym_EventScript_Statue_Text_1:
# 135 "data/maps/SixIsland_Gym/scripts.pory"
	.string "Six Island Pokémon Gym\p"
	.string "Lucy's certified Trainers:\n"
	.string "None yet.$"
