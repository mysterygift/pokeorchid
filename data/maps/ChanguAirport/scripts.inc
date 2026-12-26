ChanguAirport_MapScripts::
# 2 "data/maps/ChanguAirport/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 26 "data/maps/ChanguAirport/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ChanguAirport_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 9 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_CHANGU_AIRPORT_ATC_CLEARED, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 13 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_2
# 14 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_CheckNextStep
# 15 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_FIND_OUT
	goto_if_eq ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_8
# 15 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_AIRPORT
	goto_if_eq ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_8
ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 19 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_3
# 20 "data/maps/ChanguAirport/scripts.pory"
	callnative JuranCasino_GetState
# 21 "data/maps/ChanguAirport/scripts.pory"
	checktrainerflag TRAINER_JURAN_CASINO_LEE
	goto_if 1, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_13
	return

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_1
	goto ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 10 "data/maps/ChanguAirport/scripts.pory"
	setobjectxyperm LOCALID_ATC_GUARD, 30, 31
	goto ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_4

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_8:
# 16 "data/maps/ChanguAirport/scripts.pory"
	clearflag FLAG_TEMP_2
	goto ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_7

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_12:
# 22 "data/maps/ChanguAirport/scripts.pory"
	clearflag FLAG_TEMP_3
# 23 "data/maps/ChanguAirport/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_13:
# 21 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHELLY
	goto_if_eq ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_12
	return

ChanguAirport_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 27 "data/maps/ChanguAirport/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, ChanguAirport_EventScript_Farewell
	.2byte 0


ChanguAirport_EventScript_TownSign::
# 32 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign0::
# 36 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_Sign0_1
# 41 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_1, MSGBOX_SIGN
	return

ChanguAirport_EventScript_Sign0_1:
# 38 "data/maps/ChanguAirport/scripts.pory"
	callnative OrchardAvenue_BufferName
# 39 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign1::
# 46 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_TouristMan::
# 50 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TouristMan_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_PermitMan::
# 54 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_PermitMan_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_TouristWoman::
# 58 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TouristWoman_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_OrchardWorker::
# 62 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_OrchardWorker_1
# 65 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_OrchardWorker_Text_1, MSGBOX_NPC
	return

ChanguAirport_EventScript_OrchardWorker_1:
# 63 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_OrchardWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Magneton::
# 70 "data/maps/ChanguAirport/scripts.pory"
	lock
# 71 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 72 "data/maps/ChanguAirport/scripts.pory"
	playmoncry SPECIES_MAGNETON, 0
# 73 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Magneton_Text_0, MSGBOX_NPC
# 74 "data/maps/ChanguAirport/scripts.pory"
	waitmoncry
# 75 "data/maps/ChanguAirport/scripts.pory"
	release
	end


ChanguAirport_EventScript_BerryDelivery::
# 80 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_BerryDelivery_2
# 83 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_BerryDelivery_Text_1, MSGBOX_NPC
ChanguAirport_EventScript_BerryDelivery_1:
	end

ChanguAirport_EventScript_BerryDelivery_2:
# 81 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_BerryDelivery_Text_0, MSGBOX_NPC
	goto ChanguAirport_EventScript_BerryDelivery_1


ChanguAirport_EventScript_ForkliftMan::
# 89 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_ForkliftMan_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_LoadingCar::
# 94 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LoadingCar_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_SpottingWorker::
# 99 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SpottingWorker_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_PlaneWatcherWorker::
# 104 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_PlaneWatcherWorker_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_Crates::
# 110 "data/maps/ChanguAirport/scripts.pory"
	lockall
# 111 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_CheckNextStep
# 112 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_TEMP_2, ChanguAirport_EventScript_Crates_4
ChanguAirport_EventScript_Crates_3:
# 115 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_GetEvidence
# 116 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_EVIDENCE_SEEN
	goto_if_eq ChanguAirport_EventScript_Crates_9
# 119 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Crates_Text_1
ChanguAirport_EventScript_Crates_1:
# 122 "data/maps/ChanguAirport/scripts.pory"
	releaseall
	end

ChanguAirport_EventScript_Crates_2:
# 113 "data/maps/ChanguAirport/scripts.pory"
	call ChanguAirport_EventScript_FindLabel
	goto ChanguAirport_EventScript_Crates_1

