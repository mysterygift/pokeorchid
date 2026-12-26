ChoiTiksi_EventScript_GetMood::
# 6 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_AWAKE
	goto_if_eq ChoiTiksi_EventScript_GetMood_2
# 8 "data/scripts/tycoon_choi_tiksi.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, ChoiTiksi_EventScript_GetMood_5
ChoiTiksi_EventScript_GetMood_4:
# 11 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_RESULT, 0
ChoiTiksi_EventScript_GetMood_1:
	return

ChoiTiksi_EventScript_GetMood_2:
# 7 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_RESULT, 2
	goto ChoiTiksi_EventScript_GetMood_1

ChoiTiksi_EventScript_GetMood_3:
# 9 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_RESULT, 1
	goto ChoiTiksi_EventScript_GetMood_1

ChoiTiksi_EventScript_GetMood_5:
# 8 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_EON
	goto_if_ge ChoiTiksi_EventScript_GetMood_3
	goto ChoiTiksi_EventScript_GetMood_4


ChoiTiksi_EventScript_PlaceVillage::
# 20 "data/scripts/tycoon_choi_tiksi.pory"
	call ChoiTiksi_EventScript_GetMood
# 21 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_RESULT, 1
	goto_if_eq ChoiTiksi_EventScript_PlaceVillage_2
ChoiTiksi_EventScript_PlaceVillage_1:
	return

ChoiTiksi_EventScript_PlaceVillage_2:
# 22 "data/scripts/tycoon_choi_tiksi.pory"
	setflag FLAG_TEMP_12
	goto ChoiTiksi_EventScript_PlaceVillage_1


ChoiTiksi_EventScript_PlaceThorns::
# 29 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_COVE
	goto_if_lt ChoiTiksi_EventScript_PlaceThorns_2
ChoiTiksi_EventScript_PlaceThorns_1:
	return

ChoiTiksi_EventScript_PlaceThorns_2:
# 30 "data/scripts/tycoon_choi_tiksi.pory"
	setmetatile 14, 18, 0x243, TRUE
# 31 "data/scripts/tycoon_choi_tiksi.pory"
	setmetatile 15, 18, 0x239, TRUE
# 32 "data/scripts/tycoon_choi_tiksi.pory"
	setmetatile 14, 19, 0x243, TRUE
# 33 "data/scripts/tycoon_choi_tiksi.pory"
	setmetatile 15, 19, 0x243, TRUE
	goto ChoiTiksi_EventScript_PlaceThorns_1


ChoiTiksi_EventScript_PlaceFenHouse::
# 40 "data/scripts/tycoon_choi_tiksi.pory"
	setflag FLAG_TEMP_12
# 41 "data/scripts/tycoon_choi_tiksi.pory"
	call ChoiTiksi_EventScript_GetMood
# 42 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_RESULT, 1
	goto_if_ne ChoiTiksi_EventScript_PlaceFenHouse_2
ChoiTiksi_EventScript_PlaceFenHouse_1:
	return

ChoiTiksi_EventScript_PlaceFenHouse_2:
# 43 "data/scripts/tycoon_choi_tiksi.pory"
	setflag FLAG_TEMP_11
	goto ChoiTiksi_EventScript_PlaceFenHouse_1


ChoiTiksi_EventScript_FenOwnsUp::
# 49 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_FenOwnsUp_Text_0
# 50 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_FenOwnsUp_Text_1
# 51 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_FenOwnsUp_Text_2
# 52 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_FenOwnsUp_Text_3
# 53 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_FenOwnsUp_Text_4
# 54 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 55 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 56 "data/scripts/tycoon_choi_tiksi.pory"
	playse SE_M_CUT
# 57 "data/scripts/tycoon_choi_tiksi.pory"
	waitse
# 58 "data/scripts/tycoon_choi_tiksi.pory"
	delay 20
# 59 "data/scripts/tycoon_choi_tiksi.pory"
	playse SE_M_CUT
# 60 "data/scripts/tycoon_choi_tiksi.pory"
	waitse
# 61 "data/scripts/tycoon_choi_tiksi.pory"
	delay 30
# 62 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 63 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_CHOI_TIKSI, CHOI_TIKSI_COVE
# 64 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_FenOwnsUp_Text_5
# 65 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_Fen::
# 70 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_NONE
	goto_if_eq ChoiTiksi_EventScript_Fen_2
# 72 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_COVE
	goto_if_eq ChoiTiksi_EventScript_Fen_3
ChoiTiksi_EventScript_Fen_1:
# 77 "data/scripts/tycoon_choi_tiksi.pory"
	goto ChoiTiksi_EventScript_LongNight
	return

ChoiTiksi_EventScript_Fen_2:
# 71 "data/scripts/tycoon_choi_tiksi.pory"
	goto ChoiTiksi_EventScript_FenOwnsUp
	goto ChoiTiksi_EventScript_Fen_1

ChoiTiksi_EventScript_Fen_3:
# 73 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Fen_Text_0
# 74 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_Lian::
# 81 "data/scripts/tycoon_choi_tiksi.pory"
	lockall
# 82 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_LOG
	goto_if_eq ChoiTiksi_EventScript_Lian_2
# 84 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_AWAKE
	goto_if_eq ChoiTiksi_EventScript_Lian_3
ChoiTiksi_EventScript_Lian_1:
# 90 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Lian_Text_1
# 91 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_NONE
	goto_if_eq ChoiTiksi_EventScript_Lian_7
ChoiTiksi_EventScript_Lian_6:
# 94 "data/scripts/tycoon_choi_tiksi.pory"
	releaseall
	end

