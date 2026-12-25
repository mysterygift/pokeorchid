WavebreakTown_MapScripts::
# 7 "data/maps/WavebreakTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/WavebreakTown/scripts.pory"
	setflag FLAG_VISITED_WAVEBREAK_TOWN
# 9 "data/maps/WavebreakTown/scripts.pory"
	goto_if_unset FLAG_SYS_GAME_CLEAR, WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/WavebreakTown/scripts.pory"
	call WavebreakTown_EventScript_IsSailorAtDock
# 13 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 16 "data/maps/WavebreakTown/scripts.pory"
	goto_if_set FLAG_SYS_GAME_CLEAR, WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	return

WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 10 "data/maps/WavebreakTown/scripts.pory"
	setflag FLAG_TEMP_1
	goto WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 14 "data/maps/WavebreakTown/scripts.pory"
	setflag FLAG_TEMP_2
# 15 "data/maps/WavebreakTown/scripts.pory"
	setflag FLAG_TEMP_3
	return

WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 17 "data/maps/WavebreakTown/scripts.pory"
	setflag FLAG_TEMP_3
	return


WavebreakTown_EventScript_IsSailorAtDock::
# 27 "data/maps/WavebreakTown/scripts.pory"
	checktrainerflag TRAINER_OLD_SAILOR
	goto_if 1, WavebreakTown_EventScript_IsSailorAtDock_2
# 27 "data/maps/WavebreakTown/scripts.pory"
	goto_if_set FLAG_VOYAGE_SEVII, WavebreakTown_EventScript_IsSailorAtDock_2
# 30 "data/maps/WavebreakTown/scripts.pory"
	setvar VAR_RESULT, FALSE
WavebreakTown_EventScript_IsSailorAtDock_1:
	return

WavebreakTown_EventScript_IsSailorAtDock_2:
# 28 "data/maps/WavebreakTown/scripts.pory"
	setvar VAR_RESULT, TRUE
	goto WavebreakTown_EventScript_IsSailorAtDock_1


WavebreakTown_EventScript_TownSign::
# 36 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


WavebreakTown_EventScript_Npc1::
# 40 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq WavebreakTown_EventScript_Npc1_1
# 42 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq WavebreakTown_EventScript_Npc1_2
# 44 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge WavebreakTown_EventScript_Npc1_3
# 47 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc1_Text_3, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc1_1:
# 41 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc1_2:
# 43 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc1_3:
# 45 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc1_Text_2, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc2::
# 52 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc3::
# 56 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq WavebreakTown_EventScript_Npc3_1
# 56 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq WavebreakTown_EventScript_Npc3_1
# 58 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge WavebreakTown_EventScript_Npc3_2
# 61 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc3_Text_2, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc3_1:
# 57 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc3_2:
# 59 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc3_Text_1, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc4::
# 66 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc5::
# 70 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc6::
# 74 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc6_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc7::
# 78 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc7_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Stern::
# 83 "data/maps/WavebreakTown/scripts.pory"
	lock
# 84 "data/maps/WavebreakTown/scripts.pory"
	faceplayer
# 85 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_TIKSI_STORY, 3
	goto_if_lt WavebreakTown_EventScript_Stern_2
# 91 "data/maps/WavebreakTown/scripts.pory"
	call PakLast_EventScript_Stern
# 92 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq WavebreakTown_EventScript_Stern_8
WavebreakTown_EventScript_Stern_1:
# 97 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_3, MSGBOX_YESNO
# 98 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq WavebreakTown_EventScript_Stern_6
# 103 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_5
# 104 "data/maps/WavebreakTown/scripts.pory"
	closemessage
# 105 "data/maps/WavebreakTown/scripts.pory"
	playse SE_SHIP
# 106 "data/maps/WavebreakTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 107 "data/maps/WavebreakTown/scripts.pory"
	delay 60
# 108 "data/maps/WavebreakTown/scripts.pory"
	warpsilent MAP_FURONG_VILLAGE, 22, 11
# 109 "data/maps/WavebreakTown/scripts.pory"
	waitstate
# 110 "data/maps/WavebreakTown/scripts.pory"
	release
	return

WavebreakTown_EventScript_Stern_2:
# 86 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_0
# 87 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_1
# 88 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_2
# 89 "data/maps/WavebreakTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 3
	goto WavebreakTown_EventScript_Stern_1

WavebreakTown_EventScript_Stern_6:
# 99 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_4
# 100 "data/maps/WavebreakTown/scripts.pory"
	release
	end

WavebreakTown_EventScript_Stern_8:
# 93 "data/maps/WavebreakTown/scripts.pory"
	call PakStory_EventScript_Stern
# 94 "data/maps/WavebreakTown/scripts.pory"
	call ChoiTiksi_EventScript_NightmareAgain
	goto WavebreakTown_EventScript_Stern_1


