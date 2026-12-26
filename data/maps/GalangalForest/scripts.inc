GalangalForest_MapScripts::
# 2 "data/maps/GalangalForest/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, GalangalForest_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

GalangalForest_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/GalangalForest/scripts.pory"
	goto_if_unset FLAG_GALANGAL_BERRIES_PLANTED, GalangalForest_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

GalangalForest_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/GalangalForest/scripts.pory"
	setberrytree BERRY_TREE_GALANGAL_1, BERRY_ID_RAWST, BERRY_STAGE_BERRIES
# 5 "data/maps/GalangalForest/scripts.pory"
	setberrytree BERRY_TREE_GALANGAL_2, BERRY_ID_PECHA, BERRY_STAGE_BERRIES
# 6 "data/maps/GalangalForest/scripts.pory"
	setberrytree BERRY_TREE_GALANGAL_3, BERRY_ID_CHESTO, BERRY_STAGE_BERRIES
# 7 "data/maps/GalangalForest/scripts.pory"
	setflag FLAG_GALANGAL_BERRIES_PLANTED
	return


GalangalForest_EventScript_Apothecary::
# 14 "data/maps/GalangalForest/scripts.pory"
	lock
# 15 "data/maps/GalangalForest/scripts.pory"
	faceplayer
# 16 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Apothecary_Text_0
# 17 "data/maps/GalangalForest/scripts.pory"
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, GalangalForest_EventScript_Apothecary_Text_1, GalangalForest_EventScript_Apothecary_Text_2, GalangalForest_EventScript_Apothecary_Text_3, GalangalForest_EventScript_Apothecary_Text_4, GalangalForest_EventScript_Apothecary_Text_5
# 18 "data/maps/GalangalForest/scripts.pory"
	switch VAR_RESULT
# 19 "data/maps/GalangalForest/scripts.pory"
	case 0, GalangalForest_EventScript_Apothecary_3
# 23 "data/maps/GalangalForest/scripts.pory"
	case 1, GalangalForest_EventScript_Apothecary_4
# 27 "data/maps/GalangalForest/scripts.pory"
	case 2, GalangalForest_EventScript_Apothecary_5
# 31 "data/maps/GalangalForest/scripts.pory"
	case 3, GalangalForest_EventScript_Apothecary_6
# 36 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Apothecary_Text_6
# 37 "data/maps/GalangalForest/scripts.pory"
	release
	end

GalangalForest_EventScript_Apothecary_1:
# 40 "data/maps/GalangalForest/scripts.pory"
	checkitem VAR_0x8004
# 41 "data/maps/GalangalForest/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq GalangalForest_EventScript_Apothecary_9
# 47 "data/maps/GalangalForest/scripts.pory"
	checkitemspace VAR_0x8005, VAR_0x8006
# 48 "data/maps/GalangalForest/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq GalangalForest_EventScript_Apothecary_12
# 53 "data/maps/GalangalForest/scripts.pory"
	removeitem VAR_0x8004
# 54 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Apothecary_Text_9
# 55 "data/maps/GalangalForest/scripts.pory"
	giveitem VAR_0x8005, VAR_0x8006
# 56 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Apothecary_Text_10
# 57 "data/maps/GalangalForest/scripts.pory"
	release
	return

GalangalForest_EventScript_Apothecary_3:
# 20 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8004, ITEM_ENERGY_POWDER
# 21 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8005, ITEM_SUPER_POTION
# 22 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8006, 1
	goto GalangalForest_EventScript_Apothecary_1

GalangalForest_EventScript_Apothecary_4:
# 24 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8004, ITEM_ENERGY_ROOT
# 25 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8005, ITEM_HYPER_POTION
# 26 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8006, 1
	goto GalangalForest_EventScript_Apothecary_1

GalangalForest_EventScript_Apothecary_5:
# 28 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8004, ITEM_HEAL_POWDER
# 29 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8005, ITEM_FULL_HEAL
# 30 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8006, 1
	goto GalangalForest_EventScript_Apothecary_1

