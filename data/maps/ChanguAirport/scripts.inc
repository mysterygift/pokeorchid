ChanguAirport_MapScripts::
# 2 "data/maps/ChanguAirport/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 9 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_CHANGU_AIRPORT_ATC_CLEARED, ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_1
	goto ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 10 "data/maps/ChanguAirport/scripts.pory"
	setobjectxyperm LOCALID_ATC_GUARD, 30, 31
	return


ChanguAirport_EventScript_TownSign::
# 16 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign0::
# 20 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_Sign0_1
# 25 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_1, MSGBOX_SIGN
	return

ChanguAirport_EventScript_Sign0_1:
# 22 "data/maps/ChanguAirport/scripts.pory"
	callnative OrchardAvenue_BufferName
# 23 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign1::
# 30 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_TouristMan::
# 34 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TouristMan_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_PermitMan::
# 38 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_PermitMan_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_TouristWoman::
# 42 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TouristWoman_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_OrchardWorker::
# 46 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_OrchardWorker_1
# 49 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_OrchardWorker_Text_1, MSGBOX_NPC
	return

ChanguAirport_EventScript_OrchardWorker_1:
# 47 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_OrchardWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Magneton::
# 54 "data/maps/ChanguAirport/scripts.pory"
	lock
# 55 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 56 "data/maps/ChanguAirport/scripts.pory"
	playmoncry SPECIES_MAGNETON, 0
# 57 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Magneton_Text_0, MSGBOX_NPC
# 58 "data/maps/ChanguAirport/scripts.pory"
	waitmoncry
# 59 "data/maps/ChanguAirport/scripts.pory"
	release
	end


ChanguAirport_EventScript_BerryDelivery::
# 64 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_BerryDelivery_2
# 67 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_BerryDelivery_Text_1, MSGBOX_NPC
ChanguAirport_EventScript_BerryDelivery_1:
	end

ChanguAirport_EventScript_BerryDelivery_2:
# 65 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_BerryDelivery_Text_0, MSGBOX_NPC
	goto ChanguAirport_EventScript_BerryDelivery_1


ChanguAirport_EventScript_ForkliftMan::
# 73 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_ForkliftMan_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_LoadingCar::
# 78 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LoadingCar_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_SpottingWorker::
# 83 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SpottingWorker_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_PlaneWatcherWorker::
# 88 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_PlaneWatcherWorker_Text_0, MSGBOX_NPC
	end


ChanguAirport_SuspiciousWorker::
# 95 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_SuspiciousWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_SlackerWorker::
# 99 "data/maps/ChanguAirport/scripts.pory"
	lock
# 100 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 101 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_RECEIVED_TM_REST, ChanguAirport_EventScript_SlackerWorker_2
ChanguAirport_EventScript_SlackerWorker_1:
# 110 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SlackerWorker_Text_1, MSGBOX_DEFAULT
# 111 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_SlackerWorker_2:
# 102 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SlackerWorker_Text_0, MSGBOX_DEFAULT
# 103 "data/maps/ChanguAirport/scripts.pory"
	giveitem ITEM_TM_REST, 1
# 104 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_EventScript_SlackerWorker_5
ChanguAirport_EventScript_SlackerWorker_4:
# 108 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_RECEIVED_TM_REST
	goto ChanguAirport_EventScript_SlackerWorker_1

ChanguAirport_EventScript_SlackerWorker_5:
# 106 "data/maps/ChanguAirport/scripts.pory"
	goto Common_EventScript_ShowBagIsFull
	goto ChanguAirport_EventScript_SlackerWorker_4


ChanguAirport_ATCPolice::
# 117 "data/maps/ChanguAirport/scripts.pory"
	lock
# 118 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 119 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_CHANGU_AIRPORT_ATC_CLEARED, ChanguAirport_ATCPolice_2
# 124 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_1, MSGBOX_DEFAULT
# 125 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 126 "data/maps/ChanguAirport/scripts.pory"
	delay 30
# 127 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_BADGE06_GET, ChanguAirport_ATCPolice_5
# 132 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_0, MSGBOX_DEFAULT
# 133 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 134 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_FACING, DIR_EAST
	goto_if_eq ChanguAirport_ATCPolice_8
ChanguAirport_ATCPolice_7:
# 139 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_ATC_GUARD, ChanguAirport_ATCPolice_Movement_1
# 140 "data/maps/ChanguAirport/scripts.pory"
	waitmovement LOCALID_ATC_GUARD
# 142 "data/maps/ChanguAirport/scripts.pory"
	setobjectxyperm LOCALID_ATC_GUARD, 30, 31
# 143 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_CHANGU_AIRPORT_ATC_CLEARED
# 144 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_2:
# 120 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_0, MSGBOX_DEFAULT
# 121 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_5:
# 128 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_2, MSGBOX_DEFAULT
# 129 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_8:
# 136 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_ATCPolice_Movement_0
# 137 "data/maps/ChanguAirport/scripts.pory"
	waitmovement LOCALID_PLAYER
	goto ChanguAirport_ATCPolice_7


