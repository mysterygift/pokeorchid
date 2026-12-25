NorthTosaReserve_MapScripts::
# 4 "data/maps/NorthTosaReserve/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/NorthTosaReserve/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 6 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_APPROVED, NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 8 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_DIGGING, NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
# 10 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_BUILDING, NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 11 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 13 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_WARM_RIVER, NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
# 15 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_OPEN, NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_6
	return

NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 7 "data/maps/NorthTosaReserve/scripts.pory"
	setmaplayoutindex LAYOUT_NORTH_TOSA_RESERVE_PEGS
	return

NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 9 "data/maps/NorthTosaReserve/scripts.pory"
	setmaplayoutindex LAYOUT_NORTH_TOSA_RESERVE_DIGGING
	return

NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 12 "data/maps/NorthTosaReserve/scripts.pory"
	setmaplayoutindex LAYOUT_NORTH_TOSA_RESERVE_WELLS
	return

NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 14 "data/maps/NorthTosaReserve/scripts.pory"
	setmaplayoutindex LAYOUT_NORTH_TOSA_RESERVE_WARM_PONDS
	return

NorthTosaReserve_MapScripts_MAP_SCRIPT_ON_TRANSITION_6:
# 16 "data/maps/NorthTosaReserve/scripts.pory"
	setmaplayoutindex LAYOUT_NORTH_TOSA_RESERVE_FILLED_IN
	return


NorthTosaReserve_EventScript_PlaceholderSign::
# 22 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


NorthTosaReserve_EventScript_Ranger::
# 26 "data/maps/NorthTosaReserve/scripts.pory"
	lock
# 27 "data/maps/NorthTosaReserve/scripts.pory"
	faceplayer
# 28 "data/maps/NorthTosaReserve/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 29 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_PETITION, NorthTosaReserve_EventScript_Ranger_3
# 31 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_APPROVED, NorthTosaReserve_EventScript_Ranger_4
# 33 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_DIGGING, NorthTosaReserve_EventScript_Ranger_5
# 35 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_BUILDING, NorthTosaReserve_EventScript_Ranger_6
# 37 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_WARM_RIVER, NorthTosaReserve_EventScript_Ranger_7
# 39 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, NorthTosaReserve_EventScript_Ranger_8
# 41 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_OPEN, NorthTosaReserve_EventScript_Ranger_9
# 44 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Ranger_Text_7
NorthTosaReserve_EventScript_Ranger_1:
# 46 "data/maps/NorthTosaReserve/scripts.pory"
	release
	return

NorthTosaReserve_EventScript_Ranger_3:
# 30 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Ranger_Text_0
	goto NorthTosaReserve_EventScript_Ranger_1

NorthTosaReserve_EventScript_Ranger_4:
# 32 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Ranger_Text_1
	goto NorthTosaReserve_EventScript_Ranger_1

NorthTosaReserve_EventScript_Ranger_5:
# 34 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Ranger_Text_2
	goto NorthTosaReserve_EventScript_Ranger_1

NorthTosaReserve_EventScript_Ranger_6:
# 36 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Ranger_Text_3
	goto NorthTosaReserve_EventScript_Ranger_1

NorthTosaReserve_EventScript_Ranger_7:
# 38 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Ranger_Text_4
	goto NorthTosaReserve_EventScript_Ranger_1

NorthTosaReserve_EventScript_Ranger_8:
# 40 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Ranger_Text_5
	goto NorthTosaReserve_EventScript_Ranger_1

NorthTosaReserve_EventScript_Ranger_9:
# 42 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Ranger_Text_6
	goto NorthTosaReserve_EventScript_Ranger_1


NorthTosaReserve_EventScript_Scientist::
# 50 "data/maps/NorthTosaReserve/scripts.pory"
	lock
# 51 "data/maps/NorthTosaReserve/scripts.pory"
	faceplayer
# 52 "data/maps/NorthTosaReserve/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 53 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_PETITION, NorthTosaReserve_EventScript_Scientist_3
# 55 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_APPROVED, NorthTosaReserve_EventScript_Scientist_4
# 57 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_DIGGING, NorthTosaReserve_EventScript_Scientist_5
# 58 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_BUILDING, NorthTosaReserve_EventScript_Scientist_5
# 60 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_WARM_RIVER, NorthTosaReserve_EventScript_Scientist_6
# 62 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, NorthTosaReserve_EventScript_Scientist_7
# 64 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_OPEN, NorthTosaReserve_EventScript_Scientist_8
# 67 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Scientist_Text_6
NorthTosaReserve_EventScript_Scientist_1:
# 69 "data/maps/NorthTosaReserve/scripts.pory"
	release
	return

