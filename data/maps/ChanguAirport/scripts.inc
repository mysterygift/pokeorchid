ChanguAirport_MapScripts::
# 2 "data/maps/ChanguAirport/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION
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
	goto_if_eq ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
# 15 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_AIRPORT
	goto_if_eq ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
	return

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_1
	goto ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 10 "data/maps/ChanguAirport/scripts.pory"
	setobjectxyperm LOCALID_ATC_GUARD, 30, 31
	goto ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_4

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 16 "data/maps/ChanguAirport/scripts.pory"
	clearflag FLAG_TEMP_2
	return


ChanguAirport_EventScript_TownSign::
# 22 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign0::
# 26 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_Sign0_1
# 31 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_1, MSGBOX_SIGN
	return

ChanguAirport_EventScript_Sign0_1:
# 28 "data/maps/ChanguAirport/scripts.pory"
	callnative OrchardAvenue_BufferName
# 29 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign1::
# 36 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_TouristMan::
# 40 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TouristMan_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_PermitMan::
# 44 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_PermitMan_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_TouristWoman::
# 48 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TouristWoman_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_OrchardWorker::
# 52 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_OrchardWorker_1
# 55 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_OrchardWorker_Text_1, MSGBOX_NPC
	return

ChanguAirport_EventScript_OrchardWorker_1:
# 53 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_OrchardWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Magneton::
# 60 "data/maps/ChanguAirport/scripts.pory"
	lock
# 61 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 62 "data/maps/ChanguAirport/scripts.pory"
	playmoncry SPECIES_MAGNETON, 0
# 63 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Magneton_Text_0, MSGBOX_NPC
# 64 "data/maps/ChanguAirport/scripts.pory"
	waitmoncry
# 65 "data/maps/ChanguAirport/scripts.pory"
	release
	end


ChanguAirport_EventScript_BerryDelivery::
# 70 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_BerryDelivery_2
# 73 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_BerryDelivery_Text_1, MSGBOX_NPC
ChanguAirport_EventScript_BerryDelivery_1:
	end

ChanguAirport_EventScript_BerryDelivery_2:
# 71 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_BerryDelivery_Text_0, MSGBOX_NPC
	goto ChanguAirport_EventScript_BerryDelivery_1


ChanguAirport_EventScript_ForkliftMan::
# 79 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_ForkliftMan_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_LoadingCar::
# 84 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LoadingCar_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_SpottingWorker::
# 89 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SpottingWorker_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_PlaneWatcherWorker::
# 94 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_PlaneWatcherWorker_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_Crates::
# 100 "data/maps/ChanguAirport/scripts.pory"
	lockall
# 101 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_CheckNextStep
# 102 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_TEMP_2, ChanguAirport_EventScript_Crates_4
ChanguAirport_EventScript_Crates_3:
# 105 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_GetEvidence
# 106 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_EVIDENCE_SEEN
	goto_if_eq ChanguAirport_EventScript_Crates_9
# 109 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Crates_Text_1
ChanguAirport_EventScript_Crates_1:
# 112 "data/maps/ChanguAirport/scripts.pory"
	releaseall
	end

ChanguAirport_EventScript_Crates_2:
# 103 "data/maps/ChanguAirport/scripts.pory"
	call ChanguAirport_EventScript_FindLabel
	goto ChanguAirport_EventScript_Crates_1

ChanguAirport_EventScript_Crates_4:
# 102 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_FIND_OUT
	goto_if_eq ChanguAirport_EventScript_Crates_2
# 102 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STEP_AIRPORT
	goto_if_eq ChanguAirport_EventScript_Crates_2
	goto ChanguAirport_EventScript_Crates_3

ChanguAirport_EventScript_Crates_9:
# 107 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Crates_Text_0
	goto ChanguAirport_EventScript_Crates_1


ChanguAirport_EventScript_LabelPeeler::
# 117 "data/maps/ChanguAirport/scripts.pory"
	lock
# 118 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_GetEvidence
# 119 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_EVIDENCE_SEEN
	goto_if_eq ChanguAirport_EventScript_LabelPeeler_2
