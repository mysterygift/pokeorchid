TanobyDelta_MapScripts::
# 4 "data/maps/TanobyDelta/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TanobyDelta_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TanobyDelta_MapScripts_MAP_SCRIPT_ON_LOAD:
# 5 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_TANOBY_DELTA_UNSEALED, TanobyDelta_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

TanobyDelta_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 6 "data/maps/TanobyDelta/scripts.pory"
	call TanobyDelta_EventScript_SetSlabs
	return


TanobyDelta_EventScript_SetSlabs::
# 12 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 9, 17, 0x20C, TRUE
# 13 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 35, 16, 0x20C, TRUE
# 14 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 10, 29, 0x20C, TRUE
# 15 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 34, 29, 0x20C, TRUE
# 16 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 23, 22, 0x20C, TRUE
	return


TanobyDelta_EventScript_Sealed::
# 21 "data/maps/TanobyDelta/scripts.pory"
	lockall
# 22 "data/maps/TanobyDelta/scripts.pory"
	goto_if_set FLAG_TANOBY_DELTA_UNSEALED, TanobyDelta_EventScript_Sealed_2
# 26 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_RECEIVED_ALPH_KEY, TanobyDelta_EventScript_Sealed_5
# 31 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Sealed_Text_1
# 32 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Sealed_Text_2, MSGBOX_YESNO
# 33 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TanobyDelta_EventScript_Sealed_8
# 37 "data/maps/TanobyDelta/scripts.pory"
	closemessage
# 38 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 39 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 40 "data/maps/TanobyDelta/scripts.pory"
	setflag FLAG_TANOBY_DELTA_UNSEALED
# 41 "data/maps/TanobyDelta/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 42 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 9, 17, 0x20A, FALSE
# 43 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 35, 16, 0x20A, FALSE
# 44 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 10, 29, 0x20A, FALSE
# 45 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 34, 29, 0x20A, FALSE
# 46 "data/maps/TanobyDelta/scripts.pory"
	setmetatile 23, 22, 0x20A, FALSE
# 47 "data/maps/TanobyDelta/scripts.pory"
	special DrawWholeMapView
# 48 "data/maps/TanobyDelta/scripts.pory"
	playse SE_M_EARTHQUAKE
# 49 "data/maps/TanobyDelta/scripts.pory"
	setvar VAR_0x8004, 1
# 50 "data/maps/TanobyDelta/scripts.pory"
	setvar VAR_0x8005, 1
# 51 "data/maps/TanobyDelta/scripts.pory"
	setvar VAR_0x8006, 8
# 52 "data/maps/TanobyDelta/scripts.pory"
	setvar VAR_0x8007, 3
# 53 "data/maps/TanobyDelta/scripts.pory"
	special ShakeCamera
# 54 "data/maps/TanobyDelta/scripts.pory"
	waitstate
# 55 "data/maps/TanobyDelta/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 56 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Sealed_Text_3
# 57 "data/maps/TanobyDelta/scripts.pory"
	releaseall
	return

TanobyDelta_EventScript_Sealed_2:
# 23 "data/maps/TanobyDelta/scripts.pory"
	releaseall
	end

TanobyDelta_EventScript_Sealed_5:
# 27 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Sealed_Text_0
# 28 "data/maps/TanobyDelta/scripts.pory"
	releaseall
	end

TanobyDelta_EventScript_Sealed_8:
# 34 "data/maps/TanobyDelta/scripts.pory"
	releaseall
	end


TanobyDelta_EventScript_Sign1::
# 62 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


TanobyDelta_EventScript_Npc1::
# 66 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


TanobyDelta_EventScript_Oriel::
# 71 "data/maps/TanobyDelta/scripts.pory"
	lock
# 72 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 73 "data/maps/TanobyDelta/scripts.pory"
	special Tanoby_CountLetters
# 74 "data/maps/TanobyDelta/scripts.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 75 "data/maps/TanobyDelta/scripts.pory"
	goto_if_set FLAG_UNOWN_REPORT_28, TanobyDelta_EventScript_Oriel_2
