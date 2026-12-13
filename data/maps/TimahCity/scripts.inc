# 1 "data/maps/TimahCity/scripts.pory"

# 2 "data/maps/TimahCity/scripts.pory"
TimahCity_MapScripts::
# 3 "data/maps/TimahCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TimahCity_OnTransition
# 4 "data/maps/TimahCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TimahCity_OnFrame
# 5 "data/maps/TimahCity/scripts.pory"
	.byte 0
# 6 "data/maps/TimahCity/scripts.pory"

# 7 "data/maps/TimahCity/scripts.pory"
@ Orchid: Professor Palm calls once the first badge is won (VAR_ORCHID_RESEARCH 0 locked, 1 call pending,
# 8 "data/maps/TimahCity/scripts.pory"
@ 2 research unlocked - include/research.h). Arming it here too covers saves that already have the badge.
# 9 "data/maps/TimahCity/scripts.pory"
TimahCity_OnTransition:
# 10 "data/maps/TimahCity/scripts.pory"
	setflag FLAG_VISITED_PETALBURG_CITY
# 11 "data/maps/TimahCity/scripts.pory"
	goto_if_unset FLAG_BADGE01_GET, TimahCity_OnTransition_End
# 12 "data/maps/TimahCity/scripts.pory"
	goto_if_ne VAR_ORCHID_RESEARCH, 0, TimahCity_OnTransition_End
# 13 "data/maps/TimahCity/scripts.pory"
	setvar VAR_ORCHID_RESEARCH, 1
# 14 "data/maps/TimahCity/scripts.pory"
TimahCity_OnTransition_End:
# 15 "data/maps/TimahCity/scripts.pory"
	end
# 16 "data/maps/TimahCity/scripts.pory"

# 17 "data/maps/TimahCity/scripts.pory"
TimahCity_OnFrame:
# 18 "data/maps/TimahCity/scripts.pory"
	map_script_2 VAR_ORCHID_RESEARCH, 1, TimahCity_EventScript_PalmCall
# 19 "data/maps/TimahCity/scripts.pory"
	.2byte 0

TimahCity_EventScript_PalmCall::
# 23 "data/maps/TimahCity/scripts.pory"
	lockall
# 24 "data/maps/TimahCity/scripts.pory"
	playse SE_POKENAV_CALL
# 25 "data/maps/TimahCity/scripts.pory"
	waitse
# 26 "data/maps/TimahCity/scripts.pory"
	pokenavcall TimahCity_Text_PalmCall
# 27 "data/maps/TimahCity/scripts.pory"
	waitmessage
# 28 "data/maps/TimahCity/scripts.pory"
	closemessage
# 29 "data/maps/TimahCity/scripts.pory"
	setvar VAR_ORCHID_RESEARCH, 2
# 30 "data/maps/TimahCity/scripts.pory"
	msgbox TimahCity_EventScript_PalmCall_Text_0, MSGBOX_ROTOM
# 31 "data/maps/TimahCity/scripts.pory"
	releaseall
	return


TimahCity_EventScript_TownSign::
# 39 "data/maps/TimahCity/scripts.pory"
	msgbox TimahCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


TimahCity_EventScript_GymSign::
# 43 "data/maps/TimahCity/scripts.pory"
	msgbox TimahCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


TimahCity_EventScript_Npc1::
# 47 "data/maps/TimahCity/scripts.pory"
	msgbox TimahCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


TimahCity_EventScript_Npc2::
# 51 "data/maps/TimahCity/scripts.pory"
	msgbox TimahCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


TimahCity_EventScript_Npc3::
# 55 "data/maps/TimahCity/scripts.pory"
	msgbox TimahCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


TimahCity_EventScript_Npc4::
# 59 "data/maps/TimahCity/scripts.pory"
	msgbox TimahCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


TimahCity_EventScript_Npc5::
# 63 "data/maps/TimahCity/scripts.pory"
	msgbox TimahCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


TimahCity_EventScript_PalmCall_Text_0:
# 30 "data/maps/TimahCity/scripts.pory"
	.string "Bzzt! Palm's Research is now in the\n"
	.string "QUESTS app!$"

TimahCity_EventScript_TownSign_Text_0:
# 39 "data/maps/TimahCity/scripts.pory"
	.string "Timah City\n"
	.string "“The green heart of the Tosa Reserve.”$"

TimahCity_EventScript_GymSign_Text_0:
# 43 "data/maps/TimahCity/scripts.pory"
	.string "Timah City Pokémon Gym\n"
	.string "Leader: Hana. Grass-type Pokémon.$"

TimahCity_EventScript_Npc1_Text_0:
# 47 "data/maps/TimahCity/scripts.pory"
	.string "Hana is a renowned botanist who\n"
	.string "specialises in cultivating rare orchids.\l"
	.string "Her gym is a gardeners paradise!$"

TimahCity_EventScript_Npc2_Text_0:
# 51 "data/maps/TimahCity/scripts.pory"
	.string "Timah is nestled at the heart of the\n"
	.string "Tosa Reserve. There's a lot to love\l"
	.string "about the clean air and relative\l"
	.string "tranquility here.$"

TimahCity_EventScript_Npc3_Text_0:
# 55 "data/maps/TimahCity/scripts.pory"
	.string "We moved here generations ago when the\n"
	.string "rubber industry was booming in Timah.\l"
	.string "How times have changed.$"

TimahCity_EventScript_Npc4_Text_0:
# 59 "data/maps/TimahCity/scripts.pory"
	.string "Ever since the reservation was\n"
	.string "established, Timah has become a haven\l"
	.string "for Pokémon.$"

TimahCity_EventScript_Npc5_Text_0:
# 63 "data/maps/TimahCity/scripts.pory"
	.string "Mum says I shouldn't disturb Pokémon in\n"
	.string "the reserve. She says they're\l"
	.string "'puro-tec-tid'.$"

TimahCity_Text_PalmCall::
# 34 "data/maps/TimahCity/scripts.pory"
	.string "PALM: {PLAYER}! It's Palm.\n"
	.string "Word travels fast: you beat\l"
	.string "Hana! Congratulations!\p"
	.string "I've sent some field notes to\n"
	.string "your Rotom Phone that I'd like\l"
	.string "you to complete. Look for\l"
	.string "Research in the QUESTS app!$"