ChoiTiksi_EventScript_Lian_2:
# 83 "data/scripts/tycoon_choi_tiksi.pory"
	goto ChoiTiksi_EventScript_LongNight
	goto ChoiTiksi_EventScript_Lian_1

ChoiTiksi_EventScript_Lian_3:
# 85 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Lian_Text_0
# 86 "data/scripts/tycoon_choi_tiksi.pory"
	call ChoiTiksi_EventScript_LunarwingAgain
# 87 "data/scripts/tycoon_choi_tiksi.pory"
	releaseall
	end

ChoiTiksi_EventScript_Lian_7:
# 92 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Lian_Text_2
	goto ChoiTiksi_EventScript_Lian_6


ChoiTiksi_EventScript_Boat::
# 101 "data/scripts/tycoon_choi_tiksi.pory"
	lockall
# 102 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Boat_Text_0
# 103 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_LOG
	goto_if_ge ChoiTiksi_EventScript_Boat_2
ChoiTiksi_EventScript_Boat_1:
# 106 "data/scripts/tycoon_choi_tiksi.pory"
	releaseall
	end

ChoiTiksi_EventScript_Boat_2:
# 104 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Boat_Text_1
	goto ChoiTiksi_EventScript_Boat_1


ChoiTiksi_EventScript_Crate::
# 111 "data/scripts/tycoon_choi_tiksi.pory"
	lockall
# 112 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Crate_Text_0
# 113 "data/scripts/tycoon_choi_tiksi.pory"
	releaseall
	end


ChoiTiksi_EventScript_CrateStar::
# 118 "data/scripts/tycoon_choi_tiksi.pory"
	lockall
# 119 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_CrateStar_Text_0
# 120 "data/scripts/tycoon_choi_tiksi.pory"
	releaseall
	end


ChoiTiksi_EventScript_Corwin::
# 125 "data/scripts/tycoon_choi_tiksi.pory"
	trainerbattle_single TRAINER_CORWIN, ChoiTiksi_Text_CorwinIntro, ChoiTiksi_Text_CorwinDefeat
# 126 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Corwin_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiTiksi_EventScript_CoveGrunt1::
# 132 "data/scripts/tycoon_choi_tiksi.pory"
	trainerbattle_single TRAINER_TORRENT_COVE_1, ChoiTiksi_Text_CoveGrunt1Intro, ChoiTiksi_Text_CoveGrunt1Defeat
# 133 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_CoveGrunt1_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiTiksi_EventScript_CoveGrunt2::
# 139 "data/scripts/tycoon_choi_tiksi.pory"
	trainerbattle_single TRAINER_TORRENT_COVE_2, ChoiTiksi_Text_CoveGrunt2Intro, ChoiTiksi_Text_CoveGrunt2Defeat
# 140 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_CoveGrunt2_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiTiksi_EventScript_PlaceCave::
# 149 "data/scripts/tycoon_choi_tiksi.pory"
	setflag FLAG_TEMP_12
# 150 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_COVE
	goto_if_ne ChoiTiksi_EventScript_PlaceCave_2
ChoiTiksi_EventScript_PlaceCave_1:
	return

ChoiTiksi_EventScript_PlaceCave_2:
# 151 "data/scripts/tycoon_choi_tiksi.pory"
	setflag FLAG_TEMP_11
	goto ChoiTiksi_EventScript_PlaceCave_1


ChoiTiksi_EventScript_Tully::
# 157 "data/scripts/tycoon_choi_tiksi.pory"
	trainerbattle_single TRAINER_TULLY, ChoiTiksi_Text_TullyIntro, ChoiTiksi_Text_TullyDefeat
# 158 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Tully_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiTiksi_EventScript_CaveGrunt::
# 164 "data/scripts/tycoon_choi_tiksi.pory"
	trainerbattle_single TRAINER_TORRENT_COVE_3, ChoiTiksi_Text_CaveGruntIntro, ChoiTiksi_Text_CaveGruntDefeat
# 165 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_CaveGrunt_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiTiksi_EventScript_Ambrose::
# 171 "data/scripts/tycoon_choi_tiksi.pory"
	trainerbattle_single TRAINER_AMBROSE, ChoiTiksi_Text_AmbroseIntro, ChoiTiksi_Text_AmbroseDefeat
# 172 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Ambrose_Text_0, MSGBOX_AUTOCLOSE
	return


ChoiTiksi_EventScript_ColdBox::
# 178 "data/scripts/tycoon_choi_tiksi.pory"
	lockall
# 179 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_ColdBox_Text_0
# 180 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_ColdBox_Text_1
# 181 "data/scripts/tycoon_choi_tiksi.pory"
	releaseall
	end


ChoiTiksi_EventScript_Choi::
# 186 "data/scripts/tycoon_choi_tiksi.pory"
	lock
# 187 "data/scripts/tycoon_choi_tiksi.pory"
	hidefollower
# 188 "data/scripts/tycoon_choi_tiksi.pory"
	buffertrainername STR_VAR_1, TRAINER_TYCOON_CHOI_TIKSI
# 189 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_0
# 190 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 191 "data/scripts/tycoon_choi_tiksi.pory"
	applymovement LOCALID_QUIET_COVE_CHOI, ChoiTiksi_EventScript_Choi_Movement_0
# 192 "data/scripts/tycoon_choi_tiksi.pory"
	waitmovement 0
# 193 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_1
# 194 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_2
# 195 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_3
# 196 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_4
# 197 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_5
# 198 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 199 "data/scripts/tycoon_choi_tiksi.pory"
	trainerbattle_no_intro TRAINER_TYCOON_CHOI_TIKSI, ChoiTiksi_Text_ChoiDefeat
