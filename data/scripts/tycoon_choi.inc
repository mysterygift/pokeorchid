ChoiStory_EventScript_PlaceTelok::
# 10 "data/scripts/tycoon_choi.pory"
	callnative JuranCasino_GetState
# 11 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_NONE
	goto_if_eq ChoiStory_EventScript_PlaceTelok_7
ChoiStory_EventScript_PlaceTelok_5:
# 13 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_EON
	goto_if_ge ChoiStory_EventScript_PlaceTelok_3
# 17 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
# 18 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_4
ChoiStory_EventScript_PlaceTelok_1:
	return

ChoiStory_EventScript_PlaceTelok_2:
# 12 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_3, 1
	goto ChoiStory_EventScript_PlaceTelok_1

ChoiStory_EventScript_PlaceTelok_3:
# 14 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_4
# 15 "data/scripts/tycoon_choi.pory"
	setobjectmovementtype LOCALID_TELOK_CHOI_SAILOR, MOVEMENT_TYPE_FACE_DOWN
	goto ChoiStory_EventScript_PlaceTelok_1

ChoiStory_EventScript_PlaceTelok_6:
# 11 "data/scripts/tycoon_choi.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge ChoiStory_EventScript_PlaceTelok_2
	goto ChoiStory_EventScript_PlaceTelok_5

ChoiStory_EventScript_PlaceTelok_7:
# 11 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_SYS_GAME_CLEAR, ChoiStory_EventScript_PlaceTelok_6
	goto ChoiStory_EventScript_PlaceTelok_5


ChoiStory_EventScript_Crate::
# 25 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_EON
	goto_if_ge ChoiStory_EventScript_Crate_2
ChoiStory_EventScript_Crate_1:
# 28 "data/scripts/tycoon_choi.pory"
	lockall
# 29 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_3, 0
# 30 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_0
# 31 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_1
# 32 "data/scripts/tycoon_choi.pory"
	closemessage
# 33 "data/scripts/tycoon_choi.pory"
	playse SE_PIN
# 34 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TELOK_CHOI_SAILOR, ChoiStory_EventScript_Crate_Movement_0
# 35 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 36 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_2
# 37 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_3
# 38 "data/scripts/tycoon_choi.pory"
	trainerbattle_no_intro TRAINER_CHOI_STORY_BAKRI, ChoiStory_Text_BakriDefeat
# 39 "data/scripts/tycoon_choi.pory"
	setvar VAR_CHOI_STORY, CHOI_STORY_CRATE
# 40 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_4
# 41 "data/scripts/tycoon_choi.pory"
	closemessage
# 42 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 43 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 44 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_TELOK_CHOI_SAILOR
# 45 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TELOK_CHOI_GIRL, ChoiStory_EventScript_Crate_Movement_1
# 46 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 47 "data/scripts/tycoon_choi.pory"
	delay 30
# 48 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 49 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_5
# 50 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_6
# 51 "data/scripts/tycoon_choi.pory"
	closemessage
# 52 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 53 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_TELOK_CHOI_GIRL
# 54 "data/scripts/tycoon_choi.pory"
	delay 30
# 55 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 56 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_7
# 57 "data/scripts/tycoon_choi.pory"
	releaseall
	end

ChoiStory_EventScript_Crate_2:
# 26 "data/scripts/tycoon_choi.pory"
	goto ChoiStory_EventScript_Bakri
	goto ChoiStory_EventScript_Crate_1


ChoiStory_EventScript_Bakri:
# 65 "data/scripts/tycoon_choi.pory"
	lock
# 66 "data/scripts/tycoon_choi.pory"
	faceplayer
# 67 "data/scripts/tycoon_choi.pory"
	goto_if_unset FLAG_CHOI_BAKRI_TALKED, ChoiStory_EventScript_Bakri_2
# 72 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_TYCOON_CHOI_FINISHED, ChoiStory_EventScript_Bakri_3
# 75 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Bakri_Text_4
ChoiStory_EventScript_Bakri_1:
# 77 "data/scripts/tycoon_choi.pory"
	release
	end

ChoiStory_EventScript_Bakri_2:
# 68 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Bakri_Text_0
# 69 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Bakri_Text_1
# 70 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Bakri_Text_2
# 71 "data/scripts/tycoon_choi.pory"
	setflag FLAG_CHOI_BAKRI_TALKED
	goto ChoiStory_EventScript_Bakri_1

ChoiStory_EventScript_Bakri_3:
# 73 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Bakri_Text_3
	goto ChoiStory_EventScript_Bakri_1


ChoiStory_EventScript_TelokHint::
# 83 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CRATE
	goto_if_eq ChoiStory_EventScript_TelokHint_2
# 87 "data/scripts/tycoon_choi.pory"
	setvar VAR_RESULT, FALSE
ChoiStory_EventScript_TelokHint_1:
	return

ChoiStory_EventScript_TelokHint_2:
# 84 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_TelokHint_Text_0
# 85 "data/scripts/tycoon_choi.pory"
	setvar VAR_RESULT, TRUE
	goto ChoiStory_EventScript_TelokHint_1


ChoiStory_EventScript_PlaceTosaPort::
# 98 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_3
# 99 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_4
# 100 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_5
# 101 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_6
# 102 "data/scripts/tycoon_choi.pory"
	switch VAR_CHOI_STORY
# 103 "data/scripts/tycoon_choi.pory"
	case CHOI_STORY_CRATE, ChoiStory_EventScript_PlaceTosaPort_3
# 104 "data/scripts/tycoon_choi.pory"
	case CHOI_STORY_ABOARD, ChoiStory_EventScript_PlaceTosaPort_3
# 106 "data/scripts/tycoon_choi.pory"
	case CHOI_STORY_CHART, ChoiStory_EventScript_PlaceTosaPort_4
# 114 "data/scripts/tycoon_choi.pory"
	case CHOI_STORY_EON, ChoiStory_EventScript_PlaceTosaPort_5
ChoiStory_EventScript_PlaceTosaPort_1:
	return

