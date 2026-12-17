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
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, InkaCity_PokemonCenter_1F_OnTransition_PlantStaff
# 11 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	setflag FLAG_TEMP_DESALINATION_HIDE_CROWD
# 12 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
InkaCity_PokemonCenter_1F_OnTransition_PlantStaff:
# 13 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	end
# 14 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"

# 15 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
InkaCity_PokemonCenter_1F_EventScript_Nurse::
# 16 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	callnative InkaCity_CheckDark
# 17 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	call_if_eq VAR_RESULT, TRUE, InkaCity_PokemonCenter_1F_EventScript_NurseDark
# 18 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	setvar VAR_0x800B, LOCALID_INKA_CITY_NURSE
# 19 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	call Common_EventScript_PkmnCenterNurse
# 20 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	waitmessage
# 21 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	waitbuttonpress
# 22 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	release
# 23 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	end

InkaCity_PokemonCenter_1F_EventScript_NurseDark::
# 27 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	lock
# 28 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	faceplayer
# 29 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	msgbox InkaCity_PokemonCenter_1F_EventScript_NurseDark_Text_0
	return


InkaCity_PokemonCenter_1F_EventScript_Scientist::
# 34 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	lock
# 35 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	faceplayer
# 36 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	goto_if_set FLAG_INKA_CITY_RECEIVED_MYSTIC_WATER, InkaCity_PokemonCenter_1F_EventScript_Scientist_2
# 41 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	msgbox InkaCity_PokemonCenter_1F_EventScript_Scientist_Text_1
# 42 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	giveitem ITEM_MYSTIC_WATER
# 43 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq InkaCity_PokemonCenter_1F_EventScript_Scientist_5
# 48 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	setflag FLAG_INKA_CITY_RECEIVED_MYSTIC_WATER
# 49 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	msgbox InkaCity_PokemonCenter_1F_EventScript_Scientist_Text_3
# 50 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	release
	return

InkaCity_PokemonCenter_1F_EventScript_Scientist_2:
# 37 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	msgbox InkaCity_PokemonCenter_1F_EventScript_Scientist_Text_0
# 38 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	release
	end

InkaCity_PokemonCenter_1F_EventScript_Scientist_5:
# 44 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	msgbox InkaCity_PokemonCenter_1F_EventScript_Scientist_Text_2
# 45 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	release
	end


InkaCity_PokemonCenter_1F_EventScript_PlantWorker::
# 54 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	msgbox InkaCity_PokemonCenter_1F_EventScript_PlantWorker_Text_0, MSGBOX_NPC
	return


InkaCity_PokemonCenter_1F_EventScript_NurseDark_Text_0:
# 29 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	.string "The healing machine runs on its own\n"
	.string "battery, so your Pokémon are in good\l"
	.string "hands.$"

InkaCity_PokemonCenter_1F_EventScript_Scientist_Text_0:
# 37 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	.string "I keep drawing the plant on napkins, so\n"
	.string "I don't forget where everything went.$"

InkaCity_PokemonCenter_1F_EventScript_Scientist_Text_1:
# 41 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	.string "You're the one who fed Number 1!\n"
	.string "They've put us up here until somebody\l"
	.string "decides what to do with us.\p"
	.string "This was on my desk. It's the only thing\n"
	.string "I carried out, apart from the mug.\l"
	.string "Please have it.$"

InkaCity_PokemonCenter_1F_EventScript_Scientist_Text_2:
# 44 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	.string "Your Bag's full! I'll look after it for\n"
	.string "you. I'm not going anywhere.$"

InkaCity_PokemonCenter_1F_EventScript_Scientist_Text_3:
# 49 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	.string "It never runs dry. I used to think the\n"
	.string "plant was like that.$"

InkaCity_PokemonCenter_1F_EventScript_PlantWorker_Text_0:
# 54 "data/maps/InkaCity_PokemonCenter_1F/scripts.pory"
	.string "Eighteen years I've worked there. This\n"
	.string "morning I moaned about the stairs.\p"
	.string "I'd give anything for those stairs.$"
