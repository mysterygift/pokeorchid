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
# 12 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_3
	return

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_1
	goto ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

ChanguAirport_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 10 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_TEMP_2
	return


ChanguAirport_EventScript_TownSign::
# 18 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign0::
# 22 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_Sign0_1
# 27 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_1, MSGBOX_SIGN
	return

ChanguAirport_EventScript_Sign0_1:
# 24 "data/maps/ChanguAirport/scripts.pory"
	callnative OrchardAvenue_BufferName
# 25 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign0_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_Sign1::
# 32 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


ChanguAirport_EventScript_TouristMan::
# 36 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TouristMan_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_PermitMan::
# 40 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_PermitMan_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_TouristWoman::
# 44 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TouristWoman_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_OrchardWorker::
# 48 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_OrchardWorker_1
# 51 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_OrchardWorker_Text_1, MSGBOX_NPC
	return

ChanguAirport_EventScript_OrchardWorker_1:
# 49 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_OrchardWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_Magneton::
# 56 "data/maps/ChanguAirport/scripts.pory"
	lock
# 57 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 58 "data/maps/ChanguAirport/scripts.pory"
	playmoncry SPECIES_MAGNETON, 0
# 59 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_Magneton_Text_0, MSGBOX_NPC
# 60 "data/maps/ChanguAirport/scripts.pory"
	waitmoncry
# 61 "data/maps/ChanguAirport/scripts.pory"
	release
	end


ChanguAirport_EventScript_BerryDelivery::
# 66 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguAirport_EventScript_BerryDelivery_2
# 69 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_BerryDelivery_Text_1, MSGBOX_NPC
ChanguAirport_EventScript_BerryDelivery_1:
	end

ChanguAirport_EventScript_BerryDelivery_2:
# 67 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_BerryDelivery_Text_0, MSGBOX_NPC
	goto ChanguAirport_EventScript_BerryDelivery_1


ChanguAirport_EventScript_ForkliftMan::
# 75 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_ForkliftMan_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_LoadingCar::
# 80 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_LoadingCar_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_SpottingWorker::
# 85 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SpottingWorker_Text_0, MSGBOX_NPC
	end


ChanguAirport_EventScript_PlaneWatcherWorker::
# 90 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_PlaneWatcherWorker_Text_0, MSGBOX_NPC
	end


ChanguAirport_SuspiciousWorker::
# 96 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_SuspiciousWorker_Text_0, MSGBOX_NPC
	return


ChanguAirport_EventScript_SlackerWorker::
# 100 "data/maps/ChanguAirport/scripts.pory"
	lock
# 101 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 102 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_RECEIVED_TM_REST, ChanguAirport_EventScript_SlackerWorker_2
ChanguAirport_EventScript_SlackerWorker_1:
# 111 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SlackerWorker_Text_1, MSGBOX_DEFAULT
# 112 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_EventScript_SlackerWorker_2:
# 103 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_SlackerWorker_Text_0, MSGBOX_DEFAULT
# 104 "data/maps/ChanguAirport/scripts.pory"
	giveitem ITEM_TM_REST, 1
# 105 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguAirport_EventScript_SlackerWorker_5
ChanguAirport_EventScript_SlackerWorker_4:
# 109 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_RECEIVED_TM_REST
	goto ChanguAirport_EventScript_SlackerWorker_1

ChanguAirport_EventScript_SlackerWorker_5:
# 107 "data/maps/ChanguAirport/scripts.pory"
	goto Common_EventScript_ShowBagIsFull
	goto ChanguAirport_EventScript_SlackerWorker_4


ChanguAirport_ATCPolice::
# 118 "data/maps/ChanguAirport/scripts.pory"
	lock
# 119 "data/maps/ChanguAirport/scripts.pory"
	faceplayer
# 120 "data/maps/ChanguAirport/scripts.pory"
	goto_if_set FLAG_CHANGU_AIRPORT_ATC_CLEARED, ChanguAirport_ATCPolice_2
