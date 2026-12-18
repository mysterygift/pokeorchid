KantuFalls_MapScripts::
# 4 "data/maps/KantuFalls/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 6 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 8 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
# 10 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 12 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
# 14 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_6
# 16 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_OPEN, KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 7 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_PEGS
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 9 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_DIGGING
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 11 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_BUILDING
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 13 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_WARM_RIVER
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_6:
# 15 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_STOPPED
	return

KantuFalls_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 17 "data/maps/KantuFalls/scripts.pory"
	setmaplayoutindex LAYOUT_KANTU_FALLS_CENTRE
	return


KantuFalls_EventScript_PlaceholderSign::
# 23 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_OldWoman::
# 28 "data/maps/KantuFalls/scripts.pory"
	lock
# 29 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 30 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 31 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_OldWoman_3
# 32 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_OldWoman_3
# 34 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_OldWoman_4
# 36 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, KantuFalls_EventScript_OldWoman_5
# 37 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_OPEN, KantuFalls_EventScript_OldWoman_5
# 40 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_OldWoman_Text_3
KantuFalls_EventScript_OldWoman_1:
# 42 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_OldWoman_3:
# 33 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_OldWoman_Text_0
	goto KantuFalls_EventScript_OldWoman_1

KantuFalls_EventScript_OldWoman_4:
# 35 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_OldWoman_Text_1
	goto KantuFalls_EventScript_OldWoman_1

KantuFalls_EventScript_OldWoman_5:
# 38 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_OldWoman_Text_2
	goto KantuFalls_EventScript_OldWoman_1


KantuFalls_EventScript_Boy::
# 46 "data/maps/KantuFalls/scripts.pory"
	lock
# 47 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 48 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Boy_2
# 50 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq KantuFalls_EventScript_Boy_3
# 53 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Boy_Text_2
KantuFalls_EventScript_Boy_1:
# 55 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Boy_2:
# 49 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Boy_Text_0
	goto KantuFalls_EventScript_Boy_1

KantuFalls_EventScript_Boy_3:
# 51 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Boy_Text_1
	goto KantuFalls_EventScript_Boy_1


KantuFalls_EventScript_Walker::
# 59 "data/maps/KantuFalls/scripts.pory"
	lock
# 60 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 61 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_Walker_4
KantuFalls_EventScript_Walker_3:
# 64 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Walker_Text_1
KantuFalls_EventScript_Walker_1:
# 66 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Walker_2:
# 62 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Walker_Text_0
	goto KantuFalls_EventScript_Walker_1

KantuFalls_EventScript_Walker_4:
# 61 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_Walker_2
	goto KantuFalls_EventScript_Walker_3


KantuFalls_EventScript_Expert::
# 70 "data/maps/KantuFalls/scripts.pory"
	lock
# 71 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 72 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 73 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Expert_3
# 74 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Expert_3
# 75 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Expert_3
# 76 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_Expert_3
# 78 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, KantuFalls_EventScript_Expert_4
# 79 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_OPEN, KantuFalls_EventScript_Expert_4
# 82 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_2
KantuFalls_EventScript_Expert_1:
# 84 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Expert_3:
# 77 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_0
	goto KantuFalls_EventScript_Expert_1

KantuFalls_EventScript_Expert_4:
# 80 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_1
	goto KantuFalls_EventScript_Expert_1


KantuFalls_EventScript_Learner::
# 88 "data/maps/KantuFalls/scripts.pory"
	lock
# 89 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 90 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Learner_2
# 93 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Learner_Text_1
KantuFalls_EventScript_Learner_1:
# 95 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Learner_2:
# 91 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Learner_Text_0
	goto KantuFalls_EventScript_Learner_1


KantuFalls_EventScript_SwimmerF::
# 99 "data/maps/KantuFalls/scripts.pory"
	lock
# 100 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 101 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_SwimmerF_4
KantuFalls_EventScript_SwimmerF_3:
# 104 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerF_Text_1
KantuFalls_EventScript_SwimmerF_1:
# 106 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SwimmerF_2:
# 102 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerF_Text_0
	goto KantuFalls_EventScript_SwimmerF_1

KantuFalls_EventScript_SwimmerF_4:
# 101 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_SwimmerF_2
	goto KantuFalls_EventScript_SwimmerF_3


KantuFalls_EventScript_SwimmerM::
# 110 "data/maps/KantuFalls/scripts.pory"
	lock
