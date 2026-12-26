# 3 "data/maps/FerrumShrine/scripts.pory"

# 4 "data/maps/FerrumShrine/scripts.pory"
FerrumShrine_MapScripts::
# 5 "data/maps/FerrumShrine/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, FerrumShrine_OnResume
# 6 "data/maps/FerrumShrine/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FerrumShrine_OnTransition
# 7 "data/maps/FerrumShrine/scripts.pory"
	.byte 0
# 8 "data/maps/FerrumShrine/scripts.pory"

# 9 "data/maps/FerrumShrine/scripts.pory"
FerrumShrine_OnResume:
# 10 "data/maps/FerrumShrine/scripts.pory"
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, FerrumShrine_EventScript_TryRemoveRegi
# 11 "data/maps/FerrumShrine/scripts.pory"
	end
# 12 "data/maps/FerrumShrine/scripts.pory"

# 13 "data/maps/FerrumShrine/scripts.pory"
FerrumShrine_EventScript_TryRemoveRegi::
# 14 "data/maps/FerrumShrine/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 15 "data/maps/FerrumShrine/scripts.pory"
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
# 16 "data/maps/FerrumShrine/scripts.pory"
	removeobject VAR_LAST_TALKED
# 17 "data/maps/FerrumShrine/scripts.pory"
	return
# 18 "data/maps/FerrumShrine/scripts.pory"

# 19 "data/maps/FerrumShrine/scripts.pory"
FerrumShrine_OnTransition:
# 20 "data/maps/FerrumShrine/scripts.pory"
	call_if_unset FLAG_CAUGHT_REGISTEEL, FerrumShrine_EventScript_ShowRegi
# 21 "data/maps/FerrumShrine/scripts.pory"
	end
# 22 "data/maps/FerrumShrine/scripts.pory"

# 23 "data/maps/FerrumShrine/scripts.pory"
FerrumShrine_EventScript_ShowRegi::
# 24 "data/maps/FerrumShrine/scripts.pory"
	clearflag FLAG_HIDE_REGISTEEL
# 25 "data/maps/FerrumShrine/scripts.pory"
	return
# 26 "data/maps/FerrumShrine/scripts.pory"

# 27 "data/maps/FerrumShrine/scripts.pory"
FerrumShrine_EventScript_Regi::
# 28 "data/maps/FerrumShrine/scripts.pory"
	lock
# 29 "data/maps/FerrumShrine/scripts.pory"
	faceplayer
# 30 "data/maps/FerrumShrine/scripts.pory"
	waitse
# 31 "data/maps/FerrumShrine/scripts.pory"
	playmoncry SPECIES_REGISTEEL, CRY_MODE_ENCOUNTER
# 32 "data/maps/FerrumShrine/scripts.pory"
	delay 40
# 33 "data/maps/FerrumShrine/scripts.pory"
	waitmoncry
# 34 "data/maps/FerrumShrine/scripts.pory"
	setwildbattle SPECIES_REGISTEEL, 65
# 35 "data/maps/FerrumShrine/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 36 "data/maps/FerrumShrine/scripts.pory"
	special StartRegiBattle
# 37 "data/maps/FerrumShrine/scripts.pory"
	waitstate
# 38 "data/maps/FerrumShrine/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 39 "data/maps/FerrumShrine/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 40 "data/maps/FerrumShrine/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, FerrumShrine_EventScript_DefeatedRegi
# 41 "data/maps/FerrumShrine/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FerrumShrine_EventScript_RanFromRegi
# 42 "data/maps/FerrumShrine/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FerrumShrine_EventScript_RanFromRegi
# 43 "data/maps/FerrumShrine/scripts.pory"
	setflag FLAG_DEFEATED_REGISTEEL
# 44 "data/maps/FerrumShrine/scripts.pory"
	setflag FLAG_CAUGHT_REGISTEEL
# 45 "data/maps/FerrumShrine/scripts.pory"
	release
# 46 "data/maps/FerrumShrine/scripts.pory"
	end
# 47 "data/maps/FerrumShrine/scripts.pory"

# 48 "data/maps/FerrumShrine/scripts.pory"
FerrumShrine_EventScript_DefeatedRegi::
# 49 "data/maps/FerrumShrine/scripts.pory"
	setflag FLAG_DEFEATED_REGISTEEL
# 50 "data/maps/FerrumShrine/scripts.pory"
	goto Common_EventScript_RemoveStaticPokemon
# 51 "data/maps/FerrumShrine/scripts.pory"
	end
# 52 "data/maps/FerrumShrine/scripts.pory"

# 53 "data/maps/FerrumShrine/scripts.pory"
FerrumShrine_EventScript_RanFromRegi::
# 54 "data/maps/FerrumShrine/scripts.pory"
	setvar VAR_0x8004, SPECIES_REGISTEEL
# 55 "data/maps/FerrumShrine/scripts.pory"
	goto Common_EventScript_LegendaryFlewAway
# 56 "data/maps/FerrumShrine/scripts.pory"
	end
