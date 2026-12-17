SevenIsland_MapScripts::
# 2 "data/maps/SevenIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SevenIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/SevenIsland/scripts.pory"
	setflag FLAG_VISITED_SEVEN_ISLAND
# 5 "data/maps/SevenIsland/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, SevenIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

SevenIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/SevenIsland/scripts.pory"
	setflag FLAG_TEMP_11
	return


SevenIsland_EventScript_SwordsDanceTutor::
# 12 "data/maps/SevenIsland/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, SevenIsland_EventScript_SwordsDanceTutor_1
# 14 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
	goto_if_lt SevenIsland_EventScript_SwordsDanceTutor_2
# 16 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_lt SevenIsland_EventScript_SwordsDanceTutor_3
# 19 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_SwordsDanceTutor_Text_3, MSGBOX_NPC
	return

SevenIsland_EventScript_SwordsDanceTutor_1:
# 13 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_SwordsDanceTutor_Text_0, MSGBOX_NPC
	return

SevenIsland_EventScript_SwordsDanceTutor_2:
# 15 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_SwordsDanceTutor_Text_1, MSGBOX_NPC
	return

SevenIsland_EventScript_SwordsDanceTutor_3:
# 17 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_SwordsDanceTutor_Text_2, MSGBOX_NPC
	return


SevenIsland_EventScript_OldWoman::
# 24 "data/maps/SevenIsland/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, SevenIsland_EventScript_OldWoman_1
# 26 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
	goto_if_lt SevenIsland_EventScript_OldWoman_2
# 28 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_lt SevenIsland_EventScript_OldWoman_3
# 30 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_lt SevenIsland_EventScript_OldWoman_4
# 33 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_OldWoman_Text_4, MSGBOX_NPC
	return

SevenIsland_EventScript_OldWoman_1:
# 25 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return

SevenIsland_EventScript_OldWoman_2:
# 27 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_OldWoman_Text_1, MSGBOX_NPC
	return

SevenIsland_EventScript_OldWoman_3:
# 29 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_OldWoman_Text_2, MSGBOX_NPC
	return

SevenIsland_EventScript_OldWoman_4:
# 31 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_OldWoman_Text_3, MSGBOX_NPC
	return


SevenIsland_EventScript_Scientist::
# 38 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_ge SevenIsland_EventScript_Scientist_1
# 41 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_Scientist_Text_1, MSGBOX_NPC
	return

SevenIsland_EventScript_Scientist_1:
# 39 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


SevenIsland_EventScript_Sweeper::
# 47 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_GYM_OPEN
	goto_if_lt SevenIsland_EventScript_Sweeper_1
# 49 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_eq SevenIsland_EventScript_Sweeper_2
# 51 "data/maps/SevenIsland/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_eq SevenIsland_EventScript_Sweeper_3
# 53 "data/maps/SevenIsland/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE07_GET, SevenIsland_EventScript_Sweeper_4
# 56 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_Sweeper_Text_4, MSGBOX_NPC
	return

SevenIsland_EventScript_Sweeper_1:
# 48 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_Sweeper_Text_0, MSGBOX_NPC
	return

SevenIsland_EventScript_Sweeper_2:
# 50 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_Sweeper_Text_1, MSGBOX_NPC
	return

SevenIsland_EventScript_Sweeper_3:
# 52 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_Sweeper_Text_2, MSGBOX_NPC
	return

SevenIsland_EventScript_Sweeper_4:
# 54 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_Sweeper_Text_3, MSGBOX_NPC
	return


SevenIsland_EventScript_IslandSign::
# 61 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


SevenIsland_EventScript_GymNotice::
# 67 "data/maps/SevenIsland/scripts.pory"
	lockall
# 68 "data/maps/SevenIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, SevenIsland_EventScript_GymNotice_2
# 71 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_GymNotice_Text_1
SevenIsland_EventScript_GymNotice_1:
# 73 "data/maps/SevenIsland/scripts.pory"
	releaseall
	end

SevenIsland_EventScript_GymNotice_2:
# 69 "data/maps/SevenIsland/scripts.pory"
	msgbox SevenIsland_EventScript_GymNotice_Text_0
	goto SevenIsland_EventScript_GymNotice_1


SevenIsland_EventScript_SwordsDanceTutor_Text_0:
# 13 "data/maps/SevenIsland/scripts.pory"
	.string "Seven Island is the last stop. Past the\n"
	.string "canyon, there are only the old ruins.$"

SevenIsland_EventScript_SwordsDanceTutor_Text_1:
# 15 "data/maps/SevenIsland/scripts.pory"
	.string "Grand Table's people came round with an\n"
	.string "envelope for everyone on the island.\l"
	.string "“For the noise,” they said.\p"
	.string "What noise? Then I heard it. They've\n"
	.string "started on the canyon.$"

SevenIsland_EventScript_SwordsDanceTutor_Text_2:
# 17 "data/maps/SevenIsland/scripts.pory"
	.string "We took the envelopes back. All of us, in\n"
	.string "one go. The lady at the counter didn't\l"
	.string "have a form for that.$"

