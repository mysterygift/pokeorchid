SenokoCity_House2_MapScripts::
	.byte 0


SenokoCity_House2_EventScript_Npc1::
# 4 "data/maps/SenokoCity_House2/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_House2_EventScript_Npc1_9
SenokoCity_House2_EventScript_Npc1_7:
# 6 "data/maps/SenokoCity_House2/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq SenokoCity_House2_EventScript_Npc1_2
# 6 "data/maps/SenokoCity_House2/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq SenokoCity_House2_EventScript_Npc1_2
# 8 "data/maps/SenokoCity_House2/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge SenokoCity_House2_EventScript_Npc1_3
# 11 "data/maps/SenokoCity_House2/scripts.pory"
	msgbox SenokoCity_House2_EventScript_Npc1_Text_3, MSGBOX_NPC
	return

SenokoCity_House2_EventScript_Npc1_1:
# 5 "data/maps/SenokoCity_House2/scripts.pory"
	msgbox SenokoCity_House2_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

SenokoCity_House2_EventScript_Npc1_2:
# 7 "data/maps/SenokoCity_House2/scripts.pory"
	msgbox SenokoCity_House2_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

SenokoCity_House2_EventScript_Npc1_3:
# 9 "data/maps/SenokoCity_House2/scripts.pory"
	msgbox SenokoCity_House2_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

SenokoCity_House2_EventScript_Npc1_9:
# 4 "data/maps/SenokoCity_House2/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_House2_EventScript_Npc1_1
	goto SenokoCity_House2_EventScript_Npc1_7


SenokoCity_House2_EventScript_Npc1_Text_0:
# 5 "data/maps/SenokoCity_House2/scripts.pory"
	.string "The meter's going round backwards. Can\n"
	.string "it do that?$"

SenokoCity_House2_EventScript_Npc1_Text_1:
# 7 "data/maps/SenokoCity_House2/scripts.pory"
	.string "My electricity bill is the lowest in\n"
	.string "Tosa. Perks of living next to the Power\l"
	.string "Plant.$"

SenokoCity_House2_EventScript_Npc1_Text_2:
# 9 "data/maps/SenokoCity_House2/scripts.pory"
	.string "I could boil a kettle for next to\n"
	.string "nothing, if I had anything to put in it.$"

SenokoCity_House2_EventScript_Npc1_Text_3:
# 11 "data/maps/SenokoCity_House2/scripts.pory"
	.string "My electricity bill's the lowest in Tosa.\n"
	.string "My water bill's the highest.$"
