PakStory_EventScript_CheckReady::
# 10 "data/scripts/tycoon_pak.pory"
	callnative JuranCasino_GetState
# 11 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_ASKED
	goto_if_lt PakStory_EventScript_CheckReady_5
PakStory_EventScript_CheckReady_3:
# 14 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, FALSE
PakStory_EventScript_CheckReady_1:
	return

PakStory_EventScript_CheckReady_2:
# 12 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, TRUE
	goto PakStory_EventScript_CheckReady_1

PakStory_EventScript_CheckReady_4:
# 11 "data/scripts/tycoon_pak.pory"
	compare VAR_TIKSI_STORY, 3
	goto_if_ge PakStory_EventScript_CheckReady_8
	goto PakStory_EventScript_CheckReady_3

PakStory_EventScript_CheckReady_5:
# 11 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_SYS_GAME_CLEAR, PakStory_EventScript_CheckReady_4
	goto PakStory_EventScript_CheckReady_3

PakStory_EventScript_CheckReady_8:
# 11 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge PakStory_EventScript_CheckReady_2
	goto PakStory_EventScript_CheckReady_3


PakStory_EventScript_PlaceOwner::
# 21 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_ASKED
	goto_if_lt PakStory_EventScript_PlaceOwner_2
PakStory_EventScript_PlaceOwner_1:
	return

PakStory_EventScript_PlaceOwner_2:
# 22 "data/scripts/tycoon_pak.pory"
	setflag FLAG_TEMP_2
	goto PakStory_EventScript_PlaceOwner_1


PakStory_EventScript_Call::
# 30 "data/scripts/tycoon_pak.pory"
	lockall
# 31 "data/scripts/tycoon_pak.pory"
	setvar VAR_TEMP_1, 0
# 32 "data/scripts/tycoon_pak.pory"
	delay 40
# 33 "data/scripts/tycoon_pak.pory"
	playse SE_POKENAV_CALL
# 34 "data/scripts/tycoon_pak.pory"
	waitse
# 35 "data/scripts/tycoon_pak.pory"
	pokenavcall PakStory_Text_Call
# 36 "data/scripts/tycoon_pak.pory"
	waitmessage
# 37 "data/scripts/tycoon_pak.pory"
	closemessage
# 38 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_CALLED
# 39 "data/scripts/tycoon_pak.pory"
	releaseall
	end


PakStory_EventScript_Stern::
# 51 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_CheckReady
# 52 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PakStory_EventScript_Stern_2
PakStory_EventScript_Stern_1:
# 55 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_CountReceipts
# 56 "data/scripts/tycoon_pak.pory"
	switch VAR_PAK_STORY
# 57 "data/scripts/tycoon_pak.pory"
	case PAK_STORY_ASKED, PakStory_EventScript_Stern_6
# 63 "data/scripts/tycoon_pak.pory"
	case PAK_STORY_STAMP, PakStory_EventScript_Stern_7
# 65 "data/scripts/tycoon_pak.pory"
	case PAK_STORY_CARGO, PakStory_EventScript_Stern_8
# 67 "data/scripts/tycoon_pak.pory"
	case PAK_STORY_HOLON, PakStory_EventScript_Stern_9
PakStory_EventScript_Stern_4:
	return

PakStory_EventScript_Stern_2:
# 53 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_SternAsks
	goto PakStory_EventScript_Stern_1

PakStory_EventScript_Stern_6:
# 58 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, 3
	goto_if_eq PakStory_EventScript_Stern_10
# 61 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Stern_Text_1
	goto PakStory_EventScript_Stern_4

PakStory_EventScript_Stern_7:
# 64 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Stern_Text_2
	goto PakStory_EventScript_Stern_4

PakStory_EventScript_Stern_8:
# 66 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_SternTells
	goto PakStory_EventScript_Stern_4

PakStory_EventScript_Stern_9:
# 68 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_SternAfter
	goto PakStory_EventScript_Stern_4

PakStory_EventScript_Stern_10:
# 59 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Stern_Text_0
	goto PakStory_EventScript_Stern_4


PakStory_EventScript_SternAsks:
# 74 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAsks_Text_0
# 75 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAsks_Text_1
# 76 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAsks_Text_2
# 77 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAsks_Text_3
# 78 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_ASKED
	return


PakStory_EventScript_SternTells:
# 83 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_0
# 84 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_1
# 85 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_2
# 86 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_3
# 87 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_VOYAGE_HOLON, PakStory_EventScript_SternTells_2
# 90 "data/scripts/tycoon_pak.pory"
	call WavebreakTown_EventScript_IsSailorAtDock
# 91 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PakStory_EventScript_SternTells_5
# 94 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_6
PakStory_EventScript_SternTells_1:
# 97 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_TheWord
# 98 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_HOLON
# 99 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_7
	return

