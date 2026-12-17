WaterPetition_EventScript_LaunchFromNorth::
# 8 "data/scripts/water_petition.pory"
	lockall
# 9 "data/scripts/water_petition.pory"
	turnobject LOCALID_PLAYER, DIR_SOUTH
# 10 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_Launch
# 11 "data/scripts/water_petition.pory"
	releaseall
	return


WaterPetition_EventScript_LaunchFromSouth::
# 15 "data/scripts/water_petition.pory"
	lockall
# 16 "data/scripts/water_petition.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 17 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_Launch
# 18 "data/scripts/water_petition.pory"
	releaseall
	return


WaterPetition_EventScript_LaunchFromWest::
# 22 "data/scripts/water_petition.pory"
	lockall
# 23 "data/scripts/water_petition.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 24 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_Launch
# 25 "data/scripts/water_petition.pory"
	releaseall
	return


WaterPetition_EventScript_LaunchFromEast::
# 29 "data/scripts/water_petition.pory"
	lockall
# 30 "data/scripts/water_petition.pory"
	turnobject LOCALID_PLAYER, DIR_WEST
# 31 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_Launch
# 32 "data/scripts/water_petition.pory"
	releaseall
	return


WaterPetition_EventScript_Launch:
# 36 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Launch_Text_0, MSGBOX_DEFAULT
# 37 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Launch_Text_1, MSGBOX_DEFAULT
# 38 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Launch_Text_2, MSGBOX_DEFAULT
# 39 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Launch_Text_3, MSGBOX_DEFAULT
# 40 "data/scripts/water_petition.pory"
	closemessage
# 41 "data/scripts/water_petition.pory"
	applymovement LOCALID_CHANGU_PETITION_WOMAN, WaterPetition_Movement_SpeakUp
# 42 "data/scripts/water_petition.pory"
	waitmovement 0
# 43 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Launch_Text_4, MSGBOX_DEFAULT
# 44 "data/scripts/water_petition.pory"
	closemessage
# 45 "data/scripts/water_petition.pory"
	applymovement LOCALID_CHANGU_PETITION_RANGER, WaterPetition_Movement_SpeakUpLeft
# 46 "data/scripts/water_petition.pory"
	waitmovement 0
# 47 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Launch_Text_5, MSGBOX_DEFAULT
# 48 "data/scripts/water_petition.pory"
	closemessage
# 49 "data/scripts/water_petition.pory"
	applymovement LOCALID_CHANGU_PETITION_REP, WaterPetition_Movement_StepIn
# 50 "data/scripts/water_petition.pory"
	waitmovement 0
# 51 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Launch_Text_6, MSGBOX_DEFAULT
# 52 "data/scripts/water_petition.pory"
	closemessage
# 53 "data/scripts/water_petition.pory"
	setflag FLAG_WATER_PETITION_LAUNCHED
# 54 "data/scripts/water_petition.pory"
	setvar VAR_TEMP_E, 0
	return


# 58 "data/scripts/water_petition.pory"
WaterPetition_Movement_SpeakUp:
# 59 "data/scripts/water_petition.pory"
	jump_in_place_up
# 60 "data/scripts/water_petition.pory"
	delay_16
	step_end

# 63 "data/scripts/water_petition.pory"
WaterPetition_Movement_SpeakUpLeft:
# 64 "data/scripts/water_petition.pory"
	jump_in_place_left
# 65 "data/scripts/water_petition.pory"
	delay_16
	step_end

# 68 "data/scripts/water_petition.pory"
WaterPetition_Movement_StepIn:
# 69 "data/scripts/water_petition.pory"
	face_down
# 70 "data/scripts/water_petition.pory"
	delay_16
# 71 "data/scripts/water_petition.pory"
	face_left
# 72 "data/scripts/water_petition.pory"
	delay_16
	step_end

WaterPetition_EventScript_Clerk::
# 78 "data/scripts/water_petition.pory"
	lock
# 79 "data/scripts/water_petition.pory"
	faceplayer
# 80 "data/scripts/water_petition.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_ge WaterPetition_EventScript_Clerk_2
# 82 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_NOT_SIGNED
	goto_if_eq WaterPetition_EventScript_Clerk_3
# 88 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_AskAgain
WaterPetition_EventScript_Clerk_1:
# 90 "data/scripts/water_petition.pory"
	release
	return

WaterPetition_EventScript_Clerk_2:
# 81 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_ClerkResult
	goto WaterPetition_EventScript_Clerk_1

WaterPetition_EventScript_Clerk_3:
# 83 "data/scripts/water_petition.pory"
	goto_if_unset FLAG_WATER_PETITION_LAUNCHED, WaterPetition_EventScript_Clerk_8
WaterPetition_EventScript_Clerk_7:
# 86 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_Ask
	goto WaterPetition_EventScript_Clerk_1