ChoiStory_EventScript_PlaceTosaPort_3:
# 105 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_3
	goto ChoiStory_EventScript_PlaceTosaPort_1

ChoiStory_EventScript_PlaceTosaPort_4:
# 107 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_4
# 108 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_5
# 109 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_2, 1
# 110 "data/scripts/tycoon_choi.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 111 "data/scripts/tycoon_choi.pory"
	compare VAR_0x8004, 16
	goto_if_eq ChoiStory_EventScript_PlaceTosaPort_7
	goto ChoiStory_EventScript_PlaceTosaPort_1

ChoiStory_EventScript_PlaceTosaPort_5:
# 115 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_4
	goto ChoiStory_EventScript_PlaceTosaPort_1

ChoiStory_EventScript_PlaceTosaPort_6:
# 112 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_1, 1
	goto ChoiStory_EventScript_PlaceTosaPort_1

ChoiStory_EventScript_PlaceTosaPort_7:
# 111 "data/scripts/tycoon_choi.pory"
	compare VAR_0x8005, 35
	goto_if_eq ChoiStory_EventScript_PlaceTosaPort_6
	goto ChoiStory_EventScript_PlaceTosaPort_1


ChoiStory_EventScript_Guard::
# 121 "data/scripts/tycoon_choi.pory"
	lock
# 122 "data/scripts/tycoon_choi.pory"
	faceplayer
# 123 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CRATE
	goto_if_eq ChoiStory_EventScript_Guard_2
# 133 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_3, MSGBOX_YESNO
# 134 "data/scripts/tycoon_choi.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChoiStory_EventScript_Guard_5
ChoiStory_EventScript_Guard_1:
# 140 "data/scripts/tycoon_choi.pory"
	closemessage
# 141 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 142 "data/scripts/tycoon_choi.pory"
	fadescreen FADE_TO_BLACK
# 143 "data/scripts/tycoon_choi.pory"
	warpsilent MAP_SS_TIDAL_CORRIDOR, 2, 11
# 144 "data/scripts/tycoon_choi.pory"
	waitstate
	end

ChoiStory_EventScript_Guard_2:
# 124 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_0
# 125 "data/scripts/tycoon_choi.pory"
	closemessage
# 126 "data/scripts/tycoon_choi.pory"
	playse SE_PIN
# 127 "data/scripts/tycoon_choi.pory"
	applymovement VAR_LAST_TALKED, ChoiStory_EventScript_Guard_Movement_0
# 128 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 129 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_1
# 130 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_2
# 131 "data/scripts/tycoon_choi.pory"
	setvar VAR_CHOI_STORY, CHOI_STORY_ABOARD
	goto ChoiStory_EventScript_Guard_1

ChoiStory_EventScript_Guard_5:
# 135 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_4
# 136 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_PlacePassage::
# 152 "data/scripts/tycoon_choi.pory"
	checktrainerflag TRAINER_CHOI_STORY_OSMAN
	goto_if 1, ChoiStory_EventScript_PlacePassage_2
ChoiStory_EventScript_PlacePassage_1:
# 155 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_ge ChoiStory_EventScript_PlacePassage_5
ChoiStory_EventScript_PlacePassage_4:
	return

ChoiStory_EventScript_PlacePassage_2:
# 153 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
	goto ChoiStory_EventScript_PlacePassage_1

ChoiStory_EventScript_PlacePassage_5:
# 156 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
# 157 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_3
	goto ChoiStory_EventScript_PlacePassage_4


ChoiStory_EventScript_PlaceCabins::
# 164 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_ge ChoiStory_EventScript_PlaceCabins_2
ChoiStory_EventScript_PlaceCabins_1:
	return

ChoiStory_EventScript_PlaceCabins_2:
# 165 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
	goto ChoiStory_EventScript_PlaceCabins_1


ChoiStory_EventScript_GoAshore::
# 172 "data/scripts/tycoon_choi.pory"
	lockall
# 173 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 174 "data/scripts/tycoon_choi.pory"
	fadescreen FADE_TO_BLACK
# 175 "data/scripts/tycoon_choi.pory"
	warpsilent MAP_TOSA_PORT, 16, 35
# 176 "data/scripts/tycoon_choi.pory"
	waitstate
	end


ChoiStory_EventScript_Dinesh::
# 181 "data/scripts/tycoon_choi.pory"
	trainerbattle_single TRAINER_CHOI_STORY_DINESH, ChoiStory_Text_DineshIntro, ChoiStory_Text_DineshDefeat
# 182 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Dinesh_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiStory_EventScript_Osman::
# 189 "data/scripts/tycoon_choi.pory"
	trainerbattle_single TRAINER_CHOI_STORY_OSMAN, ChoiStory_Text_OsmanIntro, ChoiStory_Text_OsmanDefeat, ChoiStory_EventScript_OsmanDefeated
# 190 "data/scripts/tycoon_choi.pory"
	goto ChoiStory_EventScript_OsmanDefeated
	return


ChoiStory_EventScript_OsmanDefeated:
# 194 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_OsmanDefeated_Text_0
# 195 "data/scripts/tycoon_choi.pory"
	closemessage
# 196 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 197 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 198 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_CHOI_SHIP_MATE
# 199 "data/scripts/tycoon_choi.pory"
	delay 20
# 200 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 201 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_ShutInCaptain::
# 209 "data/scripts/tycoon_choi.pory"
	lock
# 210 "data/scripts/tycoon_choi.pory"
	faceplayer
# 211 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShutInCaptain_Text_0
# 212 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShutInCaptain_Text_1
# 213 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShutInCaptain_Text_2
# 214 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_ShipCook::
# 219 "data/scripts/tycoon_choi.pory"
	lock
# 220 "data/scripts/tycoon_choi.pory"
	faceplayer
# 221 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipCook_Text_0
# 222 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_ShipBed::
# 227 "data/scripts/tycoon_choi.pory"
	lockall
# 228 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipBed_Text_0, MSGBOX_YESNO
# 229 "data/scripts/tycoon_choi.pory"
	closemessage
