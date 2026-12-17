ChoiStory_EventScript_PlaceTelok::
# 8 "data/scripts/tycoon_choi.pory"
	callnative JuranCasino_GetState
# 9 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_NONE
	goto_if_eq ChoiStory_EventScript_PlaceTelok_5
ChoiStory_EventScript_PlaceTelok_3:
# 12 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
ChoiStory_EventScript_PlaceTelok_1:
	return

ChoiStory_EventScript_PlaceTelok_2:
# 10 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_3, 1
	goto ChoiStory_EventScript_PlaceTelok_1

ChoiStory_EventScript_PlaceTelok_4:
# 9 "data/scripts/tycoon_choi.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge ChoiStory_EventScript_PlaceTelok_2
	goto ChoiStory_EventScript_PlaceTelok_3

ChoiStory_EventScript_PlaceTelok_5:
# 9 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_SYS_GAME_CLEAR, ChoiStory_EventScript_PlaceTelok_4
	goto ChoiStory_EventScript_PlaceTelok_3


ChoiStory_EventScript_Crate::
# 19 "data/scripts/tycoon_choi.pory"
	lockall
# 20 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_3, 0
# 21 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_0
# 22 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_1
# 23 "data/scripts/tycoon_choi.pory"
	closemessage
# 24 "data/scripts/tycoon_choi.pory"
	playse SE_PIN
# 25 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TELOK_CHOI_SAILOR, ChoiStory_EventScript_Crate_Movement_0
# 26 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 27 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_2
# 28 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_3
# 29 "data/scripts/tycoon_choi.pory"
	trainerbattle_no_intro TRAINER_CHOI_STORY_BAKRI, ChoiStory_Text_BakriDefeat
# 30 "data/scripts/tycoon_choi.pory"
	setvar VAR_CHOI_STORY, CHOI_STORY_CARROTS
# 31 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_4
# 32 "data/scripts/tycoon_choi.pory"
	closemessage
# 33 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 34 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 35 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_TELOK_CHOI_SAILOR
# 36 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TELOK_CHOI_GIRL, ChoiStory_EventScript_Crate_Movement_1
# 37 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 38 "data/scripts/tycoon_choi.pory"
	delay 30
# 39 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 40 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_5
# 41 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_6
# 42 "data/scripts/tycoon_choi.pory"
	closemessage
# 43 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 44 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_TELOK_CHOI_GIRL
# 45 "data/scripts/tycoon_choi.pory"
	delay 30
# 46 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 47 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Crate_Text_7
# 48 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_TelokHint::
# 56 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CARROTS
	goto_if_eq ChoiStory_EventScript_TelokHint_2
# 60 "data/scripts/tycoon_choi.pory"
	setvar VAR_RESULT, FALSE
ChoiStory_EventScript_TelokHint_1:
	return

ChoiStory_EventScript_TelokHint_2:
# 57 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_TelokHint_Text_0
# 58 "data/scripts/tycoon_choi.pory"
	setvar VAR_RESULT, TRUE
	goto ChoiStory_EventScript_TelokHint_1


ChoiStory_EventScript_PlaceTosaPort::
# 71 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_3
# 72 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_4
# 73 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_5
# 74 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_6
# 75 "data/scripts/tycoon_choi.pory"
	switch VAR_CHOI_STORY
# 76 "data/scripts/tycoon_choi.pory"
	case CHOI_STORY_CARROTS, ChoiStory_EventScript_PlaceTosaPort_3
# 77 "data/scripts/tycoon_choi.pory"
	case CHOI_STORY_ABOARD, ChoiStory_EventScript_PlaceTosaPort_3
# 79 "data/scripts/tycoon_choi.pory"
	case CHOI_STORY_CHART, ChoiStory_EventScript_PlaceTosaPort_4
# 87 "data/scripts/tycoon_choi.pory"
	case CHOI_STORY_EON, ChoiStory_EventScript_PlaceTosaPort_5
ChoiStory_EventScript_PlaceTosaPort_1:
	return

ChoiStory_EventScript_PlaceTosaPort_3:
# 78 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_3
	goto ChoiStory_EventScript_PlaceTosaPort_1

ChoiStory_EventScript_PlaceTosaPort_4:
# 80 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_4
# 81 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_5
# 82 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_2, 1
# 83 "data/scripts/tycoon_choi.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 84 "data/scripts/tycoon_choi.pory"
	compare VAR_0x8004, 16
	goto_if_eq ChoiStory_EventScript_PlaceTosaPort_7
	goto ChoiStory_EventScript_PlaceTosaPort_1

ChoiStory_EventScript_PlaceTosaPort_5:
# 88 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_4
	goto ChoiStory_EventScript_PlaceTosaPort_1

ChoiStory_EventScript_PlaceTosaPort_6:
# 85 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_1, 1
	goto ChoiStory_EventScript_PlaceTosaPort_1

ChoiStory_EventScript_PlaceTosaPort_7:
# 84 "data/scripts/tycoon_choi.pory"
	compare VAR_0x8005, 35
	goto_if_eq ChoiStory_EventScript_PlaceTosaPort_6
	goto ChoiStory_EventScript_PlaceTosaPort_1


ChoiStory_EventScript_Guard::
# 94 "data/scripts/tycoon_choi.pory"
	lock
# 95 "data/scripts/tycoon_choi.pory"
	faceplayer
# 96 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CARROTS
	goto_if_eq ChoiStory_EventScript_Guard_2
# 106 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_3, MSGBOX_YESNO
# 107 "data/scripts/tycoon_choi.pory"
	compare VAR_RESULT, NO
	goto_if_eq ChoiStory_EventScript_Guard_5
ChoiStory_EventScript_Guard_1:
# 113 "data/scripts/tycoon_choi.pory"
	closemessage
