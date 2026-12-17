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
# 51 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Boy_Text_1
KantuFalls_EventScript_Boy_1:
# 53 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Boy_2:
# 49 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Boy_Text_0
	goto KantuFalls_EventScript_Boy_1


KantuFalls_EventScript_Walker::
# 57 "data/maps/KantuFalls/scripts.pory"
	lock
# 58 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 59 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_Walker_4
KantuFalls_EventScript_Walker_3:
# 62 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Walker_Text_1
KantuFalls_EventScript_Walker_1:
# 64 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Walker_2:
# 60 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Walker_Text_0
	goto KantuFalls_EventScript_Walker_1

KantuFalls_EventScript_Walker_4:
# 59 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_Walker_2
	goto KantuFalls_EventScript_Walker_3


KantuFalls_EventScript_Expert::
# 68 "data/maps/KantuFalls/scripts.pory"
	lock
# 69 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 70 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 71 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Expert_3
# 72 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Expert_3
# 73 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Expert_3
# 74 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_Expert_3
# 76 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, KantuFalls_EventScript_Expert_4
# 77 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_OPEN, KantuFalls_EventScript_Expert_4
# 80 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_2
KantuFalls_EventScript_Expert_1:
# 82 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Expert_3:
# 75 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_0
	goto KantuFalls_EventScript_Expert_1

KantuFalls_EventScript_Expert_4:
# 78 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Expert_Text_1
	goto KantuFalls_EventScript_Expert_1


KantuFalls_EventScript_Learner::
# 86 "data/maps/KantuFalls/scripts.pory"
	lock
# 87 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 88 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Learner_2
# 91 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Learner_Text_1
KantuFalls_EventScript_Learner_1:
# 93 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Learner_2:
# 89 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Learner_Text_0
	goto KantuFalls_EventScript_Learner_1


KantuFalls_EventScript_SwimmerF::
# 97 "data/maps/KantuFalls/scripts.pory"
	lock
# 98 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 99 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_SwimmerF_4
KantuFalls_EventScript_SwimmerF_3:
# 102 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerF_Text_1
KantuFalls_EventScript_SwimmerF_1:
# 104 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SwimmerF_2:
# 100 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerF_Text_0
	goto KantuFalls_EventScript_SwimmerF_1

KantuFalls_EventScript_SwimmerF_4:
# 99 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_SwimmerF_2
	goto KantuFalls_EventScript_SwimmerF_3


KantuFalls_EventScript_SwimmerM::
# 108 "data/maps/KantuFalls/scripts.pory"
	lock
# 109 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 110 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_SwimmerM_2
# 113 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerM_Text_1
KantuFalls_EventScript_SwimmerM_1:
# 115 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SwimmerM_2:
# 111 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SwimmerM_Text_0
	goto KantuFalls_EventScript_SwimmerM_1


KantuFalls_EventScript_SageBelow::
# 119 "data/maps/KantuFalls/scripts.pory"
	lock
# 120 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 121 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge KantuFalls_EventScript_SageBelow_4
KantuFalls_EventScript_SageBelow_3:
# 124 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SageBelow_Text_1
KantuFalls_EventScript_SageBelow_1:
# 126 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_SageBelow_2:
# 122 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SageBelow_Text_0
	goto KantuFalls_EventScript_SageBelow_1

KantuFalls_EventScript_SageBelow_4:
# 121 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_le KantuFalls_EventScript_SageBelow_2
	goto KantuFalls_EventScript_SageBelow_3


KantuFalls_EventScript_Sage::
# 131 "data/maps/KantuFalls/scripts.pory"
	lock
# 132 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 133 "data/maps/KantuFalls/scripts.pory"
	goto_if_unset FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_Sage_3
KantuFalls_EventScript_Sage_1:
# 154 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Sage_7
# 157 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_11
KantuFalls_EventScript_Sage_6:
# 159 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Sage_2:
# 134 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Sage_11
# 142 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_6
KantuFalls_EventScript_Sage_10:
# 144 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_7
# 145 "data/maps/KantuFalls/scripts.pory"
	giveitem ITEM_HM_WATERFALL
# 146 "data/maps/KantuFalls/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq KantuFalls_EventScript_Sage_15
# 151 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_RECEIVED_HM_WATERFALL
# 152 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_9
	goto KantuFalls_EventScript_Sage_1