# 230 "data/scripts/tycoon_choi.pory"
	compare VAR_RESULT, YES
	goto_if_eq ChoiStory_EventScript_ShipBed_2
ChoiStory_EventScript_ShipBed_1:
# 233 "data/scripts/tycoon_choi.pory"
	releaseall
	end

ChoiStory_EventScript_ShipBed_2:
# 231 "data/scripts/tycoon_choi.pory"
	call Common_EventScript_OutOfCenterPartyHeal
	goto ChoiStory_EventScript_ShipBed_1


ChoiStory_EventScript_ShipSailor::
# 238 "data/scripts/tycoon_choi.pory"
	lock
# 239 "data/scripts/tycoon_choi.pory"
	faceplayer
# 240 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipSailor_Text_0
# 241 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_ShipBowls::
# 246 "data/scripts/tycoon_choi.pory"
	lockall
# 247 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipBowls_Text_0
# 248 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_ShipLetter::
# 254 "data/scripts/tycoon_choi.pory"
	lockall
# 255 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipLetter_Text_0
# 256 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_ShipAccounts::
# 261 "data/scripts/tycoon_choi.pory"
	lockall
# 262 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipAccounts_Text_0
# 263 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_ShipWingull::
# 268 "data/scripts/tycoon_choi.pory"
	lock
# 269 "data/scripts/tycoon_choi.pory"
	faceplayer
# 270 "data/scripts/tycoon_choi.pory"
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
# 271 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipWingull_Text_0
# 272 "data/scripts/tycoon_choi.pory"
	waitmoncry
# 273 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_Phillip::
# 278 "data/scripts/tycoon_choi.pory"
	trainerbattle_single TRAINER_PHILLIP, ChoiStory_Text_PhillipIntro, ChoiStory_Text_PhillipDefeat
# 279 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Phillip_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiStory_EventScript_Leonard::
# 286 "data/scripts/tycoon_choi.pory"
	trainerbattle_single TRAINER_LEONARD, ChoiStory_Text_LeonardIntro, ChoiStory_Text_LeonardDefeat
# 287 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Leonard_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiStory_EventScript_ShipPorthole::
# 294 "data/scripts/tycoon_choi.pory"
	lockall
# 295 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipPorthole_Text_0
# 296 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_Cabin1::
# 300 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Cabin1_Text_0, MSGBOX_SIGN
	return


ChoiStory_EventScript_Cabin2::
# 301 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Cabin2_Text_0, MSGBOX_SIGN
	return


ChoiStory_EventScript_Cabin3::
# 302 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Cabin3_Text_0, MSGBOX_SIGN
	return


ChoiStory_EventScript_Cabin4::
# 303 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Cabin4_Text_0, MSGBOX_SIGN
	return


ChoiStory_EventScript_PlaceHold::
# 309 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_ABOARD
	goto_if_eq ChoiStory_EventScript_PlaceHold_2
# 312 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
ChoiStory_EventScript_PlaceHold_1:
	return

ChoiStory_EventScript_PlaceHold_2:
# 310 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_1, 1
	goto ChoiStory_EventScript_PlaceHold_1


ChoiStory_EventScript_HoldPorter::
# 318 "data/scripts/tycoon_choi.pory"
	lock
# 319 "data/scripts/tycoon_choi.pory"
	faceplayer
# 320 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_HoldPorter_Text_0
# 321 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_HoldCage::
# 326 "data/scripts/tycoon_choi.pory"
	lockall
# 327 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_HoldCage_Text_0
# 328 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_HoldCage2::
# 333 "data/scripts/tycoon_choi.pory"
	lockall
# 334 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_HoldCage2_Text_0
# 335 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_HoldCrates::
# 340 "data/scripts/tycoon_choi.pory"
	lockall
# 341 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_HoldCrates_Text_0
# 342 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_Hold::
# 348 "data/scripts/tycoon_choi.pory"
	lockall
# 349 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_1, 0
# 350 "data/scripts/tycoon_choi.pory"
	hidefollower
# 351 "data/scripts/tycoon_choi.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 352 "data/scripts/tycoon_choi.pory"
	compare VAR_0x8005, 8
	goto_if_eq ChoiStory_EventScript_Hold_2
# 355 "data/scripts/tycoon_choi.pory"
	compare VAR_0x8005, 10
	goto_if_eq ChoiStory_EventScript_Hold_3
ChoiStory_EventScript_Hold_1:
# 359 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Hold_Movement_2
# 360 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 361 "data/scripts/tycoon_choi.pory"
	buffertrainername STR_VAR_1, TRAINER_TYCOON_CHOI
# 362 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_0
# 363 "data/scripts/tycoon_choi.pory"
	closemessage
# 364 "data/scripts/tycoon_choi.pory"
	playse SE_PIN
# 365 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_CHOI_SHIP_CHOI, ChoiStory_EventScript_Hold_Movement_3
# 366 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 367 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_1
# 368 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_2
# 369 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_3
# 370 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_4
# 371 "data/scripts/tycoon_choi.pory"
	trainerbattle_no_intro TRAINER_TYCOON_CHOI, ChoiStory_Text_ChoiDefeat
# 372 "data/scripts/tycoon_choi.pory"
	buffertrainername STR_VAR_1, TRAINER_TYCOON_CHOI
# 373 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_5
# 374 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, ChoiStory_EventScript_Hold_7
# 377 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_7
ChoiStory_EventScript_Hold_6:
# 379 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_8
# 380 "data/scripts/tycoon_choi.pory"
	closemessage
# 381 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_CHOI_SHIP_CHOI, ChoiStory_EventScript_Hold_Movement_4
# 382 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 383 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 384 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_CHOI_SHIP_CHOI
# 385 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 386 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_CHOI_SHIP_PORTER
# 387 "data/scripts/tycoon_choi.pory"
	delay 30
# 388 "data/scripts/tycoon_choi.pory"
	playse SE_M_WHIRLPOOL
# 389 "data/scripts/tycoon_choi.pory"
	waitse