PakStory_EventScript_SternTells_2:
# 88 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_4
	goto PakStory_EventScript_SternTells_1

PakStory_EventScript_SternTells_5:
# 92 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_5
	goto PakStory_EventScript_SternTells_1


PakStory_EventScript_TheWord:
# 105 "data/scripts/tycoon_pak.pory"
	setvar VAR_0x8006, VOYAGE_DEST_HOLON
# 106 "data/scripts/tycoon_pak.pory"
	callnative Voyage_BufferCode
# 107 "data/scripts/tycoon_pak.pory"
	playfanfare MUS_OBTAIN_ITEM
# 108 "data/scripts/tycoon_pak.pory"
	message PakStory_EventScript_TheWord_Text_0
# 109 "data/scripts/tycoon_pak.pory"
	waitmessage
# 110 "data/scripts/tycoon_pak.pory"
	waitfanfare
# 111 "data/scripts/tycoon_pak.pory"
	waitbuttonpress
# 112 "data/scripts/tycoon_pak.pory"
	closemessage
	return


PakStory_EventScript_SternAfter:
# 117 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, PakStory_EventScript_SternAfter_6
PakStory_EventScript_SternAfter_5:
# 119 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, PakStory_EventScript_SternAfter_3
# 122 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAfter_Text_1
# 123 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_TheWord
PakStory_EventScript_SternAfter_1:
	return

PakStory_EventScript_SternAfter_2:
	goto PakStory_EventScript_SternAfter_1

PakStory_EventScript_SternAfter_3:
# 120 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAfter_Text_0
	goto PakStory_EventScript_SternAfter_1

PakStory_EventScript_SternAfter_6:
# 117 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_PAK_LAST_PAPERS, PakStory_EventScript_SternAfter_2
# 117 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_VILLA_KEYS, PakStory_EventScript_SternAfter_2
	goto PakStory_EventScript_SternAfter_5


PakStory_EventScript_CountReceipts::
# 132 "data/scripts/tycoon_pak.pory"
	setvar VAR_0x8004, 0
# 133 "data/scripts/tycoon_pak.pory"
	checktrainerflag TRAINER_PAK_STORY_DESMOND
	goto_if 1, PakStory_EventScript_CountReceipts_2
PakStory_EventScript_CountReceipts_1:
# 136 "data/scripts/tycoon_pak.pory"
	checktrainerflag TRAINER_PAK_STORY_PRISCILLA
	goto_if 1, PakStory_EventScript_CountReceipts_5
PakStory_EventScript_CountReceipts_4:
# 139 "data/scripts/tycoon_pak.pory"
	checktrainerflag TRAINER_PAK_STORY_LIM
	goto_if 1, PakStory_EventScript_CountReceipts_8
PakStory_EventScript_CountReceipts_7:
# 142 "data/scripts/tycoon_pak.pory"
	copyvar VAR_RESULT, VAR_0x8004
	return

PakStory_EventScript_CountReceipts_2:
# 134 "data/scripts/tycoon_pak.pory"
	addvar VAR_0x8004, 1
	goto PakStory_EventScript_CountReceipts_1

PakStory_EventScript_CountReceipts_5:
# 137 "data/scripts/tycoon_pak.pory"
	addvar VAR_0x8004, 1
	goto PakStory_EventScript_CountReceipts_4

PakStory_EventScript_CountReceipts_8:
# 140 "data/scripts/tycoon_pak.pory"
	addvar VAR_0x8004, 1
	goto PakStory_EventScript_CountReceipts_7


PakStory_EventScript_GotReceipt:
# 147 "data/scripts/tycoon_pak.pory"
	closemessage
# 148 "data/scripts/tycoon_pak.pory"
	playse SE_PIN
# 149 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_CountReceipts
# 150 "data/scripts/tycoon_pak.pory"
	switch VAR_RESULT
# 151 "data/scripts/tycoon_pak.pory"
	case 1, PakStory_EventScript_GotReceipt_3
# 157 "data/scripts/tycoon_pak.pory"
	case 2, PakStory_EventScript_GotReceipt_4
# 161 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_GotReceipt_Text_3
# 162 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_KeepReceipts
PakStory_EventScript_GotReceipt_1:
# 164 "data/scripts/tycoon_pak.pory"
	release
	end

PakStory_EventScript_GotReceipt_3:
# 152 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_GotReceipt_Text_0
# 153 "data/scripts/tycoon_pak.pory"
	giveitem ITEM_RECEIPTS
# 154 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PakStory_EventScript_GotReceipt_6
	goto PakStory_EventScript_GotReceipt_1

PakStory_EventScript_GotReceipt_4:
# 158 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_GotReceipt_Text_2
# 159 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_KeepReceipts
	goto PakStory_EventScript_GotReceipt_1