# 200 "data/scripts/tycoon_choi_tiksi.pory"
	setflag FLAG_TYCOON_CHOI_FINISHED
# 201 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_CHOI_TIKSI, CHOI_TIKSI_LOG
# 202 "data/scripts/tycoon_choi_tiksi.pory"
	buffertrainername STR_VAR_1, TRAINER_TYCOON_CHOI_TIKSI
# 203 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_6
# 204 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 205 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 206 "data/scripts/tycoon_choi_tiksi.pory"
	clearflag FLAG_TEMP_12
# 207 "data/scripts/tycoon_choi_tiksi.pory"
	addobject LOCALID_QUIET_COVE_STERN
# 208 "data/scripts/tycoon_choi_tiksi.pory"
	addobject LOCALID_QUIET_COVE_OFFICER
# 209 "data/scripts/tycoon_choi_tiksi.pory"
	playse SE_EXIT
# 210 "data/scripts/tycoon_choi_tiksi.pory"
	delay 30
# 211 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 212 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_7
# 213 "data/scripts/tycoon_choi_tiksi.pory"
	buffertrainername STR_VAR_1, TRAINER_TYCOON_CHOI_TIKSI
# 214 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_8
# 215 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_9
# 216 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_10
# 217 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_11
# 218 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 219 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 220 "data/scripts/tycoon_choi_tiksi.pory"
	playse SE_EXIT
# 221 "data/scripts/tycoon_choi_tiksi.pory"
	removeobject LOCALID_QUIET_COVE_CHOI
# 222 "data/scripts/tycoon_choi_tiksi.pory"
	removeobject LOCALID_QUIET_COVE_OFFICER
# 223 "data/scripts/tycoon_choi_tiksi.pory"
	delay 30
# 224 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 225 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_0x8006, VOYAGE_DEST_NEWMOON
# 226 "data/scripts/tycoon_choi_tiksi.pory"
	callnative Voyage_BufferCode
# 227 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_12
# 228 "data/scripts/tycoon_choi_tiksi.pory"
	playfanfare MUS_OBTAIN_ITEM
# 229 "data/scripts/tycoon_choi_tiksi.pory"
	message ChoiTiksi_EventScript_Choi_Text_13
# 230 "data/scripts/tycoon_choi_tiksi.pory"
	waitmessage
# 231 "data/scripts/tycoon_choi_tiksi.pory"
	waitfanfare
# 232 "data/scripts/tycoon_choi_tiksi.pory"
	waitbuttonpress
# 233 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_14
# 234 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Choi_Text_15
# 235 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 236 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 237 "data/scripts/tycoon_choi_tiksi.pory"
	removeobject LOCALID_QUIET_COVE_STERN
# 238 "data/scripts/tycoon_choi_tiksi.pory"
	playse SE_EXIT
# 239 "data/scripts/tycoon_choi_tiksi.pory"
	delay 20
# 240 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 241 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_LongNight::
# 250 "data/scripts/tycoon_choi_tiksi.pory"
	lockall
# 251 "data/scripts/tycoon_choi_tiksi.pory"
	hidefollower
# 252 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_0
# 253 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_1
# 254 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 255 "data/scripts/tycoon_choi_tiksi.pory"
	fadeoutbgm 0
# 256 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreen FADE_TO_BLACK
# 257 "data/scripts/tycoon_choi_tiksi.pory"
	delay 60
# 258 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_2
# 259 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_3
# 260 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 261 "data/scripts/tycoon_choi_tiksi.pory"
	playmoncry SPECIES_DARKRAI, CRY_MODE_NORMAL
# 262 "data/scripts/tycoon_choi_tiksi.pory"
	waitmoncry
# 263 "data/scripts/tycoon_choi_tiksi.pory"
	delay 40
# 264 "data/scripts/tycoon_choi_tiksi.pory"
	playse SE_M_MORNING_SUN
# 265 "data/scripts/tycoon_choi_tiksi.pory"
	clearflag FLAG_TEMP_12
# 266 "data/scripts/tycoon_choi_tiksi.pory"
	addobject LOCALID_FURONG_CRESSELIA
# 267 "data/scripts/tycoon_choi_tiksi.pory"
	waitse
# 268 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreen FADE_FROM_BLACK
# 269 "data/scripts/tycoon_choi_tiksi.pory"
	playmoncry SPECIES_CRESSELIA, CRY_MODE_NORMAL
# 270 "data/scripts/tycoon_choi_tiksi.pory"
	waitmoncry
# 271 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_4
# 272 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	applymovement LOCALID_FURONG_CRESSELIA, ChoiTiksi_EventScript_LongNight_Movement_0
# 274 "data/scripts/tycoon_choi_tiksi.pory"
	waitmovement 0
# 275 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_5
# 276 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 277 "data/scripts/tycoon_choi_tiksi.pory"
	playse SE_M_MORNING_SUN
# 278 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreen FADE_TO_WHITE
# 279 "data/scripts/tycoon_choi_tiksi.pory"
	removeobject LOCALID_FURONG_CRESSELIA
# 280 "data/scripts/tycoon_choi_tiksi.pory"
	waitse
# 281 "data/scripts/tycoon_choi_tiksi.pory"
	delay 40
# 282 "data/scripts/tycoon_choi_tiksi.pory"
	fadeinbgm 0
# 283 "data/scripts/tycoon_choi_tiksi.pory"
	fadescreen FADE_FROM_WHITE
# 284 "data/scripts/tycoon_choi_tiksi.pory"
	playse SE_PIN
# 285 "data/scripts/tycoon_choi_tiksi.pory"
	applymovement LOCALID_FURONG_LIAN, ChoiTiksi_EventScript_LongNight_Movement_1
