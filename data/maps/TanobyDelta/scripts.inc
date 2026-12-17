TanobyDelta_MapScripts::
	.byte 0


TanobyDelta_EventScript_Sign1::
# 5 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


TanobyDelta_EventScript_Npc1::
# 9 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


TanobyDelta_EventScript_Oriel::
# 14 "data/maps/TanobyDelta/scripts.pory"
	lock
# 15 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 16 "data/maps/TanobyDelta/scripts.pory"
	special Tanoby_CountLetters
# 17 "data/maps/TanobyDelta/scripts.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 18 "data/maps/TanobyDelta/scripts.pory"
	goto_if_set FLAG_UNOWN_REPORT_28, TanobyDelta_EventScript_Oriel_2
# 23 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_UNOWN_REPORT_10, TanobyDelta_EventScript_Oriel_5
TanobyDelta_EventScript_Oriel_4:
# 26 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq TanobyDelta_EventScript_Oriel_8
# 30 "data/maps/TanobyDelta/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_TEMP_1
# 31 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_2
# 32 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_TEMP_1, 10
	goto_if_ge TanobyDelta_EventScript_Oriel_12
TanobyDelta_EventScript_Oriel_10:
# 40 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_TEMP_1, 20
	goto_if_ge TanobyDelta_EventScript_Oriel_17
TanobyDelta_EventScript_Oriel_15:
# 48 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_TEMP_1, 28
	goto_if_ge TanobyDelta_EventScript_Oriel_24
# 58 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_6
# 59 "data/maps/TanobyDelta/scripts.pory"
	release
	return

TanobyDelta_EventScript_Oriel_2:
# 19 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_0
# 20 "data/maps/TanobyDelta/scripts.pory"
	release
	end

TanobyDelta_EventScript_Oriel_5:
# 24 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_1
	goto TanobyDelta_EventScript_Oriel_4

TanobyDelta_EventScript_Oriel_8:
# 27 "data/maps/TanobyDelta/scripts.pory"
	release
	end

TanobyDelta_EventScript_Oriel_11:
# 33 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_3
# 34 "data/maps/TanobyDelta/scripts.pory"
	giveitem ITEM_PP_UP, 3
# 35 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_EventScript_Oriel_21
TanobyDelta_EventScript_Oriel_20:
# 38 "data/maps/TanobyDelta/scripts.pory"
	setflag FLAG_UNOWN_REPORT_10
	goto TanobyDelta_EventScript_Oriel_10

TanobyDelta_EventScript_Oriel_12:
# 32 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_UNOWN_REPORT_10, TanobyDelta_EventScript_Oriel_11
	goto TanobyDelta_EventScript_Oriel_10

TanobyDelta_EventScript_Oriel_16:
# 41 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_4
# 42 "data/maps/TanobyDelta/scripts.pory"
	giveitem ITEM_GOLD_BOTTLE_CAP
# 43 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_EventScript_Oriel_27
TanobyDelta_EventScript_Oriel_26:
# 46 "data/maps/TanobyDelta/scripts.pory"
	setflag FLAG_UNOWN_REPORT_20
	goto TanobyDelta_EventScript_Oriel_15

TanobyDelta_EventScript_Oriel_17:
# 40 "data/maps/TanobyDelta/scripts.pory"
	goto_if_unset FLAG_UNOWN_REPORT_20, TanobyDelta_EventScript_Oriel_16
	goto TanobyDelta_EventScript_Oriel_15

TanobyDelta_EventScript_Oriel_21:
# 36 "data/maps/TanobyDelta/scripts.pory"
	goto TanobyDelta_EventScript_OrielNoRoom
	goto TanobyDelta_EventScript_Oriel_20

TanobyDelta_EventScript_Oriel_24:
# 49 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_Oriel_Text_5
# 50 "data/maps/TanobyDelta/scripts.pory"
	giveitem ITEM_ABILITY_PATCH
# 51 "data/maps/TanobyDelta/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_EventScript_Oriel_30
TanobyDelta_EventScript_Oriel_29:
# 54 "data/maps/TanobyDelta/scripts.pory"
	setflag FLAG_UNOWN_REPORT_28
# 55 "data/maps/TanobyDelta/scripts.pory"
	release
	end

TanobyDelta_EventScript_Oriel_27:
# 44 "data/maps/TanobyDelta/scripts.pory"
	goto TanobyDelta_EventScript_OrielNoRoom
	goto TanobyDelta_EventScript_Oriel_26

TanobyDelta_EventScript_Oriel_30:
# 52 "data/maps/TanobyDelta/scripts.pory"
	goto TanobyDelta_EventScript_OrielNoRoom
	goto TanobyDelta_EventScript_Oriel_29


TanobyDelta_EventScript_OrielNoRoom::
# 63 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_OrielNoRoom_Text_0
# 64 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownA::
# 68 "data/maps/TanobyDelta/scripts.pory"
	lock
# 69 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 70 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 71 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownA_Text_0
# 72 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 73 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownC::
# 77 "data/maps/TanobyDelta/scripts.pory"
	lock
# 78 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 79 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 80 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownC_Text_0
# 81 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 82 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownD::
# 86 "data/maps/TanobyDelta/scripts.pory"
	lock
# 87 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 88 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 89 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownD_Text_0
# 90 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 91 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownE::
# 95 "data/maps/TanobyDelta/scripts.pory"
	lock
# 96 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 97 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 98 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownE_Text_0
# 99 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 100 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownG::
# 104 "data/maps/TanobyDelta/scripts.pory"
	lock
# 105 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 106 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 107 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownG_Text_0
# 108 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 109 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownH::
# 113 "data/maps/TanobyDelta/scripts.pory"
	lock
