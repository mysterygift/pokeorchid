EightIsland_BillysHouse_MapScripts::
# 2 "data/maps/EightIsland_BillysHouse/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, EightIsland_BillysHouse_EventScript_SetCases
	.byte 0


EightIsland_BillysHouse_EventScript_SetCases::
# 7 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setvar VAR_0x8004, 0
# 8 "data/maps/EightIsland_BillysHouse/scripts.pory"
	callnative EightIsland_CaseFull
# 9 "data/maps/EightIsland_BillysHouse/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq EightIsland_BillysHouse_EventScript_SetCases_2
EightIsland_BillysHouse_EventScript_SetCases_1:
# 13 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setvar VAR_0x8004, 1
# 14 "data/maps/EightIsland_BillysHouse/scripts.pory"
	callnative EightIsland_CaseFull
# 15 "data/maps/EightIsland_BillysHouse/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq EightIsland_BillysHouse_EventScript_SetCases_4
	return

EightIsland_BillysHouse_EventScript_SetCases_2:
# 10 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setmetatile 2, 1, 0x21A, TRUE
# 11 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setmetatile 3, 1, 0x21B, TRUE
	goto EightIsland_BillysHouse_EventScript_SetCases_1

EightIsland_BillysHouse_EventScript_SetCases_4:
# 16 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setmetatile 16, 1, 0x21A, TRUE
# 17 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setmetatile 17, 1, 0x21B, TRUE
	return


EightIsland_BillysHouse_EventScript_Billy::
# 22 "data/maps/EightIsland_BillysHouse/scripts.pory"
	lock
# 23 "data/maps/EightIsland_BillysHouse/scripts.pory"
	faceplayer
# 24 "data/maps/EightIsland_BillysHouse/scripts.pory"
	goto_if_unset FLAG_EIGHT_BILLY_MET, EightIsland_BillysHouse_EventScript_Billy_2
# 32 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setvar VAR_0x8004, EIGHT_LIST_RELICS
# 33 "data/maps/EightIsland_BillysHouse/scripts.pory"
	callnative EightIsland_PushHeld
# 34 "data/maps/EightIsland_BillysHouse/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq EightIsland_BillysHouse_EventScript_Billy_5
# 45 "data/maps/EightIsland_BillysHouse/scripts.pory"
	message EightIsland_BillysHouse_EventScript_Billy_Text_5
# 46 "data/maps/EightIsland_BillysHouse/scripts.pory"
	waitmessage
# 47 "data/maps/EightIsland_BillysHouse/scripts.pory"
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
# 48 "data/maps/EightIsland_BillysHouse/scripts.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq EightIsland_BillysHouse_EventScript_Billy_8
# 53 "data/maps/EightIsland_BillysHouse/scripts.pory"
	copyvar VAR_0x8008, VAR_RESULT
# 54 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setvar VAR_0x8004, FALSE
# 55 "data/maps/EightIsland_BillysHouse/scripts.pory"
	callnative EightIsland_RelicPrice
# 56 "data/maps/EightIsland_BillysHouse/scripts.pory"
	switch VAR_0x8009
# 57 "data/maps/EightIsland_BillysHouse/scripts.pory"
	case 0, EightIsland_BillysHouse_EventScript_Billy_17
# 58 "data/maps/EightIsland_BillysHouse/scripts.pory"
	case 1, EightIsland_BillysHouse_EventScript_Billy_18
# 59 "data/maps/EightIsland_BillysHouse/scripts.pory"
	case 2, EightIsland_BillysHouse_EventScript_Billy_19
# 60 "data/maps/EightIsland_BillysHouse/scripts.pory"
	case 3, EightIsland_BillysHouse_EventScript_Billy_20
# 61 "data/maps/EightIsland_BillysHouse/scripts.pory"
	case 4, EightIsland_BillysHouse_EventScript_Billy_21
# 62 "data/maps/EightIsland_BillysHouse/scripts.pory"
	case 5, EightIsland_BillysHouse_EventScript_Billy_22
