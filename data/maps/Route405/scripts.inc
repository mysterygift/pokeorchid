Route405_MapScripts::
	.byte 0


Route405_EventScript_Sign::
# 4 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route405_EventScript_SignSouth::
# 8 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_SignSouth_Text_0, MSGBOX_SIGN
	return


Route405_EventScript_SignWood::
# 12 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_SignWood_Text_0, MSGBOX_SIGN
	return


Route405_EventScript_Npc1::
# 16 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route405_EventScript_Well::
# 20 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_Well_Text_0, MSGBOX_SIGN
	return


Route405_EventScript_Miltank::
# 24 "data/maps/Route405/scripts.pory"
	lock
# 25 "data/maps/Route405/scripts.pory"
	faceplayer
# 26 "data/maps/Route405/scripts.pory"
	waitse
# 27 "data/maps/Route405/scripts.pory"
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
# 28 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_Miltank_Text_0
# 29 "data/maps/Route405/scripts.pory"
	waitmoncry
# 30 "data/maps/Route405/scripts.pory"
	release
	return


Route405_EventScript_Tauros::
# 34 "data/maps/Route405/scripts.pory"
	lock
# 35 "data/maps/Route405/scripts.pory"
	faceplayer
# 36 "data/maps/Route405/scripts.pory"
	waitse
# 37 "data/maps/Route405/scripts.pory"
	playmoncry SPECIES_TAUROS, CRY_MODE_NORMAL
# 38 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_Tauros_Text_0
# 39 "data/maps/Route405/scripts.pory"
	waitmoncry
# 40 "data/maps/Route405/scripts.pory"
	release
	return


Route405_EventScript_Bouffalant::
# 44 "data/maps/Route405/scripts.pory"
	lock
# 45 "data/maps/Route405/scripts.pory"
	faceplayer
# 46 "data/maps/Route405/scripts.pory"
	waitse
# 47 "data/maps/Route405/scripts.pory"
	playmoncry SPECIES_BOUFFALANT, CRY_MODE_NORMAL
# 48 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_Bouffalant_Text_0
# 49 "data/maps/Route405/scripts.pory"
	waitmoncry
# 50 "data/maps/Route405/scripts.pory"
	release
	return


Route405_EventScript_HoneySeller::
# 54 "data/maps/Route405/scripts.pory"
	lock
# 55 "data/maps/Route405/scripts.pory"
	faceplayer
# 56 "data/maps/Route405/scripts.pory"
	message Route405_EventScript_HoneySeller_Text_0
# 57 "data/maps/Route405/scripts.pory"
	waitmessage
# 58 "data/maps/Route405/scripts.pory"
	pokemart Route405_Mart_Honey
# 59 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_HoneySeller_Text_1
# 60 "data/maps/Route405/scripts.pory"
	release
	return


	.align 2
# 63 "data/maps/Route405/scripts.pory"
Route405_Mart_Honey:
# 64 "data/maps/Route405/scripts.pory"
	.2byte ITEM_HONEY
# 65 "data/maps/Route405/scripts.pory"
	.2byte ITEM_MOOMOO_MILK
# 66 "data/maps/Route405/scripts.pory"
	.2byte ITEM_ENERGY_ROOT
# 67 "data/maps/Route405/scripts.pory"
	.2byte ITEM_REVIVAL_HERB
	.2byte ITEM_NONE

Route405_EventScript_HoneyTree::
# 72 "data/maps/Route405/scripts.pory"
	lockall
	checkitem ITEM_HONEY
# 0 "data/maps/Route405/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq Route405_EventScript_HoneyTree_2
# 78 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_HoneyTree_Text_1, MSGBOX_YESNO
# 79 "data/maps/Route405/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq Route405_EventScript_HoneyTree_5
# 83 "data/maps/Route405/scripts.pory"
	removeitem ITEM_HONEY
# 84 "data/maps/Route405/scripts.pory"
	playse SE_M_LICK
# 85 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_HoneyTree_Text_2
# 86 "data/maps/Route405/scripts.pory"
	delay 40
# 87 "data/maps/Route405/scripts.pory"
	playse SE_M_SAND_ATTACK
# 88 "data/maps/Route405/scripts.pory"
	waitse
# 89 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_HoneyTree_Text_3
# 90 "data/maps/Route405/scripts.pory"
	closemessage
# 91 "data/maps/Route405/scripts.pory"
	random 10
# 92 "data/maps/Route405/scripts.pory"
	switch VAR_RESULT
# 93 "data/maps/Route405/scripts.pory"
	case 0, Route405_EventScript_HoneyTree_9
# 94 "data/maps/Route405/scripts.pory"
	case 1, Route405_EventScript_HoneyTree_9
