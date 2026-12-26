InkaCity_MapScripts::
# 2 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 27 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD
# 22 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, InkaCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_VISITED_RUSTBORO_CITY
# 6 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_DEFEATED, InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 6 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
# 9 "data/maps/InkaCity/scripts.pory"
	clearflag FLAG_HIDE_INKA_GYM_GUIDE
InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 12 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
# 18 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_TEMP_INKA_HIDE_DARK
# 19 "data/maps/InkaCity/scripts.pory"
	call PalmTrain_EventScript_ReadyCall
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 7 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_HIDE_INKA_GYM_GUIDE
	goto InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 13 "data/maps/InkaCity/scripts.pory"
	setobjectxyperm LOCALID_INKA_PORT_WORKER_2, 9, 15
# 14 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_10
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_10:
# 15 "data/maps/InkaCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD:
# 28 "data/maps/InkaCity/scripts.pory"
	goto_if_unset FLAG_POWER_PLANT_SAVED, InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_2
InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 31 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 32 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 29 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_ShutRoad
	goto InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_1

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 33 "data/maps/InkaCity/scripts.pory"
	setmetatile 10, 13, METATILE_Slateport_ColdStorage_Door, TRUE
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 23 "data/maps/InkaCity/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, InkaCity_EventScript_LightsBack
# 24 "data/maps/InkaCity/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, PalmTrain_EventScript_Call
	.2byte 0


InkaCity_EventScript_TownSign::
# 39 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_GymSign::
# 43 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Sign3::
# 47 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Sign4::
# 51 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Sign4_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Npc1::
# 55 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 56 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc1_1
# 58 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc1_2
# 61 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc1_1:
# 57 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc1_2:
# 59 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


InkaCity_EventScript_Npc2::
# 66 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 67 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc2_1
# 69 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq InkaCity_EventScript_Npc2_2
# 71 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc2_3
# 73 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc2_4
# 76 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_4, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_1:
# 68 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_2:
# 70 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_3:
# 72 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_4:
# 74 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_3, MSGBOX_NPC
	return


InkaCity_EventScript_Npc3::
# 81 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 82 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc3_1
# 84 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq InkaCity_EventScript_Npc3_2
# 86 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc3_3
# 88 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc3_4
# 91 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_4, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_1:
# 83 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_2:
# 85 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_3:
# 87 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_4:
# 89 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_3, MSGBOX_NPC
	return


InkaCity_EventScript_Npc4::
# 96 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 97 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc4_1
# 99 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc4_2
# 102 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc4_1:
# 98 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc4_2:
# 100 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_1, MSGBOX_NPC
	return


InkaCity_EventScript_Npc5::
# 107 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 108 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc5_1
# 110 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc5_2
# 112 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc5_3
# 115 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_3, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_1:
# 109 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_2:
# 111 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_3:
# 113 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_2, MSGBOX_NPC
	return


InkaCity_EventScript_ShutRoad:
# 120 "data/maps/InkaCity/scripts.pory"
	setmetatile 42, 12, METATILE_General_Grass, FALSE
# 121 "data/maps/InkaCity/scripts.pory"
	setmetatile 41, 16, METATILE_General_Grass, FALSE
# 122 "data/maps/InkaCity/scripts.pory"
	setmetatile 40, 17, METATILE_General_Grass, FALSE
# 123 "data/maps/InkaCity/scripts.pory"
	setmetatile 43, 13, METATILE_TosaPort_Cone_Grass, TRUE
# 124 "data/maps/InkaCity/scripts.pory"
	setmetatile 43, 16, METATILE_TosaPort_Cone_Grass, TRUE
# 125 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 13, METATILE_TosaPort_BarrierV_Top_Grass, TRUE
# 126 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 14, METATILE_TosaPort_BarrierV_Mid_Cobble, TRUE
# 127 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 15, METATILE_TosaPort_BarrierV_Mid_Cobble, TRUE
# 128 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 16, METATILE_TosaPort_BarrierV_End_Grass, TRUE
	return


