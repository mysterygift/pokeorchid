PowerPlant_Hall_1F_MapScripts::
# 5 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PowerPlant_OnTransition
# 6 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, PowerPlant_OnLoad
	.byte 0


PowerPlant_Hall_EventScript_Mo::
# 12 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_Mo_Text_0, MSGBOX_NPC
	return


PowerPlant_Hall_EventScript_SweeperAfter::
# 16 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_SweeperAfter_Text_0, MSGBOX_NPC
	return


PowerPlant_Hall_EventScript_StandbySet1::
# 22 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	setvar VAR_0x8004, 0
# 23 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	goto PowerPlant_Hall_EventScript_StandbySet
	return


PowerPlant_Hall_EventScript_StandbySet2::
# 27 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	setvar VAR_0x8004, 1
# 28 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	goto PowerPlant_Hall_EventScript_StandbySet
	return


PowerPlant_Hall_EventScript_StandbySet::
# 32 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	lockall
# 33 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	callnative PowerPlant_StartStandbySet
# 34 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	switch VAR_RESULT
# 35 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	case PLANT_TURBINE_CALM, PowerPlant_Hall_EventScript_StandbySet_3
# 37 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	case PLANT_TURBINE_TURNING, PowerPlant_Hall_EventScript_StandbySet_4
# 39 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	case PLANT_TURBINE_STARTED, PowerPlant_Hall_EventScript_StandbySet_5
PowerPlant_Hall_EventScript_StandbySet_1:
# 46 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	releaseall
	end

PowerPlant_Hall_EventScript_StandbySet_3:
# 36 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_StandbySet_Text_0
	goto PowerPlant_Hall_EventScript_StandbySet_1

PowerPlant_Hall_EventScript_StandbySet_4:
# 38 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_StandbySet_Text_1
	goto PowerPlant_Hall_EventScript_StandbySet_1

PowerPlant_Hall_EventScript_StandbySet_5:
# 40 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	playse SE_SWITCH
# 41 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	delay 16
# 42 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	playse SE_TRUCK_DOOR
# 43 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	delay 20
# 44 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_StandbySet_Text_2
	goto PowerPlant_Hall_EventScript_StandbySet_1


PowerPlant_Hall_EventScript_LiftDoor::
# 51 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	lockall
# 52 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	setvar VAR_0x8004, PLANT_DOOR_OF_LIFT
# 53 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	callnative PowerPlant_ReadDoor
# 54 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	compare VAR_RESULT, PLANT_DOOR_OPEN
	goto_if_eq PowerPlant_Hall_EventScript_LiftDoor_2
# 57 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_LiftDoor_Text_1
PowerPlant_Hall_EventScript_LiftDoor_1:
# 59 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	releaseall
	end

PowerPlant_Hall_EventScript_LiftDoor_2:
# 55 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_LiftDoor_Text_0
	goto PowerPlant_Hall_EventScript_LiftDoor_1


PowerPlant_Hall_EventScript_WorkshopWorker::
# 66 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_WorkshopWorker_Text_0, MSGBOX_NPC
	return


