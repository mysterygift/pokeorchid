SenokoCity_House1_MapScripts::
	.byte 0


SenokoCity_House1_EventScript_Npc1::
# 4 "data/maps/SenokoCity_House1/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_House1_EventScript_Npc1_5
SenokoCity_House1_EventScript_Npc1_4:
# 6 "data/maps/SenokoCity_House1/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_House1_EventScript_Npc1_2
# 9 "data/maps/SenokoCity_House1/scripts.pory"
	msgbox SenokoCity_House1_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

SenokoCity_House1_EventScript_Npc1_1:
# 5 "data/maps/SenokoCity_House1/scripts.pory"
	msgbox SenokoCity_House1_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

SenokoCity_House1_EventScript_Npc1_2:
# 7 "data/maps/SenokoCity_House1/scripts.pory"
	msgbox SenokoCity_House1_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

SenokoCity_House1_EventScript_Npc1_5:
# 4 "data/maps/SenokoCity_House1/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_House1_EventScript_Npc1_1
	goto SenokoCity_House1_EventScript_Npc1_4


SenokoCity_House1_EventScript_Npc1_Text_0:
# 5 "data/maps/SenokoCity_House1/scripts.pory"
	.string "My crew's up on the farm today. Nobody's\n"
	.string "answering the radio.$"

SenokoCity_House1_EventScript_Npc1_Text_1:
# 7 "data/maps/SenokoCity_House1/scripts.pory"
	.string "All down safe. One of them had a\n"
	.string "Magnemite on her hat.$"

SenokoCity_House1_EventScript_Npc1_Text_2:
# 9 "data/maps/SenokoCity_House1/scripts.pory"
	.string "I climb turbines for a living. Magnemite\n"
	.string "keep sticking to my hard hat.$"
