RimbaWood_MapScripts::
# 3 "data/maps/RimbaWood/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_HIDE_RIMBA_WOOD_SECOND_PAIR, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 6 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_HIDE_RIMBA_WOOD_FIRST_PAIR, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
# 8 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_RIMBA_WOOD_MET_MELATI, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 13 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_TEMP_2
# 14 "data/maps/RimbaWood/scripts.pory"
	goto_if_unset FLAG_TIKSI_SHELLY_FERRUM, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_8
# 14 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_TIKSI_SHELLY_RIMBA, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_8
# 14 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_8
	return

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/RimbaWood/scripts.pory"
	setobjectxyperm LOCALID_RIMBA_MELATI, 35, 10
	goto RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 7 "data/maps/RimbaWood/scripts.pory"
	setobjectxyperm LOCALID_RIMBA_MELATI, 34, 16
	goto RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 9 "data/maps/RimbaWood/scripts.pory"
	setobjectxyperm LOCALID_RIMBA_MELATI, 20, 31
	goto RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

RimbaWood_MapScripts_MAP_SCRIPT_ON_TRANSITION_8:
# 15 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_TEMP_1
	return


RimbaWood_EventScript_Melati::
# 21 "data/maps/RimbaWood/scripts.pory"
	lock
# 22 "data/maps/RimbaWood/scripts.pory"
	faceplayer
# 23 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_HIDE_RIMBA_WOOD_SECOND_PAIR, RimbaWood_EventScript_Melati_2
# 29 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_HIDE_RIMBA_WOOD_FIRST_PAIR, RimbaWood_EventScript_Melati_5
# 36 "data/maps/RimbaWood/scripts.pory"
	goto_if_set FLAG_RIMBA_WOOD_MET_MELATI, RimbaWood_EventScript_Melati_8
# 43 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_5
# 44 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_Heal
# 45 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_6
# 46 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 47 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_RIMBA_WOOD_MET_MELATI
# 48 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8004, 20
# 49 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8005, 31
# 50 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_MelatiGoesOn
# 51 "data/maps/RimbaWood/scripts.pory"
	release
	return

RimbaWood_EventScript_Melati_2:
# 24 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_0
# 25 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_Heal
# 26 "data/maps/RimbaWood/scripts.pory"
	release
	end

RimbaWood_EventScript_Melati_5:
# 30 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_1
# 31 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_Heal
# 32 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_2
# 33 "data/maps/RimbaWood/scripts.pory"
	release
	end

RimbaWood_EventScript_Melati_8:
# 37 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_3
# 38 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_Heal
# 39 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Melati_Text_4
# 40 "data/maps/RimbaWood/scripts.pory"
	release
	end


RimbaWood_EventScript_Heal::
# 55 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 56 "data/maps/RimbaWood/scripts.pory"
	call Common_EventScript_OutOfCenterPartyHeal
	return


RimbaWood_EventScript_MelatiGoesOn::
# 62 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 63 "data/maps/RimbaWood/scripts.pory"
	setobjectxyperm LOCALID_RIMBA_MELATI, VAR_0x8004, VAR_0x8005
# 64 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_MELATI
# 65 "data/maps/RimbaWood/scripts.pory"
	playse SE_M_POISON_POWDER
# 66 "data/maps/RimbaWood/scripts.pory"
	delay 30
# 67 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
	return


# 71 "data/maps/RimbaWood/scripts.pory"

# 72 "data/maps/RimbaWood/scripts.pory"
@ Both pairs stand across a gap. Melati fights them beside the player.
# 73 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_FirstPair::
# 74 "data/maps/RimbaWood/scripts.pory"
	lockall
# 75 "data/maps/RimbaWood/scripts.pory"
	faceplayer
# 76 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_FirstPairIntro, MSGBOX_YESNO
# 77 "data/maps/RimbaWood/scripts.pory"
	goto_if_eq VAR_RESULT, NO, RimbaWood_EventScript_PairNotYet