KantuFalls_EventScript_Sage_3:
# 133 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_ge KantuFalls_EventScript_Sage_2
	goto KantuFalls_EventScript_Sage_1

KantuFalls_EventScript_Sage_7:
# 155 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_10
	goto KantuFalls_EventScript_Sage_6

KantuFalls_EventScript_Sage_11:
# 135 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_0
# 136 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_1
# 137 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_2
# 138 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_3
# 139 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_4
# 140 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_5
	goto KantuFalls_EventScript_Sage_10

KantuFalls_EventScript_Sage_15:
# 147 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_8
# 148 "data/maps/KantuFalls/scripts.pory"
	release
	end


KantuFalls_EventScript_MeruCall::
# 165 "data/maps/KantuFalls/scripts.pory"
	lockall
# 166 "data/maps/KantuFalls/scripts.pory"
	playse SE_POKENAV_CALL
# 167 "data/maps/KantuFalls/scripts.pory"
	waitse
# 168 "data/maps/KantuFalls/scripts.pory"
	pokenavcall KantuFalls_EventScript_MeruCall_Text_0
# 169 "data/maps/KantuFalls/scripts.pory"
	waitmessage
# 170 "data/maps/KantuFalls/scripts.pory"
	closemessage
# 171 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruRoadNorth::
# 176 "data/maps/KantuFalls/scripts.pory"
	lockall
# 177 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruRoadNorth_Movement_0
# 178 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 179 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 180 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 181 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruRoadSouth::
# 185 "data/maps/KantuFalls/scripts.pory"
	lockall
# 186 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruRoadSouth_Movement_0
# 187 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 188 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 189 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 190 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruPoolside::
# 195 "data/maps/KantuFalls/scripts.pory"
	lockall
# 196 "data/maps/KantuFalls/scripts.pory"
	applymovement LOCALID_KANTU_FALLS_HARU, KantuFalls_EventScript_HaruPoolside_Movement_0
# 197 "data/maps/KantuFalls/scripts.pory"
	waitmovement 0
# 198 "data/maps/KantuFalls/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 199 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
# 200 "data/maps/KantuFalls/scripts.pory"
	releaseall
	return


KantuFalls_EventScript_HaruAsks::
# 204 "data/maps/KantuFalls/scripts.pory"
	setvar VAR_TEMP_E, 0
# 205 "data/maps/KantuFalls/scripts.pory"
	setflag FLAG_KANTU_FALLS_HARU_SEEN
# 206 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_0
# 207 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_1
# 208 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_HaruAsks_2
# 211 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_3
KantuFalls_EventScript_HaruAsks_1:
# 213 "data/maps/KantuFalls/scripts.pory"
	closemessage
	return

KantuFalls_EventScript_HaruAsks_2:
# 209 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_HaruAsks_Text_2
	goto KantuFalls_EventScript_HaruAsks_1


KantuFalls_EventScript_Haru::
# 218 "data/maps/KantuFalls/scripts.pory"
	lock
# 219 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 220 "data/maps/KantuFalls/scripts.pory"
	goto_if_unset FLAG_KANTU_FALLS_HARU_SEEN, KantuFalls_EventScript_Haru_2
# 222 "data/maps/KantuFalls/scripts.pory"
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, KantuFalls_EventScript_Haru_3
# 225 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Haru_Text_1
KantuFalls_EventScript_Haru_1:
# 227 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Haru_2:
# 221 "data/maps/KantuFalls/scripts.pory"
	call KantuFalls_EventScript_HaruAsks
	goto KantuFalls_EventScript_Haru_1

KantuFalls_EventScript_Haru_3:
# 223 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Haru_Text_0
	goto KantuFalls_EventScript_Haru_1


KantuFalls_EventScript_Board::
# 232 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Board_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_Official::
# 236 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Official_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_Surveyor::
# 240 "data/maps/KantuFalls/scripts.pory"
	lock
# 241 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 242 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq KantuFalls_EventScript_Surveyor_2
# 245 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Surveyor_Text_1
KantuFalls_EventScript_Surveyor_1:
# 247 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Surveyor_2:
# 243 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Surveyor_Text_0
	goto KantuFalls_EventScript_Surveyor_1


KantuFalls_EventScript_Counter::
# 252 "data/maps/KantuFalls/scripts.pory"
	lock
# 253 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 254 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 255 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Counter_3
# 257 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Counter_4
# 259 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_Counter_5
# 262 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_3
KantuFalls_EventScript_Counter_1:
# 264 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Counter_3:
# 256 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_0
	goto KantuFalls_EventScript_Counter_1