WaterPetition_EventScript_Clerk_8:
# 84 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Clerk_Text_0, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_Clerk_7


ChanguCity_EventScript_PetitionClerk::
# 95 "data/scripts/water_petition.pory"
	goto_if_set FLAG_WATER_PETITION_LAUNCHED, ChanguCity_EventScript_PetitionClerk_2
ChanguCity_EventScript_PetitionClerk_1:
# 98 "data/scripts/water_petition.pory"
	goto WaterPetition_EventScript_LaunchFromSouth
	return

ChanguCity_EventScript_PetitionClerk_2:
# 96 "data/scripts/water_petition.pory"
	goto WaterPetition_EventScript_Clerk
	goto ChanguCity_EventScript_PetitionClerk_1


WaterPetition_EventScript_Ask:
# 102 "data/scripts/water_petition.pory"
	message WaterPetition_EventScript_Ask_Text_0
# 103 "data/scripts/water_petition.pory"
	waitmessage
# 104 "data/scripts/water_petition.pory"
	dynmultichoice 19, 5, FALSE, 3, 2, DYN_MULTICHOICE_CB_NONE, WaterPetition_EventScript_Ask_Text_1, WaterPetition_EventScript_Ask_Text_2, WaterPetition_EventScript_Ask_Text_3
# 105 "data/scripts/water_petition.pory"
	switch VAR_RESULT
# 106 "data/scripts/water_petition.pory"
	case 0, WaterPetition_EventScript_Ask_3
# 111 "data/scripts/water_petition.pory"
	case 1, WaterPetition_EventScript_Ask_4
# 117 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Ask_Text_6, MSGBOX_DEFAULT
WaterPetition_EventScript_Ask_1:
	return

WaterPetition_EventScript_Ask_3:
# 107 "data/scripts/water_petition.pory"
	setvar VAR_WATER_PETITION, WATER_PETITION_FOR
# 108 "data/scripts/water_petition.pory"
	playse SE_PIN
# 109 "data/scripts/water_petition.pory"
	waitse
# 110 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Ask_Text_4, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_Ask_1

WaterPetition_EventScript_Ask_4:
# 112 "data/scripts/water_petition.pory"
	setvar VAR_WATER_PETITION, WATER_PETITION_AGAINST
# 113 "data/scripts/water_petition.pory"
	playse SE_PIN
# 114 "data/scripts/water_petition.pory"
	waitse
# 115 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_Ask_Text_5, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_Ask_1


WaterPetition_EventScript_AskAgain:
# 123 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq WaterPetition_EventScript_AskAgain_2
# 126 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_AskAgain_Text_1, MSGBOX_YESNO
WaterPetition_EventScript_AskAgain_1:
# 128 "data/scripts/water_petition.pory"
	compare VAR_RESULT, YES
	goto_if_ne WaterPetition_EventScript_AskAgain_6
# 132 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq WaterPetition_EventScript_AskAgain_9
# 135 "data/scripts/water_petition.pory"
	setvar VAR_WATER_PETITION, WATER_PETITION_FOR
WaterPetition_EventScript_AskAgain_8:
# 137 "data/scripts/water_petition.pory"
	playse SE_PIN
# 138 "data/scripts/water_petition.pory"
	waitse
# 139 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_AskAgain_Text_3, MSGBOX_DEFAULT
	return

WaterPetition_EventScript_AskAgain_2:
# 124 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_AskAgain_Text_0, MSGBOX_YESNO
	goto WaterPetition_EventScript_AskAgain_1

WaterPetition_EventScript_AskAgain_6:
# 129 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_AskAgain_Text_2, MSGBOX_DEFAULT
	return

WaterPetition_EventScript_AskAgain_9:
# 133 "data/scripts/water_petition.pory"
	setvar VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto WaterPetition_EventScript_AskAgain_8


WaterPetition_EventScript_ClerkResult:
# 146 "data/scripts/water_petition.pory"
	callnative WaterPetition_GetResult
# 147 "data/scripts/water_petition.pory"
	compare VAR_RESULT, WATER_PETITION_REFUSED
	goto_if_eq WaterPetition_EventScript_ClerkResult_2
# 150 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_ClerkResult_Text_1, MSGBOX_DEFAULT
WaterPetition_EventScript_ClerkResult_1:
# 152 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq WaterPetition_EventScript_ClerkResult_6
# 154 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq WaterPetition_EventScript_ClerkResult_7
# 157 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_ClerkResult_Text_4, MSGBOX_DEFAULT
WaterPetition_EventScript_ClerkResult_5:
	return

WaterPetition_EventScript_ClerkResult_2:
# 148 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_ClerkResult_Text_0, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_ClerkResult_1

WaterPetition_EventScript_ClerkResult_6:
# 153 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_ClerkResult_Text_2, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_ClerkResult_5