InkaCity_EventScript_Workman1::
# 133 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Workman1_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Workman2::
# 137 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Workman2_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Barrier::
# 141 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_POWER_PLANT_SAVED, InkaCity_EventScript_Barrier_2
# 144 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Barrier_Text_0, MSGBOX_SIGN
	return

InkaCity_EventScript_Barrier_2:
	end


InkaCity_EventScript_GymGuide::
# 152 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 153 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_GymGuide_1
# 155 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_ge InkaCity_EventScript_GymGuide_2
# 157 "data/maps/InkaCity/scripts.pory"
	goto_if_unset FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_GymGuide_19
InkaCity_EventScript_GymGuide_8:
# 159 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, InkaCity_EventScript_GymGuide_7
InkaCity_EventScript_GymGuide_5:
# 162 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymGuide_Text_4, MSGBOX_NPC
	return

InkaCity_EventScript_GymGuide_1:
# 154 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymGuide_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_GymGuide_2:
# 156 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymGuide_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_GymGuide_3:
# 158 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymGuide_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_GymGuide_4:
# 160 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymGuide_Text_3, MSGBOX_NPC
	return

InkaCity_EventScript_GymGuide_6:
# 159 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, InkaCity_EventScript_GymGuide_11
	goto InkaCity_EventScript_GymGuide_5

InkaCity_EventScript_GymGuide_7:
# 159 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, InkaCity_EventScript_GymGuide_6
	goto InkaCity_EventScript_GymGuide_5

InkaCity_EventScript_GymGuide_10:
# 159 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, InkaCity_EventScript_GymGuide_15
	goto InkaCity_EventScript_GymGuide_5

InkaCity_EventScript_GymGuide_11:
# 159 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, InkaCity_EventScript_GymGuide_10
	goto InkaCity_EventScript_GymGuide_5

InkaCity_EventScript_GymGuide_14:
# 159 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, InkaCity_EventScript_GymGuide_4
	goto InkaCity_EventScript_GymGuide_5

InkaCity_EventScript_GymGuide_15:
# 159 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, InkaCity_EventScript_GymGuide_14
	goto InkaCity_EventScript_GymGuide_5

InkaCity_EventScript_GymGuide_19:
# 157 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq InkaCity_EventScript_GymGuide_3
	goto InkaCity_EventScript_GymGuide_8


InkaCity_EventScript_ColdStoreDoor::
# 167 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 168 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_ColdStoreDoor_2
# 171 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_ColdStoreDoor_Text_0, MSGBOX_SIGN
	return

InkaCity_EventScript_ColdStoreDoor_2:
	end


InkaCity_EventScript_LightsBack::
# 176 "data/maps/InkaCity/scripts.pory"
	lockall
# 177 "data/maps/InkaCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 178 "data/maps/InkaCity/scripts.pory"
	delay 40
# 179 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_WindowsFlicker
# 180 "data/maps/InkaCity/scripts.pory"
	delay 50
# 181 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_WindowsFlicker
# 182 "data/maps/InkaCity/scripts.pory"
	delay 40
# 183 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, TRUE
# 184 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
# 185 "data/maps/InkaCity/scripts.pory"
	playse SE_PC_LOGIN
# 186 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_INKA_CITY_LIGHTS_BACK
# 187 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_TEMP_INKA_HIDE_DARK
# 188 "data/maps/InkaCity/scripts.pory"
	setmetatile 10, 13, METATILE_Slateport_ColdStorage_Door, TRUE
# 189 "data/maps/InkaCity/scripts.pory"
	delay 60
# 190 "data/maps/InkaCity/scripts.pory"
	playse SE_POKENAV_CALL
# 191 "data/maps/InkaCity/scripts.pory"
	waitse
# 192 "data/maps/InkaCity/scripts.pory"
	pokenavcall InkaCity_Text_MoCall
# 193 "data/maps/InkaCity/scripts.pory"
	waitmessage
# 194 "data/maps/InkaCity/scripts.pory"
	closemessage