# 125 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LabelPeeler_Text_1
# 126 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 127 "data/maps/ChanguAirport/scripts.pory"
	playse SE_PIN
# 128 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_CHANGU_AIRPORT_LABEL_PEELER, Common_Movement_ExclamationMark
# 129 "data/maps/ChanguAirport/scripts.pory"
	waitmovement 0
# 130 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 131 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LabelPeeler_Text_2
# 132 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LabelPeeler_Text_3
# 133 "data/maps/ChanguAirport/scripts.pory"
	call ChanguAirport_EventScript_FindLabel
# 134 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_LabelPeeler_2:
# 120 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 121 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LabelPeeler_Text_0
# 122 "data/maps/ChanguAirport/scripts.pory"
	release
	end


ChanguAirport_EventScript_FindLabel:
# 139 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_FindLabel_Text_0
# 140 "data/maps/ChanguAirport/scripts.pory"
	playse SE_M_SCRATCH
# 141 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_FindLabel_Text_1
# 142 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_NIGHT_SAFARI_BUST_DONE, ChanguAirport_EventScript_FindLabel_2
# 145 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_FindLabel_Text_3
ChanguAirport_EventScript_FindLabel_1:
# 147 "data/maps/ChanguAirport/scripts.pory"
	setvar VAR_0x8005, ALLOTMENT_EVIDENCE_SEEN
# 148 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_FindEvidence
# 149 "data/maps/ChanguAirport/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 150 "data/maps/ChanguAirport/scripts.pory"
	message ChanguAirport_EventScript_FindLabel_Text_4
# 151 "data/maps/ChanguAirport/scripts.pory"
	waitfanfare
# 152 "data/maps/ChanguAirport/scripts.pory"
	waitmessage
# 153 "data/maps/ChanguAirport/scripts.pory"
	waitbuttonpress
	return

ChanguAirport_EventScript_FindLabel_2:
# 143 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_FindLabel_Text_2
	goto ChanguAirport_EventScript_FindLabel_1


ChanguAirport_SuspiciousWorker::
# 160 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_SuspiciousWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_SlackerWorker::
# 164 "data/maps/ChanguAirport/scripts.pory"
	lock
# 165 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 166 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_RECEIVED_TM_REST, ChanguAirport_EventScript_SlackerWorker_2
ChanguAirport_EventScript_SlackerWorker_1:
# 175 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SlackerWorker_Text_1, MSGBOX_DEFAULT
# 176 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_SlackerWorker_2:
# 167 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SlackerWorker_Text_0, MSGBOX_DEFAULT
# 168 "data/maps/ChanguAirport/scripts.pory"
	giveitem ITEM_TM_REST, 1
# 169 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_EventScript_SlackerWorker_5
ChanguAirport_EventScript_SlackerWorker_4:
# 173 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_RECEIVED_TM_REST
	goto ChanguAirport_EventScript_SlackerWorker_1

ChanguAirport_EventScript_SlackerWorker_5:
# 171 "data/maps/ChanguAirport/scripts.pory"
	goto Common_EventScript_ShowBagIsFull
	goto ChanguAirport_EventScript_SlackerWorker_4


ChanguAirport_ATCPolice::
# 182 "data/maps/ChanguAirport/scripts.pory"
	lock
# 183 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 184 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_CHANGU_AIRPORT_ATC_CLEARED, ChanguAirport_ATCPolice_2
# 189 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_1, MSGBOX_DEFAULT
# 190 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 191 "data/maps/ChanguAirport/scripts.pory"
	delay 30
# 192 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_BADGE06_GET, ChanguAirport_ATCPolice_5
# 197 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_0, MSGBOX_DEFAULT
# 198 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 199 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_FACING, DIR_EAST
	goto_if_eq ChanguAirport_ATCPolice_8
ChanguAirport_ATCPolice_7:
# 204 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_ATC_GUARD, ChanguAirport_ATCPolice_Movement_1
# 205 "data/maps/ChanguAirport/scripts.pory"
	waitmovement LOCALID_ATC_GUARD