# 111 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 112 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_SwimmerM_2
# 115 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerM_Text_1
KantuFalls_EventScript_SwimmerM_1:
# 117 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SwimmerM_2:
# 113 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerM_Text_0
	goto KantuFalls_EventScript_SwimmerM_1


KantuFalls_EventScript_SageBelow::
# 121 "data/maps/KantuFalls/scripts.pory"
	lock
# 122 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 123 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_SageBelow_4
KantuFalls_EventScript_SageBelow_3:
# 126 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SageBelow_Text_1
KantuFalls_EventScript_SageBelow_1:
# 128 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SageBelow_2:
# 124 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SageBelow_Text_0
	goto KantuFalls_EventScript_SageBelow_1

KantuFalls_EventScript_SageBelow_4:
# 123 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_SageBelow_2
	goto KantuFalls_EventScript_SageBelow_3


KantuFalls_EventScript_Sage::
# 133 "data/maps/KantuFalls/scripts.pory"
	lock
# 134 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 135 "data/maps/KantuFalls/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_Sage_3
KantuFalls_EventScript_Sage_1:
# 157 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_Sage_9
KantuFalls_EventScript_Sage_6:
# 171 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Sage_18
# 174 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_15
KantuFalls_EventScript_Sage_17:
# 176 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Sage_2:
# 136 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Sage_14
# 144 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_6
KantuFalls_EventScript_Sage_13:
# 146 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_7
# 147 "data/maps/KantuFalls/scripts.pory"
	giveitem ITEM_HM_WATERFALL
# 148 "data/maps/KantuFalls/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq KantuFalls_EventScript_Sage_25
# 153 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_RECEIVED_HM_WATERFALL
# 154 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_9
	goto KantuFalls_EventScript_Sage_1

KantuFalls_EventScript_Sage_3:
# 135 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_ge KantuFalls_EventScript_Sage_2
	goto KantuFalls_EventScript_Sage_1

KantuFalls_EventScript_Sage_7:
# 158 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_10
# 159 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_11
# 160 "data/maps/KantuFalls/scripts.pory"
	giveitem ITEM_NEVER_MELT_ICE
# 161 "data/maps/KantuFalls/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq KantuFalls_EventScript_Sage_22
# 166 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_KANTU_SAGE_NEVER_MELT_ICE
# 167 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_13
# 168 "data/maps/KantuFalls/scripts.pory"
	release
	end

KantuFalls_EventScript_Sage_8:
# 157 "data/maps/KantuFalls/scripts.pory"
	goto_if_unset FLAG_KANTU_SAGE_NEVER_MELT_ICE, KantuFalls_EventScript_Sage_7
	goto KantuFalls_EventScript_Sage_6

KantuFalls_EventScript_Sage_9:
# 157 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_KANTU_COURTNEY_DEFEATED, KantuFalls_EventScript_Sage_8
	goto KantuFalls_EventScript_Sage_6

KantuFalls_EventScript_Sage_14:
# 137 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_0
# 138 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_1
# 139 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_2
# 140 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_3
# 141 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_4
# 142 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_5
	goto KantuFalls_EventScript_Sage_13

KantuFalls_EventScript_Sage_18:
# 172 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_14
	goto KantuFalls_EventScript_Sage_17

KantuFalls_EventScript_Sage_22:
# 162 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_12
# 163 "data/maps/KantuFalls/scripts.pory"
	release
	end

KantuFalls_EventScript_Sage_25:
# 149 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_8
# 150 "data/maps/KantuFalls/scripts.pory"
	release
	end


KantuFalls_EventScript_MeruCall::
# 182 "data/maps/KantuFalls/scripts.pory"
	lockall
# 183 "data/maps/KantuFalls/scripts.pory"
	playse SE_POKENAV_CALL
# 184 "data/maps/KantuFalls/scripts.pory"
	waitse
# 185 "data/maps/KantuFalls/scripts.pory"
	pokenavcall KantuFalls_EventScript_MeruCall_Text_0
# 186 "data/maps/KantuFalls/scripts.pory"
	waitmessage
# 187 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 188 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruRoadNorth::
# 193 "data/maps/KantuFalls/scripts.pory"
	lockall
# 194 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruRoadNorth_Movement_0
# 195 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 196 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 197 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 198 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruRoadSouth::
# 202 "data/maps/KantuFalls/scripts.pory"
	lockall