# 390 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 391 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_9
# 392 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_10
# 393 "data/scripts/tycoon_choi.pory"
	setvar VAR_CHOI_STORY, CHOI_STORY_CHART
# 394 "data/scripts/tycoon_choi.pory"
	setvar VAR_0x8006, VOYAGE_DEST_EON
# 395 "data/scripts/tycoon_choi.pory"
	callnative Voyage_BufferCode
# 396 "data/scripts/tycoon_choi.pory"
	playfanfare MUS_OBTAIN_ITEM
# 397 "data/scripts/tycoon_choi.pory"
	message ChoiStory_EventScript_Hold_Text_11
# 398 "data/scripts/tycoon_choi.pory"
	waitmessage
# 399 "data/scripts/tycoon_choi.pory"
	waitfanfare
# 400 "data/scripts/tycoon_choi.pory"
	waitbuttonpress
# 401 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_12
# 402 "data/scripts/tycoon_choi.pory"
	releaseall
	end

ChoiStory_EventScript_Hold_2:
# 353 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Hold_Movement_0
# 354 "data/scripts/tycoon_choi.pory"
	waitmovement 0
	goto ChoiStory_EventScript_Hold_1

ChoiStory_EventScript_Hold_3:
# 356 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Hold_Movement_1
# 357 "data/scripts/tycoon_choi.pory"
	waitmovement 0
	goto ChoiStory_EventScript_Hold_1

ChoiStory_EventScript_Hold_7:
# 375 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_6
	goto ChoiStory_EventScript_Hold_6


ChoiStory_EventScript_Jetty::
# 412 "data/scripts/tycoon_choi.pory"
	lockall
# 413 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_1, 0
# 414 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_2, 0
# 415 "data/scripts/tycoon_choi.pory"
	hidefollower
# 416 "data/scripts/tycoon_choi.pory"
	delay 30
# 417 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Jetty_Movement_0
# 418 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 419 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_0
# 420 "data/scripts/tycoon_choi.pory"
	closemessage
# 421 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TOSA_PORT_CHOI_GIRL, ChoiStory_EventScript_Jetty_Movement_1
# 422 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 423 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_1
# 424 "data/scripts/tycoon_choi.pory"
	closemessage
# 425 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Jetty_Movement_2
# 426 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 427 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_2
# 428 "data/scripts/tycoon_choi.pory"
	closemessage
# 429 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TOSA_PORT_CHOI_GIRL, ChoiStory_EventScript_Jetty_Movement_3
# 430 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 431 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_3
# 432 "data/scripts/tycoon_choi.pory"
	closemessage
# 433 "data/scripts/tycoon_choi.pory"
	playse SE_M_MORNING_SUN
# 434 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 435 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_TOSA_PORT_CHOI_GIRL
# 436 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_6
# 437 "data/scripts/tycoon_choi.pory"
	addobject LOCALID_TOSA_PORT_LATIAS
# 438 "data/scripts/tycoon_choi.pory"
	waitse
# 439 "data/scripts/tycoon_choi.pory"
	delay 20
# 440 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 441 "data/scripts/tycoon_choi.pory"
	playmoncry SPECIES_LATIAS, CRY_MODE_NORMAL
# 442 "data/scripts/tycoon_choi.pory"
	waitmoncry
# 443 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TOSA_PORT_LATIAS, ChoiStory_EventScript_Jetty_Movement_4
# 444 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 445 "data/scripts/tycoon_choi.pory"
	playse SE_M_FLY
# 446 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TOSA_PORT_LATIAS, ChoiStory_EventScript_Jetty_Movement_5
# 447 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 448 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_TOSA_PORT_LATIAS
# 449 "data/scripts/tycoon_choi.pory"
	delay 40
# 450 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Jetty_Movement_0
# 451 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 452 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_4
# 453 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_VOYAGE_EON, ChoiStory_EventScript_Jetty_2
# 456 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_6
ChoiStory_EventScript_Jetty_1:
# 458 "data/scripts/tycoon_choi.pory"
	call ChoiStory_EventScript_TheWord
# 459 "data/scripts/tycoon_choi.pory"
	setvar VAR_CHOI_STORY, CHOI_STORY_EON
# 460 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_7
# 461 "data/scripts/tycoon_choi.pory"
	releaseall
	end

ChoiStory_EventScript_Jetty_2:
# 454 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_5
	goto ChoiStory_EventScript_Jetty_1


ChoiStory_EventScript_TheWord:
# 467 "data/scripts/tycoon_choi.pory"
	setvar VAR_0x8006, VOYAGE_DEST_EON
# 468 "data/scripts/tycoon_choi.pory"
	callnative Voyage_BufferCode
# 469 "data/scripts/tycoon_choi.pory"
	playfanfare MUS_OBTAIN_ITEM
# 470 "data/scripts/tycoon_choi.pory"
	message ChoiStory_EventScript_TheWord_Text_0
# 471 "data/scripts/tycoon_choi.pory"
	waitmessage
# 472 "data/scripts/tycoon_choi.pory"
	waitfanfare
# 473 "data/scripts/tycoon_choi.pory"
	waitbuttonpress
# 474 "data/scripts/tycoon_choi.pory"
	closemessage
	return


ChoiStory_EventScript_Captain::
# 480 "data/scripts/tycoon_choi.pory"
	lock
# 481 "data/scripts/tycoon_choi.pory"
	faceplayer
# 482 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_eq ChoiStory_EventScript_Captain_2
# 487 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_VOYAGE_EON, ChoiStory_EventScript_Captain_5
# 490 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Captain_Text_2
# 491 "data/scripts/tycoon_choi.pory"
	call ChoiStory_EventScript_TheWord
ChoiStory_EventScript_Captain_4:
# 493 "data/scripts/tycoon_choi.pory"
	release
	end

ChoiStory_EventScript_Captain_2:
# 483 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Captain_Text_0
# 484 "data/scripts/tycoon_choi.pory"
	release
	end

ChoiStory_EventScript_Captain_5:
# 488 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Captain_Text_1
	goto ChoiStory_EventScript_Captain_4


ChoiStory_EventScript_JettyGirl::
# 498 "data/scripts/tycoon_choi.pory"
	lock
