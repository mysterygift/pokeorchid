KantuFalls_MapScripts::
# 4 "data/maps/KantuFalls/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 9 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_TEMP_KANTU_HIDE_HARU_BATTLE
# 10 "data/maps/KantuFalls/scripts.pory"
	setvar VAR_TEMP_A, 0
KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 13 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_10
# 15 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_11
# 17 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_12
# 19 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_13
# 21 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_14
# 23 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_OPEN, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_15
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 6 "data/maps/KantuFalls/scripts.pory"
	clearflag FLAG_TEMP_KANTU_HIDE_HARU_BATTLE
# 7 "data/maps/KantuFalls/scripts.pory"
	setvar VAR_TEMP_A, 1
	goto KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 5 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_lt KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	goto KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_3

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 5 "data/maps/KantuFalls/scripts.pory"
	checktrainerflag TRAINER_HARU_KANTU_FALLS
	goto_if 0, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	goto KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_3

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_10:
# 14 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_PEGS
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_11:
# 16 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_DIGGING
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_12:
# 18 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_BUILDING
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_13:
# 20 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_WARM_RIVER
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_14:
# 22 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_STOPPED
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_15:
# 24 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_CENTRE
	return


KantuFalls_EventScript_PlaceholderSign::
# 30 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_OldWoman::
# 35 "data/maps/KantuFalls/scripts.pory"
	lock
# 36 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 37 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 38 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_OldWoman_3
# 39 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_OldWoman_3
# 41 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_OldWoman_4
# 43 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, KantuFalls_EventScript_OldWoman_5
# 44 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_OPEN, KantuFalls_EventScript_OldWoman_5
# 47 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_OldWoman_Text_3
KantuFalls_EventScript_OldWoman_1:
# 49 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_OldWoman_3:
# 40 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_OldWoman_Text_0
	goto KantuFalls_EventScript_OldWoman_1

KantuFalls_EventScript_OldWoman_4:
# 42 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_OldWoman_Text_1
	goto KantuFalls_EventScript_OldWoman_1

KantuFalls_EventScript_OldWoman_5:
# 45 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_OldWoman_Text_2
	goto KantuFalls_EventScript_OldWoman_1


KantuFalls_EventScript_Boy::
# 53 "data/maps/KantuFalls/scripts.pory"
	lock
# 54 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 55 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Boy_2
# 57 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq KantuFalls_EventScript_Boy_3
# 60 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Boy_Text_2
KantuFalls_EventScript_Boy_1:
# 62 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Boy_2:
# 56 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Boy_Text_0
	goto KantuFalls_EventScript_Boy_1

KantuFalls_EventScript_Boy_3:
# 58 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Boy_Text_1
	goto KantuFalls_EventScript_Boy_1


KantuFalls_EventScript_Walker::
# 66 "data/maps/KantuFalls/scripts.pory"
	lock
# 67 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 68 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_Walker_4
KantuFalls_EventScript_Walker_3:
# 71 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Walker_Text_1
KantuFalls_EventScript_Walker_1:
# 73 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Walker_2:
# 69 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Walker_Text_0
	goto KantuFalls_EventScript_Walker_1

KantuFalls_EventScript_Walker_4:
# 68 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_Walker_2
	goto KantuFalls_EventScript_Walker_3


KantuFalls_EventScript_Expert::
# 77 "data/maps/KantuFalls/scripts.pory"
	lock
# 78 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 79 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 80 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Expert_3
# 81 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Expert_3
# 82 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Expert_3
# 83 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_Expert_3
# 85 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, KantuFalls_EventScript_Expert_4
# 86 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_OPEN, KantuFalls_EventScript_Expert_4
# 89 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_2
KantuFalls_EventScript_Expert_1:
# 91 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Expert_3:
# 84 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_0
	goto KantuFalls_EventScript_Expert_1

KantuFalls_EventScript_Expert_4:
# 87 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_1
	goto KantuFalls_EventScript_Expert_1


KantuFalls_EventScript_Learner::
# 95 "data/maps/KantuFalls/scripts.pory"
	lock
# 96 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 97 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Learner_2
# 100 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Learner_Text_1
KantuFalls_EventScript_Learner_1:
# 102 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Learner_2:
# 98 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Learner_Text_0
	goto KantuFalls_EventScript_Learner_1


KantuFalls_EventScript_SwimmerF::
# 106 "data/maps/KantuFalls/scripts.pory"
	lock
# 107 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 108 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_SwimmerF_4
KantuFalls_EventScript_SwimmerF_3:
# 111 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerF_Text_1
KantuFalls_EventScript_SwimmerF_1:
# 113 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SwimmerF_2:
# 109 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerF_Text_0
	goto KantuFalls_EventScript_SwimmerF_1

KantuFalls_EventScript_SwimmerF_4:
# 108 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_SwimmerF_2
	goto KantuFalls_EventScript_SwimmerF_3


KantuFalls_EventScript_SwimmerM::
# 117 "data/maps/KantuFalls/scripts.pory"
	lock
# 118 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 119 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_SwimmerM_2
# 122 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerM_Text_1
KantuFalls_EventScript_SwimmerM_1:
# 124 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SwimmerM_2:
# 120 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerM_Text_0
	goto KantuFalls_EventScript_SwimmerM_1


KantuFalls_EventScript_SageBelow::
# 128 "data/maps/KantuFalls/scripts.pory"
	lock