ChanguAirport_EventScript_Crates_4:
# 112 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_FIND_OUT
	goto_if_eq ChanguAirport_EventScript_Crates_2
# 112 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_AIRPORT
	goto_if_eq ChanguAirport_EventScript_Crates_2
	goto ChanguAirport_EventScript_Crates_3

ChanguAirport_EventScript_Crates_9:
# 117 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Crates_Text_0
	goto ChanguAirport_EventScript_Crates_1


ChanguAirport_EventScript_LabelPeeler::
# 127 "data/maps/ChanguAirport/scripts.pory"
	lock
# 128 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_GetEvidence
# 129 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_EVIDENCE_SEEN
	goto_if_eq ChanguAirport_EventScript_LabelPeeler_2
# 135 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LabelPeeler_Text_1
# 136 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 137 "data/maps/ChanguAirport/scripts.pory"
	playse SE_PIN
# 138 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_CHANGU_AIRPORT_LABEL_PEELER, Common_Movement_ExclamationMark
# 139 "data/maps/ChanguAirport/scripts.pory"
	waitmovement 0
# 140 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 141 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LabelPeeler_Text_2
# 142 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LabelPeeler_Text_3
# 143 "data/maps/ChanguAirport/scripts.pory"
	call ChanguAirport_EventScript_FindLabel
# 144 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_LabelPeeler_2:
# 130 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 131 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LabelPeeler_Text_0
# 132 "data/maps/ChanguAirport/scripts.pory"
	release
	end


ChanguAirport_EventScript_FindLabel:
# 149 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_FindLabel_Text_0
# 150 "data/maps/ChanguAirport/scripts.pory"
	playse SE_M_SCRATCH
# 151 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_FindLabel_Text_1
# 152 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_NIGHT_SAFARI_BUST_DONE, ChanguAirport_EventScript_FindLabel_2
# 155 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_FindLabel_Text_3
ChanguAirport_EventScript_FindLabel_1:
# 157 "data/maps/ChanguAirport/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_EVIDENCE_SEEN
# 158 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_FindEvidence
# 159 "data/maps/ChanguAirport/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 160 "data/maps/ChanguAirport/scripts.pory"
	message ChanguAirport_EventScript_FindLabel_Text_4
# 161 "data/maps/ChanguAirport/scripts.pory"
	waitfanfare
# 162 "data/maps/ChanguAirport/scripts.pory"
	waitmessage
# 163 "data/maps/ChanguAirport/scripts.pory"
	waitbuttonpress
	return

ChanguAirport_EventScript_FindLabel_2:
# 153 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_FindLabel_Text_2
	goto ChanguAirport_EventScript_FindLabel_1


ChanguAirport_SuspiciousWorker::
# 170 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_SuspiciousWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_SlackerWorker::
# 174 "data/maps/ChanguAirport/scripts.pory"
	lock
# 175 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 176 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_RECEIVED_TM_REST, ChanguAirport_EventScript_SlackerWorker_2
ChanguAirport_EventScript_SlackerWorker_1:
# 185 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SlackerWorker_Text_1, MSGBOX_DEFAULT
# 186 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_SlackerWorker_2:
# 177 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SlackerWorker_Text_0, MSGBOX_DEFAULT
# 178 "data/maps/ChanguAirport/scripts.pory"
	giveitem ITEM_TM_REST, 1
# 179 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_EventScript_SlackerWorker_5
ChanguAirport_EventScript_SlackerWorker_4:
# 183 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_RECEIVED_TM_REST
	goto ChanguAirport_EventScript_SlackerWorker_1

ChanguAirport_EventScript_SlackerWorker_5:
# 181 "data/maps/ChanguAirport/scripts.pory"
	goto Common_EventScript_ShowBagIsFull
	goto ChanguAirport_EventScript_SlackerWorker_4


ChanguAirport_ATCPolice::
# 192 "data/maps/ChanguAirport/scripts.pory"
	lock
# 193 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 194 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_CHANGU_AIRPORT_ATC_CLEARED, ChanguAirport_ATCPolice_2
# 199 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_1, MSGBOX_DEFAULT
# 200 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 201 "data/maps/ChanguAirport/scripts.pory"
	delay 30
# 202 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_BADGE06_GET, ChanguAirport_ATCPolice_5
# 207 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_0, MSGBOX_DEFAULT
# 208 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 209 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_FACING, DIR_EAST
	goto_if_eq ChanguAirport_ATCPolice_8
