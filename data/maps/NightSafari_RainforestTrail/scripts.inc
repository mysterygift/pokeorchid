NightSafari_RainforestTrail_MapScripts::
# 2 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NightSafari_RainforestTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, NightSafari_RainforestTrail_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

NightSafari_RainforestTrail_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	call NightSafari_EventScript_DayNightObjects
# 4 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	call NightSafari_RainforestTrail_EventScript_BustObjects
	return

NightSafari_RainforestTrail_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	call NightSafari_RainforestTrail_EventScript_SetGap
# 8 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	special NightSafari_DrawFeeders
	return


NightSafari_RainforestTrail_EventScript_Person1::
# 13 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	msgbox NightSafari_RainforestTrail_EventScript_Person1_Text_0, MSGBOX_NPC
	return


NightSafari_RainforestTrail_EventScript_Person2::
# 17 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	msgbox NightSafari_RainforestTrail_EventScript_Person2_Text_0, MSGBOX_NPC
	return


NightSafari_RainforestTrail_EventScript_Person3::
# 21 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	msgbox NightSafari_RainforestTrail_EventScript_Person3_Text_0, MSGBOX_NPC
	return


NightSafari_RainforestTrail_EventScript_BustObjects::
# 25 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	setflag FLAG_TEMP_3
# 26 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	setflag FLAG_TEMP_4
# 27 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	compare VAR_NIGHT_SAFARI_BUST, 2
	goto_if_ge NightSafari_RainforestTrail_EventScript_BustObjects_2
# 29 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	compare VAR_NIGHT_SAFARI_BUST, 0
	goto_if_eq NightSafari_RainforestTrail_EventScript_BustObjects_4
NightSafari_RainforestTrail_EventScript_BustObjects_1:
	return

NightSafari_RainforestTrail_EventScript_BustObjects_2:
# 28 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	clearflag FLAG_TEMP_4
	goto NightSafari_RainforestTrail_EventScript_BustObjects_1

NightSafari_RainforestTrail_EventScript_BustObjects_3:
# 30 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	gettimeofday
# 31 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_ne NightSafari_RainforestTrail_EventScript_BustObjects_8
	goto NightSafari_RainforestTrail_EventScript_BustObjects_1

NightSafari_RainforestTrail_EventScript_BustObjects_4:
# 29 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	goto_if_unset FLAG_SYS_SAFARI_MODE, NightSafari_RainforestTrail_EventScript_BustObjects_3
	goto NightSafari_RainforestTrail_EventScript_BustObjects_1

NightSafari_RainforestTrail_EventScript_BustObjects_8:
# 32 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	clearflag FLAG_TEMP_3
	goto NightSafari_RainforestTrail_EventScript_BustObjects_1


NightSafari_RainforestTrail_EventScript_SetGap::
# 39 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	compare VAR_NIGHT_SAFARI_BUST, 2
	goto_if_ge NightSafari_RainforestTrail_EventScript_SetGap_2
# 42 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	goto_if_set FLAG_SYS_SAFARI_MODE, NightSafari_RainforestTrail_EventScript_SetGap_5
NightSafari_RainforestTrail_EventScript_SetGap_4:
# 45 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	compare VAR_NIGHT_SAFARI_BUST, 1
	goto_if_eq NightSafari_RainforestTrail_EventScript_SetGap_8
# 48 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	gettimeofday
# 49 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq NightSafari_RainforestTrail_EventScript_SetGap_11
NightSafari_RainforestTrail_EventScript_SetGap_10:
	return

NightSafari_RainforestTrail_EventScript_SetGap_2:
	return

NightSafari_RainforestTrail_EventScript_SetGap_5:
# 43 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	goto NightSafari_RainforestTrail_EventScript_CloseGap
	goto NightSafari_RainforestTrail_EventScript_SetGap_4

NightSafari_RainforestTrail_EventScript_SetGap_8:
	return

NightSafari_RainforestTrail_EventScript_SetGap_11:
# 50 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	goto NightSafari_RainforestTrail_EventScript_CloseGap
	goto NightSafari_RainforestTrail_EventScript_SetGap_10


NightSafari_RainforestTrail_EventScript_CloseGap::
# 57 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	setmetatile 24, 0, 0x0C6, TRUE
# 58 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	setmetatile 25, 0, 0x0C6, TRUE
# 59 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	setmetatile 24, 1, 0x0C6, TRUE
# 60 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	setmetatile 25, 1, 0x0C6, TRUE
	return