NorthTosaReserve_EventScript_Scientist_3:
# 54 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Scientist_Text_0
	goto NorthTosaReserve_EventScript_Scientist_1

NorthTosaReserve_EventScript_Scientist_4:
# 56 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Scientist_Text_1
	goto NorthTosaReserve_EventScript_Scientist_1

NorthTosaReserve_EventScript_Scientist_5:
# 59 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Scientist_Text_2
	goto NorthTosaReserve_EventScript_Scientist_1

NorthTosaReserve_EventScript_Scientist_6:
# 61 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Scientist_Text_3
	goto NorthTosaReserve_EventScript_Scientist_1

NorthTosaReserve_EventScript_Scientist_7:
# 63 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Scientist_Text_4
	goto NorthTosaReserve_EventScript_Scientist_1

NorthTosaReserve_EventScript_Scientist_8:
# 65 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Scientist_Text_5
	goto NorthTosaReserve_EventScript_Scientist_1


NorthTosaReserve_EventScript_OfficialM::
# 73 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_OfficialM_Text_0, MSGBOX_NPC
	return


NorthTosaReserve_EventScript_OfficialF::
# 77 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_OfficialF_Text_0, MSGBOX_NPC
	return


NorthTosaReserve_EventScript_Worker1::
# 81 "data/maps/NorthTosaReserve/scripts.pory"
	lock
# 82 "data/maps/NorthTosaReserve/scripts.pory"
	faceplayer
# 83 "data/maps/NorthTosaReserve/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq NorthTosaReserve_EventScript_Worker1_2
# 86 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Worker1_Text_1
NorthTosaReserve_EventScript_Worker1_1:
# 88 "data/maps/NorthTosaReserve/scripts.pory"
	release
	return

NorthTosaReserve_EventScript_Worker1_2:
# 84 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Worker1_Text_0
	goto NorthTosaReserve_EventScript_Worker1_1


NorthTosaReserve_EventScript_Worker2::
# 92 "data/maps/NorthTosaReserve/scripts.pory"
	lock
# 93 "data/maps/NorthTosaReserve/scripts.pory"
	faceplayer
# 94 "data/maps/NorthTosaReserve/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq NorthTosaReserve_EventScript_Worker2_2
# 97 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Worker2_Text_1
NorthTosaReserve_EventScript_Worker2_1:
# 99 "data/maps/NorthTosaReserve/scripts.pory"
	release
	return

NorthTosaReserve_EventScript_Worker2_2:
# 95 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Worker2_Text_0
	goto NorthTosaReserve_EventScript_Worker2_1


NorthTosaReserve_EventScript_Worker3::
# 103 "data/maps/NorthTosaReserve/scripts.pory"
	lock
# 104 "data/maps/NorthTosaReserve/scripts.pory"
	faceplayer
# 105 "data/maps/NorthTosaReserve/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq NorthTosaReserve_EventScript_Worker3_2
# 108 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Worker3_Text_1
NorthTosaReserve_EventScript_Worker3_1:
# 110 "data/maps/NorthTosaReserve/scripts.pory"
	release
	return

NorthTosaReserve_EventScript_Worker3_2:
# 106 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Worker3_Text_0
	goto NorthTosaReserve_EventScript_Worker3_1


NorthTosaReserve_EventScript_Worker4::
# 114 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Worker4_Text_0, MSGBOX_NPC
	return


NorthTosaReserve_EventScript_Peg::
# 119 "data/maps/NorthTosaReserve/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_eq NorthTosaReserve_EventScript_Peg_1
	return

NorthTosaReserve_EventScript_Peg_1:
# 120 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Peg_Text_0, MSGBOX_SIGN
	return


NorthTosaReserve_EventScript_Hole::
# 125 "data/maps/NorthTosaReserve/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_eq NorthTosaReserve_EventScript_Hole_1
# 127 "data/maps/NorthTosaReserve/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq NorthTosaReserve_EventScript_Hole_2
	return

NorthTosaReserve_EventScript_Hole_1:
# 126 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Hole_Text_0, MSGBOX_SIGN
	return

NorthTosaReserve_EventScript_Hole_2:
# 128 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Hole_Text_1, MSGBOX_SIGN
	return


NorthTosaReserve_EventScript_Shed::
# 133 "data/maps/NorthTosaReserve/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 134 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_BUILDING, NorthTosaReserve_EventScript_Shed_2
# 135 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_WARM_RIVER, NorthTosaReserve_EventScript_Shed_2
# 137 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, NorthTosaReserve_EventScript_Shed_3
	return

NorthTosaReserve_EventScript_Shed_2:
# 136 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Shed_Text_0, MSGBOX_SIGN
	return