# 203 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruRoadSouth_Movement_0
# 204 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 205 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 206 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 207 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruPoolside::
# 212 "data/maps/KantuFalls/scripts.pory"
	lockall
# 213 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruPoolside_Movement_0
# 214 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 215 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 216 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 217 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruAsks::
# 221 "data/maps/KantuFalls/scripts.pory"
	setvar VAR_TEMP_E, 0
# 222 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_KANTU_FALLS_HARU_SEEN
# 223 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_0
# 224 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_1
# 225 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_HaruAsks_2
# 228 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_3
KantuFalls_EventScript_HaruAsks_1:
# 230 "data/maps/KantuFalls/scripts.pory"
	closemessage
	return

KantuFalls_EventScript_HaruAsks_2:
# 226 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_2
	goto KantuFalls_EventScript_HaruAsks_1


KantuFalls_EventScript_Haru::
# 235 "data/maps/KantuFalls/scripts.pory"
	lock
# 236 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 237 "data/maps/KantuFalls/scripts.pory"
	goto_if_unset FLAG_KANTU_FALLS_HARU_SEEN, KantuFalls_EventScript_Haru_2
# 239 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_Haru_3
# 242 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Haru_Text_1
KantuFalls_EventScript_Haru_1:
# 244 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Haru_2:
# 238 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
	goto KantuFalls_EventScript_Haru_1

KantuFalls_EventScript_Haru_3:
# 240 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Haru_Text_0
	goto KantuFalls_EventScript_Haru_1


KantuFalls_EventScript_Board::
# 249 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Board_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_Official::
# 253 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Official_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_Surveyor::
# 257 "data/maps/KantuFalls/scripts.pory"
	lock
# 258 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 259 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq KantuFalls_EventScript_Surveyor_2
# 262 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Surveyor_Text_1
KantuFalls_EventScript_Surveyor_1:
# 264 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Surveyor_2:
# 260 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Surveyor_Text_0
	goto KantuFalls_EventScript_Surveyor_1


KantuFalls_EventScript_Counter::
# 269 "data/maps/KantuFalls/scripts.pory"
	lock
# 270 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 271 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 272 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Counter_3
# 274 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Counter_4
# 276 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_Counter_5
# 279 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_3
KantuFalls_EventScript_Counter_1:
# 281 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Counter_3:
# 273 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_0
	goto KantuFalls_EventScript_Counter_1

KantuFalls_EventScript_Counter_4:
# 275 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_1
	goto KantuFalls_EventScript_Counter_1

KantuFalls_EventScript_Counter_5:
# 277 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_2
	goto KantuFalls_EventScript_Counter_1


KantuFalls_EventScript_Hiker::
# 285 "data/maps/KantuFalls/scripts.pory"
	lock
# 286 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 287 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq KantuFalls_EventScript_Hiker_2
# 290 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Hiker_Text_1
KantuFalls_EventScript_Hiker_1:
# 292 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Hiker_2:
# 288 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Hiker_Text_0
	goto KantuFalls_EventScript_Hiker_1


KantuFalls_EventScript_Worker1::
# 296 "data/maps/KantuFalls/scripts.pory"
	lock
# 297 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 298 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 299 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Worker1_3
# 301 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Worker1_4
# 303 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Worker1_5
# 306 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_3
KantuFalls_EventScript_Worker1_1:
# 308 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker1_3:
# 300 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_0
	goto KantuFalls_EventScript_Worker1_1

KantuFalls_EventScript_Worker1_4:
# 302 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_1
	goto KantuFalls_EventScript_Worker1_1

KantuFalls_EventScript_Worker1_5:
# 304 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_2
	goto KantuFalls_EventScript_Worker1_1


KantuFalls_EventScript_Worker2::
# 312 "data/maps/KantuFalls/scripts.pory"
	lock
# 313 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 314 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 315 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Worker2_3
# 317 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Worker2_4
# 320 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_2
KantuFalls_EventScript_Worker2_1:
# 322 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker2_3:
# 316 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_0
	goto KantuFalls_EventScript_Worker2_1

KantuFalls_EventScript_Worker2_4:
# 318 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_1
	goto KantuFalls_EventScript_Worker2_1


KantuFalls_EventScript_Worker3::
# 326 "data/maps/KantuFalls/scripts.pory"
	lock