PakStory_EventScript_GotReceipt_6:
# 155 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_GotReceipt_Text_1
	goto PakStory_EventScript_GotReceipt_1


PakStory_EventScript_KeepReceipts:
# 170 "data/scripts/tycoon_pak.pory"
	checkitem ITEM_RECEIPTS
# 171 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PakStory_EventScript_KeepReceipts_2
PakStory_EventScript_KeepReceipts_1:
	return

PakStory_EventScript_KeepReceipts_2:
# 172 "data/scripts/tycoon_pak.pory"
	giveitem ITEM_RECEIPTS
	goto PakStory_EventScript_KeepReceipts_1


PakStory_EventScript_Desmond::
# 178 "data/scripts/tycoon_pak.pory"
	trainerbattle_single TRAINER_PAK_STORY_DESMOND, PakStory_Text_DesmondIntro, PakStory_Text_DesmondDefeat, PakStory_EventScript_DesmondDefeated
# 179 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_HOLON
	goto_if_ge PakStory_EventScript_Desmond_1
# 182 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_DesmondPost, MSGBOX_AUTOCLOSE
	return

PakStory_EventScript_Desmond_1:
# 180 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Desmond_Text_0, MSGBOX_AUTOCLOSE
	return


PakStory_EventScript_DesmondDefeated:
# 187 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_DesmondPost
# 188 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_GotReceipt
	return


PakStory_EventScript_Probopass::
# 196 "data/scripts/tycoon_pak.pory"
	lock
# 197 "data/scripts/tycoon_pak.pory"
	faceplayer
# 198 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_PROBOPASS, CRY_MODE_NORMAL
# 199 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Probopass_Text_0
# 200 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 201 "data/scripts/tycoon_pak.pory"
	release
	return


PakStory_EventScript_Priscilla::
# 205 "data/scripts/tycoon_pak.pory"
	trainerbattle_single TRAINER_PAK_STORY_PRISCILLA, PakStory_Text_PriscillaIntro, PakStory_Text_PriscillaDefeat, PakStory_EventScript_PriscillaDefeated
# 206 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_HOLON
	goto_if_ge PakStory_EventScript_Priscilla_1
# 209 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_PriscillaPost, MSGBOX_AUTOCLOSE
	return

PakStory_EventScript_Priscilla_1:
# 207 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Priscilla_Text_0, MSGBOX_AUTOCLOSE
	return


PakStory_EventScript_PriscillaDefeated:
# 214 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_PriscillaPost
# 215 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_GotReceipt
	return


PakStory_EventScript_Sylveon::
# 223 "data/scripts/tycoon_pak.pory"
	lock
# 224 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_SYLVEON, CRY_MODE_NORMAL
# 225 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Sylveon_Text_0
# 226 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 227 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Sylveon_Text_1
# 228 "data/scripts/tycoon_pak.pory"
	release
	return


PakStory_EventScript_Lim::
# 232 "data/scripts/tycoon_pak.pory"
	trainerbattle_single TRAINER_PAK_STORY_LIM, PakStory_Text_LimIntro, PakStory_Text_LimDefeat, PakStory_EventScript_LimDefeated
# 233 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_HOLON
	goto_if_ge PakStory_EventScript_Lim_1
# 236 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_LimPost, MSGBOX_AUTOCLOSE
	return

PakStory_EventScript_Lim_1:
# 234 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Lim_Text_0, MSGBOX_AUTOCLOSE
	return


PakStory_EventScript_LimDefeated:
# 241 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_LimPost
# 242 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_GotReceipt
	return


PakStory_EventScript_Magnezone::
# 250 "data/scripts/tycoon_pak.pory"
	lock
# 251 "data/scripts/tycoon_pak.pory"
	faceplayer
# 252 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_MAGNEZONE, CRY_MODE_NORMAL
# 253 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Magnezone_Text_0
# 254 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 255 "data/scripts/tycoon_pak.pory"
	release
	return


PakStory_EventScript_Teller::
# 262 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_CountReceipts
# 263 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_ASKED
	goto_if_eq PakStory_EventScript_Teller_8
PakStory_EventScript_Teller_7:
# 268 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_STAMP
	goto_if_eq PakStory_EventScript_Teller_3
# 271 "data/scripts/tycoon_pak.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 1, PakStory_EventScript_Teller_4
# 275 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, FALSE
PakStory_EventScript_Teller_1:
	return

PakStory_EventScript_Teller_2:
# 264 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Teller_Text_0
# 265 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Teller_Text_1
# 266 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_STAMP
# 267 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, TRUE
	goto PakStory_EventScript_Teller_1

PakStory_EventScript_Teller_3:
# 269 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Teller_Text_2
# 270 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, TRUE
	goto PakStory_EventScript_Teller_1

