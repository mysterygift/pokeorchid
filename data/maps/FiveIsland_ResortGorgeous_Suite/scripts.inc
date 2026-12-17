FiveIsland_ResortGorgeous_Suite_MapScripts::
# 3 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_ResortGorgeous_Suite_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FiveIsland_ResortGorgeous_Suite_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	checktrainerflag TRAINER_JURAN_CASINO_LEE
	goto_if 1, FiveIsland_ResortGorgeous_Suite_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
FiveIsland_ResortGorgeous_Suite_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	setflag FLAG_TEMP_11
	return

FiveIsland_ResortGorgeous_Suite_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	setflag FLAG_TEMP_12
	return

FiveIsland_ResortGorgeous_Suite_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 5 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, FiveIsland_ResortGorgeous_Suite_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	goto FiveIsland_ResortGorgeous_Suite_MapScripts_MAP_SCRIPT_ON_TRANSITION_2


FiveIsland_ResortGorgeous_Suite_EventScript_Desk::
# 14 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	lockall
# 15 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, FiveIsland_ResortGorgeous_Suite_EventScript_Desk_2
# 20 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	checktrainerflag TRAINER_JURAN_CASINO_LEE
	goto_if 0, FiveIsland_ResortGorgeous_Suite_EventScript_Desk_5
# 25 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_JURAN_CASINO_LEE
# 26 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	goto_if_unset FLAG_SEVII_RESORT_ROOM, FiveIsland_ResortGorgeous_Suite_EventScript_Desk_8
FiveIsland_ResortGorgeous_Suite_EventScript_Desk_7:
# 35 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_JURAN_CASINO_LEE
# 36 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_ge FiveIsland_ResortGorgeous_Suite_EventScript_Desk_11
# 43 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_8
FiveIsland_ResortGorgeous_Suite_EventScript_Desk_10:
# 45 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_2:
# 16 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_0
# 17 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_5:
# 21 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_1
# 22 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	releaseall
	end

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_8:
# 27 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_2
# 28 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_3
# 29 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_4
# 30 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	setflag FLAG_SEVII_RESORT_ROOM
# 31 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 32 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	message FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_5
# 33 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	waitfanfare
	goto FiveIsland_ResortGorgeous_Suite_EventScript_Desk_7

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_11:
# 37 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	goto_if_unset FLAG_SEVII_BADGE05_GET, FiveIsland_ResortGorgeous_Suite_EventScript_Desk_14
# 40 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_7
	goto FiveIsland_ResortGorgeous_Suite_EventScript_Desk_10

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_14:
# 38 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_6
	goto FiveIsland_ResortGorgeous_Suite_EventScript_Desk_10


FiveIsland_ResortGorgeous_Suite_EventScript_Aquarium::
# 50 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Aquarium_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_Suite_EventScript_Plans::
# 54 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Plans_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_Suite_EventScript_Portrait::
# 58 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Portrait_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_Suite_EventScript_Safe::
# 62 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Safe_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_Suite_EventScript_Monitors::
# 66 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	msgbox FiveIsland_ResortGorgeous_Suite_EventScript_Monitors_Text_0, MSGBOX_SIGN
	return


FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_0:
# 16 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "Good morning! The islands run the house\n"
	.string "between them now. Selphy's asked for\l"
	.string "the harp back.\p"
	.string "The desk's to go to the Net Center.\n"
	.string "They've a use for the drawers.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_1:
# 21 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "Welcome to Resort Gorgeous! I'm the\n"
	.string "manager. The owner's expected any day.\l"
	.string "He has a little business to finish in\l"
	.string "Tosa first.\p"
	.string "I'm keeping his chair warm. It's a very\n"
	.string "good chair.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_2:
# 27 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Partner! Come\n"
	.string "in, come in, you're letting the view out.\p"
	.string "You're surprised. The police had some\n"
	.string "questions about a certain ledger. I had\l"
	.string "some very good lawyers, and a sudden\l"
	.string "need for sea air.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_3:
# 28 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "TYCOON {STR_VAR_1}: And look what I\n"
	.string "found! Seven islands, the kindest\l"
	.string "people in the world, and not one decent\l"
	.string "hot tub between them. I'm in spas now.\l"
	.string "No casinos. I've been as good as gold.\p"
	.string "The counters in the Gyms? A present. I\n"
	.string "like to give something back.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_4:
# 29 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "TYCOON {STR_VAR_1}: No hard\n"
	.string "feelings about Juran City. In fact,\l"
	.string "you'll stay as my guest! The room on the\l"
	.string "right's yours, for as long as you like.\p"
	.string "There's nothing to sign. No page four.\n"
	.string "My word on it.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_5:
# 32 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "{PLAYER} has a free room at Resort\n"
	.string "Gorgeous!$"

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_6:
# 38 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "TYCOON {STR_VAR_1}: My cellar?\n"
	.string "Towels, partner. Towels, and a boiler\l"
	.string "that I was told was very modern.\p"
	.string "Scientists! Fancy that. I rent out\n"
	.string "cellars. I don't ask what people keep in\l"
	.string "them. It's only good manners.\p"
	.string "Go down and look, by all means. You'll\n"
	.string "find it very clean.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_7:
# 40 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Another Badge!\n"
	.string "You do collect things. So do I. It's why\l"
	.string "we get on.\p"
	.string "Every one you win sells me ten more\n"
	.string "rooms, did you know? People do like to\l"
	.string "say they've seen a Champion in the lift.\l"
	.string "I must put in a lift.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Desk_Text_8:
# 43 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "TYCOON {STR_VAR_1}: Just look at\n"
	.string "that view. It'd be perfect, if it weren't\l"
	.string "for that stone on the cape.\p"
	.string "I've offered to have it moved. With\n"
	.string "respect! At my own expense! They just\l"
	.string "smile, and ask whether I've eaten.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Aquarium_Text_0:
# 50 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "It's a Luvdisc. There's only one, and\n"
	.string "it's looking at its reflection.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Plans_Text_0:
# 54 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "It's a plan of Five Island. Where the\n"
	.string "Memorial Pillar stands, somebody has\l"
	.string "drawn a swimming pool.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Portrait_Text_0:
# 58 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "A portrait of the tycoon. It's had to be\n"
	.string "folded to fit in a suitcase, and the\l"
	.string "crease goes right across his smile.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Safe_Text_0:
# 62 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "It's locked. It smells, very faintly, of\n"
	.string "carrots.$"

FiveIsland_ResortGorgeous_Suite_EventScript_Monitors_Text_0:
# 66 "data/maps/FiveIsland_ResortGorgeous_Suite/scripts.pory"
	.string "Every screen shows a Gym. You can see\n"
	.string "the needle on each of the counters.\p"
	.string "“Security,” says a note stuck\n"
	.string "underneath.$"