# 125 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_1, MSGBOX_DEFAULT
# 126 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 127 "data/maps/ChanguAirport/scripts.pory"
	delay 30
# 128 "data/maps/ChanguAirport/scripts.pory"
	goto_if_unset FLAG_BADGE06_GET, ChanguAirport_ATCPolice_5
# 133 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_0, MSGBOX_DEFAULT
# 134 "data/maps/ChanguAirport/scripts.pory"
	closemessage
# 135 "data/maps/ChanguAirport/scripts.pory"
	compare VAR_FACING, DIR_EAST
	goto_if_eq ChanguAirport_ATCPolice_8
ChanguAirport_ATCPolice_7:
# 140 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_ATC_GUARD, ChanguAirport_ATCPolice_Movement_1
# 141 "data/maps/ChanguAirport/scripts.pory"
	waitmovement LOCALID_ATC_GUARD
# 143 "data/maps/ChanguAirport/scripts.pory"
	setobjectxyperm LOCALID_ATC_GUARD, 30, 31
# 144 "data/maps/ChanguAirport/scripts.pory"
	setflag FLAG_CHANGU_AIRPORT_ATC_CLEARED
# 145 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_2:
# 121 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_0, MSGBOX_DEFAULT
# 122 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_5:
# 129 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_ATCPolice_Text_2, MSGBOX_DEFAULT
# 130 "data/maps/ChanguAirport/scripts.pory"
	release
	end

ChanguAirport_ATCPolice_8:
# 137 "data/maps/ChanguAirport/scripts.pory"
	applymovement LOCALID_PLAYER, ChanguAirport_ATCPolice_Movement_0
# 138 "data/maps/ChanguAirport/scripts.pory"
	waitmovement LOCALID_PLAYER
	goto ChanguAirport_ATCPolice_7


ChanguAirport_EventScript_TerminalWorker::
# 153 "data/maps/ChanguAirport/scripts.pory"
	msgbox ChanguAirport_EventScript_TerminalWorker_Text_0, MSGBOX_NPC
	return


# 137 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_ATCPolice_Movement_0:
# 137 "data/maps/ChanguAirport/scripts.pory"
	walk_down
# 137 "data/maps/ChanguAirport/scripts.pory"
	face_up
	step_end

# 140 "data/maps/ChanguAirport/scripts.pory"
ChanguAirport_ATCPolice_Movement_1:
# 140 "data/maps/ChanguAirport/scripts.pory"
	walk_left
# 140 "data/maps/ChanguAirport/scripts.pory"
	face_down
	step_end

ChanguAirport_EventScript_TownSign_Text_0:
# 18 "data/maps/ChanguAirport/scripts.pory"
	.string "Changu Airport\n"
	.string "“Tosa's door to the world.”$"

ChanguAirport_EventScript_Sign0_Text_0:
# 25 "data/maps/ChanguAirport/scripts.pory"
	.string "{STR_VAR_1}\n"
	.string "{STR_VAR_2}$"

ChanguAirport_EventScript_Sign0_Text_1:
# 27 "data/maps/ChanguAirport/scripts.pory"
	.string "ORCHARD AVENUE\n"
	.string "Closed for refurbishment.$"

ChanguAirport_EventScript_Sign1_Text_0:
# 32 "data/maps/ChanguAirport/scripts.pory"
	.string "PELIPAIR Cargo Terminal\n"
	.string "Airside personnel only.$"

ChanguAirport_EventScript_TouristMan_Text_0:
# 36 "data/maps/ChanguAirport/scripts.pory"
	.string "Nearly 7000 flights land at Changu\n"
	.string "Airport every week. That's about one\l"
	.string "plane every 90 seconds!$"

ChanguAirport_EventScript_PermitMan_Text_0:
# 40 "data/maps/ChanguAirport/scripts.pory"
	.string "I spent my weekend getting my\n"
	.string "paperwork ready for my Pokémon. I hope\l"
	.string "it's all okay.$"

