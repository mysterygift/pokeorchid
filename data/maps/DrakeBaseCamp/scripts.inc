# 1 "data/maps/DrakeBaseCamp/scripts.pory"

# 2 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_MapScripts::
# 3 "data/maps/DrakeBaseCamp/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, DrakeBaseCamp_OnTransition
# 4 "data/maps/DrakeBaseCamp/scripts.pory"
	.byte 0
# 5 "data/maps/DrakeBaseCamp/scripts.pory"

# 6 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_OnTransition:
# 7 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_VISITED_DRAKE_BASE_CAMP
# 8 "data/maps/DrakeBaseCamp/scripts.pory"
	special ClimbRace_Cancel
# 9 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_SetGuardian
# 10 "data/maps/DrakeBaseCamp/scripts.pory"
	end
# 11 "data/maps/DrakeBaseCamp/scripts.pory"

# 12 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_EventScript_Sign0::
# 13 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_Text_Sign0, MSGBOX_SIGN
# 14 "data/maps/DrakeBaseCamp/scripts.pory"
	end
# 15 "data/maps/DrakeBaseCamp/scripts.pory"

# 16 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_Text_Sign0:
# 17 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "DRAKE BASE CAMP\n"
# 18 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The last stop before MT. DRAKE.$"

DrakeBaseCamp_EventScript_TiksiNpc1::
# 25 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc1_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_TiksiNpc2::
# 29 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc2_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_TiksiNpc3::
# 33 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc3_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_Supplies::
# 38 "data/maps/DrakeBaseCamp/scripts.pory"
	lock
# 39 "data/maps/DrakeBaseCamp/scripts.pory"
	faceplayer
# 40 "data/maps/DrakeBaseCamp/scripts.pory"
	message DrakeBaseCamp_EventScript_Supplies_Text_0
# 41 "data/maps/DrakeBaseCamp/scripts.pory"
	waitmessage
# 42 "data/maps/DrakeBaseCamp/scripts.pory"
	pokemart DrakeBaseCamp_Mart_Supplies
# 43 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, DrakeBaseCamp_EventScript_Supplies_2
# 46 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Supplies_Text_2
DrakeBaseCamp_EventScript_Supplies_1:
# 48 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	return

DrakeBaseCamp_EventScript_Supplies_2:
# 44 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Supplies_Text_1
	goto DrakeBaseCamp_EventScript_Supplies_1


	.align 2
# 51 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_Mart_Supplies:
# 52 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_OLD_GATEAU
# 53 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_RAGE_CANDY_BAR
# 54 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_LAVA_COOKIE
# 55 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_MOOMOO_MILK
# 56 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_ENERGY_ROOT
# 57 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_REVIVAL_HERB
# 58 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_MAX_REPEL
# 59 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_NONE

DrakeBaseCamp_EventScript_Board::
# 64 "data/maps/DrakeBaseCamp/scripts.pory"
	lockall
# 65 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Standing
# 66 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_GAVANI
	goto_if 1, DrakeBaseCamp_EventScript_Board_2
DrakeBaseCamp_EventScript_Board_1:
# 69 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Standing
# 70 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FERRUM
	goto_if 1, DrakeBaseCamp_EventScript_Board_5
DrakeBaseCamp_EventScript_Board_4:
# 73 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_3, DrakeBaseCamp_Text_Standing
# 74 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_REGOLIS
	goto_if 1, DrakeBaseCamp_EventScript_Board_8
DrakeBaseCamp_EventScript_Board_7:
# 77 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_0
# 78 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Standing
# 79 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FRIGO
	goto_if 1, DrakeBaseCamp_EventScript_Board_11
DrakeBaseCamp_EventScript_Board_10:
# 82 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Standing
# 83 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_DRAKE
	goto_if 1, DrakeBaseCamp_EventScript_Board_14
