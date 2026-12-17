BattleResort_VillaHall_MapScripts::
# 4 "data/maps/BattleResort_VillaHall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 13 "data/maps/BattleResort_VillaHall/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_RESUME
# 10 "data/maps/BattleResort_VillaHall/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/BattleResort_VillaHall/scripts.pory"
	call SecretBase_EventScript_SetDecorationFlags
# 6 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Cottage_EnterRoom
# 7 "data/maps/BattleResort_VillaHall/scripts.pory"
	setvar VAR_SECRET_BASE_INITIALIZED, 0
# 8 "data/maps/BattleResort_VillaHall/scripts.pory"
	call PakLast_EventScript_PlaceHall
	return

BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_RESUME:
# 14 "data/maps/BattleResort_VillaHall/scripts.pory"
	setstepcallback STEP_CB_SECRET_BASE
	return

BattleResort_VillaHall_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 11 "data/maps/BattleResort_VillaHall/scripts.pory"
	map_script_2 VAR_SECRET_BASE_INITIALIZED, 0, SecretBase_EventScript_InitDecorations
	.2byte 0


Villa_EventScript_Sheets::
# 21 "data/maps/BattleResort_VillaHall/scripts.pory"
	lockall
# 22 "data/maps/BattleResort_VillaHall/scripts.pory"
	goto_if_unset FLAG_VILLA_KEYS, Villa_EventScript_Sheets_2
# 36 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_GetRoomState
# 37 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Sheets_Text_2, MSGBOX_YESNO
# 38 "data/maps/BattleResort_VillaHall/scripts.pory"
	closemessage
# 39 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq Villa_EventScript_Sheets_5
Villa_EventScript_Sheets_4:
# 56 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Sheets_2:
# 23 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_GetRoomState
# 24 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8004, VILLA_LOUNGE
	goto_if_eq Villa_EventScript_Sheets_10
Villa_EventScript_Sheets_9:
# 31 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Sheets_Text_1
Villa_EventScript_Sheets_7:
# 33 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Sheets_5:
# 40 "data/maps/BattleResort_VillaHall/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 41 "data/maps/BattleResort_VillaHall/scripts.pory"
	playse SE_M_VITAL_THROW2
# 42 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_TakeOffSheets
# 43 "data/maps/BattleResort_VillaHall/scripts.pory"
	delay 40
# 44 "data/maps/BattleResort_VillaHall/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 45 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_gt Villa_EventScript_Sheets_14
Villa_EventScript_Sheets_13:
# 51 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_gt Villa_EventScript_Sheets_24
Villa_EventScript_Sheets_23:
# 54 "data/maps/BattleResort_VillaHall/scripts.pory"
	closemessage
	goto Villa_EventScript_Sheets_4

Villa_EventScript_Sheets_8:
# 25 "data/maps/BattleResort_VillaHall/scripts.pory"
	getplayerxy VAR_0x8006, VAR_0x8007
# 26 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8007, 10
	goto_if_eq Villa_EventScript_Sheets_19
Villa_EventScript_Sheets_16:
# 29 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Sheets_Text_0
	goto Villa_EventScript_Sheets_7

Villa_EventScript_Sheets_10:
# 24 "data/maps/BattleResort_VillaHall/scripts.pory"
	checktrainerflag TRAINER_PAK_GUARD_LOUNGE
	goto_if 0, Villa_EventScript_Sheets_8
	goto Villa_EventScript_Sheets_9

Villa_EventScript_Sheets_14:
# 46 "data/maps/BattleResort_VillaHall/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 47 "data/maps/BattleResort_VillaHall/scripts.pory"
	message Villa_EventScript_Sheets_Text_3
# 48 "data/maps/BattleResort_VillaHall/scripts.pory"
	waitmessage
# 49 "data/maps/BattleResort_VillaHall/scripts.pory"
	waitfanfare
	goto Villa_EventScript_Sheets_13

