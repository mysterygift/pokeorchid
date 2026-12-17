PakStory_EventScript_CheckReady::
# 9 "data/scripts/tycoon_pak.pory"
	callnative JuranCasino_GetState
# 10 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_ASKED
	goto_if_lt PakStory_EventScript_CheckReady_5
PakStory_EventScript_CheckReady_3:
# 13 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, FALSE
PakStory_EventScript_CheckReady_1:
	return

PakStory_EventScript_CheckReady_2:
# 11 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, TRUE
	goto PakStory_EventScript_CheckReady_1

PakStory_EventScript_CheckReady_4:
# 10 "data/scripts/tycoon_pak.pory"
	compare VAR_TIKSI_STORY, 3
	goto_if_ge PakStory_EventScript_CheckReady_8
	goto PakStory_EventScript_CheckReady_3

PakStory_EventScript_CheckReady_5:
# 10 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_SYS_GAME_CLEAR, PakStory_EventScript_CheckReady_4
	goto PakStory_EventScript_CheckReady_3

PakStory_EventScript_CheckReady_8:
# 10 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge PakStory_EventScript_CheckReady_2
	goto PakStory_EventScript_CheckReady_3


PakStory_EventScript_PlaceOwner::
# 20 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_ASKED
	goto_if_lt PakStory_EventScript_PlaceOwner_2
PakStory_EventScript_PlaceOwner_1:
	return

PakStory_EventScript_PlaceOwner_2:
# 21 "data/scripts/tycoon_pak.pory"
	setflag FLAG_TEMP_2
	goto PakStory_EventScript_PlaceOwner_1


PakStory_EventScript_Call::
# 29 "data/scripts/tycoon_pak.pory"
	lockall
# 30 "data/scripts/tycoon_pak.pory"
	setvar VAR_TEMP_1, 0
# 31 "data/scripts/tycoon_pak.pory"
	delay 40
# 32 "data/scripts/tycoon_pak.pory"
	playse SE_POKENAV_CALL
# 33 "data/scripts/tycoon_pak.pory"
	waitse
# 34 "data/scripts/tycoon_pak.pory"
	pokenavcall PakStory_Text_Call
# 35 "data/scripts/tycoon_pak.pory"
	waitmessage
# 36 "data/scripts/tycoon_pak.pory"
	closemessage
# 37 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_CALLED
# 38 "data/scripts/tycoon_pak.pory"
	releaseall
	end


PakStory_EventScript_Stern::
# 50 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_CheckReady
# 51 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PakStory_EventScript_Stern_2
PakStory_EventScript_Stern_1:
# 54 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_CountReceipts
# 55 "data/scripts/tycoon_pak.pory"
	switch VAR_PAK_STORY
# 56 "data/scripts/tycoon_pak.pory"
	case PAK_STORY_ASKED, PakStory_EventScript_Stern_6
# 62 "data/scripts/tycoon_pak.pory"
	case PAK_STORY_STAMP, PakStory_EventScript_Stern_7
# 64 "data/scripts/tycoon_pak.pory"
	case PAK_STORY_CARGO, PakStory_EventScript_Stern_8
# 66 "data/scripts/tycoon_pak.pory"
	case PAK_STORY_HOLON, PakStory_EventScript_Stern_9
PakStory_EventScript_Stern_4:
	return

PakStory_EventScript_Stern_2:
# 52 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_SternAsks
	goto PakStory_EventScript_Stern_1

PakStory_EventScript_Stern_6:
# 57 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, 3
	goto_if_eq PakStory_EventScript_Stern_10
# 60 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Stern_Text_1
	goto PakStory_EventScript_Stern_4

PakStory_EventScript_Stern_7:
# 63 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Stern_Text_2
	goto PakStory_EventScript_Stern_4

PakStory_EventScript_Stern_8:
# 65 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_SternTells
	goto PakStory_EventScript_Stern_4

PakStory_EventScript_Stern_9:
# 67 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_SternAfter
	goto PakStory_EventScript_Stern_4

PakStory_EventScript_Stern_10:
# 58 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Stern_Text_0
	goto PakStory_EventScript_Stern_4


PakStory_EventScript_SternAsks:
# 73 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAsks_Text_0
# 74 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAsks_Text_1
# 75 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAsks_Text_2
# 76 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAsks_Text_3
# 77 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_ASKED
	return


PakStory_EventScript_SternTells:
# 82 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_0
# 83 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_1
# 84 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_2
# 85 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_3
# 86 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_VOYAGE_HOLON, PakStory_EventScript_SternTells_2
# 89 "data/scripts/tycoon_pak.pory"
	call WavebreakTown_EventScript_IsSailorAtDock
# 90 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PakStory_EventScript_SternTells_5
# 93 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_6
PakStory_EventScript_SternTells_1:
# 96 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_TheWord
# 97 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_HOLON
# 98 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_7
# 99 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_8
# 100 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_OfferKrabby
	return

PakStory_EventScript_SternTells_2:
# 87 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_4
	goto PakStory_EventScript_SternTells_1

PakStory_EventScript_SternTells_5:
# 91 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternTells_Text_5
	goto PakStory_EventScript_SternTells_1


PakStory_EventScript_TheWord:
# 106 "data/scripts/tycoon_pak.pory"
	setvar VAR_0x8006, VOYAGE_DEST_HOLON
# 107 "data/scripts/tycoon_pak.pory"
	callnative Voyage_BufferCode
