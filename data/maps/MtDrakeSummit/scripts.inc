# 3 "data/maps/MtDrakeSummit/scripts.pory"

# 4 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_MapScripts::
# 5 "data/maps/MtDrakeSummit/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, MtDrakeSummit_OnResume
# 6 "data/maps/MtDrakeSummit/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrakeSummit_OnTransition
# 7 "data/maps/MtDrakeSummit/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MtDrakeSummit_OnLoad
# 8 "data/maps/MtDrakeSummit/scripts.pory"
	.byte 0
# 9 "data/maps/MtDrakeSummit/scripts.pory"

# 10 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_OnResume:
# 11 "data/maps/MtDrakeSummit/scripts.pory"
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, MtDrakeSummit_EventScript_TryRemoveRegi
# 12 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 13 "data/maps/MtDrakeSummit/scripts.pory"

# 14 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_TryRemoveRegi::
# 15 "data/maps/MtDrakeSummit/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 16 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
# 17 "data/maps/MtDrakeSummit/scripts.pory"
	removeobject VAR_LAST_TALKED
# 18 "data/maps/MtDrakeSummit/scripts.pory"
	return
# 19 "data/maps/MtDrakeSummit/scripts.pory"

# 20 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_OnTransition:
# 21 "data/maps/MtDrakeSummit/scripts.pory"
	call_if_unset FLAG_CAUGHT_REGIDRAGO, MtDrakeSummit_EventScript_ShowRegi
# 22 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 23 "data/maps/MtDrakeSummit/scripts.pory"

# 24 "data/maps/MtDrakeSummit/scripts.pory"
@ Once the last giant has been faced, the back wall opens on the stair to the Tiksi Temple.
# 25 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_OnLoad:
# 26 "data/maps/MtDrakeSummit/scripts.pory"
	call_if_set FLAG_DEFEATED_REGIDRAGO, MtDrakeSummit_EventScript_SetWay
# 27 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 28 "data/maps/MtDrakeSummit/scripts.pory"

# 29 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_SetWay::
# 30 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 7, 3, 0x245, TRUE
# 31 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 8, 3, 0x246, TRUE
# 32 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 9, 3, 0x247, TRUE
# 33 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 7, 4, 0x24D, TRUE
# 34 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 8, 4, 0x24E, FALSE
# 35 "data/maps/MtDrakeSummit/scripts.pory"
	setmetatile 9, 4, 0x24F, TRUE
# 36 "data/maps/MtDrakeSummit/scripts.pory"
	return
# 37 "data/maps/MtDrakeSummit/scripts.pory"

# 38 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_OpenWay::
# 39 "data/maps/MtDrakeSummit/scripts.pory"
	setflag FLAG_DEFEATED_REGIDRAGO
# 40 "data/maps/MtDrakeSummit/scripts.pory"
	playse SE_M_ROCK_THROW
# 41 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8004, 1
# 42 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8005, 1
# 43 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8006, 8
# 44 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8007, 5
# 45 "data/maps/MtDrakeSummit/scripts.pory"
	special ShakeCamera
# 46 "data/maps/MtDrakeSummit/scripts.pory"
	waitstate
# 47 "data/maps/MtDrakeSummit/scripts.pory"
	call MtDrakeSummit_EventScript_SetWay
# 48 "data/maps/MtDrakeSummit/scripts.pory"
	special DrawWholeMapView
# 49 "data/maps/MtDrakeSummit/scripts.pory"
	playse SE_DOOR
# 50 "data/maps/MtDrakeSummit/scripts.pory"
	delay 30
# 51 "data/maps/MtDrakeSummit/scripts.pory"
	msgbox MtDrakeSummit_Text_WayOpens, MSGBOX_DEFAULT
# 52 "data/maps/MtDrakeSummit/scripts.pory"
	closemessage
# 53 "data/maps/MtDrakeSummit/scripts.pory"
	release
# 54 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 55 "data/maps/MtDrakeSummit/scripts.pory"