PakStory_EventScript_Teller_4:
# 272 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Teller_Text_3
# 273 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, TRUE
	goto PakStory_EventScript_Teller_1

PakStory_EventScript_Teller_8:
# 263 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, 3
	goto_if_eq PakStory_EventScript_Teller_2
	goto PakStory_EventScript_Teller_7


PakStory_EventScript_PlaceCargo::
# 284 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_STAMP
	goto_if_eq PakStory_EventScript_PlaceCargo_2
# 287 "data/scripts/tycoon_pak.pory"
	setflag FLAG_TEMP_2
# 288 "data/scripts/tycoon_pak.pory"
	setflag FLAG_TEMP_3
# 289 "data/scripts/tycoon_pak.pory"
	setflag FLAG_TEMP_4
PakStory_EventScript_PlaceCargo_1:
	return

PakStory_EventScript_PlaceCargo_2:
# 285 "data/scripts/tycoon_pak.pory"
	setvar VAR_TEMP_1, 1
	goto PakStory_EventScript_PlaceCargo_1


PakStory_EventScript_Cargo::
# 296 "data/scripts/tycoon_pak.pory"
	lockall
# 297 "data/scripts/tycoon_pak.pory"
	setvar VAR_TEMP_1, 0
# 298 "data/scripts/tycoon_pak.pory"
	hidefollower
# 299 "data/scripts/tycoon_pak.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
PakStory_EventScript_Cargo_2:
# 300 "data/scripts/tycoon_pak.pory"
	compare VAR_0x8005, 10
	goto_if_gt PakStory_EventScript_Cargo_3
# 305 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_PLAYER, PakStory_EventScript_Cargo_Movement_1
# 306 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 307 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_0
# 308 "data/scripts/tycoon_pak.pory"
	closemessage
# 309 "data/scripts/tycoon_pak.pory"
	playse SE_PIN
# 310 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_PAK, PakStory_EventScript_Cargo_Movement_2
# 311 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 312 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_1
# 313 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_2
# 314 "data/scripts/tycoon_pak.pory"
	closemessage
# 315 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_SOREN, PakStory_EventScript_Cargo_Movement_2
# 316 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 317 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_3
# 318 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_PAK, Common_Movement_WalkInPlaceFasterRight
# 319 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 320 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_4
# 321 "data/scripts/tycoon_pak.pory"
	closemessage
# 322 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_PAK, PakStory_EventScript_Cargo_Movement_3
# 323 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 324 "data/scripts/tycoon_pak.pory"
	playse SE_EXIT
# 325 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_PAK, PakStory_EventScript_Cargo_Movement_4
# 326 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 327 "data/scripts/tycoon_pak.pory"
	removeobject LOCALID_CARGO_PAK
# 328 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_SOREN, PakStory_EventScript_Cargo_Movement_5
# 329 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 330 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_5
# 331 "data/scripts/tycoon_pak.pory"
	trainerbattle_no_intro TRAINER_PAK_STORY_SOREN, PakStory_Text_SorenDefeat
# 332 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_CARGO
# 333 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_6
# 334 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_7
# 335 "data/scripts/tycoon_pak.pory"
	closemessage
# 336 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_SOREN, PakStory_EventScript_Cargo_Movement_3
# 337 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 338 "data/scripts/tycoon_pak.pory"
	playse SE_EXIT
# 339 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_SOREN, PakStory_EventScript_Cargo_Movement_4
# 340 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 341 "data/scripts/tycoon_pak.pory"
	removeobject LOCALID_CARGO_SOREN
# 342 "data/scripts/tycoon_pak.pory"
	delay 30
# 343 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_8
# 344 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_MAGNEMITE, CRY_MODE_NORMAL
# 345 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_9
# 346 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 347 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_10
# 348 "data/scripts/tycoon_pak.pory"
	releaseall
	end

PakStory_EventScript_Cargo_3:
# 301 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_PLAYER, PakStory_EventScript_Cargo_Movement_0
# 302 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 303 "data/scripts/tycoon_pak.pory"
	subvar VAR_0x8005, 1
	goto PakStory_EventScript_Cargo_2


PakStory_EventScript_CargoMagnemite::
# 355 "data/scripts/tycoon_pak.pory"
	lock
# 356 "data/scripts/tycoon_pak.pory"
	faceplayer
# 357 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_MAGNEMITE, CRY_MODE_NORMAL
# 358 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_CargoMagnemite_Text_0
# 359 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 360 "data/scripts/tycoon_pak.pory"
	release
	return


# 301 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_0:
# 301 "data/scripts/tycoon_pak.pory"
	walk_up
	step_end

# 305 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_1:
# 305 "data/scripts/tycoon_pak.pory"
	walk_right
	step_end

# 310 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_2:
# 310 "data/scripts/tycoon_pak.pory"
	face_left
# 310 "data/scripts/tycoon_pak.pory"
	emote_exclamation_mark
