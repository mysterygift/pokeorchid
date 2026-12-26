SevenIsland_TanobyRuins_MapScripts::
# 2 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 5 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	call UnownStory_EventScript_RuinsTransition
	return

SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_LOAD:
# 6 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_LOAD_1
# 16 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 120, 10, 0x20C, TRUE
# 17 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 103, 10, 0x20C, TRUE
# 18 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 88, 8, 0x20C, TRUE
# 19 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 44, 11, 0x20C, TRUE
# 20 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 32, 9, 0x20C, TRUE
# 21 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 12, 15, 0x20C, TRUE
# 22 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 11, 6, 0x20C, TRUE
	return

SevenIsland_TanobyRuins_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 7 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 120, 10, 0x20A, FALSE
# 8 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 103, 10, 0x20A, FALSE
# 9 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 88, 8, 0x20A, FALSE
# 10 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 44, 11, 0x20A, FALSE
# 11 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 32, 9, 0x20A, FALSE
# 12 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 12, 15, 0x20A, FALSE
# 13 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	setmetatile 11, 6, 0x20A, FALSE
	return


SevenIsland_TanobyRuins_EventScript_Brandon::
# 28 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	trainerbattle_single TRAINER_SEVII_BRANDON, SevenIsland_TanobyRuins_Text_BrandonIntro, SevenIsland_TanobyRuins_Text_BrandonDefeat
# 29 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Text_BrandonPost, MSGBOX_AUTOCLOSE
	return


SevenIsland_TanobyRuins_EventScript_Benjamin::
# 45 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_Benjamin_1
# 48 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Benjamin_Text_1, MSGBOX_NPC
	return

SevenIsland_TanobyRuins_EventScript_Benjamin_1:
# 46 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Benjamin_Text_0, MSGBOX_NPC
	return


SevenIsland_TanobyRuins_EventScript_Edna::
# 53 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_Edna_1
# 56 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Edna_Text_1, MSGBOX_NPC
	return

SevenIsland_TanobyRuins_EventScript_Edna_1:
# 54 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Edna_Text_0, MSGBOX_NPC
	return


SevenIsland_TanobyRuins_EventScript_Clifford::
# 61 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	trainerbattle_single TRAINER_SEVII_CLIFFORD, SevenIsland_TanobyRuins_Text_CliffordIntro, SevenIsland_TanobyRuins_Text_CliffordDefeat
# 62 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_Clifford_2
# 66 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_Text_CliffordPost, MSGBOX_AUTOCLOSE
	return

SevenIsland_TanobyRuins_EventScript_Clifford_2:
# 63 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Clifford_Text_0, MSGBOX_AUTOCLOSE
	end


SevenIsland_TanobyRuins_EventScript_Sealed::
# 82 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_Sealed_2
# 85 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	msgbox SevenIsland_TanobyRuins_EventScript_Sealed_Text_0, MSGBOX_SIGN
	return

SevenIsland_TanobyRuins_EventScript_Sealed_2:
	end


SevenIsland_TanobyRuins_EventScript_EnterChamber_120_10::
# 90 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_120_10_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_120_10_1:
# 91 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_103_10::
# 96 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_103_10_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_103_10_1:
# 97 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_LIPTOO_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_88_8::
# 102 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_88_8_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_88_8_1:
# 103 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_WEEPTH_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_44_11::
# 108 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_44_11_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_44_11_1:
# 109 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_DILFORD_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_32_9::
# 114 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_32_9_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_32_9_1:
# 115 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_SCUFIB_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_12_15::
# 120 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_12_15_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_12_15_1:
# 121 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_RIXY_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_EnterChamber_11_6::
# 126 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	goto_if_set FLAG_SEVII_TANOBY_OPEN, SevenIsland_TanobyRuins_EventScript_EnterChamber_11_6_1
	return

SevenIsland_TanobyRuins_EventScript_EnterChamber_11_6_1:
# 127 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	warp MAP_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER, 0
	return


SevenIsland_TanobyRuins_EventScript_Benjamin_Text_0:
# 46 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Monean Chamber's right behind me. It's\n"
	.string "the first of the seven. They run from\l"
	.string "here to the far west, and the story\l"
	.string "runs with them.$"

SevenIsland_TanobyRuins_EventScript_Benjamin_Text_1:
# 48 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "I've climbed every hill in the Sevii\n"
	.string "Islands. Some twice!$"

SevenIsland_TanobyRuins_EventScript_Edna_Text_0:
# 54 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Seven doors, and they all opened at\n"
	.string "once! I dropped my lunch.\p"
	.string "It's the same story on every wall, a bit\n"
	.string "further along each time. Start at the\l"
	.string "east end.$"

SevenIsland_TanobyRuins_EventScript_Edna_Text_1:
# 56 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "I heard strange cries from inside the\n"
	.string "ruins once.$"

SevenIsland_TanobyRuins_EventScript_Clifford_Text_0:
# 63 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Forty years I've walked round the\n"
	.string "outside of these chambers. This morning\l"
	.string "I walked in. I had to sit down.$"

SevenIsland_TanobyRuins_EventScript_Sealed_Text_0:
# 85 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "A slab of carved stone stands in the\n"
	.string "doorway. It won't move, not even a\l"
	.string "little.$"

SevenIsland_TanobyRuins_Text_BrandonIntro::
# 32 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "The ruins hold secrets. You won't take\n"
	.string "them!$"

SevenIsland_TanobyRuins_Text_BrandonDefeat::
# 36 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Crumbled like old stone.$"

SevenIsland_TanobyRuins_Text_BrandonPost::
# 40 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "I heard strange cries from inside the\n"
	.string "ruins once.$"

SevenIsland_TanobyRuins_Text_CliffordIntro::
# 69 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "A gentleman's battle among the ruins?$"

SevenIsland_TanobyRuins_Text_CliffordDefeat::
# 73 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "Splendid, simply splendid.$"

SevenIsland_TanobyRuins_Text_CliffordPost::
# 77 "data/maps/SevenIsland_TanobyRuins/scripts.pory"
	.string "I've spent my life exploring these\n"
	.string "ruins, and I've never once got past a\l"
	.string "door. One keeps hoping.$"
