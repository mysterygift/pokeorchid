InkaCity_MapScripts::
# 2 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 20 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD
# 15 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, InkaCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_VISITED_RUSTBORO_CITY
# 4 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 5 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 11 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_TEMP_INKA_HIDE_DARK
# 12 "data/maps/InkaCity/scripts.pory"
	call PalmTrain_EventScript_ReadyCall
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/InkaCity/scripts.pory"
	setobjectxyperm LOCALID_INKA_PORT_WORKER_2, 9, 15
# 7 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 8 "data/maps/InkaCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD:
# 21 "data/maps/InkaCity/scripts.pory"
	goto_if_unset FLAG_POWER_PLANT_SAVED, InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_2
InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 24 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 25 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 22 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_ShutRoad
	goto InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_1

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 26 "data/maps/InkaCity/scripts.pory"
	setmetatile 10, 13, METATILE_Slateport_ColdStorage_Door, TRUE
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 16 "data/maps/InkaCity/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, InkaCity_EventScript_LightsBack
# 17 "data/maps/InkaCity/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, PalmTrain_EventScript_Call
	.2byte 0


InkaCity_EventScript_TownSign::
# 32 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_GymSign::
# 36 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Sign3::
# 40 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Sign4::
# 44 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Sign4_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Npc1::
# 48 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 49 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc1_1
# 51 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc1_2
# 54 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc1_1:
# 50 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc1_2:
# 52 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


InkaCity_EventScript_Npc2::
# 59 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 60 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc2_1
# 62 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq InkaCity_EventScript_Npc2_2
# 64 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc2_3
# 66 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc2_4
# 69 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_4, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_1:
# 61 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_2:
# 63 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_3:
# 65 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_4:
# 67 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_3, MSGBOX_NPC
	return


InkaCity_EventScript_Npc3::
# 74 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 75 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc3_1
# 77 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq InkaCity_EventScript_Npc3_2
# 79 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc3_3
# 81 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc3_4
# 84 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_4, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_1:
# 76 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_2:
# 78 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_3:
# 80 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_4:
# 82 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_3, MSGBOX_NPC
	return


InkaCity_EventScript_Npc4::
# 89 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 90 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc4_1
# 92 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc4_2
# 95 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc4_1:
# 91 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc4_2:
# 93 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_1, MSGBOX_NPC
	return


InkaCity_EventScript_Npc5::
# 100 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 101 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc5_1
# 103 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc5_2
# 105 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc5_3
# 108 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_3, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_1:
# 102 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_2:
# 104 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_3:
# 106 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_2, MSGBOX_NPC
	return


InkaCity_EventScript_ShutRoad:
# 113 "data/maps/InkaCity/scripts.pory"
	setmetatile 42, 12, METATILE_General_Grass, FALSE
# 114 "data/maps/InkaCity/scripts.pory"
	setmetatile 41, 16, METATILE_General_Grass, FALSE
# 115 "data/maps/InkaCity/scripts.pory"
	setmetatile 40, 17, METATILE_General_Grass, FALSE
# 116 "data/maps/InkaCity/scripts.pory"
	setmetatile 43, 13, METATILE_TosaPort_Cone_Grass, TRUE
# 117 "data/maps/InkaCity/scripts.pory"
	setmetatile 43, 16, METATILE_TosaPort_Cone_Grass, TRUE
# 118 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 13, METATILE_TosaPort_BarrierV_Top_Grass, TRUE
# 119 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 14, METATILE_TosaPort_BarrierV_Mid_Cobble, TRUE
# 120 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 15, METATILE_TosaPort_BarrierV_Mid_Cobble, TRUE
# 121 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 16, METATILE_TosaPort_BarrierV_End_Grass, TRUE
	return


InkaCity_EventScript_Workman1::
# 126 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Workman1_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Workman2::
# 130 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Workman2_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Barrier::
# 134 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_POWER_PLANT_SAVED, InkaCity_EventScript_Barrier_2
# 137 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Barrier_Text_0, MSGBOX_SIGN
	return

InkaCity_EventScript_Barrier_2:
	end


InkaCity_EventScript_GymGuide::
# 143 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymGuide_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_ColdStoreDoor::
# 147 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 148 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_ColdStoreDoor_2
# 151 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_ColdStoreDoor_Text_0, MSGBOX_SIGN
	return