# 207 "data/maps/ChanguAirport/scripts.pory"
	setobjectxyperm LOCALID_ATC_GUARD, 30, 31
# 208 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_CHANGU_AIRPORT_ATC_CLEARED
# 209 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_2:
# 185 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_0, MSGBOX_DEFAULT
# 186 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_5:
# 193 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_2, MSGBOX_DEFAULT
# 194 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_8:
# 201 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_ATCPolice_Movement_0
# 202 "data/maps/ChanguAirport/scripts.pory"
	waitmovement LOCALID_PLAYER
	goto ChanguAirport_ATCPolice_7


ChanguAirport_EventScript_TerminalWorker::
# 217 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TerminalWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_MulchSeller::
# 223 "data/maps/ChanguAirport/scripts.pory"
	lock
# 224 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 225 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_GetState
# 226 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne ChanguAirport_EventScript_MulchSeller_2
# 231 "data/maps/ChanguAirport/scripts.pory"
	message ChanguAirport_EventScript_MulchSeller_Text_1
# 232 "data/maps/ChanguAirport/scripts.pory"
	waitmessage
# 233 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChanguAirport_EventScript_MulchSeller_5
# 235 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, ChanguAirport_EventScript_MulchSeller_6
# 237 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, ChanguAirport_EventScript_MulchSeller_7
# 240 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch1
ChanguAirport_EventScript_MulchSeller_4:
# 242 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChanguAirport_EventScript_MulchSeller_13
# 245 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_3
ChanguAirport_EventScript_MulchSeller_12:
# 247 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_MulchSeller_2:
# 227 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_0
# 228 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_MulchSeller_5:
# 234 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch4
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_6:
# 236 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch3
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_7:
# 238 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch2
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_13:
# 243 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_2
	goto ChanguAirport_EventScript_MulchSeller_12


	.align 2
# 251 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch1:
# 252 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 253 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 254 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
	.2byte ITEM_NONE

	.align 2
# 257 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch2:
# 258 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 259 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 260 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
# 261 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_RICH_MULCH
# 262 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_SURPRISE_MULCH
	.2byte ITEM_NONE

	.align 2
# 265 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch3:
# 266 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 267 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 268 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
# 269 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_RICH_MULCH
# 270 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_SURPRISE_MULCH
# 271 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GOOEY_MULCH
# 272 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_BOOST_MULCH
	.2byte ITEM_NONE

	.align 2
# 275 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch4:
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
# 283 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_AMAZE_MULCH
	.2byte ITEM_NONE

# 201 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_ATCPolice_Movement_0:
# 201 "data/maps/ChanguAirport/scripts.pory"
	walk_down
# 201 "data/maps/ChanguAirport/scripts.pory"
	face_up
	step_end

# 204 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_ATCPolice_Movement_1:
# 204 "data/maps/ChanguAirport/scripts.pory"
	walk_left
# 204 "data/maps/ChanguAirport/scripts.pory"
	face_down
	step_end

ChanguAirport_EventScript_TownSign_Text_0:
# 22 "data/maps/ChanguAirport/scripts.pory"
	.string "Changu Airport\n"
	.string "“Tosa's door to the world.”$"

ChanguAirport_EventScript_Sign0_Text_0:
# 29 "data/maps/ChanguAirport/scripts.pory"
	.string "{STR_VAR_1}\n"
	.string "{STR_VAR_2}$"

ChanguAirport_EventScript_Sign0_Text_1:
# 31 "data/maps/ChanguAirport/scripts.pory"
	.string "ORCHARD AVENUE\n"
	.string "Closed for refurbishment.$"

ChanguAirport_EventScript_Sign1_Text_0:
# 36 "data/maps/ChanguAirport/scripts.pory"
	.string "PELIPAIR Cargo Terminal\n"
	.string "Airside personnel only.$"

ChanguAirport_EventScript_TouristMan_Text_0:
# 40 "data/maps/ChanguAirport/scripts.pory"
	.string "Nearly 7000 flights land at Changu\n"
	.string "Airport every week. That's about one\l"
	.string "plane every 90 seconds!$"

