ChallengerGate_MapScripts::
# 2 "data/maps/ChallengerGate/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChallengerGate_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

ChallengerGate_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/ChallengerGate/scripts.pory"
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	return


ChallengerGate_EventScript_TownSign::
# 8 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


ChallengerGate_EventScript_Npc1::
# 12 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


ChallengerGate_EventScript_Npc2::
# 16 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


ChallengerGate_EventScript_Npc3::
# 20 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_Npc3_Text_0, MSGBOX_NPC
	return


ChallengerGate_EventScript_Npc4::
# 24 "data/maps/ChallengerGate/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq ChallengerGate_EventScript_Npc4_1
# 26 "data/maps/ChallengerGate/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq ChallengerGate_EventScript_Npc4_2
# 28 "data/maps/ChallengerGate/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge ChallengerGate_EventScript_Npc4_3
# 31 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_Npc4_Text_3, MSGBOX_NPC
	return

ChallengerGate_EventScript_Npc4_1:
# 25 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_Npc4_Text_0, MSGBOX_NPC
	return

ChallengerGate_EventScript_Npc4_2:
# 27 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_Npc4_Text_1, MSGBOX_NPC
	return

ChallengerGate_EventScript_Npc4_3:
# 29 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_Npc4_Text_2, MSGBOX_NPC
	return


ChallengerGate_EventScript_BadgeGuard::
# 37 "data/maps/ChallengerGate/scripts.pory"
	lock
# 38 "data/maps/ChallengerGate/scripts.pory"
	faceplayer
# 39 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, ChallengerGate_EventScript_BadgeGuard_5
ChallengerGate_EventScript_BadgeGuard_3:
# 42 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_BadgeGuard_Text_1
ChallengerGate_EventScript_BadgeGuard_1:
# 44 "data/maps/ChallengerGate/scripts.pory"
	release
	return

ChallengerGate_EventScript_BadgeGuard_2:
# 40 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_BadgeGuard_Text_0
	goto ChallengerGate_EventScript_BadgeGuard_1

ChallengerGate_EventScript_BadgeGuard_4:
# 39 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, ChallengerGate_EventScript_BadgeGuard_9
	goto ChallengerGate_EventScript_BadgeGuard_3

ChallengerGate_EventScript_BadgeGuard_5:
# 39 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, ChallengerGate_EventScript_BadgeGuard_4
	goto ChallengerGate_EventScript_BadgeGuard_3

ChallengerGate_EventScript_BadgeGuard_8:
# 39 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, ChallengerGate_EventScript_BadgeGuard_13
	goto ChallengerGate_EventScript_BadgeGuard_3

ChallengerGate_EventScript_BadgeGuard_9:
# 39 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, ChallengerGate_EventScript_BadgeGuard_8
	goto ChallengerGate_EventScript_BadgeGuard_3

ChallengerGate_EventScript_BadgeGuard_12:
# 39 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChallengerGate_EventScript_BadgeGuard_16
	goto ChallengerGate_EventScript_BadgeGuard_3

ChallengerGate_EventScript_BadgeGuard_13:
# 39 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, ChallengerGate_EventScript_BadgeGuard_12
	goto ChallengerGate_EventScript_BadgeGuard_3

ChallengerGate_EventScript_BadgeGuard_16:
# 39 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChallengerGate_EventScript_BadgeGuard_2
	goto ChallengerGate_EventScript_BadgeGuard_3


ChallengerGate_EventScript_BadgeCheck::
# 48 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, ChallengerGate_EventScript_BadgeCheck_4
ChallengerGate_EventScript_BadgeCheck_1:
# 52 "data/maps/ChallengerGate/scripts.pory"
	lockall
# 53 "data/maps/ChallengerGate/scripts.pory"
	applymovement LOCALID_TRAIL_GUARD, Common_Movement_FaceLeft
# 54 "data/maps/ChallengerGate/scripts.pory"
	waitmovement 0
# 55 "data/maps/ChallengerGate/scripts.pory"
	msgbox ChallengerGate_EventScript_BadgeCheck_Text_0
# 56 "data/maps/ChallengerGate/scripts.pory"
	closemessage
# 57 "data/maps/ChallengerGate/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, ChallengerGate_Movement_StepBack
# 58 "data/maps/ChallengerGate/scripts.pory"
	waitmovement 0
# 59 "data/maps/ChallengerGate/scripts.pory"
	releaseall
	return