# 327 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 328 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq KantuFalls_EventScript_Worker3_2
# 331 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker3_Text_1
KantuFalls_EventScript_Worker3_1:
# 333 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker3_2:
# 329 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker3_Text_0
	goto KantuFalls_EventScript_Worker3_1


KantuFalls_EventScript_Ranger::
# 337 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Ranger_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_SiteSign::
# 342 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq KantuFalls_EventScript_SiteSign_1
	return

KantuFalls_EventScript_SiteSign_1:
# 343 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SiteSign_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_MapBoard::
# 348 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq KantuFalls_EventScript_MapBoard_1
	return

KantuFalls_EventScript_MapBoard_1:
# 349 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_MapBoard_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_Door::
# 355 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq KantuFalls_EventScript_Door_1
# 357 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_ge KantuFalls_EventScript_Door_2
	return

KantuFalls_EventScript_Door_1:
# 356 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Door_Text_0, MSGBOX_SIGN
	return

KantuFalls_EventScript_Door_2:
# 358 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Door_Text_1, MSGBOX_SIGN
	return


KantuFalls_EventScript_CentreRanger::
# 364 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreRanger_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreBoy::
# 368 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreGirl::
# 372 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreGirl_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreParent::
# 376 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreParent_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreLittleBoy::
# 380 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreLittleBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentrePicnicker::
# 384 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentrePicnicker_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreCamper::
# 388 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreCamper_Text_0, MSGBOX_NPC
	return


# 194 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruRoadNorth_Movement_0:
# 194 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 194 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 194 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 194 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 203 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruRoadSouth_Movement_0:
# 203 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 203 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 203 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 213 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruPoolside_Movement_0:
# 213 "data/maps/KantuFalls/scripts.pory"
	face_left
# 213 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
	step_end

KantuFalls_EventScript_PlaceholderSign_Text_0:
# 23 "data/maps/KantuFalls/scripts.pory"
	.string "Kantu Falls: a beautiful series of\n"
	.string "waterfalls near Faber Town. Locals come\l"
	.string "once or twice a year to bathe in the\l"
	.string "mineral-rich waters. Placeholder map.$"

KantuFalls_EventScript_OldWoman_Text_0:
# 33 "data/maps/KantuFalls/scripts.pory"
	.string "They promised not to touch the pools. I\n"
	.string "come and count them.$"

KantuFalls_EventScript_OldWoman_Text_1:
# 35 "data/maps/KantuFalls/scripts.pory"
	.string "The water's warm, and nobody has lit a\n"
	.string "fire. I don't like it at all.$"

KantuFalls_EventScript_OldWoman_Text_2:
# 38 "data/maps/KantuFalls/scripts.pory"
	.string "It's cold again! That's how you know it's\n"
	.string "the right water.$"

KantuFalls_EventScript_OldWoman_Text_3:
# 40 "data/maps/KantuFalls/scripts.pory"
	.string "Once or twice a year, the people of\n"
	.string "Faber Town come to bathe in the falls.\l"
	.string "The water's full of minerals.$"

KantuFalls_EventScript_Boy_Text_0:
# 49 "data/maps/KantuFalls/scripts.pory"
	.string "It's WARM! It's never been warm! This is\n"
	.string "the best day ever!$"

KantuFalls_EventScript_Boy_Text_1:
# 51 "data/maps/KantuFalls/scripts.pory"
	.string "It's FREEZING again! Who turned the\n"
	.string "river back off?\p"
	.string "I want a word with them!$"

KantuFalls_EventScript_Boy_Text_2:
# 53 "data/maps/KantuFalls/scripts.pory"
	.string "Brrr! The water's freezing… but I feel\n"
	.string "ten years younger!$"

KantuFalls_EventScript_Walker_Text_0:
# 62 "data/maps/KantuFalls/scripts.pory"
	.string "There's enough water here for all of us.\n"
	.string "I signed for the plant.$"

KantuFalls_EventScript_Walker_Text_1:
# 64 "data/maps/KantuFalls/scripts.pory"
	.string "I always count the steps to the Peak.\n"
	.string "I've never got the same answer twice.$"

KantuFalls_EventScript_Expert_Text_0:
# 77 "data/maps/KantuFalls/scripts.pory"
	.string "The temple was here first. So was the\n"
	.string "water. We'll all have to share.$"