ChanguAirport_ATCPolice_7:
# 214 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_ATC_GUARD, ChanguAirport_ATCPolice_Movement_1
# 215 "data/maps/ChanguAirport/scripts.pory"
	waitmovement LOCALID_ATC_GUARD
# 217 "data/maps/ChanguAirport/scripts.pory"
	setobjectxyperm LOCALID_ATC_GUARD, 30, 31
# 218 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_CHANGU_AIRPORT_ATC_CLEARED
# 219 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_2:
# 195 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_0, MSGBOX_DEFAULT
# 196 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_5:
# 203 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_2, MSGBOX_DEFAULT
# 204 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_8:
# 211 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_ATCPolice_Movement_0
# 212 "data/maps/ChanguAirport/scripts.pory"
	waitmovement LOCALID_PLAYER
	goto ChanguAirport_ATCPolice_7


ChanguAirport_EventScript_TerminalWorker::
# 227 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TerminalWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_MulchSeller::
# 233 "data/maps/ChanguAirport/scripts.pory"
	lock
# 234 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 235 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_GetState
# 236 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne ChanguAirport_EventScript_MulchSeller_2
# 241 "data/maps/ChanguAirport/scripts.pory"
	message ChanguAirport_EventScript_MulchSeller_Text_1
# 242 "data/maps/ChanguAirport/scripts.pory"
	waitmessage
# 243 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChanguAirport_EventScript_MulchSeller_5
# 245 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, ChanguAirport_EventScript_MulchSeller_6
# 247 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, ChanguAirport_EventScript_MulchSeller_7
# 250 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch1
ChanguAirport_EventScript_MulchSeller_4:
# 252 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChanguAirport_EventScript_MulchSeller_13
# 255 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_3
ChanguAirport_EventScript_MulchSeller_12:
# 257 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_MulchSeller_2:
# 237 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_0
# 238 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_MulchSeller_5:
# 244 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch4
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_6:
# 246 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch3
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_7:
# 248 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch2
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_13:
# 253 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_2
	goto ChanguAirport_EventScript_MulchSeller_12


	.align 2
# 261 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch1:
# 262 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 263 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 264 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
	.2byte ITEM_NONE

	.align 2
# 267 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch2:
# 268 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 269 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 270 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
# 271 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_RICH_MULCH
# 272 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_SURPRISE_MULCH
	.2byte ITEM_NONE

	.align 2
# 275 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch3:
# 276 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 277 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 278 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
# 279 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_RICH_MULCH
# 280 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_SURPRISE_MULCH
# 281 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GOOEY_MULCH
# 282 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_BOOST_MULCH
	.2byte ITEM_NONE

	.align 2
# 285 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch4:
# 286 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 287 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 288 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
# 289 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_RICH_MULCH
# 290 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_SURPRISE_MULCH
# 291 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GOOEY_MULCH
# 292 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_BOOST_MULCH
# 293 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_AMAZE_MULCH
	.2byte ITEM_NONE

ChanguAirport_EventScript_Farewell::
# 298 "data/maps/ChanguAirport/scripts.pory"
	lockall
# 299 "data/maps/ChanguAirport/scripts.pory"
	setvar VAR_TEMP_1, 0
# 300 "data/maps/ChanguAirport/scripts.pory"
	setobjectsubpriority LOCALID_CHANGU_AIRPORT_JET, MAP_CHANGU_AIRPORT, 160
# 301 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_EventScript_Farewell_Movement_0
# 302 "data/maps/ChanguAirport/scripts.pory"
	waitmovement 0
# 303 "data/maps/ChanguAirport/scripts.pory"
	delay 40
# 304 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Farewell_Text_0
# 305 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 306 "data/maps/ChanguAirport/scripts.pory"
	waitmovement 0
# 307 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Farewell_Text_1
# 308 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 309 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
# 310 "data/maps/ChanguAirport/scripts.pory"
	waitmovement 0
# 311 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_GetTycoon
# 312 "data/maps/ChanguAirport/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 313 "data/maps/ChanguAirport/scripts.pory"
	callnative JuranCasino_GetState