ChallengerGate_EventScript_BadgeCheck_2:
# 49 "data/maps/ChallengerGate/scripts.pory"
	setvar VAR_TEMP_1, 1
	end

ChallengerGate_EventScript_BadgeCheck_3:
# 48 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, ChallengerGate_EventScript_BadgeCheck_8
	goto ChallengerGate_EventScript_BadgeCheck_1

ChallengerGate_EventScript_BadgeCheck_4:
# 48 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, ChallengerGate_EventScript_BadgeCheck_3
	goto ChallengerGate_EventScript_BadgeCheck_1

ChallengerGate_EventScript_BadgeCheck_7:
# 48 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, ChallengerGate_EventScript_BadgeCheck_12
	goto ChallengerGate_EventScript_BadgeCheck_1

ChallengerGate_EventScript_BadgeCheck_8:
# 48 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, ChallengerGate_EventScript_BadgeCheck_7
	goto ChallengerGate_EventScript_BadgeCheck_1

ChallengerGate_EventScript_BadgeCheck_11:
# 48 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChallengerGate_EventScript_BadgeCheck_15
	goto ChallengerGate_EventScript_BadgeCheck_1

ChallengerGate_EventScript_BadgeCheck_12:
# 48 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, ChallengerGate_EventScript_BadgeCheck_11
	goto ChallengerGate_EventScript_BadgeCheck_1

ChallengerGate_EventScript_BadgeCheck_15:
# 48 "data/maps/ChallengerGate/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, ChallengerGate_EventScript_BadgeCheck_2
	goto ChallengerGate_EventScript_BadgeCheck_1


# 62 "data/maps/ChallengerGate/scripts.pory"
ChallengerGate_Movement_StepBack:
# 63 "data/maps/ChallengerGate/scripts.pory"
	walk_down
	step_end

ChallengerGate_EventScript_TownSign_Text_0:
# 8 "data/maps/ChallengerGate/scripts.pory"
	.string "Challenger Gate\n"
	.string "“The last stop before the Pokémon\l"
	.string "League.”$"

ChallengerGate_EventScript_Npc1_Text_0:
# 12 "data/maps/ChallengerGate/scripts.pory"
	.string "Only Trainers with every Badge in Tosa\n"
	.string "are allowed onto Challenger's Trail.$"

ChallengerGate_EventScript_Npc2_Text_0:
# 16 "data/maps/ChallengerGate/scripts.pory"
	.string "The Trail climbs right up the mountain\n"
	.string "to the Pokémon League. Plenty turn\l"
	.string "back.$"

ChallengerGate_EventScript_Npc3_Text_0:
# 20 "data/maps/ChallengerGate/scripts.pory"
	.string "Every Badge in Tosa, and I still got lost\n"
	.string "in that cave. Bring Repels.$"

ChallengerGate_EventScript_Npc4_Text_0:
# 25 "data/maps/ChallengerGate/scripts.pory"
	.string "The cups are full again, so I've no\n"
	.string "excuse not to walk the Trail.$"

ChallengerGate_EventScript_Npc4_Text_1:
# 27 "data/maps/ChallengerGate/scripts.pory"
	.string "The café gives you a whole cup of kopi\n"
	.string "if you're off to the rally.$"

ChallengerGate_EventScript_Npc4_Text_2:
# 29 "data/maps/ChallengerGate/scripts.pory"
	.string "The café's only doing kopi-o, and you\n"
	.string "only get half a cup.$"

ChallengerGate_EventScript_Npc4_Text_3:
# 31 "data/maps/ChallengerGate/scripts.pory"
	.string "One day I'll walk the Trail. Today I'm\n"
	.string "just here for the café.$"

ChallengerGate_EventScript_BadgeGuard_Text_0:
# 40 "data/maps/ChallengerGate/scripts.pory"
	.string "All eight of Tosa's Badges. Go on\n"
	.string "through, and good luck on the Trail.$"

ChallengerGate_EventScript_BadgeGuard_Text_1:
# 42 "data/maps/ChallengerGate/scripts.pory"
	.string "Only Trainers with all eight of Tosa's\n"
	.string "Badges may walk Challenger's Trail.$"

ChallengerGate_EventScript_BadgeCheck_Text_0:
# 55 "data/maps/ChallengerGate/scripts.pory"
	.string "Hold on! Only Trainers with all eight of\n"
	.string "Tosa's Badges may walk Challenger's\l"
	.string "Trail.$"