KantuFalls_EventScript_Expert_Text_1:
# 80 "data/maps/KantuFalls/scripts.pory"
	.string "The temple was here first, and it looks\n"
	.string "as if it'll be here last, too.$"

KantuFalls_EventScript_Expert_Text_2:
# 82 "data/maps/KantuFalls/scripts.pory"
	.string "I come to the temple for the quiet. I\n"
	.string "stay for the sound of the water.$"

KantuFalls_EventScript_Learner_Text_0:
# 91 "data/maps/KantuFalls/scripts.pory"
	.string "It's like a bath! And nobody's made me\n"
	.string "wash my ears!$"

KantuFalls_EventScript_Learner_Text_1:
# 93 "data/maps/KantuFalls/scripts.pory"
	.string "I'm learning to float! I'm already good\n"
	.string "at the sinking part.$"

KantuFalls_EventScript_SwimmerF_Text_0:
# 102 "data/maps/KantuFalls/scripts.pory"
	.string "I swim here because nobody has built\n"
	.string "anything here. I signed against it.$"

KantuFalls_EventScript_SwimmerF_Text_1:
# 104 "data/maps/KantuFalls/scripts.pory"
	.string "The falls do all the work. I just lie back\n"
	.string "and listen.$"

KantuFalls_EventScript_SwimmerM_Text_0:
# 113 "data/maps/KantuFalls/scripts.pory"
	.string "The current's much stronger this week.\n"
	.string "I'm swimming up, and I'm going down.$"

KantuFalls_EventScript_SwimmerM_Text_1:
# 115 "data/maps/KantuFalls/scripts.pory"
	.string "I've been up and down this pool all\n"
	.string "morning. I'm no closer to the sea.$"

KantuFalls_EventScript_SageBelow_Text_0:
# 124 "data/maps/KantuFalls/scripts.pory"
	.string "People ask me which side the falls are\n"
	.string "on. The falls are on their way down.$"

KantuFalls_EventScript_SageBelow_Text_1:
# 126 "data/maps/KantuFalls/scripts.pory"
	.string "The falls have never hurried, and\n"
	.string "they've never been late.$"

KantuFalls_EventScript_Sage_Text_0:
# 137 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: So you are {PLAYER}. They speak\n"
	.string "of you in every town in Tosa.$"

KantuFalls_EventScript_Sage_Text_1:
# 138 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Seven Leaders have trusted you\n"
	.string "with a Badge. That is no small thing.$"

KantuFalls_EventScript_Sage_Text_2:
# 139 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: I have been watching your\n"
	.string "Pokémon. They trust you completely.$"

KantuFalls_EventScript_Sage_Text_3:
# 140 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Nobody can be given that kind of\n"
	.string "trust. You have earned it.$"

KantuFalls_EventScript_Sage_Text_4:
# 141 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: This river is cold. It has been\n"
	.string "cold since before there was a temple.$"

KantuFalls_EventScript_Sage_Text_5:
# 142 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: It has always come down to us,\n"
	.string "and now somebody must go up.$"

KantuFalls_EventScript_Sage_Text_6:
# 144 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: You went up to the Peak without\n"
	.string "this. The river must have carried you.$"

KantuFalls_EventScript_Sage_Text_7:
# 146 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: My teacher gave me this, and I\n"
	.string "would like you to have it.$"

KantuFalls_EventScript_Sage_Text_8:
# 149 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Your bag is full. The river and I\n"
	.string "can wait.$"

KantuFalls_EventScript_Sage_Text_9:
# 154 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: With Waterfall, your Pokémon can\n"
	.string "climb as the river falls.$"

KantuFalls_EventScript_Sage_Text_10:
# 158 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: The river is cold again. You went\n"
	.string "up, and you came back down.$"

KantuFalls_EventScript_Sage_Text_11:
# 159 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: This came down the falls when my\n"
	.string "teacher was young.\p"
	.string "Sage: It has never melted. Please take\n"
	.string "it.$"

KantuFalls_EventScript_Sage_Text_12:
# 162 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Your bag is full. The ice will keep.$"

KantuFalls_EventScript_Sage_Text_13:
# 167 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: The mountain is keeping its ice.\n"
	.string "That is all the river ever wanted.$"

KantuFalls_EventScript_Sage_Text_14:
# 172 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Follow the water up. It starts in\n"
	.string "a cave, under the ice.$"