# 129 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 130 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_SageBelow_4
KantuFalls_EventScript_SageBelow_3:
# 133 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SageBelow_Text_1
KantuFalls_EventScript_SageBelow_1:
# 135 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SageBelow_2:
# 131 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SageBelow_Text_0
	goto KantuFalls_EventScript_SageBelow_1

KantuFalls_EventScript_SageBelow_4:
# 130 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_SageBelow_2
	goto KantuFalls_EventScript_SageBelow_3


KantuFalls_EventScript_Sage::
# 140 "data/maps/KantuFalls/scripts.pory"
	lock
# 141 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 142 "data/maps/KantuFalls/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_Sage_3
KantuFalls_EventScript_Sage_1:
# 164 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_Sage_9
KantuFalls_EventScript_Sage_6:
# 178 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Sage_18
# 181 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_15
KantuFalls_EventScript_Sage_17:
# 183 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Sage_2:
# 143 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Sage_14
# 151 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_6
KantuFalls_EventScript_Sage_13:
# 153 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_7
# 154 "data/maps/KantuFalls/scripts.pory"
	giveitem ITEM_HM_WATERFALL
# 155 "data/maps/KantuFalls/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq KantuFalls_EventScript_Sage_25
# 160 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_RECEIVED_HM_WATERFALL
# 161 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_9
	goto KantuFalls_EventScript_Sage_1

KantuFalls_EventScript_Sage_3:
# 142 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_ge KantuFalls_EventScript_Sage_2
	goto KantuFalls_EventScript_Sage_1

KantuFalls_EventScript_Sage_7:
# 165 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_10
# 166 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_11
# 167 "data/maps/KantuFalls/scripts.pory"
	giveitem ITEM_NEVER_MELT_ICE
# 168 "data/maps/KantuFalls/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq KantuFalls_EventScript_Sage_22
# 173 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_KANTU_SAGE_NEVER_MELT_ICE
# 174 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_13
# 175 "data/maps/KantuFalls/scripts.pory"
	release
	end

KantuFalls_EventScript_Sage_8:
# 164 "data/maps/KantuFalls/scripts.pory"
	goto_if_unset FLAG_KANTU_SAGE_NEVER_MELT_ICE, KantuFalls_EventScript_Sage_7
	goto KantuFalls_EventScript_Sage_6

KantuFalls_EventScript_Sage_9:
# 164 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_KANTU_COURTNEY_DEFEATED, KantuFalls_EventScript_Sage_8
	goto KantuFalls_EventScript_Sage_6

KantuFalls_EventScript_Sage_14:
# 144 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_0
# 145 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_1
# 146 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_2
# 147 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_3
# 148 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_4
# 149 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_5
	goto KantuFalls_EventScript_Sage_13

KantuFalls_EventScript_Sage_18:
# 179 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_14
	goto KantuFalls_EventScript_Sage_17

KantuFalls_EventScript_Sage_22:
# 169 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_12
# 170 "data/maps/KantuFalls/scripts.pory"
	release
	end

KantuFalls_EventScript_Sage_25:
# 156 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_8
# 157 "data/maps/KantuFalls/scripts.pory"
	release
	end


KantuFalls_EventScript_MeruCall::
# 189 "data/maps/KantuFalls/scripts.pory"
	lockall
# 190 "data/maps/KantuFalls/scripts.pory"
	playse SE_POKENAV_CALL
# 191 "data/maps/KantuFalls/scripts.pory"
	waitse
# 192 "data/maps/KantuFalls/scripts.pory"
	pokenavcall KantuFalls_EventScript_MeruCall_Text_0
# 193 "data/maps/KantuFalls/scripts.pory"
	waitmessage
# 194 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 195 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruRoadNorth::
# 200 "data/maps/KantuFalls/scripts.pory"
	lockall
# 201 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruRoadNorth_Movement_0
# 202 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 203 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 204 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 205 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruRoadSouth::
# 209 "data/maps/KantuFalls/scripts.pory"
	lockall
# 210 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruRoadSouth_Movement_0
# 211 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 212 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 213 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 214 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruPoolside::
# 219 "data/maps/KantuFalls/scripts.pory"
	lockall
# 220 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruPoolside_Movement_0
# 221 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 222 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 223 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 224 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruAsks::
# 228 "data/maps/KantuFalls/scripts.pory"
	setvar VAR_TEMP_E, 0
# 229 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_KANTU_FALLS_HARU_SEEN
# 230 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_0
# 231 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_1
# 232 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_HaruAsks_2
# 235 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_3
KantuFalls_EventScript_HaruAsks_1:
# 237 "data/maps/KantuFalls/scripts.pory"
	closemessage
	return

KantuFalls_EventScript_HaruAsks_2:
# 233 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_2
	goto KantuFalls_EventScript_HaruAsks_1


KantuFalls_EventScript_Haru::
# 242 "data/maps/KantuFalls/scripts.pory"
	lock
# 243 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 244 "data/maps/KantuFalls/scripts.pory"
	goto_if_unset FLAG_KANTU_FALLS_HARU_SEEN, KantuFalls_EventScript_Haru_2
# 246 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_Haru_3
# 249 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Haru_Text_1
KantuFalls_EventScript_Haru_1:
# 251 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Haru_2:
# 245 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
	goto KantuFalls_EventScript_Haru_1