WaterPetition_EventScript_ClerkResult_7:
# 155 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_ClerkResult_Text_3, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_ClerkResult_5


ChanguCity_EventScript_Quek::
# 163 "data/scripts/water_petition.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_eq ChanguCity_EventScript_Quek_3
ChanguCity_EventScript_Quek_1:
# 166 "data/scripts/water_petition.pory"
	lock
# 167 "data/scripts/water_petition.pory"
	faceplayer
# 168 "data/scripts/water_petition.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_eq ChanguCity_EventScript_Quek_7
# 170 "data/scripts/water_petition.pory"
	goto_if_set FLAG_WATER_PETITION_RESULT, ChanguCity_EventScript_Quek_8
# 173 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_QuekResult
ChanguCity_EventScript_Quek_6:
# 175 "data/scripts/water_petition.pory"
	release
	return

ChanguCity_EventScript_Quek_2:
# 164 "data/scripts/water_petition.pory"
	goto WaterPetition_EventScript_LaunchFromSouth
	goto ChanguCity_EventScript_Quek_1

ChanguCity_EventScript_Quek_3:
# 163 "data/scripts/water_petition.pory"
	goto_if_unset FLAG_WATER_PETITION_LAUNCHED, ChanguCity_EventScript_Quek_2
	goto ChanguCity_EventScript_Quek_1

ChanguCity_EventScript_Quek_7:
# 169 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_Quek_Text_0, MSGBOX_DEFAULT
	goto ChanguCity_EventScript_Quek_6

ChanguCity_EventScript_Quek_8:
# 171 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_QuekAfterwards
	goto ChanguCity_EventScript_Quek_6


WaterPetition_EventScript_QuekResult:
# 179 "data/scripts/water_petition.pory"
	callnative WaterPetition_GetResult
# 180 "data/scripts/water_petition.pory"
	compare VAR_RESULT, WATER_PETITION_REFUSED
	goto_if_eq WaterPetition_EventScript_QuekResult_2
# 184 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekResult_Text_2, MSGBOX_DEFAULT
# 185 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekResult_Text_3, MSGBOX_DEFAULT
WaterPetition_EventScript_QuekResult_1:
# 187 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq WaterPetition_EventScript_QuekResult_6
# 194 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_NOT_SIGNED
	goto_if_eq WaterPetition_EventScript_QuekResult_7
WaterPetition_EventScript_QuekResult_5:
# 197 "data/scripts/water_petition.pory"
	setflag FLAG_WATER_PETITION_RESULT
# 198 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq WaterPetition_EventScript_QuekResult_11
WaterPetition_EventScript_QuekResult_10:
	return

WaterPetition_EventScript_QuekResult_2:
# 181 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekResult_Text_0, MSGBOX_DEFAULT
# 182 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekResult_Text_1, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_QuekResult_1

WaterPetition_EventScript_QuekResult_6:
# 188 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekResult_Text_4, MSGBOX_DEFAULT
# 189 "data/scripts/water_petition.pory"
	callnative WaterPetition_GetResult
# 190 "data/scripts/water_petition.pory"
	compare VAR_RESULT, WATER_PETITION_PASSED
	goto_if_eq WaterPetition_EventScript_QuekResult_14
WaterPetition_EventScript_QuekResult_13:
# 193 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekResult_Text_6, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_QuekResult_5

WaterPetition_EventScript_QuekResult_7:
# 195 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekResult_Text_7, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_QuekResult_5

WaterPetition_EventScript_QuekResult_11:
# 199 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_QuekPresent
	goto WaterPetition_EventScript_QuekResult_10

WaterPetition_EventScript_QuekResult_14:
# 191 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekResult_Text_5, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_QuekResult_13


WaterPetition_EventScript_QuekPresent:
# 205 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekPresent_Text_0, MSGBOX_DEFAULT
# 206 "data/scripts/water_petition.pory"
	giveitem ITEM_MYSTIC_WATER
# 207 "data/scripts/water_petition.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq WaterPetition_EventScript_QuekPresent_2
# 211 "data/scripts/water_petition.pory"
	setflag FLAG_WATER_PETITION_PRESENT
	return

WaterPetition_EventScript_QuekPresent_2:
# 208 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekPresent_Text_1, MSGBOX_DEFAULT
	return


WaterPetition_EventScript_QuekAfterwards:
# 216 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq WaterPetition_EventScript_QuekAfterwards_3
WaterPetition_EventScript_QuekAfterwards_1:
# 219 "data/scripts/water_petition.pory"
	callnative WaterPetition_GetResult
# 220 "data/scripts/water_petition.pory"
	compare VAR_RESULT, WATER_PETITION_REFUSED
	goto_if_eq WaterPetition_EventScript_QuekAfterwards_7