# 63 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_13
EightIsland_BillysHouse_EventScript_Billy_15:
# 65 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_14, MSGBOX_YESNO
# 66 "data/maps/EightIsland_BillysHouse/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq EightIsland_BillysHouse_EventScript_Billy_25
# 71 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setvar VAR_0x8004, FALSE
# 72 "data/maps/EightIsland_BillysHouse/scripts.pory"
	callnative EightIsland_SellRelic
# 73 "data/maps/EightIsland_BillysHouse/scripts.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 74 "data/maps/EightIsland_BillysHouse/scripts.pory"
	playse SE_SHOP
# 75 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_15
# 76 "data/maps/EightIsland_BillysHouse/scripts.pory"
	call EightIsland_BillysHouse_EventScript_SetCases
# 77 "data/maps/EightIsland_BillysHouse/scripts.pory"
	special DrawWholeMapView
# 78 "data/maps/EightIsland_BillysHouse/scripts.pory"
	compare VAR_0x8005, TRUE
	goto_if_eq EightIsland_BillysHouse_EventScript_Billy_28
EightIsland_BillysHouse_EventScript_Billy_27:
# 88 "data/maps/EightIsland_BillysHouse/scripts.pory"
	release
	return

EightIsland_BillysHouse_EventScript_Billy_2:
# 25 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_0
# 26 "data/maps/EightIsland_BillysHouse/scripts.pory"
	giveitem ITEM_PEARL
# 27 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_1
# 28 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setflag FLAG_EIGHT_BILLY_MET
# 29 "data/maps/EightIsland_BillysHouse/scripts.pory"
	release
	end

EightIsland_BillysHouse_EventScript_Billy_5:
# 35 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_2
# 36 "data/maps/EightIsland_BillysHouse/scripts.pory"
	goto_if_unset FLAG_EIGHT_BILLY_PALMS, EightIsland_BillysHouse_EventScript_Billy_11
# 39 "data/maps/EightIsland_BillysHouse/scripts.pory"
	goto_if_set FLAG_EIGHT_BILLY_SET, EightIsland_BillysHouse_EventScript_Billy_12
EightIsland_BillysHouse_EventScript_Billy_10:
# 42 "data/maps/EightIsland_BillysHouse/scripts.pory"
	release
	end

EightIsland_BillysHouse_EventScript_Billy_8:
# 49 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_6
# 50 "data/maps/EightIsland_BillysHouse/scripts.pory"
	release
	end

EightIsland_BillysHouse_EventScript_Billy_11:
# 37 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_3
# 38 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setflag FLAG_EIGHT_BILLY_PALMS
	goto EightIsland_BillysHouse_EventScript_Billy_10

EightIsland_BillysHouse_EventScript_Billy_12:
# 40 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_4
	goto EightIsland_BillysHouse_EventScript_Billy_10

EightIsland_BillysHouse_EventScript_Billy_17:
# 57 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_7
	goto EightIsland_BillysHouse_EventScript_Billy_15

EightIsland_BillysHouse_EventScript_Billy_18:
# 58 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_8
	goto EightIsland_BillysHouse_EventScript_Billy_15

EightIsland_BillysHouse_EventScript_Billy_19:
# 59 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_9
	goto EightIsland_BillysHouse_EventScript_Billy_15

EightIsland_BillysHouse_EventScript_Billy_20:
# 60 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_10
	goto EightIsland_BillysHouse_EventScript_Billy_15

EightIsland_BillysHouse_EventScript_Billy_21:
# 61 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_11
	goto EightIsland_BillysHouse_EventScript_Billy_15

EightIsland_BillysHouse_EventScript_Billy_22:
# 62 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_12
	goto EightIsland_BillysHouse_EventScript_Billy_15

EightIsland_BillysHouse_EventScript_Billy_25:
# 67 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_6
# 68 "data/maps/EightIsland_BillysHouse/scripts.pory"
	release
	end

EightIsland_BillysHouse_EventScript_Billy_28:
# 79 "data/maps/EightIsland_BillysHouse/scripts.pory"
	goto_if_unset FLAG_EIGHT_BILLY_SET, EightIsland_BillysHouse_EventScript_Billy_30
# 84 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_17
# 85 "data/maps/EightIsland_BillysHouse/scripts.pory"
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto EightIsland_BillysHouse_EventScript_Billy_27