# 78 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_ChooseThree
# 79 "data/maps/RimbaWood/scripts.pory"
	goto_if_eq VAR_RESULT, 0, RimbaWood_EventScript_PairNotYet
# 80 "data/maps/RimbaWood/scripts.pory"
	multi_2_vs_2 TRAINER_SUNNIVA, RimbaWood_Text_SunnivaDefeat, TRAINER_EBBE, RimbaWood_Text_EbbeDefeat, PARTNER_MELATI
# 81 "data/maps/RimbaWood/scripts.pory"
	switch VAR_RESULT
# 82 "data/maps/RimbaWood/scripts.pory"
	case 1, RimbaWood_EventScript_FirstPairBeaten
# 83 "data/maps/RimbaWood/scripts.pory"
	goto RimbaWood_EventScript_PairLost
# 84 "data/maps/RimbaWood/scripts.pory"

# 85 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_SecondPair::
# 86 "data/maps/RimbaWood/scripts.pory"
	lockall
# 87 "data/maps/RimbaWood/scripts.pory"
	faceplayer
# 88 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_SecondPairIntro, MSGBOX_YESNO
# 89 "data/maps/RimbaWood/scripts.pory"
	goto_if_eq VAR_RESULT, NO, RimbaWood_EventScript_PairNotYet
# 90 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_ChooseThree
# 91 "data/maps/RimbaWood/scripts.pory"
	goto_if_eq VAR_RESULT, 0, RimbaWood_EventScript_PairNotYet
# 92 "data/maps/RimbaWood/scripts.pory"
	multi_2_vs_2 TRAINER_ELKA, RimbaWood_Text_ElkaDefeat, TRAINER_JOREN, RimbaWood_Text_JorenDefeat, PARTNER_MELATI
# 93 "data/maps/RimbaWood/scripts.pory"
	switch VAR_RESULT
# 94 "data/maps/RimbaWood/scripts.pory"
	case 1, RimbaWood_EventScript_SecondPairBeaten
# 95 "data/maps/RimbaWood/scripts.pory"
	goto RimbaWood_EventScript_PairLost
# 96 "data/maps/RimbaWood/scripts.pory"

# 97 "data/maps/RimbaWood/scripts.pory"
@ VAR_RESULT is 0 if the player backs out
# 98 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_ChooseThree::
# 99 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_MelatiJoins, MSGBOX_DEFAULT
# 100 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 101 "data/maps/RimbaWood/scripts.pory"
	special SavePlayerParty
# 102 "data/maps/RimbaWood/scripts.pory"
	fadescreen FADE_TO_BLACK
# 103 "data/maps/RimbaWood/scripts.pory"
	special ChooseHalfPartyForBattle
# 104 "data/maps/RimbaWood/scripts.pory"
	goto_if_ne VAR_RESULT, 0, RimbaWood_EventScript_Chosen
# 105 "data/maps/RimbaWood/scripts.pory"
	special LoadPlayerParty
# 106 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_Chosen::
# 107 "data/maps/RimbaWood/scripts.pory"
	return
# 108 "data/maps/RimbaWood/scripts.pory"

# 109 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_PairNotYet::
# 110 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_PairNotYet, MSGBOX_DEFAULT
# 111 "data/maps/RimbaWood/scripts.pory"
	releaseall
# 112 "data/maps/RimbaWood/scripts.pory"
	end
# 113 "data/maps/RimbaWood/scripts.pory"

# 114 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_PairLost::
# 115 "data/maps/RimbaWood/scripts.pory"
	fadescreen FADE_TO_BLACK
# 116 "data/maps/RimbaWood/scripts.pory"
	special SetCB2WhiteOut
# 117 "data/maps/RimbaWood/scripts.pory"
	waitstate
# 118 "data/maps/RimbaWood/scripts.pory"
	end

RimbaWood_EventScript_FirstPairBeaten::
# 122 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_FirstPairBeaten_Text_0
# 123 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 124 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_HIDE_RIMBA_WOOD_FIRST_PAIR
# 125 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 126 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_SUNNIVA
# 127 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_EBBE
# 128 "data/maps/RimbaWood/scripts.pory"
	special HealPlayerParty