# 499 "data/scripts/tycoon_choi.pory"
	faceplayer
# 500 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_JettyGirl_Text_0
# 501 "data/scripts/tycoon_choi.pory"
	release
	end


# 34 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Crate_Movement_0:
# 34 "data/scripts/tycoon_choi.pory"
	face_player
# 34 "data/scripts/tycoon_choi.pory"
	emote_exclamation_mark
# 34 "data/scripts/tycoon_choi.pory"
	delay_16
# 34 "data/scripts/tycoon_choi.pory"
	delay_16
	step_end

# 45 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Crate_Movement_1:
# 45 "data/scripts/tycoon_choi.pory"
	face_player
	step_end

# 127 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Guard_Movement_0:
# 127 "data/scripts/tycoon_choi.pory"
	emote_exclamation_mark
# 127 "data/scripts/tycoon_choi.pory"
	delay_16
# 127 "data/scripts/tycoon_choi.pory"
	delay_16
	step_end

# 353 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_0:
# 353 "data/scripts/tycoon_choi.pory"
	walk_down
	step_end

# 356 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_1:
# 356 "data/scripts/tycoon_choi.pory"
	walk_up
	step_end

# 359 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_2:
# 359 "data/scripts/tycoon_choi.pory"
	walk_left
# 359 "data/scripts/tycoon_choi.pory"
	face_left
	step_end

# 365 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_3:
# 365 "data/scripts/tycoon_choi.pory"
	face_right
# 365 "data/scripts/tycoon_choi.pory"
	emote_question_mark
# 365 "data/scripts/tycoon_choi.pory"
	delay_16
# 365 "data/scripts/tycoon_choi.pory"
	delay_16
	step_end

# 381 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_4:
# 381 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 381 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 381 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 381 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 381 "data/scripts/tycoon_choi.pory"
	walk_fast_down
	step_end

# 417 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_0:
# 417 "data/scripts/tycoon_choi.pory"
	face_right
	step_end

# 421 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_1:
# 421 "data/scripts/tycoon_choi.pory"
	emote_heart
	step_end

# 425 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_2:
# 425 "data/scripts/tycoon_choi.pory"
	face_left
	step_end

# 429 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_3:
# 429 "data/scripts/tycoon_choi.pory"
	walk_right
	step_end

# 443 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_4:
# 443 "data/scripts/tycoon_choi.pory"
	delay_16
# 443 "data/scripts/tycoon_choi.pory"
	delay_16
# 443 "data/scripts/tycoon_choi.pory"
	emote_heart
# 443 "data/scripts/tycoon_choi.pory"
	delay_16
# 443 "data/scripts/tycoon_choi.pory"
	delay_16
# 443 "data/scripts/tycoon_choi.pory"
	delay_16
# 443 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 443 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 443 "data/scripts/tycoon_choi.pory"
	walk_fast_up
# 443 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 443 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 443 "data/scripts/tycoon_choi.pory"
	face_left
	step_end

# 446 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_5:
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 446 "data/scripts/tycoon_choi.pory"
	walk_faster_left
	step_end

ChoiStory_EventScript_Crate_Text_0:
# 30 "data/scripts/tycoon_choi.pory"
	.string "SAILOR: Out of the way, miss! This goes\n"
	.string "to the ship by noon, and the boss\l"
	.string "doesn't wait.$"

ChoiStory_EventScript_Crate_Text_1:
# 31 "data/scripts/tycoon_choi.pory"
	.string "The girl doesn't move. She doesn't say a\n"
	.string "word, either.$"

ChoiStory_EventScript_Crate_Text_2:
# 36 "data/scripts/tycoon_choi.pory"
	.string "SAILOR: And what are you staring at?\n"
	.string "…Hang on. I know that face. You're the\l"
	.string "one from the casino!\p"
	.string "Mr. Choi asked about you. Quietly. He\n"
	.string "asks about everything quietly.$"

ChoiStory_EventScript_Crate_Text_3:
# 37 "data/scripts/tycoon_choi.pory"
	.string "SAILOR: I'm sorry. If I'm late with this\n"
	.string "crate, I'm finished. I'd rather go\l"
	.string "through you than explain it to him.$"

ChoiStory_EventScript_Crate_Text_4:
# 40 "data/scripts/tycoon_choi.pory"
	.string "SAILOR: That's it, then. That's me done.\p"
	.string "Don't open it. Nobody opens anything\n"
	.string "with the star on. Nobody asks, and\l"
	.string "nobody opens.$"

ChoiStory_EventScript_Crate_Text_5:
# 49 "data/scripts/tycoon_choi.pory"
	.string "He's left the crate behind. There's a\n"
	.string "gold star stamped on the side, with four\l"
	.string "points, like a compass.\p"
	.string "“MERIDIAN LINES. To the Meridian Star,\n"
	.string "at the jetty, Tosa Port. For the hold. Do\l"
	.string "not open.”$"

ChoiStory_EventScript_Crate_Text_6:
# 50 "data/scripts/tycoon_choi.pory"
	.string "The girl lifts the lid. There's a net\n"
	.string "inside, folded very small, as fine as silk\l"
	.string "and as strong as wire. It's the sort\l"
	.string "you'd use for something that flies.\p"
	.string "She looks at it for a long time. Then she\n"
	.string "closes the lid, puts the crate in your\l"
	.string "arms, and points towards the sea.$"

ChoiStory_EventScript_Crate_Text_7:
# 56 "data/scripts/tycoon_choi.pory"
	.string "When you look up from the label, there's\n"
	.string "nobody there.$"

ChoiStory_EventScript_Bakri_Text_0:
# 68 "data/scripts/tycoon_choi.pory"
	.string "BAKRI: Oh. It's you. Don't worry, I'm not\n"
	.string "angry. I haven't the energy.\p"
	.string "I never got the crate to the ship, did\n"
	.string "I? Nobody said anything. Mr. Choi never\l"
	.string "says anything.$"

