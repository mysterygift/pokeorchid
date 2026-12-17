PinestampCottage_MapScripts::
# 7 "data/maps/PinestampCottage/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampCottage_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 15 "data/maps/PinestampCottage/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, PinestampCottage_MapScripts_MAP_SCRIPT_ON_RESUME
# 12 "data/maps/PinestampCottage/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PinestampCottage_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

PinestampCottage_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/PinestampCottage/scripts.pory"
	call SecretBase_EventScript_SetDecorationFlags
# 9 "data/maps/PinestampCottage/scripts.pory"
	callnative Cottage_EnterRoom
# 10 "data/maps/PinestampCottage/scripts.pory"
	setvar VAR_SECRET_BASE_INITIALIZED, 0
	return

PinestampCottage_MapScripts_MAP_SCRIPT_ON_RESUME:
# 16 "data/maps/PinestampCottage/scripts.pory"
	setstepcallback STEP_CB_SECRET_BASE
	return

PinestampCottage_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 13 "data/maps/PinestampCottage/scripts.pory"
	map_script_2 VAR_SECRET_BASE_INITIALIZED, 0, SecretBase_EventScript_InitDecorations
	.2byte 0


PinestampCottage_EventScript_Bed::
# 23 "data/maps/PinestampCottage/scripts.pory"
	lockall
# 24 "data/maps/PinestampCottage/scripts.pory"
	callnative Allotment_GetState
# 25 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampCottage_EventScript_Bed_2
# 30 "data/maps/PinestampCottage/scripts.pory"
	callnative Allotment_CanSleep
# 31 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq PinestampCottage_EventScript_Bed_5
# 36 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Bed_Text_2, MSGBOX_YESNO
# 37 "data/maps/PinestampCottage/scripts.pory"
	closemessage
# 38 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampCottage_EventScript_Bed_8
PinestampCottage_EventScript_Bed_7:
# 52 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_Bed_2:
# 26 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Bed_Text_0
# 27 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_Bed_5:
# 32 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Bed_Text_1
# 33 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_Bed_8:
# 39 "data/maps/PinestampCottage/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 40 "data/maps/PinestampCottage/scripts.pory"
	special HealPlayerParty
# 41 "data/maps/PinestampCottage/scripts.pory"
	playfanfare MUS_HEAL
# 42 "data/maps/PinestampCottage/scripts.pory"
	waitfanfare
# 43 "data/maps/PinestampCottage/scripts.pory"
	callnative Allotment_Sleep
# 44 "data/maps/PinestampCottage/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 45 "data/maps/PinestampCottage/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 46 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_0x8008, TRUE
	goto_if_eq PinestampCottage_EventScript_Bed_10
# 49 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Bed_Text_4
	goto PinestampCottage_EventScript_Bed_7

PinestampCottage_EventScript_Bed_10:
# 47 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Bed_Text_3
	goto PinestampCottage_EventScript_Bed_7


PinestampCottage_EventScript_WorkTable::
# 59 "data/maps/PinestampCottage/scripts.pory"
	lockall
# 60 "data/maps/PinestampCottage/scripts.pory"
	callnative Allotment_GetState
# 61 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampCottage_EventScript_WorkTable_2
# 66 "data/maps/PinestampCottage/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_TABLE
# 67 "data/maps/PinestampCottage/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
# 68 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_WorkTable_2:
# 62 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_WorkTable_Text_0
# 63 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end


PinestampCottage_EventScript_Kitchen::
# 75 "data/maps/PinestampCottage/scripts.pory"
	lockall
# 76 "data/maps/PinestampCottage/scripts.pory"
	setvar VAR_0x8006, ALLOTMENT_MAKER_KITCHEN
# 77 "data/maps/PinestampCottage/scripts.pory"
	callnative Allotment_CountRecipes
# 78 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampCottage_EventScript_Kitchen_2
# 81 "data/maps/PinestampCottage/scripts.pory"
	call PinestampAllotments_EventScript_MakeThings
PinestampCottage_EventScript_Kitchen_1:
# 83 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_Kitchen_2:
# 79 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Kitchen_Text_0
	goto PinestampCottage_EventScript_Kitchen_1


PinestampCottage_EventScript_Firewood::
# 89 "data/maps/PinestampCottage/scripts.pory"
	lockall
# 90 "data/maps/PinestampCottage/scripts.pory"
	callnative Allotment_GetState
# 91 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampCottage_EventScript_Firewood_2
# 94 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Firewood_Text_1
PinestampCottage_EventScript_Firewood_1:
# 96 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_Firewood_2:
# 92 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Firewood_Text_0
	goto PinestampCottage_EventScript_Firewood_1


PinestampCottage_EventScript_Catalogue::
# 103 "data/maps/PinestampCottage/scripts.pory"
	lockall
# 104 "data/maps/PinestampCottage/scripts.pory"
	callnative Allotment_GetState