# 108 "data/scripts/tycoon_pak.pory"
	playfanfare MUS_OBTAIN_ITEM
# 109 "data/scripts/tycoon_pak.pory"
	message PakStory_EventScript_TheWord_Text_0
# 110 "data/scripts/tycoon_pak.pory"
	waitmessage
# 111 "data/scripts/tycoon_pak.pory"
	waitfanfare
# 112 "data/scripts/tycoon_pak.pory"
	waitbuttonpress
# 113 "data/scripts/tycoon_pak.pory"
	closemessage
	return


PakStory_EventScript_SternAfter:
# 118 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, PakStory_EventScript_SternAfter_6
PakStory_EventScript_SternAfter_5:
# 120 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, PakStory_EventScript_SternAfter_3
# 123 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAfter_Text_1
# 124 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_TheWord
PakStory_EventScript_SternAfter_1:
# 126 "data/scripts/tycoon_pak.pory"
	goto_if_unset FLAG_PAK_STORY_RECEIVED_KRABBY, PakStory_EventScript_SternAfter_12
PakStory_EventScript_SternAfter_11:
	return

PakStory_EventScript_SternAfter_2:
	goto PakStory_EventScript_SternAfter_1

PakStory_EventScript_SternAfter_3:
# 121 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAfter_Text_0
	goto PakStory_EventScript_SternAfter_1

PakStory_EventScript_SternAfter_6:
# 118 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_PAK_LAST_PAPERS, PakStory_EventScript_SternAfter_2
# 118 "data/scripts/tycoon_pak.pory"
	goto_if_set FLAG_VILLA_KEYS, PakStory_EventScript_SternAfter_2
	goto PakStory_EventScript_SternAfter_5

PakStory_EventScript_SternAfter_12:
# 127 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_SternAfter_Text_2
# 128 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_OfferKrabby
	goto PakStory_EventScript_SternAfter_11


PakStory_EventScript_OfferKrabby:
# 135 "data/scripts/tycoon_pak.pory"
	setvar VAR_0x8008, SPECIES_KRABBY_DELTA
# 136 "data/scripts/tycoon_pak.pory"
	showmonpic VAR_0x8008, 10, 3
# 137 "data/scripts/tycoon_pak.pory"
	playmoncry VAR_0x8008, CRY_MODE_NORMAL
# 138 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_OfferKrabby_Text_0, MSGBOX_YESNO
# 139 "data/scripts/tycoon_pak.pory"
	hidemonpic
# 140 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, NO
	goto_if_eq PakStory_EventScript_OfferKrabby_2
# 144 "data/scripts/tycoon_pak.pory"
	givemon SPECIES_KRABBY_DELTA, 30
# 145 "data/scripts/tycoon_pak.pory"
	copyvar VAR_0x800B, VAR_RESULT
# 146 "data/scripts/tycoon_pak.pory"
	compare VAR_0x800B, MON_CANT_GIVE
	goto_if_eq PakStory_EventScript_OfferKrabby_5
# 150 "data/scripts/tycoon_pak.pory"
	setflag FLAG_PAK_STORY_RECEIVED_KRABBY
# 151 "data/scripts/tycoon_pak.pory"
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8008
# 152 "data/scripts/tycoon_pak.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8008
# 153 "data/scripts/tycoon_pak.pory"
	playfanfare MUS_OBTAIN_ITEM
# 154 "data/scripts/tycoon_pak.pory"
	message PakStory_EventScript_OfferKrabby_Text_3
# 155 "data/scripts/tycoon_pak.pory"
	waitmessage
# 156 "data/scripts/tycoon_pak.pory"
	waitfanfare
# 157 "data/scripts/tycoon_pak.pory"
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
# 158 "data/scripts/tycoon_pak.pory"
	closemessage
# 159 "data/scripts/tycoon_pak.pory"
	compare VAR_0x800B, MON_GIVEN_TO_PARTY
	goto_if_eq PakStory_EventScript_OfferKrabby_8
# 166 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, YES
	goto_if_eq PakStory_EventScript_OfferKrabby_14
PakStory_EventScript_OfferKrabby_13:
# 169 "data/scripts/tycoon_pak.pory"
	call Common_EventScript_TransferredToPC
PakStory_EventScript_OfferKrabby_7:
# 171 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_OfferKrabby_Text_4
	return

PakStory_EventScript_OfferKrabby_2:
# 141 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_OfferKrabby_Text_1
	return

PakStory_EventScript_OfferKrabby_5:
# 147 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_OfferKrabby_Text_2
	return

PakStory_EventScript_OfferKrabby_8:
# 160 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, YES
	goto_if_eq PakStory_EventScript_OfferKrabby_11
	goto PakStory_EventScript_OfferKrabby_7

PakStory_EventScript_OfferKrabby_11:
# 161 "data/scripts/tycoon_pak.pory"
	call Common_EventScript_GetGiftMonPartySlot
# 162 "data/scripts/tycoon_pak.pory"
	call Common_EventScript_NameReceivedPartyMon
# 163 "data/scripts/tycoon_pak.pory"
	lock
	goto PakStory_EventScript_OfferKrabby_7

PakStory_EventScript_OfferKrabby_14:
# 167 "data/scripts/tycoon_pak.pory"
	call Common_EventScript_NameReceivedBoxMon
	goto PakStory_EventScript_OfferKrabby_13


PakStory_EventScript_CountReceipts::
# 179 "data/scripts/tycoon_pak.pory"
	setvar VAR_0x8004, 0