# 114 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 115 "data/scripts/tycoon_choi.pory"
	fadescreen FADE_TO_BLACK
# 116 "data/scripts/tycoon_choi.pory"
	warpsilent MAP_SS_TIDAL_CORRIDOR, 2, 11
# 117 "data/scripts/tycoon_choi.pory"
	waitstate
	end

ChoiStory_EventScript_Guard_2:
# 97 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_0
# 98 "data/scripts/tycoon_choi.pory"
	closemessage
# 99 "data/scripts/tycoon_choi.pory"
	playse SE_PIN
# 100 "data/scripts/tycoon_choi.pory"
	applymovement VAR_LAST_TALKED, ChoiStory_EventScript_Guard_Movement_0
# 101 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 102 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_1
# 103 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_2
# 104 "data/scripts/tycoon_choi.pory"
	setvar VAR_CHOI_STORY, CHOI_STORY_ABOARD
	goto ChoiStory_EventScript_Guard_1

ChoiStory_EventScript_Guard_5:
# 108 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Guard_Text_4
# 109 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_PlacePassage::
# 125 "data/scripts/tycoon_choi.pory"
	checktrainerflag TRAINER_CHOI_STORY_OSMAN
	goto_if 1, ChoiStory_EventScript_PlacePassage_2
ChoiStory_EventScript_PlacePassage_1:
# 128 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_ge ChoiStory_EventScript_PlacePassage_5
ChoiStory_EventScript_PlacePassage_4:
	return

ChoiStory_EventScript_PlacePassage_2:
# 126 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
	goto ChoiStory_EventScript_PlacePassage_1

ChoiStory_EventScript_PlacePassage_5:
# 129 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
# 130 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_3
	goto ChoiStory_EventScript_PlacePassage_4


ChoiStory_EventScript_PlaceCabins::
# 137 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_ge ChoiStory_EventScript_PlaceCabins_2
ChoiStory_EventScript_PlaceCabins_1:
	return

ChoiStory_EventScript_PlaceCabins_2:
# 138 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
	goto ChoiStory_EventScript_PlaceCabins_1


ChoiStory_EventScript_GoAshore::
# 145 "data/scripts/tycoon_choi.pory"
	lockall
# 146 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 147 "data/scripts/tycoon_choi.pory"
	fadescreen FADE_TO_BLACK
# 148 "data/scripts/tycoon_choi.pory"
	warpsilent MAP_TOSA_PORT, 16, 35
# 149 "data/scripts/tycoon_choi.pory"
	waitstate
	end


ChoiStory_EventScript_Dinesh::
# 154 "data/scripts/tycoon_choi.pory"
	trainerbattle_single TRAINER_CHOI_STORY_DINESH, ChoiStory_Text_DineshIntro, ChoiStory_Text_DineshDefeat
# 155 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Dinesh_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiStory_EventScript_Osman::
# 162 "data/scripts/tycoon_choi.pory"
	trainerbattle_single TRAINER_CHOI_STORY_OSMAN, ChoiStory_Text_OsmanIntro, ChoiStory_Text_OsmanDefeat, ChoiStory_EventScript_OsmanDefeated
# 163 "data/scripts/tycoon_choi.pory"
	goto ChoiStory_EventScript_OsmanDefeated
	return


ChoiStory_EventScript_OsmanDefeated:
# 167 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_OsmanDefeated_Text_0
# 168 "data/scripts/tycoon_choi.pory"
	closemessage
# 169 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 170 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 171 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_CHOI_SHIP_MATE
# 172 "data/scripts/tycoon_choi.pory"
	delay 20
# 173 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 174 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_ShutInCaptain::
# 182 "data/scripts/tycoon_choi.pory"
	lock
# 183 "data/scripts/tycoon_choi.pory"
	faceplayer
# 184 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShutInCaptain_Text_0
# 185 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShutInCaptain_Text_1
# 186 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShutInCaptain_Text_2
# 187 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_ShipCook::
# 192 "data/scripts/tycoon_choi.pory"
	lock
# 193 "data/scripts/tycoon_choi.pory"
	faceplayer
# 194 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipCook_Text_0
# 195 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_ShipBed::
# 200 "data/scripts/tycoon_choi.pory"
	lockall
# 201 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipBed_Text_0, MSGBOX_YESNO
# 202 "data/scripts/tycoon_choi.pory"
	closemessage
# 203 "data/scripts/tycoon_choi.pory"
	compare VAR_RESULT, YES
	goto_if_eq ChoiStory_EventScript_ShipBed_2
ChoiStory_EventScript_ShipBed_1:
# 206 "data/scripts/tycoon_choi.pory"
	releaseall
	end

ChoiStory_EventScript_ShipBed_2:
# 204 "data/scripts/tycoon_choi.pory"
	call Common_EventScript_OutOfCenterPartyHeal
	goto ChoiStory_EventScript_ShipBed_1


ChoiStory_EventScript_ShipSailor::
# 211 "data/scripts/tycoon_choi.pory"
	lock
# 212 "data/scripts/tycoon_choi.pory"
	faceplayer
# 213 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipSailor_Text_0
# 214 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_ShipBowls::
# 219 "data/scripts/tycoon_choi.pory"
	lockall
# 220 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipBowls_Text_0
# 221 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_ShipLetter::
# 227 "data/scripts/tycoon_choi.pory"
	lockall
# 228 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipLetter_Text_0
# 229 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_ShipAccounts::
# 234 "data/scripts/tycoon_choi.pory"
	lockall
# 235 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipAccounts_Text_0
# 236 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_ShipWingull::
# 241 "data/scripts/tycoon_choi.pory"
	lock