ChanguAirport_EventScript_TerminalWorker::
# 152 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TerminalWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_MulchSeller::
# 158 "data/maps/ChanguAirport/scripts.pory"
	lock
# 159 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 160 "data/maps/ChanguAirport/scripts.pory"
	callnative Allotment_GetState
# 161 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne ChanguAirport_EventScript_MulchSeller_2
# 166 "data/maps/ChanguAirport/scripts.pory"
	message ChanguAirport_EventScript_MulchSeller_Text_1
# 167 "data/maps/ChanguAirport/scripts.pory"
	waitmessage
# 168 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChanguAirport_EventScript_MulchSeller_5
# 170 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, ChanguAirport_EventScript_MulchSeller_6
# 172 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, ChanguAirport_EventScript_MulchSeller_7
# 175 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch1
ChanguAirport_EventScript_MulchSeller_4:
# 177 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChanguAirport_EventScript_MulchSeller_13
# 180 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_3
ChanguAirport_EventScript_MulchSeller_12:
# 182 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_MulchSeller_2:
# 162 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_0
# 163 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_MulchSeller_5:
# 169 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch4
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_6:
# 171 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch3
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_7:
# 173 "data/maps/ChanguAirport/scripts.pory"
	pokemart ChanguAirport_Mart_Mulch2
	goto ChanguAirport_EventScript_MulchSeller_4

ChanguAirport_EventScript_MulchSeller_13:
# 178 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_MulchSeller_Text_2
	goto ChanguAirport_EventScript_MulchSeller_12


	.align 2
# 186 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch1:
# 187 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 188 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 189 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
	.2byte ITEM_NONE

	.align 2
# 192 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch2:
# 193 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 194 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 195 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
# 196 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_RICH_MULCH
# 197 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_SURPRISE_MULCH
	.2byte ITEM_NONE

	.align 2
# 200 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch3:
# 201 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 202 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 203 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
# 204 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_RICH_MULCH
# 205 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_SURPRISE_MULCH
# 206 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GOOEY_MULCH
# 207 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_BOOST_MULCH
	.2byte ITEM_NONE

	.align 2
# 210 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_Mart_Mulch4:
# 211 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GROWTH_MULCH
# 212 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_DAMP_MULCH
# 213 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_STABLE_MULCH
# 214 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_RICH_MULCH
# 215 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_SURPRISE_MULCH
# 216 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_GOOEY_MULCH
# 217 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_BOOST_MULCH
# 218 "data/maps/ChanguAirport/scripts.pory"
	.2byte ITEM_AMAZE_MULCH
	.2byte ITEM_NONE

# 136 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_ATCPolice_Movement_0:
# 136 "data/maps/ChanguAirport/scripts.pory"
	walk_down
# 136 "data/maps/ChanguAirport/scripts.pory"
	face_up
	step_end

# 139 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_ATCPolice_Movement_1:
# 139 "data/maps/ChanguAirport/scripts.pory"
	walk_left
# 139 "data/maps/ChanguAirport/scripts.pory"
	face_down
	step_end

ChanguAirport_EventScript_TownSign_Text_0:
# 16 "data/maps/ChanguAirport/scripts.pory"
	.string "Changu Airport\n"
	.string "“Tosa's door to the world.”$"

ChanguAirport_EventScript_Sign0_Text_0:
# 23 "data/maps/ChanguAirport/scripts.pory"
	.string "{STR_VAR_1}\n"
	.string "{STR_VAR_2}$"

ChanguAirport_EventScript_Sign0_Text_1:
# 25 "data/maps/ChanguAirport/scripts.pory"
	.string "ORCHARD AVENUE\n"
	.string "Closed for refurbishment.$"

ChanguAirport_EventScript_Sign1_Text_0:
# 30 "data/maps/ChanguAirport/scripts.pory"
	.string "PELIPAIR Cargo Terminal\n"
	.string "Airside personnel only.$"

ChanguAirport_EventScript_TouristMan_Text_0:
# 34 "data/maps/ChanguAirport/scripts.pory"
	.string "Nearly 7000 flights land at Changu\n"
	.string "Airport every week. That's about one\l"
	.string "plane every 90 seconds!$"

ChanguAirport_EventScript_PermitMan_Text_0:
# 38 "data/maps/ChanguAirport/scripts.pory"
	.string "I spent my weekend getting my\n"
	.string "paperwork ready for my Pokémon. I hope\l"
	.string "it's all okay.$"

ChanguAirport_EventScript_TouristWoman_Text_0:
# 42 "data/maps/ChanguAirport/scripts.pory"
	.string "I just flew in from Paldea! Is it always\n"
	.string "this humid?$"