EightIsland_BillysHouse_EventScript_Billy_30:
# 80 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setflag FLAG_EIGHT_BILLY_SET
# 81 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Billy_Text_16
# 82 "data/maps/EightIsland_BillysHouse/scripts.pory"
	giveitem ITEM_GOLD_BOTTLE_CAP, 3
	goto EightIsland_BillysHouse_EventScript_Billy_27


EightIsland_BillysHouse_EventScript_Housekeeper::
# 92 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Housekeeper_Text_0, MSGBOX_NPC
	return


EightIsland_BillysHouse_EventScript_CaseLeft::
# 96 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setvar VAR_0x8004, 0
# 97 "data/maps/EightIsland_BillysHouse/scripts.pory"
	goto EightIsland_BillysHouse_EventScript_Case
	return


EightIsland_BillysHouse_EventScript_CaseRight::
# 101 "data/maps/EightIsland_BillysHouse/scripts.pory"
	setvar VAR_0x8004, 1
# 102 "data/maps/EightIsland_BillysHouse/scripts.pory"
	goto EightIsland_BillysHouse_EventScript_Case
	return


EightIsland_BillysHouse_EventScript_Case::
# 106 "data/maps/EightIsland_BillysHouse/scripts.pory"
	callnative EightIsland_CaseContents
# 107 "data/maps/EightIsland_BillysHouse/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq EightIsland_BillysHouse_EventScript_Case_2
# 111 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox gStringVar4, MSGBOX_SIGN
	return

EightIsland_BillysHouse_EventScript_Case_2:
# 108 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Case_Text_0, MSGBOX_SIGN
	end


EightIsland_BillysHouse_EventScript_Books::
# 115 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Books_Text_0, MSGBOX_SIGN
	return


EightIsland_BillysHouse_EventScript_CityBook::
# 119 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_CityBook_Text_0, MSGBOX_SIGN
	return


EightIsland_BillysHouse_EventScript_Charts::
# 123 "data/maps/EightIsland_BillysHouse/scripts.pory"
	msgbox EightIsland_BillysHouse_EventScript_Charts_Text_0, MSGBOX_SIGN
	return


EightIsland_BillysHouse_EventScript_Billy_Text_0:
# 25 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "Oh, a visitor! Please, come in. Mind the\n"
	.string "cases, because they're older than both\l"
	.string "of us put together.\p"
	.string "I'm Billy Billions. Yes, that's my real\n"
	.string "name. My parents had high hopes for me.\p"
	.string "I collect relics: coins, vases, crowns\n"
	.string "and anything else the people of the old\l"
	.string "sea city left behind.\p"
	.string "Their city is right under us, you know.\n"
	.string "It lies under the water off my beach,\l"
	.string "and it's called the Abyssal Ruins!\p"
	.string "I'm far too old to dive, but you look as\n"
	.string "if you could. Bring me anything you find,\l"
	.string "and I'll pay you handsomely.\p"
	.string "Here, take this for luck. The old people\n"
	.string "loved Pearls, and you never know what\l"
	.string "one might bring you.$"

EightIsland_BillysHouse_EventScript_Billy_Text_1:
# 27 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "One more thing. The walls down there are\n"
	.string "covered in little raised dots. That's\l"
	.string "Braille, and the old people wrote\l"
	.string "everything in it.$"

EightIsland_BillysHouse_EventScript_Billy_Text_2:
# 35 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "Have you nothing for me today? Never\n"
	.string "mind. The ruins aren't going anywhere,\l"
	.string "or at least they aren't going up.$"

EightIsland_BillysHouse_EventScript_Billy_Text_3:
# 37 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "Did you see my palm trees on the way in?\n"
	.string "I brought every one of them with me\l"
	.string "from Alola.\p"
	.string "I had them dug up, wrapped in wet sacks\n"
	.string "and shipped across the sea. The captain\l"
	.string "thought I'd lost my mind.\p"
	.string "I missed home terribly in my first\n"
	.string "winter here. Now I walk under them every\l"
	.string "morning, and the island feels a little\l"
	.string "like Alola.\p"
	.string "I still miss the warm rain and the music,\n"
	.string "though. One day I'll take you there, and\l"
	.string "you can see where they came from.$"