# 180 "data/scripts/tycoon_pak.pory"
	checktrainerflag TRAINER_PAK_STORY_DESMOND
	goto_if 1, PakStory_EventScript_CountReceipts_2
PakStory_EventScript_CountReceipts_1:
# 183 "data/scripts/tycoon_pak.pory"
	checktrainerflag TRAINER_PAK_STORY_PRISCILLA
	goto_if 1, PakStory_EventScript_CountReceipts_5
PakStory_EventScript_CountReceipts_4:
# 186 "data/scripts/tycoon_pak.pory"
	checktrainerflag TRAINER_PAK_STORY_LIM
	goto_if 1, PakStory_EventScript_CountReceipts_8
PakStory_EventScript_CountReceipts_7:
# 189 "data/scripts/tycoon_pak.pory"
	copyvar VAR_RESULT, VAR_0x8004
	return

PakStory_EventScript_CountReceipts_2:
# 181 "data/scripts/tycoon_pak.pory"
	addvar VAR_0x8004, 1
	goto PakStory_EventScript_CountReceipts_1

PakStory_EventScript_CountReceipts_5:
# 184 "data/scripts/tycoon_pak.pory"
	addvar VAR_0x8004, 1
	goto PakStory_EventScript_CountReceipts_4

PakStory_EventScript_CountReceipts_8:
# 187 "data/scripts/tycoon_pak.pory"
	addvar VAR_0x8004, 1
	goto PakStory_EventScript_CountReceipts_7


PakStory_EventScript_GotReceipt:
# 194 "data/scripts/tycoon_pak.pory"
	closemessage
# 195 "data/scripts/tycoon_pak.pory"
	playse SE_PIN
# 196 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_CountReceipts
# 197 "data/scripts/tycoon_pak.pory"
	switch VAR_RESULT
# 198 "data/scripts/tycoon_pak.pory"
	case 1, PakStory_EventScript_GotReceipt_3
# 200 "data/scripts/tycoon_pak.pory"
	case 2, PakStory_EventScript_GotReceipt_4
# 203 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_GotReceipt_Text_2
PakStory_EventScript_GotReceipt_1:
# 205 "data/scripts/tycoon_pak.pory"
	release
	end

PakStory_EventScript_GotReceipt_3:
# 199 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_GotReceipt_Text_0
	goto PakStory_EventScript_GotReceipt_1

PakStory_EventScript_GotReceipt_4:
# 201 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_GotReceipt_Text_1
	goto PakStory_EventScript_GotReceipt_1


PakStory_EventScript_Desmond::
# 210 "data/scripts/tycoon_pak.pory"
	trainerbattle_single TRAINER_PAK_STORY_DESMOND, PakStory_Text_DesmondIntro, PakStory_Text_DesmondDefeat, PakStory_EventScript_DesmondDefeated
# 211 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_HOLON
	goto_if_ge PakStory_EventScript_Desmond_1
# 214 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_DesmondPost, MSGBOX_AUTOCLOSE
	return

PakStory_EventScript_Desmond_1:
# 212 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Desmond_Text_0, MSGBOX_AUTOCLOSE
	return


PakStory_EventScript_DesmondDefeated:
# 219 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_DesmondPost
# 220 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_GotReceipt
	return


PakStory_EventScript_Persian::
# 228 "data/scripts/tycoon_pak.pory"
	lock
# 229 "data/scripts/tycoon_pak.pory"
	faceplayer
# 230 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_PERSIAN_DELTA, CRY_MODE_NORMAL
# 231 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Persian_Text_0
# 232 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 233 "data/scripts/tycoon_pak.pory"
	release
	return


PakStory_EventScript_Priscilla::
# 237 "data/scripts/tycoon_pak.pory"
	trainerbattle_single TRAINER_PAK_STORY_PRISCILLA, PakStory_Text_PriscillaIntro, PakStory_Text_PriscillaDefeat, PakStory_EventScript_PriscillaDefeated
# 238 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_HOLON
	goto_if_ge PakStory_EventScript_Priscilla_1
# 241 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_PriscillaPost, MSGBOX_AUTOCLOSE
	return

PakStory_EventScript_Priscilla_1:
# 239 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Priscilla_Text_0, MSGBOX_AUTOCLOSE
	return


PakStory_EventScript_PriscillaDefeated:
# 246 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_PriscillaPost
# 247 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_GotReceipt
	return


PakStory_EventScript_Eevee::
# 255 "data/scripts/tycoon_pak.pory"
	lock
# 256 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_EEVEE_DELTA, CRY_MODE_WEAK
# 257 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Eevee_Text_0
# 258 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 259 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Eevee_Text_1
# 260 "data/scripts/tycoon_pak.pory"
	release
	return


PakStory_EventScript_Lim::
# 264 "data/scripts/tycoon_pak.pory"
	trainerbattle_single TRAINER_PAK_STORY_LIM, PakStory_Text_LimIntro, PakStory_Text_LimDefeat, PakStory_EventScript_LimDefeated
# 265 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_HOLON
	goto_if_ge PakStory_EventScript_Lim_1
# 268 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_LimPost, MSGBOX_AUTOCLOSE
	return

PakStory_EventScript_Lim_1:
# 266 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Lim_Text_0, MSGBOX_AUTOCLOSE
	return


PakStory_EventScript_LimDefeated:
# 273 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_Text_LimPost
# 274 "data/scripts/tycoon_pak.pory"
	goto PakStory_EventScript_GotReceipt
	return