DrakeBaseCamp_EventScript_Board_13:
# 86 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_1
# 87 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TIKSI_RACE_RECORD, DrakeBaseCamp_EventScript_Board_17
# 89 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TIKSI_RACE_WON, DrakeBaseCamp_EventScript_Board_18
# 91 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TIKSI_LENT_SNEASLER, DrakeBaseCamp_EventScript_Board_19
DrakeBaseCamp_EventScript_Board_16:
# 94 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, DrakeBaseCamp_EventScript_Board_24
DrakeBaseCamp_EventScript_Board_23:
# 97 "data/maps/DrakeBaseCamp/scripts.pory"
	releaseall
	return

DrakeBaseCamp_EventScript_Board_2:
# 67 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_1

DrakeBaseCamp_EventScript_Board_5:
# 71 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_4

DrakeBaseCamp_EventScript_Board_8:
# 75 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_3, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_7

DrakeBaseCamp_EventScript_Board_11:
# 80 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_10

DrakeBaseCamp_EventScript_Board_14:
# 84 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_13

DrakeBaseCamp_EventScript_Board_17:
# 88 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_2
	goto DrakeBaseCamp_EventScript_Board_16

DrakeBaseCamp_EventScript_Board_18:
# 90 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_3
	goto DrakeBaseCamp_EventScript_Board_16

DrakeBaseCamp_EventScript_Board_19:
# 92 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_4
	goto DrakeBaseCamp_EventScript_Board_16

DrakeBaseCamp_EventScript_Board_24:
# 95 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_5
	goto DrakeBaseCamp_EventScript_Board_23


DrakeBaseCamp_EventScript_SetGuardian::
# 112 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_TEMP_11
# 113 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_TEMP_12
# 114 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, DrakeBaseCamp_EventScript_SetGuardian_2
# 117 "data/maps/DrakeBaseCamp/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 118 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_MON
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_5
# 118 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_THU
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_5
# 120 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_TUE
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_6
# 120 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_6
# 120 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_FRI
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_6
DrakeBaseCamp_EventScript_SetGuardian_4:
	return

DrakeBaseCamp_EventScript_SetGuardian_2:
	return

DrakeBaseCamp_EventScript_SetGuardian_5:
# 119 "data/maps/DrakeBaseCamp/scripts.pory"
	clearflag FLAG_TEMP_11
	goto DrakeBaseCamp_EventScript_SetGuardian_4

DrakeBaseCamp_EventScript_SetGuardian_6:
# 121 "data/maps/DrakeBaseCamp/scripts.pory"
	clearflag FLAG_TEMP_12
	goto DrakeBaseCamp_EventScript_SetGuardian_4


DrakeBaseCamp_EventScript_GuardianCheck::
# 127 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianCheck_Text_0, MSGBOX_YESNO
# 128 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq DrakeBaseCamp_EventScript_GuardianCheck_2
# 133 "data/maps/DrakeBaseCamp/scripts.pory"
	special HasEnoughMonsForDoubleBattle
# 134 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS
	goto_if_ne DrakeBaseCamp_EventScript_GuardianCheck_5
	return

DrakeBaseCamp_EventScript_GuardianCheck_2:
# 129 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianCheck_Text_1
# 130 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	end

DrakeBaseCamp_EventScript_GuardianCheck_5:
# 135 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianCheck_Text_2
# 136 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	end


DrakeBaseCamp_EventScript_GuardianDone::
# 143 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianDone_Text_0
# 144 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	end


DrakeBaseCamp_EventScript_GuardianF::
# 149 "data/maps/DrakeBaseCamp/scripts.pory"
	lock
# 150 "data/maps/DrakeBaseCamp/scripts.pory"
	faceplayer
# 151 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_DAILY_GUARDIAN_REMATCH, DrakeBaseCamp_EventScript_GuardianF_2
DrakeBaseCamp_EventScript_GuardianF_1:
# 154 "data/maps/DrakeBaseCamp/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 155 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_MON
	goto_if_eq DrakeBaseCamp_EventScript_GuardianF_5
