# 1 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"

# 2 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
SenokoCity_PokemonCenter_1F_MapScripts::
# 3 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SenokoCity_PokemonCenter_1F_OnTransition
# 4 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
# 5 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	.byte 0
# 6 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"

# 7 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
SenokoCity_PokemonCenter_1F_OnTransition:
# 8 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	setrespawn HEAL_LOCATION_SENOKO_CITY
# 9 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	end
# 10 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"

# 11 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
SenokoCity_PokemonCenter_1F_EventScript_Nurse::
# 12 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	call SenokoCity_PokemonCenter_1F_EventScript_LightsDip
# 13 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_SENOKO_CITY_NURSE
# 14 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 15 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	waitmessage
# 16 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 17 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	release
# 18 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	end

SenokoCity_PokemonCenter_1F_EventScript_LightsDip::
# 23 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_PokemonCenter_1F_EventScript_LightsDip_3
SenokoCity_PokemonCenter_1F_EventScript_LightsDip_1:
	return

SenokoCity_PokemonCenter_1F_EventScript_LightsDip_2:
# 24 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	lock
# 25 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	faceplayer
# 26 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	msgbox SenokoCity_PokemonCenter_1F_EventScript_LightsDip_Text_0
	goto SenokoCity_PokemonCenter_1F_EventScript_LightsDip_1

SenokoCity_PokemonCenter_1F_EventScript_LightsDip_3:
# 23 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_PokemonCenter_1F_EventScript_LightsDip_2
	goto SenokoCity_PokemonCenter_1F_EventScript_LightsDip_1


SenokoCity_PokemonCenter_1F_EventScript_Cafe::
# 33 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_BANG
	goto_if_ge SenokoCity_PokemonCenter_1F_EventScript_Cafe_3
SenokoCity_PokemonCenter_1F_EventScript_Cafe_1:
# 38 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	goto Common_EventScript_OrchidCafe
	return

SenokoCity_PokemonCenter_1F_EventScript_Cafe_2:
# 34 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	lock
# 35 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	faceplayer
# 36 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	msgbox SenokoCity_PokemonCenter_1F_EventScript_Cafe_Text_0
	goto SenokoCity_PokemonCenter_1F_EventScript_Cafe_1

SenokoCity_PokemonCenter_1F_EventScript_Cafe_3:
# 33 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	compare VAR_POWER_PLANT_STORY, POWER_PLANT_SAVED
	goto_if_lt SenokoCity_PokemonCenter_1F_EventScript_Cafe_2
	goto SenokoCity_PokemonCenter_1F_EventScript_Cafe_1


SenokoCity_PokemonCenter_1F_EventScript_LightsDip_Text_0:
# 26 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	.string "The lights keep dipping. The healing\n"
	.string "machine has its own battery, so let's be\l"
	.string "quick.$"

SenokoCity_PokemonCenter_1F_EventScript_Cafe_Text_0:
# 36 "data/maps/SenokoCity_PokemonCenter_1F/scripts.pory"
	.string "I've spilt it all down myself. Was that a\n"
	.string "ship?$"
