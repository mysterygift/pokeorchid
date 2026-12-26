MtDrake_B1F_MapScripts::
# 4 "data/maps/MtDrake_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/MtDrake_B1F/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 5 "data/maps/MtDrake_B1F/scripts.pory"
	goto_if_set FLAG_ITEM_MT_DRAKE_B1F_MAGMA_STONE, MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MtDrake_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/MtDrake_B1F/scripts.pory"
	setflag FLAG_TEMP_11
	return


MtDrake_B1F_EventScript_MagmaStone::
# 12 "data/maps/MtDrake_B1F/scripts.pory"
	lock
# 13 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_EventScript_MagmaStone_Text_0
# 14 "data/maps/MtDrake_B1F/scripts.pory"
	giveitem ITEM_MAGMA_STONE
# 15 "data/maps/MtDrake_B1F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq MtDrake_B1F_EventScript_MagmaStone_2
# 19 "data/maps/MtDrake_B1F/scripts.pory"
	setflag FLAG_ITEM_MT_DRAKE_B1F_MAGMA_STONE
# 20 "data/maps/MtDrake_B1F/scripts.pory"
	removeobject LOCALID_MT_DRAKE_MAGMA_STONE
# 21 "data/maps/MtDrake_B1F/scripts.pory"
	release
	return

MtDrake_B1F_EventScript_MagmaStone_2:
# 16 "data/maps/MtDrake_B1F/scripts.pory"
	release
	end


MtDrake_B1F_EventScript_Embla::
# 25 "data/maps/MtDrake_B1F/scripts.pory"
	trainerbattle_single TRAINER_EMBLA, MtDrake_B1F_Text_EmblaIntro, MtDrake_B1F_Text_EmblaDefeat
# 26 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_Text_EmblaPost, MSGBOX_AUTOCLOSE
	return


MtDrake_B1F_EventScript_Hroar::
# 42 "data/maps/MtDrake_B1F/scripts.pory"
	trainerbattle_single TRAINER_HROAR, MtDrake_B1F_Text_HroarIntro, MtDrake_B1F_Text_HroarDefeat
# 43 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_Text_HroarPost, MSGBOX_AUTOCLOSE
	return


MtDrake_B1F_EventScript_Sigrun::
# 59 "data/maps/MtDrake_B1F/scripts.pory"
	trainerbattle_single TRAINER_SIGRUN, MtDrake_B1F_Text_SigrunIntro, MtDrake_B1F_Text_SigrunDefeat
# 60 "data/maps/MtDrake_B1F/scripts.pory"
	msgbox MtDrake_B1F_Text_SigrunPost, MSGBOX_AUTOCLOSE
	return


MtDrake_B1F_EventScript_MagmaStone_Text_0:
# 13 "data/maps/MtDrake_B1F/scripts.pory"
	.string "A round stone is sunk into the hottest\n"
	.string "rock in the mountain. Something heavy\l"
	.string "stood on it for a long time.$"

MtDrake_B1F_Text_EmblaIntro::
# 29 "data/maps/MtDrake_B1F/scripts.pory"
	.string "Careful, Outsider! Stand on one of\n"
	.string "those and you'll go up like a cork. I've\l"
	.string "been doing it all morning.$"

MtDrake_B1F_Text_EmblaDefeat::
# 33 "data/maps/MtDrake_B1F/scripts.pory"
	.string "And I come down again.$"

MtDrake_B1F_Text_EmblaPost::
# 37 "data/maps/MtDrake_B1F/scripts.pory"
	.string "They come in pairs, the vents. The one\n"
	.string "that throws you always has a friend to\l"
	.string "catch you. That's more than you can say\l"
	.string "for most people.$"

MtDrake_B1F_Text_HroarIntro::
# 46 "data/maps/MtDrake_B1F/scripts.pory"
	.string "I punch the wall. The wall is hot. My\n"
	.string "hands got used to it. Yours won't have!$"

MtDrake_B1F_Text_HroarDefeat::
# 50 "data/maps/MtDrake_B1F/scripts.pory"
	.string "Still hot. Still standing. Both of us!$"

MtDrake_B1F_Text_HroarPost::
# 54 "data/maps/MtDrake_B1F/scripts.pory"
	.string "There's something in the middle that\n"
	.string "the fire walks round, Outsider. I've\l"
	.string "seen its feet. I didn't stay for the\l"
	.string "rest.$"

MtDrake_B1F_Text_SigrunIntro::
# 63 "data/maps/MtDrake_B1F/scripts.pory"
	.string "I was born in the camp, and I never once\n"
	.string "saw this floor. The mountain kept it\l"
	.string "shut while that man was up there. What\l"
	.string "does it want with us now?$"

MtDrake_B1F_Text_SigrunDefeat::
# 67 "data/maps/MtDrake_B1F/scripts.pory"
	.string "It wants to see who's left.$"

MtDrake_B1F_Text_SigrunPost::
# 71 "data/maps/MtDrake_B1F/scripts.pory"
	.string "Seventy winters with cold feet,\n"
	.string "Outsider, and all this was underneath\l"
	.string "me.$"