GalangalForest_EventScript_Apothecary_6:
# 32 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8004, ITEM_REVIVAL_HERB
# 33 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8005, ITEM_REVIVE
# 34 "data/maps/GalangalForest/scripts.pory"
	setvar VAR_0x8006, 2
	goto GalangalForest_EventScript_Apothecary_1

GalangalForest_EventScript_Apothecary_9:
# 42 "data/maps/GalangalForest/scripts.pory"
	bufferitemname STR_VAR_1, VAR_0x8004
# 43 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Apothecary_Text_7
# 44 "data/maps/GalangalForest/scripts.pory"
	release
	end

GalangalForest_EventScript_Apothecary_12:
# 49 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Apothecary_Text_8
# 50 "data/maps/GalangalForest/scripts.pory"
	release
	end


GalangalForest_EventScript_Nurse::
# 61 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Nurse_Text_0, MSGBOX_NPC
	return


GalangalForest_EventScript_Gatherer::
# 65 "data/maps/GalangalForest/scripts.pory"
	lock
# 66 "data/maps/GalangalForest/scripts.pory"
	faceplayer
# 67 "data/maps/GalangalForest/scripts.pory"
	goto_if_set FLAG_DAILY_GALANGAL_HEAL_POWDER, GalangalForest_EventScript_Gatherer_2
# 72 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Gatherer_Text_1
# 73 "data/maps/GalangalForest/scripts.pory"
	giveitem ITEM_HEAL_POWDER
# 74 "data/maps/GalangalForest/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq GalangalForest_EventScript_Gatherer_5
GalangalForest_EventScript_Gatherer_4:
# 78 "data/maps/GalangalForest/scripts.pory"
	release
	return

GalangalForest_EventScript_Gatherer_2:
# 68 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Gatherer_Text_0
# 69 "data/maps/GalangalForest/scripts.pory"
	release
	end

GalangalForest_EventScript_Gatherer_5:
# 75 "data/maps/GalangalForest/scripts.pory"
	setflag FLAG_DAILY_GALANGAL_HEAL_POWDER
# 76 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Gatherer_Text_2
	goto GalangalForest_EventScript_Gatherer_4


GalangalForest_EventScript_MeiLan::
# 82 "data/maps/GalangalForest/scripts.pory"
	trainerbattle_single TRAINER_MEI_LAN_GALANGAL, GalangalForest_Text_MeiLanIntro, GalangalForest_Text_MeiLanDefeat
# 83 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_MeiLan_Text_0, MSGBOX_AUTOCLOSE
	end


GalangalForest_EventScript_Siti::
# 96 "data/maps/GalangalForest/scripts.pory"
	trainerbattle_single TRAINER_SITI_GALANGAL, GalangalForest_Text_SitiIntro, GalangalForest_Text_SitiDefeat
# 97 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Siti_Text_0, MSGBOX_AUTOCLOSE
	end


GalangalForest_EventScript_Priya::
# 110 "data/maps/GalangalForest/scripts.pory"
	trainerbattle_single TRAINER_PRIYA_GALANGAL, GalangalForest_Text_PriyaIntro, GalangalForest_Text_PriyaDefeat
# 111 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Priya_Text_0, MSGBOX_AUTOCLOSE
	end


GalangalForest_EventScript_Hana::
# 124 "data/maps/GalangalForest/scripts.pory"
	trainerbattle_single TRAINER_HANA_GALANGAL, GalangalForest_Text_HanaIntro, GalangalForest_Text_HanaDefeat
# 125 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Hana_Text_0, MSGBOX_AUTOCLOSE
	end


GalangalForest_EventScript_WeiJie::
# 138 "data/maps/GalangalForest/scripts.pory"
	trainerbattle_single TRAINER_WEI_JIE_GALANGAL, GalangalForest_Text_WeiJieIntro, GalangalForest_Text_WeiJieDefeat
# 139 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_WeiJie_Text_0, MSGBOX_AUTOCLOSE
	end


GalangalForest_EventScript_Halimah::
# 152 "data/maps/GalangalForest/scripts.pory"
	trainerbattle_single TRAINER_HALIMAH_GALANGAL, GalangalForest_Text_HalimahIntro, GalangalForest_Text_HalimahDefeat
