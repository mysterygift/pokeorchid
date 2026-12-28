@ Orchid G18: Hidden Grottos (src/hidden_grotto.c). Pressing A at a darker seam between two trees.
EventScript_HiddenGrotto::
	lockall
	special HiddenGrotto_BufferText
	msgbox gStringVar4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_HiddenGrotto_Stay
	closemessage
	playse SE_M_SAND_ATTACK
	special HiddenGrotto_Warp
	waitstate
	end

EventScript_HiddenGrotto_Stay::
	releaseall
	end

@ A glade with one Pokemon in it (the last fields of its row in src/hidden_grotto.c). It hides behind FLAG_TEMP_1, so one you beat or
@ ran from is back the next time you press through the trees.
HiddenGrotto_EventScript_OnTransition::
	special HiddenGrotto_BufferPokemon
	call_if_eq VAR_RESULT, TRUE, HiddenGrotto_EventScript_HidePokemon
	end

HiddenGrotto_EventScript_HidePokemon::
	setflag FLAG_TEMP_1
	return

HiddenGrotto_EventScript_FaceNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	setvar VAR_TEMP_4, 1
	end

HiddenGrotto_EventScript_Pokemon::
	lock
	faceplayer
	special HiddenGrotto_BufferPokemon
	waitse
	playmoncry VAR_0x8004, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_EEVEE, 5 @ only clears the last battle; the next line puts the real one in
	createmon 1, 0, VAR_0x8004, VAR_0x8005, abilityNum=2
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, HiddenGrotto_EventScript_Gone
	special HiddenGrotto_SetCaught
HiddenGrotto_EventScript_Gone::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

HiddenGrotto_EventScript_Leave::
	lockall
	playse SE_M_SAND_ATTACK
	special HiddenGrotto_WarpOut
	waitstate
	end