InkaCity_EventScript_ColdStoreDoor_2:
	end


InkaCity_EventScript_LightsBack::
# 156 "data/maps/InkaCity/scripts.pory"
	lockall
# 157 "data/maps/InkaCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 158 "data/maps/InkaCity/scripts.pory"
	delay 40
# 159 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_WindowsFlicker
# 160 "data/maps/InkaCity/scripts.pory"
	delay 50
# 161 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_WindowsFlicker
# 162 "data/maps/InkaCity/scripts.pory"
	delay 40
# 163 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, TRUE
# 164 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
# 165 "data/maps/InkaCity/scripts.pory"
	playse SE_PC_LOGIN
# 166 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_INKA_CITY_LIGHTS_BACK
# 167 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_TEMP_INKA_HIDE_DARK
# 168 "data/maps/InkaCity/scripts.pory"
	removeobject LOCALID_INKA_GYM_GUIDE
# 169 "data/maps/InkaCity/scripts.pory"
	setmetatile 10, 13, METATILE_Slateport_ColdStorage_Door, TRUE
# 170 "data/maps/InkaCity/scripts.pory"
	delay 60
# 171 "data/maps/InkaCity/scripts.pory"
	playse SE_POKENAV_CALL
# 172 "data/maps/InkaCity/scripts.pory"
	waitse
# 173 "data/maps/InkaCity/scripts.pory"
	pokenavcall InkaCity_Text_MoCall
# 174 "data/maps/InkaCity/scripts.pory"
	waitmessage
# 175 "data/maps/InkaCity/scripts.pory"
	closemessage
# 176 "data/maps/InkaCity/scripts.pory"
	releaseall
	return


InkaCity_EventScript_WindowsFlicker:
# 184 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, TRUE
# 185 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
# 186 "data/maps/InkaCity/scripts.pory"
	playse SE_SWITCH
# 187 "data/maps/InkaCity/scripts.pory"
	delay 8
# 188 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, FALSE
# 189 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
	return


InkaCity_EventScript_TownSign_Text_0:
# 32 "data/maps/InkaCity/scripts.pory"
	.string "Inka City\n"
	.string "“Tosa's logistics hub.”$"

InkaCity_EventScript_GymSign_Text_0:
# 36 "data/maps/InkaCity/scripts.pory"
	.string "Inka City Pokémon Gym\n"
	.string "Leader: Frea. Ice-type Pokémon.$"

InkaCity_EventScript_Sign3_Text_0:
# 40 "data/maps/InkaCity/scripts.pory"
	.string "INKA COLD DISTRIBUTION CENTRE\n"
	.string "Managed by Frea. Staff only.$"

InkaCity_EventScript_Sign4_Text_0:
# 44 "data/maps/InkaCity/scripts.pory"
	.string "INKA LORRY DEPOT\n"
	.string "Keep the gates clear.$"

InkaCity_EventScript_Npc1_Text_0:
# 50 "data/maps/InkaCity/scripts.pory"
	.string "In and out, quick as you can. Every time\n"
	.string "that door opens, Frea looks at her\l"
	.string "watch.$"

InkaCity_EventScript_Npc1_Text_1:
# 52 "data/maps/InkaCity/scripts.pory"
	.string "Not one crate lost! Frea had us count\n"
	.string "them twice.$"

InkaCity_EventScript_Npc1_Text_2:
# 54 "data/maps/InkaCity/scripts.pory"
	.string "Every crate of imported food in Tosa\n"
	.string "passes through Inka. Frea makes sure\l"
	.string "it's all kept cold and on time.$"

InkaCity_EventScript_Npc2_Text_0:
# 61 "data/maps/InkaCity/scripts.pory"
	.string "Forty pallets of fish, and a Weavile\n"
	.string "telling me where to put them.$"

InkaCity_EventScript_Npc2_Text_1:
# 63 "data/maps/InkaCity/scripts.pory"
	.string "The water ships have all gone. Funny\n"
	.string "how quickly they left, too.$"

InkaCity_EventScript_Npc2_Text_2:
# 65 "data/maps/InkaCity/scripts.pory"
	.string "Every lorry that leaves here is carrying\n"
	.string "pipe for the new plant. They queue ever\l"
	.string "so nicely.$"