PakStory_EventScript_Dragonair::
# 282 "data/scripts/tycoon_pak.pory"
	lock
# 283 "data/scripts/tycoon_pak.pory"
	faceplayer
# 284 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_DRAGONAIR_DELTA, CRY_MODE_NORMAL
# 285 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Dragonair_Text_0
# 286 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 287 "data/scripts/tycoon_pak.pory"
	release
	return


PakStory_EventScript_Teller::
# 294 "data/scripts/tycoon_pak.pory"
	call PakStory_EventScript_CountReceipts
# 295 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_ASKED
	goto_if_eq PakStory_EventScript_Teller_8
PakStory_EventScript_Teller_7:
# 300 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_STAMP
	goto_if_eq PakStory_EventScript_Teller_3
# 303 "data/scripts/tycoon_pak.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 1, PakStory_EventScript_Teller_4
# 307 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, FALSE
PakStory_EventScript_Teller_1:
	return

PakStory_EventScript_Teller_2:
# 296 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Teller_Text_0
# 297 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Teller_Text_1
# 298 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_STAMP
# 299 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, TRUE
	goto PakStory_EventScript_Teller_1

PakStory_EventScript_Teller_3:
# 301 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Teller_Text_2
# 302 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, TRUE
	goto PakStory_EventScript_Teller_1

PakStory_EventScript_Teller_4:
# 304 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Teller_Text_3
# 305 "data/scripts/tycoon_pak.pory"
	setvar VAR_RESULT, TRUE
	goto PakStory_EventScript_Teller_1

PakStory_EventScript_Teller_8:
# 295 "data/scripts/tycoon_pak.pory"
	compare VAR_RESULT, 3
	goto_if_eq PakStory_EventScript_Teller_2
	goto PakStory_EventScript_Teller_7


PakStory_EventScript_PlaceCargo::
# 316 "data/scripts/tycoon_pak.pory"
	compare VAR_PAK_STORY, PAK_STORY_STAMP
	goto_if_eq PakStory_EventScript_PlaceCargo_2
# 319 "data/scripts/tycoon_pak.pory"
	setflag FLAG_TEMP_2
# 320 "data/scripts/tycoon_pak.pory"
	setflag FLAG_TEMP_3
# 321 "data/scripts/tycoon_pak.pory"
	setflag FLAG_TEMP_4
PakStory_EventScript_PlaceCargo_1:
	return

PakStory_EventScript_PlaceCargo_2:
# 317 "data/scripts/tycoon_pak.pory"
	setvar VAR_TEMP_1, 1
	goto PakStory_EventScript_PlaceCargo_1


PakStory_EventScript_Cargo::
# 328 "data/scripts/tycoon_pak.pory"
	lockall
# 329 "data/scripts/tycoon_pak.pory"
	setvar VAR_TEMP_1, 0
# 330 "data/scripts/tycoon_pak.pory"
	hidefollower
# 331 "data/scripts/tycoon_pak.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
PakStory_EventScript_Cargo_2:
# 332 "data/scripts/tycoon_pak.pory"
	compare VAR_0x8005, 10
	goto_if_gt PakStory_EventScript_Cargo_3
# 337 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_PLAYER, PakStory_EventScript_Cargo_Movement_1
# 338 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 339 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_0
# 340 "data/scripts/tycoon_pak.pory"
	closemessage
# 341 "data/scripts/tycoon_pak.pory"
	playse SE_PIN
# 342 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_PAK, PakStory_EventScript_Cargo_Movement_2
# 343 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 344 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_1
# 345 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_2
# 346 "data/scripts/tycoon_pak.pory"
	closemessage
# 347 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_SOREN, PakStory_EventScript_Cargo_Movement_2
# 348 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 349 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_3
# 350 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_PAK, Common_Movement_WalkInPlaceFasterRight
# 351 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 352 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_4
# 353 "data/scripts/tycoon_pak.pory"
	closemessage
# 354 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_PAK, PakStory_EventScript_Cargo_Movement_3
# 355 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 356 "data/scripts/tycoon_pak.pory"
	playse SE_EXIT
# 357 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_PAK, PakStory_EventScript_Cargo_Movement_4
# 358 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 359 "data/scripts/tycoon_pak.pory"
	removeobject LOCALID_CARGO_PAK
# 360 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_SOREN, PakStory_EventScript_Cargo_Movement_5
# 361 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 362 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_5
# 363 "data/scripts/tycoon_pak.pory"
	trainerbattle_no_intro TRAINER_PAK_STORY_SOREN, PakStory_Text_SorenDefeat
# 364 "data/scripts/tycoon_pak.pory"
	setvar VAR_PAK_STORY, PAK_STORY_CARGO
# 365 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_6
# 366 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_7
# 367 "data/scripts/tycoon_pak.pory"
	closemessage
# 368 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_SOREN, PakStory_EventScript_Cargo_Movement_3
# 369 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 370 "data/scripts/tycoon_pak.pory"
	playse SE_EXIT
# 371 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_CARGO_SOREN, PakStory_EventScript_Cargo_Movement_4
# 372 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 373 "data/scripts/tycoon_pak.pory"
	removeobject LOCALID_CARGO_SOREN
# 374 "data/scripts/tycoon_pak.pory"
	delay 30
