IndustrialPark_MapScripts::
# 10 "data/maps/IndustrialPark/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, IndustrialPark_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

IndustrialPark_MapScripts_MAP_SCRIPT_ON_LOAD:
# 11 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq IndustrialPark_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

IndustrialPark_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 12 "data/maps/IndustrialPark/scripts.pory"
	setmetatile 8, 16, 0x3AD, TRUE
# 13 "data/maps/IndustrialPark/scripts.pory"
	setmetatile 9, 16, 0x3AE, TRUE
# 14 "data/maps/IndustrialPark/scripts.pory"
	setmetatile 8, 17, 0x2DB, FALSE
# 15 "data/maps/IndustrialPark/scripts.pory"
	setmetatile 9, 17, 0x2DB, FALSE
# 16 "data/maps/IndustrialPark/scripts.pory"
	goto_if_set FLAG_MARLIN_FRONT_OPEN, IndustrialPark_MapScripts_MAP_SCRIPT_ON_LOAD_3
	return

IndustrialPark_MapScripts_MAP_SCRIPT_ON_LOAD_3:
# 17 "data/maps/IndustrialPark/scripts.pory"
	setmetatile 6, 8, 0x3AD, TRUE
# 18 "data/maps/IndustrialPark/scripts.pory"
	setmetatile 7, 8, 0x3AE, TRUE
# 19 "data/maps/IndustrialPark/scripts.pory"
	setmetatile 6, 9, 0x2DB, FALSE
# 20 "data/maps/IndustrialPark/scripts.pory"
	setmetatile 7, 9, 0x2DB, FALSE
	return


IndustrialPark_EventScript_TownSign::
# 27 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Sign0::
# 31 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign0_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Sign1::
# 35 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq IndustrialPark_EventScript_Sign1_1
# 38 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign1_Text_1, MSGBOX_SIGN
	return

IndustrialPark_EventScript_Sign1_1:
# 36 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Sign2::
# 43 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign2_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Sign3::
# 47 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Npc1::
# 51 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq IndustrialPark_EventScript_Npc1_1
# 53 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge IndustrialPark_EventScript_Npc1_2
# 56 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

IndustrialPark_EventScript_Npc1_1:
# 52 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

IndustrialPark_EventScript_Npc1_2:
# 54 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


IndustrialPark_EventScript_Npc2::
# 61 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq IndustrialPark_EventScript_Npc2_1
# 63 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge IndustrialPark_EventScript_Npc2_2
# 66 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

IndustrialPark_EventScript_Npc2_1:
# 62 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

IndustrialPark_EventScript_Npc2_2:
# 64 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc2_Text_1, MSGBOX_NPC
	return


IndustrialPark_EventScript_Npc3::
# 71 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


IndustrialPark_EventScript_NosyBoy::
# 75 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq IndustrialPark_EventScript_NosyBoy_1
# 77 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge IndustrialPark_EventScript_NosyBoy_2
# 80 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_NosyBoy_Text_2, MSGBOX_NPC
	return

IndustrialPark_EventScript_NosyBoy_1:
# 76 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_NosyBoy_Text_0, MSGBOX_NPC
	return

IndustrialPark_EventScript_NosyBoy_2:
# 78 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_NosyBoy_Text_1, MSGBOX_NPC
	return


IndustrialPark_EventScript_TownSign_Text_0:
# 27 "data/maps/IndustrialPark/scripts.pory"
	.string "Industrial Park$"

IndustrialPark_EventScript_Sign0_Text_0:
# 31 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 1\n"
	.string "Deliveries round the back.$"

IndustrialPark_EventScript_Sign1_Text_0:
# 36 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 2\n"
	.string "Closed by order of the police.$"

IndustrialPark_EventScript_Sign1_Text_1:
# 38 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 2: MARLIN CO. SHIPPING\n"
	.string "Authorised personnel only.$"

IndustrialPark_EventScript_Sign2_Text_0:
# 43 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 3\n"
	.string "To let.$"

IndustrialPark_EventScript_Sign3_Text_0:
# 47 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 4\n"
	.string "No entry.$"

IndustrialPark_EventScript_Npc1_Text_0:
# 52 "data/maps/IndustrialPark/scripts.pory"
	.string "The police are all over Unit 2, and I'd\n"
	.string "only just learned their names.$"

IndustrialPark_EventScript_Npc1_Text_1:
# 54 "data/maps/IndustrialPark/scripts.pory"
	.string "Marlin Co.'s never been busier. The\n"
	.string "water goes out and the money comes in.$"

IndustrialPark_EventScript_Npc1_Text_2:
# 56 "data/maps/IndustrialPark/scripts.pory"
	.string "Marlin Co. keeps odd hours. Its trucks\n"
	.string "come at night with the lights off.$"

IndustrialPark_EventScript_Npc2_Text_0:
# 62 "data/maps/IndustrialPark/scripts.pory"
	.string "I said it was funny, didn't I? Nobody\n"
	.string "ever listens.$"

IndustrialPark_EventScript_Npc2_Text_1:
# 64 "data/maps/IndustrialPark/scripts.pory"
	.string "Everyone's heard of Marlin Co. now. I\n"
	.string "liked it better before.$"

IndustrialPark_EventScript_Npc2_Text_2:
# 66 "data/maps/IndustrialPark/scripts.pory"
	.string "Half these units belong to companies\n"
	.string "nobody's ever heard of. Funny that.$"

IndustrialPark_EventScript_Npc3_Text_0:
# 71 "data/maps/IndustrialPark/scripts.pory"
	.string "Hard hats on past this point. Pokémon\n"
	.string "included.$"

IndustrialPark_EventScript_NosyBoy_Text_0:
# 76 "data/maps/IndustrialPark/scripts.pory"
	.string "The police carried out every single\n"
	.string "crate! I counted them ALL!$"

IndustrialPark_EventScript_NosyBoy_Text_1:
# 78 "data/maps/IndustrialPark/scripts.pory"
	.string "They've got a hundred crates in there,\n"
	.string "and they're ALL water!$"

IndustrialPark_EventScript_NosyBoy_Text_2:
# 80 "data/maps/IndustrialPark/scripts.pory"
	.string "I peeked inside Unit 2! A man in a blue\n"
	.string "bandana told me to scram!$"