# 286 "data/scripts/tycoon_choi_tiksi.pory"
	waitmovement 0
# 287 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_6
# 288 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_7
# 289 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_8
# 290 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_9
# 291 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_0x8006, VOYAGE_DEST_FULLMOON
# 292 "data/scripts/tycoon_choi_tiksi.pory"
	callnative Voyage_BufferCode
# 293 "data/scripts/tycoon_choi_tiksi.pory"
	playfanfare MUS_OBTAIN_ITEM
# 294 "data/scripts/tycoon_choi_tiksi.pory"
	message ChoiTiksi_EventScript_LongNight_Text_10
# 295 "data/scripts/tycoon_choi_tiksi.pory"
	waitmessage
# 296 "data/scripts/tycoon_choi_tiksi.pory"
	waitfanfare
# 297 "data/scripts/tycoon_choi_tiksi.pory"
	waitbuttonpress
# 298 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_CHOI_TIKSI, CHOI_TIKSI_AWAKE
# 299 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_11
# 300 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_12
# 301 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
# 302 "data/scripts/tycoon_choi_tiksi.pory"
	call Common_EventScript_OutOfCenterPartyHeal
# 303 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LongNight_Text_13
# 304 "data/scripts/tycoon_choi_tiksi.pory"
	releaseall
	end


ChoiTiksi_EventScript_NightmareAgain::
# 312 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_LOG
	goto_if_lt ChoiTiksi_EventScript_NightmareAgain_2
# 312 "data/scripts/tycoon_choi_tiksi.pory"
	goto_if_set FLAG_VOYAGE_NEWMOON, ChoiTiksi_EventScript_NightmareAgain_2
# 315 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_NightmareAgain_Text_0
# 316 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_0x8006, VOYAGE_DEST_NEWMOON
# 317 "data/scripts/tycoon_choi_tiksi.pory"
	callnative Voyage_BufferCode
# 318 "data/scripts/tycoon_choi_tiksi.pory"
	playfanfare MUS_OBTAIN_ITEM
# 319 "data/scripts/tycoon_choi_tiksi.pory"
	message ChoiTiksi_EventScript_NightmareAgain_Text_1
# 320 "data/scripts/tycoon_choi_tiksi.pory"
	waitmessage
# 321 "data/scripts/tycoon_choi_tiksi.pory"
	waitfanfare
# 322 "data/scripts/tycoon_choi_tiksi.pory"
	waitbuttonpress
# 323 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
	return

ChoiTiksi_EventScript_NightmareAgain_2:
	return


ChoiTiksi_EventScript_LunarwingAgain:
# 329 "data/scripts/tycoon_choi_tiksi.pory"
	goto_if_set FLAG_VOYAGE_FULLMOON, ChoiTiksi_EventScript_LunarwingAgain_2
# 332 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LunarwingAgain_Text_0
# 333 "data/scripts/tycoon_choi_tiksi.pory"
	setvar VAR_0x8006, VOYAGE_DEST_FULLMOON
# 334 "data/scripts/tycoon_choi_tiksi.pory"
	callnative Voyage_BufferCode
# 335 "data/scripts/tycoon_choi_tiksi.pory"
	playfanfare MUS_OBTAIN_ITEM
# 336 "data/scripts/tycoon_choi_tiksi.pory"
	message ChoiTiksi_EventScript_LunarwingAgain_Text_1
# 337 "data/scripts/tycoon_choi_tiksi.pory"
	waitmessage
# 338 "data/scripts/tycoon_choi_tiksi.pory"
	waitfanfare
# 339 "data/scripts/tycoon_choi_tiksi.pory"
	waitbuttonpress
# 340 "data/scripts/tycoon_choi_tiksi.pory"
	closemessage
	return

ChoiTiksi_EventScript_LunarwingAgain_2:
	return


ChoiTiksi_EventScript_Npc1Awake::
# 347 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Npc1Awake_Text_0
# 348 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_Npc1Slept::
# 352 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Npc1Slept_Text_0
# 353 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_Npc2Awake::
# 357 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Npc2Awake_Text_0
# 358 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_Npc2Slept::
# 362 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Npc2Slept_Text_0
# 363 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_Npc3Slept::
# 367 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_Npc3Slept_Text_0
# 368 "data/scripts/tycoon_choi_tiksi.pory"
	call ChoiTiksi_EventScript_LunarwingAgain
# 369 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_NetsAwake::
# 373 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_NetsAwake_Text_0
# 374 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_LookoutAwake::
# 378 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_LookoutAwake_Text_0
# 379 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_House1Awake::
# 383 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_House1Awake_Text_0
# 384 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_House1Slept::
# 388 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_House1Slept_Text_0
# 389 "data/scripts/tycoon_choi_tiksi.pory"
	release
	end


ChoiTiksi_EventScript_SternHint::
# 395 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_NONE
	goto_if_eq ChoiTiksi_EventScript_SternHint_2
# 397 "data/scripts/tycoon_choi_tiksi.pory"
	compare VAR_CHOI_TIKSI, CHOI_TIKSI_COVE
	goto_if_eq ChoiTiksi_EventScript_SternHint_3
# 400 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_SternHint_Text_2
ChoiTiksi_EventScript_SternHint_1:
	return

ChoiTiksi_EventScript_SternHint_2:
# 396 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_SternHint_Text_0
	goto ChoiTiksi_EventScript_SternHint_1

ChoiTiksi_EventScript_SternHint_3:
# 398 "data/scripts/tycoon_choi_tiksi.pory"
	msgbox ChoiTiksi_EventScript_SternHint_Text_1
	goto ChoiTiksi_EventScript_SternHint_1


