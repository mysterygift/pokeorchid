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
	call DrakeBaseCamp_EventScript_SetHaru
# 11 "data/maps/DrakeBaseCamp/scripts.pory"
	end
# 12 "data/maps/DrakeBaseCamp/scripts.pory"

# 13 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_EventScript_Sign0::
# 14 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_Text_Sign0, MSGBOX_SIGN
# 15 "data/maps/DrakeBaseCamp/scripts.pory"
	end
# 16 "data/maps/DrakeBaseCamp/scripts.pory"

# 17 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_Text_Sign0:
# 18 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "DRAKE BASE CAMP\n"
# 19 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The last stop before MT. DRAKE.$"

DrakeBaseCamp_EventScript_TiksiNpc1::
# 26 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc1_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_TiksiNpc2::
# 30 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc2_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_TiksiNpc3::
# 34 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_TiksiNpc3_Text_0, MSGBOX_NPC
	return


DrakeBaseCamp_EventScript_Supplies::
# 39 "data/maps/DrakeBaseCamp/scripts.pory"
	lock
# 40 "data/maps/DrakeBaseCamp/scripts.pory"
	faceplayer
# 41 "data/maps/DrakeBaseCamp/scripts.pory"
	message DrakeBaseCamp_EventScript_Supplies_Text_0
# 42 "data/maps/DrakeBaseCamp/scripts.pory"
	waitmessage
# 43 "data/maps/DrakeBaseCamp/scripts.pory"
	pokemart DrakeBaseCamp_Mart_Supplies
# 44 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, DrakeBaseCamp_EventScript_Supplies_2
# 47 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Supplies_Text_2
DrakeBaseCamp_EventScript_Supplies_1:
# 49 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	return

DrakeBaseCamp_EventScript_Supplies_2:
# 45 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Supplies_Text_1
	goto DrakeBaseCamp_EventScript_Supplies_1


	.align 2
# 52 "data/maps/DrakeBaseCamp/scripts.pory"
DrakeBaseCamp_Mart_Supplies:
# 53 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_OLD_GATEAU
# 54 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_RAGE_CANDY_BAR
# 55 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_LAVA_COOKIE
# 56 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_MOOMOO_MILK
# 57 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_ENERGY_ROOT
# 58 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_REVIVAL_HERB
# 59 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_MAX_REPEL
# 60 "data/maps/DrakeBaseCamp/scripts.pory"
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_NONE

DrakeBaseCamp_EventScript_Board::
# 65 "data/maps/DrakeBaseCamp/scripts.pory"
	lockall
# 66 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Standing
# 67 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_GAVANI
	goto_if 1, DrakeBaseCamp_EventScript_Board_2
DrakeBaseCamp_EventScript_Board_1:
# 70 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Standing
# 71 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FERRUM
	goto_if 1, DrakeBaseCamp_EventScript_Board_5
DrakeBaseCamp_EventScript_Board_4:
# 74 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_3, DrakeBaseCamp_Text_Standing
# 75 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_REGOLIS
	goto_if 1, DrakeBaseCamp_EventScript_Board_8
DrakeBaseCamp_EventScript_Board_7:
# 78 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_0
# 79 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Standing
# 80 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_FRIGO
	goto_if 1, DrakeBaseCamp_EventScript_Board_11
DrakeBaseCamp_EventScript_Board_10:
# 83 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Standing
# 84 "data/maps/DrakeBaseCamp/scripts.pory"
	checktrainerflag TRAINER_GUARDIAN_DRAKE
	goto_if 1, DrakeBaseCamp_EventScript_Board_14
DrakeBaseCamp_EventScript_Board_13:
# 87 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_1
# 88 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TIKSI_RACE_RECORD, DrakeBaseCamp_EventScript_Board_17
# 90 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TIKSI_RACE_WON, DrakeBaseCamp_EventScript_Board_18
# 92 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TIKSI_LENT_SNEASLER, DrakeBaseCamp_EventScript_Board_19
DrakeBaseCamp_EventScript_Board_16:
# 95 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, DrakeBaseCamp_EventScript_Board_24
DrakeBaseCamp_EventScript_Board_23:
# 98 "data/maps/DrakeBaseCamp/scripts.pory"
	releaseall
	return

DrakeBaseCamp_EventScript_Board_2:
# 68 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_1

DrakeBaseCamp_EventScript_Board_5:
# 72 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_4

DrakeBaseCamp_EventScript_Board_8:
# 76 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_3, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_7

DrakeBaseCamp_EventScript_Board_11:
# 81 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_1, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_10

DrakeBaseCamp_EventScript_Board_14:
# 85 "data/maps/DrakeBaseCamp/scripts.pory"
	bufferstring STR_VAR_2, DrakeBaseCamp_Text_Beaten
	goto DrakeBaseCamp_EventScript_Board_13