# 310 "data/scripts/tycoon_pak.pory"
	delay_16
# 310 "data/scripts/tycoon_pak.pory"
	delay_16
	step_end

# 322 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_3:
# 322 "data/scripts/tycoon_pak.pory"
	walk_down
# 322 "data/scripts/tycoon_pak.pory"
	walk_left
# 322 "data/scripts/tycoon_pak.pory"
	walk_down
# 322 "data/scripts/tycoon_pak.pory"
	walk_down
# 322 "data/scripts/tycoon_pak.pory"
	walk_left
# 322 "data/scripts/tycoon_pak.pory"
	walk_left
# 322 "data/scripts/tycoon_pak.pory"
	walk_left
# 322 "data/scripts/tycoon_pak.pory"
	walk_left
	step_end

# 325 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_4:
# 325 "data/scripts/tycoon_pak.pory"
	face_down
# 325 "data/scripts/tycoon_pak.pory"
	set_invisible
	step_end

# 328 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_5:
# 328 "data/scripts/tycoon_pak.pory"
	walk_left
# 328 "data/scripts/tycoon_pak.pory"
	walk_down
# 328 "data/scripts/tycoon_pak.pory"
	face_left
	step_end

PakStory_EventScript_Stern_Text_0:
# 59 "data/scripts/tycoon_pak.pory"
	.string "An abacus, on the casino's own paper?\n"
	.string "You know your way round that place\l"
	.string "better than I do.\p"
	.string "Try the counting room. Somebody who\n"
	.string "counts money all day will know whose\l"
	.string "stamp that is.$"

PakStory_EventScript_Stern_Text_1:
# 61 "data/scripts/tycoon_pak.pory"
	.string "There are three sellers in Tosa. One's in\n"
	.string "Juran City, outside the casino. One's at\l"
	.string "Tosa Port, above the quay. And one's in\l"
	.string "Changu City, by the Pokémon Centre.\p"
	.string "I wouldn't start by asking questions.\n"
	.string "Start with a battle.$"

PakStory_EventScript_Stern_Text_2:
# 64 "data/scripts/tycoon_pak.pory"
	.string "A banker? I was expecting a pirate. I'd\n"
	.string "know what to do with a pirate.\p"
	.string "Go and look in that cargo hall at Changu\n"
	.string "Airport. If boxes are still coming in,\l"
	.string "somebody will be there to count them.$"

PakStory_EventScript_SternAsks_Text_0:
# 74 "data/scripts/tycoon_pak.pory"
	.string "I'm glad you're here, {PLAYER}. It\n"
	.string "isn't about Tiksi this time.\p"
	.string "That freighter's heading goes to a\n"
	.string "place I found thirty years ago. Quiet\l"
	.string "people, who grow their own food and\l"
	.string "want to be left alone. I've never told a\l"
	.string "soul where it is. I know what people are\l"
	.string "like.$"

PakStory_EventScript_SternAsks_Text_1:
# 75 "data/scripts/tycoon_pak.pory"
	.string "Now somebody's sending them machines.\n"
	.string "Magnets as big as a tram, and miles of\l"
	.string "copper cable. I didn't send them, and I'd\l"
	.string "very much like to know who did.\p"
	.string "The freighter's papers say it was all\n"
	.string "bought in Tosa, from three people.$"

PakStory_EventScript_SternAsks_Text_2:
# 76 "data/scripts/tycoon_pak.pory"
	.string "A collector in Juran City, outside the\n"
	.string "casino. A lady at Tosa Port, above the\l"
	.string "quay. And a gentleman in Changu City, by\l"
	.string "the Pokémon Centre.\p"
	.string "They won't talk to the Elite Four. They\n"
	.string "think I'm from the harbour office. But\l"
	.string "nobody can resist a battle with the\l"
	.string "Champion.$"

PakStory_EventScript_SternAsks_Text_3:
# 77 "data/scripts/tycoon_pak.pory"
	.string "Find out who paid them. Then come and\n"
	.string "tell me.$"

PakStory_EventScript_SternTells_Text_0:
# 83 "data/scripts/tycoon_pak.pory"
	.string "Five crates of magnets, with the same\n"
	.string "word cut out of every label. And a\l"
	.string "tower?\p"
	.string "There wasn't any tower when I was\n"
	.string "there.$"

PakStory_EventScript_SternTells_Text_1:
# 84 "data/scripts/tycoon_pak.pory"
	.string "Thirty years of keeping my mouth shut,\n"
	.string "and a banker's found it anyway. Then\l"
	.string "there's no use in keeping the secret\l"
	.string "from you.$"

