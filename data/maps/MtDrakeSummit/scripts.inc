# 1 "data/maps/MtDrakeSummit/scripts.pory"

# 2 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_MapScripts::
# 3 "data/maps/MtDrakeSummit/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, MtDrakeSummit_OnResume
# 4 "data/maps/MtDrakeSummit/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrakeSummit_OnTransition
# 5 "data/maps/MtDrakeSummit/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MtDrakeSummit_OnLoad
# 6 "data/maps/MtDrakeSummit/scripts.pory"
	.byte 0
# 7 "data/maps/MtDrakeSummit/scripts.pory"

# 8 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_OnResume:
# 9 "data/maps/MtDrakeSummit/scripts.pory"
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, MtDrakeSummit_EventScript_TryRemoveRegi
# 10 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 11 "data/maps/MtDrakeSummit/scripts.pory"

# 12 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_TryRemoveRegi::
# 13 "data/maps/MtDrakeSummit/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 14 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
# 15 "data/maps/MtDrakeSummit/scripts.pory"
	removeobject VAR_LAST_TALKED
# 16 "data/maps/MtDrakeSummit/scripts.pory"
	return
# 17 "data/maps/MtDrakeSummit/scripts.pory"

# 18 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_OnTransition:
# 19 "data/maps/MtDrakeSummit/scripts.pory"
	call_if_unset FLAG_DEFEATED_REGIDRAGO, MtDrakeSummit_EventScript_ShowRegi
# 20 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 21 "data/maps/MtDrakeSummit/scripts.pory"

# 22 "data/maps/MtDrakeSummit/scripts.pory"
@ Once the last giant has been faced, the back wall opens on the stair to the Tiksi Temple.
# 23 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_OnLoad:
# 24 "data/maps/MtDrakeSummit/scripts.pory"
	call_if_set FLAG_DEFEATED_REGIDRAGO, MtDrakeSummit_EventScript_SetWay
# 25 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 26 "data/maps/MtDrakeSummit/scripts.pory"

# 27 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_SetWay::
# 28 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 7, 3, 0x245, TRUE
# 29 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 8, 3, 0x246, TRUE
# 30 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 9, 3, 0x247, TRUE
# 31 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 7, 4, 0x24D, TRUE
# 32 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 8, 4, 0x24E, FALSE
# 33 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 9, 4, 0x24F, TRUE
# 34 "data/maps/MtDrakeSummit/scripts.pory"
	return
# 35 "data/maps/MtDrakeSummit/scripts.pory"

# 36 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_OpenWay::
# 37 "data/maps/MtDrakeSummit/scripts.pory"
	setflag FLAG_DEFEATED_REGIDRAGO
# 38 "data/maps/MtDrakeSummit/scripts.pory"
	playse SE_M_ROCK_THROW
# 39 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8004, 1
# 40 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8005, 1
# 41 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8006, 8
# 42 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8007, 5
# 43 "data/maps/MtDrakeSummit/scripts.pory"
	special ShakeCamera
# 44 "data/maps/MtDrakeSummit/scripts.pory"
	waitstate
# 45 "data/maps/MtDrakeSummit/scripts.pory"
	call MtDrakeSummit_EventScript_SetWay
# 46 "data/maps/MtDrakeSummit/scripts.pory"
	special DrawWholeMapView
# 47 "data/maps/MtDrakeSummit/scripts.pory"
	playse SE_DOOR
# 48 "data/maps/MtDrakeSummit/scripts.pory"
	delay 30
# 49 "data/maps/MtDrakeSummit/scripts.pory"
	msgbox MtDrakeSummit_Text_WayOpens, MSGBOX_DEFAULT
# 50 "data/maps/MtDrakeSummit/scripts.pory"
	closemessage
# 51 "data/maps/MtDrakeSummit/scripts.pory"
	release
# 52 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 53 "data/maps/MtDrakeSummit/scripts.pory"

# 54 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_ShowRegi::
# 55 "data/maps/MtDrakeSummit/scripts.pory"
	clearflag FLAG_HIDE_REGIDRAGO
# 56 "data/maps/MtDrakeSummit/scripts.pory"
	return
# 57 "data/maps/MtDrakeSummit/scripts.pory"

# 58 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_Regi::
# 59 "data/maps/MtDrakeSummit/scripts.pory"
	lock
# 60 "data/maps/MtDrakeSummit/scripts.pory"
	faceplayer
# 61 "data/maps/MtDrakeSummit/scripts.pory"
	waitse
# 62 "data/maps/MtDrakeSummit/scripts.pory"
	playmoncry SPECIES_REGIDRAGO, CRY_MODE_ENCOUNTER
# 63 "data/maps/MtDrakeSummit/scripts.pory"
	delay 40
# 64 "data/maps/MtDrakeSummit/scripts.pory"
	waitmoncry
# 65 "data/maps/MtDrakeSummit/scripts.pory"
	setwildbattle SPECIES_REGIDRAGO, 70
# 66 "data/maps/MtDrakeSummit/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 67 "data/maps/MtDrakeSummit/scripts.pory"
	special StartRegiBattle
# 68 "data/maps/MtDrakeSummit/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 69 "data/maps/MtDrakeSummit/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 70 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtDrakeSummit_EventScript_DefeatedRegi
# 71 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MtDrakeSummit_EventScript_RanFromRegi
# 72 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MtDrakeSummit_EventScript_RanFromRegi
# 73 "data/maps/MtDrakeSummit/scripts.pory"
	goto MtDrakeSummit_EventScript_OpenWay
# 74 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 75 "data/maps/MtDrakeSummit/scripts.pory"

# 76 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_DefeatedRegi::
# 77 "data/maps/MtDrakeSummit/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 78 "data/maps/MtDrakeSummit/scripts.pory"
	removeobject VAR_LAST_TALKED
# 79 "data/maps/MtDrakeSummit/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 80 "data/maps/MtDrakeSummit/scripts.pory"
	goto MtDrakeSummit_EventScript_OpenWay
# 81 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 82 "data/maps/MtDrakeSummit/scripts.pory"

# 83 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_RanFromRegi::
# 84 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8004, SPECIES_REGIDRAGO
# 85 "data/maps/MtDrakeSummit/scripts.pory"
	goto Common_EventScript_LegendaryFlewAway
# 86 "data/maps/MtDrakeSummit/scripts.pory"
	end

MtDrakeSummit_Text_WayOpens::
# 89 "data/maps/MtDrakeSummit/scripts.pory"
	.string "The back of the cave slid open. Cold air\n"
	.string "came down, and the sound of the sea\l"
	.string "with it.\p"
	.string "How can there be a sea up here?$"