DrakeBaseCamp_EventScript_Board_17:
# 89 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_2
	goto DrakeBaseCamp_EventScript_Board_16

DrakeBaseCamp_EventScript_Board_18:
# 91 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_3
	goto DrakeBaseCamp_EventScript_Board_16

DrakeBaseCamp_EventScript_Board_19:
# 93 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_4
	goto DrakeBaseCamp_EventScript_Board_16

DrakeBaseCamp_EventScript_Board_24:
# 96 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Board_Text_5
	goto DrakeBaseCamp_EventScript_Board_23


DrakeBaseCamp_EventScript_SetGuardian::
# 113 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_TEMP_11
# 114 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_TEMP_12
# 115 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, DrakeBaseCamp_EventScript_SetGuardian_2
# 118 "data/maps/DrakeBaseCamp/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 119 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_MON
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_5
# 119 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_THU
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_5
# 121 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_TUE
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_6
# 121 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_6
# 121 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_FRI
	goto_if_eq DrakeBaseCamp_EventScript_SetGuardian_6
DrakeBaseCamp_EventScript_SetGuardian_4:
	return

DrakeBaseCamp_EventScript_SetGuardian_2:
	return

DrakeBaseCamp_EventScript_SetGuardian_5:
# 120 "data/maps/DrakeBaseCamp/scripts.pory"
	clearflag FLAG_TEMP_11
	goto DrakeBaseCamp_EventScript_SetGuardian_4

DrakeBaseCamp_EventScript_SetGuardian_6:
# 122 "data/maps/DrakeBaseCamp/scripts.pory"
	clearflag FLAG_TEMP_12
	goto DrakeBaseCamp_EventScript_SetGuardian_4


DrakeBaseCamp_EventScript_GuardianCheck::
# 128 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianCheck_Text_0, MSGBOX_YESNO
# 129 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq DrakeBaseCamp_EventScript_GuardianCheck_2
# 134 "data/maps/DrakeBaseCamp/scripts.pory"
	special HasEnoughMonsForDoubleBattle
# 135 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS
	goto_if_ne DrakeBaseCamp_EventScript_GuardianCheck_5
	return

DrakeBaseCamp_EventScript_GuardianCheck_2:
# 130 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianCheck_Text_1
# 131 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	end

DrakeBaseCamp_EventScript_GuardianCheck_5:
# 136 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianCheck_Text_2
# 137 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	end


DrakeBaseCamp_EventScript_GuardianDone::
# 144 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianDone_Text_0
# 145 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	end


DrakeBaseCamp_EventScript_GuardianF::
# 150 "data/maps/DrakeBaseCamp/scripts.pory"
	lock
# 151 "data/maps/DrakeBaseCamp/scripts.pory"
	faceplayer
# 152 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_DAILY_GUARDIAN_REMATCH, DrakeBaseCamp_EventScript_GuardianF_2
DrakeBaseCamp_EventScript_GuardianF_1:
# 155 "data/maps/DrakeBaseCamp/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 156 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_MON
	goto_if_eq DrakeBaseCamp_EventScript_GuardianF_5
# 162 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianF_Text_1
# 163 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 164 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 165 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_FRIGO_AGAIN, DrakeBaseCamp_Text_SigneDefeat
DrakeBaseCamp_EventScript_GuardianF_4:
# 167 "data/maps/DrakeBaseCamp/scripts.pory"
	goto DrakeBaseCamp_EventScript_GuardianDone
	return

DrakeBaseCamp_EventScript_GuardianF_2:
# 153 "data/maps/DrakeBaseCamp/scripts.pory"
	goto DrakeBaseCamp_EventScript_GuardianDone
	goto DrakeBaseCamp_EventScript_GuardianF_1

DrakeBaseCamp_EventScript_GuardianF_5:
# 157 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianF_Text_0
# 158 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 159 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 160 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_GAVANI_AGAIN, DrakeBaseCamp_Text_InesDefeat
	goto DrakeBaseCamp_EventScript_GuardianF_4


DrakeBaseCamp_EventScript_GuardianM::
# 179 "data/maps/DrakeBaseCamp/scripts.pory"
	lock
# 180 "data/maps/DrakeBaseCamp/scripts.pory"
	faceplayer
# 181 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_DAILY_GUARDIAN_REMATCH, DrakeBaseCamp_EventScript_GuardianM_2
DrakeBaseCamp_EventScript_GuardianM_1:
# 184 "data/maps/DrakeBaseCamp/scripts.pory"
	specialvar VAR_RESULT, Script_GetDayOfWeek
# 185 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_TUE
	goto_if_eq DrakeBaseCamp_EventScript_GuardianM_5
# 190 "data/maps/DrakeBaseCamp/scripts.pory"
	compare VAR_RESULT, WEEKDAY_WED
	goto_if_eq DrakeBaseCamp_EventScript_GuardianM_6
