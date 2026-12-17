SenokoCity_House3_MapScripts::
	.byte 0


SenokoCity_House3_EventScript_Npc1::
# 4 "data/maps/SenokoCity_House3/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_House3_EventScript_Npc1_5
SenokoCity_House3_EventScript_Npc1_4:
# 6 "data/maps/SenokoCity_House3/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_ge SenokoCity_House3_EventScript_Npc1_2
# 9 "data/maps/SenokoCity_House3/scripts.pory"
	msgbox SenokoCity_House3_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

SenokoCity_House3_EventScript_Npc1_1:
# 5 "data/maps/SenokoCity_House3/scripts.pory"
	msgbox SenokoCity_House3_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

SenokoCity_House3_EventScript_Npc1_2:
# 7 "data/maps/SenokoCity_House3/scripts.pory"
	msgbox SenokoCity_House3_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

SenokoCity_House3_EventScript_Npc1_5:
# 4 "data/maps/SenokoCity_House3/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_House3_EventScript_Npc1_1
	goto SenokoCity_House3_EventScript_Npc1_4


SenokoCity_House3_EventScript_Npc1_Text_0:
# 5 "data/maps/SenokoCity_House3/scripts.pory"
	.string "Is Mo's Pikachu all right? It doesn't\n"
	.string "like loud bangs.$"

SenokoCity_House3_EventScript_Npc1_Text_1:
# 7 "data/maps/SenokoCity_House3/scripts.pory"
	.string "Pikachu came round! It only blew one\n"
	.string "fuse.$"

SenokoCity_House3_EventScript_Npc1_Text_2:
# 9 "data/maps/SenokoCity_House3/scripts.pory"
	.string "Mo's Pikachu came to my birthday party\n"
	.string "and lit all the candles! Then it blew a\l"
	.string "fuse.$"
