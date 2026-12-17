# 1 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"

# 2 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
InkaCity_PokemonCenter_1F_MapScripts::
# 3 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, InkaCity_PokemonCenter_1F_OnTransition
# 4 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
# 5 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	.byte 0
# 6 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"

# 7 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
InkaCity_PokemonCenter_1F_OnTransition:
# 8 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	setrespawn HEAL_LOCATION_INKA_CITY
# 9 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	callnative InkaCity_DimIndoors
# 10 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	end
# 11 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"

# 12 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
InkaCity_PokemonCenter_1F_EventScript_Nurse::
# 13 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	callnative InkaCity_CheckDark
# 14 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	call_if_eq VAR_RESULT, TRUE, InkaCity_PokemonCenter_1F_EventScript_NurseDark
# 15 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_INKA_CITY_NURSE
# 16 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 17 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	waitmessage
# 18 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 19 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	release
# 20 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	end

InkaCity_PokemonCenter_1F_EventScript_NurseDark::
# 24 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	lock
# 25 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	faceplayer
# 26 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	msgbox InkaCity_PokemonCenter_1F_EventScript_NurseDark_Text_0
	return


InkaCity_PokemonCenter_1F_EventScript_NurseDark_Text_0:
# 26 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	.string "The healing machine runs on its own\n"
	.string "battery, so your Pokémon are in good\l"
	.string "hands.$"
