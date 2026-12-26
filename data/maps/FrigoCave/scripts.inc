# 3 "data/maps/FrigoCave/scripts.pory"

# 4 "data/maps/FrigoCave/scripts.pory"
FrigoCave_MapScripts::
# 5 "data/maps/FrigoCave/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, FrigoCave_OnResume
# 6 "data/maps/FrigoCave/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FrigoCave_OnTransition
# 7 "data/maps/FrigoCave/scripts.pory"
	.byte 0
# 8 "data/maps/FrigoCave/scripts.pory"

# 9 "data/maps/FrigoCave/scripts.pory"
FrigoCave_OnResume:
# 10 "data/maps/FrigoCave/scripts.pory"
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, FrigoCave_EventScript_TryRemoveRegi
# 11 "data/maps/FrigoCave/scripts.pory"
	end
# 12 "data/maps/FrigoCave/scripts.pory"

# 13 "data/maps/FrigoCave/scripts.pory"
FrigoCave_EventScript_TryRemoveRegi::
# 14 "data/maps/FrigoCave/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 15 "data/maps/FrigoCave/scripts.pory"
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
# 16 "data/maps/FrigoCave/scripts.pory"
	removeobject VAR_LAST_TALKED
# 17 "data/maps/FrigoCave/scripts.pory"
	return
# 18 "data/maps/FrigoCave/scripts.pory"

# 19 "data/maps/FrigoCave/scripts.pory"
FrigoCave_OnTransition:
# 20 "data/maps/FrigoCave/scripts.pory"
	call_if_unset FLAG_CAUGHT_REGICE, FrigoCave_EventScript_ShowRegi
# 21 "data/maps/FrigoCave/scripts.pory"
	end
# 22 "data/maps/FrigoCave/scripts.pory"

# 23 "data/maps/FrigoCave/scripts.pory"
FrigoCave_EventScript_ShowRegi::
# 24 "data/maps/FrigoCave/scripts.pory"
	clearflag FLAG_HIDE_REGICE
# 25 "data/maps/FrigoCave/scripts.pory"
	return
# 26 "data/maps/FrigoCave/scripts.pory"

# 27 "data/maps/FrigoCave/scripts.pory"
FrigoCave_EventScript_Regi::
# 28 "data/maps/FrigoCave/scripts.pory"
	lock
# 29 "data/maps/FrigoCave/scripts.pory"
	faceplayer
# 30 "data/maps/FrigoCave/scripts.pory"
	waitse
# 31 "data/maps/FrigoCave/scripts.pory"
	playmoncry SPECIES_REGICE, CRY_MODE_ENCOUNTER
# 32 "data/maps/FrigoCave/scripts.pory"
	delay 40
# 33 "data/maps/FrigoCave/scripts.pory"
	waitmoncry
# 34 "data/maps/FrigoCave/scripts.pory"
	setwildbattle SPECIES_REGICE, 65
# 35 "data/maps/FrigoCave/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 36 "data/maps/FrigoCave/scripts.pory"
	special StartRegiBattle
# 37 "data/maps/FrigoCave/scripts.pory"
	waitstate
# 38 "data/maps/FrigoCave/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 39 "data/maps/FrigoCave/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 40 "data/maps/FrigoCave/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, FrigoCave_EventScript_DefeatedRegi
# 41 "data/maps/FrigoCave/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FrigoCave_EventScript_RanFromRegi
# 42 "data/maps/FrigoCave/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FrigoCave_EventScript_RanFromRegi
# 43 "data/maps/FrigoCave/scripts.pory"
	setflag FLAG_DEFEATED_REGICE
# 44 "data/maps/FrigoCave/scripts.pory"
	setflag FLAG_CAUGHT_REGICE
# 45 "data/maps/FrigoCave/scripts.pory"
	release
# 46 "data/maps/FrigoCave/scripts.pory"
	end
# 47 "data/maps/FrigoCave/scripts.pory"

# 48 "data/maps/FrigoCave/scripts.pory"
FrigoCave_EventScript_DefeatedRegi::
# 49 "data/maps/FrigoCave/scripts.pory"
	setflag FLAG_DEFEATED_REGICE
# 50 "data/maps/FrigoCave/scripts.pory"
	goto Common_EventScript_RemoveStaticPokemon
# 51 "data/maps/FrigoCave/scripts.pory"
	end
# 52 "data/maps/FrigoCave/scripts.pory"

# 53 "data/maps/FrigoCave/scripts.pory"
FrigoCave_EventScript_RanFromRegi::
# 54 "data/maps/FrigoCave/scripts.pory"
	setvar VAR_0x8004, SPECIES_REGICE
# 55 "data/maps/FrigoCave/scripts.pory"
	goto Common_EventScript_LegendaryFlewAway
# 56 "data/maps/FrigoCave/scripts.pory"
	end