KantuFalls_EventScript_Counter_4:
# 258 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_1
	goto KantuFalls_EventScript_Counter_1

KantuFalls_EventScript_Counter_5:
# 260 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_2
	goto KantuFalls_EventScript_Counter_1


KantuFalls_EventScript_Hiker::
# 268 "data/maps/KantuFalls/scripts.pory"
	lock
# 269 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 270 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq KantuFalls_EventScript_Hiker_2
# 273 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Hiker_Text_1
KantuFalls_EventScript_Hiker_1:
# 275 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Hiker_2:
# 271 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Hiker_Text_0
	goto KantuFalls_EventScript_Hiker_1


KantuFalls_EventScript_Worker1::
# 279 "data/maps/KantuFalls/scripts.pory"
	lock
# 280 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 281 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 282 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Worker1_3
# 284 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Worker1_4
# 286 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Worker1_5
# 289 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_3
KantuFalls_EventScript_Worker1_1:
# 291 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker1_3:
# 283 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_0
	goto KantuFalls_EventScript_Worker1_1

KantuFalls_EventScript_Worker1_4:
# 285 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_1
	goto KantuFalls_EventScript_Worker1_1

KantuFalls_EventScript_Worker1_5:
# 287 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_2
	goto KantuFalls_EventScript_Worker1_1


KantuFalls_EventScript_Worker2::
# 295 "data/maps/KantuFalls/scripts.pory"
	lock
# 296 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 297 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 298 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Worker2_3
# 300 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Worker2_4
# 303 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_2
KantuFalls_EventScript_Worker2_1:
# 305 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker2_3:
# 299 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_0
	goto KantuFalls_EventScript_Worker2_1

KantuFalls_EventScript_Worker2_4:
# 301 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_1
	goto KantuFalls_EventScript_Worker2_1


KantuFalls_EventScript_Worker3::
# 309 "data/maps/KantuFalls/scripts.pory"
	lock
# 310 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 311 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq KantuFalls_EventScript_Worker3_2
# 314 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker3_Text_1
KantuFalls_EventScript_Worker3_1:
# 316 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker3_2:
# 312 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker3_Text_0
	goto KantuFalls_EventScript_Worker3_1


KantuFalls_EventScript_Ranger::
# 320 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Ranger_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_SiteSign::
# 325 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq KantuFalls_EventScript_SiteSign_1
	return

KantuFalls_EventScript_SiteSign_1:
# 326 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SiteSign_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_MapBoard::
# 331 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq KantuFalls_EventScript_MapBoard_1
	return

KantuFalls_EventScript_MapBoard_1:
# 332 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_MapBoard_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_Door::
# 338 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq KantuFalls_EventScript_Door_1
# 340 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_ge KantuFalls_EventScript_Door_2
	return

KantuFalls_EventScript_Door_1:
# 339 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Door_Text_0, MSGBOX_SIGN
	return

KantuFalls_EventScript_Door_2:
# 341 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Door_Text_1, MSGBOX_SIGN
	return


KantuFalls_EventScript_CentreRanger::
# 347 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreRanger_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreBoy::
# 351 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreGirl::
# 355 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreGirl_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreParent::
# 359 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreParent_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreLittleBoy::
# 363 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreLittleBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentrePicnicker::
# 367 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentrePicnicker_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreCamper::
# 371 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreCamper_Text_0, MSGBOX_NPC
	return


# 177 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruRoadNorth_Movement_0:
# 177 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 177 "data/maps/KantuFalls/scripts.pory"
	walk_up
# 177 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 177 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 186 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruRoadSouth_Movement_0:
# 186 "data/maps/KantuFalls/scripts.pory"
	emote_exclamation_mark
# 186 "data/maps/KantuFalls/scripts.pory"
	walk_right
# 186 "data/maps/KantuFalls/scripts.pory"
	walk_right
	step_end

# 196 "data/maps/KantuFalls/scripts.pory"
KantuFalls_EventScript_HaruPoolside_Movement_0:
# 196 "data/maps/KantuFalls/scripts.pory"
	face_left
# 196 "data/maps/KantuFalls/scripts.pory"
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
	.string "Brrr! The water's freezing… but I feel\n"
	.string "ten years younger!$"