# 242 "data/scripts/tycoon_choi.pory"
	faceplayer
# 243 "data/scripts/tycoon_choi.pory"
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
# 244 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipWingull_Text_0
# 245 "data/scripts/tycoon_choi.pory"
	waitmoncry
# 246 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_Phillip::
# 251 "data/scripts/tycoon_choi.pory"
	trainerbattle_single TRAINER_PHILLIP, ChoiStory_Text_PhillipIntro, ChoiStory_Text_PhillipDefeat
# 252 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Phillip_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiStory_EventScript_Leonard::
# 259 "data/scripts/tycoon_choi.pory"
	trainerbattle_single TRAINER_LEONARD, ChoiStory_Text_LeonardIntro, ChoiStory_Text_LeonardDefeat
# 260 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Leonard_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiStory_EventScript_ShipPorthole::
# 267 "data/scripts/tycoon_choi.pory"
	lockall
# 268 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_ShipPorthole_Text_0
# 269 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_Cabin1::
# 273 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Cabin1_Text_0, MSGBOX_SIGN
	return


ChoiStory_EventScript_Cabin2::
# 274 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Cabin2_Text_0, MSGBOX_SIGN
	return


ChoiStory_EventScript_Cabin3::
# 275 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Cabin3_Text_0, MSGBOX_SIGN
	return


ChoiStory_EventScript_Cabin4::
# 276 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Cabin4_Text_0, MSGBOX_SIGN
	return


ChoiStory_EventScript_PlaceHold::
# 282 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_ABOARD
	goto_if_eq ChoiStory_EventScript_PlaceHold_2
# 285 "data/scripts/tycoon_choi.pory"
	setflag FLAG_TEMP_2
ChoiStory_EventScript_PlaceHold_1:
	return

ChoiStory_EventScript_PlaceHold_2:
# 283 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_1, 1
	goto ChoiStory_EventScript_PlaceHold_1


ChoiStory_EventScript_HoldPorter::
# 291 "data/scripts/tycoon_choi.pory"
	lock
# 292 "data/scripts/tycoon_choi.pory"
	faceplayer
# 293 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_HoldPorter_Text_0
# 294 "data/scripts/tycoon_choi.pory"
	release
	end


ChoiStory_EventScript_HoldCage::
# 299 "data/scripts/tycoon_choi.pory"
	lockall
# 300 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_HoldCage_Text_0
# 301 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_HoldCage2::
# 306 "data/scripts/tycoon_choi.pory"
	lockall
# 307 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_HoldCage2_Text_0
# 308 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_HoldCarrots::
# 313 "data/scripts/tycoon_choi.pory"
	lockall
# 314 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_HoldCarrots_Text_0
# 315 "data/scripts/tycoon_choi.pory"
	releaseall
	end


ChoiStory_EventScript_Hold::
# 321 "data/scripts/tycoon_choi.pory"
	lockall
# 322 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_1, 0
# 323 "data/scripts/tycoon_choi.pory"
	hidefollower
# 324 "data/scripts/tycoon_choi.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 325 "data/scripts/tycoon_choi.pory"
	compare VAR_0x8005, 8
	goto_if_eq ChoiStory_EventScript_Hold_2
# 328 "data/scripts/tycoon_choi.pory"
	compare VAR_0x8005, 10
	goto_if_eq ChoiStory_EventScript_Hold_3
ChoiStory_EventScript_Hold_1:
# 332 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Hold_Movement_2
# 333 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 334 "data/scripts/tycoon_choi.pory"
	buffertrainername STR_VAR_1, TRAINER_TYCOON_CHOI
# 335 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_0
# 336 "data/scripts/tycoon_choi.pory"
	closemessage
# 337 "data/scripts/tycoon_choi.pory"
	playse SE_PIN
# 338 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_CHOI_SHIP_CHOI, ChoiStory_EventScript_Hold_Movement_3
# 339 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 340 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_1
# 341 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_2
# 342 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_3
# 343 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_4
# 344 "data/scripts/tycoon_choi.pory"
	trainerbattle_no_intro TRAINER_TYCOON_CHOI, ChoiStory_Text_ChoiDefeat
# 345 "data/scripts/tycoon_choi.pory"
	buffertrainername STR_VAR_1, TRAINER_TYCOON_CHOI
# 346 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_5
# 347 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, ChoiStory_EventScript_Hold_7
# 350 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_7
ChoiStory_EventScript_Hold_6:
# 352 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_8
# 353 "data/scripts/tycoon_choi.pory"
	closemessage
# 354 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_CHOI_SHIP_CHOI, ChoiStory_EventScript_Hold_Movement_4
# 355 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 356 "data/scripts/tycoon_choi.pory"
	playse SE_EXIT
# 357 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_CHOI_SHIP_CHOI
# 358 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 359 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_CHOI_SHIP_PORTER
# 360 "data/scripts/tycoon_choi.pory"
	delay 30
# 361 "data/scripts/tycoon_choi.pory"
	playse SE_M_WHIRLPOOL
# 362 "data/scripts/tycoon_choi.pory"
	waitse
# 363 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 364 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_9
# 365 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_10
# 366 "data/scripts/tycoon_choi.pory"
	setvar VAR_CHOI_STORY, CHOI_STORY_CHART
# 367 "data/scripts/tycoon_choi.pory"
	setvar VAR_0x8006, VOYAGE_DEST_EON
# 368 "data/scripts/tycoon_choi.pory"
	callnative Voyage_BufferCode
# 369 "data/scripts/tycoon_choi.pory"
	playfanfare MUS_OBTAIN_ITEM
# 370 "data/scripts/tycoon_choi.pory"
	message ChoiStory_EventScript_Hold_Text_11