# 56 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_ShowRegi::
# 57 "data/maps/MtDrakeSummit/scripts.pory"
	clearflag FLAG_HIDE_REGIDRAGO
# 58 "data/maps/MtDrakeSummit/scripts.pory"
	return
# 59 "data/maps/MtDrakeSummit/scripts.pory"

# 60 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_Regi::
# 61 "data/maps/MtDrakeSummit/scripts.pory"
	lock
# 62 "data/maps/MtDrakeSummit/scripts.pory"
	faceplayer
# 63 "data/maps/MtDrakeSummit/scripts.pory"
	waitse
# 64 "data/maps/MtDrakeSummit/scripts.pory"
	playmoncry SPECIES_REGIDRAGO, CRY_MODE_ENCOUNTER
# 65 "data/maps/MtDrakeSummit/scripts.pory"
	delay 40
# 66 "data/maps/MtDrakeSummit/scripts.pory"
	waitmoncry
# 67 "data/maps/MtDrakeSummit/scripts.pory"
	setwildbattle SPECIES_REGIDRAGO, 70
# 68 "data/maps/MtDrakeSummit/scripts.pory"
	setflag FLAG_SYS_CTRL_OBJ_DELETE
# 69 "data/maps/MtDrakeSummit/scripts.pory"
	special StartRegiBattle
# 70 "data/maps/MtDrakeSummit/scripts.pory"
	waitstate
# 71 "data/maps/MtDrakeSummit/scripts.pory"
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
# 72 "data/maps/MtDrakeSummit/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 73 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtDrakeSummit_EventScript_DefeatedRegi
# 74 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MtDrakeSummit_EventScript_RanFromRegi
# 75 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MtDrakeSummit_EventScript_RanFromRegi
# 76 "data/maps/MtDrakeSummit/scripts.pory"
	setflag FLAG_CAUGHT_REGIDRAGO
# 77 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGIDRAGO, MtDrakeSummit_EventScript_WayOpenAlready
# 78 "data/maps/MtDrakeSummit/scripts.pory"
	goto MtDrakeSummit_EventScript_OpenWay
# 79 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 80 "data/maps/MtDrakeSummit/scripts.pory"

# 81 "data/maps/MtDrakeSummit/scripts.pory"
@ Faced before: the way is open already, so no second shake
# 82 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_WayOpenAlready::
# 83 "data/maps/MtDrakeSummit/scripts.pory"
	release
# 84 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 85 "data/maps/MtDrakeSummit/scripts.pory"

# 86 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_DefeatedRegi::
# 87 "data/maps/MtDrakeSummit/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 88 "data/maps/MtDrakeSummit/scripts.pory"
	removeobject VAR_LAST_TALKED
# 89 "data/maps/MtDrakeSummit/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 90 "data/maps/MtDrakeSummit/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGIDRAGO, MtDrakeSummit_EventScript_WayOpenAlready
# 91 "data/maps/MtDrakeSummit/scripts.pory"
	goto MtDrakeSummit_EventScript_OpenWay
# 92 "data/maps/MtDrakeSummit/scripts.pory"
	end
# 93 "data/maps/MtDrakeSummit/scripts.pory"

# 94 "data/maps/MtDrakeSummit/scripts.pory"
MtDrakeSummit_EventScript_RanFromRegi::
# 95 "data/maps/MtDrakeSummit/scripts.pory"
	setvar VAR_0x8004, SPECIES_REGIDRAGO
# 96 "data/maps/MtDrakeSummit/scripts.pory"
	goto Common_EventScript_LegendaryFlewAway
# 97 "data/maps/MtDrakeSummit/scripts.pory"
	end

MtDrakeSummit_Text_WayOpens::
# 100 "data/maps/MtDrakeSummit/scripts.pory"
	.string "The back of the cave slid open. Cold air\n"
	.string "came down, and the sound of the sea\l"
	.string "with it.\p"
	.string "How can there be a sea up here?$"
