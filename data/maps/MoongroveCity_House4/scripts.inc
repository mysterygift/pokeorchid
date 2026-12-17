MoongroveCity_House4_MapScripts::
	.byte 0


MoongroveCity_House4_EventScript_Npc1::
# 4 "data/maps/MoongroveCity_House4/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq MoongroveCity_House4_EventScript_Npc1_1
# 4 "data/maps/MoongroveCity_House4/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq MoongroveCity_House4_EventScript_Npc1_1
# 6 "data/maps/MoongroveCity_House4/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge MoongroveCity_House4_EventScript_Npc1_2
# 9 "data/maps/MoongroveCity_House4/scripts.pory"
	msgbox MoongroveCity_House4_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

MoongroveCity_House4_EventScript_Npc1_1:
# 5 "data/maps/MoongroveCity_House4/scripts.pory"
	msgbox MoongroveCity_House4_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

MoongroveCity_House4_EventScript_Npc1_2:
# 7 "data/maps/MoongroveCity_House4/scripts.pory"
	msgbox MoongroveCity_House4_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


MoongroveCity_House4_EventScript_Npc1_Text_0:
# 5 "data/maps/MoongroveCity_House4/scripts.pory"
	.string "I hung my washing out and a Wingull\n"
	.string "stole a sock. Wingull aren't even from\l"
	.string "around here!$"

MoongroveCity_House4_EventScript_Npc1_Text_1:
# 7 "data/maps/MoongroveCity_House4/scripts.pory"
	.string "The Wingull came back today, and it\n"
	.string "brought me a sock. I think it's pity.$"

MoongroveCity_House4_EventScript_Npc1_Text_2:
# 9 "data/maps/MoongroveCity_House4/scripts.pory"
	.string "I can't wash my socks any more. The\n"
	.string "Wingull has stopped taking them.$"