Villa_EventScript_Sheets_17:
# 27 "data/maps/BattleResort_VillaHall/scripts.pory"
	goto PakLast_EventScript_LoungeTrigger
	goto Villa_EventScript_Sheets_16

Villa_EventScript_Sheets_18:
# 26 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8006, 7
	goto_if_le Villa_EventScript_Sheets_17
	goto Villa_EventScript_Sheets_16

Villa_EventScript_Sheets_19:
# 26 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8006, 6
	goto_if_ge Villa_EventScript_Sheets_18
	goto Villa_EventScript_Sheets_16

Villa_EventScript_Sheets_24:
# 52 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Sheets_Text_4
	goto Villa_EventScript_Sheets_23


Villa_EventScript_Catalogue::
# 63 "data/maps/BattleResort_VillaHall/scripts.pory"
	lockall
# 64 "data/maps/BattleResort_VillaHall/scripts.pory"
	goto_if_unset FLAG_VILLA_KEYS, Villa_EventScript_Catalogue_2
# 69 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_GetRoomState
# 70 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq Villa_EventScript_Catalogue_5
# 75 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Cottage_CountFurniture
# 76 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8004, 0
	goto_if_eq Villa_EventScript_Catalogue_8
# 81 "data/maps/BattleResort_VillaHall/scripts.pory"
	goto PinestampCottage_EventScript_CatalogueMenu
	return

Villa_EventScript_Catalogue_2:
# 65 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Catalogue_Text_0
# 66 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Catalogue_5:
# 71 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Catalogue_Text_1
# 72 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Catalogue_8:
# 77 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Catalogue_Text_2
# 78 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end


Villa_EventScript_Bed::
# 87 "data/maps/BattleResort_VillaHall/scripts.pory"
	lockall
# 88 "data/maps/BattleResort_VillaHall/scripts.pory"
	goto_if_unset FLAG_VILLA_KEYS, Villa_EventScript_Bed_3
Villa_EventScript_Bed_1:
# 93 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Bed_Text_1, MSGBOX_YESNO
# 94 "data/maps/BattleResort_VillaHall/scripts.pory"
	closemessage
# 95 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq Villa_EventScript_Bed_7
Villa_EventScript_Bed_6:
# 103 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Bed_2:
# 89 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Bed_Text_0
# 90 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Bed_3:
# 88 "data/maps/BattleResort_VillaHall/scripts.pory"
	checktrainerflag TRAINER_PAK_GUARD_BEDROOM
	goto_if 0, Villa_EventScript_Bed_2
	goto Villa_EventScript_Bed_1

Villa_EventScript_Bed_7:
# 96 "data/maps/BattleResort_VillaHall/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 97 "data/maps/BattleResort_VillaHall/scripts.pory"
	special HealPlayerParty
# 98 "data/maps/BattleResort_VillaHall/scripts.pory"
	playfanfare MUS_HEAL
# 99 "data/maps/BattleResort_VillaHall/scripts.pory"
	waitfanfare
# 100 "data/maps/BattleResort_VillaHall/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 101 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Bed_Text_2
	goto Villa_EventScript_Bed_6


Villa_EventScript_Window::
# 110 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Villa_GetRoomState
# 111 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_0x8004, VILLA_LOUNGE
	goto_if_eq Villa_EventScript_Window_1
# 114 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Window_Text_1, MSGBOX_SIGN
	return

Villa_EventScript_Window_1:
# 112 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Window_Text_0, MSGBOX_SIGN
	return


Villa_EventScript_Books::
# 119 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Books_Text_0, MSGBOX_SIGN
	return


Villa_EventScript_Ribbons::
# 123 "data/maps/BattleResort_VillaHall/scripts.pory"
	lockall
# 124 "data/maps/BattleResort_VillaHall/scripts.pory"
	goto_if_set FLAG_RESORT_HAS_SYNDICATE, Villa_EventScript_Ribbons_2