# 114 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 115 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 116 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownH_Text_0
# 117 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 118 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownI::
# 122 "data/maps/TanobyDelta/scripts.pory"
	lock
# 123 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 124 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 125 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownI_Text_0
# 126 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 127 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownM::
# 131 "data/maps/TanobyDelta/scripts.pory"
	lock
# 132 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 133 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 134 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownM_Text_0
# 135 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 136 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownN::
# 140 "data/maps/TanobyDelta/scripts.pory"
	lock
# 141 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 142 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 143 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownN_Text_0
# 144 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 145 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownO::
# 149 "data/maps/TanobyDelta/scripts.pory"
	lock
# 150 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 151 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 152 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownO_Text_0
# 153 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 154 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownP::
# 158 "data/maps/TanobyDelta/scripts.pory"
	lock
# 159 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 160 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 161 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownP_Text_0
# 162 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 163 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownR::
# 167 "data/maps/TanobyDelta/scripts.pory"
	lock
# 168 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 169 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 170 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownR_Text_0
# 171 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 172 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownS::
# 176 "data/maps/TanobyDelta/scripts.pory"
	lock
# 177 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 178 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 179 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownS_Text_0
# 180 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 181 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownT::
# 185 "data/maps/TanobyDelta/scripts.pory"
	lock
# 186 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 187 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 188 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownT_Text_0
# 189 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 190 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_UnownV::
# 194 "data/maps/TanobyDelta/scripts.pory"
	lock
# 195 "data/maps/TanobyDelta/scripts.pory"
	faceplayer
# 196 "data/maps/TanobyDelta/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 197 "data/maps/TanobyDelta/scripts.pory"
	msgbox TanobyDelta_EventScript_UnownV_Text_0
# 198 "data/maps/TanobyDelta/scripts.pory"
	waitmoncry
# 199 "data/maps/TanobyDelta/scripts.pory"
	release
	return


TanobyDelta_EventScript_Sign1_Text_0:
# 5 "data/maps/TanobyDelta/scripts.pory"
	.string "Tanoby Delta\n"
	.string "A river delta with a mysterious ruin at\l"
	.string "its centre.$"

TanobyDelta_EventScript_Npc1_Text_0:
# 9 "data/maps/TanobyDelta/scripts.pory"
	.string "Nobody knows who built the ruins out\n"
	.string "there, Outsider. Some say people came\l"
	.string "from across the sea, long before Tiksi\l"
	.string "had towns.\p"
	.string "The doors only ever had words for locks.\n"
	.string "It kept the fools out, and I suppose it\l"
	.string "kept us out too.$"

TanobyDelta_EventScript_Oriel_Text_0:
# 19 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Twenty-eight knots. I've hung it\n"
	.string "over the bed.\p"
	.string "My mother would have liked you,\n"
	.string "Outsider, and she didn't like anybody.$"

TanobyDelta_EventScript_Oriel_Text_1:
# 24 "data/maps/TanobyDelta/scripts.pory"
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

TanobyDelta_EventScript_Oriel_Text_2:
# 31 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Let me look. That's\n"
	.string "{STR_VAR_1} of the shapes, out of\l"
	.string "twenty-eight.$"

TanobyDelta_EventScript_Oriel_Text_3:
# 33 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Ten knots! That's a proper start.\n"
	.string "Here.$"

TanobyDelta_EventScript_Oriel_Text_4:
# 41 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Twenty. One more and you've\n"
	.string "caught up with my mother. She left this\l"
	.string "for whoever did.$"

TanobyDelta_EventScript_Oriel_Text_5:
# 49 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: …That's all of them.\p"
	.string "That's all of them! Give me a moment,\n"
	.string "Outsider. It's the wind.\p"
	.string "This was in the sand by the middle\n"
	.string "island, the year I was born. Nobody's\l"
	.string "ever had a use for it. You will.$"

TanobyDelta_EventScript_Oriel_Text_6:
# 58 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: There are more in there. The ones\n"
	.string "with the odd shapes keep to the middle\l"
	.string "island, and it won't open until the other\l"
	.string "four have been answered.$"

TanobyDelta_EventScript_OrielNoRoom_Text_0:
# 63 "data/maps/TanobyDelta/scripts.pory"
	.string "Oriel: Your bag's full. I'll hold on to it.\n"
	.string "I'm not going anywhere.$"

TanobyDelta_EventScript_UnownA_Text_0:
# 71 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter A.$"

TanobyDelta_EventScript_UnownC_Text_0:
# 80 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter C.$"

TanobyDelta_EventScript_UnownD_Text_0:
# 89 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter D.$"

TanobyDelta_EventScript_UnownE_Text_0:
# 98 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter E.$"

TanobyDelta_EventScript_UnownG_Text_0:
# 107 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter G.$"

TanobyDelta_EventScript_UnownH_Text_0:
# 116 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter H.$"

TanobyDelta_EventScript_UnownI_Text_0:
# 125 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter I.$"

TanobyDelta_EventScript_UnownM_Text_0:
# 134 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter M.$"

TanobyDelta_EventScript_UnownN_Text_0:
# 143 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter N.$"

TanobyDelta_EventScript_UnownO_Text_0:
# 152 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter O.$"

TanobyDelta_EventScript_UnownP_Text_0:
# 161 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter P.$"

TanobyDelta_EventScript_UnownR_Text_0:
# 170 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter R.$"

TanobyDelta_EventScript_UnownS_Text_0:
# 179 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter S.$"

TanobyDelta_EventScript_UnownT_Text_0:
# 188 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter T.$"

TanobyDelta_EventScript_UnownV_Text_0:
# 197 "data/maps/TanobyDelta/scripts.pory"
	.string "It's shaped like the letter V.$"