EightIsland_BillysHouse_EventScript_Billy_Text_4:
# 40 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "Come and see the cases whenever you\n"
	.string "like. I polish them every morning.$"

EightIsland_BillysHouse_EventScript_Billy_Text_5:
# 45 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "Oh! Have you brought me something from\n"
	.string "the ruins? Let me see!$"

EightIsland_BillysHouse_EventScript_Billy_Text_6:
# 49 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "That's fair enough. It's yours to keep.$"

EightIsland_BillysHouse_EventScript_Billy_Text_7:
# 57 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's a copper coin! They paid for their\n"
	.string "fish with these.$"

EightIsland_BillysHouse_EventScript_Billy_Text_8:
# 58 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's a silver coin! The fish must have\n"
	.string "been better that day.$"

EightIsland_BillysHouse_EventScript_Billy_Text_9:
# 59 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's a gold coin! Nobody else on the\n"
	.string "islands would make you an offer for it.\l"
	.string "I'll give you forty thousand, for the\l"
	.string "history.$"

EightIsland_BillysHouse_EventScript_Billy_Text_10:
# 60 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "There isn't a single chip on it. They\n"
	.string "kept water in these, of all things, and\l"
	.string "now they're under the sea!$"

EightIsland_BillysHouse_EventScript_Billy_Text_11:
# 61 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's a bracelet. Someone wore this\n"
	.string "every day for years.$"

EightIsland_BillysHouse_EventScript_Billy_Text_12:
# 62 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's a little Pokémon carved in stone.\n"
	.string "I'd say it's a Kabuto, so they knew it\l"
	.string "even then.$"

EightIsland_BillysHouse_EventScript_Billy_Text_13:
# 63 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "Oh my goodness. This is their king's own\n"
	.string "crown. I think I need to sit down.$"

EightIsland_BillysHouse_EventScript_Billy_Text_14:
# 65 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "I'll give you ¥{STR_VAR_2} for it. Do\n"
	.string "we have a deal?$"

EightIsland_BillysHouse_EventScript_Billy_Text_15:
# 75 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "Wonderful! It's going straight into the\n"
	.string "case.$"

EightIsland_BillysHouse_EventScript_Billy_Text_16:
# 81 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "You've brought me one of everything! My\n"
	.string "cases are full, and you've given me the\l"
	.string "whole city back.\p"
	.string "I insist that you take these. I have no\n"
	.string "use for them, and you still have a long\l"
	.string "way to go.$"

EightIsland_BillysHouse_EventScript_Billy_Text_17:
# 84 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "That's another whole set! You'll turn me\n"
	.string "into a museum yet. Please take this for\l"
	.string "your trouble.$"

EightIsland_BillysHouse_EventScript_Housekeeper_Text_0:
# 92 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "Mr. Billions bought a vase last spring.\n"
	.string "He kept it on the table for a week\l"
	.string "before he'd let me dust it.\p"
	.string "He's a dear. He just can't say no to\n"
	.string "anything old.\p"
	.string "Have you noticed the palm trees\n"
	.string "outside? He brought every one of them\l"
	.string "over from Alola when he moved here.\p"
	.string "He says they remind him of home. Some\n"
	.string "evenings he sits under them and\l"
	.string "watches the sun go down over the sea.$"

EightIsland_BillysHouse_EventScript_Case_Text_0:
# 108 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's an empty glass case. It has been\n"
	.string "polished, and it's waiting for\l"
	.string "something.$"

EightIsland_BillysHouse_EventScript_Books_Text_0:
# 115 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's a well-read book called “Reading\n"
	.string "the Dots”. Billy has underlined a lot of\l"
	.string "it, but he's understood very little.$"

EightIsland_BillysHouse_EventScript_CityBook_Text_0:
# 119 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's a book called “The City That Went\n"
	.string "Under”. It says the people of the old\l"
	.string "city chose to give their city to the\l"
	.string "sea.$"

EightIsland_BillysHouse_EventScript_Charts_Text_0:
# 123 "data/maps/EightIsland_BillysHouse/scripts.pory"
	.string "It's a book of sea charts. Someone has\n"
	.string "written “8” in pencil next to a very\l"
	.string "small dot.$"