# 105 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampCottage_EventScript_Catalogue_2
# 110 "data/maps/PinestampCottage/scripts.pory"
	callnative Ranch_GetState
# 111 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PinestampCottage_EventScript_Catalogue_5
PinestampCottage_EventScript_Catalogue_4:
# 128 "data/maps/PinestampCottage/scripts.pory"
	callnative Cottage_CountFurniture
# 129 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq PinestampCottage_EventScript_Catalogue_8
# 134 "data/maps/PinestampCottage/scripts.pory"
	goto PinestampCottage_EventScript_CatalogueMenu
	return

PinestampCottage_EventScript_Catalogue_2:
# 106 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Catalogue_Text_0
# 107 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_Catalogue_5:
# 112 "data/maps/PinestampCottage/scripts.pory"
	message PinestampCottage_EventScript_Catalogue_Text_1
# 113 "data/maps/PinestampCottage/scripts.pory"
	waitmessage
# 114 "data/maps/PinestampCottage/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampCottage_EventScript_Catalogue_Text_2, PinestampCottage_EventScript_Catalogue_Text_3, PinestampCottage_EventScript_Catalogue_Text_4
# 115 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq PinestampCottage_EventScript_Catalogue_10
# 122 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne PinestampCottage_EventScript_Catalogue_11
	goto PinestampCottage_EventScript_Catalogue_4

PinestampCottage_EventScript_Catalogue_8:
# 130 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_Catalogue_Text_5
# 131 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_Catalogue_10:
# 116 "data/maps/PinestampCottage/scripts.pory"
	closemessage
# 117 "data/maps/PinestampCottage/scripts.pory"
	fadescreen FADE_TO_BLACK
# 118 "data/maps/PinestampCottage/scripts.pory"
	callnative Ranch_OpenBooksScreen
# 119 "data/maps/PinestampCottage/scripts.pory"
	waitstate
# 120 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_Catalogue_11:
# 123 "data/maps/PinestampCottage/scripts.pory"
	closemessage
# 124 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end


PinestampCottage_EventScript_CatalogueMenu::
# 139 "data/maps/PinestampCottage/scripts.pory"
	callnative Cottage_CountFurniture
# 140 "data/maps/PinestampCottage/scripts.pory"
	message PinestampCottage_EventScript_CatalogueMenu_Text_0
# 141 "data/maps/PinestampCottage/scripts.pory"
	waitmessage
# 142 "data/maps/PinestampCottage/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, PinestampCottage_EventScript_CatalogueMenu_Text_1, PinestampCottage_EventScript_CatalogueMenu_Text_2, PinestampCottage_EventScript_CatalogueMenu_Text_3
# 143 "data/maps/PinestampCottage/scripts.pory"
	switch VAR_RESULT
# 144 "data/maps/PinestampCottage/scripts.pory"
	case 0, PinestampCottage_EventScript_CatalogueMenu_3
# 147 "data/maps/PinestampCottage/scripts.pory"
	case 1, PinestampCottage_EventScript_CatalogueMenu_4
PinestampCottage_EventScript_CatalogueMenu_1:
# 164 "data/maps/PinestampCottage/scripts.pory"
	closemessage
# 165 "data/maps/PinestampCottage/scripts.pory"
	releaseall
	end

PinestampCottage_EventScript_CatalogueMenu_3:
# 145 "data/maps/PinestampCottage/scripts.pory"
	special ShowSecretBaseDecorationMenu
	end

PinestampCottage_EventScript_CatalogueMenu_4:
# 148 "data/maps/PinestampCottage/scripts.pory"
	callnative Cottage_CountFurniture
# 149 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq PinestampCottage_EventScript_CatalogueMenu_6
PinestampCottage_EventScript_CatalogueMenu_5:
# 153 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_CatalogueMenu_Text_5, MSGBOX_YESNO
# 154 "data/maps/PinestampCottage/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq PinestampCottage_EventScript_CatalogueMenu_9
PinestampCottage_EventScript_CatalogueMenu_8:
# 162 "data/maps/PinestampCottage/scripts.pory"
	goto PinestampCottage_EventScript_CatalogueMenu
	goto PinestampCottage_EventScript_CatalogueMenu_1

PinestampCottage_EventScript_CatalogueMenu_6:
# 150 "data/maps/PinestampCottage/scripts.pory"
	msgbox PinestampCottage_EventScript_CatalogueMenu_Text_4
# 151 "data/maps/PinestampCottage/scripts.pory"
	goto PinestampCottage_EventScript_CatalogueMenu
	goto PinestampCottage_EventScript_CatalogueMenu_5

PinestampCottage_EventScript_CatalogueMenu_9:
# 155 "data/maps/PinestampCottage/scripts.pory"
	closemessage
# 156 "data/maps/PinestampCottage/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 157 "data/maps/PinestampCottage/scripts.pory"
	callnative Cottage_PackEverything
# 158 "data/maps/PinestampCottage/scripts.pory"
	playse SE_M_VITAL_THROW2