# 191 "data/scripts/tycoon_choi_tiksi.pory"
ChoiTiksi_EventScript_Choi_Movement_0:
# 191 "data/scripts/tycoon_choi_tiksi.pory"
	face_player
# 191 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
# 191 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
	step_end

# 273 "data/scripts/tycoon_choi_tiksi.pory"
ChoiTiksi_EventScript_LongNight_Movement_0:
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	walk_slow_up
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	emote_heart
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
# 273 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
	step_end

# 285 "data/scripts/tycoon_choi_tiksi.pory"
ChoiTiksi_EventScript_LongNight_Movement_1:
# 285 "data/scripts/tycoon_choi_tiksi.pory"
	face_right
# 285 "data/scripts/tycoon_choi_tiksi.pory"
	emote_exclamation_mark
# 285 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
# 285 "data/scripts/tycoon_choi_tiksi.pory"
	delay_16
	step_end

ChoiTiksi_EventScript_FenOwnsUp_Text_0:
# 49 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Come in, Outsider. Keep your voice down.\n"
	.string "Not that it makes a difference.\p"
	.string "That's Lian, my granddaughter. She put\n"
	.string "her head on the table four days ago,\l"
	.string "and she hasn't lifted it since.$"

ChoiTiksi_EventScript_FenOwnsUp_Text_1:
# 50 "data/scripts/tycoon_choi_tiksi.pory"
	.string "The rest of us have the opposite\n"
	.string "trouble. We drop off, and there's the\l"
	.string "same dream waiting. Black water, and an\l"
	.string "island with no lights, and something\l"
	.string "standing on it.\p"
	.string "It doesn't chase you. It just wants you\n"
	.string "to go away. So you wake up.$"

ChoiTiksi_EventScript_FenOwnsUp_Text_2:
# 51 "data/scripts/tycoon_choi_tiksi.pory"
	.string "…It's my pier. I let it out. I told myself\n"
	.string "it was only boats, and I never asked\l"
	.string "what was in them. Team Torrent paid\l"
	.string "well.\p"
	.string "I signed the letters “F.”, for Fen. I\n"
	.string "hadn't the nerve to write the rest.$"

ChoiTiksi_EventScript_FenOwnsUp_Text_3:
# 52 "data/scripts/tycoon_choi_tiksi.pory"
	.string "When they took the man in blue away,\n"
	.string "somebody else wrote. A very polite\l"
	.string "letter. He wanted the same pier, the\l"
	.string "same boats, and nobody asking what was\l"
	.string "in them.\p"
	.string "He sent a gold star to nail over the\n"
	.string "boathouse. And the night his first\l"
	.string "shipment came in, Lian fell asleep.$"

ChoiTiksi_EventScript_FenOwnsUp_Text_4:
# 53 "data/scripts/tycoon_choi_tiksi.pory"
	.string "They moved round to the cove when your\n"
	.string "captain started tying up in daylight.\l"
	.string "There was a path, south of here. I grew\l"
	.string "thorns over it, so that nobody would\l"
	.string "see.\p"
	.string "I'm going to go and cut them down.$"

ChoiTiksi_EventScript_FenOwnsUp_Text_5:
# 64 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Fen: There. It's open. Straight down\n"
	.string "past my wall, and follow the water\l"
	.string "round.\p"
	.string "I'd come with you. But if she wakes up,\n"
	.string "somebody ought to be here.$"

ChoiTiksi_EventScript_Fen_Text_0:
# 73 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Fen: The path's south of here, Outsider,\n"
	.string "past my wall. Whatever they brought in\l"
	.string "on that boat, I want to know what it\l"
	.string "was.$"

ChoiTiksi_EventScript_Lian_Text_0:
# 85 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: Three eggs, Grandpa! I haven't\n"
	.string "had anything for five days!$"

ChoiTiksi_EventScript_Lian_Text_1:
# 90 "data/scripts/tycoon_choi_tiksi.pory"
	.string "She's fast asleep, with her head on her\n"
	.string "arms. She's frowning.$"

ChoiTiksi_EventScript_Lian_Text_2:
# 92 "data/scripts/tycoon_choi_tiksi.pory"
	.string "The old man is watching you. He looks as\n"
	.string "if he has something to say.$"

ChoiTiksi_EventScript_Boat_Text_0:
# 102 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Team Torrent's name has been painted\n"
	.string "out. Over it there's a gold star with\l"
	.string "four points, and a new name.\p"
	.string "“The Meridian Dusk.”$"

ChoiTiksi_EventScript_Boat_Text_1:
# 104 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Somebody has nailed a notice to it.\n"
	.string "“This boat is held by Captain Stern, on\l"
	.string "behalf of everybody.”$"

ChoiTiksi_EventScript_Crate_Text_0:
# 112 "data/scripts/tycoon_choi_tiksi.pory"
	.string "It's one of Team Torrent's crates.\n"
	.string "There are scratches on the inside, and\l"
	.string "some straw. Whatever was in it has been\l"
	.string "let go, or sold.$"

ChoiTiksi_EventScript_CrateStar_Text_0:
# 119 "data/scripts/tycoon_choi_tiksi.pory"
	.string "It's stamped with a gold star with four\n"
	.string "points. Inside there's straw, and a page\l"
	.string "of somebody's accounts, all in tiny,\l"
	.string "careful numbers.$"

ChoiTiksi_EventScript_Corwin_Text_0:
# 126 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I've been on watch four nights running.\n"
	.string "I'm not brave, I just can't sleep. None\l"
	.string "of us can.\p"
	.string "The boss can't either. He doesn't sit\n"
	.string "down. He stands at the back of the cave\l"
	.string "with his books, and you can't tell he's\l"
	.string "tired. That's the worst part.$"