KantuFalls_EventScript_Walker_Text_0:
# 60 "data/maps/KantuFalls/scripts.pory"
	.string "There's enough water here for all of us.\n"
	.string "I signed for the plant.$"

KantuFalls_EventScript_Walker_Text_1:
# 62 "data/maps/KantuFalls/scripts.pory"
	.string "I always count the steps to the Peak.\n"
	.string "I've never got the same answer twice.$"

KantuFalls_EventScript_Expert_Text_0:
# 75 "data/maps/KantuFalls/scripts.pory"
	.string "The temple was here first. So was the\n"
	.string "water. We'll all have to share.$"

KantuFalls_EventScript_Expert_Text_1:
# 78 "data/maps/KantuFalls/scripts.pory"
	.string "The temple was here first, and it looks\n"
	.string "as if it'll be here last, too.$"

KantuFalls_EventScript_Expert_Text_2:
# 80 "data/maps/KantuFalls/scripts.pory"
	.string "I come to the temple for the quiet. I\n"
	.string "stay for the sound of the water.$"

KantuFalls_EventScript_Learner_Text_0:
# 89 "data/maps/KantuFalls/scripts.pory"
	.string "It's like a bath! And nobody's made me\n"
	.string "wash my ears!$"

KantuFalls_EventScript_Learner_Text_1:
# 91 "data/maps/KantuFalls/scripts.pory"
	.string "I'm learning to float! I'm already good\n"
	.string "at the sinking part.$"

KantuFalls_EventScript_SwimmerF_Text_0:
# 100 "data/maps/KantuFalls/scripts.pory"
	.string "I swim here because nobody has built\n"
	.string "anything here. I signed against it.$"

KantuFalls_EventScript_SwimmerF_Text_1:
# 102 "data/maps/KantuFalls/scripts.pory"
	.string "The falls do all the work. I just lie back\n"
	.string "and listen.$"

KantuFalls_EventScript_SwimmerM_Text_0:
# 111 "data/maps/KantuFalls/scripts.pory"
	.string "The current's much stronger this week.\n"
	.string "I'm swimming up, and I'm going down.$"

KantuFalls_EventScript_SwimmerM_Text_1:
# 113 "data/maps/KantuFalls/scripts.pory"
	.string "I've been up and down this pool all\n"
	.string "morning. I'm no closer to the sea.$"

KantuFalls_EventScript_SageBelow_Text_0:
# 122 "data/maps/KantuFalls/scripts.pory"
	.string "People ask me which side the falls are\n"
	.string "on. The falls are on their way down.$"

KantuFalls_EventScript_SageBelow_Text_1:
# 124 "data/maps/KantuFalls/scripts.pory"
	.string "The falls have never hurried, and\n"
	.string "they've never been late.$"

KantuFalls_EventScript_Sage_Text_0:
# 135 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: So you are {PLAYER}. They speak\n"
	.string "of you in every town in Tosa.$"

KantuFalls_EventScript_Sage_Text_1:
# 136 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Seven Leaders have trusted you\n"
	.string "with a Badge. That is no small thing.$"

KantuFalls_EventScript_Sage_Text_2:
# 137 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: I have been watching your\n"
	.string "Pokémon. They trust you completely.$"

KantuFalls_EventScript_Sage_Text_3:
# 138 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Nobody can be given that kind of\n"
	.string "trust. You have earned it.$"

KantuFalls_EventScript_Sage_Text_4:
# 139 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: This river is cold. It has been\n"
	.string "cold since before there was a temple.$"

KantuFalls_EventScript_Sage_Text_5:
# 140 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: It has always come down to us,\n"
	.string "and now somebody must go up.$"

KantuFalls_EventScript_Sage_Text_6:
# 142 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: You went up to the Peak without\n"
	.string "this. The river must have carried you.$"

KantuFalls_EventScript_Sage_Text_7:
# 144 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: My teacher gave me this, and I\n"
	.string "would like you to have it.$"

KantuFalls_EventScript_Sage_Text_8:
# 147 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Your bag is full. The river and I\n"
	.string "can wait.$"

KantuFalls_EventScript_Sage_Text_9:
# 152 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: With Waterfall, your Pokémon can\n"
	.string "climb as the river falls.$"

KantuFalls_EventScript_Sage_Text_10:
# 155 "data/maps/KantuFalls/scripts.pory"
	.string "Sage: Follow the water up. It starts in\n"
	.string "a cave, under the ice.$"