ChanguAirport_EventScript_PermitMan_Text_0:
# 44 "data/maps/ChanguAirport/scripts.pory"
	.string "I spent my weekend getting my\n"
	.string "paperwork ready for my Pokémon. I hope\l"
	.string "it's all okay.$"

ChanguAirport_EventScript_TouristWoman_Text_0:
# 48 "data/maps/ChanguAirport/scripts.pory"
	.string "I just flew in from Paldea! Is it always\n"
	.string "this humid?$"

ChanguAirport_EventScript_OrchardWorker_Text_0:
# 53 "data/maps/ChanguAirport/scripts.pory"
	.string "Looks like that building outside the\n"
	.string "gates is finally done!$"

ChanguAirport_EventScript_OrchardWorker_Text_1:
# 55 "data/maps/ChanguAirport/scripts.pory"
	.string "They're doing up that building outside\n"
	.string "the gates. Some big shot from Unova is\l"
	.string "putting it together.$"

ChanguAirport_EventScript_Magneton_Text_0:
# 63 "data/maps/ChanguAirport/scripts.pory"
	.string "Zzzzzzzzzzzzzzzzz...$"

ChanguAirport_EventScript_BerryDelivery_Text_0:
# 71 "data/maps/ChanguAirport/scripts.pory"
	.string "Ugh, why did they schedule for me to\n"
	.string "deliver these berries today? The\l"
	.string "market's not even finished!$"

ChanguAirport_EventScript_BerryDelivery_Text_1:
# 73 "data/maps/ChanguAirport/scripts.pory"
	.string "If you're not here to help me shift\n"
	.string "these crates of berries, move along!$"

ChanguAirport_EventScript_ForkliftMan_Text_0:
# 79 "data/maps/ChanguAirport/scripts.pory"
	.string "I just got my forklift license! I'm\n"
	.string "officially forklift certified!$"

ChanguAirport_EventScript_LoadingCar_Text_0:
# 84 "data/maps/ChanguAirport/scripts.pory"
	.string "I hope the boss lets me go on break\n"
	.string "soon. I'm dying for a kopi latte!$"

ChanguAirport_EventScript_SpottingWorker_Text_0:
# 89 "data/maps/ChanguAirport/scripts.pory"
	.string "It's crucial when you're working around\n"
	.string "heavy machinery to have someone\l"
	.string "watching your back.$"

ChanguAirport_EventScript_PlaneWatcherWorker_Text_0:
# 94 "data/maps/ChanguAirport/scripts.pory"
	.string "I love watching the planes take off and\n"
	.string "land. Modern engineering is incredible.$"

ChanguAirport_EventScript_Crates_Text_0:
# 107 "data/maps/ChanguAirport/scripts.pory"
	.string "The corner of a label's sticking up.\n"
	.string "“Grown in Pinestamp”, over “Product of\l"
	.string "Galar”.$"

ChanguAirport_EventScript_Crates_Text_1:
# 109 "data/maps/ChanguAirport/scripts.pory"
	.string "Crates, waiting for a truck. There's a\n"
	.string "mark stencilled on them: three green\l"
	.string "waves.$"

ChanguAirport_EventScript_LabelPeeler_Text_0:
# 121 "data/maps/ChanguAirport/scripts.pory"
	.string "I only started on Monday! I don't even\n"
	.string "like vegetables.$"

ChanguAirport_EventScript_LabelPeeler_Text_1:
# 125 "data/maps/ChanguAirport/scripts.pory"
	.string "Peel one off, stick one on. Peel one off,\n"
	.string "stick one…$"

ChanguAirport_EventScript_LabelPeeler_Text_2:
# 131 "data/maps/ChanguAirport/scripts.pory"
	.string "Whoa! You can't be back here.\n"
	.string "Authorised personnel only. Can't you\l"
	.string "read the label?\p"
	.string "I mean the sign!$"

ChanguAirport_EventScript_LabelPeeler_Text_3:
# 132 "data/maps/ChanguAirport/scripts.pory"
	.string "These? They're carrots. Fresh from\n"
	.string "Pinestamp.\p"
	.string "By plane. They, er, went the long way\n"
	.string "round.$"