ChoiTiksi_EventScript_CoveGrunt1_Text_0:
# 133 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Matt's locked up, Shelly's gone\n"
	.string "straight, and I had rent to pay. What\l"
	.string "was I supposed to do?\p"
	.string "The new boss pays twice what Matt did.\n"
	.string "Nobody's ever left. One day you just\l"
	.string "stop seeing somebody, and nobody says\l"
	.string "their name.$"

ChoiTiksi_EventScript_CoveGrunt2_Text_0:
# 140 "data/scripts/tycoon_choi_tiksi.pory"
	.string "We carried the cold box up from the\n"
	.string "boat, the two of us. It didn't weigh\l"
	.string "anything. I've never wanted to put\l"
	.string "something down so much.$"

ChoiTiksi_EventScript_Tully_Text_0:
# 158 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I was on the other ship, the one you\n"
	.string "threw us off. The captain said I could\l"
	.string "come back if I said sorry.\p"
	.string "I think I'm going to go and say sorry.$"

ChoiTiksi_EventScript_CaveGrunt_Text_0:
# 165 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Matt had that box for a month, and\n"
	.string "never opened it. It said not to, on the\l"
	.string "lid. He was horrible, but he could read.$"

ChoiTiksi_EventScript_Ambrose_Text_0:
# 172 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I keep the books. In: eleven boats, at\n"
	.string "almost nothing. Out: everything else.\p"
	.string "I did say that the cheapest crate in\n"
	.string "the sale was cheap for a reason. It's in\l"
	.string "the minutes.$"

ChoiTiksi_EventScript_ColdBox_Text_0:
# 179 "data/scripts/tycoon_choi_tiksi.pory"
	.string "The lid's off, and there's nothing\n"
	.string "inside. It's so cold that your fingers\l"
	.string "stick to it.$"

ChoiTiksi_EventScript_ColdBox_Text_1:
# 180 "data/scripts/tycoon_choi_tiksi.pory"
	.string "There's a label. “Do not open after\n"
	.string "dark.” Somebody has underlined it,\l"
	.string "twice.$"

ChoiTiksi_EventScript_Choi_Text_0:
# 189 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: …Eleven boats.\n"
	.string "Every hold, and everything in them.\l"
	.string "Thirteen thousand, and seven.$"

ChoiTiksi_EventScript_Choi_Text_1:
# 193 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: {PLAYER}. Of\n"
	.string "course.$"

ChoiTiksi_EventScript_Choi_Text_2:
# 194 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: I told you the\n"
	.string "boats would go cheap. Matt's whole\l"
	.string "business, for less than a dinner at City\l"
	.string "Hall. Torrent was small. I am not.$"

ChoiTiksi_EventScript_Choi_Text_3:
# 195 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: One box was\n"
	.string "cold. “Do not open after dark.” I'd paid\l"
	.string "for it, so I opened it after dark.\p"
	.string "There was a little shadow in the bottom.\n"
	.string "Then it stood up.$"

ChoiTiksi_EventScript_Choi_Text_4:
# 196 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: It looked at me\n"
	.string "once, and went out over the water.\l"
	.string "Nobody on this coast has slept since. I\l"
	.string "haven't, for four days.\p"
	.string "It changes nothing. The books still\n"
	.string "balance. The ships still sail.$"

ChoiTiksi_EventScript_Choi_Text_5:
# 197 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: You've cost me\n"
	.string "a ship, a pier in Tosa, and Lee. Let's see\l"
	.string "what else you can cost me.$"

ChoiTiksi_EventScript_Choi_Text_6:
# 203 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: …\p"
	.string "There's always another boat. I say so,\n"
	.string "and then I leave.$"

ChoiTiksi_EventScript_Choi_Text_7:
# 212 "data/scripts/tycoon_choi_tiksi.pory"
	.string "STERN: There isn't another boat. I've\n"
	.string "tied them all together, and I've got the\l"
	.string "keys.\p"
	.string "I followed the crates, {PLAYER}. The\n"
	.string "ones with the gold star. They've been\l"
	.string "washing up on every beach from here to\l"
	.string "my ship.$"

ChoiTiksi_EventScript_Choi_Text_8:
# 214 "data/scripts/tycoon_choi_tiksi.pory"
	.string "OFFICER: Tycoon {STR_VAR_1}? We've\n"
	.string "a list here from the casino at Juran\l"
	.string "City, a ship at Tosa Port, and now this.\l"
	.string "It's quite a long list.$"

ChoiTiksi_EventScript_Choi_Text_9:
# 215 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: Then you'll\n"
	.string "want to write this down. I won't be\l"
	.string "saying it twice.\p"
	.string "I have nothing to say.$"

ChoiTiksi_EventScript_Choi_Text_10:
# 216 "data/scripts/tycoon_choi_tiksi.pory"
	.string "OFFICER: That'll do. Come along.$"

ChoiTiksi_EventScript_Choi_Text_11:
# 217 "data/scripts/tycoon_choi_tiksi.pory"
	.string "TYCOON {STR_VAR_1}: Take this,\n"
	.string "{PLAYER}. It came with the boats.\l"
	.string "Torrent wrote everything down. I never\l"
	.string "write anything down.\p"
	.string "The people who cost me something tend\n"
	.string "to find things go badly for them,\l"
	.string "afterwards. Not today. Remember that it\l"
	.string "was only today.$"

