# 1 "data/maps/TanglynTown/scripts.pory"

# 2 "data/maps/TanglynTown/scripts.pory"
TanglynTown_MapScripts::
# 3 "data/maps/TanglynTown/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TanglynTown_OnTransition
# 4 "data/maps/TanglynTown/scripts.pory"
	.byte 0
# 5 "data/maps/TanglynTown/scripts.pory"

# 6 "data/maps/TanglynTown/scripts.pory"
TanglynTown_OnTransition:
# 7 "data/maps/TanglynTown/scripts.pory"
	setflag FLAG_VISITED_TANGLYN_TOWN
# 8 "data/maps/TanglynTown/scripts.pory"
	call TanglynTown_EventScript_CountGiants
# 9 "data/maps/TanglynTown/scripts.pory"
	end
# 10 "data/maps/TanglynTown/scripts.pory"

# 11 "data/maps/TanglynTown/scripts.pory"
TanglynTown_EventScript_Sign0::
# 12 "data/maps/TanglynTown/scripts.pory"
	msgbox TanglynTown_Text_Sign0, MSGBOX_SIGN
# 13 "data/maps/TanglynTown/scripts.pory"
	end
# 14 "data/maps/TanglynTown/scripts.pory"

# 15 "data/maps/TanglynTown/scripts.pory"
TanglynTown_EventScript_Sign1::
# 16 "data/maps/TanglynTown/scripts.pory"
	msgbox TanglynTown_Text_Sign1, MSGBOX_SIGN
# 17 "data/maps/TanglynTown/scripts.pory"
	end
# 18 "data/maps/TanglynTown/scripts.pory"

# 19 "data/maps/TanglynTown/scripts.pory"
TanglynTown_Text_Sign0:
# 20 "data/maps/TanglynTown/scripts.pory"
	.string "TANGLYN TOWN\n"
# 21 "data/maps/TanglynTown/scripts.pory"
	.string "A quiet coastal town filled\l"
# 22 "data/maps/TanglynTown/scripts.pory"
	.string "with ancient murals.$"
# 23 "data/maps/TanglynTown/scripts.pory"

# 24 "data/maps/TanglynTown/scripts.pory"
TanglynTown_Text_Sign1:
# 25 "data/maps/TanglynTown/scripts.pory"
	.string "TANGLYN MURAL HALL\n"
# 26 "data/maps/TanglynTown/scripts.pory"
	.string "Home of TIKSI's ancient murals.$"

TanglynTown_EventScript_TiksiNpc1::
# 33 "data/maps/TanglynTown/scripts.pory"
	msgbox TanglynTown_EventScript_TiksiNpc1_Text_0, MSGBOX_NPC
	return


TanglynTown_EventScript_TiksiNpc2::
# 37 "data/maps/TanglynTown/scripts.pory"
	msgbox TanglynTown_EventScript_TiksiNpc2_Text_0, MSGBOX_NPC
	return


TanglynTown_EventScript_TiksiNpc3::
# 41 "data/maps/TanglynTown/scripts.pory"
	msgbox TanglynTown_EventScript_TiksiNpc3_Text_0, MSGBOX_NPC
	return


TanglynTown_EventScript_CountGiants::
# 48 "data/maps/TanglynTown/scripts.pory"
	setvar VAR_TEMP_2, 0
# 49 "data/maps/TanglynTown/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGIELEKI, TanglynTown_EventScript_CountGiants_2
TanglynTown_EventScript_CountGiants_1:
# 52 "data/maps/TanglynTown/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGISTEEL, TanglynTown_EventScript_CountGiants_5
TanglynTown_EventScript_CountGiants_4:
# 55 "data/maps/TanglynTown/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGIROCK, TanglynTown_EventScript_CountGiants_8
TanglynTown_EventScript_CountGiants_7:
# 58 "data/maps/TanglynTown/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGICE, TanglynTown_EventScript_CountGiants_11
TanglynTown_EventScript_CountGiants_10:
# 61 "data/maps/TanglynTown/scripts.pory"
	goto_if_set FLAG_DEFEATED_REGIDRAGO, TanglynTown_EventScript_CountGiants_14
TanglynTown_EventScript_CountGiants_13:
# 64 "data/maps/TanglynTown/scripts.pory"
	compare VAR_TEMP_2, 2
	goto_if_ge TanglynTown_EventScript_CountGiants_17
TanglynTown_EventScript_CountGiants_16:
	return

TanglynTown_EventScript_CountGiants_2:
# 50 "data/maps/TanglynTown/scripts.pory"
	addvar VAR_TEMP_2, 1
	goto TanglynTown_EventScript_CountGiants_1

TanglynTown_EventScript_CountGiants_5:
# 53 "data/maps/TanglynTown/scripts.pory"
	addvar VAR_TEMP_2, 1
	goto TanglynTown_EventScript_CountGiants_4

