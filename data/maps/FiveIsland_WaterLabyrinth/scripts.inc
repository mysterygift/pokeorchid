FiveIsland_WaterLabyrinth_MapScripts::
	.byte 0


FiveIsland_WaterLabyrinth_EventScript_EggGentleman::
# 4 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	lock
# 5 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	faceplayer
# 6 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	goto_if_set FLAG_SEVII_LABYRINTH_EGG, FiveIsland_WaterLabyrinth_EventScript_EggGentleman_2
# 11 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	msgbox FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_1, MSGBOX_YESNO
# 12 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FiveIsland_WaterLabyrinth_EventScript_EggGentleman_5
	getpartysize
# 0 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq FiveIsland_WaterLabyrinth_EventScript_EggGentleman_8
# 22 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	giveegg SPECIES_TOGEPI
# 23 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	setflag FLAG_SEVII_LABYRINTH_EGG
# 24 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 25 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	message FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_4
# 26 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	waitfanfare
# 27 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	msgbox FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_5
# 28 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	release
	end

FiveIsland_WaterLabyrinth_EventScript_EggGentleman_2:
# 7 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	msgbox FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_0
# 8 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	release
	end

FiveIsland_WaterLabyrinth_EventScript_EggGentleman_5:
# 13 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	msgbox FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_2
# 14 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	release
	end

FiveIsland_WaterLabyrinth_EventScript_EggGentleman_8:
# 18 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	msgbox FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_3
# 19 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	release
	end


FiveIsland_WaterLabyrinth_EventScript_Alize::
# 33 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	msgbox FiveIsland_WaterLabyrinth_EventScript_Alize_Text_0, MSGBOX_NPC
	return


FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_0:
# 7 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	.string "How's the Egg? Mine always hatched on\n"
	.string "the ferry. It's the rocking that does\l"
	.string "it.$"

FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_1:
# 11 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	.string "Good day to you! I used to walk the\n"
	.string "whole of Kanto with my Pokémon. These\l"
	.string "days I sit on this rock and watch the\l"
	.string "boats go wrong.\p"
	.string "Now, I've been given an Egg, and I'm too\n"
	.string "old to walk it anywhere. You look as if\l"
	.string "you never sit down. Would you take it?$"

FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_2:
# 13 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	.string "Quite right. It's a big thing, an Egg. I'll\n"
	.string "be here.$"

FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_3:
# 18 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	.string "Ah, but you've six with you already.\n"
	.string "Leave one at home, and come back.$"

FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_4:
# 25 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	.string "{PLAYER} received the Egg!$"

FiveIsland_WaterLabyrinth_EventScript_EggGentleman_Text_5:
# 27 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	.string "Keep it warm, and take it somewhere\n"
	.string "interesting. It's listening, you know.$"

FiveIsland_WaterLabyrinth_EventScript_Alize_Text_0:
# 33 "data/maps/FiveIsland_WaterLabyrinth/scripts.pory"
	.string "I'm painting every rock in the\n"
	.string "Labyrinth. I've done thirty-one. I think\l"
	.string "I did one of them twice.$"