# 80 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_UNOWN_REPORT_10, TanobyDelta_EventScript_Oriel_5
TanobyDelta_EventScript_Oriel_4:
# 87 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq TanobyDelta_EventScript_Oriel_8
# 91 "data/maps/TanobyDelta/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_TEMP_1
# 92 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_3
# 93 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_TEMP_1, 10
	goto_if_ge TanobyDelta_EventScript_Oriel_15
TanobyDelta_EventScript_Oriel_13:
# 101 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_TEMP_1, 20
	goto_if_ge TanobyDelta_EventScript_Oriel_20
TanobyDelta_EventScript_Oriel_18:
# 109 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_TEMP_1, 28
	goto_if_ge TanobyDelta_EventScript_Oriel_27
# 119 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_7
# 120 "data/maps/TanobyDelta/scripts.pory"
	release
	return

TanobyDelta_EventScript_Oriel_2:
# 76 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_0
# 77 "data/maps/TanobyDelta/scripts.pory"
	release
	end

TanobyDelta_EventScript_Oriel_5:
# 81 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_TANOBY_DELTA_UNSEALED, TanobyDelta_EventScript_Oriel_10
# 84 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_2
	goto TanobyDelta_EventScript_Oriel_4

TanobyDelta_EventScript_Oriel_8:
# 88 "data/maps/TanobyDelta/scripts.pory"
	release
	end

TanobyDelta_EventScript_Oriel_10:
# 82 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_1
	goto TanobyDelta_EventScript_Oriel_4

TanobyDelta_EventScript_Oriel_14:
# 94 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_4
# 95 "data/maps/TanobyDelta/scripts.pory"
	giveitem ITEM_PP_UP, 3
# 96 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_EventScript_Oriel_24
TanobyDelta_EventScript_Oriel_23:
# 99 "data/maps/TanobyDelta/scripts.pory"
	setflag FLAG_UNOWN_REPORT_10
	goto TanobyDelta_EventScript_Oriel_13

TanobyDelta_EventScript_Oriel_15:
# 93 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_UNOWN_REPORT_10, TanobyDelta_EventScript_Oriel_14
	goto TanobyDelta_EventScript_Oriel_13

TanobyDelta_EventScript_Oriel_19:
# 102 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_5
# 103 "data/maps/TanobyDelta/scripts.pory"
	giveitem ITEM_BOTTLE_CAP, 3
# 104 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_EventScript_Oriel_30
TanobyDelta_EventScript_Oriel_29:
# 107 "data/maps/TanobyDelta/scripts.pory"
	setflag FLAG_UNOWN_REPORT_20
	goto TanobyDelta_EventScript_Oriel_18

TanobyDelta_EventScript_Oriel_20:
# 101 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_UNOWN_REPORT_20, TanobyDelta_EventScript_Oriel_19
	goto TanobyDelta_EventScript_Oriel_18

TanobyDelta_EventScript_Oriel_24:
# 97 "data/maps/TanobyDelta/scripts.pory"
	goto TanobyDelta_EventScript_OrielNoRoom
	goto TanobyDelta_EventScript_Oriel_23

TanobyDelta_EventScript_Oriel_27:
# 110 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_6
# 111 "data/maps/TanobyDelta/scripts.pory"
	giveitem ITEM_ABILITY_PATCH
# 112 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_EventScript_Oriel_33
TanobyDelta_EventScript_Oriel_32:
# 115 "data/maps/TanobyDelta/scripts.pory"
	setflag FLAG_UNOWN_REPORT_28
# 116 "data/maps/TanobyDelta/scripts.pory"
	release
	end

TanobyDelta_EventScript_Oriel_30:
# 105 "data/maps/TanobyDelta/scripts.pory"
	goto TanobyDelta_EventScript_OrielNoRoom
	goto TanobyDelta_EventScript_Oriel_29

TanobyDelta_EventScript_Oriel_33:
# 113 "data/maps/TanobyDelta/scripts.pory"
	goto TanobyDelta_EventScript_OrielNoRoom
	goto TanobyDelta_EventScript_Oriel_32


TanobyDelta_EventScript_OrielNoRoom::
# 124 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_OrielNoRoom_Text_0
# 125 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownA::
# 129 "data/maps/TanobyDelta/scripts.pory"
	lock