WavebreakTown_EventScript_TownSign_Text_0:
# 36 "data/maps/WavebreakTown/scripts.pory"
	.string "Wavebreak Town\n"
	.string "“Tosa's first harbour.”$"

WavebreakTown_EventScript_Npc1_Text_0:
# 41 "data/maps/WavebreakTown/scripts.pory"
	.string "It rained all week here. We were never\n"
	.string "short, you know.$"

WavebreakTown_EventScript_Npc1_Text_1:
# 43 "data/maps/WavebreakTown/scripts.pory"
	.string "Somebody came here about the rally!\n"
	.string "They were lost, but they had some tea.$"

WavebreakTown_EventScript_Npc1_Text_2:
# 45 "data/maps/WavebreakTown/scripts.pory"
	.string "Nobody came here with a petition, but\n"
	.string "then nobody ever does.$"

WavebreakTown_EventScript_Npc1_Text_3:
# 47 "data/maps/WavebreakTown/scripts.pory"
	.string "Wavebreak was Tosa's first port, you\n"
	.string "know. Then Tosa Port opened and the\l"
	.string "ships stopped coming.$"

WavebreakTown_EventScript_Npc2_Text_0:
# 52 "data/maps/WavebreakTown/scripts.pory"
	.string "Nobody's left to scare the Pokémon off,\n"
	.string "so the fishing's never been better.$"

WavebreakTown_EventScript_Npc3_Text_0:
# 57 "data/maps/WavebreakTown/scripts.pory"
	.string "My husband worked the docks here for\n"
	.string "forty years. Now the only thing that\l"
	.string "washes in is seaweed.$"

WavebreakTown_EventScript_Npc3_Text_1:
# 59 "data/maps/WavebreakTown/scripts.pory"
	.string "A man from Changu tried to buy my rain\n"
	.string "barrel. He'd never seen one before.$"

WavebreakTown_EventScript_Npc3_Text_2:
# 61 "data/maps/WavebreakTown/scripts.pory"
	.string "We've a full rain barrel and nobody to\n"
	.string "share it with. It's quite a feeling.$"

WavebreakTown_EventScript_Npc4_Text_0:
# 66 "data/maps/WavebreakTown/scripts.pory"
	.string "Smugglers love a quiet harbour. Just\n"
	.string "saying.$"

WavebreakTown_EventScript_Npc5_Text_0:
# 70 "data/maps/WavebreakTown/scripts.pory"
	.string "The fish bite best under these trees at\n"
	.string "the north end. Shade on the water, see?$"

WavebreakTown_EventScript_Npc6_Text_0:
# 74 "data/maps/WavebreakTown/scripts.pory"
	.string "Left my spare rods by the Centre. If\n"
	.string "they're gone, so's my luck.$"

WavebreakTown_EventScript_Npc7_Text_0:
# 78 "data/maps/WavebreakTown/scripts.pory"
	.string "That old sailor's boat goes places my\n"
	.string "line never reaches. Wonder what bites\l"
	.string "out there.$"

WavebreakTown_EventScript_Stern_Text_0:
# 86 "data/maps/WavebreakTown/scripts.pory"
	.string "There you are, {PLAYER}. Look at this\n"
	.string "old tub. Not much, is she?\p"
	.string "She's a smuggling ship. Team Torrent ran\n"
	.string "her out of this dock at night, when\l"
	.string "nobody was left in Wavebreak to ask\l"
	.string "questions.$"

WavebreakTown_EventScript_Stern_Text_1:
# 87 "data/maps/WavebreakTown/scripts.pory"
	.string "I've read her log. It's the same course\n"
	.string "every time: Tiksi, the land across the\l"
	.string "water. Tosa and Tiksi have hardly\l"
	.string "spoken in a hundred years.\p"
	.string "Her last crossing took a full crew over.\n"
	.string "She came back with barely enough hands\l"
	.string "to steer.$"

WavebreakTown_EventScript_Stern_Text_2:
# 88 "data/maps/WavebreakTown/scripts.pory"
	.string "So most of them are still there, and I\n"
	.string "want to know why. The League has no say\l"
	.string "in Tiksi, but a Champion can go where\l"
	.string "they like.\p"
	.string "It's hard country: sand, cliffs and wild\n"
	.string "Pokémon stronger than any in Tosa. And\l"
	.string "they'll call you Outsider. They mean no\l"
	.string "harm by it. It's simply what you are,\l"
	.string "over there.$"

WavebreakTown_EventScript_Stern_Text_3:
# 97 "data/maps/WavebreakTown/scripts.pory"
	.string "She still floats, and I know the course.\n"
	.string "Shall we sail for Tiksi?$"

WavebreakTown_EventScript_Stern_Text_4:
# 99 "data/maps/WavebreakTown/scripts.pory"
	.string "Take your time. I'll see to her engine.$"

WavebreakTown_EventScript_Stern_Text_5:
# 103 "data/maps/WavebreakTown/scripts.pory"
	.string "Then come aboard. Mind the third plank.$"