# 129 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 130 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_FirstPairBeaten_Text_1
# 131 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 132 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8004, 34
# 133 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8005, 16
# 134 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_MelatiGoesOn
# 135 "data/maps/RimbaWood/scripts.pory"
	releaseall
	return


RimbaWood_EventScript_SecondPairBeaten::
# 139 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_SecondPairBeaten_Text_0
# 140 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 141 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_HIDE_RIMBA_WOOD_SECOND_PAIR
# 142 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 143 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_ELKA
# 144 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_JOREN
# 145 "data/maps/RimbaWood/scripts.pory"
	special HealPlayerParty
# 146 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 147 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_SecondPairBeaten_Text_1
# 148 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 149 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8004, 35
# 150 "data/maps/RimbaWood/scripts.pory"
	setvar VAR_0x8005, 10
# 151 "data/maps/RimbaWood/scripts.pory"
	call RimbaWood_EventScript_MelatiGoesOn
# 152 "data/maps/RimbaWood/scripts.pory"
	releaseall
	return


RimbaWood_EventScript_MossRock::
# 188 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_MossRock_Text_0, MSGBOX_SIGN
	return


RimbaWood_EventScript_Thora::
# 192 "data/maps/RimbaWood/scripts.pory"
	trainerbattle_double TRAINER_THORA, RimbaWood_Text_ThoraIntro, RimbaWood_Text_ThoraDefeat, RimbaWood_Text_ThoraNeedTwo
# 193 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_Text_ThoraPost, MSGBOX_AUTOCLOSE
	return


RimbaWood_EventScript_Crate::
# 214 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Crate_Text_0, MSGBOX_SIGN
	return


RimbaWood_EventScript_Shelly::
# 218 "data/maps/RimbaWood/scripts.pory"
	lockall
# 219 "data/maps/RimbaWood/scripts.pory"
	applymovement LOCALID_RIMBA_SHELLY, RimbaWood_EventScript_Shelly_Movement_0
# 220 "data/maps/RimbaWood/scripts.pory"
	waitmovement 0
# 221 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_0
# 222 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_1
# 223 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 224 "data/maps/RimbaWood/scripts.pory"
	playse SE_PIN
# 225 "data/maps/RimbaWood/scripts.pory"
	clearflag FLAG_TEMP_2
# 226 "data/maps/RimbaWood/scripts.pory"
	addobject LOCALID_RIMBA_LOYAL_GRUNT
# 227 "data/maps/RimbaWood/scripts.pory"
	applymovement LOCALID_RIMBA_LOYAL_GRUNT, RimbaWood_EventScript_Shelly_Movement_1
# 228 "data/maps/RimbaWood/scripts.pory"
	waitmovement 0
# 229 "data/maps/RimbaWood/scripts.pory"
	applymovement LOCALID_RIMBA_SHELLY, RimbaWood_EventScript_Shelly_Movement_2
# 230 "data/maps/RimbaWood/scripts.pory"
	applymovement LOCALID_RIMBA_LEFT_GRUNT_1, RimbaWood_EventScript_Shelly_Movement_2
# 231 "data/maps/RimbaWood/scripts.pory"
	applymovement LOCALID_RIMBA_LEFT_GRUNT_2, RimbaWood_EventScript_Shelly_Movement_2
# 232 "data/maps/RimbaWood/scripts.pory"
	applymovement LOCALID_PLAYER, RimbaWood_EventScript_Shelly_Movement_2
# 233 "data/maps/RimbaWood/scripts.pory"
	waitmovement 0
# 234 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_2
# 235 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_3
# 236 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_4
# 237 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 238 "data/maps/RimbaWood/scripts.pory"
	trainerbattle_no_intro TRAINER_TORRENT_RIMBA, RimbaWood_Text_LoyalGruntDefeat