ChoiTiksi_EventScript_Choi_Text_12:
# 227 "data/scripts/tycoon_choi_tiksi.pory"
	.string "It's Team Torrent's log. Most of it's\n"
	.string "about fuel. One page is about an island,\l"
	.string "and there's nothing on it but a date,\l"
	.string "the words “one box, cold”, and the\l"
	.string "password for the boat.$"

ChoiTiksi_EventScript_Choi_Text_13:
# 229 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Somebody's handwriting gets very small:\n"
	.string "“{STR_VAR_1}”.$"

ChoiTiksi_EventScript_Choi_Text_14:
# 233 "data/scripts/tycoon_choi_tiksi.pory"
	.string "STERN: So that's where they took it\n"
	.string "from. And that's where it's gone back\l"
	.string "to, I should think. I would.\p"
	.string "That old sailor in Wavebreak Town will\n"
	.string "know the way, if you give him the word. I\l"
	.string "wouldn't go there tired.$"

ChoiTiksi_EventScript_Choi_Text_15:
# 234 "data/scripts/tycoon_choi_tiksi.pory"
	.string "STERN: But it's gone home, and that\n"
	.string "little girl still hasn't woken up. Go and\l"
	.string "see Fen, {PLAYER}. I'll see to this lot.$"

ChoiTiksi_EventScript_LongNight_Text_0:
# 252 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Fen: They've got the boats? All of\n"
	.string "them?\p"
	.string "Then it's finished. Only, it isn't. Look\n"
	.string "at her. It's been five days, Outsider.$"

ChoiTiksi_EventScript_LongNight_Text_1:
# 253 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Fen: Would you sit with her? Just while\n"
	.string "I shut my eyes. I'll only have the one\l"
	.string "dream. I know how it goes.$"

ChoiTiksi_EventScript_LongNight_Text_2:
# 258 "data/scripts/tycoon_choi_tiksi.pory"
	.string "You sit down at the table. It gets dark.\n"
	.string "At some point you stop being able to\l"
	.string "tell whether your eyes are open.$"

ChoiTiksi_EventScript_LongNight_Text_3:
# 259 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Black water. An island, with no lights.\p"
	.string "Something's standing on it, and it's\n"
	.string "looking at you. You don't think it's\l"
	.string "angry. You think somebody shut it in a\l"
	.string "box, and it would like to be left alone\l"
	.string "now.$"

ChoiTiksi_EventScript_LongNight_Text_4:
# 271 "data/scripts/tycoon_choi_tiksi.pory"
	.string "The moon has come in. It's the only way\n"
	.string "you can think of to put it.$"

ChoiTiksi_EventScript_LongNight_Text_5:
# 275 "data/scripts/tycoon_choi_tiksi.pory"
	.string "It leans over the little girl, and\n"
	.string "something as light as a feather\l"
	.string "touches her hair.$"

ChoiTiksi_EventScript_LongNight_Text_6:
# 287 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: …I'm hungry.\p"
	.string "Grandpa, there's an Outsider in our\n"
	.string "house! Is it the soft one?$"

ChoiTiksi_EventScript_LongNight_Text_7:
# 288 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Fen: Lian! …Yes. Yes, it's the soft one.\n"
	.string "I'm putting some eggs on. Don't move.\l"
	.string "Don't either of you move.$"

ChoiTiksi_EventScript_LongNight_Text_8:
# 289 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: I was on an island, and it was\n"
	.string "dark, and there was somebody there. He\l"
	.string "wasn't horrid. He was only frightened.\l"
	.string "People kept falling asleep whenever he\l"
	.string "came near, and then they screamed.\p"
	.string "I told him it didn't matter. But I\n"
	.string "couldn't find the way back.$"

ChoiTiksi_EventScript_LongNight_Text_9:
# 290 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: Then the moon lady came. She lives\n"
	.string "on the island next to his, so that she\l"
	.string "can put people right again. She showed\l"
	.string "me the way home.$"

ChoiTiksi_EventScript_LongNight_Text_10:
# 294 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: And she told me a secret word:\n"
	.string "“{STR_VAR_1}”.$"

ChoiTiksi_EventScript_LongNight_Text_11:
# 299 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: You can have it. It's for the\n"
	.string "boatman, and I'm not allowed on boats.\p"
	.string "If you go and see him, will you be nice?\n"
	.string "And don't stay too late.$"

ChoiTiksi_EventScript_LongNight_Text_12:
# 300 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Fen: Two eggs, or three? And the good\n"
	.string "tea. I've stopped saving it.$"

ChoiTiksi_EventScript_LongNight_Text_13:
# 303 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Your Pokémon had some as well.$"

ChoiTiksi_EventScript_NightmareAgain_Text_0:
# 315 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I've still got Team Torrent's log,\n"
	.string "{PLAYER}. That word in it is for the\l"
	.string "old sailor with the little boat.$"

ChoiTiksi_EventScript_NightmareAgain_Text_1:
# 319 "data/scripts/tycoon_choi_tiksi.pory"
	.string "The word in the log is\n"
	.string "“{STR_VAR_1}”.$"

ChoiTiksi_EventScript_LunarwingAgain_Text_0:
# 332 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: Have you been to see the moon\n"
	.string "lady yet? You have to say her word to\l"
	.string "the boatman first!$"

ChoiTiksi_EventScript_LunarwingAgain_Text_1:
# 336 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: The moon lady's word is\n"
	.string "“{STR_VAR_1}”.$"

ChoiTiksi_EventScript_Npc1Awake_Text_0:
# 347 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I put the boat out, Outsider, and then I\n"
	.string "couldn't remember which way was home.\l"
	.string "Four nights. My eyes feel like two\l"
	.string "stones.$"