# 371 "data/scripts/tycoon_choi.pory"
	waitmessage
# 372 "data/scripts/tycoon_choi.pory"
	waitfanfare
# 373 "data/scripts/tycoon_choi.pory"
	waitbuttonpress
# 374 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_12
# 375 "data/scripts/tycoon_choi.pory"
	releaseall
	end

ChoiStory_EventScript_Hold_2:
# 326 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Hold_Movement_0
# 327 "data/scripts/tycoon_choi.pory"
	waitmovement 0
	goto ChoiStory_EventScript_Hold_1

ChoiStory_EventScript_Hold_3:
# 329 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Hold_Movement_1
# 330 "data/scripts/tycoon_choi.pory"
	waitmovement 0
	goto ChoiStory_EventScript_Hold_1

ChoiStory_EventScript_Hold_7:
# 348 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Hold_Text_6
	goto ChoiStory_EventScript_Hold_6


ChoiStory_EventScript_Jetty::
# 385 "data/scripts/tycoon_choi.pory"
	lockall
# 386 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_1, 0
# 387 "data/scripts/tycoon_choi.pory"
	setvar VAR_TEMP_2, 0
# 388 "data/scripts/tycoon_choi.pory"
	hidefollower
# 389 "data/scripts/tycoon_choi.pory"
	delay 30
# 390 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Jetty_Movement_0
# 391 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 392 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_0
# 393 "data/scripts/tycoon_choi.pory"
	closemessage
# 394 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TOSA_PORT_CHOI_GIRL, ChoiStory_EventScript_Jetty_Movement_1
# 395 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 396 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_1
# 397 "data/scripts/tycoon_choi.pory"
	closemessage
# 398 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Jetty_Movement_2
# 399 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 400 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_2
# 401 "data/scripts/tycoon_choi.pory"
	closemessage
# 402 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TOSA_PORT_CHOI_GIRL, ChoiStory_EventScript_Jetty_Movement_3
# 403 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 404 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_3
# 405 "data/scripts/tycoon_choi.pory"
	closemessage
# 406 "data/scripts/tycoon_choi.pory"
	playse SE_M_MORNING_SUN
# 407 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 408 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_TOSA_PORT_CHOI_GIRL
# 409 "data/scripts/tycoon_choi.pory"
	clearflag FLAG_TEMP_6
# 410 "data/scripts/tycoon_choi.pory"
	addobject LOCALID_TOSA_PORT_LATIAS
# 411 "data/scripts/tycoon_choi.pory"
	waitse
# 412 "data/scripts/tycoon_choi.pory"
	delay 20
# 413 "data/scripts/tycoon_choi.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 414 "data/scripts/tycoon_choi.pory"
	playmoncry SPECIES_LATIAS, CRY_MODE_NORMAL
# 415 "data/scripts/tycoon_choi.pory"
	waitmoncry
# 416 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TOSA_PORT_LATIAS, ChoiStory_EventScript_Jetty_Movement_4
# 417 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 418 "data/scripts/tycoon_choi.pory"
	playse SE_M_FLY
# 419 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_TOSA_PORT_LATIAS, ChoiStory_EventScript_Jetty_Movement_5
# 420 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 421 "data/scripts/tycoon_choi.pory"
	removeobject LOCALID_TOSA_PORT_LATIAS
# 422 "data/scripts/tycoon_choi.pory"
	delay 40
# 423 "data/scripts/tycoon_choi.pory"
	applymovement LOCALID_PLAYER, ChoiStory_EventScript_Jetty_Movement_0
# 424 "data/scripts/tycoon_choi.pory"
	waitmovement 0
# 425 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_4
# 426 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_VOYAGE_EON, ChoiStory_EventScript_Jetty_2
# 429 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_6
ChoiStory_EventScript_Jetty_1:
# 431 "data/scripts/tycoon_choi.pory"
	call ChoiStory_EventScript_TheWord
# 432 "data/scripts/tycoon_choi.pory"
	setvar VAR_CHOI_STORY, CHOI_STORY_EON
# 433 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_7
# 434 "data/scripts/tycoon_choi.pory"
	releaseall
	end

ChoiStory_EventScript_Jetty_2:
# 427 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Jetty_Text_5
	goto ChoiStory_EventScript_Jetty_1


ChoiStory_EventScript_TheWord:
# 440 "data/scripts/tycoon_choi.pory"
	setvar VAR_0x8006, VOYAGE_DEST_EON
# 441 "data/scripts/tycoon_choi.pory"
	callnative Voyage_BufferCode
# 442 "data/scripts/tycoon_choi.pory"
	playfanfare MUS_OBTAIN_ITEM
# 443 "data/scripts/tycoon_choi.pory"
	message ChoiStory_EventScript_TheWord_Text_0
# 444 "data/scripts/tycoon_choi.pory"
	waitmessage
# 445 "data/scripts/tycoon_choi.pory"
	waitfanfare
# 446 "data/scripts/tycoon_choi.pory"
	waitbuttonpress
# 447 "data/scripts/tycoon_choi.pory"
	closemessage
	return


ChoiStory_EventScript_Captain::
# 453 "data/scripts/tycoon_choi.pory"
	lock
# 454 "data/scripts/tycoon_choi.pory"
	faceplayer
# 455 "data/scripts/tycoon_choi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_eq ChoiStory_EventScript_Captain_2
# 460 "data/scripts/tycoon_choi.pory"
	goto_if_set FLAG_VOYAGE_EON, ChoiStory_EventScript_Captain_5
# 463 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Captain_Text_2
# 464 "data/scripts/tycoon_choi.pory"
	call ChoiStory_EventScript_TheWord
ChoiStory_EventScript_Captain_4:
# 466 "data/scripts/tycoon_choi.pory"
	release
	end

