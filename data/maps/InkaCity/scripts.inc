InkaCity_MapScripts::
# 2 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 18 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD
# 14 "data/maps/InkaCity/scripts.pory"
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
# 19 "data/maps/InkaCity/scripts.pory"
	goto_if_unset FLAG_POWER_PLANT_SAVED, InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_2
InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 22 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 23 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 20 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_ShutRoad
	goto InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_1

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 24 "data/maps/InkaCity/scripts.pory"
	setmetatile 10, 13, METATILE_Slateport_ColdStorage_Door, TRUE
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 15 "data/maps/InkaCity/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, InkaCity_EventScript_LightsBack
	.2byte 0


InkaCity_EventScript_TownSign::
# 30 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_GymSign::
# 34 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Sign3::
# 38 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Sign4::
# 42 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Sign4_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Npc1::
# 46 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 47 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc1_1
# 49 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc1_2
# 52 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc1_1:
# 48 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc1_2:
# 50 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


InkaCity_EventScript_Npc2::
# 57 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 58 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc2_1
# 60 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq InkaCity_EventScript_Npc2_2
# 62 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc2_3
# 64 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc2_4
# 67 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_4, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_1:
# 59 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_2:
# 61 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_3:
# 63 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc2_4:
# 65 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_3, MSGBOX_NPC
	return


InkaCity_EventScript_Npc3::
# 72 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 73 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc3_1
# 75 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq InkaCity_EventScript_Npc3_2
# 77 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc3_3
# 79 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc3_4
# 82 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_4, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_1:
# 74 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_2:
# 76 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_3:
# 78 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc3_4:
# 80 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_3, MSGBOX_NPC
	return


InkaCity_EventScript_Npc4::
# 87 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 88 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc4_1
# 90 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc4_2
# 93 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_2, MSGBOX_NPC
	return

InkaCity_EventScript_Npc4_1:
# 89 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc4_2:
# 91 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_1, MSGBOX_NPC
	return


InkaCity_EventScript_Npc5::
# 98 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 99 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_Npc5_1
# 101 "data/maps/InkaCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq InkaCity_EventScript_Npc5_2
# 103 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, InkaCity_EventScript_Npc5_3
# 106 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_3, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_1:
# 100 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_2:
# 102 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_1, MSGBOX_NPC
	return

InkaCity_EventScript_Npc5_3:
# 104 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_2, MSGBOX_NPC
	return


InkaCity_EventScript_ShutRoad:
# 111 "data/maps/InkaCity/scripts.pory"
	setmetatile 42, 12, METATILE_General_Grass, FALSE
# 112 "data/maps/InkaCity/scripts.pory"
	setmetatile 41, 16, METATILE_General_Grass, FALSE
# 113 "data/maps/InkaCity/scripts.pory"
	setmetatile 40, 17, METATILE_General_Grass, FALSE
# 114 "data/maps/InkaCity/scripts.pory"
	setmetatile 43, 13, METATILE_TosaPort_Cone_Grass, TRUE
# 115 "data/maps/InkaCity/scripts.pory"
	setmetatile 43, 16, METATILE_TosaPort_Cone_Grass, TRUE
# 116 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 13, METATILE_TosaPort_BarrierV_Top_Grass, TRUE
# 117 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 14, METATILE_TosaPort_BarrierV_Mid_Cobble, TRUE
# 118 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 15, METATILE_TosaPort_BarrierV_Mid_Cobble, TRUE
# 119 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 16, METATILE_TosaPort_BarrierV_End_Grass, TRUE
	return


InkaCity_EventScript_Workman1::
# 124 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Workman1_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Workman2::
# 128 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Workman2_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Barrier::
# 132 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_POWER_PLANT_SAVED, InkaCity_EventScript_Barrier_2
# 135 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Barrier_Text_0, MSGBOX_SIGN
	return

InkaCity_EventScript_Barrier_2:
	end


InkaCity_EventScript_GymGuide::
# 141 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymGuide_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_ColdStoreDoor::
# 145 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_CheckDark
# 146 "data/maps/InkaCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq InkaCity_EventScript_ColdStoreDoor_2
# 149 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_ColdStoreDoor_Text_0, MSGBOX_SIGN
	return

InkaCity_EventScript_ColdStoreDoor_2:
	end


InkaCity_EventScript_LightsBack::
# 154 "data/maps/InkaCity/scripts.pory"
	lockall
