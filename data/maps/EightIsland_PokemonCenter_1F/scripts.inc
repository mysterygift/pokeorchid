EightIsland_PokemonCenter_1F_MapScripts::
# 2 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
# 3 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, EightIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

EightIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	setrespawn HEAL_LOCATION_EIGHT_ISLAND
	return


# 8 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"

# 9 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
EightIsland_PokemonCenter_1F_EventScript_Nurse::
# 10 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_EIGHT_ISLAND_NURSE
# 11 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 12 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	waitmessage
# 13 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 14 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	release
# 15 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	end

EightIsland_PokemonCenter_1F_EventScript_Gentleman::
# 19 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	msgbox EightIsland_PokemonCenter_1F_EventScript_Gentleman_Text_0, MSGBOX_NPC
	return


EightIsland_PokemonCenter_1F_EventScript_Gentleman_Text_0:
# 19 "data/maps/EightIsland_PokemonCenter_1F/scripts.pory"
	.string "I always heal up before I dive. You\n"
	.string "never know what's in the weed down\l"
	.string "there.$"
