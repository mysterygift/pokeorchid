MtEmber_MagmaPassDepths_MapScripts::
# 2 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtEmber_MagmaPassDepths_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtEmber_MagmaPassDepths_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	goto_if_set FLAG_SEVII_CAUGHT_GROUDON, MtEmber_MagmaPassDepths_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MtEmber_MagmaPassDepths_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	setflag FLAG_TEMP_11
	return


MtEmber_MagmaPassDepths_EventScript_Groudon::
# 10 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	goto_if_set FLAG_TEMP_11, MtEmber_MagmaPassDepths_EventScript_Groudon_2
# 13 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	lockall
# 14 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	msgbox MtEmber_MagmaPassDepths_EventScript_Groudon_Text_0
# 15 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	closemessage
# 16 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
# 17 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	delay 40
# 18 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	waitmoncry
# 19 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	setwildbattle SPECIES_GROUDON, 80
# 20 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 21 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	waitstate
# 22 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 23 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq MtEmber_MagmaPassDepths_EventScript_Groudon_5
MtEmber_MagmaPassDepths_EventScript_Groudon_4:
# 26 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 27 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	removeobject LOCALID_DEPTHS_GROUDON
# 28 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	setflag FLAG_TEMP_11
# 29 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 30 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	goto_if_unset FLAG_SEVII_CAUGHT_GROUDON, MtEmber_MagmaPassDepths_EventScript_Groudon_8
MtEmber_MagmaPassDepths_EventScript_Groudon_7:
# 33 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	releaseall
	return

MtEmber_MagmaPassDepths_EventScript_Groudon_2:
	end

MtEmber_MagmaPassDepths_EventScript_Groudon_5:
# 24 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	setflag FLAG_SEVII_CAUGHT_GROUDON
	goto MtEmber_MagmaPassDepths_EventScript_Groudon_4

MtEmber_MagmaPassDepths_EventScript_Groudon_8:
# 31 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	msgbox MtEmber_MagmaPassDepths_EventScript_Groudon_Text_1
	goto MtEmber_MagmaPassDepths_EventScript_Groudon_7


MtEmber_MagmaPassDepths_EventScript_Groudon_Text_0:
# 14 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	.string "Groudon is standing in the lava. Its\n"
	.string "eyes are open, and it is watching you.$"

MtEmber_MagmaPassDepths_EventScript_Groudon_Text_1:
# 31 "data/maps/MtEmber_MagmaPassDepths/scripts.pory"
	.string "Groudon has sunk back into the lava.\n"
	.string "The ground's still warm where it stood.$"
