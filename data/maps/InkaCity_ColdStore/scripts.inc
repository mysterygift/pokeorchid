InkaCity_ColdStore_MapScripts::
# 3 "data/maps/InkaCity_ColdStore/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_ColdStore_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

InkaCity_ColdStore_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/InkaCity_ColdStore/scripts.pory"
	callnative InkaCity_DimIndoors
	return


InkaCity_ColdStore_EventScript_Frea::
# 9 "data/maps/InkaCity_ColdStore/scripts.pory"
	lock
# 10 "data/maps/InkaCity_ColdStore/scripts.pory"
	faceplayer
# 11 "data/maps/InkaCity_ColdStore/scripts.pory"
	goto_if_set FLAG_INKA_CITY_MET_FREA, InkaCity_ColdStore_EventScript_Frea_2
# 20 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Frea_Text_2
# 21 "data/maps/InkaCity_ColdStore/scripts.pory"
	goto_if_set FLAG_POWER_PLANT_SAVED, InkaCity_ColdStore_EventScript_Frea_5
# 24 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Frea_Text_4
InkaCity_ColdStore_EventScript_Frea_4:
# 26 "data/maps/InkaCity_ColdStore/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, InkaCity_ColdStore_EventScript_Frea_13
# 29 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Frea_Text_6
InkaCity_ColdStore_EventScript_Frea_12:
# 31 "data/maps/InkaCity_ColdStore/scripts.pory"
	goto_if_set FLAG_POWER_PLANT_SAVED, InkaCity_ColdStore_EventScript_Frea_17
InkaCity_ColdStore_EventScript_Frea_16:
# 35 "data/maps/InkaCity_ColdStore/scripts.pory"
	release
	return

InkaCity_ColdStore_EventScript_Frea_2:
# 12 "data/maps/InkaCity_ColdStore/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, InkaCity_ColdStore_EventScript_Frea_9
# 15 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Frea_Text_1
InkaCity_ColdStore_EventScript_Frea_8:
# 17 "data/maps/InkaCity_ColdStore/scripts.pory"
	release
	end

InkaCity_ColdStore_EventScript_Frea_5:
# 22 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Frea_Text_3
	goto InkaCity_ColdStore_EventScript_Frea_4

InkaCity_ColdStore_EventScript_Frea_9:
# 13 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Frea_Text_0
	goto InkaCity_ColdStore_EventScript_Frea_8

InkaCity_ColdStore_EventScript_Frea_13:
# 27 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Frea_Text_5
	goto InkaCity_ColdStore_EventScript_Frea_12

InkaCity_ColdStore_EventScript_Frea_17:
# 32 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Frea_Text_7
# 33 "data/maps/InkaCity_ColdStore/scripts.pory"
	setflag FLAG_INKA_CITY_MET_FREA
	goto InkaCity_ColdStore_EventScript_Frea_16


InkaCity_ColdStore_EventScript_Avalugg::
# 39 "data/maps/InkaCity_ColdStore/scripts.pory"
	lock
# 40 "data/maps/InkaCity_ColdStore/scripts.pory"
	playmoncry SPECIES_AVALUGG, CRY_MODE_NORMAL
# 41 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Avalugg_Text_0
# 42 "data/maps/InkaCity_ColdStore/scripts.pory"
	waitmoncry
# 43 "data/maps/InkaCity_ColdStore/scripts.pory"
	release
	return


InkaCity_ColdStore_EventScript_Walrein::
# 47 "data/maps/InkaCity_ColdStore/scripts.pory"
	lock
# 48 "data/maps/InkaCity_ColdStore/scripts.pory"
	playmoncry SPECIES_WALREIN, CRY_MODE_NORMAL
# 49 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Walrein_Text_0
# 50 "data/maps/InkaCity_ColdStore/scripts.pory"
	waitmoncry
# 51 "data/maps/InkaCity_ColdStore/scripts.pory"
	release
	return


InkaCity_ColdStore_EventScript_Vanilluxe::
# 55 "data/maps/InkaCity_ColdStore/scripts.pory"
	lock
# 56 "data/maps/InkaCity_ColdStore/scripts.pory"
	playmoncry SPECIES_VANILLUXE, CRY_MODE_NORMAL
# 57 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Vanilluxe_Text_0
# 58 "data/maps/InkaCity_ColdStore/scripts.pory"
	waitmoncry
# 59 "data/maps/InkaCity_ColdStore/scripts.pory"
	release
	return


InkaCity_ColdStore_EventScript_Pinguin::
# 63 "data/maps/InkaCity_ColdStore/scripts.pory"
	lock
# 64 "data/maps/InkaCity_ColdStore/scripts.pory"
	playmoncry SPECIES_PINGUIN, CRY_MODE_NORMAL
# 65 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Pinguin_Text_0
# 66 "data/maps/InkaCity_ColdStore/scripts.pory"
	waitmoncry
# 67 "data/maps/InkaCity_ColdStore/scripts.pory"
	release
	return


InkaCity_ColdStore_EventScript_Weavile::
# 71 "data/maps/InkaCity_ColdStore/scripts.pory"
	lock