# 155 "data/maps/InkaCity/scripts.pory"
	setvar VAR_TEMP_1, 0
# 156 "data/maps/InkaCity/scripts.pory"
	delay 40
# 157 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_WindowsFlicker
# 158 "data/maps/InkaCity/scripts.pory"
	delay 50
# 159 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_WindowsFlicker
# 160 "data/maps/InkaCity/scripts.pory"
	delay 40
# 161 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, TRUE
# 162 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
# 163 "data/maps/InkaCity/scripts.pory"
	playse SE_PC_LOGIN
# 164 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_INKA_CITY_LIGHTS_BACK
# 165 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_TEMP_INKA_HIDE_DARK
# 166 "data/maps/InkaCity/scripts.pory"
	removeobject LOCALID_INKA_GYM_GUIDE
# 167 "data/maps/InkaCity/scripts.pory"
	setmetatile 10, 13, METATILE_Slateport_ColdStorage_Door, TRUE
# 168 "data/maps/InkaCity/scripts.pory"
	delay 60
# 169 "data/maps/InkaCity/scripts.pory"
	playse SE_POKENAV_CALL
# 170 "data/maps/InkaCity/scripts.pory"
	waitse
# 171 "data/maps/InkaCity/scripts.pory"
	pokenavcall InkaCity_Text_MoCall
# 172 "data/maps/InkaCity/scripts.pory"
	waitmessage
# 173 "data/maps/InkaCity/scripts.pory"
	closemessage
# 174 "data/maps/InkaCity/scripts.pory"
	releaseall
	return


InkaCity_EventScript_WindowsFlicker:
# 182 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, TRUE
# 183 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
# 184 "data/maps/InkaCity/scripts.pory"
	playse SE_SWITCH
# 185 "data/maps/InkaCity/scripts.pory"
	delay 8
# 186 "data/maps/InkaCity/scripts.pory"
	setvar VAR_0x8004, FALSE
# 187 "data/maps/InkaCity/scripts.pory"
	callnative InkaCity_SetWindows
	return


InkaCity_EventScript_TownSign_Text_0:
# 30 "data/maps/InkaCity/scripts.pory"
	.string "Inka City\n"
	.string "“Tosa's logistics hub.”$"

InkaCity_EventScript_GymSign_Text_0:
# 34 "data/maps/InkaCity/scripts.pory"
	.string "Inka City Pokémon Gym\n"
	.string "Leader: Frea. Ice-type Pokémon.$"

InkaCity_EventScript_Sign3_Text_0:
# 38 "data/maps/InkaCity/scripts.pory"
	.string "INKA COLD DISTRIBUTION CENTRE\n"
	.string "Managed by Frea. Staff only.$"

InkaCity_EventScript_Sign4_Text_0:
# 42 "data/maps/InkaCity/scripts.pory"
	.string "INKA LORRY DEPOT\n"
	.string "Keep the gates clear.$"

InkaCity_EventScript_Npc1_Text_0:
# 48 "data/maps/InkaCity/scripts.pory"
	.string "In and out, quick as you can. Every time\n"
	.string "that door opens, Frea looks at her\l"
	.string "watch.$"

InkaCity_EventScript_Npc1_Text_1:
# 50 "data/maps/InkaCity/scripts.pory"
	.string "Not one crate lost! Frea had us count\n"
	.string "them twice.$"

InkaCity_EventScript_Npc1_Text_2:
# 52 "data/maps/InkaCity/scripts.pory"
	.string "Every crate of imported food in Tosa\n"
	.string "passes through Inka. Frea makes sure\l"
	.string "it's all kept cold and on time.$"

InkaCity_EventScript_Npc2_Text_0:
# 59 "data/maps/InkaCity/scripts.pory"
	.string "Forty pallets of fish, and a Weavile\n"
	.string "telling me where to put them.$"

InkaCity_EventScript_Npc2_Text_1:
# 61 "data/maps/InkaCity/scripts.pory"
	.string "The water ships have all gone. Funny\n"
	.string "how quickly they left, too.$"

InkaCity_EventScript_Npc2_Text_2:
# 63 "data/maps/InkaCity/scripts.pory"
	.string "Every lorry that leaves here is carrying\n"
	.string "pipe for the new plant. They queue ever\l"
	.string "so nicely.$"

