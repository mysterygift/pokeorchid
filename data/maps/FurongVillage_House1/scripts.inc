FurongVillage_House1_MapScripts::
	.byte 0


FurongVillage_House1_EventScript_Npc1::
# 4 "data/maps/FurongVillage_House1/scripts.pory"
	lock
# 5 "data/maps/FurongVillage_House1/scripts.pory"
	faceplayer
# 6 "data/maps/FurongVillage_House1/scripts.pory"
	call ChoiTiksi_EventScript_GetMood
# 7 "data/maps/FurongVillage_House1/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq FurongVillage_House1_EventScript_Npc1_2
FurongVillage_House1_EventScript_Npc1_1:
# 10 "data/maps/FurongVillage_House1/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq FurongVillage_House1_EventScript_Npc1_5
FurongVillage_House1_EventScript_Npc1_4:
# 13 "data/maps/FurongVillage_House1/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, FurongVillage_House1_EventScript_Npc1_8
# 16 "data/maps/FurongVillage_House1/scripts.pory"
	msgbox FurongVillage_House1_EventScript_Npc1_Text_1
FurongVillage_House1_EventScript_Npc1_7:
# 18 "data/maps/FurongVillage_House1/scripts.pory"
	release
	return

FurongVillage_House1_EventScript_Npc1_2:
# 8 "data/maps/FurongVillage_House1/scripts.pory"
	goto ChoiTiksi_EventScript_House1Awake
	goto FurongVillage_House1_EventScript_Npc1_1

FurongVillage_House1_EventScript_Npc1_5:
# 11 "data/maps/FurongVillage_House1/scripts.pory"
	goto ChoiTiksi_EventScript_House1Slept
	goto FurongVillage_House1_EventScript_Npc1_4

FurongVillage_House1_EventScript_Npc1_8:
# 14 "data/maps/FurongVillage_House1/scripts.pory"
	msgbox FurongVillage_House1_EventScript_Npc1_Text_0
	goto FurongVillage_House1_EventScript_Npc1_7


FurongVillage_House1_EventScript_Npc1_Text_0:
# 14 "data/maps/FurongVillage_House1/scripts.pory"
	.string "So it's finished. They took the man in\n"
	.string "blue down to the pier in the rain, and\l"
	.string "your captain gave him a blanket. I'd not\l"
	.string "have done that, Outsider. I've been\l"
	.string "thinking about it ever since.$"

FurongVillage_House1_EventScript_Npc1_Text_1:
# 16 "data/maps/FurongVillage_House1/scripts.pory"
	.string "That ship you came in on, Outsider, has\n"
	.string "been running between here and Tosa for\l"
	.string "months. Always at night.$"