# 314 "data/maps/ChanguAirport/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_JURAN_CASINO_LEE
# 315 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_0x8009, ALLOTMENT_ACT_NONE
	goto_if_eq ChanguAirport_EventScript_Farewell_2
ChanguAirport_EventScript_Farewell_1:
# 319 "data/maps/ChanguAirport/scripts.pory"
	switch VAR_0x8005
# 320 "data/maps/ChanguAirport/scripts.pory"
	case ALLOTMENT_CONTRACT_SIGNED, ChanguAirport_EventScript_Farewell_6
# 322 "data/maps/ChanguAirport/scripts.pory"
	case ALLOTMENT_CONTRACT_ENDED, ChanguAirport_EventScript_Farewell_7
# 324 "data/maps/ChanguAirport/scripts.pory"
	case 0xFF, ChanguAirport_EventScript_Farewell_8
# 327 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Farewell_Text_5
ChanguAirport_EventScript_Farewell_4:
# 329 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 330 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_CHANGU_AIRPORT_LEE, ChanguAirport_EventScript_Farewell_Movement_1
# 331 "data/maps/ChanguAirport/scripts.pory"
	waitmovement 0
# 332 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Farewell_Text_6
# 333 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 334 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_CHANGU_AIRPORT_LEE, ChanguAirport_EventScript_Farewell_Movement_2
# 335 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_CHANGU_AIRPORT_OFFICER, ChanguAirport_EventScript_Farewell_Movement_3
# 336 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_EventScript_Farewell_Movement_3
# 337 "data/maps/ChanguAirport/scripts.pory"
	waitmovement 0
# 338 "data/maps/ChanguAirport/scripts.pory"
	delay 30
# 339 "data/maps/ChanguAirport/scripts.pory"
	setvar VAR_0x8004, LOCALID_CHANGU_AIRPORT_JET
# 340 "data/maps/ChanguAirport/scripts.pory"
	callnative JuranCasino_JetTakesOff
# 341 "data/maps/ChanguAirport/scripts.pory"
	waitstate
# 342 "data/maps/ChanguAirport/scripts.pory"
	delay 60
# 343 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_CHANGU_AIRPORT_OFFICER, Common_Movement_WalkInPlaceFasterLeft
# 344 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_EventScript_Farewell_Movement_4
# 345 "data/maps/ChanguAirport/scripts.pory"
	waitmovement 0
# 346 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Farewell_Text_7
# 347 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 348 "data/maps/ChanguAirport/scripts.pory"
	setvar VAR_0x8004, JURAN_CASINO_GONE
# 349 "data/maps/ChanguAirport/scripts.pory"
	callnative JuranCasino_SetState
# 350 "data/maps/ChanguAirport/scripts.pory"
	fadescreen FADE_TO_BLACK
# 351 "data/maps/ChanguAirport/scripts.pory"
	warp MAP_JURAN_CITY, 9
# 352 "data/maps/ChanguAirport/scripts.pory"
	waitstate
	end

ChanguAirport_EventScript_Farewell_2:
# 317 "data/maps/ChanguAirport/scripts.pory"
	setvar VAR_0x8005, 0xFF
	goto ChanguAirport_EventScript_Farewell_1

ChanguAirport_EventScript_Farewell_6:
# 321 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Farewell_Text_2
	goto ChanguAirport_EventScript_Farewell_4

ChanguAirport_EventScript_Farewell_7:
# 323 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Farewell_Text_3
	goto ChanguAirport_EventScript_Farewell_4

ChanguAirport_EventScript_Farewell_8:
# 325 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Farewell_Text_4
	goto ChanguAirport_EventScript_Farewell_4


# 211 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_ATCPolice_Movement_0:
# 211 "data/maps/ChanguAirport/scripts.pory"
	walk_down
# 211 "data/maps/ChanguAirport/scripts.pory"
	face_up
	step_end

# 214 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_ATCPolice_Movement_1:
# 214 "data/maps/ChanguAirport/scripts.pory"
	walk_left
# 214 "data/maps/ChanguAirport/scripts.pory"
	face_down
	step_end

# 301 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_EventScript_Farewell_Movement_0:
# 301 "data/maps/ChanguAirport/scripts.pory"
	face_left
	step_end

# 330 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_EventScript_Farewell_Movement_1:
# 330 "data/maps/ChanguAirport/scripts.pory"
	face_up