PowerPlant_Hall_EventScript_Osman::
# 70 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_single TRAINER_OSMAN, PowerPlant_Hall_Text_OsmanIntro, PowerPlant_Hall_Text_OsmanDefeat
# 71 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_Osman_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_Lim::
# 78 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_single TRAINER_LIM, PowerPlant_Hall_Text_LimIntro, PowerPlant_Hall_Text_LimDefeat
# 79 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_Lim_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_Percy::
# 86 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_single TRAINER_PERCY, PowerPlant_Hall_Text_PercyIntro, PowerPlant_Hall_Text_PercyDefeat
# 87 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_Percy_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_Chua::
# 94 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_single TRAINER_CHUA, PowerPlant_Hall_Text_ChuaIntro, PowerPlant_Hall_Text_ChuaDefeat
# 95 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_Chua_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_Jax::
# 102 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_single TRAINER_JAX, PowerPlant_Hall_Text_JaxIntro, PowerPlant_Hall_Text_JaxDefeat
# 103 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_Jax_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_GalleryGruntM::
# 110 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_double TRAINER_GRUNTS_POWER_PLANT, PowerPlant_Hall_Text_GalleryGruntMIntro, PowerPlant_Hall_Text_GalleryGruntMDefeat, PowerPlant_Hall_Text_GalleryGruntsOneMon
# 111 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_GalleryGruntM_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_GalleryGruntF::
# 118 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_double TRAINER_GRUNTS_POWER_PLANT, PowerPlant_Hall_Text_GalleryGruntFIntro, PowerPlant_Hall_Text_GalleryGruntFDefeat, PowerPlant_Hall_Text_GalleryGruntsOneMon
# 119 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_GalleryGruntF_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_Nadir::
# 130 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_single TRAINER_NADIR, PowerPlant_Hall_Text_NadirIntro, PowerPlant_Hall_Text_NadirDefeat
# 131 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_Nadir_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_Tan::
# 138 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_single TRAINER_TAN, PowerPlant_Hall_Text_TanIntro, PowerPlant_Hall_Text_TanDefeat
# 139 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_Tan_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_GantryGrunt::
# 146 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_POWER_PLANT_1, PowerPlant_Hall_Text_GantryGruntIntro, PowerPlant_Hall_Text_GantryGruntDefeat
# 147 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	msgbox PowerPlant_Hall_EventScript_GantryGrunt_Text_0, MSGBOX_AUTOCLOSE
	end


PowerPlant_Hall_EventScript_Mo_Text_0:
# 12 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Mo: There you are. The batteries give us\n"
	.string "5 MW in here. Everything else is going\l"
	.string "down to the basement, and I can't see\l"
	.string "what for.\p"
	.string "The lift's in the gallery at the back,\n"
	.string "and the only way there is along the\l"
	.string "gantries upstairs.\p"
	.string "Go on. I'll keep this door open.$"

PowerPlant_Hall_EventScript_SweeperAfter_Text_0:
# 16 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Two days of sweeping, and it's nearly\n"
	.string "back to normal. Go anywhere you like.$"

PowerPlant_Hall_EventScript_StandbySet_Text_0:
# 36 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "It's a standby set. It's switched off.$"

PowerPlant_Hall_EventScript_StandbySet_Text_1:
# 38 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "The standby set is running.\n"
	.string "It adds 1 MW to the Hall's supply.$"

PowerPlant_Hall_EventScript_StandbySet_Text_2:
# 44 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "The standby set coughs, and runs.\n"
	.string "It adds 1 MW to the Hall's supply!$"

PowerPlant_Hall_EventScript_LiftDoor_Text_0:
# 55 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "It's the lift to the basement. Its doors\n"
	.string "are open.$"

PowerPlant_Hall_EventScript_LiftDoor_Text_1:
# 57 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "It's the lift to the basement. It has no\n"
	.string "power.$"

PowerPlant_Hall_EventScript_WorkshopWorker_Text_0:
# 66 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Those stairs go up to the west gantry.\n"
	.string "There's a beam from it to the first\l"
	.string "island.\p"
	.string "If you fall, you'll land on the hall floor.\n"
	.string "Some of us do it to save the stairs.$"

PowerPlant_Hall_EventScript_Osman_Text_0:
# 71 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "There are two standby sets in here, one\n"
	.string "in the Store and one in the Cooling\l"
	.string "room.\p"
	.string "They're worth 1 MW each. Start them\n"
	.string "when you can.$"

PowerPlant_Hall_EventScript_Lim_Text_0:
# 79 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "The Control room is through there. Its\n"
	.string "board's on the wall between the\l"
	.string "generators.\p"
	.string "It only wants 1 MW.$"

PowerPlant_Hall_EventScript_Percy_Text_0:
# 87 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "One of these boards moves a bridge\n"
	.string "upstairs. I've been sending it in and\l"
	.string "out all morning.$"

PowerPlant_Hall_EventScript_Chua_Text_0:
# 95 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Take the stairs. The Crane bridge joins\n"
	.string "the two islands, and its board is up\l"
	.string "there on the wall.$"

