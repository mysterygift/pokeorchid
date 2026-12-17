SevenIsland_TanobyRuins_MapScripts::
# 2 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_LOAD_1
# 13 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 120, 10, 0x20C, TRUE
# 14 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 103, 10, 0x20C, TRUE
# 15 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 88, 8, 0x20C, TRUE
# 16 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 44, 11, 0x20C, TRUE
# 17 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 32, 9, 0x20C, TRUE
# 18 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 12, 15, 0x20C, TRUE
# 19 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 11, 6, 0x20C, TRUE
	return

SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 4 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 120, 10, 0x20A, FALSE
# 5 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 103, 10, 0x20A, FALSE
# 6 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 88, 8, 0x20A, FALSE
# 7 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 44, 11, 0x20A, FALSE
# 8 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 32, 9, 0x20A, FALSE
# 9 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 12, 15, 0x20A, FALSE
# 10 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 11, 6, 0x20A, FALSE
	return


SevenIsland_TanobyRuins_EventScript_Brandon::
# 25 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	trainerbattle_single TRAINER_SEVII_BRANDON, SevenIsland_TanobyRuins_Text_BrandonIntro, SevenIsland_TanobyRuins_Text_BrandonDefeat
# 26 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Text_BrandonPost, MSGBOX_AUTOCLOSE
	return


SevenIsland_TanobyRuins_EventScript_Benjamin::
# 42 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_Benjamin_1
# 45 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Benjamin_Text_1, MSGBOX_NPC
	return

SevenIsland_TanobyRuins_EventScript_Benjamin_1:
# 43 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Benjamin_Text_0, MSGBOX_NPC
	return


SevenIsland_TanobyRuins_EventScript_Edna::
# 50 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_Edna_1
# 53 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Edna_Text_1, MSGBOX_NPC
	return

SevenIsland_TanobyRuins_EventScript_Edna_1:
# 51 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Edna_Text_0, MSGBOX_NPC
	return


SevenIsland_TanobyRuins_EventScript_Clifford::
# 58 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	trainerbattle_single TRAINER_SEVII_CLIFFORD, SevenIsland_TanobyRuins_Text_CliffordIntro, SevenIsland_TanobyRuins_Text_CliffordDefeat
# 59 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_Clifford_2
# 63 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Text_CliffordPost, MSGBOX_AUTOCLOSE
	return

SevenIsland_TanobyRuins_EventScript_Clifford_2:
# 60 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Clifford_Text_0, MSGBOX_AUTOCLOSE
	end


SevenIsland_TanobyRuins_EventScript_Sealed::
# 79 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_Sealed_2
# 82 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Sealed_Text_0, MSGBOX_SIGN
	return

SevenIsland_TanobyRuins_EventScript_Sealed_2:
	end


SevenIsland_TanobyRuins_EventScript_EnterChamber_120_10::
# 87 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_120_10_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_120_10_1:
# 88 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_103_10::
# 93 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_103_10_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_103_10_1:
# 94 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_LIPTOO_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_88_8::
# 99 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_88_8_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_88_8_1:
# 100 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_WEEPTH_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_44_11::
# 105 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_44_11_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_44_11_1:
# 106 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_DILFORD_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_32_9::
# 111 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_32_9_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_32_9_1:
# 112 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_SCUFIB_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_12_15::
# 117 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_12_15_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_12_15_1:
# 118 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_RIXY_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_11_6::
# 123 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_11_6_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_11_6_1:
# 124 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_Benjamin_Text_0:
# 43 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Monean Chamber's right behind me. It's\n"
	.string "the first of the seven. They run from\l"
	.string "here to the far west, and the story\l"
	.string "runs with them.$"

SevenIsland_TanobyRuins_EventScript_Benjamin_Text_1:
# 45 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "I've climbed every hill in the Sevii\n"
	.string "Islands. Some twice!$"

SevenIsland_TanobyRuins_EventScript_Edna_Text_0:
# 51 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Seven doors, and they all opened at\n"
	.string "once! I dropped my lunch.\p"
	.string "It's the same story on every wall, a bit\n"
	.string "further along each time. Start at the\l"
	.string "east end.$"

SevenIsland_TanobyRuins_EventScript_Edna_Text_1:
# 53 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "I heard strange cries from inside the\n"
	.string "ruins once.$"

SevenIsland_TanobyRuins_EventScript_Clifford_Text_0:
# 60 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Forty years I've walked round the\n"
	.string "outside of these chambers. This morning\l"
	.string "I walked in. I had to sit down.$"

SevenIsland_TanobyRuins_EventScript_Sealed_Text_0:
# 82 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "A slab of carved stone stands in the\n"
	.string "doorway. It won't move, not even a\l"
	.string "little.$"

SevenIsland_TanobyRuins_Text_BrandonIntro::
# 29 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "The ruins hold secrets. You won't take\n"
	.string "them!$"

SevenIsland_TanobyRuins_Text_BrandonDefeat::
# 33 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Crumbled like old stone.$"

SevenIsland_TanobyRuins_Text_BrandonPost::
# 37 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "I heard strange cries from inside the\n"
	.string "ruins once.$"

SevenIsland_TanobyRuins_Text_CliffordIntro::
# 66 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "A gentleman's battle among the ruins?$"

SevenIsland_TanobyRuins_Text_CliffordDefeat::
# 70 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Splendid, simply splendid.$"

SevenIsland_TanobyRuins_Text_CliffordPost::
# 74 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "I've spent my life exploring these\n"
	.string "ruins, and I've never once got past a\l"
	.string "door. One keeps hoping.$"