PakStory_EventScript_SternTells_Text_2:
# 85 "data/scripts/tycoon_pak.pory"
	.string "We'd been blown off course by a\n"
	.string "typhoon. We put in at a quiet little\l"
	.string "island that grew its own food and\l"
	.string "minded its own business.\p"
	.string "The ground hums there, if you stand\n"
	.string "still. They mended our mast, and fed us,\l"
	.string "and asked only one thing: that we'd\l"
	.string "never bring anybody back.$"

PakStory_EventScript_SternTells_Text_3:
# 86 "data/scripts/tycoon_pak.pory"
	.string "The place is called Holon.$"

PakStory_EventScript_SternTells_Text_4:
# 88 "data/scripts/tycoon_pak.pory"
	.string "…You've been there already? I might\n"
	.string "have known. Thirty years, and I'm the\l"
	.string "last to hear about it.$"

PakStory_EventScript_SternTells_Text_5:
# 92 "data/scripts/tycoon_pak.pory"
	.string "The old sailor here beside me knows the\n"
	.string "way. He'll say he doesn't, unless he\l"
	.string "hears the right word. I was the one who\l"
	.string "taught it to him.$"

PakStory_EventScript_SternTells_Text_6:
# 94 "data/scripts/tycoon_pak.pory"
	.string "The old sailor in the hut along the quay\n"
	.string "knows the way. He'll say he doesn't,\l"
	.string "unless he hears the right word. I was\l"
	.string "the one who taught it to him.$"

PakStory_EventScript_SternTells_Text_7:
# 99 "data/scripts/tycoon_pak.pory"
	.string "Give it to him just like that. If you\n"
	.string "forget it, ask me.\p"
	.string "I can't go myself. I promised them I'd\n"
	.string "never bring anybody, and I'm a little\l"
	.string "ashamed of how long I've let myself off\l"
	.string "with that. Find out what's become of\l"
	.string "them, {PLAYER}, and what anybody\l"
	.string "wants with a tower full of magnets.$"

PakStory_EventScript_TheWord_Text_0:
# 108 "data/scripts/tycoon_pak.pory"
	.string "Captain Stern whispered a word:\n"
	.string "“{STR_VAR_1}”.$"

PakStory_EventScript_SternAfter_Text_0:
# 120 "data/scripts/tycoon_pak.pory"
	.string "So that's what the tower was for. And\n"
	.string "you've switched it off? Good. I hope\l"
	.string "the ground's humming again.\p"
	.string "Somebody paid for all that, though.\n"
	.string "Keep an eye open for that little\l"
	.string "abacus.$"

PakStory_EventScript_SternAfter_Text_1:
# 122 "data/scripts/tycoon_pak.pory"
	.string "Holon, {PLAYER}. Tell the old sailor\n"
	.string "the word, and he'll take you.$"

PakStory_EventScript_GotReceipt_Text_0:
# 152 "data/scripts/tycoon_pak.pory"
	.string "It's a receipt, paid in cash. There's no\n"
	.string "name on it, only a stamp: a tiny abacus.$"

PakStory_EventScript_GotReceipt_Text_1:
# 155 "data/scripts/tycoon_pak.pory"
	.string "You fold it up and keep it in a pocket\n"
	.string "instead.$"

PakStory_EventScript_GotReceipt_Text_2:
# 158 "data/scripts/tycoon_pak.pory"
	.string "It's another receipt, with the same tiny\n"
	.string "abacus stamped on it. You put it with\l"
	.string "the first one.$"

PakStory_EventScript_GotReceipt_Text_3:
# 161 "data/scripts/tycoon_pak.pory"
	.string "All three receipts have the same tiny\n"
	.string "abacus. Held up to the light, they've all\l"
	.string "got the same watermark, too: the Grand\l"
	.string "Juran Casino.\p"
	.string "Somebody in the casino's counting room\n"
	.string "might know that stamp.$"

PakStory_EventScript_Desmond_Text_0:
# 180 "data/scripts/tycoon_pak.pory"
	.string "Captain Stern came to see us. He asked\n"
	.string "what my lodestones looked like, and\l"
	.string "wrote it all down, and thanked me. I\l"
	.string "don't know what for.\p"
	.string "Probopass has cheered up. I've started\n"
	.string "a new collection. Pebbles, this time.\l"
	.string "Nobody wants pebbles.$"

PakStory_EventScript_Probopass_Text_0:
# 199 "data/scripts/tycoon_pak.pory"
	.string "Probopass: Nosepass! Its nose is\n"
	.string "pointing out to sea.$"

PakStory_EventScript_Priscilla_Text_0:
# 207 "data/scripts/tycoon_pak.pory"
	.string "The captain told me where my husband's\n"
	.string "cable went. Not where, exactly. A long\l"
	.string "way, he said, and the people there were\l"
	.string "kind to him once.\p"
	.string "Sylveon sleeps on my hats now. I've had\n"
	.string "to buy more hats.$"