# 130 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 131 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 132 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownA_Text_0
# 133 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 134 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownC::
# 138 "data/maps/TanobyDelta/scripts.pory"
	lock
# 139 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 140 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 141 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownC_Text_0
# 142 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 143 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownD::
# 147 "data/maps/TanobyDelta/scripts.pory"
	lock
# 148 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 149 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 150 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownD_Text_0
# 151 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 152 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownE::
# 156 "data/maps/TanobyDelta/scripts.pory"
	lock
# 157 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 158 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 159 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownE_Text_0
# 160 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 161 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownG::
# 165 "data/maps/TanobyDelta/scripts.pory"
	lock
# 166 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 167 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 168 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownG_Text_0
# 169 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 170 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownH::
# 174 "data/maps/TanobyDelta/scripts.pory"
	lock
# 175 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 176 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 177 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownH_Text_0
# 178 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 179 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownI::
# 183 "data/maps/TanobyDelta/scripts.pory"
	lock
# 184 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 185 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 186 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownI_Text_0
# 187 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 188 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownM::
# 192 "data/maps/TanobyDelta/scripts.pory"
	lock
# 193 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 194 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 195 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownM_Text_0
# 196 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 197 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownN::
# 201 "data/maps/TanobyDelta/scripts.pory"
	lock
# 202 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 203 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 204 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownN_Text_0
# 205 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 206 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownO::
# 210 "data/maps/TanobyDelta/scripts.pory"
	lock
# 211 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 212 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 213 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownO_Text_0
# 214 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 215 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownP::
# 219 "data/maps/TanobyDelta/scripts.pory"
	lock
# 220 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 221 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 222 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownP_Text_0
# 223 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 224 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownR::
# 228 "data/maps/TanobyDelta/scripts.pory"
	lock
# 229 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 230 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 231 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownR_Text_0
# 232 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 233 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownS::
# 237 "data/maps/TanobyDelta/scripts.pory"
	lock
# 238 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 239 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 240 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownS_Text_0
# 241 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 242 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownT::
# 246 "data/maps/TanobyDelta/scripts.pory"
	lock
# 247 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 248 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 249 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownT_Text_0
# 250 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 251 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownV::
# 255 "data/maps/TanobyDelta/scripts.pory"
	lock
# 256 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 257 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 258 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownV_Text_0
# 259 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 260 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_Sealed_Text_0:
# 27 "data/maps/TanobyDelta/scripts.pory"
	.string "A slab of carved stone stands in the\n"
	.string "doorway. In the middle of it there's a\l"
	.string "hollow, shaped like a key.$"

TanobyDelta_EventScript_Sealed_Text_1:
# 31 "data/maps/TanobyDelta/scripts.pory"
	.string "A slab of carved stone stands in the\n"
	.string "doorway. In the middle of it there's a\l"
	.string "hollow, shaped like a key.\p"
	.string "The Alph Key is warm in your Bag.$"

TanobyDelta_EventScript_Sealed_Text_2:
# 32 "data/maps/TanobyDelta/scripts.pory"
	.string "Put the Alph Key in the hollow?$"

TanobyDelta_EventScript_Sealed_Text_3:
# 56 "data/maps/TanobyDelta/scripts.pory"
	.string "The slab sank into the sand, and across\n"
	.string "the water, all four of the others went\l"
	.string "down with it.\p"
	.string "The Alph Key is still warm. It came back\n"
	.string "out of the hollow on its own.$"

TanobyDelta_EventScript_Sign1_Text_0:
# 62 "data/maps/TanobyDelta/scripts.pory"
	.string "Tanoby Delta\n"
	.string "A river delta with a mysterious ruin at\l"
	.string "its centre.$"

TanobyDelta_EventScript_Npc1_Text_0:
# 66 "data/maps/TanobyDelta/scripts.pory"
	.string "Nobody knows who built the ruins out\n"
	.string "there, Outsider. Some say people came\l"
	.string "from across the sea, long before Tiksi\l"
	.string "had towns.\p"
	.string "The doors only ever had words for locks.\n"
	.string "It kept the fools out, and I suppose it\l"
	.string "kept us out too.$"