KantuFalls_EventScript_Haru_3:
# 247 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Haru_Text_0
	goto KantuFalls_EventScript_Haru_1


KantuFalls_EventScript_Board::
# 256 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Board_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_Official::
# 260 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Official_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_Surveyor::
# 264 "data/maps/KantuFalls/scripts.pory"
	lock
# 265 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 266 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq KantuFalls_EventScript_Surveyor_2
# 269 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Surveyor_Text_1
KantuFalls_EventScript_Surveyor_1:
# 271 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Surveyor_2:
# 267 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Surveyor_Text_0
	goto KantuFalls_EventScript_Surveyor_1


KantuFalls_EventScript_Counter::
# 276 "data/maps/KantuFalls/scripts.pory"
	lock
# 277 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 278 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 279 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Counter_3
# 281 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Counter_4
# 283 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_Counter_5
# 286 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_3
KantuFalls_EventScript_Counter_1:
# 288 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Counter_3:
# 280 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_0
	goto KantuFalls_EventScript_Counter_1

KantuFalls_EventScript_Counter_4:
# 282 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_1
	goto KantuFalls_EventScript_Counter_1

KantuFalls_EventScript_Counter_5:
# 284 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_2
	goto KantuFalls_EventScript_Counter_1


KantuFalls_EventScript_Hiker::
# 292 "data/maps/KantuFalls/scripts.pory"
	lock
# 293 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 294 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq KantuFalls_EventScript_Hiker_2
# 297 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Hiker_Text_1
KantuFalls_EventScript_Hiker_1:
# 299 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Hiker_2:
# 295 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Hiker_Text_0
	goto KantuFalls_EventScript_Hiker_1


KantuFalls_EventScript_Worker1::
# 303 "data/maps/KantuFalls/scripts.pory"
	lock
# 304 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 305 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 306 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Worker1_3
# 308 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Worker1_4
# 310 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Worker1_5
# 313 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_3
KantuFalls_EventScript_Worker1_1:
# 315 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker1_3:
# 307 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_0
	goto KantuFalls_EventScript_Worker1_1

KantuFalls_EventScript_Worker1_4:
# 309 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_1
	goto KantuFalls_EventScript_Worker1_1

KantuFalls_EventScript_Worker1_5:
# 311 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_2
	goto KantuFalls_EventScript_Worker1_1


KantuFalls_EventScript_Worker2::
# 319 "data/maps/KantuFalls/scripts.pory"
	lock
# 320 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 321 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 322 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Worker2_3
# 324 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Worker2_4
# 327 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_2
KantuFalls_EventScript_Worker2_1:
# 329 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker2_3:
# 323 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_0
	goto KantuFalls_EventScript_Worker2_1

KantuFalls_EventScript_Worker2_4:
# 325 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_1
	goto KantuFalls_EventScript_Worker2_1


KantuFalls_EventScript_Worker3::
# 333 "data/maps/KantuFalls/scripts.pory"
	lock
# 334 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 335 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq KantuFalls_EventScript_Worker3_2
# 338 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker3_Text_1
KantuFalls_EventScript_Worker3_1:
# 340 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker3_2:
# 336 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker3_Text_0
	goto KantuFalls_EventScript_Worker3_1


KantuFalls_EventScript_Ranger::
# 344 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Ranger_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_SiteSign::
# 349 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq KantuFalls_EventScript_SiteSign_1
	return

KantuFalls_EventScript_SiteSign_1:
# 350 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SiteSign_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_MapBoard::
# 355 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq KantuFalls_EventScript_MapBoard_1
	return

KantuFalls_EventScript_MapBoard_1:
# 356 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_MapBoard_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_Door::
# 362 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_ge KantuFalls_EventScript_Door_2
	return

KantuFalls_EventScript_Door_1:
# 363 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Door_Text_0, MSGBOX_SIGN
	return

KantuFalls_EventScript_Door_2:
# 362 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_lt KantuFalls_EventScript_Door_1
	return


KantuFalls_EventScript_CentreRanger::
# 369 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreRanger_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreBoy::
# 373 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreGirl::
# 377 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreGirl_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreParent::
# 381 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreParent_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreLittleBoy::
# 385 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreLittleBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentrePicnicker::
# 389 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentrePicnicker_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreCamper::
# 393 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreCamper_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_Rosli::
# 397 "data/maps/KantuFalls/scripts.pory"
	trainerbattle_single TRAINER_ROSLI_KANTU, KantuFalls_Text_RosliIntro, KantuFalls_Text_RosliDefeat
# 398 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Rosli_Text_0, MSGBOX_AUTOCLOSE
	end


KantuFalls_EventScript_Darren::
# 411 "data/maps/KantuFalls/scripts.pory"
	trainerbattle_single TRAINER_DARREN_KANTU, KantuFalls_Text_DarrenIntro, KantuFalls_Text_DarrenDefeat
# 412 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Darren_Text_0, MSGBOX_AUTOCLOSE
	end


KantuFalls_EventScript_Aishah::
# 425 "data/maps/KantuFalls/scripts.pory"
	trainerbattle_single TRAINER_AISHAH_KANTU, KantuFalls_Text_AishahIntro, KantuFalls_Text_AishahDefeat
# 426 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Aishah_Text_0, MSGBOX_AUTOCLOSE
	end