ChoiStory_EventScript_Captain_2:
# 456 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Captain_Text_0
# 457 "data/scripts/tycoon_choi.pory"
	release
	end

ChoiStory_EventScript_Captain_5:
# 461 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_Captain_Text_1
	goto ChoiStory_EventScript_Captain_4


ChoiStory_EventScript_JettyGirl::
# 471 "data/scripts/tycoon_choi.pory"
	lock
# 472 "data/scripts/tycoon_choi.pory"
	faceplayer
# 473 "data/scripts/tycoon_choi.pory"
	msgbox ChoiStory_EventScript_JettyGirl_Text_0
# 474 "data/scripts/tycoon_choi.pory"
	release
	end


# 25 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Crate_Movement_0:
# 25 "data/scripts/tycoon_choi.pory"
	face_player
# 25 "data/scripts/tycoon_choi.pory"
	emote_exclamation_mark
# 25 "data/scripts/tycoon_choi.pory"
	delay_16
# 25 "data/scripts/tycoon_choi.pory"
	delay_16
	step_end

# 36 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Crate_Movement_1:
# 36 "data/scripts/tycoon_choi.pory"
	face_player
	step_end

# 100 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Guard_Movement_0:
# 100 "data/scripts/tycoon_choi.pory"
	emote_exclamation_mark
# 100 "data/scripts/tycoon_choi.pory"
	delay_16
# 100 "data/scripts/tycoon_choi.pory"
	delay_16
	step_end

# 326 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_0:
# 326 "data/scripts/tycoon_choi.pory"
	walk_down
	step_end

# 329 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_1:
# 329 "data/scripts/tycoon_choi.pory"
	walk_up
	step_end

# 332 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_2:
# 332 "data/scripts/tycoon_choi.pory"
	walk_left
# 332 "data/scripts/tycoon_choi.pory"
	face_left
	step_end

# 338 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_3:
# 338 "data/scripts/tycoon_choi.pory"
	face_right
# 338 "data/scripts/tycoon_choi.pory"
	emote_exclamation_mark
# 338 "data/scripts/tycoon_choi.pory"
	delay_16
# 338 "data/scripts/tycoon_choi.pory"
	delay_16
	step_end

# 354 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Hold_Movement_4:
# 354 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 354 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 354 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 354 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 354 "data/scripts/tycoon_choi.pory"
	walk_fast_down
	step_end

# 390 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_0:
# 390 "data/scripts/tycoon_choi.pory"
	face_right
	step_end

# 394 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_1:
# 394 "data/scripts/tycoon_choi.pory"
	emote_heart
	step_end

# 398 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_2:
# 398 "data/scripts/tycoon_choi.pory"
	face_left
	step_end

# 402 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_3:
# 402 "data/scripts/tycoon_choi.pory"
	walk_right
	step_end

# 416 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_4:
# 416 "data/scripts/tycoon_choi.pory"
	delay_16
# 416 "data/scripts/tycoon_choi.pory"
	delay_16
# 416 "data/scripts/tycoon_choi.pory"
	emote_heart
# 416 "data/scripts/tycoon_choi.pory"
	delay_16
# 416 "data/scripts/tycoon_choi.pory"
	delay_16
# 416 "data/scripts/tycoon_choi.pory"
	delay_16
# 416 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 416 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 416 "data/scripts/tycoon_choi.pory"
	walk_fast_up
# 416 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 416 "data/scripts/tycoon_choi.pory"
	walk_fast_left
# 416 "data/scripts/tycoon_choi.pory"
	face_left
	step_end

# 419 "data/scripts/tycoon_choi.pory"
ChoiStory_EventScript_Jetty_Movement_5:
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
# 419 "data/scripts/tycoon_choi.pory"
	walk_faster_left
	step_end

ChoiStory_EventScript_Crate_Text_0:
# 21 "data/scripts/tycoon_choi.pory"
	.string "SAILOR: Out of the way, miss! These\n"
	.string "carrots won't carry themselves, and the\l"
	.string "boss is hungry.$"

ChoiStory_EventScript_Crate_Text_1:
# 22 "data/scripts/tycoon_choi.pory"
	.string "The girl doesn't move. She doesn't say a\n"
	.string "word, either.$"

ChoiStory_EventScript_Crate_Text_2:
# 27 "data/scripts/tycoon_choi.pory"
	.string "SAILOR: And what are you staring at?\n"
	.string "…Hang on. I know that face. You're the\l"
	.string "one from the casino!\p"
	.string "The boss has got your photograph up\n"
	.string "over the chart table. It's got holes in\l"
	.string "it, from the darts.$"

ChoiStory_EventScript_Crate_Text_3:
# 28 "data/scripts/tycoon_choi.pory"
	.string "SAILOR: If I bring you back as well as\n"
	.string "the carrots, I'll get the whole weekend\l"
	.string "off!$"

ChoiStory_EventScript_Crate_Text_4:
# 31 "data/scripts/tycoon_choi.pory"
	.string "SAILOR: Keep them! Every carrot in\n"
	.string "Telok, that's the order. It's been the\l"
	.string "same order every week for a month.\p"
	.string "I joined up to see the world, and all\n"
	.string "I've seen is greengrocers.$"

ChoiStory_EventScript_Crate_Text_5:
# 40 "data/scripts/tycoon_choi.pory"
	.string "He's left the crate behind. There's a\n"
	.string "label on the lid.\p"
	.string "“CARROTS. To the Twenty-Four Carrot,\n"
	.string "at the jetty, Tosa Port. Leave them\l"
	.string "outside the cabin, and don't knock.”$"

