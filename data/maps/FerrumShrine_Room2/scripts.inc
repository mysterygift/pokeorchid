FerrumShrine_Room2_MapScripts::
# 2 "data/maps/FerrumShrine_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FerrumShrine_Room2_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/FerrumShrine_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FerrumShrine_Room2_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

FerrumShrine_Room2_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FerrumShrine_Room2/scripts.pory"
	call FerrumShrine_EventScript_OnTransition
	end

FerrumShrine_Room2_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/FerrumShrine_Room2/scripts.pory"
	call FerrumShrine_EventScript_OnLoad
	end


FerrumShrine_Room2_EventScript_Ambrus::
# 13 "data/maps/FerrumShrine_Room2/scripts.pory"
	trainerbattle_single TRAINER_AMBRUS, FerrumShrine_Room2_Text_AmbrusIntro, FerrumShrine_Room2_Text_AmbrusDefeat
# 14 "data/maps/FerrumShrine_Room2/scripts.pory"
	msgbox FerrumShrine_Room2_Text_AmbrusPost, MSGBOX_AUTOCLOSE
	return


FerrumShrine_Room2_Text_AmbrusIntro::
# 17 "data/maps/FerrumShrine_Room2/scripts.pory"
	.string "Iron on the floor, iron in the walls, iron\n"
	.string "in my Pokémon. You're outnumbered,\l"
	.string "Outsider!$"

FerrumShrine_Room2_Text_AmbrusDefeat::
# 21 "data/maps/FerrumShrine_Room2/scripts.pory"
	.string "The iron's with you.$"

FerrumShrine_Room2_Text_AmbrusPost::
# 25 "data/maps/FerrumShrine_Room2/scripts.pory"
	.string "See the blue veins? That's lodestone.\n"
	.string "It caught my belt buckle once. I leave\l"
	.string "the belt at home now.$"
