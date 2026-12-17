MtDrake_B1F_MapScripts::
# 4 "data/maps/MtDrake_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/MtDrake_B1F/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 5 "data/maps/MtDrake_B1F/scripts.pory"
	goto_if_set FLAG_CAUGHT_HEATRAN, MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/MtDrake_B1F/scripts.pory"
	setflag FLAG_TEMP_11
	return


MtDrake_B1F_EventScript_Heatran::
# 12 "data/maps/MtDrake_B1F/scripts.pory"
	lock
# 13 "data/maps/MtDrake_B1F/scripts.pory"
	faceplayer
# 14 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_EventScript_Heatran_Text_0
# 15 "data/maps/MtDrake_B1F/scripts.pory"
	closemessage
# 16 "data/maps/MtDrake_B1F/scripts.pory"
	playmoncry SPECIES_HEATRAN, CRY_MODE_ENCOUNTER
# 17 "data/maps/MtDrake_B1F/scripts.pory"
	delay 40
# 18 "data/maps/MtDrake_B1F/scripts.pory"
	waitmoncry
# 19 "data/maps/MtDrake_B1F/scripts.pory"
	setwildbattle SPECIES_HEATRAN, 72
# 20 "data/maps/MtDrake_B1F/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 21 "data/maps/MtDrake_B1F/scripts.pory"
	waitstate
# 22 "data/maps/MtDrake_B1F/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 23 "data/maps/MtDrake_B1F/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq MtDrake_B1F_EventScript_Heatran_2
MtDrake_B1F_EventScript_Heatran_1:
# 26 "data/maps/MtDrake_B1F/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 27 "data/maps/MtDrake_B1F/scripts.pory"
	removeobject LOCALID_MT_DRAKE_HEATRAN
# 28 "data/maps/MtDrake_B1F/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 29 "data/maps/MtDrake_B1F/scripts.pory"
	goto_if_unset FLAG_CAUGHT_HEATRAN, MtDrake_B1F_EventScript_Heatran_5
MtDrake_B1F_EventScript_Heatran_4:
# 32 "data/maps/MtDrake_B1F/scripts.pory"
	release
	return

MtDrake_B1F_EventScript_Heatran_2:
# 24 "data/maps/MtDrake_B1F/scripts.pory"
	setflag FLAG_CAUGHT_HEATRAN
	goto MtDrake_B1F_EventScript_Heatran_1

MtDrake_B1F_EventScript_Heatran_5:
# 30 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_EventScript_Heatran_Text_1
	goto MtDrake_B1F_EventScript_Heatran_4


MtDrake_B1F_EventScript_Embla::
# 36 "data/maps/MtDrake_B1F/scripts.pory"
	trainerbattle_single TRAINER_EMBLA, MtDrake_B1F_Text_EmblaIntro, MtDrake_B1F_Text_EmblaDefeat
# 37 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_Text_EmblaPost, MSGBOX_AUTOCLOSE
	return


MtDrake_B1F_EventScript_Hroar::
# 53 "data/maps/MtDrake_B1F/scripts.pory"
	trainerbattle_single TRAINER_HROAR, MtDrake_B1F_Text_HroarIntro, MtDrake_B1F_Text_HroarDefeat
# 54 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_Text_HroarPost, MSGBOX_AUTOCLOSE
	return


MtDrake_B1F_EventScript_Sigrun::
# 70 "data/maps/MtDrake_B1F/scripts.pory"
	trainerbattle_single TRAINER_SIGRUN, MtDrake_B1F_Text_SigrunIntro, MtDrake_B1F_Text_SigrunDefeat
# 71 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_Text_SigrunPost, MSGBOX_AUTOCLOSE
	return


MtDrake_B1F_EventScript_Heatran_Text_0:
# 14 "data/maps/MtDrake_B1F/scripts.pory"
	.string "It's standing on the hottest rock in\n"
	.string "the mountain, with its feet sunk into\l"
	.string "it.\p"
	.string "It lifts them out, one at a time.$"

MtDrake_B1F_EventScript_Heatran_Text_1:
# 30 "data/maps/MtDrake_B1F/scripts.pory"
	.string "It sank back into the rock. The floor is\n"
	.string "still glowing where it stood.$"

MtDrake_B1F_Text_EmblaIntro::
# 40 "data/maps/MtDrake_B1F/scripts.pory"
	.string "Careful, Outsider! Stand on one of\n"
	.string "those and you'll go up like a cork. I've\l"
	.string "been doing it all morning.$"

MtDrake_B1F_Text_EmblaDefeat::
# 44 "data/maps/MtDrake_B1F/scripts.pory"
	.string "And I come down again.$"

MtDrake_B1F_Text_EmblaPost::
# 48 "data/maps/MtDrake_B1F/scripts.pory"
	.string "They come in pairs, the vents. The one\n"
	.string "that throws you always has a friend to\l"
	.string "catch you. That's more than you can say\l"
	.string "for most people.$"

MtDrake_B1F_Text_HroarIntro::
# 57 "data/maps/MtDrake_B1F/scripts.pory"
	.string "I punch the wall. The wall is hot. My\n"
	.string "hands got used to it. Yours won't have!$"

MtDrake_B1F_Text_HroarDefeat::
# 61 "data/maps/MtDrake_B1F/scripts.pory"
	.string "Still hot. Still standing. Both of us!$"

MtDrake_B1F_Text_HroarPost::
# 65 "data/maps/MtDrake_B1F/scripts.pory"
	.string "There's something in the middle that\n"
	.string "the fire walks round, Outsider. I've\l"
	.string "seen its feet. I didn't stay for the\l"
	.string "rest.$"

MtDrake_B1F_Text_SigrunIntro::
# 74 "data/maps/MtDrake_B1F/scripts.pory"
	.string "I was born in the camp, and I never once\n"
	.string "saw this floor. The mountain kept it\l"
	.string "shut while that man was up there. What\l"
	.string "does it want with us now?$"

MtDrake_B1F_Text_SigrunDefeat::
# 78 "data/maps/MtDrake_B1F/scripts.pory"
	.string "It wants to see who's left.$"

MtDrake_B1F_Text_SigrunPost::
# 82 "data/maps/MtDrake_B1F/scripts.pory"
	.string "Seventy winters with cold feet,\n"
	.string "Outsider, and all this was underneath\l"
	.string "me.$"