PakStory_EventScript_Sylveon_Text_0:
# 225 "data/scripts/tycoon_pak.pory"
	.string "Sylveon: Fii…$"

PakStory_EventScript_Sylveon_Text_1:
# 227 "data/scripts/tycoon_pak.pory"
	.string "It's looking at the empty warehouse\n"
	.string "below the quay.$"

PakStory_EventScript_Lim_Text_0:
# 234 "data/scripts/tycoon_pak.pory"
	.string "I've stopped selling magnets.\n"
	.string "Magnezone keeps the lifts running now,\l"
	.string "and it's on the payroll.\p"
	.string "We haven't had an electricity bill since.$"

PakStory_EventScript_Magnezone_Text_0:
# 253 "data/scripts/tycoon_pak.pory"
	.string "Magnezone: Bzzzt!$"

PakStory_EventScript_Teller_Text_0:
# 264 "data/scripts/tycoon_pak.pory"
	.string "May I see those? An abacus… That's\n"
	.string "Tycoon Pak's own stamp. Nobody else was\l"
	.string "allowed to touch it.\p"
	.string "He left by the back stairs on the night\n"
	.string "it all went wrong, and nobody's seen him\l"
	.string "since. But he never closed his account.$"

PakStory_EventScript_Teller_Text_1:
# 265 "data/scripts/tycoon_pak.pory"
	.string "And money still goes out of it every\n"
	.string "week, in cash, to pay a freight bill at\l"
	.string "the cargo hall at Changu Airport. Always\l"
	.string "the same bill.\p"
	.string "We were told to pay back the stalls.\n"
	.string "Nobody's told us what to do about that.$"

PakStory_EventScript_Teller_Text_2:
# 269 "data/scripts/tycoon_pak.pory"
	.string "Tycoon Pak's freight bill is for the\n"
	.string "cargo hall at Changu Airport. There's\l"
	.string "another one due today.$"

PakStory_EventScript_Teller_Text_3:
# 272 "data/scripts/tycoon_pak.pory"
	.string "Tycoon Pak has written to us, to close\n"
	.string "his account. There's no address on the\l"
	.string "letter.\p"
	.string "He says we're out by one coin. We've\n"
	.string "counted all of it again, twice. He's\l"
	.string "right.$"

PakStory_EventScript_Cargo_Text_0:
# 307 "data/scripts/tycoon_pak.pory"
	.string "PAK: Two hundred and eleven, two\n"
	.string "hundred and twelve…$"

PakStory_EventScript_Cargo_Text_1:
# 312 "data/scripts/tycoon_pak.pory"
	.string "PAK: You again! That's twice you've\n"
	.string "made me lose count. It's going on your\l"
	.string "bill.$"

PakStory_EventScript_Cargo_Text_2:
# 313 "data/scripts/tycoon_pak.pory"
	.string "PAK: Before you start shouting,\n"
	.string "nothing in here is stolen. Every crate\l"
	.string "has been bought and paid for, with a\l"
	.string "receipt.\p"
	.string "I lend money to people with ideas, and\n"
	.string "they pay me back with whatever they've\l"
	.string "got. Some have a casino. Some have a\l"
	.string "tower. I don't ask what they're for. I\l"
	.string "only count them.$"

PakStory_EventScript_Cargo_Text_3:
# 317 "data/scripts/tycoon_pak.pory"
	.string "RESEARCHER: But Tycoon, you said\n"
	.string "nobody would come!$"

PakStory_EventScript_Cargo_Text_4:
# 320 "data/scripts/tycoon_pak.pory"
	.string "PAK: I said nobody would pay to come.\n"
	.string "This one does it for nothing. It's\l"
	.string "dreadful for business.\p"
	.string "See to it, would you? I've a park to look\n"
	.string "at.$"

PakStory_EventScript_Cargo_Text_5:
# 330 "data/scripts/tycoon_pak.pory"
	.string "RESEARCHER: I'm only here to feed them!\n"
	.string "But if I go back without the money,\l"
	.string "they'll stop my research.\p"
	.string "I'm sorry about this. I really am.$"

PakStory_EventScript_Cargo_Text_6:
# 333 "data/scripts/tycoon_pak.pory"
	.string "RESEARCHER: Please don't ask me where\n"
	.string "they're going. I signed a form.\p"
	.string "A tycoon pays for our work. We needed\n"
	.string "magnets, bigger than anybody at home\l"
	.string "would sell us, and he found them. I've\l"
	.string "never been told his name, and he's never\l"
	.string "asked for mine.$"

PakStory_EventScript_Cargo_Text_7:
# 334 "data/scripts/tycoon_pak.pory"
	.string "RESEARCHER: We're building a tower.\n"
	.string "When it's switched on, they say it will\l"
	.string "change everything we know about\l"
	.string "Pokémon.\p"
	.string "I'm going home. I don't think I want to\n"
	.string "be there when they switch it on.$"

