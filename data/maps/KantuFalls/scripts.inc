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
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_WARM_RIVER
	goto_if_eq KantuFalls_EventScript_Sage_2
# 136 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_1
KantuFalls_EventScript_Sage_1:
# 138 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Sage_2:
# 134 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Sage_Text_0
	goto KantuFalls_EventScript_Sage_1


KantuFalls_EventScript_Board::
# 143 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Board_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_Official::
# 147 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Official_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_Surveyor::
# 151 "data/maps/KantuFalls/scripts.pory"
	lock
# 152 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 153 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq KantuFalls_EventScript_Surveyor_2
# 156 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Surveyor_Text_1
KantuFalls_EventScript_Surveyor_1:
# 158 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Surveyor_2:
# 154 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Surveyor_Text_0
	goto KantuFalls_EventScript_Surveyor_1


KantuFalls_EventScript_Counter::
# 163 "data/maps/KantuFalls/scripts.pory"
	lock
# 164 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 165 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 166 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Counter_3
# 168 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Counter_4
# 170 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_WARM_RIVER, KantuFalls_EventScript_Counter_5
# 173 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_3
KantuFalls_EventScript_Counter_1:
# 175 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Counter_3:
# 167 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_0
	goto KantuFalls_EventScript_Counter_1

KantuFalls_EventScript_Counter_4:
# 169 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_1
	goto KantuFalls_EventScript_Counter_1

KantuFalls_EventScript_Counter_5:
# 171 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Counter_Text_2
	goto KantuFalls_EventScript_Counter_1


KantuFalls_EventScript_Hiker::
# 179 "data/maps/KantuFalls/scripts.pory"
	lock
# 180 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 181 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq KantuFalls_EventScript_Hiker_2
# 184 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Hiker_Text_1
KantuFalls_EventScript_Hiker_1:
# 186 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Hiker_2:
# 182 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Hiker_Text_0
	goto KantuFalls_EventScript_Hiker_1


KantuFalls_EventScript_Worker1::
# 190 "data/maps/KantuFalls/scripts.pory"
	lock
# 191 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 192 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 193 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_APPROVED, KantuFalls_EventScript_Worker1_3
# 195 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Worker1_4
# 197 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Worker1_5
# 200 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_3
KantuFalls_EventScript_Worker1_1:
# 202 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker1_3:
# 194 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_0
	goto KantuFalls_EventScript_Worker1_1

KantuFalls_EventScript_Worker1_4:
# 196 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_1
	goto KantuFalls_EventScript_Worker1_1

KantuFalls_EventScript_Worker1_5:
# 198 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker1_Text_2
	goto KantuFalls_EventScript_Worker1_1


KantuFalls_EventScript_Worker2::
# 206 "data/maps/KantuFalls/scripts.pory"
	lock
# 207 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 208 "data/maps/KantuFalls/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 209 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_DIGGING, KantuFalls_EventScript_Worker2_3
# 211 "data/maps/KantuFalls/scripts.pory"
	case WATER_PLANT_BUILDING, KantuFalls_EventScript_Worker2_4
# 214 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_2
KantuFalls_EventScript_Worker2_1:
# 216 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker2_3:
# 210 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_0
	goto KantuFalls_EventScript_Worker2_1

KantuFalls_EventScript_Worker2_4:
# 212 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker2_Text_1
	goto KantuFalls_EventScript_Worker2_1


KantuFalls_EventScript_Worker3::
# 220 "data/maps/KantuFalls/scripts.pory"
	lock
# 221 "data/maps/KantuFalls/scripts.pory"
	faceplayer
# 222 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq KantuFalls_EventScript_Worker3_2
# 225 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker3_Text_1
KantuFalls_EventScript_Worker3_1:
# 227 "data/maps/KantuFalls/scripts.pory"
	release
	return

KantuFalls_EventScript_Worker3_2:
# 223 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Worker3_Text_0
	goto KantuFalls_EventScript_Worker3_1


KantuFalls_EventScript_Ranger::
# 231 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Ranger_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_SiteSign::
# 236 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq KantuFalls_EventScript_SiteSign_1
	return

KantuFalls_EventScript_SiteSign_1:
# 237 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_SiteSign_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_MapBoard::
# 242 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq KantuFalls_EventScript_MapBoard_1
	return

