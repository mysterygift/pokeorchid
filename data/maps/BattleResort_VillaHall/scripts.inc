BattleResort_VillaHall_MapScripts::
# 4 "data/maps/BattleResort_VillaHall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 12 "data/maps/BattleResort_VillaHall/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_RESUME
# 9 "data/maps/BattleResort_VillaHall/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/BattleResort_VillaHall/scripts.pory"
	call SecretBase_EventScript_SetDecorationFlags
# 6 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Cottage_EnterRoom
# 7 "data/maps/BattleResort_VillaHall/scripts.pory"
	setvar VAR_SECRET_BASE_INITIALIZED, 0
	return

BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_RESUME:
# 13 "data/maps/BattleResort_VillaHall/scripts.pory"
	setstepcallback STEP_CB_SECRET_BASE
	return

BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 10 "data/maps/BattleResort_VillaHall/scripts.pory"
	map_script_2 VAR_SECRET_BASE_INITIALIZED, 0, SecretBase_EventScript_InitDecorations
	.2byte 0


Villa_EventScript_Sheets::
# 20 "data/maps/BattleResort_VillaHall/scripts.pory"
	lockall
# 21 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_GetRoomState
# 22 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Sheets_Text_0, MSGBOX_YESNO
# 23 "data/maps/BattleResort_VillaHall/scripts.pory"
	closemessage
# 24 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq Villa_EventScript_Sheets_2
Villa_EventScript_Sheets_1:
# 41 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Sheets_2:
# 25 "data/maps/BattleResort_VillaHall/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 26 "data/maps/BattleResort_VillaHall/scripts.pory"
	playse SE_M_VITAL_THROW2
# 27 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_TakeOffSheets
# 28 "data/maps/BattleResort_VillaHall/scripts.pory"
	delay 40
# 29 "data/maps/BattleResort_VillaHall/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 30 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_gt Villa_EventScript_Sheets_5
Villa_EventScript_Sheets_4:
# 36 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_gt Villa_EventScript_Sheets_8
Villa_EventScript_Sheets_7:
# 39 "data/maps/BattleResort_VillaHall/scripts.pory"
	closemessage
	goto Villa_EventScript_Sheets_1

Villa_EventScript_Sheets_5:
# 31 "data/maps/BattleResort_VillaHall/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 32 "data/maps/BattleResort_VillaHall/scripts.pory"
	message Villa_EventScript_Sheets_Text_1
# 33 "data/maps/BattleResort_VillaHall/scripts.pory"
	waitmessage
# 34 "data/maps/BattleResort_VillaHall/scripts.pory"
	waitfanfare
	goto Villa_EventScript_Sheets_4

Villa_EventScript_Sheets_8:
# 37 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Sheets_Text_2
	goto Villa_EventScript_Sheets_7


Villa_EventScript_Catalogue::
# 48 "data/maps/BattleResort_VillaHall/scripts.pory"
	lockall
# 49 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_GetRoomState
# 50 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Villa_EventScript_Catalogue_2
# 55 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Cottage_CountFurniture
# 56 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq Villa_EventScript_Catalogue_5
# 61 "data/maps/BattleResort_VillaHall/scripts.pory"
	goto PinestampCottage_EventScript_CatalogueMenu
	return

Villa_EventScript_Catalogue_2:
# 51 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Catalogue_Text_0
# 52 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Catalogue_5:
# 57 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Catalogue_Text_1
# 58 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end


Villa_EventScript_Bed::
# 67 "data/maps/BattleResort_VillaHall/scripts.pory"
	lockall
# 68 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Bed_Text_0, MSGBOX_YESNO
# 69 "data/maps/BattleResort_VillaHall/scripts.pory"
	closemessage
# 70 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq Villa_EventScript_Bed_2
Villa_EventScript_Bed_1:
# 78 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Bed_2:
# 71 "data/maps/BattleResort_VillaHall/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 72 "data/maps/BattleResort_VillaHall/scripts.pory"
	special HealPlayerParty