# 196 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianM_Text_2
# 197 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 198 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 199 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_DRAKE_AGAIN, DrakeBaseCamp_Text_AlricDefeat
DrakeBaseCamp_EventScript_GuardianM_4:
# 201 "data/maps/DrakeBaseCamp/scripts.pory"
	goto DrakeBaseCamp_EventScript_GuardianDone
	return

DrakeBaseCamp_EventScript_GuardianM_2:
# 182 "data/maps/DrakeBaseCamp/scripts.pory"
	goto DrakeBaseCamp_EventScript_GuardianDone
	goto DrakeBaseCamp_EventScript_GuardianM_1

DrakeBaseCamp_EventScript_GuardianM_5:
# 186 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianM_Text_0
# 187 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 188 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 189 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_FERRUM_AGAIN, DrakeBaseCamp_Text_BramDefeat
	goto DrakeBaseCamp_EventScript_GuardianM_4

DrakeBaseCamp_EventScript_GuardianM_6:
# 191 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_GuardianM_Text_1
# 192 "data/maps/DrakeBaseCamp/scripts.pory"
	call DrakeBaseCamp_EventScript_GuardianCheck
# 193 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_DAILY_GUARDIAN_REMATCH
# 194 "data/maps/DrakeBaseCamp/scripts.pory"
	trainerbattle_no_intro TRAINER_GUARDIAN_REGOLIS_AGAIN, DrakeBaseCamp_Text_TomasDefeat
	goto DrakeBaseCamp_EventScript_GuardianM_4


DrakeBaseCamp_EventScript_SetHaru::
# 219 "data/maps/DrakeBaseCamp/scripts.pory"
	setflag FLAG_TEMP_13
# 220 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_TIKSI_HARU_CALLED, DrakeBaseCamp_EventScript_SetHaru_3
# 220 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_set FLAG_UBE_SILPH_IMPOSTOR_FLED, DrakeBaseCamp_EventScript_SetHaru_3
	return

DrakeBaseCamp_EventScript_SetHaru_1:
# 221 "data/maps/DrakeBaseCamp/scripts.pory"
	clearflag FLAG_TEMP_13
	return

DrakeBaseCamp_EventScript_SetHaru_2:
# 220 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_unset FLAG_HIDE_DRAKE_NORTH_GUARD, DrakeBaseCamp_EventScript_SetHaru_8
	return

DrakeBaseCamp_EventScript_SetHaru_3:
# 220 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_unset FLAG_TIKSI_TORRENT_PASS, DrakeBaseCamp_EventScript_SetHaru_2
	return

DrakeBaseCamp_EventScript_SetHaru_8:
# 220 "data/maps/DrakeBaseCamp/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, DrakeBaseCamp_EventScript_SetHaru_1
	return


DrakeBaseCamp_EventScript_Haru::
# 226 "data/maps/DrakeBaseCamp/scripts.pory"
	lock
# 227 "data/maps/DrakeBaseCamp/scripts.pory"
	faceplayer
# 228 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Haru_Text_0
# 229 "data/maps/DrakeBaseCamp/scripts.pory"
	msgbox DrakeBaseCamp_EventScript_Haru_Text_1
# 230 "data/maps/DrakeBaseCamp/scripts.pory"
	release
	return


DrakeBaseCamp_EventScript_TiksiNpc1_Text_0:
# 26 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The peak of Mt. Drake is said to be home\n"
	.string "to an ancient dragon Pokémon. Nobody's\l"
	.string "climbed high enough to check. Will you,\l"
	.string "Outsider?$"

DrakeBaseCamp_EventScript_TiksiNpc2_Text_0:
# 30 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Do you know the old stories, Outsider?\n"
	.string "They say this mountain was carved by\l"
	.string "beams of light from the maw of an\l"
	.string "ancient Pokémon.$"

DrakeBaseCamp_EventScript_TiksiNpc3_Text_0:
# 34 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Some others from over the water came\n"
	.string "through last week, all in blue, heading\l"
	.string "up the mountain. You've better manners\l"
	.string "than they had, Outsider.$"

DrakeBaseCamp_EventScript_Supplies_Text_0:
# 41 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Going up, Outsider? Then eat first. All\n"
	.string "of this came over the mountain on\l"
	.string "somebody's back.$"

DrakeBaseCamp_EventScript_Supplies_Text_1:
# 45 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "There's warm air coming out of the\n"
	.string "mountain, Outsider. Down in the first\l"
	.string "cave, north of the water, between the\l"
	.string "two tall stones. The floor's opened up.$"

DrakeBaseCamp_EventScript_Supplies_Text_2:
# 47 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Eat the gateau last. It doesn't go off.\n"
	.string "Nobody knows why.$"