KantuFalls_EventScript_MapBoard_1:
# 243 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_MapBoard_Text_0, MSGBOX_SIGN
	return


KantuFalls_EventScript_Door::
# 249 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq KantuFalls_EventScript_Door_1
# 251 "data/maps/KantuFalls/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_BUILDING
	goto_if_ge KantuFalls_EventScript_Door_2
	return

KantuFalls_EventScript_Door_1:
# 250 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Door_Text_0, MSGBOX_SIGN
	return

KantuFalls_EventScript_Door_2:
# 252 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_Door_Text_1, MSGBOX_SIGN
	return


KantuFalls_EventScript_CentreRanger::
# 258 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreRanger_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreBoy::
# 262 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreGirl::
# 266 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreGirl_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreParent::
# 270 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreParent_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreLittleBoy::
# 274 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreLittleBoy_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentrePicnicker::
# 278 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentrePicnicker_Text_0, MSGBOX_NPC
	return


KantuFalls_EventScript_CentreCamper::
# 282 "data/maps/KantuFalls/scripts.pory"
	msgbox KantuFalls_EventScript_CentreCamper_Text_0, MSGBOX_NPC
	return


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
# 134 "data/maps/KantuFalls/scripts.pory"
	.string "This pool has been cold for as long as\n"
	.string "anybody can remember.\p"
	.string "Something has changed on the Peak.$"

KantuFalls_EventScript_Sage_Text_1:
# 136 "data/maps/KantuFalls/scripts.pory"
	.string "This is the quietest of the pools. Even\n"
	.string "the water seems to whisper.$"

KantuFalls_EventScript_Board_Text_0:
# 143 "data/maps/KantuFalls/scripts.pory"
	.string "Tosa Water Board\n"
	.string "A new water plant is proposed here.\p"
	.string "Have your say! You can sign the\n"
	.string "petition in five towns.$"

KantuFalls_EventScript_Official_Text_0:
# 147 "data/maps/KantuFalls/scripts.pory"
	.string "It's only a field today. I'm asking\n"
	.string "people to imagine a small pump house.$"

KantuFalls_EventScript_Surveyor_Text_0:
# 154 "data/maps/KantuFalls/scripts.pory"
	.string "I've measured this field four times. The\n"
	.string "field never changes. The budget does.$"

KantuFalls_EventScript_Surveyor_Text_1:
# 156 "data/maps/KantuFalls/scripts.pory"
	.string "The river's four degrees warmer than\n"
	.string "last week.\p"
	.string "Rivers don't do that by themselves.$"

KantuFalls_EventScript_Counter_Text_0:
# 167 "data/maps/KantuFalls/scripts.pory"
	.string "Ten pegs yesterday, and ten today. I'll\n"
	.string "be back tomorrow to count them again.$"

KantuFalls_EventScript_Counter_Text_1:
# 169 "data/maps/KantuFalls/scripts.pory"
	.string "They said it would be small. I've\n"
	.string "counted an awful lot of beams.$"

KantuFalls_EventScript_Counter_Text_2:
# 171 "data/maps/KantuFalls/scripts.pory"
	.string "The pool's over its edge, and nobody has\n"
	.string "turned a tap.$"

KantuFalls_EventScript_Counter_Text_3:
# 173 "data/maps/KantuFalls/scripts.pory"
	.string "I came to count the pegs, and there are\n"
	.string "none! It's my favourite number.$"

KantuFalls_EventScript_Hiker_Text_0:
# 182 "data/maps/KantuFalls/scripts.pory"
	.string "I used to eat my lunch right there. Now\n"
	.string "there's a hole where my lunch goes.$"

KantuFalls_EventScript_Hiker_Text_1:
# 184 "data/maps/KantuFalls/scripts.pory"
	.string "That box in the pool takes the water in.\n"
	.string "They say it only sips.$"

KantuFalls_EventScript_Worker1_Text_0:
# 194 "data/maps/KantuFalls/scripts.pory"
	.string "Mind the tape! It's a field now, but it'll\n"
	.string "be a pump house by the time you're back.$"

KantuFalls_EventScript_Worker1_Text_1:
# 196 "data/maps/KantuFalls/scripts.pory"
	.string "We hit rock at two metres. The building\n"
	.string "likes it, but my back doesn't.$"