KantuFalls_EventScript_Sage_Text_11:
# 157 "data/maps/KantuFalls/scripts.pory"
	.string "This is the quietest of the pools. Even\n"
	.string "the water seems to whisper.$"

KantuFalls_EventScript_MeruCall_Text_0:
# 168 "data/maps/KantuFalls/scripts.pory"
	.string "Meru: Is that {PLAYER}? It's Meru,\n"
	.string "from Faber. The river's gone warm.\p"
	.string "Meru: It's up to the second step as\n"
	.string "well, and it hasn't rained for weeks.\p"
	.string "Meru: Everybody's thrilled, but I'm not.\n"
	.string "That's the mountain coming down.\p"
	.string "Meru: Please go to Kantu Falls. There's\n"
	.string "a sage there who wants to meet you.$"

KantuFalls_EventScript_HaruAsks_Text_0:
# 206 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: {PLAYER}! I've just seen the\n"
	.string "woman with the gauge, and she went UP.$"

KantuFalls_EventScript_HaruAsks_Text_1:
# 207 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: If the ice caps go, all of this\n"
	.string "goes with them, right down to the sea.$"

KantuFalls_EventScript_HaruAsks_Text_2:
# 209 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: I'll get everybody off the river.\n"
	.string "Please go and turn it off!$"

KantuFalls_EventScript_HaruAsks_Text_3:
# 211 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: I'll get everybody off the river.\n"
	.string "That sage by the pool knows the way up!$"

KantuFalls_EventScript_Haru_Text_0:
# 223 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: Go on up! I'll have everybody off\n"
	.string "the river by the time you're back.$"

KantuFalls_EventScript_Haru_Text_1:
# 225 "data/maps/KantuFalls/scripts.pory"
	.string "Haru: The sage by the pool has been\n"
	.string "asking for you. Please hurry!$"

KantuFalls_EventScript_Board_Text_0:
# 232 "data/maps/KantuFalls/scripts.pory"
	.string "Tosa Water Board\n"
	.string "A new water plant is proposed here.\p"
	.string "Have your say! You can sign the\n"
	.string "petition in five towns.$"

KantuFalls_EventScript_Official_Text_0:
# 236 "data/maps/KantuFalls/scripts.pory"
	.string "It's only a field today. I'm asking\n"
	.string "people to imagine a small pump house.$"

KantuFalls_EventScript_Surveyor_Text_0:
# 243 "data/maps/KantuFalls/scripts.pory"
	.string "I've measured this field four times. The\n"
	.string "field never changes. The budget does.$"

KantuFalls_EventScript_Surveyor_Text_1:
# 245 "data/maps/KantuFalls/scripts.pory"
	.string "The river's four degrees warmer than\n"
	.string "last week.\p"
	.string "Rivers don't do that by themselves.$"

KantuFalls_EventScript_Counter_Text_0:
# 256 "data/maps/KantuFalls/scripts.pory"
	.string "Ten pegs yesterday, and ten today. I'll\n"
	.string "be back tomorrow to count them again.$"

KantuFalls_EventScript_Counter_Text_1:
# 258 "data/maps/KantuFalls/scripts.pory"
	.string "They said it would be small. I've\n"
	.string "counted an awful lot of beams.$"

KantuFalls_EventScript_Counter_Text_2:
# 260 "data/maps/KantuFalls/scripts.pory"
	.string "The pool's over its edge, and nobody has\n"
	.string "turned a tap.$"

KantuFalls_EventScript_Counter_Text_3:
# 262 "data/maps/KantuFalls/scripts.pory"
	.string "I came to count the pegs, and there are\n"
	.string "none! It's my favourite number.$"

KantuFalls_EventScript_Hiker_Text_0:
# 271 "data/maps/KantuFalls/scripts.pory"
	.string "I used to eat my lunch right there. Now\n"
	.string "there's a hole where my lunch goes.$"

KantuFalls_EventScript_Hiker_Text_1:
# 273 "data/maps/KantuFalls/scripts.pory"
	.string "That box in the pool takes the water in.\n"
	.string "They say it only sips.$"

KantuFalls_EventScript_Worker1_Text_0:
# 283 "data/maps/KantuFalls/scripts.pory"
	.string "Mind the tape! It's a field now, but it'll\n"
	.string "be a pump house by the time you're back.$"