# 375 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_8
# 376 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_KRABBY_DELTA, CRY_MODE_NORMAL
# 377 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_9
# 378 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 379 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_Cargo_Text_10
# 380 "data/scripts/tycoon_pak.pory"
	releaseall
	end

PakStory_EventScript_Cargo_3:
# 333 "data/scripts/tycoon_pak.pory"
	applymovement LOCALID_PLAYER, PakStory_EventScript_Cargo_Movement_0
# 334 "data/scripts/tycoon_pak.pory"
	waitmovement 0
# 335 "data/scripts/tycoon_pak.pory"
	subvar VAR_0x8005, 1
	goto PakStory_EventScript_Cargo_2


PakStory_EventScript_CargoKrabby::
# 387 "data/scripts/tycoon_pak.pory"
	lock
# 388 "data/scripts/tycoon_pak.pory"
	faceplayer
# 389 "data/scripts/tycoon_pak.pory"
	playmoncry SPECIES_KRABBY_DELTA, CRY_MODE_NORMAL
# 390 "data/scripts/tycoon_pak.pory"
	msgbox PakStory_EventScript_CargoKrabby_Text_0
# 391 "data/scripts/tycoon_pak.pory"
	waitmoncry
# 392 "data/scripts/tycoon_pak.pory"
	release
	return


# 333 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_0:
# 333 "data/scripts/tycoon_pak.pory"
	walk_up
	step_end

# 337 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_1:
# 337 "data/scripts/tycoon_pak.pory"
	walk_right
	step_end

# 342 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_2:
# 342 "data/scripts/tycoon_pak.pory"
	face_left
# 342 "data/scripts/tycoon_pak.pory"
	emote_exclamation_mark
# 342 "data/scripts/tycoon_pak.pory"
	delay_16
# 342 "data/scripts/tycoon_pak.pory"
	delay_16
	step_end

# 354 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_3:
# 354 "data/scripts/tycoon_pak.pory"
	walk_down
# 354 "data/scripts/tycoon_pak.pory"
	walk_left
# 354 "data/scripts/tycoon_pak.pory"
	walk_down
# 354 "data/scripts/tycoon_pak.pory"
	walk_down
# 354 "data/scripts/tycoon_pak.pory"
	walk_left
# 354 "data/scripts/tycoon_pak.pory"
	walk_left
# 354 "data/scripts/tycoon_pak.pory"
	walk_left
# 354 "data/scripts/tycoon_pak.pory"
	walk_left
	step_end

# 357 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_4:
# 357 "data/scripts/tycoon_pak.pory"
	face_down
# 357 "data/scripts/tycoon_pak.pory"
	set_invisible
	step_end

# 360 "data/scripts/tycoon_pak.pory"
PakStory_EventScript_Cargo_Movement_5:
# 360 "data/scripts/tycoon_pak.pory"
	walk_left
# 360 "data/scripts/tycoon_pak.pory"
	walk_down
# 360 "data/scripts/tycoon_pak.pory"
	face_left
	step_end

PakStory_EventScript_Stern_Text_0:
# 58 "data/scripts/tycoon_pak.pory"
	.string "An abacus, on the casino's own paper?\n"
	.string "You know your way round that place\l"
	.string "better than I do.\p"
	.string "Try the counting room. Somebody who\n"
	.string "counts money all day will know whose\l"
	.string "stamp that is.$"

PakStory_EventScript_Stern_Text_1:
# 60 "data/scripts/tycoon_pak.pory"
	.string "There are three of them in Tosa. One's\n"
	.string "in Juran City, outside the casino. One's\l"
	.string "at Tosa Port, above the quay. And one's\l"
	.string "in Changu City, by the Pokémon Centre.\p"
	.string "I wouldn't start by asking questions.\n"
	.string "Start with a battle.$"

PakStory_EventScript_Stern_Text_2:
# 63 "data/scripts/tycoon_pak.pory"
	.string "A banker? I was expecting a pirate. I'd\n"
	.string "know what to do with a pirate.\p"
	.string "Go and look in that cargo hall at Changu\n"
	.string "Airport. If boxes are still coming in,\l"
	.string "somebody will be there to count them.$"

PakStory_EventScript_SternAsks_Text_0:
# 73 "data/scripts/tycoon_pak.pory"
	.string "I'm glad you're here, {PLAYER}. It\n"
	.string "isn't about Tiksi this time.\p"
	.string "You've battled my Kingler, who's as warm\n"
	.string "as a kettle, and my Gyarados, who gives\l"
	.string "off sparks. They're called Delta\l"
	.string "Pokémon. The place they come from\l"
	.string "makes them like that.$"

PakStory_EventScript_SternAsks_Text_1:
# 74 "data/scripts/tycoon_pak.pory"
	.string "I found it thirty years ago, and I've\n"
	.string "never told a soul where it is. I know\l"
	.string "what people are like. They'd go there\l"
	.string "with nets.\p"
	.string "Now there are three more Delta Pokémon\n"
	.string "in Tosa, and I didn't bring them.$"

PakStory_EventScript_SternAsks_Text_2:
# 75 "data/scripts/tycoon_pak.pory"
	.string "Somebody's selling them. One went to a\n"
	.string "collector in Juran City, outside the\l"
	.string "casino. One's at Tosa Port, above the\l"
	.string "quay. And one's in Changu City, by the\l"
	.string "Pokémon Centre.\p"
	.string "Their owners won't talk to the Elite\n"
	.string "Four. They think I'm going to take their\l"
	.string "Pokémon away. But nobody can resist a\l"
	.string "battle with the Champion.$"