TanglynTown_EventScript_CountGiants_8:
# 56 "data/maps/TanglynTown/scripts.pory"
	addvar VAR_TEMP_2, 1
	goto TanglynTown_EventScript_CountGiants_7

TanglynTown_EventScript_CountGiants_11:
# 59 "data/maps/TanglynTown/scripts.pory"
	addvar VAR_TEMP_2, 1
	goto TanglynTown_EventScript_CountGiants_10

TanglynTown_EventScript_CountGiants_14:
# 62 "data/maps/TanglynTown/scripts.pory"
	addvar VAR_TEMP_2, 1
	goto TanglynTown_EventScript_CountGiants_13

TanglynTown_EventScript_CountGiants_17:
# 65 "data/maps/TanglynTown/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto TanglynTown_EventScript_CountGiants_16


TanglynTown_EventScript_HallKeeper::
# 71 "data/maps/TanglynTown/scripts.pory"
	lock
# 72 "data/maps/TanglynTown/scripts.pory"
	faceplayer
# 73 "data/maps/TanglynTown/scripts.pory"
	compare VAR_TEMP_1, 1
	goto_if_eq TanglynTown_EventScript_HallKeeper_2
# 76 "data/maps/TanglynTown/scripts.pory"
	msgbox TanglynTown_EventScript_HallKeeper_Text_1
TanglynTown_EventScript_HallKeeper_1:
# 78 "data/maps/TanglynTown/scripts.pory"
	release
	return

TanglynTown_EventScript_HallKeeper_2:
# 74 "data/maps/TanglynTown/scripts.pory"
	msgbox TanglynTown_EventScript_HallKeeper_Text_0
	goto TanglynTown_EventScript_HallKeeper_1


TanglynTown_EventScript_HallShut::
# 82 "data/maps/TanglynTown/scripts.pory"
	lockall
# 83 "data/maps/TanglynTown/scripts.pory"
	applymovement LOCALID_TANGLYN_HALL_KEEPER, TanglynTown_EventScript_HallShut_Movement_0
# 84 "data/maps/TanglynTown/scripts.pory"
	waitmovement 0
# 85 "data/maps/TanglynTown/scripts.pory"
	msgbox TanglynTown_EventScript_HallShut_Text_0
# 86 "data/maps/TanglynTown/scripts.pory"
	closemessage
# 87 "data/maps/TanglynTown/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, TanglynTown_EventScript_HallShut_Movement_1
# 88 "data/maps/TanglynTown/scripts.pory"
	waitmovement 0
# 89 "data/maps/TanglynTown/scripts.pory"
	releaseall
	return


# 83 "data/maps/TanglynTown/scripts.pory"
TanglynTown_EventScript_HallShut_Movement_0:
# 83 "data/maps/TanglynTown/scripts.pory"
	face_right
	step_end

# 87 "data/maps/TanglynTown/scripts.pory"
TanglynTown_EventScript_HallShut_Movement_1:
# 87 "data/maps/TanglynTown/scripts.pory"
	walk_down
	step_end

TanglynTown_EventScript_TiksiNpc1_Text_0:
# 33 "data/maps/TanglynTown/scripts.pory"
	.string "The murals in the hall show giants\n"
	.string "sealed away by Tiksi's ancestors. Five\l"
	.string "of them, Outsider! Not three.$"

TanglynTown_EventScript_TiksiNpc2_Text_0:
# 37 "data/maps/TanglynTown/scripts.pory"
	.string "The murals are older than any record.\n"
	.string "Some say people from Sevii painted\l"
	.string "them. Outsiders, like you!$"

TanglynTown_EventScript_TiksiNpc3_Text_0:
# 41 "data/maps/TanglynTown/scripts.pory"
	.string "Frigo Cave's off the north shore,\n"
	.string "Outsider. Locals say it's colder inside\l"
	.string "than it has any right to be.$"

TanglynTown_EventScript_HallKeeper_Text_0:
# 74 "data/maps/TanglynTown/scripts.pory"
	.string "Two of them! You've stood in front of\n"
	.string "two of them, and here you are. Go in,\l"
	.string "Outsider. Go in. Wipe your feet.$"

TanglynTown_EventScript_HallKeeper_Text_1:
# 76 "data/maps/TanglynTown/scripts.pory"
	.string "The hall's shut to people who only want\n"
	.string "to look at pictures, Outsider. Those are\l"
	.string "our giants in there.\p"
	.string "Meet two of them yourself. Then you can\n"
	.string "come and see if we got the likeness\l"
	.string "right.$"

TanglynTown_EventScript_HallShut_Text_0:
# 85 "data/maps/TanglynTown/scripts.pory"
	.string "Not yet, Outsider. Come back when\n"
	.string "you've met two of the giants.$"