SevenIsland_EventScript_SwordsDanceTutor_Text_3:
# 19 "data/maps/SevenIsland/scripts.pory"
	.string "Seven Island used to be the last stop.\n"
	.string "Now people come just for the ruins. It's\l"
	.string "lovely. I've bought a second kettle.$"

SevenIsland_EventScript_OldWoman_Text_0:
# 25 "data/maps/SevenIsland/scripts.pory"
	.string "Tanoby Ruins hold chambers older than\n"
	.string "anyone remembers. They're all sealed\l"
	.string "now.$"

SevenIsland_EventScript_OldWoman_Text_1:
# 27 "data/maps/SevenIsland/scripts.pory"
	.string "Here for Crag, dear? The Gym's shut.\n"
	.string "Crag's in Sevault Canyon, standing in\l"
	.string "front of a cliff, and won't move until\l"
	.string "those hotel people do.\p"
	.string "Down through the Canyon Entrance, then\n"
	.string "in on the right. Would you take a look?\l"
	.string "It's been three days, and Crag won't\l"
	.string "accept so much as a sandwich.$"

SevenIsland_EventScript_OldWoman_Text_2:
# 29 "data/maps/SevenIsland/scripts.pory"
	.string "Crag's home! The whole sandwich went\n"
	.string "down in two bites. The Gym's open, dear.\l"
	.string "Off you go.$"

SevenIsland_EventScript_OldWoman_Text_3:
# 31 "data/maps/SevenIsland/scripts.pory"
	.string "You've seen Crag's Gym, then. Tanoby\n"
	.string "Key's the one that beat me. I pushed\l"
	.string "those stones about all one summer, when\l"
	.string "I was young.$"

SevenIsland_EventScript_OldWoman_Text_4:
# 33 "data/maps/SevenIsland/scripts.pory"
	.string "The ruins are open. All seven! My\n"
	.string "grandmother wanted to see that, and so\l"
	.string "did hers.\p"
	.string "I'm going down tomorrow with a torch\n"
	.string "and a flask. I shall tell them both\l"
	.string "about it.$"

SevenIsland_EventScript_Scientist_Text_0:
# 39 "data/maps/SevenIsland/scripts.pory"
	.string "The chambers are full of Unown! Each\n"
	.string "one has its own letters, and between\l"
	.string "the seven of them I've counted all\l"
	.string "twenty-eight.\p"
	.string "They aren't shy at all. They were only\n"
	.string "shut in!$"

SevenIsland_EventScript_Scientist_Text_1:
# 41 "data/maps/SevenIsland/scripts.pory"
	.string "I study the Unown that live in the\n"
	.string "ruins. They're shy around visitors.$"

SevenIsland_EventScript_Sweeper_Text_0:
# 48 "data/maps/SevenIsland/scripts.pory"
	.string "I sweep the Gym for Crag. There's always\n"
	.string "dust. It's that sort of Gym.\p"
	.string "It's locked, though. Crag went down to\n"
	.string "Sevault Canyon to stop some people\l"
	.string "cutting it up, and I'm minding the door.\p"
	.string "Nobody's tried to take it yet. Only you.$"

SevenIsland_EventScript_Sweeper_Text_1:
# 50 "data/maps/SevenIsland/scripts.pory"
	.string "Crag's gone to Tanoby Key and left me in\n"
	.string "charge again. I've swept the door twice.$"

SevenIsland_EventScript_Sweeper_Text_2:
# 52 "data/maps/SevenIsland/scripts.pory"
	.string "Crag's at the ruins! I asked if they\n"
	.string "need sweeping in there. Crag said, “Not\l"
	.string "for another thousand years.”$"

SevenIsland_EventScript_Sweeper_Text_3:
# 54 "data/maps/SevenIsland/scripts.pory"
	.string "When I'm big, I'm going to cut stone.\n"
	.string "Crag gave me a pebble to start on. I've\l"
	.string "to look at it for a year first.$"

SevenIsland_EventScript_Sweeper_Text_4:
# 56 "data/maps/SevenIsland/scripts.pory"
	.string "Crag's back! You can go in. Wipe your\n"
	.string "feet. No, really, it makes hardly any\l"
	.string "difference.$"

SevenIsland_EventScript_IslandSign_Text_0:
# 61 "data/maps/SevenIsland/scripts.pory"
	.string "SEVEN ISLAND\n"
	.string "Quest Island. Sevault Canyon to the\l"
	.string "south.$"

SevenIsland_EventScript_GymNotice_Text_0:
# 69 "data/maps/SevenIsland/scripts.pory"
	.string "There's a slate on the door. The letters\n"
	.string "are cut into it, very neatly.\p"
	.string "“In the canyon. Back when they stop.\n"
	.string "Crag”$"

SevenIsland_EventScript_GymNotice_Text_1:
# 71 "data/maps/SevenIsland/scripts.pory"
	.string "The doors are locked. A slate on them\n"
	.string "says “Not finished yet”, cut very\l"
	.string "neatly into the stone.$"
