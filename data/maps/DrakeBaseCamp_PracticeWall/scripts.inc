DrakeBaseCamp_PracticeWall_MapScripts::
# 6 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DrakeBaseCamp_PracticeWall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, DrakeBaseCamp_PracticeWall_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

DrakeBaseCamp_PracticeWall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	special ClimbRace_Cancel
	return

DrakeBaseCamp_PracticeWall_MapScripts_MAP_SCRIPT_ON_RESUME:
# 10 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	special ClimbRace_Resume
	return


DrakeBaseCamp_PracticeWall_EventScript_Edda::
# 15 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	lock
# 16 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	faceplayer
# 17 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	specialvar VAR_RESULT, ClimbRace_IsOn
# 18 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq DrakeBaseCamp_PracticeWall_EventScript_Edda_2
# 32 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	goto_if_unset FLAG_TIKSI_LENT_SNEASLER, DrakeBaseCamp_PracticeWall_EventScript_Edda_5
# 37 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	goto_if_set FLAG_TIKSI_RACE_RECORD, DrakeBaseCamp_PracticeWall_EventScript_Edda_11
# 39 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	goto_if_set FLAG_TIKSI_RACE_WON, DrakeBaseCamp_PracticeWall_EventScript_Edda_12
# 42 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_6, MSGBOX_YESNO
DrakeBaseCamp_PracticeWall_EventScript_Edda_10:
# 44 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq DrakeBaseCamp_PracticeWall_EventScript_Edda_17
# 49 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	goto_if_unset FLAG_TIKSI_RACE_WON, DrakeBaseCamp_PracticeWall_EventScript_Edda_20
DrakeBaseCamp_PracticeWall_EventScript_Edda_19:
# 52 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_9
# 53 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	closemessage
# 54 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	setvar VAR_0x8004, 0
# 55 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	goto_if_set FLAG_TIKSI_RACE_WON, DrakeBaseCamp_PracticeWall_EventScript_Edda_23
DrakeBaseCamp_PracticeWall_EventScript_Edda_22:
# 58 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	playmoncry SPECIES_SNEASLER, CRY_MODE_NORMAL
# 59 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	special ClimbRace_Start
# 60 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	release
	return

DrakeBaseCamp_PracticeWall_EventScript_Edda_2:
# 19 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_0, MSGBOX_YESNO
# 20 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq DrakeBaseCamp_PracticeWall_EventScript_Edda_8
# 25 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_2
# 26 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	closemessage
# 27 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	warpsilent MAP_DRAKE_BASE_CAMP_PRACTICE_WALL, 11, 23
# 28 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	waitstate
# 29 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	release
	end

DrakeBaseCamp_PracticeWall_EventScript_Edda_5:
# 33 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_3
# 34 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	release
	end

DrakeBaseCamp_PracticeWall_EventScript_Edda_8:
# 21 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_1
# 22 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	release
	end

DrakeBaseCamp_PracticeWall_EventScript_Edda_11:
# 38 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_4, MSGBOX_YESNO
	goto DrakeBaseCamp_PracticeWall_EventScript_Edda_10

DrakeBaseCamp_PracticeWall_EventScript_Edda_12:
# 40 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_5, MSGBOX_YESNO
	goto DrakeBaseCamp_PracticeWall_EventScript_Edda_10

DrakeBaseCamp_PracticeWall_EventScript_Edda_17:
# 45 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_7
# 46 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	release
	end

DrakeBaseCamp_PracticeWall_EventScript_Edda_20:
# 50 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_8
	goto DrakeBaseCamp_PracticeWall_EventScript_Edda_19

DrakeBaseCamp_PracticeWall_EventScript_Edda_23:
# 56 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	setvar VAR_0x8004, 1
	goto DrakeBaseCamp_PracticeWall_EventScript_Edda_22


DrakeBaseCamp_PracticeWall_EventScript_Finish::
# 65 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	lockall
# 66 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	specialvar VAR_RESULT, ClimbRace_Result
# 67 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq DrakeBaseCamp_PracticeWall_EventScript_Finish_2
# 70 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	playse SE_SUCCESS
# 71 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_1
# 72 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	waitse
# 73 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	goto_if_unset FLAG_TIKSI_RACE_WON, DrakeBaseCamp_PracticeWall_EventScript_Finish_5
# 81 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	goto_if_unset FLAG_TIKSI_RACE_RECORD, DrakeBaseCamp_PracticeWall_EventScript_Finish_6
DrakeBaseCamp_PracticeWall_EventScript_Finish_1:
# 91 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_5
# 92 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	closemessage
# 93 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	warpsilent MAP_DRAKE_BASE_CAMP_PRACTICE_WALL, 11, 23
# 94 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	waitstate
# 95 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	releaseall
	return

