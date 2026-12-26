# 3 "data/maps/RegolisShrine/scripts.pory"

# 4 "data/maps/RegolisShrine/scripts.pory"
RegolisShrine_MapScripts::
# 5 "data/maps/RegolisShrine/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, RegolisShrine_OnResume
# 6 "data/maps/RegolisShrine/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, RegolisShrine_OnTransition
# 7 "data/maps/RegolisShrine/scripts.pory"
	.byte 0
# 8 "data/maps/RegolisShrine/scripts.pory"

# 9 "data/maps/RegolisShrine/scripts.pory"
RegolisShrine_OnResume:
# 10 "data/maps/RegolisShrine/scripts.pory"
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, RegolisShrine_EventScript_TryRemoveRegi
# 11 "data/maps/RegolisShrine/scripts.pory"
	end
# 12 "data/maps/RegolisShrine/scripts.pory"

# 13 "data/maps/RegolisShrine/scripts.pory"
RegolisShrine_EventScript_TryRemoveRegi::
# 14 "data/maps/RegolisShrine/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 15 "data/maps/RegolisShrine/scripts.pory"
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
# 16 "data/maps/RegolisShrine/scripts.pory"
	removeobject VAR_LAST_TALKED
# 17 "data/maps/RegolisShrine/scripts.pory"
	return
# 18 "data/maps/RegolisShrine/scripts.pory"

# 19 "data/maps/RegolisShrine/scripts.pory"
RegolisShrine_OnTransition:
# 20 "data/maps/RegolisShrine/scripts.pory"
	call_if_unset FLAG_CAUGHT_REGIROCK, RegolisShrine_EventScript_ShowRegi
# 21 "data/maps/RegolisShrine/scripts.pory"
	end
# 22 "data/maps/RegolisShrine/scripts.pory"

# 23 "data/maps/RegolisShrine/scripts.pory"
RegolisShrine_EventScript_ShowRegi::
# 24 "data/maps/RegolisShrine/scripts.pory"
	clearflag FLAG_HIDE_REGIROCK
# 25 "data/maps/RegolisShrine/scripts.pory"
	return
# 26 "data/maps/RegolisShrine/scripts.pory"

# 27 "data/maps/RegolisShrine/scripts.pory"
RegolisShrine_EventScript_Regi::
# 28 "data/maps/RegolisShrine/scripts.pory"
	lock
# 29 "data/maps/RegolisShrine/scripts.pory"
	faceplayer
# 30 "data/maps/RegolisShrine/scripts.pory"
	waitse
# 31 "data/maps/RegolisShrine/scripts.pory"
	playmoncry SPECIES_REGIROCK, CRY_MODE_ENCOUNTER
# 32 "data/maps/RegolisShrine/scripts.pory"
	delay 40
# 33 "data/maps/RegolisShrine/scripts.pory"
	waitmoncry
# 34 "data/maps/RegolisShrine/scripts.pory"
	setwildbattle SPECIES_REGIROCK, 65
# 35 "data/maps/RegolisShrine/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 36 "data/maps/RegolisShrine/scripts.pory"
	special StartRegiBattle
# 37 "data/maps/RegolisShrine/scripts.pory"
	waitstate
# 38 "data/maps/RegolisShrine/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 39 "data/maps/RegolisShrine/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 40 "data/maps/RegolisShrine/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, RegolisShrine_EventScript_DefeatedRegi
# 41 "data/maps/RegolisShrine/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, RegolisShrine_EventScript_RanFromRegi
# 42 "data/maps/RegolisShrine/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, RegolisShrine_EventScript_RanFromRegi
# 43 "data/maps/RegolisShrine/scripts.pory"
	setflag FLAG_DEFEATED_REGIROCK
# 44 "data/maps/RegolisShrine/scripts.pory"
	setflag FLAG_CAUGHT_REGIROCK
# 45 "data/maps/RegolisShrine/scripts.pory"
	release
# 46 "data/maps/RegolisShrine/scripts.pory"
	end
# 47 "data/maps/RegolisShrine/scripts.pory"

# 48 "data/maps/RegolisShrine/scripts.pory"
RegolisShrine_EventScript_DefeatedRegi::
# 49 "data/maps/RegolisShrine/scripts.pory"
	setflag FLAG_DEFEATED_REGIROCK
# 50 "data/maps/RegolisShrine/scripts.pory"
	goto Common_EventScript_RemoveStaticPokemon
# 51 "data/maps/RegolisShrine/scripts.pory"
	end
# 52 "data/maps/RegolisShrine/scripts.pory"

# 53 "data/maps/RegolisShrine/scripts.pory"
RegolisShrine_EventScript_RanFromRegi::
# 54 "data/maps/RegolisShrine/scripts.pory"
	setvar VAR_0x8004, SPECIES_REGIROCK
# 55 "data/maps/RegolisShrine/scripts.pory"
	goto Common_EventScript_LegendaryFlewAway
# 56 "data/maps/RegolisShrine/scripts.pory"
	end