ChanguAirport_EventScript_TouristWoman_Text_0:
# 44 "data/maps/ChanguAirport/scripts.pory"
	.string "I just flew in from Paldea! Is it always\n"
	.string "this humid?$"

ChanguAirport_EventScript_OrchardWorker_Text_0:
# 49 "data/maps/ChanguAirport/scripts.pory"
	.string "Looks like that building outside the\n"
	.string "gates is finally done!$"

ChanguAirport_EventScript_OrchardWorker_Text_1:
# 51 "data/maps/ChanguAirport/scripts.pory"
	.string "They're doing up that building outside\n"
	.string "the gates. Some big shot from Unova is\l"
	.string "putting it together.$"

ChanguAirport_EventScript_Magneton_Text_0:
# 59 "data/maps/ChanguAirport/scripts.pory"
	.string "Zzzzzzzzzzzzzzzzz...$"

ChanguAirport_EventScript_BerryDelivery_Text_0:
# 67 "data/maps/ChanguAirport/scripts.pory"
	.string "Ugh, why did they schedule for me to\n"
	.string "deliver these berries today? The\l"
	.string "market's not even finished!$"

ChanguAirport_EventScript_BerryDelivery_Text_1:
# 69 "data/maps/ChanguAirport/scripts.pory"
	.string "If you're not here to help me shift\n"
	.string "these crates of berries, move along!$"

ChanguAirport_EventScript_ForkliftMan_Text_0:
# 75 "data/maps/ChanguAirport/scripts.pory"
	.string "I just got my forklift license! I'm\n"
	.string "officially forklift certified!$"

ChanguAirport_EventScript_LoadingCar_Text_0:
# 80 "data/maps/ChanguAirport/scripts.pory"
	.string "I hope the boss lets me go on break\n"
	.string "soon. I'm dying for a kopi latte!$"

ChanguAirport_EventScript_SpottingWorker_Text_0:
# 85 "data/maps/ChanguAirport/scripts.pory"
	.string "It's crucial when you're working around\n"
	.string "heavy machinery to have someone\l"
	.string "watching your back.$"

ChanguAirport_EventScript_PlaneWatcherWorker_Text_0:
# 90 "data/maps/ChanguAirport/scripts.pory"
	.string "I love watching the planes take off and\n"
	.string "land. Modern engineering is incredible.$"

ChanguAirport_SuspiciousWorker_Text_0:
# 96 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, uhhh, you can't go in there.\n"
	.string "Authorised personnel only. Can't you\l"
	.string "read the sign?$"

ChanguAirport_EventScript_SlackerWorker_Text_0:
# 103 "data/maps/ChanguAirport/scripts.pory"
	.string "Please don't tell my shift manager I'm\n"
	.string "out here. I just need a bit of a snooze.\l"
	.string "Actually just thinking about it, I'm\l"
	.string "getting tired. Here, take this.$"

ChanguAirport_EventScript_SlackerWorker_Text_1:
# 111 "data/maps/ChanguAirport/scripts.pory"
	.string "I really need to get back to work. I\n"
	.string "can't be slacking off like this.$"

ChanguAirport_ATCPolice_Text_0:
# 121 "data/maps/ChanguAirport/scripts.pory"
	.string "Go right ahead.$"

ChanguAirport_ATCPolice_Text_1:
# 125 "data/maps/ChanguAirport/scripts.pory"
	.string "Stop. Trainer permit please.$"

ChanguAirport_ATCPolice_Text_2:
# 129 "data/maps/ChanguAirport/scripts.pory"
	.string "I'm gonna have to ask you to move along.\n"
	.string "For security reasons we cannot admit a\l"
	.string "trainer of your class.$"

ChanguAirport_EventScript_TerminalWorker_Text_0:
# 153 "data/maps/ChanguAirport/scripts.pory"
	.string "Sorry, Orchard Avenue's still a building\n"
	.string "site. The boss is waiting on a word from\l"
	.string "Larry, over at the Gym in Changu City.$"
