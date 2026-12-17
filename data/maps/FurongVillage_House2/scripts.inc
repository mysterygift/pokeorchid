FurongVillage_House2_MapScripts::
# 2 "data/maps/FurongVillage_House2/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FurongVillage_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FurongVillage_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FurongVillage_House2/scripts.pory"
	call ChoiTiksi_EventScript_PlaceFenHouse
	return


FurongVillage_House2_EventScript_Npc1::
# 8 "data/maps/FurongVillage_House2/scripts.pory"
	lock
# 9 "data/maps/FurongVillage_House2/scripts.pory"
	faceplayer
# 10 "data/maps/FurongVillage_House2/scripts.pory"
	call ChoiTiksi_EventScript_GetMood
# 11 "data/maps/FurongVillage_House2/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq FurongVillage_House2_EventScript_Npc1_2
# 13 "data/maps/FurongVillage_House2/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_eq FurongVillage_House2_EventScript_Npc1_3
FurongVillage_House2_EventScript_Npc1_1:
# 18 "data/maps/FurongVillage_House2/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, FurongVillage_House2_EventScript_Npc1_7
# 21 "data/maps/FurongVillage_House2/scripts.pory"
	msgbox FurongVillage_House2_EventScript_Npc1_Text_2
FurongVillage_House2_EventScript_Npc1_6:
# 23 "data/maps/FurongVillage_House2/scripts.pory"
	release
	return

FurongVillage_House2_EventScript_Npc1_2:
# 12 "data/maps/FurongVillage_House2/scripts.pory"
	goto ChoiTiksi_EventScript_Fen
	goto FurongVillage_House2_EventScript_Npc1_1

FurongVillage_House2_EventScript_Npc1_3:
# 14 "data/maps/FurongVillage_House2/scripts.pory"
	msgbox FurongVillage_House2_EventScript_Npc1_Text_0
# 15 "data/maps/FurongVillage_House2/scripts.pory"
	release
	end

FurongVillage_House2_EventScript_Npc1_7:
# 19 "data/maps/FurongVillage_House2/scripts.pory"
	msgbox FurongVillage_House2_EventScript_Npc1_Text_1
	goto FurongVillage_House2_EventScript_Npc1_6


FurongVillage_House2_EventScript_Npc1_Text_0:
# 14 "data/maps/FurongVillage_House2/scripts.pory"
	.string "Fen: I've put a sign on my pier,\n"
	.string "Outsider, with my whole name on it. And a\l"
	.string "price. And the hours.\p"
	.string "She's outside. She's loud. It's\n"
	.string "wonderful.$"

FurongVillage_House2_EventScript_Npc1_Text_1:
# 19 "data/maps/FurongVillage_House2/scripts.pory"
	.string "A hundred years, and then one Outsider\n"
	.string "walks up our mountain and puts it right.\l"
	.string "Sit down. This is the good tea. It was\l"
	.string "for my funeral.$"

FurongVillage_House2_EventScript_Npc1_Text_2:
# 21 "data/maps/FurongVillage_House2/scripts.pory"
	.string "Tosa and Tiksi haven't got along for a\n"
	.string "hundred years. Don't take it personally,\l"
	.string "Outsider. Sit down, have some tea.$"