NorthTosaReserve_EventScript_Shed_3:
# 138 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Shed_Text_1, MSGBOX_SIGN
	return


NorthTosaReserve_EventScript_Pump::
# 143 "data/maps/NorthTosaReserve/scripts.pory"
	switch VAR_WATER_PLANT_STATE
# 144 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_BUILDING, NorthTosaReserve_EventScript_Pump_2
# 146 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_WARM_RIVER, NorthTosaReserve_EventScript_Pump_3
# 148 "data/maps/NorthTosaReserve/scripts.pory"
	case WATER_PLANT_COURTNEY_BEATEN, NorthTosaReserve_EventScript_Pump_4
	return

NorthTosaReserve_EventScript_Pump_2:
# 145 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Pump_Text_0, MSGBOX_SIGN
	return

NorthTosaReserve_EventScript_Pump_3:
# 147 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Pump_Text_1, MSGBOX_SIGN
	return

NorthTosaReserve_EventScript_Pump_4:
# 149 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_Pump_Text_2, MSGBOX_SIGN
	return


NorthTosaReserve_EventScript_PlantingRanger::
# 155 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_PlantingRanger_Text_0, MSGBOX_NPC
	return


NorthTosaReserve_EventScript_PlantingBoy::
# 159 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_PlantingBoy_Text_0, MSGBOX_NPC
	return


NorthTosaReserve_EventScript_PlantingGirl::
# 163 "data/maps/NorthTosaReserve/scripts.pory"
	msgbox NorthTosaReserve_EventScript_PlantingGirl_Text_0, MSGBOX_NPC
	return


NorthTosaReserve_EventScript_PlaceholderSign_Text_0:
# 22 "data/maps/NorthTosaReserve/scripts.pory"
	.string "North Tosa Reserve. A sprawling nature\n"
	.string "reserve at the heart of the Tosa\l"
	.string "region, home to all manner of species.\l"
	.string "Pokémon Rangers watch over it; invasive\l"
	.string "species from other regions are a\l"
	.string "growing problem. Placeholder map.$"

NorthTosaReserve_EventScript_Ranger_Text_0:
# 30 "data/maps/NorthTosaReserve/scripts.pory"
	.string "They want to dig by all three ponds. I\n"
	.string "asked if the Pokémon could sign, too.$"

NorthTosaReserve_EventScript_Ranger_Text_1:
# 32 "data/maps/NorthTosaReserve/scripts.pory"
	.string "They've marked out three spots. One of\n"
	.string "the flags has already been eaten.$"

NorthTosaReserve_EventScript_Ranger_Text_2:
# 34 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The Surskit have moved to the middle\n"
	.string "pond. They didn't sign anything.$"

NorthTosaReserve_EventScript_Ranger_Text_3:
# 36 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The pumps run all day, so the Pokémon\n"
	.string "only come to drink at night now.$"

NorthTosaReserve_EventScript_Ranger_Text_4:
# 38 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The ponds are over their banks, and the\n"
	.string "Pokémon won't go near the water.$"

NorthTosaReserve_EventScript_Ranger_Text_5:
# 40 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The pumps are off, and I can hear the\n"
	.string "insects again. It's wonderful!$"

NorthTosaReserve_EventScript_Ranger_Text_6:
# 42 "data/maps/NorthTosaReserve/scripts.pory"
	.string "We filled in the last well this morning.\n"
	.string "The Lotad came to watch.$"

NorthTosaReserve_EventScript_Ranger_Text_7:
# 44 "data/maps/NorthTosaReserve/scripts.pory"
	.string "Rangers patrol the Tosa Reserve to\n"
	.string "protect the native Pokémon.\p"
	.string "Lately we spend most of our time\n"
	.string "tracking invasive species.$"

NorthTosaReserve_EventScript_Scientist_Text_0:
# 54 "data/maps/NorthTosaReserve/scripts.pory"
	.string "I've put a peg in each pond, right at the\n"
	.string "water line. If the water drops, I'll know.$"

NorthTosaReserve_EventScript_Scientist_Text_1:
# 56 "data/maps/NorthTosaReserve/scripts.pory"
	.string "My pegs get mixed up with theirs. Mine\n"
	.string "are the ones without a flag.$"

NorthTosaReserve_EventScript_Scientist_Text_2:
# 59 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The pond's down by a hand, and they said\n"
	.string "it would be a finger.$"

NorthTosaReserve_EventScript_Scientist_Text_3:
# 61 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The pond's back up, and it's warm. That\n"
	.string "isn't good news. It's melt.$"

NorthTosaReserve_EventScript_Scientist_Text_4:
# 63 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The pond's cold again, and it's gone\n"
	.string "back down. I'm glad, for once.$"