# 153 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Halimah_Text_0, MSGBOX_AUTOCLOSE
	end


GalangalForest_EventScript_Route1::
# 168 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Route1_Text_0, MSGBOX_NPC
	return


GalangalForest_EventScript_Route2::
# 172 "data/maps/GalangalForest/scripts.pory"
	msgbox GalangalForest_EventScript_Route2_Text_0, MSGBOX_NPC
	return


GalangalForest_EventScript_Apothecary_Text_0:
# 16 "data/maps/GalangalForest/scripts.pory"
	.string "I'm Ama. I've made medicine from this\n"
	.string "forest's roots for fifty years.\p"
	.string "Bring me a root and I'll make you\n"
	.string "something better. Which one have you\l"
	.string "got?$"

GalangalForest_EventScript_Apothecary_Text_1:
# 17 "data/maps/GalangalForest/scripts.pory"
	.string "Energy Powder$"

GalangalForest_EventScript_Apothecary_Text_2:
# 17 "data/maps/GalangalForest/scripts.pory"
	.string "Energy Root$"

GalangalForest_EventScript_Apothecary_Text_3:
# 17 "data/maps/GalangalForest/scripts.pory"
	.string "Heal Powder$"

GalangalForest_EventScript_Apothecary_Text_4:
# 17 "data/maps/GalangalForest/scripts.pory"
	.string "Revival Herb$"

GalangalForest_EventScript_Apothecary_Text_5:
# 17 "data/maps/GalangalForest/scripts.pory"
	.string "Nothing today$"

GalangalForest_EventScript_Apothecary_Text_6:
# 36 "data/maps/GalangalForest/scripts.pory"
	.string "Come back when your Bag smells of\n"
	.string "roots, dear.$"

GalangalForest_EventScript_Apothecary_Text_7:
# 43 "data/maps/GalangalForest/scripts.pory"
	.string "You've no {STR_VAR_1} on you. They\n"
	.string "grow all over this forest, if you look.$"

GalangalForest_EventScript_Apothecary_Text_8:
# 49 "data/maps/GalangalForest/scripts.pory"
	.string "Your Bag's too full to carry it. Make\n"
	.string "some room first.$"

GalangalForest_EventScript_Apothecary_Text_9:
# 54 "data/maps/GalangalForest/scripts.pory"
	.string "Grind it, steep it, strain it... There!$"

GalangalForest_EventScript_Apothecary_Text_10:
# 56 "data/maps/GalangalForest/scripts.pory"
	.string "Bitter roots make the best medicine.\n"
	.string "Always have.$"

GalangalForest_EventScript_Nurse_Text_0:
# 61 "data/maps/GalangalForest/scripts.pory"
	.string "I'm from the Pokémon Centre at\n"
	.string "Challenger Gate. Before the League\l"
	.string "season we gather galangal for the\l"
	.string "Centre's tea.\p"
	.string "Every Trainer on the Trail comes\n"
	.string "through us first, and they all arrive\l"
	.string "exhausted.$"

GalangalForest_EventScript_Gatherer_Text_0:
# 68 "data/maps/GalangalForest/scripts.pory"
	.string "That's all I've dried today. Come back\n"
	.string "tomorrow and there'll be more.$"

GalangalForest_EventScript_Gatherer_Text_1:
# 72 "data/maps/GalangalForest/scripts.pory"
	.string "I dig roots here every morning and dry\n"
	.string "them by the tent. Here, take a bag of\l"
	.string "powder.$"

GalangalForest_EventScript_Gatherer_Text_2:
# 76 "data/maps/GalangalForest/scripts.pory"
	.string "It's bitter, so your Pokémon won't\n"
	.string "thank you. But it'll cure what ails them.$"

GalangalForest_EventScript_MeiLan_Text_0:
# 83 "data/maps/GalangalForest/scripts.pory"
	.string "Galangal settles a Pokémon's stomach.\n"
	.string "My Roselia won't battle without a sniff\l"
	.string "of it first.$"