KantuFalls_EventScript_Sage_Text_15:
# 174 "data/maps/KantuFalls/scripts.pory"
	.string "This is the quietest of the pools. Even\n"
	.string "the water seems to whisper.$"

KantuFalls_EventScript_MeruCall_Text_0:
# 185 "data/maps/KantuFalls/scripts.pory"
	.string "Meru: Is that {PLAYER}? It's Meru,\n"
	.string "from Faber. The river's gone warm.\p"
	.string "Meru: It's up to the second step as\n"
	.string "well, and it hasn't rained for weeks.\p"
	.string "Meru: Everybody's thrilled, but I'm not.\n"
	.string "That's the mountain coming down.\p"
	.string "Meru: Please go to Kantu Falls. There's\n"
	.string "a sage there who wants to meet you.$"

KantuFalls_EventScript_HaruAsks_Text_0:
# 223 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: {PLAYER}! I've just seen the\n"
	.string "woman with the gauge, and she went UP.$"

KantuFalls_EventScript_HaruAsks_Text_1:
# 224 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: If the ice caps go, all of this\n"
	.string "goes with them, right down to the sea.$"

KantuFalls_EventScript_HaruAsks_Text_2:
# 226 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: I'll get everybody off the river.\n"
	.string "Please go and turn it off!$"

KantuFalls_EventScript_HaruAsks_Text_3:
# 228 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: I'll get everybody off the river.\n"
	.string "That sage by the pool knows the way up!$"

KantuFalls_EventScript_Haru_Text_0:
# 240 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: Go on up! I'll have everybody off\n"
	.string "the river by the time you're back.$"

KantuFalls_EventScript_Haru_Text_1:
# 242 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: The sage by the pool has been\n"
	.string "asking for you. Please hurry!$"

KantuFalls_EventScript_Board_Text_0:
# 249 "data/maps/KantuFalls/scripts.pory"
	.string "Tosa Water Board\n"
	.string "A new water plant is proposed here.\p"
	.string "Have your say! You can sign the\n"
	.string "petition in five towns.$"

KantuFalls_EventScript_Official_Text_0:
# 253 "data/maps/KantuFalls/scripts.pory"
	.string "It's only a field today. I'm asking\n"
	.string "people to imagine a small pump house.$"

KantuFalls_EventScript_Surveyor_Text_0:
# 260 "data/maps/KantuFalls/scripts.pory"
	.string "I've measured this field four times. The\n"
	.string "field never changes. The budget does.$"

KantuFalls_EventScript_Surveyor_Text_1:
# 262 "data/maps/KantuFalls/scripts.pory"
	.string "The river's four degrees warmer than\n"
	.string "last week.\p"
	.string "Rivers don't do that by themselves.$"

KantuFalls_EventScript_Counter_Text_0:
# 273 "data/maps/KantuFalls/scripts.pory"
	.string "Ten pegs yesterday, and ten today. I'll\n"
	.string "be back tomorrow to count them again.$"

KantuFalls_EventScript_Counter_Text_1:
# 275 "data/maps/KantuFalls/scripts.pory"
	.string "They said it would be small. I've\n"
	.string "counted an awful lot of beams.$"

KantuFalls_EventScript_Counter_Text_2:
# 277 "data/maps/KantuFalls/scripts.pory"
	.string "The pool's over its edge, and nobody has\n"
	.string "turned a tap.$"

KantuFalls_EventScript_Counter_Text_3:
# 279 "data/maps/KantuFalls/scripts.pory"
	.string "I came to count the pegs, and there are\n"
	.string "none! It's my favourite number.$"

KantuFalls_EventScript_Hiker_Text_0:
# 288 "data/maps/KantuFalls/scripts.pory"
	.string "I used to eat my lunch right there. Now\n"
	.string "there's a hole where my lunch goes.$"

KantuFalls_EventScript_Hiker_Text_1:
# 290 "data/maps/KantuFalls/scripts.pory"
	.string "That box in the pool takes the water in.\n"
	.string "They say it only sips.$"

KantuFalls_EventScript_Worker1_Text_0:
# 300 "data/maps/KantuFalls/scripts.pory"
	.string "Mind the tape! It's a field now, but it'll\n"
	.string "be a pump house by the time you're back.$"

KantuFalls_EventScript_Worker1_Text_1:
# 302 "data/maps/KantuFalls/scripts.pory"
	.string "We hit rock at two metres. The building\n"
	.string "likes it, but my back doesn't.$"