TanobyDelta_EventScript_Oriel_Text_0:
# 76 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Twenty-eight knots. I've hung it\n"
	.string "over the bed.\p"
	.string "My mother would have liked you,\n"
	.string "Outsider, and she didn't like anybody.$"

TanobyDelta_EventScript_Oriel_Text_1:
# 82 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: The ones in the ruins, Outsider.\n"
	.string "Unown. No two kinds have the same\l"
	.string "shape.\p"
	.string "My mother tied a knot in this string for\n"
	.string "each one she'd seen. She got to\l"
	.string "twenty-one, before the doors were\l"
	.string "shut.\p"
	.string "They've been shut ever since. Stone in\n"
	.string "every doorway, and a hole in each like\l"
	.string "somebody lost the key.$"

TanobyDelta_EventScript_Oriel_Text_2:
# 84 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: The ones in the ruins, Outsider.\n"
	.string "Unown. No two kinds have the same\l"
	.string "shape.\p"
	.string "My mother tied a knot in this string for\n"
	.string "each one she'd seen. She got to\l"
	.string "twenty-one. I've got her string, and\l"
	.string "I've got bad knees.\p"
	.string "Catch them for me and I'll tie the rest.\n"
	.string "They live behind the doors, and the\l"
	.string "doors want a word. Look at who's\l"
	.string "standing in front of them.$"

TanobyDelta_EventScript_Oriel_Text_3:
# 92 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Let me look. That's\n"
	.string "{STR_VAR_1} of the shapes, out of\l"
	.string "twenty-eight.$"

TanobyDelta_EventScript_Oriel_Text_4:
# 94 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Ten knots! That's a proper start.\n"
	.string "Here.$"

TanobyDelta_EventScript_Oriel_Text_5:
# 102 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Twenty. One more and you've\n"
	.string "caught up with my mother. She left this\l"
	.string "for whoever did.$"

TanobyDelta_EventScript_Oriel_Text_6:
# 110 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: …That's all of them.\p"
	.string "That's all of them! Give me a moment,\n"
	.string "Outsider. It's the wind.\p"
	.string "This was in the sand by the middle\n"
	.string "island, the year I was born. Nobody's\l"
	.string "ever had a use for it. You will.$"

TanobyDelta_EventScript_Oriel_Text_7:
# 119 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: There are more in there. The ones\n"
	.string "with the odd shapes keep to the middle\l"
	.string "island, and it won't open until the other\l"
	.string "four have been answered.$"

TanobyDelta_EventScript_OrielNoRoom_Text_0:
# 124 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Your bag's full. I'll hold on to it.\n"
	.string "I'm not going anywhere.$"

TanobyDelta_EventScript_UnownA_Text_0:
# 132 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter A.$"

TanobyDelta_EventScript_UnownC_Text_0:
# 141 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter C.$"

TanobyDelta_EventScript_UnownD_Text_0:
# 150 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter D.$"

TanobyDelta_EventScript_UnownE_Text_0:
# 159 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter E.$"

TanobyDelta_EventScript_UnownG_Text_0:
# 168 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter G.$"

TanobyDelta_EventScript_UnownH_Text_0:
# 177 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter H.$"

TanobyDelta_EventScript_UnownI_Text_0:
# 186 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter I.$"

TanobyDelta_EventScript_UnownM_Text_0:
# 195 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter M.$"

TanobyDelta_EventScript_UnownN_Text_0:
# 204 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter N.$"

TanobyDelta_EventScript_UnownO_Text_0:
# 213 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter O.$"

TanobyDelta_EventScript_UnownP_Text_0:
# 222 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter P.$"

TanobyDelta_EventScript_UnownR_Text_0:
# 231 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter R.$"

TanobyDelta_EventScript_UnownS_Text_0:
# 240 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter S.$"

TanobyDelta_EventScript_UnownT_Text_0:
# 249 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter T.$"

TanobyDelta_EventScript_UnownV_Text_0:
# 258 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter V.$"