ChoiStory_EventScript_Crate_Text_6:
# 41 "data/scripts/tycoon_choi.pory"
	.string "The girl hums a few notes. It isn't a\n"
	.string "tune you know. Then she puts the crate\l"
	.string "in your arms, and points towards the\l"
	.string "sea.$"

ChoiStory_EventScript_Crate_Text_7:
# 47 "data/scripts/tycoon_choi.pory"
	.string "When you look up from the label, there's\n"
	.string "nobody there.$"

ChoiStory_EventScript_TelokHint_Text_0:
# 57 "data/scripts/tycoon_choi.pory"
	.string "Is that crate for the ship at Tosa\n"
	.string "Port? There's been a sailor here every\l"
	.string "week, buying up the carrots.\p"
	.string "We're a peaceful town, but we'd like a\n"
	.string "carrot now and then.$"

ChoiStory_EventScript_Guard_Text_0:
# 97 "data/scripts/tycoon_choi.pory"
	.string "Nobody comes aboard the Twenty-Four\n"
	.string "Carrot. Those are the boss's orders, and\l"
	.string "the boss is in a mood.$"

ChoiStory_EventScript_Guard_Text_1:
# 102 "data/scripts/tycoon_choi.pory"
	.string "…Are those carrots? Why didn't you say\n"
	.string "so? We ran out at breakfast, and it's\l"
	.string "been dreadful in there!$"

ChoiStory_EventScript_Guard_Text_2:
# 103 "data/scripts/tycoon_choi.pory"
	.string "Take them down to the hold. It's round\n"
	.string "the passage and down the stairs at the\l"
	.string "far end. And whatever you do, don't ask\l"
	.string "about the cages.\p"
	.string "…I didn't say anything about cages.$"

ChoiStory_EventScript_Guard_Text_3:
# 106 "data/scripts/tycoon_choi.pory"
	.string "It's the one with the carrots! Are you\n"
	.string "going aboard?$"

ChoiStory_EventScript_Guard_Text_4:
# 108 "data/scripts/tycoon_choi.pory"
	.string "I don't blame you.$"

ChoiStory_EventScript_Dinesh_Text_0:
# 155 "data/scripts/tycoon_choi.pory"
	.string "This was a decent ship once. We carried\n"
	.string "rice, and furniture, and somebody's\l"
	.string "grand piano.\p"
	.string "Then Tycoon Choi bought us, and we were\n"
	.string "carrying boxes that growled. Now it's\l"
	.string "carrots.$"

ChoiStory_EventScript_OsmanDefeated_Text_0:
# 167 "data/scripts/tycoon_choi.pory"
	.string "Go on down, then. I've had enough of it.\n"
	.string "I told the captain I'd look after the\l"
	.string "ship, and look at us. We've got two\l"
	.string "cages in the hold and no captain.\p"
	.string "It's the first cabin, if you want to\n"
	.string "know where we're going. And I never said\l"
	.string "so.$"

ChoiStory_EventScript_ShutInCaptain_Text_0:
# 184 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: Who's there? If it's carrot\n"
	.string "soup again, you can take it away.\p"
	.string "…You aren't one of mine. I'm the captain.\n"
	.string "I was, at any rate. I owed some money,\l"
	.string "and Tycoon Choi bought the debt. The\l"
	.string "ship came with it.$"

ChoiStory_EventScript_ShutInCaptain_Text_1:
# 185 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: We're sailing for an island\n"
	.string "that isn't on any chart but mine. I drew\l"
	.string "it when I was no older than you are.\p"
	.string "Two Pokémon live there, a red one and a\n"
	.string "blue one. They've never done anybody\l"
	.string "any harm. Did you see the cages?$"

ChoiStory_EventScript_ShutInCaptain_Text_2:
# 186 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: I said I wouldn't steer, so I'm\n"
	.string "shut in here, and Choi has my chart. Get\l"
	.string "it back for me. Please.$"

ChoiStory_EventScript_ShipCook_Text_0:
# 194 "data/scripts/tycoon_choi.pory"
	.string "Carrot soup. Carrot pie. Carrot curry,\n"
	.string "with the carrots cut up to look like\l"
	.string "prawns.\p"
	.string "I trained for six years in Lumiose City!\n"
	.string "You look worn out. Have a lie-down on\l"
	.string "that bed, if you like. Nobody's using it.$"

ChoiStory_EventScript_ShipBed_Text_0:
# 201 "data/scripts/tycoon_choi.pory"
	.string "It's a very clean bed. You could lie\n"
	.string "down, just for a moment.$"

ChoiStory_EventScript_ShipSailor_Text_0:
# 213 "data/scripts/tycoon_choi.pory"
	.string "There's been a girl following us. I saw\n"
	.string "her on the quay at Telok, and I saw her\l"
	.string "again when we tied up here.\p"
	.string "Nobody walks that fast. I looked the\n"
	.string "other way for one moment, and there was\l"
	.string "only something red, a long way up.$"

ChoiStory_EventScript_ShipBowls_Text_0:
# 220 "data/scripts/tycoon_choi.pory"
	.string "There are eleven soup bowls on the\n"
	.string "table, and they've all been licked clean.$"

ChoiStory_EventScript_ShipLetter_Text_0:
# 228 "data/scripts/tycoon_choi.pory"
	.string "There's a letter beside the soup bowls.\p"
	.string "“The pier is yours whenever you want it.\n"
	.string "It's quiet, and nobody here asks any\l"
	.string "questions. Bring your own lunch. F.”$"

ChoiStory_EventScript_ShipAccounts_Text_0:
# 235 "data/scripts/tycoon_choi.pory"
	.string "It's the ship's account book.\p"
	.string "“Fuel. Carrots. Rope. Carrots. Two\n"
	.string "cages, large. Carrots. Two blankets, the\l"
	.string "soft sort. Carrots.”$"