NorthTosaReserve_EventScript_Scientist_Text_5:
# 65 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The south pond won't come all the way\n"
	.string "back. I've left the peg in.$"

NorthTosaReserve_EventScript_Scientist_Text_6:
# 67 "data/maps/NorthTosaReserve/scripts.pory"
	.string "Professor Palm asked me to count the\n"
	.string "Pokémon here.\p"
	.string "The numbers keep changing every year.$"

NorthTosaReserve_EventScript_OfficialM_Text_0:
# 73 "data/maps/NorthTosaReserve/scripts.pory"
	.string "There's plenty of water under here.\n"
	.string "Three small wells won't hurt anybody.$"

NorthTosaReserve_EventScript_OfficialF_Text_0:
# 77 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The map says there's enough for ten\n"
	.string "years. It doesn't mention year eleven.$"

NorthTosaReserve_EventScript_Worker1_Text_0:
# 84 "data/maps/NorthTosaReserve/scripts.pory"
	.string "This is the spot. We'll be finished\n"
	.string "before the Pokémon even notice.$"

NorthTosaReserve_EventScript_Worker1_Text_1:
# 86 "data/maps/NorthTosaReserve/scripts.pory"
	.string "We're twelve metres down, and the rope's\n"
	.string "still going.$"

NorthTosaReserve_EventScript_Worker2_Text_0:
# 95 "data/maps/NorthTosaReserve/scripts.pory"
	.string "Please don't move the peg. It took us\n"
	.string "all morning to agree on it.$"

NorthTosaReserve_EventScript_Worker2_Text_1:
# 97 "data/maps/NorthTosaReserve/scripts.pory"
	.string "Something pushes the earth back in\n"
	.string "every night. We've stopped asking what.$"

NorthTosaReserve_EventScript_Worker3_Text_0:
# 106 "data/maps/NorthTosaReserve/scripts.pory"
	.string "It's a lovely pond. I'm only looking at\n"
	.string "it. The digging's going to be over here.$"

NorthTosaReserve_EventScript_Worker3_Text_1:
# 108 "data/maps/NorthTosaReserve/scripts.pory"
	.string "We've struck water! There's more down\n"
	.string "there than you'd think.$"

NorthTosaReserve_EventScript_Worker4_Text_0:
# 114 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The pond's gone down a bit since we\n"
	.string "started. I expect it's the heat.$"

NorthTosaReserve_EventScript_Peg_Text_0:
# 120 "data/maps/NorthTosaReserve/scripts.pory"
	.string "It's a peg with a red flag on it. There's\n"
	.string "a drop of water on the flag.$"

NorthTosaReserve_EventScript_Hole_Text_0:
# 126 "data/maps/NorthTosaReserve/scripts.pory"
	.string "It's a very deep hole. You can hear\n"
	.string "water a long way down.$"

NorthTosaReserve_EventScript_Hole_Text_1:
# 128 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The earth's been raked smooth. Little\n"
	.string "green shoots are coming up already.$"

NorthTosaReserve_EventScript_Shed_Text_0:
# 136 "data/maps/NorthTosaReserve/scripts.pory"
	.string "Tosa Water Board\n"
	.string "This well belongs to everybody.$"

NorthTosaReserve_EventScript_Shed_Text_1:
# 138 "data/maps/NorthTosaReserve/scripts.pory"
	.string "Tosa Water Board\n"
	.string "This well will be filled in soon.$"

NorthTosaReserve_EventScript_Pump_Text_0:
# 145 "data/maps/NorthTosaReserve/scripts.pory"
	.string "{PLAYER} worked the handle. The\n"
	.string "water's cold and clear.$"

NorthTosaReserve_EventScript_Pump_Text_1:
# 147 "data/maps/NorthTosaReserve/scripts.pory"
	.string "{PLAYER} worked the handle. The\n"
	.string "water's warm!$"

NorthTosaReserve_EventScript_Pump_Text_2:
# 149 "data/maps/NorthTosaReserve/scripts.pory"
	.string "The handle's been tied down with string.$"

NorthTosaReserve_EventScript_PlantingRanger_Text_0:
# 155 "data/maps/NorthTosaReserve/scripts.pory"
	.string "People from Timah City planted these\n"
	.string "trees. The holes were already dug!$"

NorthTosaReserve_EventScript_PlantingBoy_Text_0:
# 159 "data/maps/NorthTosaReserve/scripts.pory"
	.string "That one's mine! It's already taller\n"
	.string "than my thumb.$"

NorthTosaReserve_EventScript_PlantingGirl_Text_0:
# 163 "data/maps/NorthTosaReserve/scripts.pory"
	.string "I gave mine too much water. The Ranger\n"
	.string "says that's a nice problem to have.$"