# 239 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_5
# 240 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 241 "data/maps/RimbaWood/scripts.pory"
	applymovement LOCALID_RIMBA_LOYAL_GRUNT, RimbaWood_EventScript_Shelly_Movement_3
# 242 "data/maps/RimbaWood/scripts.pory"
	waitmovement 0
# 243 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_LOYAL_GRUNT
# 244 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_6
# 245 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 246 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 247 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_CRATE_1
# 248 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_CRATE_2
# 249 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_CRATE_3
# 250 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 251 "data/maps/RimbaWood/scripts.pory"
	playmoncry SPECIES_NUZLEAF, CRY_MODE_NORMAL
# 252 "data/maps/RimbaWood/scripts.pory"
	waitmoncry
# 253 "data/maps/RimbaWood/scripts.pory"
	playmoncry SPECIES_COMBEE, CRY_MODE_NORMAL
# 254 "data/maps/RimbaWood/scripts.pory"
	waitmoncry
# 255 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_7
# 256 "data/maps/RimbaWood/scripts.pory"
	applymovement LOCALID_RIMBA_SHELLY, RimbaWood_EventScript_Shelly_Movement_0
# 257 "data/maps/RimbaWood/scripts.pory"
	waitmovement 0
# 258 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_8
# 259 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 260 "data/maps/RimbaWood/scripts.pory"
	delay 20
# 261 "data/maps/RimbaWood/scripts.pory"
	msgbox RimbaWood_EventScript_Shelly_Text_9
# 262 "data/maps/RimbaWood/scripts.pory"
	closemessage
# 263 "data/maps/RimbaWood/scripts.pory"
	setflag FLAG_TIKSI_SHELLY_RIMBA
# 264 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 265 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_SHELLY
# 266 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_LEFT_GRUNT_1
# 267 "data/maps/RimbaWood/scripts.pory"
	removeobject LOCALID_RIMBA_LEFT_GRUNT_2
# 268 "data/maps/RimbaWood/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 269 "data/maps/RimbaWood/scripts.pory"
	releaseall
	return


# 219 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_Shelly_Movement_0:
# 219 "data/maps/RimbaWood/scripts.pory"
	face_down
	step_end

# 227 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_Shelly_Movement_1:
# 227 "data/maps/RimbaWood/scripts.pory"
	walk_right
# 227 "data/maps/RimbaWood/scripts.pory"
	walk_right
# 227 "data/maps/RimbaWood/scripts.pory"
	walk_right
	step_end

# 229 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_Shelly_Movement_2:
# 229 "data/maps/RimbaWood/scripts.pory"
	face_left
	step_end

# 241 "data/maps/RimbaWood/scripts.pory"
RimbaWood_EventScript_Shelly_Movement_3:
# 241 "data/maps/RimbaWood/scripts.pory"
	walk_fast_left
# 241 "data/maps/RimbaWood/scripts.pory"
	walk_fast_left
# 241 "data/maps/RimbaWood/scripts.pory"
	walk_fast_left
	step_end

RimbaWood_EventScript_Melati_Text_0:
# 24 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Listen. Water! It's the only\n"
	.string "spring for miles, Outsider.\p"
	.string "That rock with the moss on it is why\n"
	.string "people come. They say an Eevee that\l"
	.string "grows up beside it grows leaves.\p"
	.string "Sit down. Let me see to your Pokémon.$"

RimbaWood_EventScript_Melati_Text_1:
# 30 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: It's lighter this way. There are\n"
	.string "two more at the next gap, and they're\l"
	.string "good.\p"
	.string "Hold still, all of you.$"

RimbaWood_EventScript_Melati_Text_2:
# 32 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Speak to them when you're\n"
	.string "ready. I'm right behind you.$"

RimbaWood_EventScript_Melati_Text_3:
# 37 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: There you are, Outsider. These\n"
	.string "two stand in the gap and won't have\l"
	.string "anybody pass on their own. So we won't\l"
	.string "be on our own.$"

RimbaWood_EventScript_Melati_Text_4:
# 39 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Speak to them when you're\n"
	.string "ready.$"