ChoiStory_EventScript_ShipWingull_Text_0:
# 244 "data/scripts/tycoon_choi.pory"
	.string "Wingull: Pihyoh! It's found a carrot,\n"
	.string "and it isn't going to share.$"

ChoiStory_EventScript_Phillip_Text_0:
# 252 "data/scripts/tycoon_choi.pory"
	.string "We're the Cleanup Brothers! We came\n"
	.string "with the ship. Nobody's ever asked us\l"
	.string "whose side we're on.\p"
	.string "We're on the side of a clean floor.$"

ChoiStory_EventScript_Leonard_Text_0:
# 260 "data/scripts/tycoon_choi.pory"
	.string "I found a long red feather out on deck.\n"
	.string "It was warm! I put it in a jar, and in the\l"
	.string "morning the jar was empty.$"

ChoiStory_EventScript_ShipPorthole_Text_0:
# 268 "data/scripts/tycoon_choi.pory"
	.string "There's a fine view of Tosa Port.\n"
	.string "Somebody has drawn a carrot in the\l"
	.string "steam on the glass.$"

ChoiStory_EventScript_Cabin1_Text_0:
# 273 "data/scripts/tycoon_choi.pory"
	.string "Cabin 1. The Captain.$"

ChoiStory_EventScript_Cabin2_Text_0:
# 274 "data/scripts/tycoon_choi.pory"
	.string "Cabin 2. The Cook.$"

ChoiStory_EventScript_Cabin3_Text_0:
# 275 "data/scripts/tycoon_choi.pory"
	.string "Cabin 3. The Crew.$"

ChoiStory_EventScript_Cabin4_Text_0:
# 276 "data/scripts/tycoon_choi.pory"
	.string "Cabin 4. Tycoon Choi. Leave the carrots\n"
	.string "outside, and don't knock.$"

ChoiStory_EventScript_HoldPorter_Text_0:
# 293 "data/scripts/tycoon_choi.pory"
	.string "There's no way round here. It's nets\n"
	.string "from the floor to the ceiling, and I'm\l"
	.string "not shifting them twice.$"

ChoiStory_EventScript_HoldCage_Text_0:
# 300 "data/scripts/tycoon_choi.pory"
	.string "There's a cage inside, as big as a garden\n"
	.string "shed, with a soft blanket on the floor.\l"
	.string "It's empty.\p"
	.string "There's a label on the door. “HERS.”$"

ChoiStory_EventScript_HoldCage2_Text_0:
# 307 "data/scripts/tycoon_choi.pory"
	.string "There's another empty cage in this one.\n"
	.string "“HIS.”$"

ChoiStory_EventScript_HoldCarrots_Text_0:
# 314 "data/scripts/tycoon_choi.pory"
	.string "Carrots. You could feed every Rapidash\n"
	.string "in Tosa.$"

ChoiStory_EventScript_Hold_Text_0:
# 335 "data/scripts/tycoon_choi.pory"
	.string "(Crunch.)\p"
	.string "TYCOON {STR_VAR_1}: Leave them\n"
	.string "outside the cabin, I said. And don't\l"
	.string "knock.$"

ChoiStory_EventScript_Hold_Text_1:
# 340 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: Ah. The farmer.\n"
	.string "(Crunch.) I ought to have known. You can\l"
	.string "always taste who grew it.$"

ChoiStory_EventScript_Hold_Text_2:
# 341 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: You've cost me\n"
	.string "a very good customer. Who do you think\l"
	.string "carried Team Torrent's Pokémon about\l"
	.string "for them?\p"
	.string "Boats don't ask what's in the boxes.\n"
	.string "I've always liked that about boats.$"

ChoiStory_EventScript_Hold_Text_3:
# 342 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: But I'm tired of\n"
	.string "carrying other people's things. There's\l"
	.string "an island that isn't on any chart,\l"
	.string "except for the one in my pocket.\p"
	.string "Two Pokémon live there, a red one and a\n"
	.string "blue one, and nobody has ever owned\l"
	.string "either of them.$"

ChoiStory_EventScript_Hold_Text_4:
# 343 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: Do you know\n"
	.string "what people will pay for something\l"
	.string "nobody's ever owned? Nor do I. I can't\l"
	.string "wait to find out.\p"
	.string "We sail on the tide. (Crunch.) You can\n"
	.string "swim home, or we can settle up now.$"

ChoiStory_EventScript_Hold_Text_5:
# 346 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: Keep the ship.\n"
	.string "I've had my money's worth out of it, and\l"
	.string "it smells of carrots.\p"
	.string "I wonder why that is.$"

ChoiStory_EventScript_Hold_Text_6:
# 348 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: There's always\n"
	.string "another boat. Team Torrent left a good\l"
	.string "many behind, and they're going very\l"
	.string "cheap.$"

ChoiStory_EventScript_Hold_Text_7:
# 350 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: There's always\n"
	.string "another boat. Team Torrent has a good\l"
	.string "many, and at the rate you're going,\l"
	.string "they'll soon be very cheap.$"

ChoiStory_EventScript_Hold_Text_8:
# 352 "data/scripts/tycoon_choi.pory"
	.string "TYCOON {STR_VAR_1}: And I know a\n"
	.string "quiet little pier, where nobody asks any\l"
	.string "questions. Goodbye, farmer. Do keep\l"
	.string "growing them.$"

ChoiStory_EventScript_Hold_Text_9:
# 364 "data/scripts/tycoon_choi.pory"
	.string "There's a splash, and then the sound of\n"
	.string "an engine, getting further away.$"