KantuFalls_EventScript_JunWei::
# 439 "data/maps/KantuFalls/scripts.pory"
	trainerbattle_single TRAINER_JUN_WEI_KANTU, KantuFalls_Text_JunWeiIntro, KantuFalls_Text_JunWeiDefeat
# 440 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_JunWei_Text_0, MSGBOX_AUTOCLOSE
	end


KantuFalls_EventScript_HaruIsletNorth::
# 455 "data/maps/KantuFalls/scripts.pory"
	lockall
# 456 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_0
# 457 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 458 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_1
# 459 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 460 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 461 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruIsletNorth_Text_0
# 462 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 463 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_2
# 464 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 465 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruHarmony
# 466 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_3
# 467 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 468 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruBattle
# 469 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_4
# 470 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 471 "data/maps/KantuFalls/scripts.pory"
	removeobject LOCALID_KANTU_FALLS_HARU_ISLET
# 472 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruIsletMiddle::
# 476 "data/maps/KantuFalls/scripts.pory"
	lockall
# 477 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_0
# 478 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 479 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_3
# 480 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 481 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 482 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruIsletNorth_Text_0
# 483 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 484 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_2
# 485 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 486 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruHarmony
# 487 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_3
# 488 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 489 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruBattle
# 490 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletMiddle_Movement_0
# 491 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 492 "data/maps/KantuFalls/scripts.pory"
	removeobject LOCALID_KANTU_FALLS_HARU_ISLET
# 493 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruIsletSouth::
# 497 "data/maps/KantuFalls/scripts.pory"
	lockall
# 498 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_0
# 499 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 500 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletSouth_Movement_0
# 501 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 502 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 503 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruIsletNorth_Text_0
# 504 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 505 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_2
# 506 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 507 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruHarmony
# 508 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_3
# 509 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 510 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruBattle
# 511 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletSouth_Movement_1
# 512 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 513 "data/maps/KantuFalls/scripts.pory"
	removeobject LOCALID_KANTU_FALLS_HARU_ISLET
# 514 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruIsletBridge::
# 518 "data/maps/KantuFalls/scripts.pory"
	lockall
# 519 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletBridge_Movement_0
# 520 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 521 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletBridge_Movement_1
# 522 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 523 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 524 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruIsletNorth_Text_0
# 525 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 526 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_2
# 527 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 528 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruHarmony
# 529 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletBridge_Movement_2
# 530 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 531 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruBattle
# 532 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletBridge_Movement_3
# 533 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 534 "data/maps/KantuFalls/scripts.pory"
	removeobject LOCALID_KANTU_FALLS_HARU_ISLET
# 535 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruIsletCrossing::
# 539 "data/maps/KantuFalls/scripts.pory"
	lockall
# 540 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletCrossing_Movement_0
# 541 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 542 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_PLAYER, KantuFalls_EventScript_HaruIsletNorth_Movement_3
# 543 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 544 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletCrossing_Movement_1
# 545 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 546 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_SOUTH
# 547 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruIsletNorth_Text_0
# 548 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 549 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletNorth_Movement_2
# 550 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 551 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruHarmony
# 552 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletCrossing_Movement_2
# 553 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 554 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruBattle
# 555 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU_ISLET, KantuFalls_EventScript_HaruIsletCrossing_Movement_3
# 556 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 557 "data/maps/KantuFalls/scripts.pory"
	removeobject LOCALID_KANTU_FALLS_HARU_ISLET
# 558 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruIslet::
# 564 "data/maps/KantuFalls/scripts.pory"
	lock
# 565 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 566 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruIsletNorth_Text_0
# 567 "data/maps/KantuFalls/scripts.pory"
	release
	return


KantuFalls_EventScript_HaruHarmony::
# 571 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruHarmony_Text_0
# 572 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 573 "data/maps/KantuFalls/scripts.pory"
	delay 48
	return


KantuFalls_EventScript_HaruBattle::
# 578 "data/maps/KantuFalls/scripts.pory"
	setvar VAR_TEMP_A, 0
# 579 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruBattle_Text_0
# 580 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 581 "data/maps/KantuFalls/scripts.pory"
	trainerbattle_no_intro TRAINER_HARU_KANTU_FALLS, KantuFalls_Text_HaruIsletDefeat
# 582 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruBattle_Text_1
# 583 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruBattle_Text_2
# 584 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruBattle_Text_3
# 585 "data/maps/KantuFalls/scripts.pory"
	closemessage
	return


# 201 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruRoadNorth_Movement_0:
# 201 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 201 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 201 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 201 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 210 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruRoadSouth_Movement_0:
# 210 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 210 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 210 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 220 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruPoolside_Movement_0:
# 220 "data/maps/KantuFalls/scripts.pory"
	face_left
# 220 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
	step_end

# 456 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletNorth_Movement_0:
# 456 "data/maps/KantuFalls/scripts.pory"
	face_right
# 456 "data/maps/KantuFalls/scripts.pory"
	delay_16
# 456 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 456 "data/maps/KantuFalls/scripts.pory"
	delay_16
	step_end

# 458 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletNorth_Movement_1:
# 458 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 458 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 458 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 463 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletNorth_Movement_2:
# 463 "data/maps/KantuFalls/scripts.pory"
	face_left