InkaCity_EventScript_Npc2_Text_3:
# 67 "data/maps/InkaCity/scripts.pory"
	.string "The water comes by ship now. Funny how\n"
	.string "quickly the ships were ready.$"

InkaCity_EventScript_Npc2_Text_4:
# 69 "data/maps/InkaCity/scripts.pory"
	.string "Lorries queue from here to the seawall\n"
	.string "by six. Mind your toes.$"

InkaCity_EventScript_Npc3_Text_0:
# 76 "data/maps/InkaCity/scripts.pory"
	.string "I've never seen Frea run before. She\n"
	.string "didn't drop the clipboard, though.$"

InkaCity_EventScript_Npc3_Text_1:
# 78 "data/maps/InkaCity/scripts.pory"
	.string "The taps run all day now. I can finally\n"
	.string "use my pans for cooking.$"

InkaCity_EventScript_Npc3_Text_2:
# 80 "data/maps/InkaCity/scripts.pory"
	.string "I took my pans to the rally and banged\n"
	.string "them! The whole street did.$"

InkaCity_EventScript_Npc3_Text_3:
# 82 "data/maps/InkaCity/scripts.pory"
	.string "The taps are on for two hours a day.\n"
	.string "I've filled every pan I own.$"

InkaCity_EventScript_Npc3_Text_4:
# 84 "data/maps/InkaCity/scripts.pory"
	.string "Frea runs the cold store and the Gym.\n"
	.string "I've never once seen her without a\l"
	.string "clipboard.$"

InkaCity_EventScript_Npc4_Text_0:
# 91 "data/maps/InkaCity/scripts.pory"
	.string "The warehouses have gone quiet. I\n"
	.string "never thought I'd miss the forklifts!$"

InkaCity_EventScript_Npc4_Text_1:
# 93 "data/maps/InkaCity/scripts.pory"
	.string "Forklifts at three in the morning again.\n"
	.string "Lovely.$"

InkaCity_EventScript_Npc4_Text_2:
# 95 "data/maps/InkaCity/scripts.pory"
	.string "The warehouses never sleep. Forklifts\n"
	.string "at three in the morning, Ice types\l"
	.string "cooling the containers… It's noisy!$"

InkaCity_EventScript_Npc5_Text_0:
# 102 "data/maps/InkaCity/scripts.pory"
	.string "It's SO dark at night. You can see every\n"
	.string "star!$"

InkaCity_EventScript_Npc5_Text_1:
# 104 "data/maps/InkaCity/scripts.pory"
	.string "I asked to drive the crane at the new\n"
	.string "plant. They said when I'm taller than\l"
	.string "one.$"

InkaCity_EventScript_Npc5_Text_2:
# 106 "data/maps/InkaCity/scripts.pory"
	.string "I saw the flash from my window. The\n"
	.string "whole sky went white.$"

InkaCity_EventScript_Npc5_Text_3:
# 108 "data/maps/InkaCity/scripts.pory"
	.string "I asked to drive a forklift. They said\n"
	.string "when I'm taller than one.$"

InkaCity_EventScript_Workman1_Text_0:
# 126 "data/maps/InkaCity/scripts.pory"
	.string "We're laying a new water main. Road's\n"
	.string "shut.$"

InkaCity_EventScript_Workman2_Text_0:
# 130 "data/maps/InkaCity/scripts.pory"
	.string "Nobody told the plant, mind.$"

InkaCity_EventScript_Barrier_Text_0:
# 137 "data/maps/InkaCity/scripts.pory"
	.string "ROAD CLOSED\n"
	.string "We apologise for any delay.$"

InkaCity_EventScript_GymGuide_Text_0:
# 143 "data/maps/InkaCity/scripts.pory"
	.string "Frea's not in! She's at the cold store,\n"
	.string "with every Ice type she has.\p"
	.string "It's the big blue roof, past the Pokémon\n"
	.string "Centre. Wrap up warm!$"

InkaCity_EventScript_ColdStoreDoor_Text_0:
# 151 "data/maps/InkaCity/scripts.pory"
	.string "It's locked. The sign says “Staff only”.$"

InkaCity_Text_MoCall::
# 179 "data/maps/InkaCity/scripts.pory"
	.string "Mo: Something was eating Inka's power.\n"
	.string "It's stopped. Look up!\p"
	.string "Mo: I heard about the plant. …You got\n"
	.string "everybody out. Hold on to that.$"
