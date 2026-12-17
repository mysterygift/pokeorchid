WavebreakTown_MapScripts::
# 3 "data/maps/WavebreakTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/WavebreakTown/scripts.pory"
	setflag FLAG_VISITED_WAVEBREAK_TOWN
# 5 "data/maps/WavebreakTown/scripts.pory"
	goto_if_unset FLAG_SYS_GAME_CLEAR, WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

WavebreakTown_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/WavebreakTown/scripts.pory"
	setflag FLAG_TEMP_1
	return


WavebreakTown_EventScript_TownSign::
# 12 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


WavebreakTown_EventScript_Npc1::
# 16 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq WavebreakTown_EventScript_Npc1_1
# 18 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq WavebreakTown_EventScript_Npc1_2
# 20 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge WavebreakTown_EventScript_Npc1_3
# 23 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc1_Text_3, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc1_1:
# 17 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc1_2:
# 19 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc1_3:
# 21 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc1_Text_2, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc2::
# 28 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc3::
# 32 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq WavebreakTown_EventScript_Npc3_1
# 32 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq WavebreakTown_EventScript_Npc3_1
# 34 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge WavebreakTown_EventScript_Npc3_2
# 37 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc3_Text_2, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc3_1:
# 33 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc3_Text_0, MSGBOX_NPC
	return

WavebreakTown_EventScript_Npc3_2:
# 35 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc3_Text_1, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc4::
# 42 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc5::
# 46 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc6::
# 50 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc6_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Npc7::
# 54 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Npc7_Text_0, MSGBOX_NPC
	return


WavebreakTown_EventScript_Stern::
# 59 "data/maps/WavebreakTown/scripts.pory"
	lock
# 60 "data/maps/WavebreakTown/scripts.pory"
	faceplayer
# 61 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_TIKSI_STORY, 3
	goto_if_lt WavebreakTown_EventScript_Stern_2
# 67 "data/maps/WavebreakTown/scripts.pory"
	call PakLast_EventScript_Stern
# 68 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq WavebreakTown_EventScript_Stern_8
WavebreakTown_EventScript_Stern_1:
# 73 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_3, MSGBOX_YESNO
# 74 "data/maps/WavebreakTown/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq WavebreakTown_EventScript_Stern_6
# 79 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_5
# 80 "data/maps/WavebreakTown/scripts.pory"
	closemessage
# 81 "data/maps/WavebreakTown/scripts.pory"
	playse SE_SHIP
# 82 "data/maps/WavebreakTown/scripts.pory"
	fadescreen FADE_TO_BLACK
# 83 "data/maps/WavebreakTown/scripts.pory"
	delay 60
# 84 "data/maps/WavebreakTown/scripts.pory"
	warpsilent MAP_FURONG_VILLAGE, 22, 11
# 85 "data/maps/WavebreakTown/scripts.pory"
	waitstate
# 86 "data/maps/WavebreakTown/scripts.pory"
	release
	return

WavebreakTown_EventScript_Stern_2:
# 62 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_0
# 63 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_1
# 64 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_2
# 65 "data/maps/WavebreakTown/scripts.pory"
	setvar VAR_TIKSI_STORY, 3
	goto WavebreakTown_EventScript_Stern_1

WavebreakTown_EventScript_Stern_6:
# 75 "data/maps/WavebreakTown/scripts.pory"
	msgbox WavebreakTown_EventScript_Stern_Text_4
# 76 "data/maps/WavebreakTown/scripts.pory"
	release
	end

WavebreakTown_EventScript_Stern_8:
# 69 "data/maps/WavebreakTown/scripts.pory"
	call PakStory_EventScript_Stern
# 70 "data/maps/WavebreakTown/scripts.pory"
	call ChoiTiksi_EventScript_NightmareAgain
	goto WavebreakTown_EventScript_Stern_1


WavebreakTown_EventScript_TownSign_Text_0:
# 12 "data/maps/WavebreakTown/scripts.pory"
	.string "Wavebreak Town\n"
	.string "“Tosa's first harbour.”$"

WavebreakTown_EventScript_Npc1_Text_0:
# 17 "data/maps/WavebreakTown/scripts.pory"
	.string "It rained all week here. We were never\n"
	.string "short, you know.$"