# 72 "data/maps/InkaCity_ColdStore/scripts.pory"
	playmoncry SPECIES_WEAVILE, CRY_MODE_NORMAL
# 73 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Weavile_Text_0
# 74 "data/maps/InkaCity_ColdStore/scripts.pory"
	waitmoncry
# 75 "data/maps/InkaCity_ColdStore/scripts.pory"
	release
	return


InkaCity_ColdStore_EventScript_Sneasel::
# 79 "data/maps/InkaCity_ColdStore/scripts.pory"
	lock
# 80 "data/maps/InkaCity_ColdStore/scripts.pory"
	playmoncry SPECIES_SNEASEL, CRY_MODE_NORMAL
# 81 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Sneasel_Text_0
# 82 "data/maps/InkaCity_ColdStore/scripts.pory"
	waitmoncry
# 83 "data/maps/InkaCity_ColdStore/scripts.pory"
	release
	return


InkaCity_ColdStore_EventScript_Worker1::
# 87 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Worker1_Text_0, MSGBOX_NPC
	return


InkaCity_ColdStore_EventScript_Worker2::
# 91 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Worker2_Text_0, MSGBOX_NPC
	return


InkaCity_ColdStore_EventScript_Console::
# 95 "data/maps/InkaCity_ColdStore/scripts.pory"
	msgbox InkaCity_ColdStore_EventScript_Console_Text_0, MSGBOX_SIGN
	return


InkaCity_ColdStore_EventScript_Frea_Text_0:
# 13 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Frea: I felt the floor shake from here.\n"
	.string "Nobody's hurt? Good. Then go and stand\l"
	.string "outside for a minute.\p"
	.string "You'll see why.$"

InkaCity_ColdStore_EventScript_Frea_Text_1:
# 15 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Frea: The road east, past Marlin Co. It\n"
	.string "had no permit. Go and see why.\p"
	.string "If you're not carrying a crate, you're in\n"
	.string "the way of one.$"

InkaCity_ColdStore_EventScript_Frea_Text_2:
# 20 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Frea: Door, please. You're letting the\n"
	.string "warm in.$"

InkaCity_ColdStore_EventScript_Frea_Text_3:
# 22 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Frea: Tosa got its lights back. We\n"
	.string "didn't. No power, no fridges. So we are\l"
	.string "the fridges.$"

InkaCity_ColdStore_EventScript_Frea_Text_4:
# 24 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Frea: The lights went, all over Tosa. No\n"
	.string "power, no fridges. So we are the fridges.$"

InkaCity_ColdStore_EventScript_Frea_Text_5:
# 27 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Frea: Every crate of imported food\n"
	.string "comes through here. If this lot spoils,\l"
	.string "the whole region goes short by the\l"
	.string "weekend.\p"
	.string "You've got my Badge, so you know how I\n"
	.string "like things done. Carry on.$"

InkaCity_ColdStore_EventScript_Frea_Text_6:
# 29 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Frea: Every crate of imported food\n"
	.string "comes through here. If this lot spoils,\l"
	.string "the whole region goes short by the\l"
	.string "weekend. The Gym can wait.$"

InkaCity_ColdStore_EventScript_Frea_Text_7:
# 32 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Frea: That road east had no permit. I\n"
	.string "checked. Go and see why.$"

InkaCity_ColdStore_EventScript_Avalugg_Text_0:
# 41 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Avalugg is lying very still, on purpose.$"

InkaCity_ColdStore_EventScript_Walrein_Text_0:
# 49 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Walrein breathes out. The fish get a\n"
	.string "fresh coat of frost.$"

InkaCity_ColdStore_EventScript_Vanilluxe_Text_0:
# 57 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "One half of Vanilluxe is blowing snow.\n"
	.string "The other half is having a rest.$"

InkaCity_ColdStore_EventScript_Pinguin_Text_0:
# 65 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Pinguin is counting the crates. It\n"
	.string "starts again whenever you look at it.$"

InkaCity_ColdStore_EventScript_Weavile_Text_0:
# 73 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Weavile points at a crate, and then at\n"
	.string "where the crate should be.$"

InkaCity_ColdStore_EventScript_Sneasel_Text_0:
# 81 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Sneasel is sharpening its claws on a\n"
	.string "block of ice. The shavings go on the\l"
	.string "fish.$"

InkaCity_ColdStore_EventScript_Worker1_Text_0:
# 87 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "I've got two jumpers on, and I've still\n"
	.string "never been so cold. Nor has the fish.\l"
	.string "That's the main thing.$"

InkaCity_ColdStore_EventScript_Worker2_Text_0:
# 91 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "Eggs, Moomoo Milk, rice, half a ton of\n"
	.string "prawns… It's all somebody's dinner.\l"
	.string "We're not losing any of it.$"

InkaCity_ColdStore_EventScript_Console_Text_0:
# 95 "data/maps/InkaCity_ColdStore/scripts.pory"
	.string "The thermostat's dead. Somebody has\n"
	.string "taped a thermometer to it, and a note:\l"
	.string "“If this says 5, RUN.”\p"
	.string "It says 2.$"