ChoiTiksi_EventScript_Npc1Slept_Text_0:
# 352 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Ten hours! I slept through the tide! My\n"
	.string "wife thought I'd died, Outsider. Best\l"
	.string "day's fishing I never did.$"

ChoiTiksi_EventScript_Npc2Awake_Text_0:
# 357 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I've buried two husbands and I slept\n"
	.string "like a stone both times. Now I shut my\l"
	.string "eyes and there's that black water.\p"
	.string "It's the old man's house you want,\n"
	.string "Outsider, the one by the thorns. His\l"
	.string "little girl's got the other half of it.$"

ChoiTiksi_EventScript_Npc2Slept_Text_0:
# 362 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I dreamt about my second husband. He\n"
	.string "was no better than I remember. Lovely,\l"
	.string "it was, to have an ordinary one.$"

ChoiTiksi_EventScript_Npc3Slept_Text_0:
# 367 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Lian: I'm not tired. I'm never going to\n"
	.string "be tired again. I told everyone about\l"
	.string "the moon lady, and Grandpa says I'm not\l"
	.string "to charge for it.$"

ChoiTiksi_EventScript_NetsAwake_Text_0:
# 373 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I've mended this one eleven times,\n"
	.string "Outsider. I think it's the same hole. I\l"
	.string "think I might be making it.$"

ChoiTiksi_EventScript_LookoutAwake_Text_0:
# 378 "data/scripts/tycoon_choi_tiksi.pory"
	.string "No lights on it, Outsider! Four nights\n"
	.string "ago, right past the pier and round to\l"
	.string "the south. And then everybody started\l"
	.string "shouting in their sleep.\p"
	.string "There's no path that way. Not that I\n"
	.string "know of. Ask the old man, he planted\l"
	.string "those thorns.$"

ChoiTiksi_EventScript_House1Awake_Text_0:
# 383 "data/scripts/tycoon_choi_tiksi.pory"
	.string "It isn't a bad dream, exactly. Something\n"
	.string "looks at you, and it's unhappy. I've\l"
	.string "been sat here trying to think what it\l"
	.string "could want.$"

ChoiTiksi_EventScript_House1Slept_Text_0:
# 388 "data/scripts/tycoon_choi_tiksi.pory"
	.string "It stopped. I almost miss it, Outsider. I\n"
	.string "never did find out what was the matter.$"

ChoiTiksi_EventScript_SternHint_Text_0:
# 396 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Nobody's slept in this village for four\n"
	.string "days, {PLAYER}. I've stopped trying.\l"
	.string "And look what's been floating past my\l"
	.string "ship.\p"
	.string "Empty crates, with a gold star on them.\n"
	.string "Four points, like a compass. I'd ask the\l"
	.string "old man in the south house. It's his\l"
	.string "pier.$"

ChoiTiksi_EventScript_SternHint_Text_1:
# 398 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Round to the south, is it? You go by\n"
	.string "land, {PLAYER}. I'll have a word with\l"
	.string "the officers, and then I'm going to see\l"
	.string "about those boats.$"

ChoiTiksi_EventScript_SternHint_Text_2:
# 400 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Choi's down in my hold, {PLAYER},\n"
	.string "waiting for the tide with two officers.\l"
	.string "Sitting up very straight. He hasn't said\l"
	.string "a word, and he hasn't shut his eyes.\l"
	.string "How's that little girl?$"

ChoiTiksi_Text_CorwinIntro::
# 128 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Who's that? It's not another dream, is\n"
	.string "it? You look too solid for a dream!$"

ChoiTiksi_Text_CorwinDefeat::
# 129 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Ow! Not a dream.$"

ChoiTiksi_Text_CoveGrunt1Intro::
# 135 "data/scripts/tycoon_choi_tiksi.pory"
	.string "You! You were on the mountain! There\n"
	.string "isn't even a Team Torrent any more,\l"
	.string "{PLAYER}. Can't you leave us alone?$"

ChoiTiksi_Text_CoveGrunt1Defeat::
# 136 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I only kept the uniform because it's\n"
	.string "warm.$"

ChoiTiksi_Text_CoveGrunt2Intro::
# 142 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I'm counting the waves. It's that or\n"
	.string "close my eyes. No, it's that or this!$"

ChoiTiksi_Text_CoveGrunt2Defeat::
# 143 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I've lost count.$"

ChoiTiksi_Text_TullyIntro::
# 160 "data/scripts/tycoon_choi_tiksi.pory"
	.string "It's you! Tosa Port, the Meridian Star!\n"
	.string "You cost me my bunk!$"

ChoiTiksi_Text_TullyDefeat::
# 161 "data/scripts/tycoon_choi_tiksi.pory"
	.string "And you've done it again.$"

ChoiTiksi_Text_CaveGruntIntro::
# 167 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Oh, good, a battle. If I sit still I nod\n"
	.string "off, and if I nod off I'm back on that\l"
	.string "island.$"

ChoiTiksi_Text_CaveGruntDefeat::
# 168 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Nobody's asleep now.$"

ChoiTiksi_Text_AmbroseIntro::
# 174 "data/scripts/tycoon_choi_tiksi.pory"
	.string "Mr. Choi isn't receiving visitors. He\n"
	.string "hasn't closed his eyes in four days, and\l"
	.string "the accounts are still perfect.$"

ChoiTiksi_Text_AmbroseDefeat::
# 175 "data/scripts/tycoon_choi_tiksi.pory"
	.string "I shall write that off.$"

ChoiTiksi_Text_ChoiDefeat::
# 244 "data/scripts/tycoon_choi_tiksi.pory"
	.string "So.$"