# 222 "data/scripts/water_petition.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq WaterPetition_EventScript_QuekAfterwards_8
# 225 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekAfterwards_Text_2, MSGBOX_DEFAULT
WaterPetition_EventScript_QuekAfterwards_6:
	return

WaterPetition_EventScript_QuekAfterwards_2:
# 217 "data/scripts/water_petition.pory"
	goto WaterPetition_EventScript_QuekPresent
	goto WaterPetition_EventScript_QuekAfterwards_1

WaterPetition_EventScript_QuekAfterwards_3:
# 216 "data/scripts/water_petition.pory"
	goto_if_unset FLAG_WATER_PETITION_PRESENT, WaterPetition_EventScript_QuekAfterwards_2
	goto WaterPetition_EventScript_QuekAfterwards_1

WaterPetition_EventScript_QuekAfterwards_7:
# 221 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekAfterwards_Text_0, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_QuekAfterwards_6

WaterPetition_EventScript_QuekAfterwards_8:
# 223 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_QuekAfterwards_Text_1, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_QuekAfterwards_6


ChanguCity_EventScript_PetitionWoman::
# 233 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq ChanguCity_EventScript_PetitionWoman_1
# 235 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq ChanguCity_EventScript_PetitionWoman_2
# 238 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_PetitionWoman_Text_2, MSGBOX_NPC
	return

ChanguCity_EventScript_PetitionWoman_1:
# 234 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_PetitionWoman_Text_0, MSGBOX_NPC
	return

ChanguCity_EventScript_PetitionWoman_2:
# 236 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_PetitionWoman_Text_1, MSGBOX_NPC
	return


ChanguCity_EventScript_PetitionRanger::
# 243 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq ChanguCity_EventScript_PetitionRanger_1
# 245 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq ChanguCity_EventScript_PetitionRanger_2
# 248 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_PetitionRanger_Text_2, MSGBOX_NPC
	return

ChanguCity_EventScript_PetitionRanger_1:
# 244 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_PetitionRanger_Text_0, MSGBOX_NPC
	return

ChanguCity_EventScript_PetitionRanger_2:
# 246 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_PetitionRanger_Text_1, MSGBOX_NPC
	return


ChanguCity_EventScript_PetitionRep::
# 253 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_PetitionRep_Text_0, MSGBOX_NPC
	return


ChanguCity_EventScript_PetitionOldMan::
# 257 "data/scripts/water_petition.pory"
	msgbox ChanguCity_EventScript_PetitionOldMan_Text_0, MSGBOX_NPC
	return


FaberTown_EventScript_PetitionMeru::
# 263 "data/scripts/water_petition.pory"
	lock
# 264 "data/scripts/water_petition.pory"
	faceplayer
# 265 "data/scripts/water_petition.pory"
	msgbox FaberTown_EventScript_PetitionMeru_Text_0, MSGBOX_DEFAULT
# 266 "data/scripts/water_petition.pory"
	msgbox FaberTown_EventScript_PetitionMeru_Text_1, MSGBOX_DEFAULT
# 267 "data/scripts/water_petition.pory"
	release
	return


FaberTown_EventScript_PetitionOldWoman::
# 271 "data/scripts/water_petition.pory"
	lock
# 272 "data/scripts/water_petition.pory"
	faceplayer
# 273 "data/scripts/water_petition.pory"
	msgbox FaberTown_EventScript_PetitionOldWoman_Text_0, MSGBOX_DEFAULT
# 274 "data/scripts/water_petition.pory"
	msgbox FaberTown_EventScript_PetitionOldWoman_Text_1, MSGBOX_DEFAULT
# 275 "data/scripts/water_petition.pory"
	release
	return


PinestampTown_EventScript_PetitionFarmerAgainst::
# 281 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq PinestampTown_EventScript_PetitionFarmerAgainst_1
# 283 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq PinestampTown_EventScript_PetitionFarmerAgainst_2
# 286 "data/scripts/water_petition.pory"
	msgbox PinestampTown_EventScript_PetitionFarmerAgainst_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_PetitionFarmerAgainst_1:
# 282 "data/scripts/water_petition.pory"
	msgbox PinestampTown_EventScript_PetitionFarmerAgainst_Text_0, MSGBOX_NPC
	return

PinestampTown_EventScript_PetitionFarmerAgainst_2:
# 284 "data/scripts/water_petition.pory"
	msgbox PinestampTown_EventScript_PetitionFarmerAgainst_Text_1, MSGBOX_NPC
	return


PinestampTown_EventScript_PetitionFarmerFor::
# 291 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq PinestampTown_EventScript_PetitionFarmerFor_1
# 293 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq PinestampTown_EventScript_PetitionFarmerFor_2
# 296 "data/scripts/water_petition.pory"
	msgbox PinestampTown_EventScript_PetitionFarmerFor_Text_2, MSGBOX_NPC
	return