GalangalForest_EventScript_Siti_Text_0:
# 97 "data/maps/GalangalForest/scripts.pory"
	.string "Nan says the bitter roots are the ones\n"
	.string "that work. She's never wrong.$"

GalangalForest_EventScript_Priya_Text_0:
# 111 "data/maps/GalangalForest/scripts.pory"
	.string "Comfey's flowers keep longer than any I\n"
	.string "pick. I've no idea how it does it.$"

GalangalForest_EventScript_Hana_Text_0:
# 125 "data/maps/GalangalForest/scripts.pory"
	.string "Pull a root and leave its runners in the\n"
	.string "ground, and it's back by next season.$"

GalangalForest_EventScript_WeiJie_Text_0:
# 139 "data/maps/GalangalForest/scripts.pory"
	.string "Old folk boil Parasect's cast-off\n"
	.string "mushroom caps into a tonic. Don't try it.\l"
	.string "Trust me.$"

GalangalForest_EventScript_Halimah_Text_0:
# 153 "data/maps/GalangalForest/scripts.pory"
	.string "Revival Herb tastes awful, but a\n"
	.string "fainted Pokémon wakes up for it.\l"
	.string "Bitterness is half the cure.$"

GalangalForest_EventScript_Route1_Text_0:
# 168 "data/maps/GalangalForest/scripts.pory"
	.string "Galangal Forest is full of medicinal\n"
	.string "plants. My grandmother made all her\l"
	.string "remedies from what grows here.$"

GalangalForest_EventScript_Route2_Text_0:
# 172 "data/maps/GalangalForest/scripts.pory"
	.string "Shh! I'm stalking a rare Bug Pokémon.\n"
	.string "It's hiding in the galangal.$"

GalangalForest_Text_MeiLanIntro::
# 87 "data/maps/GalangalForest/scripts.pory"
	.string "Smell that? Galangal, crushed\n"
	.string "underfoot. It's the best smell in Tosa.$"

GalangalForest_Text_MeiLanDefeat::
# 91 "data/maps/GalangalForest/scripts.pory"
	.string "Oh! You've knocked the scent right out\n"
	.string "of me.$"

GalangalForest_Text_SitiIntro::
# 101 "data/maps/GalangalForest/scripts.pory"
	.string "I came to pick roots for my nan, but a\n"
	.string "battle's more fun!$"

GalangalForest_Text_SitiDefeat::
# 105 "data/maps/GalangalForest/scripts.pory"
	.string "Aiyoh, I should've stuck to the roots.$"

GalangalForest_Text_PriyaIntro::
# 115 "data/maps/GalangalForest/scripts.pory"
	.string "The Centre's nurse buys my flowers for\n"
	.string "her calming tea. Want to see why?$"

GalangalForest_Text_PriyaDefeat::
# 119 "data/maps/GalangalForest/scripts.pory"
	.string "Well, that was anything but calming.$"

GalangalForest_Text_HanaIntro::
# 129 "data/maps/GalangalForest/scripts.pory"
	.string "The Rangers keep an eye on this wood.\n"
	.string "Dig what you need, but leave the rest\l"
	.string "growing.$"

GalangalForest_Text_HanaDefeat::
# 133 "data/maps/GalangalForest/scripts.pory"
	.string "You've a light touch. The wood likes\n"
	.string "that.$"

GalangalForest_Text_WeiJieIntro::
# 143 "data/maps/GalangalForest/scripts.pory"
	.string "Parasect's mushroom is medicine too,\n"
	.string "you know. Want a closer look?$"

GalangalForest_Text_WeiJieDefeat::
# 147 "data/maps/GalangalForest/scripts.pory"
	.string "My Bugs need a lie-down.$"

GalangalForest_Text_HalimahIntro::
# 157 "data/maps/GalangalForest/scripts.pory"
	.string "I learnt every remedy in this forest\n"
	.string "from my mother. Let me teach you one\l"
	.string "more lesson.$"

GalangalForest_Text_HalimahDefeat::
# 161 "data/maps/GalangalForest/scripts.pory"
	.string "Hah! The pupil teaches the teacher.$"