# 463 "data/maps/KantuFalls/scripts.pory"
	delay_16
# 463 "data/maps/KantuFalls/scripts.pory"
	walk_left
	step_end

# 466 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletNorth_Movement_3:
# 466 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 469 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletNorth_Movement_4:
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 469 "data/maps/KantuFalls/scripts.pory"
	walk_up
	step_end

# 490 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletMiddle_Movement_0:
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 490 "data/maps/KantuFalls/scripts.pory"
	walk_up
	step_end

# 500 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletSouth_Movement_0:
# 500 "data/maps/KantuFalls/scripts.pory"
	walk_down
# 500 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 511 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletSouth_Movement_1:
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 511 "data/maps/KantuFalls/scripts.pory"
	walk_up
	step_end

# 519 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletBridge_Movement_0:
# 519 "data/maps/KantuFalls/scripts.pory"
	face_down
# 519 "data/maps/KantuFalls/scripts.pory"
	delay_16
# 519 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 519 "data/maps/KantuFalls/scripts.pory"
	delay_16
	step_end

# 521 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletBridge_Movement_1:
# 521 "data/maps/KantuFalls/scripts.pory"
	walk_down
# 521 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 521 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 521 "data/maps/KantuFalls/scripts.pory"
	face_down
	step_end

# 529 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletBridge_Movement_2:
# 529 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 529 "data/maps/KantuFalls/scripts.pory"
	face_down
	step_end

# 532 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletBridge_Movement_3:
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 532 "data/maps/KantuFalls/scripts.pory"
	walk_up
	step_end

# 540 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletCrossing_Movement_0:
# 540 "data/maps/KantuFalls/scripts.pory"
	face_left
# 540 "data/maps/KantuFalls/scripts.pory"
	delay_16
# 540 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 540 "data/maps/KantuFalls/scripts.pory"
	delay_16
	step_end

# 544 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletCrossing_Movement_1:
# 544 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 544 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 544 "data/maps/KantuFalls/scripts.pory"
	face_up
	step_end

# 552 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletCrossing_Movement_2:
# 552 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 552 "data/maps/KantuFalls/scripts.pory"
	face_up
	step_end

# 555 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruIsletCrossing_Movement_3:
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_left
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 555 "data/maps/KantuFalls/scripts.pory"
	walk_up
	step_end

KantuFalls_EventScript_PlaceholderSign_Text_0:
# 30 "data/maps/KantuFalls/scripts.pory"
	.string "Kantu Falls: a beautiful series of\n"
	.string "waterfalls near Faber Town. Locals come\l"
	.string "once or twice a year to bathe in the\l"
	.string "mineral-rich waters. Placeholder map.$"

KantuFalls_EventScript_OldWoman_Text_0:
# 40 "data/maps/KantuFalls/scripts.pory"
	.string "They promised not to touch the pools. I\n"
	.string "come and count them.$"

KantuFalls_EventScript_OldWoman_Text_1:
# 42 "data/maps/KantuFalls/scripts.pory"
	.string "The water's warm, and nobody has lit a\n"
	.string "fire. I don't like it at all.$"

KantuFalls_EventScript_OldWoman_Text_2:
# 45 "data/maps/KantuFalls/scripts.pory"
	.string "It's cold again! That's how you know it's\n"
	.string "the right water.$"

KantuFalls_EventScript_OldWoman_Text_3:
# 47 "data/maps/KantuFalls/scripts.pory"
	.string "Once or twice a year, the people of\n"
	.string "Faber Town come to bathe in the falls.\p"
	.string "The water's full of minerals.$"

KantuFalls_EventScript_Boy_Text_0:
# 56 "data/maps/KantuFalls/scripts.pory"
	.string "It's WARM! It's never been warm! This is\n"
	.string "the best day ever!$"

KantuFalls_EventScript_Boy_Text_1:
# 58 "data/maps/KantuFalls/scripts.pory"
	.string "It's FREEZING again! Who turned the\n"
	.string "river back off?\p"
	.string "I want a word with them!$"

KantuFalls_EventScript_Boy_Text_2:
# 60 "data/maps/KantuFalls/scripts.pory"
	.string "Brrr! The water's freezing… but I feel\n"
	.string "ten years younger!$"

KantuFalls_EventScript_Walker_Text_0:
# 69 "data/maps/KantuFalls/scripts.pory"
	.string "There's enough water here for all of us.\n"
	.string "I signed for the plant.$"

KantuFalls_EventScript_Walker_Text_1:
# 71 "data/maps/KantuFalls/scripts.pory"
	.string "I always count the steps to the Peak.\n"
	.string "I've never got the same answer twice.$"

KantuFalls_EventScript_Expert_Text_0:
# 84 "data/maps/KantuFalls/scripts.pory"
	.string "The temple was here first. So was the\n"
	.string "water. We'll all have to share.$"

KantuFalls_EventScript_Expert_Text_1:
# 87 "data/maps/KantuFalls/scripts.pory"
	.string "The temple was here first, and it looks\n"
	.string "as if it'll be here last, too.$"

KantuFalls_EventScript_Expert_Text_2:
# 89 "data/maps/KantuFalls/scripts.pory"
	.string "I come to the temple for the quiet. I\n"
	.string "stay for the sound of the water.$"

KantuFalls_EventScript_Learner_Text_0:
# 98 "data/maps/KantuFalls/scripts.pory"
	.string "It's like a bath! And nobody's made me\n"
	.string "wash my ears!$"

