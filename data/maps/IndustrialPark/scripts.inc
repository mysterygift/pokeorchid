IndustrialPark_MapScripts::
	.byte 0


IndustrialPark_EventScript_TownSign::
# 5 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Sign0::
# 9 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign0_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Sign1::
# 13 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq IndustrialPark_EventScript_Sign1_1
# 16 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign1_Text_1, MSGBOX_SIGN
	return

IndustrialPark_EventScript_Sign1_1:
# 14 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign1_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Sign2::
# 21 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign2_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Sign3::
# 25 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Sign3_Text_0, MSGBOX_SIGN
	return


IndustrialPark_EventScript_Npc1::
# 29 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq IndustrialPark_EventScript_Npc1_1
# 31 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge IndustrialPark_EventScript_Npc1_2
# 34 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

IndustrialPark_EventScript_Npc1_1:
# 30 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

IndustrialPark_EventScript_Npc1_2:
# 32 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


IndustrialPark_EventScript_Npc2::
# 39 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq IndustrialPark_EventScript_Npc2_1
# 41 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge IndustrialPark_EventScript_Npc2_2
# 44 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc2_Text_2, MSGBOX_NPC
	return

IndustrialPark_EventScript_Npc2_1:
# 40 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc2_Text_0, MSGBOX_NPC
	return

IndustrialPark_EventScript_Npc2_2:
# 42 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc2_Text_1, MSGBOX_NPC
	return


IndustrialPark_EventScript_Npc3::
# 49 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


IndustrialPark_EventScript_NosyBoy::
# 53 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq IndustrialPark_EventScript_NosyBoy_1
# 55 "data/maps/IndustrialPark/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge IndustrialPark_EventScript_NosyBoy_2
# 58 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_NosyBoy_Text_2, MSGBOX_NPC
	return

IndustrialPark_EventScript_NosyBoy_1:
# 54 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_NosyBoy_Text_0, MSGBOX_NPC
	return

IndustrialPark_EventScript_NosyBoy_2:
# 56 "data/maps/IndustrialPark/scripts.pory"
	msgbox IndustrialPark_EventScript_NosyBoy_Text_1, MSGBOX_NPC
	return


IndustrialPark_EventScript_TownSign_Text_0:
# 5 "data/maps/IndustrialPark/scripts.pory"
	.string "Industrial Park$"

IndustrialPark_EventScript_Sign0_Text_0:
# 9 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 1\n"
	.string "Deliveries round the back.$"

IndustrialPark_EventScript_Sign1_Text_0:
# 14 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 2\n"
	.string "Closed by order of the police.$"

IndustrialPark_EventScript_Sign1_Text_1:
# 16 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 2: MARLIN CO. SHIPPING\n"
	.string "Authorised personnel only.$"

IndustrialPark_EventScript_Sign2_Text_0:
# 21 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 3\n"
	.string "To let.$"

IndustrialPark_EventScript_Sign3_Text_0:
# 25 "data/maps/IndustrialPark/scripts.pory"
	.string "UNIT 4\n"
	.string "No entry.$"

IndustrialPark_EventScript_Npc1_Text_0:
# 30 "data/maps/IndustrialPark/scripts.pory"
	.string "The police are all over Unit 2, and I'd\n"
	.string "only just learned their names.$"

IndustrialPark_EventScript_Npc1_Text_1:
# 32 "data/maps/IndustrialPark/scripts.pory"
	.string "Marlin Co.'s never been busier. The\n"
	.string "water goes out and the money comes in.$"

IndustrialPark_EventScript_Npc1_Text_2:
# 34 "data/maps/IndustrialPark/scripts.pory"
	.string "Marlin Co. keeps odd hours. Its trucks\n"
	.string "come at night with the lights off.$"

IndustrialPark_EventScript_Npc2_Text_0:
# 40 "data/maps/IndustrialPark/scripts.pory"
	.string "I said it was funny, didn't I? Nobody\n"
	.string "ever listens.$"

IndustrialPark_EventScript_Npc2_Text_1:
# 42 "data/maps/IndustrialPark/scripts.pory"
	.string "Everyone's heard of Marlin Co. now. I\n"
	.string "liked it better before.$"

IndustrialPark_EventScript_Npc2_Text_2:
# 44 "data/maps/IndustrialPark/scripts.pory"
	.string "Half these units belong to companies\n"
	.string "nobody's ever heard of. Funny that.$"

IndustrialPark_EventScript_Npc3_Text_0:
# 49 "data/maps/IndustrialPark/scripts.pory"
	.string "Hard hats on past this point. Pokémon\n"
	.string "included.$"

IndustrialPark_EventScript_NosyBoy_Text_0:
# 54 "data/maps/IndustrialPark/scripts.pory"
	.string "The police carried out every single\n"
	.string "crate! I counted them ALL!$"

IndustrialPark_EventScript_NosyBoy_Text_1:
# 56 "data/maps/IndustrialPark/scripts.pory"
	.string "They've got a hundred crates in there,\n"
	.string "and they're ALL water!$"

IndustrialPark_EventScript_NosyBoy_Text_2:
# 58 "data/maps/IndustrialPark/scripts.pory"
	.string "I peeked inside Unit 2! A man in a blue\n"
	.string "bandana told me to scram!$"