PinestampTown_EventScript_PetitionFarmerFor_1:
# 292 "data/scripts/water_petition.pory"
	msgbox PinestampTown_EventScript_PetitionFarmerFor_Text_0, MSGBOX_NPC
	return

PinestampTown_EventScript_PetitionFarmerFor_2:
# 294 "data/scripts/water_petition.pory"
	msgbox PinestampTown_EventScript_PetitionFarmerFor_Text_1, MSGBOX_NPC
	return


TelokTown_EventScript_PetitionPalm::
# 303 "data/scripts/water_petition.pory"
	lock
# 304 "data/scripts/water_petition.pory"
	faceplayer
# 305 "data/scripts/water_petition.pory"
	msgbox TelokTown_EventScript_PetitionPalm_Text_0, MSGBOX_DEFAULT
# 306 "data/scripts/water_petition.pory"
	msgbox TelokTown_EventScript_PetitionPalm_Text_1, MSGBOX_DEFAULT
# 307 "data/scripts/water_petition.pory"
	release
	return


TimahCity_EventScript_PetitionHana::
# 313 "data/scripts/water_petition.pory"
	lock
# 314 "data/scripts/water_petition.pory"
	faceplayer
# 315 "data/scripts/water_petition.pory"
	msgbox TimahCity_EventScript_PetitionHana_Text_0, MSGBOX_DEFAULT
# 316 "data/scripts/water_petition.pory"
	msgbox TimahCity_EventScript_PetitionHana_Text_1, MSGBOX_DEFAULT
# 317 "data/scripts/water_petition.pory"
	release
	return


TimahCity_EventScript_PetitionRanger::
# 322 "data/scripts/water_petition.pory"
	lock
# 323 "data/scripts/water_petition.pory"
	faceplayer
# 324 "data/scripts/water_petition.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_eq TimahCity_EventScript_PetitionRanger_2
# 326 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_AGAINST
	goto_if_eq TimahCity_EventScript_PetitionRanger_5
TimahCity_EventScript_PetitionRanger_4:
# 329 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_RangerAfterwards
TimahCity_EventScript_PetitionRanger_1:
# 331 "data/scripts/water_petition.pory"
	release
	return

TimahCity_EventScript_PetitionRanger_2:
# 325 "data/scripts/water_petition.pory"
	msgbox TimahCity_EventScript_PetitionRanger_Text_0, MSGBOX_DEFAULT
	goto TimahCity_EventScript_PetitionRanger_1

TimahCity_EventScript_PetitionRanger_3:
# 327 "data/scripts/water_petition.pory"
	call WaterPetition_EventScript_RangerPresent
	goto TimahCity_EventScript_PetitionRanger_1

TimahCity_EventScript_PetitionRanger_5:
# 326 "data/scripts/water_petition.pory"
	goto_if_unset FLAG_WATER_PETITION_PRESENT, TimahCity_EventScript_PetitionRanger_3
	goto TimahCity_EventScript_PetitionRanger_4


WaterPetition_EventScript_RangerPresent:
# 335 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_RangerPresent_Text_0, MSGBOX_DEFAULT
# 336 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_RangerPresent_Text_1, MSGBOX_DEFAULT
# 337 "data/scripts/water_petition.pory"
	giveitem ITEM_MIRACLE_SEED
# 338 "data/scripts/water_petition.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq WaterPetition_EventScript_RangerPresent_2
# 342 "data/scripts/water_petition.pory"
	setflag FLAG_WATER_PETITION_PRESENT
	return

WaterPetition_EventScript_RangerPresent_2:
# 339 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_RangerPresent_Text_2, MSGBOX_DEFAULT
	return


WaterPetition_EventScript_RangerAfterwards:
# 347 "data/scripts/water_petition.pory"
	callnative WaterPetition_GetResult
# 348 "data/scripts/water_petition.pory"
	compare VAR_RESULT, WATER_PETITION_REFUSED
	goto_if_eq WaterPetition_EventScript_RangerAfterwards_2
# 350 "data/scripts/water_petition.pory"
	compare VAR_WATER_PETITION, WATER_PETITION_FOR
	goto_if_eq WaterPetition_EventScript_RangerAfterwards_3
# 353 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_RangerAfterwards_Text_2, MSGBOX_DEFAULT
WaterPetition_EventScript_RangerAfterwards_1:
	return

WaterPetition_EventScript_RangerAfterwards_2:
# 349 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_RangerAfterwards_Text_0, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_RangerAfterwards_1

WaterPetition_EventScript_RangerAfterwards_3:
# 351 "data/scripts/water_petition.pory"
	msgbox WaterPetition_EventScript_RangerAfterwards_Text_1, MSGBOX_DEFAULT
	goto WaterPetition_EventScript_RangerAfterwards_1