# 330 "data/maps/ChanguAirport/scripts.pory"
	delay_16
# 330 "data/maps/ChanguAirport/scripts.pory"
	walk_slow_up
# 330 "data/maps/ChanguAirport/scripts.pory"
	delay_16
# 330 "data/maps/ChanguAirport/scripts.pory"
	delay_16
# 330 "data/maps/ChanguAirport/scripts.pory"
	face_down
# 330 "data/maps/ChanguAirport/scripts.pory"
	delay_16
	step_end

# 334 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_EventScript_Farewell_Movement_2:
# 334 "data/maps/ChanguAirport/scripts.pory"
	walk_in_place_slow_up
# 334 "data/maps/ChanguAirport/scripts.pory"
	set_invisible
	step_end

# 335 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_EventScript_Farewell_Movement_3:
# 335 "data/maps/ChanguAirport/scripts.pory"
	face_up
	step_end

# 344 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_EventScript_Farewell_Movement_4:
# 344 "data/maps/ChanguAirport/scripts.pory"
	face_right
	step_end

ChanguAirport_EventScript_TownSign_Text_0:
# 32 "data/maps/ChanguAirport/scripts.pory"
	.string "Changu Airport\n"
	.string "“Tosa's door to the world.”$"

ChanguAirport_EventScript_Sign0_Text_0:
# 39 "data/maps/ChanguAirport/scripts.pory"
	.string "{STR_VAR_1}\n"
	.string "{STR_VAR_2}$"

ChanguAirport_EventScript_Sign0_Text_1:
# 41 "data/maps/ChanguAirport/scripts.pory"
	.string "ORCHARD AVENUE\n"
	.string "Closed for refurbishment.$"

ChanguAirport_EventScript_Sign1_Text_0:
# 46 "data/maps/ChanguAirport/scripts.pory"
	.string "PELIPAIR Cargo Terminal\n"
	.string "Airside personnel only.$"

ChanguAirport_EventScript_TouristMan_Text_0:
# 50 "data/maps/ChanguAirport/scripts.pory"
	.string "Nearly 7000 flights land at Changu\n"
	.string "Airport every week. That's about one\l"
	.string "plane every 90 seconds!$"

ChanguAirport_EventScript_PermitMan_Text_0:
# 54 "data/maps/ChanguAirport/scripts.pory"
	.string "I spent my weekend getting my\n"
	.string "paperwork ready for my Pokémon. I hope\l"
	.string "it's all okay.$"

ChanguAirport_EventScript_TouristWoman_Text_0:
# 58 "data/maps/ChanguAirport/scripts.pory"
	.string "I just flew in from Paldea! Is it always\n"
	.string "this humid?$"

ChanguAirport_EventScript_OrchardWorker_Text_0:
# 63 "data/maps/ChanguAirport/scripts.pory"
	.string "Looks like that building outside the\n"
	.string "gates is finally done!$"

ChanguAirport_EventScript_OrchardWorker_Text_1:
# 65 "data/maps/ChanguAirport/scripts.pory"
	.string "They're doing up that building outside\n"
	.string "the gates. Some big shot from Unova is\l"
	.string "putting it together.$"

ChanguAirport_EventScript_Magneton_Text_0:
# 73 "data/maps/ChanguAirport/scripts.pory"
	.string "Zzzzzzzzzzzzzzzzz...$"

ChanguAirport_EventScript_BerryDelivery_Text_0:
# 81 "data/maps/ChanguAirport/scripts.pory"
	.string "Ugh, why did they schedule for me to\n"
	.string "deliver these berries today? The\l"
	.string "market's not even finished!$"

ChanguAirport_EventScript_BerryDelivery_Text_1:
# 83 "data/maps/ChanguAirport/scripts.pory"
	.string "If you're not here to help me shift\n"
	.string "these crates of berries, move along!$"

ChanguAirport_EventScript_ForkliftMan_Text_0:
# 89 "data/maps/ChanguAirport/scripts.pory"
	.string "I just got my forklift license! I'm\n"
	.string "officially forklift certified!$"

ChanguAirport_EventScript_LoadingCar_Text_0:
# 94 "data/maps/ChanguAirport/scripts.pory"
	.string "I hope the boss lets me go on break\n"
	.string "soon. I'm dying for a kopi latte!$"