KantuFalls_EventScript_Worker1_Text_2:
# 304 "data/maps/KantuFalls/scripts.pory"
	.string "The walls are up! The roof's going to be\n"
	.string "blue, to match the water.$"

KantuFalls_EventScript_Worker1_Text_3:
# 306 "data/maps/KantuFalls/scripts.pory"
	.string "The beds filled up overnight, and we\n"
	.string "haven't even joined up the pipe!$"

KantuFalls_EventScript_Worker2_Text_0:
# 316 "data/maps/KantuFalls/scripts.pory"
	.string "This hole's for a filter bed. The water\n"
	.string "gets cleaned by running through sand.$"

KantuFalls_EventScript_Worker2_Text_1:
# 318 "data/maps/KantuFalls/scripts.pory"
	.string "Don't lean on the scaffolding. I put it\n"
	.string "up, so I should know.$"

KantuFalls_EventScript_Worker2_Text_2:
# 320 "data/maps/KantuFalls/scripts.pory"
	.string "I'm not going back on that roof until we\n"
	.string "know where the water's coming from.$"

KantuFalls_EventScript_Worker3_Text_0:
# 329 "data/maps/KantuFalls/scripts.pory"
	.string "That lorry came all the way from Changu\n"
	.string "City. It's had a longer day than I have.$"

KantuFalls_EventScript_Worker3_Text_1:
# 331 "data/maps/KantuFalls/scripts.pory"
	.string "The water will run from the top bed to\n"
	.string "the bottom one, then under the road.$"

KantuFalls_EventScript_Ranger_Text_0:
# 337 "data/maps/KantuFalls/scripts.pory"
	.string "The work here has stopped for good.\n"
	.string "They're rebuilding by Inka City instead.\p"
	.string "The falls are staying just as they are.$"

KantuFalls_EventScript_SiteSign_Text_0:
# 343 "data/maps/KantuFalls/scripts.pory"
	.string "Tosa Water Board\n"
	.string "Work here has stopped.\p"
	.string "See you by the sea.$"

KantuFalls_EventScript_MapBoard_Text_0:
# 349 "data/maps/KantuFalls/scripts.pory"
	.string "It's a map of the Tosa Reserve. There's\n"
	.string "a little Lotad on every pond.$"

KantuFalls_EventScript_Door_Text_0:
# 356 "data/maps/KantuFalls/scripts.pory"
	.string "The doors are shut. Somebody's moving\n"
	.string "something heavy inside.$"

KantuFalls_EventScript_Door_Text_1:
# 358 "data/maps/KantuFalls/scripts.pory"
	.string "The doorway's boarded up.$"

KantuFalls_EventScript_CentreRanger_Text_0:
# 364 "data/maps/KantuFalls/scripts.pory"
	.string "This was going to be a pump house. Now\n"
	.string "it's a visitor centre!\p"
	.string "It'll show people what lives in the\n"
	.string "Reserve, and why it needs looking after.$"

KantuFalls_EventScript_CentreBoy_Text_0:
# 368 "data/maps/KantuFalls/scripts.pory"
	.string "That Lotad hasn't moved for an hour. I\n"
	.string "haven't, either. I think I'm winning.$"

KantuFalls_EventScript_CentreGirl_Text_0:
# 372 "data/maps/KantuFalls/scripts.pory"
	.string "The Marill keeps going under the little\n"
	.string "waterfall and coming back out again!$"

KantuFalls_EventScript_CentreParent_Text_0:
# 376 "data/maps/KantuFalls/scripts.pory"
	.string "We only came to look at the ponds. I've\n"
	.string "been told we live here now.$"

KantuFalls_EventScript_CentreLittleBoy_Text_0:
# 380 "data/maps/KantuFalls/scripts.pory"
	.string "When I grow up, I'm going to be a Ranger!\n"
	.string "Or a Lotad.$"

KantuFalls_EventScript_CentrePicnicker_Text_0:
# 384 "data/maps/KantuFalls/scripts.pory"
	.string "I signed for the plant, and I was wrong.\n"
	.string "It's a much better place for a picnic.$"

KantuFalls_EventScript_CentreCamper_Text_0:
# 388 "data/maps/KantuFalls/scripts.pory"
	.string "They dug those ponds for us, but the\n"
	.string "Pokémon got here first!$"
