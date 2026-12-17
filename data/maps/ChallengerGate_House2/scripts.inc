ChallengerGate_House2_MapScripts::
	.byte 0


ChallengerGate_House2_EventScript_Npc1::
# 4 "data/maps/ChallengerGate_House2/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq ChallengerGate_House2_EventScript_Npc1_1
# 4 "data/maps/ChallengerGate_House2/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq ChallengerGate_House2_EventScript_Npc1_1
# 6 "data/maps/ChallengerGate_House2/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge ChallengerGate_House2_EventScript_Npc1_2
# 9 "data/maps/ChallengerGate_House2/scripts.pory"
	msgbox ChallengerGate_House2_EventScript_Npc1_Text_2, MSGBOX_NPC
	return

ChallengerGate_House2_EventScript_Npc1_1:
# 5 "data/maps/ChallengerGate_House2/scripts.pory"
	msgbox ChallengerGate_House2_EventScript_Npc1_Text_0, MSGBOX_NPC
	return

ChallengerGate_House2_EventScript_Npc1_2:
# 7 "data/maps/ChallengerGate_House2/scripts.pory"
	msgbox ChallengerGate_House2_EventScript_Npc1_Text_1, MSGBOX_NPC
	return


ChallengerGate_House2_EventScript_Npc1_Text_0:
# 5 "data/maps/ChallengerGate_House2/scripts.pory"
	.string "I sell sandwiches to Trainers heading\n"
	.string "up the mountain. Nobody ever comes\l"
	.string "back for a second one.$"

ChallengerGate_House2_EventScript_Npc1_Text_1:
# 7 "data/maps/ChallengerGate_House2/scripts.pory"
	.string "Nobody comes back for a second\n"
	.string "sandwich. They come back for the water.$"

ChallengerGate_House2_EventScript_Npc1_Text_2:
# 9 "data/maps/ChallengerGate_House2/scripts.pory"
	.string "I used to give a cup of water with every\n"
	.string "sandwich. Now I give sympathy.$"