# 195 "data/maps/InkaCity/scripts.pory"
	releaseall
	return


InkaCity_EventScript_WindowsFlicker:
# 203 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, TRUE
# 204 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
# 205 "data/maps/InkaCity/scripts.pory"
	playse SE_SWITCH
# 206 "data/maps/InkaCity/scripts.pory"
	delay 8
# 207 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, FALSE
# 208 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
	return


InkaCity_EventScript_TownSign_Text_0:
# 39 "data/maps/InkaCity/scripts.pory"
	.string "Inka City\n"
	.string "“Tosa's logistics hub.”$"

InkaCity_EventScript_GymSign_Text_0:
# 43 "data/maps/InkaCity/scripts.pory"
	.string "Inka City Pokémon Gym\n"
	.string "Leader: Frea. Ice-type Pokémon.$"

InkaCity_EventScript_Sign3_Text_0:
# 47 "data/maps/InkaCity/scripts.pory"
	.string "INKA COLD DISTRIBUTION CENTRE\n"
	.string "Managed by Frea. Staff only.$"

InkaCity_EventScript_Sign4_Text_0:
# 51 "data/maps/InkaCity/scripts.pory"
	.string "INKA LORRY DEPOT\n"
	.string "Keep the gates clear.$"

InkaCity_EventScript_Npc1_Text_0:
# 57 "data/maps/InkaCity/scripts.pory"
	.string "In and out, quick as you can. Every time\n"
	.string "that door opens, Frea looks at her\l"
	.string "watch.$"

InkaCity_EventScript_Npc1_Text_1:
# 59 "data/maps/InkaCity/scripts.pory"
	.string "Not one crate lost! Frea had us count\n"
	.string "them twice.$"

InkaCity_EventScript_Npc1_Text_2:
# 61 "data/maps/InkaCity/scripts.pory"
	.string "Every crate of imported food in Tosa\n"
	.string "passes through Inka. Frea makes sure\l"
	.string "it's all kept cold and on time.$"

InkaCity_EventScript_Npc2_Text_0:
# 68 "data/maps/InkaCity/scripts.pory"
	.string "Forty pallets of fish, and a Weavile\n"
	.string "telling me where to put them.$"

InkaCity_EventScript_Npc2_Text_1:
# 70 "data/maps/InkaCity/scripts.pory"
	.string "The water ships have all gone. Funny\n"
	.string "how quickly they left, too.$"

InkaCity_EventScript_Npc2_Text_2:
# 72 "data/maps/InkaCity/scripts.pory"
	.string "Every lorry that leaves here is carrying\n"
	.string "pipe for the new plant. They queue ever\l"
	.string "so nicely.$"

InkaCity_EventScript_Npc2_Text_3:
# 74 "data/maps/InkaCity/scripts.pory"
	.string "The water comes by ship now. Funny how\n"
	.string "quickly the ships were ready.$"

InkaCity_EventScript_Npc2_Text_4:
# 76 "data/maps/InkaCity/scripts.pory"
	.string "Lorries queue from here to the seawall\n"
	.string "by six. Mind your toes.$"

InkaCity_EventScript_Npc3_Text_0:
# 83 "data/maps/InkaCity/scripts.pory"
	.string "I've never seen Frea run before. She\n"
	.string "didn't drop the clipboard, though.$"

InkaCity_EventScript_Npc3_Text_1:
# 85 "data/maps/InkaCity/scripts.pory"
	.string "The taps run all day now. I can finally\n"
	.string "use my pans for cooking.$"

InkaCity_EventScript_Npc3_Text_2:
# 87 "data/maps/InkaCity/scripts.pory"
	.string "I took my pans to the rally and banged\n"
	.string "them! The whole street did.$"

InkaCity_EventScript_Npc3_Text_3:
# 89 "data/maps/InkaCity/scripts.pory"
	.string "The taps are on for two hours a day.\n"
	.string "I've filled every pan I own.$"