RimbaWood_EventScript_Melati_Text_5:
# 43 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Stop there, Outsider. You were\n"
	.string "going to walk into Rimba Wood by\l"
	.string "yourself, weren't you?\p"
	.string "People do, and then I have to go and\n"
	.string "fetch them. I'm Melati. I grow herbs, and\l"
	.string "everything I grow comes out of this\l"
	.string "wood.\p"
	.string "They fight in twos in here. It's an old\n"
	.string "custom, from when it wasn't safe to do\l"
	.string "it any other way. So let's be two. I'll\l"
	.string "look after your Pokémon, and you look\l"
	.string "after the fighting.$"

RimbaWood_EventScript_Melati_Text_6:
# 45 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: The path doubles back on itself.\n"
	.string "I'll go on to the first gap and wait for\l"
	.string "you there.$"

RimbaWood_EventScript_FirstPairBeaten_Text_0:
# 122 "data/maps/RimbaWood/scripts.pory"
	.string "Sunniva: Two and two. The wood likes it\n"
	.string "when the numbers are even.\p"
	.string "Ebbe: Let them by. My bugs want their\n"
	.string "supper.$"

RimbaWood_EventScript_FirstPairBeaten_Text_1:
# 130 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: That was lovely, Outsider. I've\n"
	.string "seen to your Pokémon. There's one more\l"
	.string "gap before the spring, so I'll go on and\l"
	.string "wait there.$"

RimbaWood_EventScript_SecondPairBeaten_Text_0:
# 139 "data/maps/RimbaWood/scripts.pory"
	.string "Elka: Good. We're only here to see that\n"
	.string "nobody drinks it dry.\p"
	.string "Joren: Take a mouthful, Outsider. Take\n"
	.string "two. We're going home.$"

RimbaWood_EventScript_SecondPairBeaten_Text_1:
# 147 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: Come and see the spring. Come\n"
	.string "on!$"

RimbaWood_EventScript_MossRock_Text_0:
# 188 "data/maps/RimbaWood/scripts.pory"
	.string "The rock is thick with cool, damp moss.\n"
	.string "It smells of rain.$"

RimbaWood_EventScript_Crate_Text_0:
# 214 "data/maps/RimbaWood/scripts.pory"
	.string "A wooden crate with air holes in the lid.\n"
	.string "Something inside shifts about when you\l"
	.string "come near.$"

RimbaWood_EventScript_Shelly_Text_0:
# 221 "data/maps/RimbaWood/scripts.pory"
	.string "Shelly: Oh. It's you, {PLAYER}. Don't\n"
	.string "just stand there.\p"
	.string "These are Torrent's. Pokémon caught all\n"
	.string "over Tiksi, shut in crates and left in\l"
	.string "the wood until the boats come.\l"
	.string "Sometimes the boats are a week late.\p"
	.string "We're not carrying them any more. We're\n"
	.string "letting them go.$"

RimbaWood_EventScript_Shelly_Text_1:
# 222 "data/maps/RimbaWood/scripts.pory"
	.string "Grunt: We walked out on him last night,\n"
	.string "{PLAYER}. Four of us. Shelly came with\l"
	.string "us.\p"
	.string "Or we came with her. I'm still not sure\n"
	.string "which.$"

RimbaWood_EventScript_Shelly_Text_2:
# 234 "data/maps/RimbaWood/scripts.pory"
	.string "Grunt: Shelly! There you are.\p"
	.string "The boss knows you've gone. He says\n"
	.string "bring you back, and bring the crates.\l"
	.string "Every one of them.$"

RimbaWood_EventScript_Shelly_Text_3:
# 235 "data/maps/RimbaWood/scripts.pory"
	.string "Shelly: Then he can come down off his\n"
	.string "mountain and fetch them himself.$"

RimbaWood_EventScript_Shelly_Text_4:
# 236 "data/maps/RimbaWood/scripts.pory"
	.string "Grunt: And who's this? {PLAYER}? From\n"
	.string "Tosa?\p"
	.string "Get out of the way. This is Torrent\n"
	.string "business!$"