ChoiStory_EventScript_Bakri_Text_1:
# 69 "data/scripts/tycoon_choi.pory"
	.string "BAKRI: The next morning the bank\n"
	.string "wanted the loan on my mother's house\l"
	.string "back, all of it, by Friday. My brother\l"
	.string "lost his job at the docks. My wife's\l"
	.string "gone to her sister's, with the children.\p"
	.string "Nobody at Tosa Port will take me on. Not\n"
	.string "as a deckhand, not to sweep the quay.\l"
	.string "They don't say why. They just look past\l"
	.string "me.$"

ChoiStory_EventScript_Bakri_Text_2:
# 70 "data/scripts/tycoon_choi.pory"
	.string "BAKRI: I worked for him nine years. I\n"
	.string "never once asked what was in the boxes.\l"
	.string "I thought that made me safe.$"

ChoiStory_EventScript_Bakri_Text_3:
# 73 "data/scripts/tycoon_choi.pory"
	.string "BAKRI: They say Mr. Choi's under arrest.\n"
	.string "I keep waiting to feel better.\p"
	.string "The captain of the Meridian Star came\n"
	.string "by. He says she's going to carry rice\l"
	.string "again, and he could use a deckhand who\l"
	.string "doesn't ask questions. I told him I'll\l"
	.string "start asking.$"

ChoiStory_EventScript_Bakri_Text_4:
# 75 "data/scripts/tycoon_choi.pory"
	.string "BAKRI: I sit here and watch the boats.\n"
	.string "It's all I'm good for now, apparently.$"

ChoiStory_EventScript_TelokHint_Text_0:
# 84 "data/scripts/tycoon_choi.pory"
	.string "Is that crate for the ship at Tosa\n"
	.string "Port? It's got the gold star on it.\l"
	.string "Meridian Lines, that is. Mr. Choi's\l"
	.string "company.\p"
	.string "He gave the town a new clock last year.\n"
	.string "Everybody says how kind he is. Nobody\l"
	.string "says it while his men are about.$"

ChoiStory_EventScript_Guard_Text_0:
# 124 "data/scripts/tycoon_choi.pory"
	.string "Nobody comes aboard the Meridian Star.\n"
	.string "Mr. Choi's orders.$"

ChoiStory_EventScript_Guard_Text_1:
# 129 "data/scripts/tycoon_choi.pory"
	.string "…That's got the star on. That's for the\n"
	.string "hold. Where's Bakri?\p"
	.string "No. Don't tell me. I don't want to know.\n"
	.string "Mr. Choi wanted that crate this morning.$"

ChoiStory_EventScript_Guard_Text_2:
# 130 "data/scripts/tycoon_choi.pory"
	.string "Take it down to the hold. It's round the\n"
	.string "passage and down the stairs at the far\l"
	.string "end. And whatever you see down there,\l"
	.string "you didn't.\p"
	.string "Nobody on this ship has ever seen\n"
	.string "anything.$"

ChoiStory_EventScript_Guard_Text_3:
# 133 "data/scripts/tycoon_choi.pory"
	.string "It's the one with the crate. Are you\n"
	.string "going aboard?$"

ChoiStory_EventScript_Guard_Text_4:
# 135 "data/scripts/tycoon_choi.pory"
	.string "Good. Neither would I.$"

ChoiStory_EventScript_Dinesh_Text_0:
# 182 "data/scripts/tycoon_choi.pory"
	.string "This was a decent ship once. We carried\n"
	.string "rice, and furniture, and somebody's\l"
	.string "grand piano.\p"
	.string "Then Mr. Choi bought us, and we were\n"
	.string "carrying boxes that growled. You learn\l"
	.string "not to hear them.$"

ChoiStory_EventScript_OsmanDefeated_Text_0:
# 194 "data/scripts/tycoon_choi.pory"
	.string "Go on down, then. It makes no\n"
	.string "difference now. Mr. Choi doesn't keep\l"
	.string "anybody who loses. Not a deckhand, not\l"
	.string "a First Mate.\p"
	.string "I told the captain I'd look after his\n"
	.string "ship, and look at us. Two cages in the\l"
	.string "hold, and no captain. He's in the first\l"
	.string "cabin, if you want to know where we're\l"
	.string "going. And I never said so.$"

ChoiStory_EventScript_ShutInCaptain_Text_0:
# 211 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: Who's there? If it's the cook\n"
	.string "again, I'm still not hungry.\p"
	.string "…You aren't one of mine. I'm the captain.\n"
	.string "I was, at any rate. I owed some money,\l"
	.string "and Choi bought the debt. The ship came\l"
	.string "with it, and he painted his star on her\l"
	.string "bow.$"

ChoiStory_EventScript_ShutInCaptain_Text_1:
# 212 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: We're sailing for an island\n"
	.string "that isn't on any chart but mine. I drew\l"
	.string "it when I was no older than you are.\p"
	.string "Two Pokémon live there, a red one and a\n"
	.string "blue one. They've never done anybody\l"
	.string "any harm. Did you see the cages?$"

ChoiStory_EventScript_ShutInCaptain_Text_2:
# 213 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: I said I wouldn't steer, so I'm\n"
	.string "shut in here, and Choi has my chart. Get\l"
	.string "it back for me. Please.$"

ChoiStory_EventScript_ShipCook_Text_0:
# 221 "data/scripts/tycoon_choi.pory"
	.string "Mr. Choi eats alone, at six, and he sends\n"
	.string "everything back. He never says what's\l"
	.string "wrong with it. He just looks at the\l"
	.string "plate.\p"
	.string "I trained for six years in Lumiose City!\n"
	.string "You look worn out. Have a lie-down on\l"
	.string "that bed, if you like. Nobody's using it.$"

ChoiStory_EventScript_ShipBed_Text_0:
# 228 "data/scripts/tycoon_choi.pory"
	.string "It's a very clean bed. You could lie\n"
	.string "down, just for a moment.$"