# 161 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianF_Text_1
# 162 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 163 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 164 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_FRIGO_AGAIN, DrakeBaseCamp_Text_SigneDefeat
DrakeBaseCamp_EventScript_GuardianF_4:
# 166 "data/maps/DrakeBaseCamp/scripts.pory"
	goto DrakeBaseCamp_EventScript_GuardianDone
	return

DrakeBaseCamp_EventScript_GuardianF_2:
# 152 "data/maps/DrakeBaseCamp/scripts.pory"
	goto DrakeBaseCamp_EventScript_GuardianDone
	goto DrakeBaseCamp_EventScript_GuardianF_1

DrakeBaseCamp_EventScript_GuardianF_5:
# 156 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianF_Text_0
# 157 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 158 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 159 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_GAVANI_AGAIN, DrakeBaseCamp_Text_InesDefeat
	goto DrakeBaseCamp_EventScript_GuardianF_4


DrakeBaseCamp_EventScript_GuardianM::
# 178 "data/maps/DrakeBaseCamp/scripts.pory"
	lock
# 179 "data/maps/DrakeBaseCamp/scripts.pory"
	faceplayer
# 180 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_DAILY_GUARDIAN_REMATCH, DrakeBaseCamp_EventScript_GuardianM_2
DrakeBaseCamp_EventScript_GuardianM_1:
# 183 "data/maps/DrakeBaseCamp/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 184 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_TUE
	goto_if_eq DrakeBaseCamp_EventScript_GuardianM_5
# 189 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq DrakeBaseCamp_EventScript_GuardianM_6
# 195 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianM_Text_2
# 196 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 197 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 198 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_DRAKE_AGAIN, DrakeBaseCamp_Text_AlricDefeat
DrakeBaseCamp_EventScript_GuardianM_4:
# 200 "data/maps/DrakeBaseCamp/scripts.pory"
	goto DrakeBaseCamp_EventScript_GuardianDone
	return

DrakeBaseCamp_EventScript_GuardianM_2:
# 181 "data/maps/DrakeBaseCamp/scripts.pory"
	goto DrakeBaseCamp_EventScript_GuardianDone
	goto DrakeBaseCamp_EventScript_GuardianM_1

DrakeBaseCamp_EventScript_GuardianM_5:
# 185 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianM_Text_0
# 186 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 187 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 188 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_FERRUM_AGAIN, DrakeBaseCamp_Text_BramDefeat
	goto DrakeBaseCamp_EventScript_GuardianM_4

DrakeBaseCamp_EventScript_GuardianM_6:
# 190 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianM_Text_1
# 191 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 192 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 193 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_REGOLIS_AGAIN, DrakeBaseCamp_Text_TomasDefeat
	goto DrakeBaseCamp_EventScript_GuardianM_4


DrakeBaseCamp_EventScript_TiksiNpc1_Text_0:
# 25 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The peak of Mt. Drake is said to be home\n"
	.string "to an ancient dragon Pokémon. Nobody's\l"
	.string "climbed high enough to check. Will you,\l"
	.string "Outsider?$"

DrakeBaseCamp_EventScript_TiksiNpc2_Text_0:
# 29 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Do you know the old stories, Outsider?\n"
	.string "They say this mountain was carved by\l"
	.string "beams of light from the maw of an\l"
	.string "ancient Pokémon.$"

DrakeBaseCamp_EventScript_TiksiNpc3_Text_0:
# 33 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Some others from over the water came\n"
	.string "through last week, all in blue, heading\l"
	.string "up the mountain. You've better manners\l"
	.string "than they had, Outsider.$"

DrakeBaseCamp_EventScript_Supplies_Text_0:
# 40 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Going up, Outsider? Then eat first. All\n"
	.string "of this came over the mountain on\l"
	.string "somebody's back.$"

DrakeBaseCamp_EventScript_Supplies_Text_1:
# 44 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "There's warm air coming out of the\n"
	.string "mountain, Outsider. Down in the first\l"
	.string "cave, north of the water, between the\l"
	.string "two tall stones. The floor's opened up.$"