KantuFalls_EventScript_Worker1_Text_2:
# 198 "data/maps/KantuFalls/scripts.pory"
	.string "The walls are up! The roof's going to be\n"
	.string "blue, to match the water.$"

KantuFalls_EventScript_Worker1_Text_3:
# 200 "data/maps/KantuFalls/scripts.pory"
	.string "The beds filled up overnight, and we\n"
	.string "haven't even joined up the pipe!$"

KantuFalls_EventScript_Worker2_Text_0:
# 210 "data/maps/KantuFalls/scripts.pory"
	.string "This hole's for a filter bed. The water\n"
	.string "gets cleaned by running through sand.$"

KantuFalls_EventScript_Worker2_Text_1:
# 212 "data/maps/KantuFalls/scripts.pory"
	.string "Don't lean on the scaffolding. I put it\n"
	.string "up, so I should know.$"

KantuFalls_EventScript_Worker2_Text_2:
# 214 "data/maps/KantuFalls/scripts.pory"
	.string "I'm not going back on that roof until we\n"
	.string "know where the water's coming from.$"

KantuFalls_EventScript_Worker3_Text_0:
# 223 "data/maps/KantuFalls/scripts.pory"
	.string "That lorry came all the way from Changu\n"
	.string "City. It's had a longer day than I have.$"

KantuFalls_EventScript_Worker3_Text_1:
# 225 "data/maps/KantuFalls/scripts.pory"
	.string "The water will run from the top bed to\n"
	.string "the bottom one, then under the road.$"

KantuFalls_EventScript_Ranger_Text_0:
# 231 "data/maps/KantuFalls/scripts.pory"
	.string "The work here has stopped for good.\n"
	.string "They're rebuilding by Inka City instead.\p"
	.string "The falls are staying just as they are.$"

KantuFalls_EventScript_SiteSign_Text_0:
# 237 "data/maps/KantuFalls/scripts.pory"
	.string "Tosa Water Board\n"
	.string "All work on this site has stopped.$"

KantuFalls_EventScript_MapBoard_Text_0:
# 243 "data/maps/KantuFalls/scripts.pory"
	.string "It's a map of the Tosa Reserve. There's\n"
	.string "a little Lotad on every pond.$"

KantuFalls_EventScript_Door_Text_0:
# 250 "data/maps/KantuFalls/scripts.pory"
	.string "The doors are shut. Somebody's moving\n"
	.string "something heavy inside.$"

KantuFalls_EventScript_Door_Text_1:
# 252 "data/maps/KantuFalls/scripts.pory"
	.string "The doorway's boarded up.$"

KantuFalls_EventScript_CentreRanger_Text_0:
# 258 "data/maps/KantuFalls/scripts.pory"
	.string "This was going to be a pump house. Now\n"
	.string "it's a visitor centre!\p"
	.string "It'll show people what lives in the\n"
	.string "Reserve, and why it needs looking after.$"

KantuFalls_EventScript_CentreBoy_Text_0:
# 262 "data/maps/KantuFalls/scripts.pory"
	.string "That Lotad hasn't moved for an hour. I\n"
	.string "haven't, either. I think I'm winning.$"

KantuFalls_EventScript_CentreGirl_Text_0:
# 266 "data/maps/KantuFalls/scripts.pory"
	.string "The Marill keeps going under the little\n"
	.string "waterfall and coming back out again!$"

KantuFalls_EventScript_CentreParent_Text_0:
# 270 "data/maps/KantuFalls/scripts.pory"
	.string "We only came to look at the ponds. I've\n"
	.string "been told we live here now.$"

KantuFalls_EventScript_CentreLittleBoy_Text_0:
# 274 "data/maps/KantuFalls/scripts.pory"
	.string "When I grow up, I'm going to be a Ranger!\n"
	.string "Or a Lotad.$"

KantuFalls_EventScript_CentrePicnicker_Text_0:
# 278 "data/maps/KantuFalls/scripts.pory"
	.string "I signed for the plant, and I was wrong.\n"
	.string "It's a much better place for a picnic.$"

KantuFalls_EventScript_CentreCamper_Text_0:
# 282 "data/maps/KantuFalls/scripts.pory"
	.string "They dug those ponds for us, but the\n"
	.string "Pokémon got here first!$"
