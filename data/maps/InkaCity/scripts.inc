InkaCity_MapScripts::
# 2 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/InkaCity/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

InkaCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/InkaCity/scripts.pory"
	setflag FLAG_VISITED_RUSTBORO_CITY
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/InkaCity/scripts.pory"
	goto_if_unset FLAG_POWER_PLANT_SAVED, InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

InkaCity_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 8 "data/maps/InkaCity/scripts.pory"
	call InkaCity_EventScript_ShutRoad
	return


InkaCity_EventScript_TownSign::
# 14 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_GymSign::
# 18 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_GymSign_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Sign3::
# 22 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Sign4::
# 26 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Sign4_Text_0, MSGBOX_SIGN
	return


InkaCity_EventScript_Npc1::
# 30 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Npc2::
# 34 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Npc3::
# 38 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Npc4::
# 42 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Npc5::
# 46 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_ShutRoad:
# 50 "data/maps/InkaCity/scripts.pory"
	setmetatile 42, 12, METATILE_General_Grass, FALSE
# 51 "data/maps/InkaCity/scripts.pory"
	setmetatile 41, 16, METATILE_General_Grass, FALSE
# 52 "data/maps/InkaCity/scripts.pory"
	setmetatile 40, 17, METATILE_General_Grass, FALSE
# 53 "data/maps/InkaCity/scripts.pory"
	setmetatile 43, 13, METATILE_TosaPort_Cone_Grass, TRUE
# 54 "data/maps/InkaCity/scripts.pory"
	setmetatile 43, 16, METATILE_TosaPort_Cone_Grass, TRUE
# 55 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 13, METATILE_TosaPort_Barrier_Grass, TRUE
# 56 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 14, METATILE_TosaPort_Barrier_Cobble, TRUE
# 57 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 15, METATILE_TosaPort_Barrier_Cobble, TRUE
# 58 "data/maps/InkaCity/scripts.pory"
	setmetatile 44, 16, METATILE_TosaPort_Barrier_Grass, TRUE
	return


InkaCity_EventScript_Workman1::
# 63 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Workman1_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Workman2::
# 67 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Workman2_Text_0, MSGBOX_NPC
	return


InkaCity_EventScript_Barrier::
# 71 "data/maps/InkaCity/scripts.pory"
	goto_if_set FLAG_POWER_PLANT_SAVED, InkaCity_EventScript_Barrier_2
# 74 "data/maps/InkaCity/scripts.pory"
	msgbox InkaCity_EventScript_Barrier_Text_0, MSGBOX_SIGN
	return

InkaCity_EventScript_Barrier_2:
	end


InkaCity_EventScript_TownSign_Text_0:
# 14 "data/maps/InkaCity/scripts.pory"
	.string "Inka City\n"
	.string "“Tosa's logistics hub.”$"

InkaCity_EventScript_GymSign_Text_0:
# 18 "data/maps/InkaCity/scripts.pory"
	.string "Inka City Pokémon Gym\n"
	.string "Leader: Frea. Ice-type Pokémon.$"

InkaCity_EventScript_Sign3_Text_0:
# 22 "data/maps/InkaCity/scripts.pory"
	.string "INKA COLD DISTRIBUTION CENTRE\n"
	.string "Managed by Frea. Staff only.$"

InkaCity_EventScript_Sign4_Text_0:
# 26 "data/maps/InkaCity/scripts.pory"
	.string "MARLIN CO. SHIPPING\n"
	.string "Authorised personnel only.$"

InkaCity_EventScript_Npc1_Text_0:
# 30 "data/maps/InkaCity/scripts.pory"
	.string "Every crate of imported food in Tosa\n"
	.string "passes through Inka. Frea makes sure\l"
	.string "it's all kept cold and on time.$"

InkaCity_EventScript_Npc2_Text_0:
# 34 "data/maps/InkaCity/scripts.pory"
	.string "Marlin Co.? Shipping company. Keeps odd\n"
	.string "hours.\p"
	.string "Their trucks come and go at night with\n"
	.string "the lights off.$"

InkaCity_EventScript_Npc3_Text_0:
# 38 "data/maps/InkaCity/scripts.pory"
	.string "Frea runs the cold store and the Gym.\n"
	.string "I've never once seen her without a\l"
	.string "clipboard.$"

InkaCity_EventScript_Npc4_Text_0:
# 42 "data/maps/InkaCity/scripts.pory"
	.string "The warehouses never sleep. Forklifts\n"
	.string "at three in the morning, Ice types\l"
	.string "cooling the containers… It's noisy!$"

InkaCity_EventScript_Npc5_Text_0:
# 46 "data/maps/InkaCity/scripts.pory"
	.string "I tried to peek inside Marlin Co. A man in\n"
	.string "a blue bandana told me to scram!$"

InkaCity_EventScript_Workman1_Text_0:
# 63 "data/maps/InkaCity/scripts.pory"
	.string "Marlin Co. is laying a new water main.\n"
	.string "Road's shut.$"

InkaCity_EventScript_Workman2_Text_0:
# 67 "data/maps/InkaCity/scripts.pory"
	.string "Nobody told the plant, mind.$"

InkaCity_EventScript_Barrier_Text_0:
# 74 "data/maps/InkaCity/scripts.pory"
	.string "ROAD CLOSED\n"
	.string "Marlin Co. apologises for any delay.$"