RimbaWood_EventScript_Shelly_Text_5:
# 239 "data/maps/RimbaWood/scripts.pory"
	.string "Grunt: He'll hear about this. All of it.\n"
	.string "Every name.$"

RimbaWood_EventScript_Shelly_Text_6:
# 244 "data/maps/RimbaWood/scripts.pory"
	.string "Shelly: Let him tell. Come on, lids off.\n"
	.string "All of them.$"

RimbaWood_EventScript_Shelly_Text_7:
# 255 "data/maps/RimbaWood/scripts.pory"
	.string "The Pokémon scrambled out of the\n"
	.string "crates and away into the trees.$"

RimbaWood_EventScript_Shelly_Text_8:
# 258 "data/maps/RimbaWood/scripts.pory"
	.string "Shelly: There. Go on. Go home.\p"
	.string "…\p"
	.string "This isn't what he wanted.$"

RimbaWood_EventScript_Shelly_Text_9:
# 261 "data/maps/RimbaWood/scripts.pory"
	.string "Shelly: Thanks, {PLAYER}. Now go away.\n"
	.string "I'd hate for anyone to see me being nice\l"
	.string "to you.$"

RimbaWood_Text_FirstPairIntro::
# 155 "data/maps/RimbaWood/scripts.pory"
	.string "Sunniva: It's dark past here, Outsider.\n"
	.string "We keep it that way.\p"
	.string "Ebbe: You'll need two to get by two. Will\n"
	.string "you fight us?$"

RimbaWood_Text_SecondPairIntro::
# 159 "data/maps/RimbaWood/scripts.pory"
	.string "Elka: The spring's behind us. It's the\n"
	.string "only clean water between Ube and\l"
	.string "Tanglyn.\p"
	.string "Joren: So we're careful who we let near\n"
	.string "it. Will you fight us, Outsider?$"

RimbaWood_Text_MelatiJoins::
# 163 "data/maps/RimbaWood/scripts.pory"
	.string "Melati: I'm here, Outsider. Choose\n"
	.string "three, and I'll bring three.$"

RimbaWood_Text_PairNotYet::
# 167 "data/maps/RimbaWood/scripts.pory"
	.string "Then go back the way you came. Mind the\n"
	.string "thorns.$"

RimbaWood_Text_SunnivaDefeat::
# 171 "data/maps/RimbaWood/scripts.pory"
	.string "Back into the dark with us…$"

RimbaWood_Text_EbbeDefeat::
# 175 "data/maps/RimbaWood/scripts.pory"
	.string "My poor wings!$"

RimbaWood_Text_ElkaDefeat::
# 179 "data/maps/RimbaWood/scripts.pory"
	.string "The spring's yours.$"

RimbaWood_Text_JorenDefeat::
# 183 "data/maps/RimbaWood/scripts.pory"
	.string "Fair. Two against two.$"

RimbaWood_Text_ThoraIntro::
# 196 "data/maps/RimbaWood/scripts.pory"
	.string "Two at a time in this wood, Outsider.\n"
	.string "That's the custom. I've nobody with me,\l"
	.string "so I'll be both.$"

RimbaWood_Text_ThoraDefeat::
# 200 "data/maps/RimbaWood/scripts.pory"
	.string "Both of me lose, then.$"

RimbaWood_Text_ThoraPost::
# 204 "data/maps/RimbaWood/scripts.pory"
	.string "The wood was here before the desert. It\n"
	.string "grew thorns because it meant to stay.$"

RimbaWood_Text_ThoraNeedTwo::
# 208 "data/maps/RimbaWood/scripts.pory"
	.string "Come back with two that can stand,\n"
	.string "Outsider. Fair is fair.$"

RimbaWood_Text_LoyalGruntDefeat::
# 272 "data/maps/RimbaWood/scripts.pory"
	.string "You'd let them go? Every one of those is\n"
	.string "money!$"