NightSafari_RainforestTrail_EventScript_Lookout::
# 65 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	trainerbattle_double TRAINER_NIGHT_SAFARI_LOOKOUTS, NightSafari_RainforestTrail_Text_LookoutIntro, NightSafari_RainforestTrail_Text_LookoutDefeat, NightSafari_RainforestTrail_Text_LookoutNotEnough, NightSafari_RainforestTrail_EventScript_LookoutsFlee
# 66 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	release
	return


# 69 "data/maps/NightSafari_RainforestTrail/scripts.pory"
NightSafari_RainforestTrail_Movement_Flee:
# 70 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	walk_fast_up
# 70 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	walk_fast_up
# 70 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	walk_fast_up
	step_end

NightSafari_RainforestTrail_EventScript_LookoutsFlee::
# 74 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	msgbox NightSafari_RainforestTrail_EventScript_LookoutsFlee_Text_0
# 75 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	closemessage
# 76 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	applymovement LOCALID_NIGHT_SAFARI_LOOKOUT_1, NightSafari_RainforestTrail_Movement_Flee
# 77 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	applymovement LOCALID_NIGHT_SAFARI_LOOKOUT_2, NightSafari_RainforestTrail_Movement_Flee
# 78 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	waitmovement 0
# 79 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	removeobject LOCALID_NIGHT_SAFARI_LOOKOUT_1
# 80 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	removeobject LOCALID_NIGHT_SAFARI_LOOKOUT_2
# 81 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	setvar VAR_NIGHT_SAFARI_BUST, 1
# 82 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	releaseall
	return


NightSafari_RainforestTrail_EventScript_GapRangerM::
# 98 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	msgbox NightSafari_RainforestTrail_EventScript_GapRangerM_Text_0, MSGBOX_NPC
	return


NightSafari_RainforestTrail_EventScript_GapRangerF::
# 102 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	msgbox NightSafari_RainforestTrail_EventScript_GapRangerF_Text_0, MSGBOX_NPC
	return


NightSafari_RainforestTrail_EventScript_Sign::
# 106 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	msgbox NightSafari_RainforestTrail_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


NightSafari_RainforestTrail_EventScript_Person1_Text_0:
# 13 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "The Sinistea here rattle in the hollow\n"
	.string "trees at night. It's lovely, if you like\l"
	.string "being haunted.$"

NightSafari_RainforestTrail_EventScript_Person2_Text_0:
# 17 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "It's so peaceful in the daytime. I nap\n"
	.string "under these trees between classes.$"

NightSafari_RainforestTrail_EventScript_Person3_Text_0:
# 21 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "A Pumpkaboo followed me down the path\n"
	.string "just now. I think it wants to come home\l"
	.string "with me!$"

NightSafari_RainforestTrail_EventScript_LookoutsFlee_Text_0:
# 74 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "We're only the lookouts! Shelly is going\n"
	.string "to have our heads for this!$"

NightSafari_RainforestTrail_EventScript_GapRangerM_Text_0:
# 98 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "This path is closed while the rescued\n"
	.string "Pokémon recover. Thank you again for\l"
	.string "what you did.$"

NightSafari_RainforestTrail_EventScript_GapRangerF_Text_0:
# 102 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "We're checking every trail for more\n"
	.string "smuggling routes. Team Torrent won't\l"
	.string "use this park again.$"

NightSafari_RainforestTrail_EventScript_Sign_Text_0:
# 106 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "Rainforest Trail\n"
	.string "Litwick glow among the roots after\l"
	.string "dark.$"

NightSafari_RainforestTrail_Text_LookoutIntro::
# 85 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "There's nothing between these trees\n"
	.string "but more trees, kid. Keep walking.\p"
	.string "Still here? Then Team Torrent will make\n"
	.string "you leave!$"

NightSafari_RainforestTrail_Text_LookoutDefeat::
# 89 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "No way! We were supposed to keep people\n"
	.string "out!$"

NightSafari_RainforestTrail_Text_LookoutNotEnough::
# 93 "data/maps/NightSafari_RainforestTrail/scripts.pory"
	.string "Just one Pokémon? Turn around and\n"
	.string "pretend you never saw us.$"