PakStory_EventScript_SternAsks_Text_3:
# 76 "data/scripts/tycoon_pak.pory"
	.string "Find out who sold them. Then come and\n"
	.string "tell me.$"

PakStory_EventScript_SternTells_Text_0:
# 82 "data/scripts/tycoon_pak.pory"
	.string "Five boxes, with the same word cut out\n"
	.string "of every label. And a tower?\p"
	.string "There wasn't any tower when I was\n"
	.string "there.$"

PakStory_EventScript_SternTells_Text_1:
# 83 "data/scripts/tycoon_pak.pory"
	.string "Thirty years of keeping my mouth shut,\n"
	.string "and a banker's found it anyway. Then\l"
	.string "there's no use in keeping the secret\l"
	.string "from you.$"

PakStory_EventScript_SternTells_Text_2:
# 84 "data/scripts/tycoon_pak.pory"
	.string "We'd been blown off course by a\n"
	.string "typhoon. We put in at a quiet little\l"
	.string "island that grew its own food and\l"
	.string "minded its own business.\p"
	.string "The ground hums there, if you stand\n"
	.string "still. The Pokémon that live on it come\l"
	.string "out different. One night a Krabby\l"
	.string "climbed up our anchor chain, as warm as\l"
	.string "a teapot, and it wouldn't get off again.\l"
	.string "That's my Kingler.$"

PakStory_EventScript_SternTells_Text_3:
# 85 "data/scripts/tycoon_pak.pory"
	.string "The place is called Holon.$"

PakStory_EventScript_SternTells_Text_4:
# 87 "data/scripts/tycoon_pak.pory"
	.string "…You've been there already? I might\n"
	.string "have known. Thirty years, and I'm the\l"
	.string "last to hear about it.$"

PakStory_EventScript_SternTells_Text_5:
# 91 "data/scripts/tycoon_pak.pory"
	.string "The old sailor here beside me knows the\n"
	.string "way. He'll say he doesn't, unless he\l"
	.string "hears the right word. I was the one who\l"
	.string "taught it to him.$"

PakStory_EventScript_SternTells_Text_6:
# 93 "data/scripts/tycoon_pak.pory"
	.string "The old sailor in the hut along the quay\n"
	.string "knows the way. He'll say he doesn't,\l"
	.string "unless he hears the right word. I was\l"
	.string "the one who taught it to him.$"

PakStory_EventScript_SternTells_Text_7:
# 98 "data/scripts/tycoon_pak.pory"
	.string "Give it to him just like that. If you\n"
	.string "forget it, ask me.\p"
	.string "I can't go myself. I promised them I'd\n"
	.string "never bring anybody, and I'm a little\l"
	.string "ashamed of how long I've let myself off\l"
	.string "with that. Find out what's become of\l"
	.string "them, {PLAYER}.$"

PakStory_EventScript_SternTells_Text_8:
# 99 "data/scripts/tycoon_pak.pory"
	.string "There's one more thing. The airport sent\n"
	.string "those five boxes down to me. Four of\l"
	.string "them are asleep in the hold, and I'll see\l"
	.string "that they get home.\p"
	.string "The fifth has been up the anchor chain\n"
	.string "twice since breakfast. I know that\l"
	.string "look. It wants to go places.$"

PakStory_EventScript_TheWord_Text_0:
# 109 "data/scripts/tycoon_pak.pory"
	.string "Captain Stern whispered a word:\n"
	.string "“{STR_VAR_1}”.$"

PakStory_EventScript_SternAfter_Text_0:
# 121 "data/scripts/tycoon_pak.pory"
	.string "So that's what the tower was for. And\n"
	.string "you've switched it off? Good. I hope\l"
	.string "the ground's humming again.\p"
	.string "Somebody paid for all that, though.\n"
	.string "Keep an eye open for that little\l"
	.string "abacus.$"

PakStory_EventScript_SternAfter_Text_1:
# 123 "data/scripts/tycoon_pak.pory"
	.string "Holon, {PLAYER}. Tell the old sailor\n"
	.string "the word, and he'll take you.$"

PakStory_EventScript_SternAfter_Text_2:
# 127 "data/scripts/tycoon_pak.pory"
	.string "That Krabby's still here, by the way.\n"
	.string "It's been up the anchor chain again.$"

PakStory_EventScript_OfferKrabby_Text_0:
# 138 "data/scripts/tycoon_pak.pory"
	.string "Will you take this Krabby with you?$"

PakStory_EventScript_OfferKrabby_Text_1:
# 141 "data/scripts/tycoon_pak.pory"
	.string "Then it can help me with the engine. Ask\n"
	.string "me again whenever you like.$"

PakStory_EventScript_OfferKrabby_Text_2:
# 147 "data/scripts/tycoon_pak.pory"
	.string "You haven't any room for it. Never mind.\n"
	.string "It can help me with the engine until you\l"
	.string "have.$"

PakStory_EventScript_OfferKrabby_Text_3:
# 154 "data/scripts/tycoon_pak.pory"
	.string "{PLAYER} received {STR_VAR_1}!$"

PakStory_EventScript_OfferKrabby_Text_4:
# 171 "data/scripts/tycoon_pak.pory"
	.string "Look after it. They're good company on\n"
	.string "a long night.$"