PowerPlant_Hall_EventScript_Jax_Text_0:
# 103 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "That machine behind me is a standby\n"
	.string "set. Give it a thump and it goes.\p"
	.string "I mean, press the button.$"

PowerPlant_Hall_EventScript_GalleryGruntM_Text_0:
# 111 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Take the lift, then. Shelly's down there,\n"
	.string "and she's in a mood.$"

PowerPlant_Hall_EventScript_GalleryGruntF_Text_0:
# 119 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "It doesn't matter. You can't switch it\n"
	.string "off now. I don't think anybody can.$"

PowerPlant_Hall_EventScript_Nadir_Text_0:
# 131 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "They went along to the gallery. The\n"
	.string "North bridge is the only way, and its\l"
	.string "board's down in the Store.$"

PowerPlant_Hall_EventScript_Tan_Text_0:
# 139 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Arms out, look ahead, and don't stop.\n"
	.string "It's when you stop that you wobble.$"

PowerPlant_Hall_EventScript_GantryGrunt_Text_0:
# 147 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "There are two more on the lift. They're\n"
	.string "better than me. Everyone's better than\l"
	.string "me.$"

PowerPlant_Hall_Text_OsmanIntro::
# 74 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "The generators have stopped, and the\n"
	.string "meters say they're running. One of us is\l"
	.string "lying!$"

PowerPlant_Hall_Text_OsmanDefeat::
# 75 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "It isn't you.$"

PowerPlant_Hall_Text_LimIntro::
# 82 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "They had passes. They had helmets and\n"
	.string "everything. What have you got?$"

PowerPlant_Hall_Text_LimDefeat::
# 83 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Better Pokémon than they had.$"

PowerPlant_Hall_Text_PercyIntro::
# 90 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "I came on the visitors' tour, and I'm not\n"
	.string "leaving until somebody's looked at my\l"
	.string "Rotom!$"

PowerPlant_Hall_Text_PercyDefeat::
# 91 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Thank you for looking.$"

PowerPlant_Hall_Text_ChuaIntro::
# 98 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "The Control room is closed to visitors.\n"
	.string "Today that means everybody!$"

PowerPlant_Hall_Text_ChuaDefeat::
# 99 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "All right. It's open to you.$"

PowerPlant_Hall_Text_JaxIntro::
# 106 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "This room's got the best echo in the\n"
	.string "building. Listen!$"

PowerPlant_Hall_Text_JaxDefeat::
# 107 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "It echoes when you lose, too.$"

PowerPlant_Hall_Text_GalleryGruntMIntro::
# 114 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "The lift's out of order. We're the ones\n"
	.string "who put it out of order!$"

PowerPlant_Hall_Text_GalleryGruntMDefeat::
# 115 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "We should have taken the stairs.$"

PowerPlant_Hall_Text_GalleryGruntFIntro::
# 122 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Nobody goes down there. Not until it's\n"
	.string "finished!$"

PowerPlant_Hall_Text_GalleryGruntFDefeat::
# 123 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "I said we should guard the stairs.\n"
	.string "Nobody listens.$"

PowerPlant_Hall_Text_GalleryGruntsOneMon::
# 125 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "There are two of us. Come back with two\n"
	.string "Pokémon and we'll make it fair.$"

PowerPlant_Hall_Text_NadirIntro::
# 134 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Nobody's meant to be up here. Not me,\n"
	.string "not you, and not them!$"

PowerPlant_Hall_Text_NadirDefeat::
# 135 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "Then I'll go back to being scared.$"

PowerPlant_Hall_Text_TanIntro::
# 142 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "I'm not going back over that beam. So\n"
	.string "whatever you are, I'll have to face you\l"
	.string "here!$"

PowerPlant_Hall_Text_TanDefeat::
# 143 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "All right. Over you go.$"

PowerPlant_Hall_Text_GantryGruntIntro::
# 150 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "You came over the beams? On purpose?\n"
	.string "Who does that?$"

PowerPlant_Hall_Text_GantryGruntDefeat::
# 151 "data/maps/PowerPlant_Hall_1F/scripts.pory"
	.string "I was looking down. You shouldn't look\n"
	.string "down.$"