ChoiStory_EventScript_Hold_Text_10:
# 365 "data/scripts/tycoon_choi.pory"
	.string "Something's been dropped on the floor,\n"
	.string "next to a carrot top. It's a chart of\l"
	.string "the sea, drawn by hand. There's an\l"
	.string "island on it that isn't on any other.$"

ChoiStory_EventScript_Hold_Text_11:
# 370 "data/scripts/tycoon_choi.pory"
	.string "There's a word written beside it:\n"
	.string "“{STR_VAR_1}”.$"

ChoiStory_EventScript_Hold_Text_12:
# 374 "data/scripts/tycoon_choi.pory"
	.string "The captain will want to see this. It's\n"
	.string "gone very quiet upstairs.$"

ChoiStory_EventScript_Jetty_Text_0:
# 392 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: The crew let me out and went\n"
	.string "to look for another job. She's my ship\l"
	.string "again!\p"
	.string "Is that my chart? I never thought I'd\n"
	.string "see it again. I drew it when I was a…$"

ChoiStory_EventScript_Jetty_Text_1:
# 396 "data/scripts/tycoon_choi.pory"
	.string "Somebody's humming behind you.$"

ChoiStory_EventScript_Jetty_Text_2:
# 400 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: I know that tune! There's only\n"
	.string "one place I've ever heard it.$"

ChoiStory_EventScript_Jetty_Text_3:
# 404 "data/scripts/tycoon_choi.pory"
	.string "The quiet girl takes the chart out of\n"
	.string "your hands, and looks at it for a long\l"
	.string "time. Then she gives it back to you, and\l"
	.string "smiles.$"

ChoiStory_EventScript_Jetty_Text_4:
# 425 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: …Well. She must have followed\n"
	.string "us all the way from home, to see what we\l"
	.string "were up to.\p"
	.string "There are two of them. You'll only find\n"
	.string "the red one by day. The blue one comes\l"
	.string "out at night, and he isn't so friendly.$"

ChoiStory_EventScript_Jetty_Text_5:
# 427 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: You've already been there?\n"
	.string "Then you know what I'm talking about. I\l"
	.string "hope you wiped your feet.$"

ChoiStory_EventScript_Jetty_Text_6:
# 429 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: I'm not going back. I nearly\n"
	.string "led Choi there, and I couldn't look them\l"
	.string "in the eye. But I think you've just been\l"
	.string "invited.\p"
	.string "Find the old sailor in Wavebreak Town.\n"
	.string "He won't say he knows the way until he\l"
	.string "hears the word on that chart.$"

ChoiStory_EventScript_Jetty_Text_7:
# 433 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: I'll stay here until she's had\n"
	.string "a good scrub. If you forget that word,\l"
	.string "come and ask me.$"

ChoiStory_EventScript_TheWord_Text_0:
# 443 "data/scripts/tycoon_choi.pory"
	.string "The word on the chart is\n"
	.string "“{STR_VAR_1}”.$"

ChoiStory_EventScript_Captain_Text_0:
# 456 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: You're back! Come and stand\n"
	.string "by the gangway, out of the wind, and\l"
	.string "tell me what happened.$"

ChoiStory_EventScript_Captain_Text_1:
# 461 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: How are the pair of them? If\n"
	.string "you hear her humming, stop and listen.\l"
	.string "It's worth missing a tide for.\p"
	.string "We've got the smell of carrots out of\n"
	.string "everything but the curtains.$"

ChoiStory_EventScript_Captain_Text_2:
# 463 "data/scripts/tycoon_choi.pory"
	.string "CAPTAIN: Tell the old sailor in\n"
	.string "Wavebreak Town the word on that chart,\l"
	.string "and he'll take you to the island.$"

ChoiStory_EventScript_JettyGirl_Text_0:
# 473 "data/scripts/tycoon_choi.pory"
	.string "She's humming. She looks past you, at\n"
	.string "the gangway.$"

ChoiStory_Text_BakriDefeat::
# 52 "data/scripts/tycoon_choi.pory"
	.string "There goes my weekend!$"

ChoiStory_Text_DineshIntro::
# 158 "data/scripts/tycoon_choi.pory"
	.string "Deliveries go to the hold. You aren't\n"
	.string "even wearing a hat! Who let you aboard?$"

ChoiStory_Text_DineshDefeat::
# 159 "data/scripts/tycoon_choi.pory"
	.string "Man overboard!$"

ChoiStory_Text_OsmanIntro::
# 178 "data/scripts/tycoon_choi.pory"
	.string "I'm the First Mate, and these are the\n"
	.string "only stairs to the hold. The boss isn't\l"
	.string "seeing anybody until the carrots come.\p"
	.string "…I don't care if you've got the carrots.\n"
	.string "I know who you are.$"

ChoiStory_Text_OsmanDefeat::
# 179 "data/scripts/tycoon_choi.pory"
	.string "That's me sunk.$"

ChoiStory_Text_PhillipIntro::
# 255 "data/scripts/tycoon_choi.pory"
	.string "There are carrot tops in the bilge.\n"
	.string "There are carrot tops in the beds! I\l"
	.string "need to take it out on somebody.$"

ChoiStory_Text_PhillipDefeat::
# 256 "data/scripts/tycoon_choi.pory"
	.string "Little brother, I lost!$"

ChoiStory_Text_LeonardIntro::
# 263 "data/scripts/tycoon_choi.pory"
	.string "Mind where you're standing! I've only\n"
	.string "just mopped that. Now you've made me\l"
	.string "cross.$"

ChoiStory_Text_LeonardDefeat::
# 264 "data/scripts/tycoon_choi.pory"
	.string "Big brother, I lost!$"

ChoiStory_Text_ChoiDefeat::
# 379 "data/scripts/tycoon_choi.pory"
	.string "(Crunch.) …That one was bitter.$"