ChoiStory_EventScript_ShipSailor_Text_0:
# 240 "data/scripts/tycoon_choi.pory"
	.string "There's been a girl following us. I saw\n"
	.string "her on the quay at Telok, and I saw her\l"
	.string "again when we tied up here.\p"
	.string "Nobody walks that fast. I looked the\n"
	.string "other way for one moment, and there was\l"
	.string "only something red, a long way up.$"

ChoiStory_EventScript_ShipBowls_Text_0:
# 247 "data/scripts/tycoon_choi.pory"
	.string "There are eleven bowls of soup on the\n"
	.string "table, and nobody's touched them.\l"
	.string "Nobody eats until Mr. Choi has.$"

ChoiStory_EventScript_ShipLetter_Text_0:
# 255 "data/scripts/tycoon_choi.pory"
	.string "There's a letter beside the soup bowls.\p"
	.string "“The pier is yours whenever you want it.\n"
	.string "It's quiet, and nobody here asks any\l"
	.string "questions. F.”$"

ChoiStory_EventScript_ShipAccounts_Text_0:
# 262 "data/scripts/tycoon_choi.pory"
	.string "It's the ship's account book.\p"
	.string "“Fuel. Rope. Two cages, large. Two\n"
	.string "blankets, the soft sort. One net, silk,\l"
	.string "from Telok. Crew's wages: stopped.”$"

ChoiStory_EventScript_ShipWingull_Text_0:
# 271 "data/scripts/tycoon_choi.pory"
	.string "Wingull: Pihyoh! It's found a fish head,\n"
	.string "and it isn't going to share.$"

ChoiStory_EventScript_Phillip_Text_0:
# 279 "data/scripts/tycoon_choi.pory"
	.string "We're the Cleanup Brothers! We came\n"
	.string "with the ship. Nobody's ever asked us\l"
	.string "whose side we're on.\p"
	.string "We're on the side of a clean floor.$"

ChoiStory_EventScript_Leonard_Text_0:
# 287 "data/scripts/tycoon_choi.pory"
	.string "I found a long red feather out on deck.\n"
	.string "It was warm! I put it in a jar, and in the\l"
	.string "morning the jar was empty.$"

ChoiStory_EventScript_ShipPorthole_Text_0:
# 295 "data/scripts/tycoon_choi.pory"
	.string "There's a fine view of Tosa Port.\n"
	.string "Somebody has drawn a little\l"
	.string "four-pointed star in the steam on the\l"
	.string "glass, and then rubbed it out.$"

ChoiStory_EventScript_Cabin1_Text_0:
# 300 "data/scripts/tycoon_choi.pory"
	.string "Cabin 1. The Captain.$"

ChoiStory_EventScript_Cabin2_Text_0:
# 301 "data/scripts/tycoon_choi.pory"
	.string "Cabin 2. The Cook.$"

ChoiStory_EventScript_Cabin3_Text_0:
# 302 "data/scripts/tycoon_choi.pory"
	.string "Cabin 3. The Crew.$"

ChoiStory_EventScript_Cabin4_Text_0:
# 303 "data/scripts/tycoon_choi.pory"
	.string "Cabin 4. Mr. Choi. Don't knock.$"

ChoiStory_EventScript_HoldPorter_Text_0:
# 320 "data/scripts/tycoon_choi.pory"
	.string "There's no way round here. It's nets\n"
	.string "from the floor to the ceiling, and I'm\l"
	.string "not shifting them twice.$"

ChoiStory_EventScript_HoldCage_Text_0:
# 327 "data/scripts/tycoon_choi.pory"
	.string "There's a cage inside, as big as a garden\n"
	.string "shed, with a soft blanket on the floor.\l"
	.string "It's empty.\p"
	.string "There's a label on the door. “HERS.”$"

ChoiStory_EventScript_HoldCage2_Text_0:
# 334 "data/scripts/tycoon_choi.pory"
	.string "There's another empty cage in this one.\n"
	.string "“HIS.”$"

ChoiStory_EventScript_HoldCrates_Text_0:
# 341 "data/scripts/tycoon_choi.pory"
	.string "Crates with the gold star on. Every one\n"
	.string "has holes in the lid, and every one is\l"
	.string "empty.$"

ChoiStory_EventScript_Hold_Text_0:
# 362 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: Put it down by\n"
	.string "the cages. Then go.$"

ChoiStory_EventScript_Hold_Text_1:
# 367 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: You aren't\n"
	.string "Bakri.\p"
	.string "No. You're the Champion. Lee's little\n"
	.string "problem.$"

ChoiStory_EventScript_Hold_Text_2:
# 368 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: Team Torrent's\n"
	.string "Pokémon went round Tosa in my ships.\l"
	.string "Boats don't ask what's in the boxes.\l"
	.string "I've always liked that about boats.\p"
	.string "You've cost me that. I don't mind.\n"
	.string "Torrent was small.$"

ChoiStory_EventScript_Hold_Text_3:
# 369 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: There's an\n"
	.string "island on no chart but one. Two Pokémon\l"
	.string "live there, a red one and a blue one.\l"
	.string "Nobody has ever owned either.\p"
	.string "People will pay anything for what\n"
	.string "nobody's ever owned. And afterwards,\l"
	.string "they owe me. That's the part I want.$"

ChoiStory_EventScript_Hold_Text_4:
# 370 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: We sail on the\n"
	.string "tide. Stand aside, or be moved.$"

ChoiStory_EventScript_Hold_Text_5:
# 373 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: …\p"
	.string "Keep the ship. It was never the ship I\n"
	.string "wanted.$"

ChoiStory_EventScript_Hold_Text_6:
# 375 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: There's always\n"
	.string "another boat. Team Torrent left a good\l"
	.string "many behind. They'll go cheap.$"

ChoiStory_EventScript_Hold_Text_7:
# 377 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: There's always\n"
	.string "another boat. Team Torrent has a good\l"
	.string "many, and at the rate you're going,\l"
	.string "they'll soon go cheap.$"

ChoiStory_EventScript_Hold_Text_8:
# 379 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: And there's\n"
	.string "always a quiet pier somewhere, where\l"
	.string "nobody asks questions.\p"
	.string "I remember everybody who costs me\n"
	.string "money, {PLAYER}. Everybody.$"

