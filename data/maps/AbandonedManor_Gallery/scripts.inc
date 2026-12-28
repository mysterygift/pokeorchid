AbandonedManor_Gallery_MapScripts::
# 2 "data/maps/AbandonedManor_Gallery/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 7 "data/maps/AbandonedManor_Gallery/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_LOAD
# 12 "data/maps/AbandonedManor_Gallery/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/AbandonedManor_Gallery/scripts.pory"
	goto_if_unset FLAG_HIDE_MANOR_GALLERY_WOMAN, AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_LOAD:
# 8 "data/maps/AbandonedManor_Gallery/scripts.pory"
	goto_if_set FLAG_HIDE_MANOR_DINERS, AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 9 "data/maps/AbandonedManor_Gallery/scripts.pory"
	call AbandonedManor_Gallery_Watch
	return

AbandonedManor_Gallery_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 13 "data/maps/AbandonedManor_Gallery/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, AbandonedManor_Gallery_EventScript_Woman
	.2byte 0


AbandonedManor_Gallery_EventScript_Woman::
# 19 "data/maps/AbandonedManor_Gallery/scripts.pory"
	lockall
# 20 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setvar VAR_TEMP_1, 0
# 21 "data/maps/AbandonedManor_Gallery/scripts.pory"
	delay 50
# 22 "data/maps/AbandonedManor_Gallery/scripts.pory"
	applymovement LOCALID_MANOR_GALLERY_WOMAN, AbandonedManor_Gallery_Movement_Glide
# 23 "data/maps/AbandonedManor_Gallery/scripts.pory"
	waitmovement 0
# 24 "data/maps/AbandonedManor_Gallery/scripts.pory"
	removeobject LOCALID_MANOR_GALLERY_WOMAN
# 25 "data/maps/AbandonedManor_Gallery/scripts.pory"
	delay 30
# 26 "data/maps/AbandonedManor_Gallery/scripts.pory"
	playse SE_DOOR
# 27 "data/maps/AbandonedManor_Gallery/scripts.pory"
	waitse
# 28 "data/maps/AbandonedManor_Gallery/scripts.pory"
	delay 20
# 29 "data/maps/AbandonedManor_Gallery/scripts.pory"
	releaseall
	return


# 32 "data/maps/AbandonedManor_Gallery/scripts.pory"
AbandonedManor_Gallery_Movement_Glide:
# 33 "data/maps/AbandonedManor_Gallery/scripts.pory"
	lock_anim
# 34 "data/maps/AbandonedManor_Gallery/scripts.pory"
	walk_slow_right
# 34 "data/maps/AbandonedManor_Gallery/scripts.pory"
	walk_slow_right
# 34 "data/maps/AbandonedManor_Gallery/scripts.pory"
	walk_slow_right
# 34 "data/maps/AbandonedManor_Gallery/scripts.pory"
	walk_slow_right
# 34 "data/maps/AbandonedManor_Gallery/scripts.pory"
	walk_slow_right
# 34 "data/maps/AbandonedManor_Gallery/scripts.pory"
	walk_slow_right
# 34 "data/maps/AbandonedManor_Gallery/scripts.pory"
	walk_slow_right
# 35 "data/maps/AbandonedManor_Gallery/scripts.pory"
	set_invisible
# 36 "data/maps/AbandonedManor_Gallery/scripts.pory"
	unlock_anim
	step_end

AbandonedManor_Gallery_EventScript_Portraits::
# 40 "data/maps/AbandonedManor_Gallery/scripts.pory"
	lockall
# 41 "data/maps/AbandonedManor_Gallery/scripts.pory"
	goto_if_set FLAG_HIDE_MANOR_DINERS, AbandonedManor_Gallery_EventScript_Portraits_2
# 44 "data/maps/AbandonedManor_Gallery/scripts.pory"
	msgbox AbandonedManor_Gallery_EventScript_Portraits_Text_1, MSGBOX_DEFAULT
AbandonedManor_Gallery_EventScript_Portraits_1:
# 46 "data/maps/AbandonedManor_Gallery/scripts.pory"
	releaseall
	return

AbandonedManor_Gallery_EventScript_Portraits_2:
# 42 "data/maps/AbandonedManor_Gallery/scripts.pory"
	msgbox AbandonedManor_Gallery_EventScript_Portraits_Text_0, MSGBOX_DEFAULT
	goto AbandonedManor_Gallery_EventScript_Portraits_1


AbandonedManor_Gallery_Watch::
# 50 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setmetatile 4, 0, METATILE_AbandonedManor_Gallery_PortraitWatching_0, TRUE
# 51 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setmetatile 4, 1, METATILE_AbandonedManor_Gallery_PortraitWatching, TRUE
# 52 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setmetatile 8, 0, METATILE_AbandonedManor_Gallery_PortraitWatching_0, TRUE
# 53 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setmetatile 8, 1, METATILE_AbandonedManor_Gallery_PortraitWatching, TRUE
# 54 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setmetatile 12, 0, METATILE_AbandonedManor_Gallery_PortraitWatching_0, TRUE
# 55 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setmetatile 12, 1, METATILE_AbandonedManor_Gallery_PortraitWatching, TRUE
# 56 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setmetatile 16, 0, METATILE_AbandonedManor_Gallery_PortraitWatching_0, TRUE
# 57 "data/maps/AbandonedManor_Gallery/scripts.pory"
	setmetatile 16, 1, METATILE_AbandonedManor_Gallery_PortraitWatching, TRUE
	return


AbandonedManor_Gallery_EventScript_Portraits_Text_0:
# 42 "data/maps/AbandonedManor_Gallery/scripts.pory"
	.string "You're sure the eyes were painted shut.$"

AbandonedManor_Gallery_EventScript_Portraits_Text_1:
# 44 "data/maps/AbandonedManor_Gallery/scripts.pory"
	.string "A portrait. The eyes have been painted\n"
	.string "shut.$"