KantuFalls_EventScript_Learner_Text_1:
# 100 "data/maps/KantuFalls/scripts.pory"
	.string "I'm learning to float! I'm already good\n"
	.string "at the sinking part.$"

KantuFalls_EventScript_SwimmerF_Text_0:
# 109 "data/maps/KantuFalls/scripts.pory"
	.string "I swim here because nobody has built\n"
	.string "anything here. I signed against it.$"

KantuFalls_EventScript_SwimmerF_Text_1:
# 111 "data/maps/KantuFalls/scripts.pory"
	.string "The falls do all the work. I just lie back\n"
	.string "and listen.$"

KantuFalls_EventScript_SwimmerM_Text_0:
# 120 "data/maps/KantuFalls/scripts.pory"
	.string "The current's much stronger this week.\n"
	.string "I'm swimming up, and I'm going down.$"

KantuFalls_EventScript_SwimmerM_Text_1:
# 122 "data/maps/KantuFalls/scripts.pory"
	.string "I've been up and down this pool all\n"
	.string "morning. I'm no closer to the sea.$"

KantuFalls_EventScript_SageBelow_Text_0:
# 131 "data/maps/KantuFalls/scripts.pory"
	.string "People ask me which side the falls are\n"
	.string "on. The falls are on their way down.$"

KantuFalls_EventScript_SageBelow_Text_1:
# 133 "data/maps/KantuFalls/scripts.pory"
	.string "The falls have never hurried, and\n"
	.string "they've never been late.$"

KantuFalls_EventScript_Sage_Text_0:
# 144 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: So you are {PLAYER}. They speak\n"
	.string "of you in every town in Tosa.$"

KantuFalls_EventScript_Sage_Text_1:
# 145 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Seven Leaders have trusted you\n"
	.string "with a Badge. That is no small thing.$"

KantuFalls_EventScript_Sage_Text_2:
# 146 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: I have been watching your\n"
	.string "Pokémon. They trust you completely.$"

KantuFalls_EventScript_Sage_Text_3:
# 147 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Nobody can be given that kind of\n"
	.string "trust. You have earned it.$"

KantuFalls_EventScript_Sage_Text_4:
# 148 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: This river is cold. It has been\n"
	.string "cold since before there was a temple.$"

KantuFalls_EventScript_Sage_Text_5:
# 149 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: It has always come down to us,\n"
	.string "and now somebody must go up.$"

KantuFalls_EventScript_Sage_Text_6:
# 151 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: You went up to the Peak without\n"
	.string "this. The river must have carried you.$"

KantuFalls_EventScript_Sage_Text_7:
# 153 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: My teacher gave me this, and I\n"
	.string "would like you to have it.$"

KantuFalls_EventScript_Sage_Text_8:
# 156 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Your bag is full. The river and I\n"
	.string "can wait.$"

KantuFalls_EventScript_Sage_Text_9:
# 161 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: With Waterfall, your Pokémon can\n"
	.string "climb as the river falls.$"

KantuFalls_EventScript_Sage_Text_10:
# 165 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: The river is cold again. You went\n"
	.string "up, and you came back down.$"

KantuFalls_EventScript_Sage_Text_11:
# 166 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: This came down the falls when my\n"
	.string "teacher was young.\p"
	.string "Sage: It has never melted. Please take\n"
	.string "it.$"

KantuFalls_EventScript_Sage_Text_12:
# 169 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Your bag is full. The ice will keep.$"

KantuFalls_EventScript_Sage_Text_13:
# 174 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: The mountain is keeping its ice.\n"
	.string "That is all the river ever wanted.$"

KantuFalls_EventScript_Sage_Text_14:
# 179 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Follow the water up. It starts in\n"
	.string "a cave, under the ice.$"

KantuFalls_EventScript_Sage_Text_15:
# 181 "data/maps/KantuFalls/scripts.pory"
	.string "This is the quietest of the pools. Even\n"
	.string "the water seems to whisper.$"

KantuFalls_EventScript_MeruCall_Text_0:
# 192 "data/maps/KantuFalls/scripts.pory"
	.string "Meru: Is that {PLAYER}? It's Meru,\n"
	.string "from Faber. The river's gone warm.\p"
	.string "Meru: It's up to the second step as\n"
	.string "well, and it hasn't rained for weeks.\p"
	.string "Meru: Everybody's thrilled, but I'm not.\n"
	.string "That's the mountain coming down.\p"
	.string "Meru: Please go to Kantu Falls. There's\n"
	.string "a sage there who wants to meet you.$"

KantuFalls_EventScript_HaruAsks_Text_0:
# 230 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: {PLAYER}! I've just seen the\n"
	.string "woman with the gauge, and she went UP.$"

KantuFalls_EventScript_HaruAsks_Text_1:
# 231 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: If the ice caps go, all of this\n"
	.string "goes with them, right down to the sea.$"

KantuFalls_EventScript_HaruAsks_Text_2:
# 233 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: I'll get everybody off the river.\n"
	.string "Please go and turn it off!$"

KantuFalls_EventScript_HaruAsks_Text_3:
# 235 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: I'll get everybody off the river.\n"
	.string "That sage by the pool knows the way up!$"