WaterPetition_EventScript_Launch_Text_0:
# 36 "data/scripts/water_petition.pory"
	.string "Quek: Hello, everybody. My name is Quek,\n"
	.string "from the Tosa Water Board.$"

WaterPetition_EventScript_Launch_Text_1:
# 37 "data/scripts/water_petition.pory"
	.string "Quek: The plant by Inka City is gone,\n"
	.string "and it isn't coming back.$"

WaterPetition_EventScript_Launch_Text_2:
# 38 "data/scripts/water_petition.pory"
	.string "Quek: There is clean water under the\n"
	.string "North Reserve. We call it an aquifer.$"

WaterPetition_EventScript_Launch_Text_3:
# 39 "data/scripts/water_petition.pory"
	.string "Quek: We'd like your permission to dig\n"
	.string "for it, and to build at Kantu Falls.$"

WaterPetition_EventScript_Launch_Text_4:
# 43 "data/scripts/water_petition.pory"
	.string "Woman: My baby's bath is a soup bowl.\n"
	.string "Where do I sign?$"

WaterPetition_EventScript_Launch_Text_5:
# 47 "data/scripts/water_petition.pory"
	.string "Ranger: You're asking the wrong people.\n"
	.string "You should ask what lives there!$"

WaterPetition_EventScript_Launch_Text_6:
# 51 "data/scripts/water_petition.pory"
	.string "Marlin Co. rep: You could simply do\n"
	.string "nothing. Our ships will look after you.$"

WaterPetition_EventScript_Clerk_Text_0:
# 84 "data/scripts/water_petition.pory"
	.string "Clerk: We're from the Tosa Water Board.\n"
	.string "There's water under the North Reserve.$"

WaterPetition_EventScript_Ask_Text_0:
# 102 "data/scripts/water_petition.pory"
	.string "Clerk: Should Tosa dig in the Reserve,\n"
	.string "and build at the falls?$"

WaterPetition_EventScript_Ask_Text_1:
# 104 "data/scripts/water_petition.pory"
	.string "Sign for$"

WaterPetition_EventScript_Ask_Text_2:
# 104 "data/scripts/water_petition.pory"
	.string "Sign against$"

WaterPetition_EventScript_Ask_Text_3:
# 104 "data/scripts/water_petition.pory"
	.string "Not yet$"

WaterPetition_EventScript_Ask_Text_4:
# 110 "data/scripts/water_petition.pory"
	.string "Clerk: Thank you. That's one more.\p"
	.string "Clerk: Please mind the ink, because it's\n"
	.string "still wet.$"

WaterPetition_EventScript_Ask_Text_5:
# 115 "data/scripts/water_petition.pory"
	.string "Clerk: Thank you. We count those too. I\n"
	.string "do mean that.$"

WaterPetition_EventScript_Ask_Text_6:
# 117 "data/scripts/water_petition.pory"
	.string "Clerk: Please take your time. We're here\n"
	.string "until they've all been counted.$"

WaterPetition_EventScript_AskAgain_Text_0:
# 124 "data/scripts/water_petition.pory"
	.string "Clerk: You've signed for it already.\p"
	.string "Clerk: Would you like to cross that out\n"
	.string "and sign against?$"

WaterPetition_EventScript_AskAgain_Text_1:
# 126 "data/scripts/water_petition.pory"
	.string "Clerk: You've signed against it already.\p"
	.string "Clerk: Would you like to cross that out\n"
	.string "and sign for it?$"

WaterPetition_EventScript_AskAgain_Text_2:
# 129 "data/scripts/water_petition.pory"
	.string "Clerk: Then it stays just as it is. Thank\n"
	.string "you.$"

WaterPetition_EventScript_AskAgain_Text_3:
# 139 "data/scripts/water_petition.pory"
	.string "Clerk: That's done. You wouldn't be the\n"
	.string "first today, or the last.$"

WaterPetition_EventScript_ClerkResult_Text_0:
# 148 "data/scripts/water_petition.pory"
	.string "Clerk: The vote didn't pass. There'll be\n"
	.string "no digging, and no building.$"

WaterPetition_EventScript_ClerkResult_Text_1:
# 150 "data/scripts/water_petition.pory"
	.string "Clerk: The vote has passed. It's three\n"
	.string "wells, though, and not five.$"

WaterPetition_EventScript_ClerkResult_Text_2:
# 153 "data/scripts/water_petition.pory"
	.string "Clerk: I have your name on page nine,\n"
	.string "under “for”. We keep every page.$"

WaterPetition_EventScript_ClerkResult_Text_3:
# 155 "data/scripts/water_petition.pory"
	.string "Clerk: I have your name on page nine,\n"
	.string "under “against”. We keep every page.$"

WaterPetition_EventScript_ClerkResult_Text_4:
# 157 "data/scripts/water_petition.pory"
	.string "Clerk: I don't think we ever got your\n"
	.string "name. There was a line for it.$"