PakStory_EventScript_GotReceipt_Text_0:
# 199 "data/scripts/tycoon_pak.pory"
	.string "It's a receipt for one Pokémon. There's\n"
	.string "no name on it, only a stamp: a tiny\l"
	.string "abacus.$"

PakStory_EventScript_GotReceipt_Text_1:
# 201 "data/scripts/tycoon_pak.pory"
	.string "It's another receipt, with the same tiny\n"
	.string "abacus stamped on it.$"

PakStory_EventScript_GotReceipt_Text_2:
# 203 "data/scripts/tycoon_pak.pory"
	.string "All three receipts have the same tiny\n"
	.string "abacus. Held up to the light, they've all\l"
	.string "got the same watermark, too: the Grand\l"
	.string "Juran Casino.\p"
	.string "Somebody in the casino's counting room\n"
	.string "might know that stamp.$"

PakStory_EventScript_Desmond_Text_0:
# 212 "data/scripts/tycoon_pak.pory"
	.string "Captain Stern came to see us. I thought\n"
	.string "he'd want her back. He only asked\l"
	.string "whether she was happy, and whether I\l"
	.string "was oiling her.\p"
	.string "I wasn't. I am now!$"

PakStory_EventScript_Persian_Text_0:
# 231 "data/scripts/tycoon_pak.pory"
	.string "Persian: Prrrrr-clank.$"

PakStory_EventScript_Priscilla_Text_0:
# 239 "data/scripts/tycoon_pak.pory"
	.string "The captain told me what they eat where\n"
	.string "he comes from. He's had two bowls!\p"
	.string "He still looks at the sea. But now he\n"
	.string "looks round to see if I'm looking at it\l"
	.string "too.$"

PakStory_EventScript_Eevee_Text_0:
# 257 "data/scripts/tycoon_pak.pory"
	.string "Eevee: …Vee.$"

PakStory_EventScript_Eevee_Text_1:
# 259 "data/scripts/tycoon_pak.pory"
	.string "It's looking out to sea.$"

PakStory_EventScript_Lim_Text_0:
# 266 "data/scripts/tycoon_pak.pory"
	.string "I've stopped calling it an asset. It\n"
	.string "answers to Sparky now, and it's on the\l"
	.string "payroll.\p"
	.string "We haven't had an electricity bill since.$"

PakStory_EventScript_Dragonair_Text_0:
# 285 "data/scripts/tycoon_pak.pory"
	.string "Dragonair: Fzzzt!$"

PakStory_EventScript_Teller_Text_0:
# 296 "data/scripts/tycoon_pak.pory"
	.string "May I see those? An abacus… That's\n"
	.string "Tycoon Pak's own stamp. Nobody else was\l"
	.string "allowed to touch it.\p"
	.string "He left by the back stairs on the night\n"
	.string "it all went wrong, and nobody's seen him\l"
	.string "since. But he never closed his account.$"

PakStory_EventScript_Teller_Text_1:
# 297 "data/scripts/tycoon_pak.pory"
	.string "Money still comes in for him every week,\n"
	.string "in cash. It's always in the same sort of\l"
	.string "envelope, from the cargo hall at Changu\l"
	.string "Airport.\p"
	.string "We were told to pay back the stalls.\n"
	.string "Nobody's told us what to do about that.$"

PakStory_EventScript_Teller_Text_2:
# 301 "data/scripts/tycoon_pak.pory"
	.string "Tycoon Pak's envelopes come from the\n"
	.string "cargo hall at Changu Airport. There's\l"
	.string "another one due today.$"

PakStory_EventScript_Teller_Text_3:
# 304 "data/scripts/tycoon_pak.pory"
	.string "Tycoon Pak has written to us, to close\n"
	.string "his account. There's no address on the\l"
	.string "letter.\p"
	.string "He says we're out by one coin. We've\n"
	.string "counted all of it again, twice. He's\l"
	.string "right.$"

PakStory_EventScript_Cargo_Text_0:
# 339 "data/scripts/tycoon_pak.pory"
	.string "PAK: Two hundred and eleven, two\n"
	.string "hundred and twelve…$"

PakStory_EventScript_Cargo_Text_1:
# 344 "data/scripts/tycoon_pak.pory"
	.string "PAK: You again! That's twice you've\n"
	.string "made me lose count. It's going on your\l"
	.string "bill.$"

PakStory_EventScript_Cargo_Text_2:
# 345 "data/scripts/tycoon_pak.pory"
	.string "PAK: Before you start shouting,\n"
	.string "nothing in here is stolen. Every one of\l"
	.string "them has been bought and paid for.\p"
	.string "I lend money to people with ideas, and\n"
	.string "they pay me back with whatever they've\l"
	.string "got. Some have a casino. Some have a\l"
	.string "tower. I don't ask what's in the boxes. I\l"
	.string "only count them.$"

PakStory_EventScript_Cargo_Text_3:
# 349 "data/scripts/tycoon_pak.pory"
	.string "RESEARCHER: But Tycoon, you said\n"
	.string "nobody would come!$"

PakStory_EventScript_Cargo_Text_4:
# 352 "data/scripts/tycoon_pak.pory"
	.string "PAK: I said nobody would pay to come.\n"
	.string "This one does it for nothing. It's\l"
	.string "dreadful for business.\p"
	.string "See to it, would you? I've a park to look\n"
	.string "at.$"

PakStory_EventScript_Cargo_Text_5:
# 362 "data/scripts/tycoon_pak.pory"
	.string "RESEARCHER: I'm only here to feed them!\n"
	.string "But if I go back without the money,\l"
	.string "they'll stop my research.\p"
	.string "I'm sorry about this. I really am.$"