KantuFalls_EventScript_Haru_Text_0:
# 247 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: Go on up! I'll have everybody off\n"
	.string "the river by the time you're back.$"

KantuFalls_EventScript_Haru_Text_1:
# 249 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: The sage by the pool has been\n"
	.string "asking for you. Please hurry!$"

KantuFalls_EventScript_Board_Text_0:
# 256 "data/maps/KantuFalls/scripts.pory"
	.string "Tosa Water Board\n"
	.string "A new water plant is proposed here.\p"
	.string "Have your say! You can sign the\n"
	.string "petition in five towns.$"

KantuFalls_EventScript_Official_Text_0:
# 260 "data/maps/KantuFalls/scripts.pory"
	.string "It's only a field today. I'm asking\n"
	.string "people to imagine a small pump house.$"

KantuFalls_EventScript_Surveyor_Text_0:
# 267 "data/maps/KantuFalls/scripts.pory"
	.string "I've measured this field four times. The\n"
	.string "field never changes. The budget does.$"

KantuFalls_EventScript_Surveyor_Text_1:
# 269 "data/maps/KantuFalls/scripts.pory"
	.string "The river's four degrees warmer than\n"
	.string "last week.\p"
	.string "Rivers don't do that by themselves.$"

KantuFalls_EventScript_Counter_Text_0:
# 280 "data/maps/KantuFalls/scripts.pory"
	.string "Ten pegs yesterday, and ten today. I'll\n"
	.string "be back tomorrow to count them again.$"

KantuFalls_EventScript_Counter_Text_1:
# 282 "data/maps/KantuFalls/scripts.pory"
	.string "They said it would be small. I've\n"
	.string "counted an awful lot of beams.$"

KantuFalls_EventScript_Counter_Text_2:
# 284 "data/maps/KantuFalls/scripts.pory"
	.string "The pool's over its edge, and nobody has\n"
	.string "turned a tap.$"

KantuFalls_EventScript_Counter_Text_3:
# 286 "data/maps/KantuFalls/scripts.pory"
	.string "I came to count the pegs, and there are\n"
	.string "none! It's my favourite number.$"

KantuFalls_EventScript_Hiker_Text_0:
# 295 "data/maps/KantuFalls/scripts.pory"
	.string "I used to eat my lunch right there. Now\n"
	.string "there's a hole where my lunch goes.$"

KantuFalls_EventScript_Hiker_Text_1:
# 297 "data/maps/KantuFalls/scripts.pory"
	.string "That box in the pool takes the water in.\n"
	.string "They say it only sips.$"

KantuFalls_EventScript_Worker1_Text_0:
# 307 "data/maps/KantuFalls/scripts.pory"
	.string "Mind the tape! It's a field now, but it'll\n"
	.string "be a pump house by the time you're back.$"

KantuFalls_EventScript_Worker1_Text_1:
# 309 "data/maps/KantuFalls/scripts.pory"
	.string "We hit rock at two metres. The building\n"
	.string "likes it, but my back doesn't.$"

KantuFalls_EventScript_Worker1_Text_2:
# 311 "data/maps/KantuFalls/scripts.pory"
	.string "The walls are up! The roof's going to be\n"
	.string "blue, to match the water.$"

KantuFalls_EventScript_Worker1_Text_3:
# 313 "data/maps/KantuFalls/scripts.pory"
	.string "The beds filled up overnight, and we\n"
	.string "haven't even joined up the pipe!$"

KantuFalls_EventScript_Worker2_Text_0:
# 323 "data/maps/KantuFalls/scripts.pory"
	.string "This hole's for a filter bed. The water\n"
	.string "gets cleaned by running through sand.$"

KantuFalls_EventScript_Worker2_Text_1:
# 325 "data/maps/KantuFalls/scripts.pory"
	.string "Don't lean on the scaffolding. I put it\n"
	.string "up, so I should know.$"

KantuFalls_EventScript_Worker2_Text_2:
# 327 "data/maps/KantuFalls/scripts.pory"
	.string "I'm not going back on that roof until we\n"
	.string "know where the water's coming from.$"

KantuFalls_EventScript_Worker3_Text_0:
# 336 "data/maps/KantuFalls/scripts.pory"
	.string "That lorry came all the way from Changu\n"
	.string "City. It's had a longer day than I have.$"

KantuFalls_EventScript_Worker3_Text_1:
# 338 "data/maps/KantuFalls/scripts.pory"
	.string "The water will run from the top bed to\n"
	.string "the bottom one, then under the road.$"

KantuFalls_EventScript_Ranger_Text_0:
# 344 "data/maps/KantuFalls/scripts.pory"
	.string "The work here has stopped for good.\n"
	.string "They're rebuilding by Inka City instead.\p"
	.string "The falls are staying just as they are.$"

KantuFalls_EventScript_SiteSign_Text_0:
# 350 "data/maps/KantuFalls/scripts.pory"
	.string "Works stopped permanently.\n"
	.string "- Tosa Water Board$"

KantuFalls_EventScript_MapBoard_Text_0:
# 356 "data/maps/KantuFalls/scripts.pory"
	.string "It's a map of the Tosa Reserve. There's\n"
	.string "a little Lotad on every pond.$"

KantuFalls_EventScript_Door_Text_0:
# 363 "data/maps/KantuFalls/scripts.pory"
	.string "The doorway's boarded up.$"