ChanguAirport_EventScript_SpottingWorker_Text_0:
# 99 "data/maps/ChanguAirport/scripts.pory"
	.string "It's crucial when you're working around\n"
	.string "heavy machinery to have someone\l"
	.string "watching your back.$"

ChanguAirport_EventScript_PlaneWatcherWorker_Text_0:
# 104 "data/maps/ChanguAirport/scripts.pory"
	.string "I love watching the planes take off and\n"
	.string "land. Modern engineering is incredible.$"

ChanguAirport_EventScript_Crates_Text_0:
# 117 "data/maps/ChanguAirport/scripts.pory"
	.string "The corner of a label's sticking up.\n"
	.string "“Grown in Pinestamp”, over “Product of\l"
	.string "Galar”.$"

ChanguAirport_EventScript_Crates_Text_1:
# 119 "data/maps/ChanguAirport/scripts.pory"
	.string "Crates, waiting for a truck. There's a\n"
	.string "mark stencilled on them: three green\l"
	.string "waves.$"

ChanguAirport_EventScript_LabelPeeler_Text_0:
# 131 "data/maps/ChanguAirport/scripts.pory"
	.string "I only started on Monday! I don't even\n"
	.string "like vegetables.$"

ChanguAirport_EventScript_LabelPeeler_Text_1:
# 135 "data/maps/ChanguAirport/scripts.pory"
	.string "Peel one off, stick one on. Peel one off,\n"
	.string "stick one…$"

ChanguAirport_EventScript_LabelPeeler_Text_2:
# 141 "data/maps/ChanguAirport/scripts.pory"
	.string "Whoa! You can't be back here.\n"
	.string "Authorised personnel only. Can't you\l"
	.string "read the label?\p"
	.string "I mean the sign!$"

ChanguAirport_EventScript_LabelPeeler_Text_3:
# 142 "data/maps/ChanguAirport/scripts.pory"
	.string "These? They're carrots. Fresh from\n"
	.string "Pinestamp.\p"
	.string "By plane. They, er, went the long way\n"
	.string "round.$"

ChanguAirport_EventScript_FindLabel_Text_0:
# 149 "data/maps/ChanguAirport/scripts.pory"
	.string "One of the crates has two labels on it.\n"
	.string "The top one says “Grown in Pinestamp”.\l"
	.string "{PLAYER} peeled it back…$"

ChanguAirport_EventScript_FindLabel_Text_1:
# 151 "data/maps/ChanguAirport/scripts.pory"
	.string "“Product of Galar”!$"

ChanguAirport_EventScript_FindLabel_Text_2:
# 153 "data/maps/ChanguAirport/scripts.pory"
	.string "There's a mark stencilled on the wood,\n"
	.string "too. Three green waves.\p"
	.string "The crates in the Night Safari had the\n"
	.string "very same mark!$"

ChanguAirport_EventScript_FindLabel_Text_3:
# 155 "data/maps/ChanguAirport/scripts.pory"
	.string "There's a mark stencilled on the wood,\n"
	.string "too. Three green waves. Whose could it\l"
	.string "be?$"

ChanguAirport_EventScript_FindLabel_Text_4:
# 160 "data/maps/ChanguAirport/scripts.pory"
	.string "{PLAYER} kept both of the labels.\n"
	.string "Uncle Seng ought to see these!$"

ChanguAirport_SuspiciousWorker_Text_0:
# 170 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, uhhh, you can't go in there.\n"
	.string "Authorised personnel only. Can't you\l"
	.string "read the sign?$"

ChanguAirport_EventScript_SlackerWorker_Text_0:
# 177 "data/maps/ChanguAirport/scripts.pory"
	.string "Please don't tell my shift manager I'm\n"
	.string "out here. I just need a bit of a snooze.\l"
	.string "Actually just thinking about it, I'm\l"
	.string "getting tired. Here, take this.$"

ChanguAirport_EventScript_SlackerWorker_Text_1:
# 185 "data/maps/ChanguAirport/scripts.pory"
	.string "I really need to get back to work. I\n"
	.string "can't be slacking off like this.$"

ChanguAirport_ATCPolice_Text_0:
# 195 "data/maps/ChanguAirport/scripts.pory"
	.string "Go right ahead.$"

ChanguAirport_ATCPolice_Text_1:
# 199 "data/maps/ChanguAirport/scripts.pory"
	.string "Stop. Trainer permit please.$"

