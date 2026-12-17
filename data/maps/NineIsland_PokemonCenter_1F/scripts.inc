NineIsland_PokemonCenter_1F_MapScripts::
# 2 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
# 3 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NineIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

NineIsland_PokemonCenter_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	setrespawn HEAL_LOCATION_NINE_ISLAND
	return


# 8 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"

# 9 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
NineIsland_PokemonCenter_1F_EventScript_Nurse::
# 10 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_NINE_ISLAND_NURSE
# 11 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 12 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	waitmessage
# 13 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 14 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	release
# 15 "data/maps/NineIsland_PokemonCenter_1F/scripts.pory"
	end
