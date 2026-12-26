# 3 "data/maps/GavaniPath/scripts.pory"

# 4 "data/maps/GavaniPath/scripts.pory"
GavaniPath_MapScripts::
# 5 "data/maps/GavaniPath/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, GavaniPath_OnResume
# 6 "data/maps/GavaniPath/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, GavaniPath_OnTransition
# 7 "data/maps/GavaniPath/scripts.pory"
	.byte 0
# 8 "data/maps/GavaniPath/scripts.pory"

# 9 "data/maps/GavaniPath/scripts.pory"
GavaniPath_OnResume:
# 10 "data/maps/GavaniPath/scripts.pory"
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, GavaniPath_EventScript_TryRemoveRegi
# 11 "data/maps/GavaniPath/scripts.pory"
	end
# 12 "data/maps/GavaniPath/scripts.pory"

# 13 "data/maps/GavaniPath/scripts.pory"
GavaniPath_EventScript_TryRemoveRegi::
# 14 "data/maps/GavaniPath/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 15 "data/maps/GavaniPath/scripts.pory"
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
# 16 "data/maps/GavaniPath/scripts.pory"
	removeobject VAR_LAST_TALKED
# 17 "data/maps/GavaniPath/scripts.pory"
	return
# 18 "data/maps/GavaniPath/scripts.pory"

# 19 "data/maps/GavaniPath/scripts.pory"
GavaniPath_OnTransition:
# 20 "data/maps/GavaniPath/scripts.pory"
	call_if_unset FLAG_CAUGHT_REGIELEKI, GavaniPath_EventScript_ShowRegi
# 21 "data/maps/GavaniPath/scripts.pory"
	end
# 22 "data/maps/GavaniPath/scripts.pory"

# 23 "data/maps/GavaniPath/scripts.pory"
GavaniPath_EventScript_ShowRegi::
# 24 "data/maps/GavaniPath/scripts.pory"
	clearflag FLAG_HIDE_REGIELEKI
# 25 "data/maps/GavaniPath/scripts.pory"
	return
# 26 "data/maps/GavaniPath/scripts.pory"

# 27 "data/maps/GavaniPath/scripts.pory"
GavaniPath_EventScript_Regi::
# 28 "data/maps/GavaniPath/scripts.pory"
	lock
# 29 "data/maps/GavaniPath/scripts.pory"
	faceplayer
# 30 "data/maps/GavaniPath/scripts.pory"
	waitse
# 31 "data/maps/GavaniPath/scripts.pory"
	playmoncry SPECIES_REGIELEKI, CRY_MODE_ENCOUNTER
# 32 "data/maps/GavaniPath/scripts.pory"
	delay 40
# 33 "data/maps/GavaniPath/scripts.pory"
	waitmoncry
# 34 "data/maps/GavaniPath/scripts.pory"
	setwildbattle SPECIES_REGIELEKI, 65
# 35 "data/maps/GavaniPath/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 36 "data/maps/GavaniPath/scripts.pory"
	special StartRegiBattle
# 37 "data/maps/GavaniPath/scripts.pory"
	waitstate
# 38 "data/maps/GavaniPath/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 39 "data/maps/GavaniPath/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 40 "data/maps/GavaniPath/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, GavaniPath_EventScript_DefeatedRegi
# 41 "data/maps/GavaniPath/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, GavaniPath_EventScript_RanFromRegi
# 42 "data/maps/GavaniPath/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, GavaniPath_EventScript_RanFromRegi
# 43 "data/maps/GavaniPath/scripts.pory"
	setflag FLAG_DEFEATED_REGIELEKI
# 44 "data/maps/GavaniPath/scripts.pory"
	setflag FLAG_CAUGHT_REGIELEKI
# 45 "data/maps/GavaniPath/scripts.pory"
	release
# 46 "data/maps/GavaniPath/scripts.pory"
	end
# 47 "data/maps/GavaniPath/scripts.pory"

# 48 "data/maps/GavaniPath/scripts.pory"
GavaniPath_EventScript_DefeatedRegi::
# 49 "data/maps/GavaniPath/scripts.pory"
	setflag FLAG_DEFEATED_REGIELEKI
# 50 "data/maps/GavaniPath/scripts.pory"
	goto Common_EventScript_RemoveStaticPokemon
# 51 "data/maps/GavaniPath/scripts.pory"
	end
# 52 "data/maps/GavaniPath/scripts.pory"

# 53 "data/maps/GavaniPath/scripts.pory"
GavaniPath_EventScript_RanFromRegi::
# 54 "data/maps/GavaniPath/scripts.pory"
	setvar VAR_0x8004, SPECIES_REGIELEKI
# 55 "data/maps/GavaniPath/scripts.pory"
	goto Common_EventScript_LegendaryFlewAway
# 56 "data/maps/GavaniPath/scripts.pory"
	end