ChanguCity_EventScript_Quek_Text_0:
# 169 "data/scripts/water_petition.pory"
	.string "Quek: I have five towns and a very long\n"
	.string "list. Thank you for stopping.$"

WaterPetition_EventScript_QuekResult_Text_0:
# 181 "data/scripts/water_petition.pory"
	.string "Quek: The vote didn't pass. I counted it\n"
	.string "three times to be sure.$"

WaterPetition_EventScript_QuekResult_Text_1:
# 182 "data/scripts/water_petition.pory"
	.string "Quek: So there'll be no wells and no\n"
	.string "plant. I'll have to think again.$"

WaterPetition_EventScript_QuekResult_Text_2:
# 184 "data/scripts/water_petition.pory"
	.string "Quek: The vote has passed, and it was\n"
	.string "closer than I'd like.$"

WaterPetition_EventScript_QuekResult_Text_3:
# 185 "data/scripts/water_petition.pory"
	.string "Quek: We'll dig three wells, not five. The\n"
	.string "temple and the pools are safe.$"

WaterPetition_EventScript_QuekResult_Text_4:
# 188 "data/scripts/water_petition.pory"
	.string "Quek: You signed against it, and I read\n"
	.string "every one of those.$"

WaterPetition_EventScript_QuekResult_Text_5:
# 191 "data/scripts/water_petition.pory"
	.string "Quek: They're the reason it isn't five.$"

WaterPetition_EventScript_QuekResult_Text_6:
# 193 "data/scripts/water_petition.pory"
	.string "Quek: A Ranger in Timah City would like\n"
	.string "to thank you. Please do go.$"

WaterPetition_EventScript_QuekResult_Text_7:
# 195 "data/scripts/water_petition.pory"
	.string "Quek: I never did get your name. There's\n"
	.string "always another list, though.$"

WaterPetition_EventScript_QuekPresent_Text_0:
# 205 "data/scripts/water_petition.pory"
	.string "Quek: You signed for it, so please take\n"
	.string "this. It isn't a bribe, because I asked.$"

WaterPetition_EventScript_QuekPresent_Text_1:
# 208 "data/scripts/water_petition.pory"
	.string "Quek: Your Bag's full. I'll look after it\n"
	.string "for you, then.$"

WaterPetition_EventScript_QuekAfterwards_Text_0:
# 221 "data/scripts/water_petition.pory"
	.string "Quek: I asked a question and I got an\n"
	.string "answer. That's how it's meant to work.$"

WaterPetition_EventScript_QuekAfterwards_Text_1:
# 223 "data/scripts/water_petition.pory"
	.string "Quek: They start digging soon. I'm told\n"
	.string "I have to sign for the shovels.$"

WaterPetition_EventScript_QuekAfterwards_Text_2:
# 225 "data/scripts/water_petition.pory"
	.string "Quek: Three wells, all on time. I haven't\n"
	.string "slept since the vote.$"

ChanguCity_EventScript_PetitionWoman_Text_0:
# 234 "data/scripts/water_petition.pory"
	.string "You signed for it too? Then I'm not the\n"
	.string "only one washing up in a puddle.$"

ChanguCity_EventScript_PetitionWoman_Text_1:
# 236 "data/scripts/water_petition.pory"
	.string "You signed against it? I'm sure you had\n"
	.string "your reasons.\p"
	.string "I'd love to hear them after a bath.$"

ChanguCity_EventScript_PetitionWoman_Text_2:
# 238 "data/scripts/water_petition.pory"
	.string "She's six months old, and she's never\n"
	.string "had a bath she could splash in.$"

ChanguCity_EventScript_PetitionRanger_Text_0:
# 244 "data/scripts/water_petition.pory"
	.string "You spoke up for the Reserve! It can't\n"
	.string "thank you itself, so I will.$"

ChanguCity_EventScript_PetitionRanger_Text_1:
# 246 "data/scripts/water_petition.pory"
	.string "You signed for it? Well, people do need\n"
	.string "water. I only wish they'd ask the Lotad.$"

ChanguCity_EventScript_PetitionRanger_Text_2:
# 248 "data/scripts/water_petition.pory"
	.string "Mend the leaks first, I say. Then fine\n"
	.string "the hotels.\p"
	.string "Then come and talk to us about wells.$"

ChanguCity_EventScript_PetitionRep_Text_0:
# 253 "data/scripts/water_petition.pory"
	.string "Why dig, when the ships are already\n"
	.string "here? Do take a leaflet.\p"
	.string "Marlin Co., Unit 2, the Industrial Park.\p"
	.string "We never close. We never really open,\n"
	.string "either.$"

ChanguCity_EventScript_PetitionOldMan_Text_0:
# 257 "data/scripts/water_petition.pory"
	.string "I signed for it, and then I signed\n"
	.string "against it.\p"
	.string "They made me choose, so I'm still\n"
	.string "choosing.$"