KantuFalls_EventScript_CentreRanger_Text_0:
# 369 "data/maps/KantuFalls/scripts.pory"
	.string "This was going to be a pump house. Now\n"
	.string "it's a visitor centre!\p"
	.string "It'll show people what lives in the\n"
	.string "Reserve, and why it needs looking after.$"

KantuFalls_EventScript_CentreBoy_Text_0:
# 373 "data/maps/KantuFalls/scripts.pory"
	.string "That Lotad hasn't moved for an hour. I\n"
	.string "haven't, either. I think I'm winning.$"

KantuFalls_EventScript_CentreGirl_Text_0:
# 377 "data/maps/KantuFalls/scripts.pory"
	.string "The Marill keeps going under the little\n"
	.string "waterfall and coming back out again!$"

KantuFalls_EventScript_CentreParent_Text_0:
# 381 "data/maps/KantuFalls/scripts.pory"
	.string "We only came to look at the ponds. I've\n"
	.string "been told we live here now.$"

KantuFalls_EventScript_CentreLittleBoy_Text_0:
# 385 "data/maps/KantuFalls/scripts.pory"
	.string "When I grow up, I'm going to be a Ranger!\n"
	.string "Or a Lotad.$"

KantuFalls_EventScript_CentrePicnicker_Text_0:
# 389 "data/maps/KantuFalls/scripts.pory"
	.string "I signed for the plant, and I was wrong.\n"
	.string "It's a much better place for a picnic.$"

KantuFalls_EventScript_CentreCamper_Text_0:
# 393 "data/maps/KantuFalls/scripts.pory"
	.string "They dug those ponds for us, but the\n"
	.string "Pokémon got here first!$"

KantuFalls_EventScript_Rosli_Text_0:
# 398 "data/maps/KantuFalls/scripts.pory"
	.string "The best fishing is where the river\n"
	.string "comes in. The best view's two bridges\l"
	.string "up.$"

KantuFalls_EventScript_Darren_Text_0:
# 412 "data/maps/KantuFalls/scripts.pory"
	.string "The left bridge is quicker. The right\n"
	.string "one's got more Pokémon.$"

KantuFalls_EventScript_Aishah_Text_0:
# 426 "data/maps/KantuFalls/scripts.pory"
	.string "You can hop down that ledge, but you\n"
	.string "can't hop back up.$"

KantuFalls_EventScript_JunWei_Text_0:
# 440 "data/maps/KantuFalls/scripts.pory"
	.string "It only gets thicker from here. By\n"
	.string "Galangal Forest you can't see the sky.$"

KantuFalls_EventScript_HaruIsletNorth_Text_0:
# 461 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: {PLAYER}! Fancy seeing you\n"
	.string "here. Aren't the falls magnificent?$"

KantuFalls_EventScript_HaruHarmony_Text_0:
# 571 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: It's a prime example of people and\n"
	.string "Pokémon living harmoniously. It can be\l"
	.string "done!$"

KantuFalls_EventScript_HaruBattle_Text_0:
# 579 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: I've been training a lot since we\n"
	.string "last spoke outside Tosa {PLAYER}. I\l"
	.string "hope you have been too. Show me what\l"
	.string "you've got!$"

KantuFalls_EventScript_HaruBattle_Text_1:
# 582 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: The bond between you and your\n"
	.string "Pokémon is something else {PLAYER}. I\l"
	.string "think you're going to make an incredible\l"
	.string "trainer.$"

KantuFalls_EventScript_HaruBattle_Text_2:
# 583 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: That said, remember there's more\n"
	.string "to life than battle - speak and connect\l"
	.string "with the people around you, you'll never\l"
	.string "know how your relationships will bear\l"
	.string "fruit!$"

KantuFalls_EventScript_HaruBattle_Text_3:
# 584 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: I'll see you around {PLAYER}.\n"
	.string "Hopefully soon.$"

KantuFalls_Text_RosliIntro::
# 402 "data/maps/KantuFalls/scripts.pory"
	.string "Shh! You'll scare the fish! …Too late.\n"
	.string "Battle me instead.$"

KantuFalls_Text_RosliDefeat::
# 406 "data/maps/KantuFalls/scripts.pory"
	.string "The big one got away.$"

KantuFalls_Text_DarrenIntro::
# 416 "data/maps/KantuFalls/scripts.pory"
	.string "You took the long way round! I like that\n"
	.string "in a Trainer.$"

KantuFalls_Text_DarrenDefeat::
# 420 "data/maps/KantuFalls/scripts.pory"
	.string "I should've taken the other bridge.$"

KantuFalls_Text_AishahIntro::
# 430 "data/maps/KantuFalls/scripts.pory"
	.string "I found a spot with nobody in it, and\n"
	.string "now there's you!$"

KantuFalls_Text_AishahDefeat::
# 434 "data/maps/KantuFalls/scripts.pory"
	.string "Oh well. It's a good spot for two.$"

KantuFalls_Text_JunWeiIntro::
# 444 "data/maps/KantuFalls/scripts.pory"
	.string "The trees start here, and so do the Bug\n"
	.string "Pokémon!$"

KantuFalls_Text_JunWeiDefeat::
# 448 "data/maps/KantuFalls/scripts.pory"
	.string "Squashed!$"

KantuFalls_Text_HaruIsletDefeat::
# 589 "data/maps/KantuFalls/scripts.pory"
	.string "What strength!$"