DrakeBaseCamp_EventScript_Supplies_Text_2:
# 46 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Eat the gateau last. It doesn't go off.\n"
	.string "Nobody knows why.$"

DrakeBaseCamp_EventScript_Board_Text_0:
# 77 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The Guardians, in chalk:\p"
	.string "Ines, Gavani Path:\n"
	.string "{STR_VAR_1}\p"
	.string "Bram, Ferrum Shrine:\n"
	.string "{STR_VAR_2}\p"
	.string "Tomas, Regolis Shrine:\n"
	.string "{STR_VAR_3}$"

DrakeBaseCamp_EventScript_Board_Text_1:
# 86 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Signe, Frigo Cave:\n"
	.string "{STR_VAR_1}\p"
	.string "Alric, Mt. Drake:\n"
	.string "{STR_VAR_2}$"

DrakeBaseCamp_EventScript_Board_Text_2:
# 88 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Practice wall, fastest:\n"
	.string "the Outsider, twice over$"

DrakeBaseCamp_EventScript_Board_Text_3:
# 90 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Practice wall, fastest:\n"
	.string "the Outsider$"

DrakeBaseCamp_EventScript_Board_Text_4:
# 92 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Practice wall, fastest:\n"
	.string "Bram's old Sneasler$"

DrakeBaseCamp_EventScript_Board_Text_5:
# 95 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Underneath, in new chalk:\p"
	.string "Who has the fire. Monday, Ines. Tuesday,\n"
	.string "Bram. Wednesday, Tomas. Thursday,\l"
	.string "Signe. Friday, Alric.\p"
	.string "Outsider welcome.$"

DrakeBaseCamp_EventScript_GuardianCheck_Text_0:
# 127 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Two against two, like the last time?$"

DrakeBaseCamp_EventScript_GuardianCheck_Text_1:
# 129 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "I'm here until sundown, Outsider.$"

DrakeBaseCamp_EventScript_GuardianCheck_Text_2:
# 135 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "You'll need two Pokémon fit to battle,\n"
	.string "Outsider. There's stew. Come back.$"

DrakeBaseCamp_EventScript_GuardianDone_Text_0:
# 143 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "That's enough for one day, Outsider.\n"
	.string "Somebody else has the fire tomorrow.$"

DrakeBaseCamp_EventScript_GuardianF_Text_0:
# 156 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Ines: Back again, Outsider? The storm\n"
	.string "hasn't got any gentler, and nor have I.$"

DrakeBaseCamp_EventScript_GuardianF_Text_1:
# 161 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Signe: It's too warm here. I'm only\n"
	.string "staying until my hands stop hurting.\l"
	.string "One battle.$"

DrakeBaseCamp_EventScript_GuardianM_Text_0:
# 185 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Bram: How's that Sneasler of mine?\n"
	.string "Eating you out of house and home? Let's\l"
	.string "see what it's taught you.$"

DrakeBaseCamp_EventScript_GuardianM_Text_1:
# 190 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Tomas: The sand's blown over my\n"
	.string "footprints twice since you were there,\l"
	.string "Outsider. I'd like to make some new\l"
	.string "ones.$"

DrakeBaseCamp_EventScript_GuardianM_Text_2:
# 195 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Alric: You went up that stair and you\n"
	.string "came down again. Nobody's done that in\l"
	.string "my time, Outsider. Show me how.$"

DrakeBaseCamp_Text_Standing::
# 100 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "still standing$"

DrakeBaseCamp_Text_Beaten::
# 104 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "beaten by the Outsider$"

DrakeBaseCamp_Text_InesDefeat::
# 169 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Still standing. Still both of us.$"

DrakeBaseCamp_Text_SigneDefeat::
# 173 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "That did it. I can feel my fingers.$"

DrakeBaseCamp_Text_BramDefeat::
# 203 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Ha! It never climbed like that for me.$"

DrakeBaseCamp_Text_TomasDefeat::
# 207 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "And there they go.$"

DrakeBaseCamp_Text_AlricDefeat::
# 211 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "So that's how.$"