# 95 "data/maps/Route405/scripts.pory"
	case 2, Route405_EventScript_HoneyTree_9
# 96 "data/maps/Route405/scripts.pory"
	case 3, Route405_EventScript_HoneyTree_10
# 97 "data/maps/Route405/scripts.pory"
	case 4, Route405_EventScript_HoneyTree_10
# 98 "data/maps/Route405/scripts.pory"
	case 5, Route405_EventScript_HoneyTree_11
# 99 "data/maps/Route405/scripts.pory"
	case 6, Route405_EventScript_HoneyTree_11
# 100 "data/maps/Route405/scripts.pory"
	case 7, Route405_EventScript_HoneyTree_12
# 101 "data/maps/Route405/scripts.pory"
	case 8, Route405_EventScript_HoneyTree_12
# 102 "data/maps/Route405/scripts.pory"
	case 9, Route405_EventScript_HoneyTree_13
Route405_EventScript_HoneyTree_7:
# 104 "data/maps/Route405/scripts.pory"
	dowildbattle
# 105 "data/maps/Route405/scripts.pory"
	releaseall
	return

Route405_EventScript_HoneyTree_2:
# 74 "data/maps/Route405/scripts.pory"
	msgbox Route405_EventScript_HoneyTree_Text_0
# 75 "data/maps/Route405/scripts.pory"
	releaseall
	end

Route405_EventScript_HoneyTree_5:
# 80 "data/maps/Route405/scripts.pory"
	releaseall
	end

Route405_EventScript_HoneyTree_9:
# 95 "data/maps/Route405/scripts.pory"
	setwildbattle SPECIES_COMBEE, 62
	goto Route405_EventScript_HoneyTree_7

Route405_EventScript_HoneyTree_10:
# 97 "data/maps/Route405/scripts.pory"
	setwildbattle SPECIES_AMBIPOM, 63
	goto Route405_EventScript_HoneyTree_7

Route405_EventScript_HoneyTree_11:
# 99 "data/maps/Route405/scripts.pory"
	setwildbattle SPECIES_HERACROSS, 64
	goto Route405_EventScript_HoneyTree_7

Route405_EventScript_HoneyTree_12:
# 101 "data/maps/Route405/scripts.pory"
	setwildbattle SPECIES_VESPIQUEN, 64
	goto Route405_EventScript_HoneyTree_7

Route405_EventScript_HoneyTree_13:
# 102 "data/maps/Route405/scripts.pory"
	setwildbattle SPECIES_SNORLAX, 65
	goto Route405_EventScript_HoneyTree_7


Route405_EventScript_Odd::
# 109 "data/maps/Route405/scripts.pory"
	trainerbattle_single TRAINER_ODD, Route405_Text_OddIntro, Route405_Text_OddDefeat
# 110 "data/maps/Route405/scripts.pory"
	msgbox Route405_Text_OddPost, MSGBOX_AUTOCLOSE
	return


Route405_EventScript_Liv::
# 126 "data/maps/Route405/scripts.pory"
	trainerbattle_single TRAINER_LIV, Route405_Text_LivIntro, Route405_Text_LivDefeat
# 127 "data/maps/Route405/scripts.pory"
	msgbox Route405_Text_LivPost, MSGBOX_AUTOCLOSE
	return


Route405_EventScript_Sindre::
# 143 "data/maps/Route405/scripts.pory"
	trainerbattle_single TRAINER_SINDRE, Route405_Text_SindreIntro, Route405_Text_SindreDefeat
# 144 "data/maps/Route405/scripts.pory"
	msgbox Route405_Text_SindrePost, MSGBOX_AUTOCLOSE
	return


Route405_EventScript_Karsten::
# 160 "data/maps/Route405/scripts.pory"
	trainerbattle_single TRAINER_KARSTEN, Route405_Text_KarstenIntro, Route405_Text_KarstenDefeat
# 161 "data/maps/Route405/scripts.pory"
	msgbox Route405_Text_KarstenPost, MSGBOX_AUTOCLOSE
	return


Route405_EventScript_Sign_Text_0:
# 4 "data/maps/Route405/scripts.pory"
	.string "Route 405\p"
	.string "North: Route 404. South: Ube City, a\n"
	.string "long way down.$"

Route405_EventScript_SignSouth_Text_0:
# 8 "data/maps/Route405/scripts.pory"
	.string "Route 405\p"
	.string "South: Ube City. North: ranch land. Shut\n"
	.string "the gates behind you, if you can find\l"
	.string "one.$"

Route405_EventScript_SignWood_Text_0:
# 12 "data/maps/Route405/scripts.pory"
	.string "Rimba Wood\p"
	.string "Don't go in alone.$"