ChanguAirport_EventScript_OrchardWorker_Text_0:
# 47 "data/maps/ChanguAirport/scripts.pory"
	.string "Looks like that building outside the\n"
	.string "gates is finally done!$"

ChanguAirport_EventScript_OrchardWorker_Text_1:
# 49 "data/maps/ChanguAirport/scripts.pory"
	.string "They're doing up that building outside\n"
	.string "the gates. Some big shot from Unova is\l"
	.string "putting it together.$"

ChanguAirport_EventScript_Magneton_Text_0:
# 57 "data/maps/ChanguAirport/scripts.pory"
	.string "Zzzzzzzzzzzzzzzzz...$"

ChanguAirport_EventScript_BerryDelivery_Text_0:
# 65 "data/maps/ChanguAirport/scripts.pory"
	.string "Ugh, why did they schedule for me to\n"
	.string "deliver these berries today? The\l"
	.string "market's not even finished!$"

ChanguAirport_EventScript_BerryDelivery_Text_1:
# 67 "data/maps/ChanguAirport/scripts.pory"
	.string "If you're not here to help me shift\n"
	.string "these crates of berries, move along!$"

ChanguAirport_EventScript_ForkliftMan_Text_0:
# 73 "data/maps/ChanguAirport/scripts.pory"
	.string "I just got my forklift license! I'm\n"
	.string "officially forklift certified!$"

ChanguAirport_EventScript_LoadingCar_Text_0:
# 78 "data/maps/ChanguAirport/scripts.pory"
	.string "I hope the boss lets me go on break\n"
	.string "soon. I'm dying for a kopi latte!$"

ChanguAirport_EventScript_SpottingWorker_Text_0:
# 83 "data/maps/ChanguAirport/scripts.pory"
	.string "It's crucial when you're working around\n"
	.string "heavy machinery to have someone\l"
	.string "watching your back.$"

ChanguAirport_EventScript_PlaneWatcherWorker_Text_0:
# 88 "data/maps/ChanguAirport/scripts.pory"
	.string "I love watching the planes take off and\n"
	.string "land. Modern engineering is incredible.$"

ChanguAirport_SuspiciousWorker_Text_0:
# 95 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, uhhh, you can't go in there.\n"
	.string "Authorised personnel only. Can't you\l"
	.string "read the sign?$"

ChanguAirport_EventScript_SlackerWorker_Text_0:
# 102 "data/maps/ChanguAirport/scripts.pory"
	.string "Please don't tell my shift manager I'm\n"
	.string "out here. I just need a bit of a snooze.\l"
	.string "Actually just thinking about it, I'm\l"
	.string "getting tired. Here, take this.$"

ChanguAirport_EventScript_SlackerWorker_Text_1:
# 110 "data/maps/ChanguAirport/scripts.pory"
	.string "I really need to get back to work. I\n"
	.string "can't be slacking off like this.$"

ChanguAirport_ATCPolice_Text_0:
# 120 "data/maps/ChanguAirport/scripts.pory"
	.string "Go right ahead.$"

ChanguAirport_ATCPolice_Text_1:
# 124 "data/maps/ChanguAirport/scripts.pory"
	.string "Stop. Trainer permit please.$"

ChanguAirport_ATCPolice_Text_2:
# 128 "data/maps/ChanguAirport/scripts.pory"
	.string "I'm gonna have to ask you to move along.\n"
	.string "For security reasons we cannot admit a\l"
	.string "trainer of your class.$"

ChanguAirport_EventScript_TerminalWorker_Text_0:
# 152 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, Orchard Avenue's still a building\n"
	.string "site. The boss is waiting on a word from\l"
	.string "Larry, over at the Gym in Changu City.$"

ChanguAirport_EventScript_MulchSeller_Text_0:
# 162 "data/maps/ChanguAirport/scripts.pory"
	.string "I cut the grass for the whole airport.\n"
	.string "You wouldn't believe how much mulch it\l"
	.string "makes!\p"
	.string "It's wasted on me, though. If you ever\n"
	.string "find yourself with a vegetable patch,\l"
	.string "come and see me.$"

ChanguAirport_EventScript_MulchSeller_Text_1:
# 166 "data/maps/ChanguAirport/scripts.pory"
	.string "I cut the grass for the whole airport,\n"
	.string "and it all ends up as mulch. Want some\l"
	.string "for that farm of yours?$"

ChanguAirport_EventScript_MulchSeller_Text_2:
# 178 "data/maps/ChanguAirport/scripts.pory"
	.string "One bag for each row, remember. Happy\n"
	.string "growing!$"

ChanguAirport_EventScript_MulchSeller_Text_3:
# 180 "data/maps/ChanguAirport/scripts.pory"
	.string "One bag for each row, remember. I'm\n"
	.string "working on some better mixes, so come\l"
	.string "back when you've a few more badges!$"