FaberTown_EventScript_PetitionMeru_Text_0:
# 265 "data/scripts/water_petition.pory"
	.string "Meru: I carried forty buckets up here\n"
	.string "today. That's no way to live.$"

FaberTown_EventScript_PetitionMeru_Text_1:
# 266 "data/scripts/water_petition.pory"
	.string "Meru: They should build it, but if one\n"
	.string "pool goes dry, they'll answer to me.$"

FaberTown_EventScript_PetitionOldWoman_Text_0:
# 273 "data/scripts/water_petition.pory"
	.string "I was washed in those falls the day I\n"
	.string "was born.$"

FaberTown_EventScript_PetitionOldWoman_Text_1:
# 274 "data/scripts/water_petition.pory"
	.string "Last night I washed in a cup, so don't\n"
	.string "ask me. I don't know!$"

PinestampTown_EventScript_PetitionFarmerAgainst_Text_0:
# 282 "data/scripts/water_petition.pory"
	.string "You signed the same way I did.\p"
	.string "If our spring's still running next year,\n"
	.string "we'll know why.$"

PinestampTown_EventScript_PetitionFarmerAgainst_Text_1:
# 284 "data/scripts/water_petition.pory"
	.string "You signed for it, then. I won't hold it\n"
	.string "against you.\p"
	.string "I'll just keep an eye on my spring.$"

PinestampTown_EventScript_PetitionFarmerAgainst_Text_2:
# 286 "data/scripts/water_petition.pory"
	.string "Our spring's never stopped. I don't want\n"
	.string "to find out what stops it.$"

PinestampTown_EventScript_PetitionFarmerFor_Text_0:
# 292 "data/scripts/water_petition.pory"
	.string "You signed for it? My pak choi would\n"
	.string "thank you.\p"
	.string "It can't lift its head, or it would.$"

PinestampTown_EventScript_PetitionFarmerFor_Text_1:
# 294 "data/scripts/water_petition.pory"
	.string "You signed against it? Then you can\n"
	.string "come and tell my pak choi yourself.$"

PinestampTown_EventScript_PetitionFarmerFor_Text_2:
# 296 "data/scripts/water_petition.pory"
	.string "It's easy for some to say no. My pak\n"
	.string "choi's had nothing since Tuesday.$"

TelokTown_EventScript_PetitionPalm_Text_0:
# 305 "data/scripts/water_petition.pory"
	.string "Palm: They say a few wells are nothing.\p"
	.string "Palm: They always say it's nothing,\n"
	.string "{PLAYER}.$"

TelokTown_EventScript_PetitionPalm_Text_1:
# 306 "data/scripts/water_petition.pory"
	.string "Palm: People need to drink, though.\n"
	.string "Let's measure it, and be honest.$"

TimahCity_EventScript_PetitionHana_Text_0:
# 315 "data/scripts/water_petition.pory"
	.string "Hana: Orchids drink more than you'd\n"
	.string "think. I've let half the garden go.$"

TimahCity_EventScript_PetitionHana_Text_1:
# 316 "data/scripts/water_petition.pory"
	.string "Hana: I'd still rather lose the garden\n"
	.string "than the wood.$"

TimahCity_EventScript_PetitionRanger_Text_0:
# 325 "data/scripts/water_petition.pory"
	.string "The Reserve starts right behind that\n"
	.string "gatehouse.\p"
	.string "Nobody's asked anybody who lives in it.$"

WaterPetition_EventScript_RangerPresent_Text_0:
# 335 "data/scripts/water_petition.pory"
	.string "You're {PLAYER}! You signed against\n"
	.string "the digging, and we don't forget that.$"

WaterPetition_EventScript_RangerPresent_Text_1:
# 336 "data/scripts/water_petition.pory"
	.string "The Rangers wanted you to have this. It\n"
	.string "grew in the Reserve.$"

WaterPetition_EventScript_RangerPresent_Text_2:
# 339 "data/scripts/water_petition.pory"
	.string "Your Bag's full! It'll keep. It's very\n"
	.string "patient, for a seed.$"

WaterPetition_EventScript_RangerAfterwards_Text_0:
# 349 "data/scripts/water_petition.pory"
	.string "No wells at all! I told the Lotad, and I\n"
	.string "think they took it well.$"

WaterPetition_EventScript_RangerAfterwards_Text_1:
# 351 "data/scripts/water_petition.pory"
	.string "You signed for it, didn't you?\p"
	.string "They promised us three wells, and I'm\n"
	.string "going to count them.$"

WaterPetition_EventScript_RangerAfterwards_Text_2:
# 353 "data/scripts/water_petition.pory"
	.string "They wanted five wells, and they're\n"
	.string "getting three. I'll be counting them.$"