DrakeBaseCamp_EventScript_Board_Text_0:
# 78 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "The Guardians, in chalk:\p"
	.string "Ines, Gavani Path:\n"
	.string "{STR_VAR_1}\p"
	.string "Bram, Ferrum Shrine:\n"
	.string "{STR_VAR_2}\p"
	.string "Tomas, Regolis Shrine:\n"
	.string "{STR_VAR_3}$"

DrakeBaseCamp_EventScript_Board_Text_1:
# 87 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Signe, Frigo Cave:\n"
	.string "{STR_VAR_1}\p"
	.string "Alric, Mt. Drake:\n"
	.string "{STR_VAR_2}$"

DrakeBaseCamp_EventScript_Board_Text_2:
# 89 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Practice wall, fastest:\n"
	.string "the Outsider, twice over$"

DrakeBaseCamp_EventScript_Board_Text_3:
# 91 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Practice wall, fastest:\n"
	.string "the Outsider$"

DrakeBaseCamp_EventScript_Board_Text_4:
# 93 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Practice wall, fastest:\n"
	.string "Bram's old Sneasler$"

DrakeBaseCamp_EventScript_Board_Text_5:
# 96 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Underneath, in new chalk:\p"
	.string "Who has the fire. Monday, Ines. Tuesday,\n"
	.string "Bram. Wednesday, Tomas. Thursday,\l"
	.string "Signe. Friday, Alric.\p"
	.string "Outsider welcome.$"

DrakeBaseCamp_EventScript_GuardianCheck_Text_0:
# 128 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Two against two, like the last time?$"

DrakeBaseCamp_EventScript_GuardianCheck_Text_1:
# 130 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "I'm here until sundown, Outsider.$"

DrakeBaseCamp_EventScript_GuardianCheck_Text_2:
# 136 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "You'll need two Pokémon fit to battle,\n"
	.string "Outsider. There's stew. Come back.$"

DrakeBaseCamp_EventScript_GuardianDone_Text_0:
# 144 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "That's enough for one day, Outsider.\n"
	.string "Somebody else has the fire tomorrow.$"

DrakeBaseCamp_EventScript_GuardianF_Text_0:
# 157 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Ines: Back again, Outsider? The storm\n"
	.string "hasn't got any gentler, and nor have I.$"

DrakeBaseCamp_EventScript_GuardianF_Text_1:
# 162 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Signe: It's too warm here. I'm only\n"
	.string "staying until my hands stop hurting.\l"
	.string "One battle.$"

DrakeBaseCamp_EventScript_GuardianM_Text_0:
# 186 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Bram: How's that Sneasler of mine?\n"
	.string "Eating you out of house and home? Let's\l"
	.string "see what it's taught you.$"

DrakeBaseCamp_EventScript_GuardianM_Text_1:
# 191 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Tomas: The sand's blown over my\n"
	.string "footprints twice since you were there,\l"
	.string "Outsider. I'd like to make some new\l"
	.string "ones.$"

DrakeBaseCamp_EventScript_GuardianM_Text_2:
# 196 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Alric: You went up that stair and you\n"
	.string "came down again. Nobody's done that in\l"
	.string "my time, Outsider. Show me how.$"

DrakeBaseCamp_EventScript_Haru_Text_0:
# 228 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Haru: {PLAYER}! I came on the first\n"
	.string "boat. Well, the first one that would\l"
	.string "take me.\p"
	.string "Silph's name is all over Tosa. Cable, and\n"
	.string "a machine nobody will explain, all\l"
	.string "shipped north with Team Torrent\l"
	.string "standing over it.\p"
	.string "And now they've shut Mt. Drake. Two on\n"
	.string "the lake inside, two on the cave on the\l"
	.string "north face. They won't let a Champion\l"
	.string "past either. I asked nicely. Twice.$"

DrakeBaseCamp_EventScript_Haru_Text_1:
# 229 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Haru: Silph's people say the man in the\n"
	.string "suit went out of the window, and north,\l"
	.string "into the snow.\p"
	.string "If anybody's carrying a Torrent pass,\n"
	.string "it's him. Find it, and I'll meet you at the\l"
	.string "cave on the north face.$"

DrakeBaseCamp_Text_Standing::
# 101 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "still standing$"

DrakeBaseCamp_Text_Beaten::
# 105 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "beaten by the Outsider$"

DrakeBaseCamp_Text_InesDefeat::
# 170 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Still standing. Still both of us.$"

DrakeBaseCamp_Text_SigneDefeat::
# 174 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "That did it. I can feel my fingers.$"

DrakeBaseCamp_Text_BramDefeat::
# 204 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "Ha! It never climbed like that for me.$"

DrakeBaseCamp_Text_TomasDefeat::
# 208 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "And there they go.$"

DrakeBaseCamp_Text_AlricDefeat::
# 212 "data/maps/DrakeBaseCamp/scripts.pory"
	.string "So that's how.$"