Route405_EventScript_Npc1_Text_0:
# 16 "data/maps/Route405/scripts.pory"
	.string "Ube City is just south of here,\n"
	.string "Outsider. It's the only city in Tiksi.\l"
	.string "Silph Co. even has an office there!$"

Route405_EventScript_Well_Text_0:
# 20 "data/maps/Route405/scripts.pory"
	.string "A well. A long way down, something\n"
	.string "glitters. It might be water.$"

Route405_EventScript_Miltank_Text_0:
# 28 "data/maps/Route405/scripts.pory"
	.string "Miltank: Moooh.$"

Route405_EventScript_Tauros_Text_0:
# 38 "data/maps/Route405/scripts.pory"
	.string "Tauros: Brrmph!$"

Route405_EventScript_Bouffalant_Text_0:
# 48 "data/maps/Route405/scripts.pory"
	.string "Bouffalant is thinking about charging.\n"
	.string "It thinks for a long time, and then it\l"
	.string "eats some grass.$"

Route405_EventScript_HoneySeller_Text_0:
# 56 "data/maps/Route405/scripts.pory"
	.string "See the trees with gold running down\n"
	.string "them, Outsider? Put honey on one and\l"
	.string "stand back. You never know who'll come\l"
	.string "down for it.\p"
	.string "I keep bees, so I keep honey. Would you\n"
	.string "like some?$"

Route405_EventScript_HoneySeller_Text_1:
# 59 "data/maps/Route405/scripts.pory"
	.string "The big one in the far south once had a\n"
	.string "Snorlax in it. Don't ask me how.$"

Route405_EventScript_HoneyTree_Text_0:
# 74 "data/maps/Route405/scripts.pory"
	.string "Sweet golden sap is running down the\n"
	.string "bark. Something up there likes sweet\l"
	.string "things.$"

Route405_EventScript_HoneyTree_Text_1:
# 78 "data/maps/Route405/scripts.pory"
	.string "Sweet golden sap is running down the\n"
	.string "bark. Would you like to spread some\l"
	.string "Honey on it?$"

Route405_EventScript_HoneyTree_Text_2:
# 85 "data/maps/Route405/scripts.pory"
	.string "You spread the Honey on the tree…$"

Route405_EventScript_HoneyTree_Text_3:
# 89 "data/maps/Route405/scripts.pory"
	.string "Something's coming down!$"

Route405_Text_OddIntro::
# 113 "data/maps/Route405/scripts.pory"
	.string "Mind where you step, Outsider. And mind\n"
	.string "what's behind you!$"

Route405_Text_OddDefeat::
# 117 "data/maps/Route405/scripts.pory"
	.string "They've gone soft. I've gone soft.$"

Route405_Text_OddPost::
# 121 "data/maps/Route405/scripts.pory"
	.string "You never own cattle. You only follow\n"
	.string "them somewhere worse.$"

Route405_Text_LivIntro::
# 130 "data/maps/Route405/scripts.pory"
	.string "That fence was standing this morning.\n"
	.string "Was it you, Outsider? Never mind.\l"
	.string "Somebody's paying for it.$"

Route405_Text_LivDefeat::
# 134 "data/maps/Route405/scripts.pory"
	.string "All right. It was the wind.$"

Route405_Text_LivPost::
# 138 "data/maps/Route405/scripts.pory"
	.string "The bees mend faster than I do. If you\n"
	.string "want to see what lives in the sap trees,\l"
	.string "bring honey.$"

Route405_Text_SindreIntro::
# 147 "data/maps/Route405/scripts.pory"
	.string "I've a question for you, Outsider. Are\n"
	.string "you going into Rimba Wood alone? Wrong\l"
	.string "answer, whatever it is.$"

Route405_Text_SindreDefeat::
# 151 "data/maps/Route405/scripts.pory"
	.string "Maybe you could.$"

Route405_Text_SindrePost::
# 155 "data/maps/Route405/scripts.pory"
	.string "Nobody goes into the wood alone.\n"
	.string "Somebody in there will walk with you, if\l"
	.string "you ask.$"

Route405_Text_KarstenIntro::
# 164 "data/maps/Route405/scripts.pory"
	.string "City people walk as far as this well,\n"
	.string "take a photo and go home, Outsider. I\l"
	.string "check whether they can go any further.$"

Route405_Text_KarstenDefeat::
# 168 "data/maps/Route405/scripts.pory"
	.string "You can go further.$"

Route405_Text_KarstenPost::
# 172 "data/maps/Route405/scripts.pory"
	.string "Ube's just down there. You'll smell the\n"
	.string "fish market before you see it.$"