PakStory_EventScript_Cargo_Text_6:
# 365 "data/scripts/tycoon_pak.pory"
	.string "RESEARCHER: Please don't ask me where\n"
	.string "they're from. I signed a form.\p"
	.string "A tycoon pays for our work. We send him\n"
	.string "Pokémon from the tower, and he sells\l"
	.string "them. I've never been told his name, and\l"
	.string "he's never asked for mine.$"

PakStory_EventScript_Cargo_Text_7:
# 366 "data/scripts/tycoon_pak.pory"
	.string "RESEARCHER: They cried all the way\n"
	.string "here, you know. Every night. I told\l"
	.string "myself it was the engines.\p"
	.string "I'm going home. And I'm not sending any\n"
	.string "more.$"

PakStory_EventScript_Cargo_Text_8:
# 375 "data/scripts/tycoon_pak.pory"
	.string "There are five boxes, with holes in the\n"
	.string "lids. Somebody has cut the same word\l"
	.string "out of every label, so there's nothing\l"
	.string "to say where they came from.$"

PakStory_EventScript_Cargo_Text_9:
# 377 "data/scripts/tycoon_pak.pory"
	.string "The Pokémon from the smallest box is\n"
	.string "trying to untie your shoelaces.$"

PakStory_EventScript_Cargo_Text_10:
# 379 "data/scripts/tycoon_pak.pory"
	.string "Tycoon Pak's gone, and that's as far as\n"
	.string "the trail goes. Captain Stern ought to\l"
	.string "hear about this.$"

PakStory_EventScript_CargoKrabby_Text_0:
# 390 "data/scripts/tycoon_pak.pory"
	.string "Krabby: Kook-ki! It's as warm as a\n"
	.string "teapot.$"

PakStory_Text_Call::
# 42 "data/scripts/tycoon_pak.pory"
	.string "STERN: {PLAYER}? Captain\n"
	.string "Stern here. I'm told you're in\l"
	.string "Juran City. So was I, this\l"
	.string "morning.\p"
	.string "I saw a Persian there on a lead.\n"
	.string "It was made of steel.\p"
	.string "You remember my Kingler. There's\n"
	.string "only one place in the world\l"
	.string "where a Pokémon turns out like\l"
	.string "that, and it isn't Tosa.\p"
	.string "Find me at the old dock in\n"
	.string "Wavebreak Town. I'd be grateful\l"
	.string "if you didn't mention this to\l"
	.string "anybody.$"

PakStory_Text_DesmondIntro::
# 223 "data/scripts/tycoon_pak.pory"
	.string "Careful! Mind her tail, I've only just\n"
	.string "polished it.\p"
	.string "She's a Persian made of steel. There's\n"
	.string "one in the whole of Tosa, and she's mine.\l"
	.string "Would you like to see what I paid for?$"

PakStory_Text_DesmondDefeat::
# 224 "data/scripts/tycoon_pak.pory"
	.string "You've dented her!$"

PakStory_Text_DesmondPost::
# 225 "data/scripts/tycoon_pak.pory"
	.string "I got her out of a catalogue. There\n"
	.string "weren't any names in it, and you had to\l"
	.string "pay before you could see her.\p"
	.string "She came in a box with holes in the lid\n"
	.string "and CARGO stamped on the side. Here,\l"
	.string "look. That's the receipt.$"

PakStory_Text_PriscillaIntro::
# 250 "data/scripts/tycoon_pak.pory"
	.string "Do you know about Pokémon? My Eevee\n"
	.string "won't eat his dinner. He sits here all\l"
	.string "day long and looks at the sea.\p"
	.string "The catalogue said he'd go with the car,\n"
	.string "because he's silver. Perhaps a battle\l"
	.string "would cheer him up?$"

PakStory_Text_PriscillaDefeat::
# 251 "data/scripts/tycoon_pak.pory"
	.string "He wagged his tail! Did you see?$"

PakStory_Text_PriscillaPost::
# 252 "data/scripts/tycoon_pak.pory"
	.string "He's homesick, isn't he? I never thought\n"
	.string "to ask where his home was, and the\l"
	.string "catalogue didn't say.\p"
	.string "You can have the receipt. I don't want\n"
	.string "it. I only want him to eat his dinner.$"

PakStory_Text_LimIntro::
# 277 "data/scripts/tycoon_pak.pory"
	.string "That Dragonair isn't a pet. It's an\n"
	.string "asset. It's worth twice what I paid for\l"
	.string "it, and I've only had it since Monday.\p"
	.string "It's also put the lights out in three\n"
	.string "office blocks. Shall I show you?$"

PakStory_Text_LimDefeat::
# 278 "data/scripts/tycoon_pak.pory"
	.string "My asset!$"

PakStory_Text_LimPost::
# 279 "data/scripts/tycoon_pak.pory"
	.string "It's losing value as we speak. This\n"
	.string "morning it bit the accountant.\p"
	.string "I sent the money in cash, and this is all\n"
	.string "I got back, apart from the Dragonair.\l"
	.string "They say there's another delivery on\l"
	.string "its way, if you're interested. I'm not.\l"
	.string "Not until the lifts are working.$"

PakStory_Text_SorenDefeat::
# 384 "data/scripts/tycoon_pak.pory"
	.string "I told them I was better with a\n"
	.string "microscope.$"