ChanguAirport_ATCPolice_Text_2:
# 203 "data/maps/ChanguAirport/scripts.pory"
	.string "I'm gonna have to ask you to move along.\n"
	.string "For security reasons we cannot admit a\l"
	.string "trainer of your class.$"

ChanguAirport_EventScript_TerminalWorker_Text_0:
# 227 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, Orchard Avenue's still a building\n"
	.string "site. The boss is waiting on a word from\l"
	.string "Larry, over at the Gym in Changu City.$"

ChanguAirport_EventScript_MulchSeller_Text_0:
# 237 "data/maps/ChanguAirport/scripts.pory"
	.string "I cut the grass for the whole airport.\n"
	.string "You wouldn't believe how much mulch it\l"
	.string "makes!\p"
	.string "It's wasted on me, though. If you ever\n"
	.string "find yourself with a vegetable patch,\l"
	.string "come and see me.$"

ChanguAirport_EventScript_MulchSeller_Text_1:
# 241 "data/maps/ChanguAirport/scripts.pory"
	.string "I cut the grass for the whole airport,\n"
	.string "and it all ends up as mulch. Want some\l"
	.string "for that farm of yours?$"

ChanguAirport_EventScript_MulchSeller_Text_2:
# 253 "data/maps/ChanguAirport/scripts.pory"
	.string "One bag for each row, remember. Happy\n"
	.string "growing!$"

ChanguAirport_EventScript_MulchSeller_Text_3:
# 255 "data/maps/ChanguAirport/scripts.pory"
	.string "One bag for each row, remember. I'm\n"
	.string "working on some better mixes, so come\l"
	.string "back when you've a few more badges!$"

ChanguAirport_EventScript_Farewell_Text_0:
# 304 "data/maps/ChanguAirport/scripts.pory"
	.string "OFFICER: That's everything. One ledger,\n"
	.string "sixteen crooked slot machines, and a\l"
	.string "great many carrots with the wrong label\l"
	.string "on.\p"
	.string "The hotel, the casino and the stall are\n"
	.string "the city's now. And you, sir, are not\l"
	.string "welcome in Tosa. Not ever.$"

ChanguAirport_EventScript_Farewell_Text_1:
# 307 "data/maps/ChanguAirport/scripts.pory"
	.string "OFFICER: He did ask if he could take his\n"
	.string "own plane. The bank says he may borrow\l"
	.string "it. One way.$"

ChanguAirport_EventScript_Farewell_Text_2:
# 321 "data/maps/ChanguAirport/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Keep your copy\n"
	.string "of that contract, partner. It may be\l"
	.string "worth something one day.\p"
	.string "It's the only honest signature I ever\n"
	.string "collected.$"

ChanguAirport_EventScript_Farewell_Text_3:
# 323 "data/maps/ChanguAirport/scripts.pory"
	.string "TYCOON {STR_VAR_1}: I never did\n"
	.string "find all the pieces of that contract.\p"
	.string "If you come across page four, do frame\n"
	.string "it.$"

ChanguAirport_EventScript_Farewell_Text_4:
# 325 "data/maps/ChanguAirport/scripts.pory"
	.string "TYCOON {STR_VAR_1}: You never sold\n"
	.string "me a thing, and you never bought a\l"
	.string "thing. I don't believe I've met anybody\l"
	.string "like you.\p"
	.string "I didn't care for it.$"

ChanguAirport_EventScript_Farewell_Text_5:
# 327 "data/maps/ChanguAirport/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Not one carrot.\n"
	.string "You might have sold me one, for old\l"
	.string "times' sake.\p"
	.string "I hear they're very good.$"

ChanguAirport_EventScript_Farewell_Text_6:
# 332 "data/maps/ChanguAirport/scripts.pory"
	.string "TYCOON {STR_VAR_1}: I suppose\n"
	.string "they'll want their car park back.$"

ChanguAirport_EventScript_Farewell_Text_7:
# 346 "data/maps/ChanguAirport/scripts.pory"
	.string "OFFICER: And that's the last of him. The\n"
	.string "Pokémon from the cages are on their way\l"
	.string "home, too.\p"
	.string "The casino opens again tomorrow.\n"
	.string "Honestly, this time! Come on, I'll run\l"
	.string "you back to Juran City.$"