DrakeBaseCamp_PracticeWall_EventScript_Finish_2:
# 68 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_0
	goto DrakeBaseCamp_PracticeWall_EventScript_Finish_1

DrakeBaseCamp_PracticeWall_EventScript_Finish_5:
# 74 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_2
# 75 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	giveitem ITEM_RAZOR_CLAW
# 76 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq DrakeBaseCamp_PracticeWall_EventScript_Finish_9
# 79 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_3
	goto DrakeBaseCamp_PracticeWall_EventScript_Finish_1

DrakeBaseCamp_PracticeWall_EventScript_Finish_6:
# 82 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_4
# 83 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	giveitem ITEM_GOLD_BOTTLE_CAP
# 84 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq DrakeBaseCamp_PracticeWall_EventScript_Finish_12
# 87 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_3
	goto DrakeBaseCamp_PracticeWall_EventScript_Finish_1

DrakeBaseCamp_PracticeWall_EventScript_Finish_9:
# 77 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	setflag FLAG_TIKSI_RACE_WON
	goto DrakeBaseCamp_PracticeWall_EventScript_Finish_1

DrakeBaseCamp_PracticeWall_EventScript_Finish_12:
# 85 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	setflag FLAG_TIKSI_RACE_RECORD
	goto DrakeBaseCamp_PracticeWall_EventScript_Finish_1


DrakeBaseCamp_PracticeWall_EventScript_Sneasler::
# 99 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	lock
# 100 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	faceplayer
# 101 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	playmoncry SPECIES_SNEASLER, CRY_MODE_NORMAL
# 102 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	msgbox DrakeBaseCamp_PracticeWall_EventScript_Sneasler_Text_0
# 103 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	waitmoncry
# 104 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	release
	return


DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_0:
# 19 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: You're meant to be climbing,\n"
	.string "Outsider! Call it off?$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_1:
# 21 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Then go! The clock's running!$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_2:
# 25 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: Next time, then.$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_3:
# 33 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: This is the camp's practice wall,\n"
	.string "Outsider. Nobody climbs it without\l"
	.string "claws, and you haven't any.\p"
	.string "That's Bram's old Sneasler over there.\n"
	.string "He keeps the young ones at Ferrum\l"
	.string "Shrine.$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_4:
# 38 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: The two of you again? I'll count.$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_5:
# 40 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: She hasn't forgotten that you\n"
	.string "beat her, Outsider. This time she'll go\l"
	.string "all out. Race her?$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_6:
# 42 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: I keep the time on the practice\n"
	.string "wall. That's Bram's old Sneasler. Nobody\l"
	.string "has beaten her to the top since Bram\l"
	.string "was a boy.\p"
	.string "Race her up it, Outsider?$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_7:
# 45 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: She'll wait. She's good at waiting\n"
	.string "at the top.$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_8:
# 50 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: Look up before you climb. Not\n"
	.string "every ledge goes anywhere.$"

DrakeBaseCamp_PracticeWall_EventScript_Edda_Text_9:
# 52 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: Ready…$"

DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_0:
# 68 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda, from below: She was sitting up\n"
	.string "there a good while, Outsider!\p"
	.string "You took {STR_VAR_1} seconds. She\n"
	.string "took {STR_VAR_2}.$"

DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_1:
# 71 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda, from below: {STR_VAR_1}\n"
	.string "seconds! She took {STR_VAR_2}! You\l"
	.string "beat her, Outsider!$"

DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_2:
# 74 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: Bram said whoever beat her could\n"
	.string "have this. She doesn't need it.$"

DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_3:
# 79 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: No room? Then you'll have to beat\n"
	.string "her again.$"

DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_4:
# 82 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Edda: Nobody has ever seen her climb\n"
	.string "that fast, and you were faster. Here.\l"
	.string "The camp keeps this for a record.$"

DrakeBaseCamp_PracticeWall_EventScript_Finish_Text_5:
# 91 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "You climbed back down with the\n"
	.string "Sneasler.$"

DrakeBaseCamp_PracticeWall_EventScript_Sneasler_Text_0:
# 102 "data/maps/DrakeBaseCamp_PracticeWall/scripts.pory"
	.string "Bram's old Sneasler is looking up at the\n"
	.string "wall.$"