# 73 "data/maps/BattleResort_VillaHall/scripts.pory"
	playfanfare MUS_HEAL
# 74 "data/maps/BattleResort_VillaHall/scripts.pory"
	waitfanfare
# 75 "data/maps/BattleResort_VillaHall/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 76 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Bed_Text_1
	goto Villa_EventScript_Bed_1


Villa_EventScript_Window::
# 85 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_GetRoomState
# 86 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8004, VILLA_LOUNGE
	goto_if_eq Villa_EventScript_Window_1
# 89 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Window_Text_1, MSGBOX_SIGN
	return

Villa_EventScript_Window_1:
# 87 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Window_Text_0, MSGBOX_SIGN
	return


Villa_EventScript_Books::
# 94 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Books_Text_0, MSGBOX_SIGN
	return


Villa_EventScript_Ribbons::
# 98 "data/maps/BattleResort_VillaHall/scripts.pory"
	lockall
# 99 "data/maps/BattleResort_VillaHall/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_SYNDICATE, Villa_EventScript_Ribbons_2
# 107 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Ribbons_Text_2
Villa_EventScript_Ribbons_1:
# 109 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Ribbons_2:
# 100 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Syndicate_CountCollection
# 101 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_gt Villa_EventScript_Ribbons_5
# 104 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Ribbons_Text_1
	goto Villa_EventScript_Ribbons_1

Villa_EventScript_Ribbons_5:
# 102 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Ribbons_Text_0
	goto Villa_EventScript_Ribbons_1


Villa_EventScript_Prizes::
# 114 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Prizes_Text_0, MSGBOX_SIGN
	return


Villa_EventScript_Sheets_Text_0:
# 22 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "There's furniture under the dust\n"
	.string "sheets. Take them all off?$"

Villa_EventScript_Sheets_Text_1:
# 32 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "What was underneath is as good as new!\n"
	.string "You put it in the furniture catalogue.$"

Villa_EventScript_Sheets_Text_2:
# 37 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "Your catalogue's full, so the rest had\n"
	.string "to go.$"

Villa_EventScript_Catalogue_Text_0:
# 51 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "A furniture catalogue, open at a page\n"
	.string "of sofas. The dust sheets would have to\l"
	.string "come off first.$"

Villa_EventScript_Catalogue_Text_1:
# 57 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The furniture catalogue. It lists\n"
	.string "everything you own, which is nothing\l"
	.string "yet.$"

Villa_EventScript_Bed_Text_0:
# 68 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "A wide bed, with the sea outside the\n"
	.string "window. Have a lie-down?$"

Villa_EventScript_Bed_Text_1:
# 76 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "You and your Pokémon feel well rested.$"

Villa_EventScript_Window_Text_0:
# 87 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The pool, and beyond it nothing but sea.$"

Villa_EventScript_Window_Text_1:
# 89 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The terrace, and beyond it nothing but\n"
	.string "sea.$"

Villa_EventScript_Books_Text_0:
# 94 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "“Grow Rich by Friday”, “Grow Richer by\n"
	.string "Monday”, and one very worn cookbook.$"

Villa_EventScript_Ribbons_Text_0:
# 102 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The last owner's ribbons have gone back\n"
	.string "to the shop. This case is for yours now.\p"
	.string "Different ribbons your Pokémon have\n"
	.string "earned: {STR_VAR_1}$"

Villa_EventScript_Ribbons_Text_1:
# 104 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The last owner's ribbons have gone back\n"
	.string "to the shop. There's room here for\l"
	.string "yours.$"

Villa_EventScript_Ribbons_Text_2:
# 107 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "A case of ribbons. Every one still has\n"
	.string "its price tag on.$"

Villa_EventScript_Prizes_Text_0:
# 114 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "Cups and battle symbols, polished until\n"
	.string "they shine. The name plates are blank.$"