KantuFalls_EventScript_Worker1_Text_1:
# 285 "data/maps/KantuFalls/scripts.pory"
	.string "We hit rock at two metres. The building\n"
	.string "likes it, but my back doesn't.$"

KantuFalls_EventScript_Worker1_Text_2:
# 287 "data/maps/KantuFalls/scripts.pory"
	.string "The walls are up! The roof's going to be\n"
	.string "blue, to match the water.$"

KantuFalls_EventScript_Worker1_Text_3:
# 289 "data/maps/KantuFalls/scripts.pory"
	.string "The beds filled up overnight, and we\n"
	.string "haven't even joined up the pipe!$"

KantuFalls_EventScript_Worker2_Text_0:
# 299 "data/maps/KantuFalls/scripts.pory"
	.string "This hole's for a filter bed. The water\n"
	.string "gets cleaned by running through sand.$"

KantuFalls_EventScript_Worker2_Text_1:
# 301 "data/maps/KantuFalls/scripts.pory"
	.string "Don't lean on the scaffolding. I put it\n"
	.string "up, so I should know.$"

KantuFalls_EventScript_Worker2_Text_2:
# 303 "data/maps/KantuFalls/scripts.pory"
	.string "I'm not going back on that roof until we\n"
	.string "know where the water's coming from.$"

KantuFalls_EventScript_Worker3_Text_0:
# 312 "data/maps/KantuFalls/scripts.pory"
	.string "That lorry came all the way from Changu\n"
	.string "City. It's had a longer day than I have.$"

KantuFalls_EventScript_Worker3_Text_1:
# 314 "data/maps/KantuFalls/scripts.pory"
	.string "The water will run from the top bed to\n"
	.string "the bottom one, then under the road.$"

KantuFalls_EventScript_Ranger_Text_0:
# 320 "data/maps/KantuFalls/scripts.pory"
	.string "The work here has stopped for good.\n"
	.string "They're rebuilding by Inka City instead.\p"
	.string "The falls are staying just as they are.$"

KantuFalls_EventScript_SiteSign_Text_0:
# 326 "data/maps/KantuFalls/scripts.pory"
	.string "Tosa Water Board\n"
	.string "All work on this site has stopped.$"

KantuFalls_EventScript_MapBoard_Text_0:
# 332 "data/maps/KantuFalls/scripts.pory"
	.string "It's a map of the Tosa Reserve. There's\n"
	.string "a little Lotad on every pond.$"

KantuFalls_EventScript_Door_Text_0:
# 339 "data/maps/KantuFalls/scripts.pory"
	.string "The doors are shut. Somebody's moving\n"
	.string "something heavy inside.$"

KantuFalls_EventScript_Door_Text_1:
# 341 "data/maps/KantuFalls/scripts.pory"
	.string "The doorway's boarded up.$"

KantuFalls_EventScript_CentreRanger_Text_0:
# 347 "data/maps/KantuFalls/scripts.pory"
	.string "This was going to be a pump house. Now\n"
	.string "it's a visitor centre!\p"
	.string "It'll show people what lives in the\n"
	.string "Reserve, and why it needs looking after.$"

KantuFalls_EventScript_CentreBoy_Text_0:
# 351 "data/maps/KantuFalls/scripts.pory"
	.string "That Lotad hasn't moved for an hour. I\n"
	.string "haven't, either. I think I'm winning.$"

KantuFalls_EventScript_CentreGirl_Text_0:
# 355 "data/maps/KantuFalls/scripts.pory"
	.string "The Marill keeps going under the little\n"
	.string "waterfall and coming back out again!$"

KantuFalls_EventScript_CentreParent_Text_0:
# 359 "data/maps/KantuFalls/scripts.pory"
	.string "We only came to look at the ponds. I've\n"
	.string "been told we live here now.$"

KantuFalls_EventScript_CentreLittleBoy_Text_0:
# 363 "data/maps/KantuFalls/scripts.pory"
	.string "When I grow up, I'm going to be a Ranger!\n"
	.string "Or a Lotad.$"

KantuFalls_EventScript_CentrePicnicker_Text_0:
# 367 "data/maps/KantuFalls/scripts.pory"
	.string "I signed for the plant, and I was wrong.\n"
	.string "It's a much better place for a picnic.$"

KantuFalls_EventScript_CentreCamper_Text_0:
# 371 "data/maps/KantuFalls/scripts.pory"
	.string "They dug those ponds for us, but the\n"
	.string "Pokémon got here first!$"