# 132 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Ribbons_Text_2
Villa_EventScript_Ribbons_1:
# 134 "data/maps/BattleResort_VillaHall/scripts.pory"
	releaseall
	end

Villa_EventScript_Ribbons_2:
# 125 "data/maps/BattleResort_VillaHall/scripts.pory"
	callnative Syndicate_CountCollection
# 126 "data/maps/BattleResort_VillaHall/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_gt Villa_EventScript_Ribbons_5
# 129 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Ribbons_Text_1
	goto Villa_EventScript_Ribbons_1

Villa_EventScript_Ribbons_5:
# 127 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Ribbons_Text_0
	goto Villa_EventScript_Ribbons_1


Villa_EventScript_Prizes::
# 139 "data/maps/BattleResort_VillaHall/scripts.pory"
	msgbox Villa_EventScript_Prizes_Text_0, MSGBOX_SIGN
	return


Villa_EventScript_Sheets_Text_0:
# 29 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "It's a chair under a dust sheet. Behind\n"
	.string "you, something sniffs.$"

Villa_EventScript_Sheets_Text_1:
# 31 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "There's furniture under the dust\n"
	.string "sheets. It looks as if nobody's ever sat\l"
	.string "on it.$"

Villa_EventScript_Sheets_Text_2:
# 37 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "There's furniture under the dust\n"
	.string "sheets. Take them all off?$"

Villa_EventScript_Sheets_Text_3:
# 47 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "What was underneath is as good as new!\n"
	.string "You put it in the furniture catalogue.$"

Villa_EventScript_Sheets_Text_4:
# 52 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "Your catalogue's full, so the rest had\n"
	.string "to go.$"

Villa_EventScript_Catalogue_Text_0:
# 65 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "A furniture catalogue. Somebody's\n"
	.string "added up every price in the margins, and\l"
	.string "not ordered anything.$"

Villa_EventScript_Catalogue_Text_1:
# 71 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "A furniture catalogue, open at a page\n"
	.string "of sofas. The dust sheets would have to\l"
	.string "come off first.$"

Villa_EventScript_Catalogue_Text_2:
# 77 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The furniture catalogue. It lists\n"
	.string "everything you own, which is nothing\l"
	.string "yet.$"

Villa_EventScript_Bed_Text_0:
# 89 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "A wide bed, with the sea outside the\n"
	.string "window. You can't very well lie down with\l"
	.string "somebody guarding it.$"

Villa_EventScript_Bed_Text_1:
# 93 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "A wide bed, with the sea outside the\n"
	.string "window. Have a lie-down?$"

Villa_EventScript_Bed_Text_2:
# 101 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "You and your Pokémon feel well rested.$"

Villa_EventScript_Window_Text_0:
# 112 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The pool, and beyond it nothing but sea.$"

Villa_EventScript_Window_Text_1:
# 114 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The terrace, and beyond it nothing but\n"
	.string "sea.$"

Villa_EventScript_Books_Text_0:
# 119 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "“Grow Rich by Friday”, “Grow Richer by\n"
	.string "Monday”, and one very worn cookbook.$"

Villa_EventScript_Ribbons_Text_0:
# 127 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The last owner's ribbons have gone back\n"
	.string "to the shop. This case is for yours now.\p"
	.string "Different ribbons your Pokémon have\n"
	.string "earned: {STR_VAR_1}$"

Villa_EventScript_Ribbons_Text_1:
# 129 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "The last owner's ribbons have gone back\n"
	.string "to the shop. There's room here for\l"
	.string "yours.$"

Villa_EventScript_Ribbons_Text_2:
# 132 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "A case of ribbons. Every one still has\n"
	.string "its price tag on.$"

Villa_EventScript_Prizes_Text_0:
# 139 "data/maps/BattleResort_VillaHall/scripts.pory"
	.string "Cups and battle symbols, polished until\n"
	.string "they shine. The name plates are blank.$"