InkaCity_EventScript_Npc2_Text_3:
# 65 "data/maps/InkaCity/scripts.pory"
	.string "The water comes by ship now. Funny how\n"
	.string "quickly the ships were ready.$"

InkaCity_EventScript_Npc2_Text_4:
# 67 "data/maps/InkaCity/scripts.pory"
	.string "Lorries queue from here to the seawall\n"
	.string "by six. Mind your toes.$"

InkaCity_EventScript_Npc3_Text_0:
# 74 "data/maps/InkaCity/scripts.pory"
	.string "I've never seen Frea run before. She\n"
	.string "didn't drop the clipboard, though.$"

InkaCity_EventScript_Npc3_Text_1:
# 76 "data/maps/InkaCity/scripts.pory"
	.string "The taps run all day now. I can finally\n"
	.string "use my pans for cooking.$"

InkaCity_EventScript_Npc3_Text_2:
# 78 "data/maps/InkaCity/scripts.pory"
	.string "I took my pans to the rally and banged\n"
	.string "them! The whole street did.$"

InkaCity_EventScript_Npc3_Text_3:
# 80 "data/maps/InkaCity/scripts.pory"
	.string "The taps are on for two hours a day.\n"
	.string "I've filled every pan I own.$"

InkaCity_EventScript_Npc3_Text_4:
# 82 "data/maps/InkaCity/scripts.pory"
	.string "Frea runs the cold store and the Gym.\n"
	.string "I've never once seen her without a\l"
	.string "clipboard.$"

InkaCity_EventScript_Npc4_Text_0:
# 89 "data/maps/InkaCity/scripts.pory"
	.string "The warehouses have gone quiet. I\n"
	.string "never thought I'd miss the forklifts!$"

InkaCity_EventScript_Npc4_Text_1:
# 91 "data/maps/InkaCity/scripts.pory"
	.string "Forklifts at three in the morning again.\n"
	.string "Lovely.$"

InkaCity_EventScript_Npc4_Text_2:
# 93 "data/maps/InkaCity/scripts.pory"
	.string "The warehouses never sleep. Forklifts\n"
	.string "at three in the morning, Ice types\l"
	.string "cooling the containers… It's noisy!$"

InkaCity_EventScript_Npc5_Text_0:
# 100 "data/maps/InkaCity/scripts.pory"
	.string "It's SO dark at night. You can see every\n"
	.string "star!$"

InkaCity_EventScript_Npc5_Text_1:
# 102 "data/maps/InkaCity/scripts.pory"
	.string "I asked to drive the crane at the new\n"
	.string "plant. They said when I'm taller than\l"
	.string "one.$"

InkaCity_EventScript_Npc5_Text_2:
# 104 "data/maps/InkaCity/scripts.pory"
	.string "I saw the flash from my window. The\n"
	.string "whole sky went white.$"

InkaCity_EventScript_Npc5_Text_3:
# 106 "data/maps/InkaCity/scripts.pory"
	.string "I asked to drive a forklift. They said\n"
	.string "when I'm taller than one.$"

InkaCity_EventScript_Workman1_Text_0:
# 124 "data/maps/InkaCity/scripts.pory"
	.string "We're laying a new water main. Road's\n"
	.string "shut.$"

InkaCity_EventScript_Workman2_Text_0:
# 128 "data/maps/InkaCity/scripts.pory"
	.string "Nobody told the plant, mind.$"

InkaCity_EventScript_Barrier_Text_0:
# 135 "data/maps/InkaCity/scripts.pory"
	.string "ROAD CLOSED\n"
	.string "We apologise for any delay.$"

InkaCity_EventScript_GymGuide_Text_0:
# 141 "data/maps/InkaCity/scripts.pory"
	.string "Frea's not in! She's at the cold store,\n"
	.string "with every Ice type she has.\p"
	.string "It's the big blue roof, past the Pokémon\n"
	.string "Centre. Wrap up warm!$"

InkaCity_EventScript_ColdStoreDoor_Text_0:
# 149 "data/maps/InkaCity/scripts.pory"
	.string "It's locked. The sign says “Staff only”.$"

InkaCity_Text_MoCall::
# 177 "data/maps/InkaCity/scripts.pory"
	.string "Mo: Something was eating Inka's power.\n"
	.string "It's stopped. Look up!\p"
	.string "Mo: I heard about the plant. …You got\n"
	.string "everybody out. Hold on to that.$"