ChanguAirport_EventScript_FindLabel_Text_0:
# 139 "data/maps/ChanguAirport/scripts.pory"
	.string "One of the crates has two labels on it.\n"
	.string "The top one says “Grown in Pinestamp”.\l"
	.string "{PLAYER} peeled it back…$"

ChanguAirport_EventScript_FindLabel_Text_1:
# 141 "data/maps/ChanguAirport/scripts.pory"
	.string "“Product of Galar”!$"

ChanguAirport_EventScript_FindLabel_Text_2:
# 143 "data/maps/ChanguAirport/scripts.pory"
	.string "There's a mark stencilled on the wood,\n"
	.string "too. Three green waves.\p"
	.string "The crates in the Night Safari had the\n"
	.string "very same mark!$"

ChanguAirport_EventScript_FindLabel_Text_3:
# 145 "data/maps/ChanguAirport/scripts.pory"
	.string "There's a mark stencilled on the wood,\n"
	.string "too. Three green waves. Whose could it\l"
	.string "be?$"

ChanguAirport_EventScript_FindLabel_Text_4:
# 150 "data/maps/ChanguAirport/scripts.pory"
	.string "{PLAYER} kept both of the labels.\n"
	.string "Uncle Seng ought to see these!$"

ChanguAirport_SuspiciousWorker_Text_0:
# 160 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, uhhh, you can't go in there.\n"
	.string "Authorised personnel only. Can't you\l"
	.string "read the sign?$"

ChanguAirport_EventScript_SlackerWorker_Text_0:
# 167 "data/maps/ChanguAirport/scripts.pory"
	.string "Please don't tell my shift manager I'm\n"
	.string "out here. I just need a bit of a snooze.\l"
	.string "Actually just thinking about it, I'm\l"
	.string "getting tired. Here, take this.$"

ChanguAirport_EventScript_SlackerWorker_Text_1:
# 175 "data/maps/ChanguAirport/scripts.pory"
	.string "I really need to get back to work. I\n"
	.string "can't be slacking off like this.$"

ChanguAirport_ATCPolice_Text_0:
# 185 "data/maps/ChanguAirport/scripts.pory"
	.string "Go right ahead.$"

ChanguAirport_ATCPolice_Text_1:
# 189 "data/maps/ChanguAirport/scripts.pory"
	.string "Stop. Trainer permit please.$"

ChanguAirport_ATCPolice_Text_2:
# 193 "data/maps/ChanguAirport/scripts.pory"
	.string "I'm gonna have to ask you to move along.\n"
	.string "For security reasons we cannot admit a\l"
	.string "trainer of your class.$"

ChanguAirport_EventScript_TerminalWorker_Text_0:
# 217 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, Orchard Avenue's still a building\n"
	.string "site. The boss is waiting on a word from\l"
	.string "Larry, over at the Gym in Changu City.$"

ChanguAirport_EventScript_MulchSeller_Text_0:
# 227 "data/maps/ChanguAirport/scripts.pory"
	.string "I cut the grass for the whole airport.\n"
	.string "You wouldn't believe how much mulch it\l"
	.string "makes!\p"
	.string "It's wasted on me, though. If you ever\n"
	.string "find yourself with a vegetable patch,\l"
	.string "come and see me.$"

ChanguAirport_EventScript_MulchSeller_Text_1:
# 231 "data/maps/ChanguAirport/scripts.pory"
	.string "I cut the grass for the whole airport,\n"
	.string "and it all ends up as mulch. Want some\l"
	.string "for that farm of yours?$"

ChanguAirport_EventScript_MulchSeller_Text_2:
# 243 "data/maps/ChanguAirport/scripts.pory"
	.string "One bag for each row, remember. Happy\n"
	.string "growing!$"

ChanguAirport_EventScript_MulchSeller_Text_3:
# 245 "data/maps/ChanguAirport/scripts.pory"
	.string "One bag for each row, remember. I'm\n"
	.string "working on some better mixes, so come\l"
	.string "back when you've a few more badges!$"