PakStory_EventScript_Cargo_Text_8:
# 343 "data/scripts/tycoon_pak.pory"
	.string "There are five crates of magnets and\n"
	.string "cable. Somebody has cut the same word\l"
	.string "out of every label, so there's nothing\l"
	.string "to say where they're going.$"

PakStory_EventScript_Cargo_Text_9:
# 345 "data/scripts/tycoon_pak.pory"
	.string "A wild Magnemite has stuck itself to\n"
	.string "the biggest crate, and it won't come\l"
	.string "off.$"

PakStory_EventScript_Cargo_Text_10:
# 347 "data/scripts/tycoon_pak.pory"
	.string "Tycoon Pak's gone, and that's as far as\n"
	.string "the trail goes. Captain Stern ought to\l"
	.string "hear about this.$"

PakStory_EventScript_CargoMagnemite_Text_0:
# 358 "data/scripts/tycoon_pak.pory"
	.string "Magnemite: Bzzt! It's stuck fast to a\n"
	.string "crate of magnets, and very happy about\l"
	.string "it.$"

PakStory_Text_Call::
# 43 "data/scripts/tycoon_pak.pory"
	.string "STERN: {PLAYER}? Captain\n"
	.string "Stern here. A freighter put in\l"
	.string "at Wavebreak last night, for\l"
	.string "fuel.\p"
	.string "I had a look at her log. There's a\n"
	.string "heading in it I've only sailed\l"
	.string "once, thirty years ago, to\l"
	.string "somewhere I promised to keep\l"
	.string "quiet about.\p"
	.string "And her hold was full of\n"
	.string "magnets.\p"
	.string "Find me at the old dock in\n"
	.string "Wavebreak Town. I'd be grateful\l"
	.string "if you didn't mention this to\l"
	.string "anybody.$"

PakStory_Text_DesmondIntro::
# 191 "data/scripts/tycoon_pak.pory"
	.string "Careful! Don't mind Probopass, it's\n"
	.string "sulking.\p"
	.string "I've sold every lodestone I owned,\n"
	.string "forty years of collecting. It misses\l"
	.string "them. Would you like to see what's left?$"

PakStory_Text_DesmondDefeat::
# 192 "data/scripts/tycoon_pak.pory"
	.string "Stuck fast!$"

PakStory_Text_DesmondPost::
# 193 "data/scripts/tycoon_pak.pory"
	.string "A man came and paid in cash, far more\n"
	.string "than they're worth. He never even asked\l"
	.string "to see them. He only wanted the big\l"
	.string "ones, and as many as I had.\p"
	.string "They went off in a crate with CARGO\n"
	.string "stamped on the side. Here, look. That's\l"
	.string "the receipt.$"

PakStory_Text_PriscillaIntro::
# 218 "data/scripts/tycoon_pak.pory"
	.string "Do you know about cable? Neither did I,\n"
	.string "until my husband left me a warehouse\l"
	.string "full of it. Miles of copper, on great big\l"
	.string "reels.\p"
	.string "A gentleman bought every reel last\n"
	.string "month. Sylveon used to sleep on them,\l"
	.string "and she hasn't forgiven me. Perhaps a\l"
	.string "battle would cheer her up?$"

PakStory_Text_PriscillaDefeat::
# 219 "data/scripts/tycoon_pak.pory"
	.string "She's smiling! Did you see?$"

PakStory_Text_PriscillaPost::
# 220 "data/scripts/tycoon_pak.pory"
	.string "He paid in cash, and wouldn't say where\n"
	.string "it was going. Somewhere very big, to\l"
	.string "need that much wire.\p"
	.string "You can have the receipt. I don't want\n"
	.string "it. I only want her to stop sulking.$"

PakStory_Text_LimIntro::
# 245 "data/scripts/tycoon_pak.pory"
	.string "Do you know what an electromagnet the\n"
	.string "size of a tram is worth? I do. I sold\l"
	.string "three of them on Monday, for twice\l"
	.string "that.\p"
	.string "I've had the lights out in two office\n"
	.string "blocks ever since, and Magnezone's\l"
	.string "taken it personally. Shall I show you?$"

PakStory_Text_LimDefeat::
# 246 "data/scripts/tycoon_pak.pory"
	.string "Power cut!$"

PakStory_Text_LimPost::
# 247 "data/scripts/tycoon_pak.pory"
	.string "I asked for a cheque. I got cash, and\n"
	.string "this. They say there'll be another order\l"
	.string "soon, if I'm interested.\p"
	.string "I'm not. Not until the lifts are working.$"

PakStory_Text_SorenDefeat::
# 352 "data/scripts/tycoon_pak.pory"
	.string "I told them I was better with a\n"
	.string "microscope.$"