# 159 "data/maps/PinestampCottage/scripts.pory"
	delay 30
# 160 "data/maps/PinestampCottage/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
	goto PinestampCottage_EventScript_CatalogueMenu_8


PinestampCottage_EventScript_CatalogueCancel::
# 170 "data/maps/PinestampCottage/scripts.pory"
	lockall
# 171 "data/maps/PinestampCottage/scripts.pory"
	goto PinestampCottage_EventScript_CatalogueMenu
	return


PinestampCottage_EventScript_Bed_Text_0:
# 26 "data/maps/PinestampCottage/scripts.pory"
	.string "A bed, neatly made. It must belong to\n"
	.string "somebody.$"

PinestampCottage_EventScript_Bed_Text_1:
# 32 "data/maps/PinestampCottage/scripts.pory"
	.string "You're not tired yet.$"

PinestampCottage_EventScript_Bed_Text_2:
# 36 "data/maps/PinestampCottage/scripts.pory"
	.string "Would you like to sleep until morning?$"

PinestampCottage_EventScript_Bed_Text_3:
# 47 "data/maps/PinestampCottage/scripts.pory"
	.string "It's {STR_VAR_1}, 6 AM. Market day!\p"
	.string "You and your Pokémon feel well rested.$"

PinestampCottage_EventScript_Bed_Text_4:
# 49 "data/maps/PinestampCottage/scripts.pory"
	.string "It's {STR_VAR_1}, 6 AM.\p"
	.string "You and your Pokémon feel well rested.$"

PinestampCottage_EventScript_WorkTable_Text_0:
# 62 "data/maps/PinestampCottage/scripts.pory"
	.string "A solid work table. Somebody used to\n"
	.string "make things here.$"

PinestampCottage_EventScript_Kitchen_Text_0:
# 79 "data/maps/PinestampCottage/scripts.pory"
	.string "The kettle's on, but you don't know how\n"
	.string "to cook anything yet.\p"
	.string "The market's stallholders teach their\n"
	.string "partners. Or you could try things out on\l"
	.string "the work table.$"

PinestampCottage_EventScript_Firewood_Text_0:
# 92 "data/maps/PinestampCottage/scripts.pory"
	.string "A cast-iron stove, stone cold, and a\n"
	.string "stack of firewood.$"

PinestampCottage_EventScript_Firewood_Text_1:
# 94 "data/maps/PinestampCottage/scripts.pory"
	.string "The stove's stone cold, and firewood's\n"
	.string "stacked where a kitchen might go.\p"
	.string "Uncle Seng would know who to ask.$"

PinestampCottage_EventScript_Catalogue_Text_0:
# 106 "data/maps/PinestampCottage/scripts.pory"
	.string "A shelf of old gardening books.\n"
	.string "Somebody's left a furniture catalogue\l"
	.string "open on top.$"

PinestampCottage_EventScript_Catalogue_Text_1:
# 112 "data/maps/PinestampCottage/scripts.pory"
	.string "A furniture catalogue, next to the\n"
	.string "ranch's books.$"

PinestampCottage_EventScript_Catalogue_Text_2:
# 114 "data/maps/PinestampCottage/scripts.pory"
	.string "The catalogue$"

PinestampCottage_EventScript_Catalogue_Text_3:
# 114 "data/maps/PinestampCottage/scripts.pory"
	.string "The books$"

PinestampCottage_EventScript_Catalogue_Text_4:
# 114 "data/maps/PinestampCottage/scripts.pory"
	.string "Leave them$"

PinestampCottage_EventScript_Catalogue_Text_5:
# 130 "data/maps/PinestampCottage/scripts.pory"
	.string "The furniture catalogue. It lists\n"
	.string "everything you've got for the cottage,\l"
	.string "which is nothing yet.\p"
	.string "The pine carver in town makes\n"
	.string "furniture.$"

PinestampCottage_EventScript_CatalogueMenu_Text_0:
# 140 "data/maps/PinestampCottage/scripts.pory"
	.string "The furniture catalogue.\nYou've set out {STR_VAR_1} of 16 things.$"

PinestampCottage_EventScript_CatalogueMenu_Text_1:
# 142 "data/maps/PinestampCottage/scripts.pory"
	.string "Arrange furniture$"

PinestampCottage_EventScript_CatalogueMenu_Text_2:
# 142 "data/maps/PinestampCottage/scripts.pory"
	.string "Pack it all away$"

PinestampCottage_EventScript_CatalogueMenu_Text_3:
# 142 "data/maps/PinestampCottage/scripts.pory"
	.string "Close it$"

PinestampCottage_EventScript_CatalogueMenu_Text_4:
# 150 "data/maps/PinestampCottage/scripts.pory"
	.string "There's nothing to pack away.$"

PinestampCottage_EventScript_CatalogueMenu_Text_5:
# 153 "data/maps/PinestampCottage/scripts.pory"
	.string "Pack everything away? It'll all still be\n"
	.string "in the catalogue.$"