ChoiStory_EventScript_Hold_Text_9:
# 391 "data/scripts/tycoon_choi.pory"
	.string "There's a splash, and then the sound of\n"
	.string "an engine, getting further away.$"

ChoiStory_EventScript_Hold_Text_10:
# 392 "data/scripts/tycoon_choi.pory"
	.string "Something's been left on top of the\n"
	.string "cages. It's a chart of the sea, drawn by\l"
	.string "hand. There's an island on it that isn't\l"
	.string "on any other.\p"
	.string "Choi didn't drop it. It's been put there,\n"
	.string "square to the edge, for you to find.$"

ChoiStory_EventScript_Hold_Text_11:
# 397 "data/scripts/tycoon_choi.pory"
	.string "There's a word written beside it:\n"
	.string "“{STR_VAR_1}”.$"

ChoiStory_EventScript_Hold_Text_12:
# 401 "data/scripts/tycoon_choi.pory"
	.string "The captain will want to see this. It's\n"
	.string "gone very quiet upstairs.$"

ChoiStory_EventScript_Jetty_Text_0:
# 419 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: The crew let me out and went\n"
	.string "to look for another job. She's my ship\l"
	.string "again!\p"
	.string "Is that my chart? I never thought I'd\n"
	.string "see it again. I drew it when I was a…$"

ChoiStory_EventScript_Jetty_Text_1:
# 423 "data/scripts/tycoon_choi.pory"
	.string "Somebody's humming behind you.$"

ChoiStory_EventScript_Jetty_Text_2:
# 427 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: I know that tune! There's only\n"
	.string "one place I've ever heard it.$"

ChoiStory_EventScript_Jetty_Text_3:
# 431 "data/scripts/tycoon_choi.pory"
	.string "The quiet girl takes the chart out of\n"
	.string "your hands, and looks at it for a long\l"
	.string "time. Then she gives it back to you, and\l"
	.string "smiles.$"

ChoiStory_EventScript_Jetty_Text_4:
# 452 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: …Well. She must have followed\n"
	.string "us all the way from home, to see what we\l"
	.string "were up to.\p"
	.string "There are two of them. You'll only find\n"
	.string "the red one by day. The blue one comes\l"
	.string "out at night, and he isn't so friendly.$"

ChoiStory_EventScript_Jetty_Text_5:
# 454 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: You've already been there?\n"
	.string "Then you know what I'm talking about. I\l"
	.string "hope you wiped your feet.$"

ChoiStory_EventScript_Jetty_Text_6:
# 456 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: I'm not going back. I nearly\n"
	.string "led Choi there, and I couldn't look them\l"
	.string "in the eye. But I think you've just been\l"
	.string "invited.\p"
	.string "Find the old sailor in Wavebreak Town.\n"
	.string "He won't say he knows the way until he\l"
	.string "hears the word on that chart.$"

ChoiStory_EventScript_Jetty_Text_7:
# 460 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: I'll stay here until she's had\n"
	.string "a good scrub. If you forget that word,\l"
	.string "come and ask me.$"

ChoiStory_EventScript_TheWord_Text_0:
# 470 "data/scripts/tycoon_choi.pory"
	.string "The word on the chart is\n"
	.string "“{STR_VAR_1}”.$"

ChoiStory_EventScript_Captain_Text_0:
# 483 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: You're back! Come and stand\n"
	.string "by the gangway, out of the wind, and\l"
	.string "tell me what happened.$"

ChoiStory_EventScript_Captain_Text_1:
# 488 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: How are the pair of them? If\n"
	.string "you hear her humming, stop and listen.\l"
	.string "It's worth missing a tide for.\p"
	.string "We've sanded that star off her bow. It\n"
	.string "took three days. It went deeper than\l"
	.string "the paint.$"

ChoiStory_EventScript_Captain_Text_2:
# 490 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: Tell the old sailor in\n"
	.string "Wavebreak Town the word on that chart,\l"
	.string "and he'll take you to the island.$"

ChoiStory_EventScript_JettyGirl_Text_0:
# 500 "data/scripts/tycoon_choi.pory"
	.string "She's humming. She looks past you, at\n"
	.string "the gangway.$"

ChoiStory_Text_BakriDefeat::
# 61 "data/scripts/tycoon_choi.pory"
	.string "No. No, no, no…$"

ChoiStory_Text_DineshIntro::
# 185 "data/scripts/tycoon_choi.pory"
	.string "Deliveries go to the hold. You aren't\n"
	.string "even wearing a hat! Who let you aboard?$"

ChoiStory_Text_DineshDefeat::
# 186 "data/scripts/tycoon_choi.pory"
	.string "Man overboard!$"

ChoiStory_Text_OsmanIntro::
# 205 "data/scripts/tycoon_choi.pory"
	.string "I'm the First Mate, and these are the\n"
	.string "only stairs to the hold. Mr. Choi isn't\l"
	.string "seeing anybody.\p"
	.string "…I don't care what's in that crate. I\n"
	.string "know who you are.$"

ChoiStory_Text_OsmanDefeat::
# 206 "data/scripts/tycoon_choi.pory"
	.string "That's me sunk.$"

ChoiStory_Text_PhillipIntro::
# 282 "data/scripts/tycoon_choi.pory"
	.string "Mr. Choi checks the floors with a white\n"
	.string "glove. A white glove! I need to take it\l"
	.string "out on somebody.$"

ChoiStory_Text_PhillipDefeat::
# 283 "data/scripts/tycoon_choi.pory"
	.string "Little brother, I lost!$"

ChoiStory_Text_LeonardIntro::
# 290 "data/scripts/tycoon_choi.pory"
	.string "Mind where you're standing! I've only\n"
	.string "just mopped that. Now you've made me\l"
	.string "cross.$"

ChoiStory_Text_LeonardDefeat::
# 291 "data/scripts/tycoon_choi.pory"
	.string "Big brother, I lost!$"

ChoiStory_Text_ChoiDefeat::
# 406 "data/scripts/tycoon_choi.pory"
	.string "Noted.$"