WavebreakTown_EventScript_Npc1_Text_1:
# 19 "data/maps/WavebreakTown/scripts.pory"
	.string "Somebody came here about the rally!\n"
	.string "They were lost, but they had some tea.$"

WavebreakTown_EventScript_Npc1_Text_2:
# 21 "data/maps/WavebreakTown/scripts.pory"
	.string "Nobody came here with a petition, but\n"
	.string "then nobody ever does.$"

WavebreakTown_EventScript_Npc1_Text_3:
# 23 "data/maps/WavebreakTown/scripts.pory"
	.string "Wavebreak was Tosa's first port, you\n"
	.string "know. Then Tosa Port opened and the\l"
	.string "ships stopped coming.$"

WavebreakTown_EventScript_Npc2_Text_0:
# 28 "data/maps/WavebreakTown/scripts.pory"
	.string "Nobody's left to scare the Pokémon off,\n"
	.string "so the fishing's never been better.$"

WavebreakTown_EventScript_Npc3_Text_0:
# 33 "data/maps/WavebreakTown/scripts.pory"
	.string "My husband worked the docks here for\n"
	.string "forty years. Now the only thing that\l"
	.string "washes in is seaweed.$"

WavebreakTown_EventScript_Npc3_Text_1:
# 35 "data/maps/WavebreakTown/scripts.pory"
	.string "A man from Changu tried to buy my rain\n"
	.string "barrel. He'd never seen one before.$"

WavebreakTown_EventScript_Npc3_Text_2:
# 37 "data/maps/WavebreakTown/scripts.pory"
	.string "We've a full rain barrel and nobody to\n"
	.string "share it with. It's quite a feeling.$"

WavebreakTown_EventScript_Npc4_Text_0:
# 42 "data/maps/WavebreakTown/scripts.pory"
	.string "Smugglers love a quiet harbour. Just\n"
	.string "saying.$"

WavebreakTown_EventScript_Npc5_Text_0:
# 46 "data/maps/WavebreakTown/scripts.pory"
	.string "The fish bite best under these trees at\n"
	.string "the north end. Shade on the water, see?$"

WavebreakTown_EventScript_Npc6_Text_0:
# 50 "data/maps/WavebreakTown/scripts.pory"
	.string "Left my spare rods by the Centre. If\n"
	.string "they're gone, so's my luck.$"

WavebreakTown_EventScript_Npc7_Text_0:
# 54 "data/maps/WavebreakTown/scripts.pory"
	.string "That old sailor's boat goes places my\n"
	.string "line never reaches. Wonder what bites\l"
	.string "out there.$"

WavebreakTown_EventScript_Stern_Text_0:
# 62 "data/maps/WavebreakTown/scripts.pory"
	.string "There you are, {PLAYER}. Look at this\n"
	.string "old tub. Not much, is she?\p"
	.string "She's a smuggling ship. Team Torrent ran\n"
	.string "her out of this dock at night, when\l"
	.string "nobody was left in Wavebreak to ask\l"
	.string "questions.$"

WavebreakTown_EventScript_Stern_Text_1:
# 63 "data/maps/WavebreakTown/scripts.pory"
	.string "I've read her log. It's the same course\n"
	.string "every time: Tiksi, the land across the\l"
	.string "water. Tosa and Tiksi have hardly\l"
	.string "spoken in a hundred years.\p"
	.string "Her last crossing took a full crew over.\n"
	.string "She came back with barely enough hands\l"
	.string "to steer.$"

WavebreakTown_EventScript_Stern_Text_2:
# 64 "data/maps/WavebreakTown/scripts.pory"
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
# 73 "data/maps/WavebreakTown/scripts.pory"
	.string "She still floats, and I know the course.\n"
	.string "Shall we sail for Tiksi?$"

WavebreakTown_EventScript_Stern_Text_4:
# 75 "data/maps/WavebreakTown/scripts.pory"
	.string "Take your time. I'll see to her engine.$"

WavebreakTown_EventScript_Stern_Text_5:
# 79 "data/maps/WavebreakTown/scripts.pory"
	.string "Then come aboard. Mind the third plank.$"