InkaCity_EventScript_Npc3_Text_4:
# 91 "data/maps/InkaCity/scripts.pory"
	.string "Frea runs the cold store and the Gym.\n"
	.string "I've never once seen her without a\l"
	.string "clipboard.$"

InkaCity_EventScript_Npc4_Text_0:
# 98 "data/maps/InkaCity/scripts.pory"
	.string "The warehouses have gone quiet. I\n"
	.string "never thought I'd miss the forklifts!$"

InkaCity_EventScript_Npc4_Text_1:
# 100 "data/maps/InkaCity/scripts.pory"
	.string "Forklifts at three in the morning again.\n"
	.string "Lovely.$"

InkaCity_EventScript_Npc4_Text_2:
# 102 "data/maps/InkaCity/scripts.pory"
	.string "The warehouses never sleep. Forklifts\n"
	.string "at three in the morning, Ice types\l"
	.string "cooling the containers… It's noisy!$"

InkaCity_EventScript_Npc5_Text_0:
# 109 "data/maps/InkaCity/scripts.pory"
	.string "It's SO dark at night. You can see every\n"
	.string "star!$"

InkaCity_EventScript_Npc5_Text_1:
# 111 "data/maps/InkaCity/scripts.pory"
	.string "I asked to drive the crane at the new\n"
	.string "plant. They said when I'm taller than\l"
	.string "one.$"

InkaCity_EventScript_Npc5_Text_2:
# 113 "data/maps/InkaCity/scripts.pory"
	.string "I saw the flash from my window. The\n"
	.string "whole sky went white.$"

InkaCity_EventScript_Npc5_Text_3:
# 115 "data/maps/InkaCity/scripts.pory"
	.string "I asked to drive a forklift. They said\n"
	.string "when I'm taller than one.$"

InkaCity_EventScript_Workman1_Text_0:
# 133 "data/maps/InkaCity/scripts.pory"
	.string "We're laying a new water main. Road's\n"
	.string "shut.$"

InkaCity_EventScript_Workman2_Text_0:
# 137 "data/maps/InkaCity/scripts.pory"
	.string "Nobody told the plant, mind.$"

InkaCity_EventScript_Barrier_Text_0:
# 144 "data/maps/InkaCity/scripts.pory"
	.string "ROAD CLOSED\n"
	.string "We apologise for any delay.$"

InkaCity_EventScript_GymGuide_Text_0:
# 154 "data/maps/InkaCity/scripts.pory"
	.string "Frea's not in! She's at the cold store,\n"
	.string "with every Ice type she has.\p"
	.string "It's the big blue roof, past the Pokémon\n"
	.string "Centre. Wrap up warm!$"

InkaCity_EventScript_GymGuide_Text_1:
# 156 "data/maps/InkaCity/scripts.pory"
	.string "One ship has all the water, they say.\p"
	.string "Ask about Marlin Co. at the Industrial\n"
	.string "Park.$"

InkaCity_EventScript_GymGuide_Text_2:
# 158 "data/maps/InkaCity/scripts.pory"
	.string "Frea only battles Trainers with seven\n"
	.string "Badges. Come back when you have them!$"

InkaCity_EventScript_GymGuide_Text_3:
# 160 "data/maps/InkaCity/scripts.pory"
	.string "You're next on Frea's list! But there's\n"
	.string "no water for the yard's pools yet.$"

InkaCity_EventScript_GymGuide_Text_4:
# 162 "data/maps/InkaCity/scripts.pory"
	.string "The Gym's shut. Frea drained the pools\n"
	.string "and gave all their water to the town.$"

InkaCity_EventScript_ColdStoreDoor_Text_0:
# 171 "data/maps/InkaCity/scripts.pory"
	.string "It's locked. The sign says “Staff only”.$"

InkaCity_Text_MoCall::
# 198 "data/maps/InkaCity/scripts.pory"
	.string "Mo: Something was eating Inka's power.\n"
	.string "It's stopped. Look up!\p"
	.string "Mo: I heard about the plant. …You got\n"
	.string "everybody out. Hold on to that.$"
