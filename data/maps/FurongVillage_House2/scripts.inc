FurongVillage_House2_MapScripts::
	.byte 0


FurongVillage_House2_EventScript_Npc1::
# 4 "data/maps/FurongVillage_House2/scripts.pory"
	lock
# 5 "data/maps/FurongVillage_House2/scripts.pory"
	faceplayer
# 6 "data/maps/FurongVillage_House2/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, FurongVillage_House2_EventScript_Npc1_2
# 9 "data/maps/FurongVillage_House2/scripts.pory"
	msgbox FurongVillage_House2_EventScript_Npc1_Text_1
FurongVillage_House2_EventScript_Npc1_1:
# 11 "data/maps/FurongVillage_House2/scripts.pory"
	release
	return

FurongVillage_House2_EventScript_Npc1_2:
# 7 "data/maps/FurongVillage_House2/scripts.pory"
	msgbox FurongVillage_House2_EventScript_Npc1_Text_0
	goto FurongVillage_House2_EventScript_Npc1_1


FurongVillage_House2_EventScript_Npc1_Text_0:
# 7 "data/maps/FurongVillage_House2/scripts.pory"
	.string "A hundred years, and then one Outsider\n"
	.string "walks up our mountain and puts it right.\l"
	.string "Sit down. This is the good tea. It was\l"
	.string "for my funeral.$"

FurongVillage_House2_EventScript_Npc1_Text_1:
# 9 "data/maps/FurongVillage_House2/scripts.pory"
	.string "Tosa and Tiksi haven't got along for a\n"
	.string "hundred years. Don't take it personally,\l"
	.string "Outsider. Sit down, have some tea.$"
