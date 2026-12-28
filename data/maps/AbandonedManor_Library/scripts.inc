AbandonedManor_Library_MapScripts::
# 2 "data/maps/AbandonedManor_Library/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AbandonedManor_Library_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

AbandonedManor_Library_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/AbandonedManor_Library/scripts.pory"
	goto_if_set FLAG_MANOR_READ_DIARY, AbandonedManor_Library_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

AbandonedManor_Library_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 4 "data/maps/AbandonedManor_Library/scripts.pory"
	call AbandonedManor_Library_Watch
	return


AbandonedManor_Library_EventScript_Shelves::
# 10 "data/maps/AbandonedManor_Library/scripts.pory"
	msgbox AbandonedManor_Library_EventScript_Shelves_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Library_EventScript_Stack::
# 14 "data/maps/AbandonedManor_Library/scripts.pory"
	lockall
# 15 "data/maps/AbandonedManor_Library/scripts.pory"
	goto_if_set FLAG_MANOR_READ_DIARY, AbandonedManor_Library_EventScript_Stack_2
# 18 "data/maps/AbandonedManor_Library/scripts.pory"
	msgbox AbandonedManor_Library_EventScript_Stack_Text_1, MSGBOX_DEFAULT
AbandonedManor_Library_EventScript_Stack_1:
# 20 "data/maps/AbandonedManor_Library/scripts.pory"
	releaseall
	return

AbandonedManor_Library_EventScript_Stack_2:
# 16 "data/maps/AbandonedManor_Library/scripts.pory"
	msgbox AbandonedManor_Library_EventScript_Stack_Text_0, MSGBOX_DEFAULT
	goto AbandonedManor_Library_EventScript_Stack_1


AbandonedManor_Library_EventScript_Diary::
# 24 "data/maps/AbandonedManor_Library/scripts.pory"
	lockall
# 25 "data/maps/AbandonedManor_Library/scripts.pory"
	msgbox AbandonedManor_Library_EventScript_Diary_Text_0, MSGBOX_DEFAULT
# 26 "data/maps/AbandonedManor_Library/scripts.pory"
	goto_if_unset FLAG_MANOR_READ_DIARY, AbandonedManor_Library_EventScript_Diary_2
AbandonedManor_Library_EventScript_Diary_1:
# 32 "data/maps/AbandonedManor_Library/scripts.pory"
	releaseall
	return

AbandonedManor_Library_EventScript_Diary_2:
# 27 "data/maps/AbandonedManor_Library/scripts.pory"
	setflag FLAG_MANOR_READ_DIARY
# 28 "data/maps/AbandonedManor_Library/scripts.pory"
	call AbandonedManor_Library_Watch
# 29 "data/maps/AbandonedManor_Library/scripts.pory"
	special DrawWholeMapView
# 30 "data/maps/AbandonedManor_Library/scripts.pory"
	playse SE_CLICK
	goto AbandonedManor_Library_EventScript_Diary_1


AbandonedManor_Library_Watch::
# 36 "data/maps/AbandonedManor_Library/scripts.pory"
	setmetatile 5, 5, METATILE_AbandonedManor_Library_BookcaseWatching_0, FALSE
# 37 "data/maps/AbandonedManor_Library/scripts.pory"
	setmetatile 5, 6, METATILE_AbandonedManor_Library_BookcaseWatching, TRUE
# 38 "data/maps/AbandonedManor_Library/scripts.pory"
	setmetatile 9, 5, METATILE_AbandonedManor_Library_BookcaseWatching_0, FALSE
# 39 "data/maps/AbandonedManor_Library/scripts.pory"
	setmetatile 9, 6, METATILE_AbandonedManor_Library_BookcaseWatching, TRUE
	return


AbandonedManor_Library_EventScript_Shelves_Text_0:
# 10 "data/maps/AbandonedManor_Library/scripts.pory"
	.string "Every book has been shelved with its\n"
	.string "spine to the wall.$"

AbandonedManor_Library_EventScript_Stack_Text_0:
# 16 "data/maps/AbandonedManor_Library/scripts.pory"
	.string "There's a gap between the books. You\n"
	.string "have the feeling you've interrupted\l"
	.string "something.$"

AbandonedManor_Library_EventScript_Stack_Text_1:
# 18 "data/maps/AbandonedManor_Library/scripts.pory"
	.string "Household accounts. The same week,\n"
	.string "written out again and again.$"

AbandonedManor_Library_EventScript_Diary_Text_0:
# 25 "data/maps/AbandonedManor_Library/scripts.pory"
	.string "A diary, left open.\p"
	.string "“I count us every night before I put\n"
	.string "the lamps out. There ought to be\l"
	.string "three.”\p"
	.string "“Last night there were four. I haven't\n"
	.string "said anything. I don't want to know\l"
	.string "which of us noticed.”$"
