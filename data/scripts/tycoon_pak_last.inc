PakLast_EventScript_PartOneIsFinished:
# 9 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_RESULT, FALSE
# 10 "data/scripts/tycoon_pak_last.pory"
	compare VAR_PAK_STORY, PAK_STORY_HOLON
	goto_if_eq PakLast_EventScript_PartOneIsFinished_2
PakLast_EventScript_PartOneIsFinished_1:
	return

PakLast_EventScript_PartOneIsFinished_2:
# 11 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_RESULT, TRUE
	goto PakLast_EventScript_PartOneIsFinished_1


PakLast_EventScript_ChoiIsFinished:
# 18 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_RESULT, FALSE
# 19 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_TYCOON_CHOI_FINISHED, PakLast_EventScript_ChoiIsFinished_2
PakLast_EventScript_ChoiIsFinished_1:
	return

PakLast_EventScript_ChoiIsFinished_2:
# 20 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_RESULT, TRUE
	goto PakLast_EventScript_ChoiIsFinished_1


PakLast_EventScript_CheckReady:
# 27 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_PAPERS, PakLast_EventScript_CheckReady_2
# 27 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_VILLA_KEYS, PakLast_EventScript_CheckReady_2
# 27 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_HOLON_FABA_DEFEATED, PakLast_EventScript_CheckReady_2
# 31 "data/scripts/tycoon_pak_last.pory"
	call PakLast_EventScript_PartOneIsFinished
# 32 "data/scripts/tycoon_pak_last.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PakLast_EventScript_CheckReady_9
PakLast_EventScript_CheckReady_8:
	return

PakLast_EventScript_CheckReady_2:
# 28 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_RESULT, FALSE
	return

PakLast_EventScript_CheckReady_9:
# 33 "data/scripts/tycoon_pak_last.pory"
	call PakLast_EventScript_ChoiIsFinished
	goto PakLast_EventScript_CheckReady_8


PakLast_EventScript_Stern::
# 43 "data/scripts/tycoon_pak_last.pory"
	call PakLast_EventScript_CheckReady
# 44 "data/scripts/tycoon_pak_last.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq PakLast_EventScript_Stern_2
PakLast_EventScript_Stern_1:
# 47 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 1, PakLast_EventScript_Stern_5
# 49 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_BILLS, PakLast_EventScript_Stern_6
# 51 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_PARK, PakLast_EventScript_Stern_7
# 53 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_PAPERS, PakLast_EventScript_Stern_8
PakLast_EventScript_Stern_4:
	return

PakLast_EventScript_Stern_2:
# 45 "data/scripts/tycoon_pak_last.pory"
	goto PakLast_EventScript_SternPapers
	goto PakLast_EventScript_Stern_1

PakLast_EventScript_Stern_5:
# 48 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Stern_Text_0
	goto PakLast_EventScript_Stern_4

PakLast_EventScript_Stern_6:
# 50 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Stern_Text_1
	goto PakLast_EventScript_Stern_4

PakLast_EventScript_Stern_7:
# 52 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Stern_Text_2
	goto PakLast_EventScript_Stern_4

PakLast_EventScript_Stern_8:
# 54 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Stern_Text_3
	goto PakLast_EventScript_Stern_4


PakLast_EventScript_SternPapers:
# 60 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_SternPapers_Text_0
# 61 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_SternPapers_Text_1
# 62 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_SternPapers_Text_2
# 63 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_SternPapers_Text_3
# 64 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_PAK_LAST_PAPERS
# 65 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_RESULT, TRUE
	return


PakLast_EventScript_ParkGuide::
# 72 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_PAPERS, PakLast_EventScript_ParkGuide_3
PakLast_EventScript_ParkGuide_1:
# 76 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_ParkGuide_Text_1, MSGBOX_NPC
	return

PakLast_EventScript_ParkGuide_2:
# 73 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_ParkGuide_Text_0, MSGBOX_NPC
	end

PakLast_EventScript_ParkGuide_3:
# 72 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_PARK, PakLast_EventScript_ParkGuide_2
	goto PakLast_EventScript_ParkGuide_1


PakLast_EventScript_ParkRichBoy::
# 80 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 1, PakLast_EventScript_ParkRichBoy_2
# 84 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_PAPERS, PakLast_EventScript_ParkRichBoy_6
PakLast_EventScript_ParkRichBoy_4:
# 88 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_ParkRichBoy_Text_2, MSGBOX_NPC
	return

PakLast_EventScript_ParkRichBoy_2:
# 81 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_ParkRichBoy_Text_0, MSGBOX_NPC
	end

PakLast_EventScript_ParkRichBoy_5:
# 85 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_ParkRichBoy_Text_1, MSGBOX_NPC
	end

PakLast_EventScript_ParkRichBoy_6:
# 84 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_PARK, PakLast_EventScript_ParkRichBoy_5
	goto PakLast_EventScript_ParkRichBoy_4


PakLast_EventScript_ParkExpert::
# 92 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_PAPERS, PakLast_EventScript_ParkExpert_3
PakLast_EventScript_ParkExpert_1:
# 96 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_ParkExpert_Text_1, MSGBOX_NPC
	return

PakLast_EventScript_ParkExpert_2:
# 93 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_ParkExpert_Text_0, MSGBOX_NPC
	end

PakLast_EventScript_ParkExpert_3:
# 92 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_PARK, PakLast_EventScript_ParkExpert_2
	goto PakLast_EventScript_ParkExpert_1


PakLast_EventScript_SpireGuide::
# 103 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_PAPERS, PakLast_EventScript_SpireGuide_2
# 103 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_PARK, PakLast_EventScript_SpireGuide_2
# 103 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_VILLA_KEYS, PakLast_EventScript_SpireGuide_2
# 106 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_SpireGuide_Text_0
# 107 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_SpireGuide_Text_1
# 108 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_SpireGuide_Text_2
# 109 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_SpireGuide_Text_3
# 110 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_PAK_LAST_PARK
# 111 "data/scripts/tycoon_pak_last.pory"
	release
	end

PakLast_EventScript_SpireGuide_2:
	return


PakLast_EventScript_InnBusinessman::
# 118 "data/scripts/tycoon_pak_last.pory"
	lock
# 119 "data/scripts/tycoon_pak_last.pory"
	faceplayer
# 120 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 1, PakLast_EventScript_InnBusinessman_2
# 122 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_BILLS, PakLast_EventScript_InnBusinessman_3
# 124 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_PAK_LAST_PARK, PakLast_EventScript_InnBusinessman_4
# 131 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_InnBusinessman_Text_5
PakLast_EventScript_InnBusinessman_1:
# 133 "data/scripts/tycoon_pak_last.pory"
	release
	end

PakLast_EventScript_InnBusinessman_2:
# 121 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_InnBusinessman_Text_0
	goto PakLast_EventScript_InnBusinessman_1

PakLast_EventScript_InnBusinessman_3:
# 123 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_InnBusinessman_Text_1
	goto PakLast_EventScript_InnBusinessman_1

PakLast_EventScript_InnBusinessman_4:
# 125 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_InnBusinessman_Text_2
# 126 "data/scripts/tycoon_pak_last.pory"
	playse SE_PIN
# 127 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_InnBusinessman_Text_3
# 128 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_InnBusinessman_Text_4
# 129 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_PAK_LAST_BILLS
	goto PakLast_EventScript_InnBusinessman_1


PakLast_EventScript_PlaceGuards::
# 141 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_VILLA_KEYS, PakLast_EventScript_PlaceGuards_2
# 141 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_BRIDGE
	goto_if 1, PakLast_EventScript_PlaceGuards_2
PakLast_EventScript_PlaceGuards_1:
# 144 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_VILLA_KEYS, PakLast_EventScript_PlaceGuards_7
# 144 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_STEPS
	goto_if 1, PakLast_EventScript_PlaceGuards_7
PakLast_EventScript_PlaceGuards_6:
# 147 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_VILLA_KEYS, PakLast_EventScript_PlaceGuards_12
# 147 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 0, PakLast_EventScript_PlaceGuards_12
PakLast_EventScript_PlaceGuards_11:
	return

PakLast_EventScript_PlaceGuards_2:
# 142 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_0, 1
	goto PakLast_EventScript_PlaceGuards_1

PakLast_EventScript_PlaceGuards_7:
# 145 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_2, 1
	goto PakLast_EventScript_PlaceGuards_6

PakLast_EventScript_PlaceGuards_12:
# 148 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_TEMP_RESORT_HIDE_GUARDS
	goto PakLast_EventScript_PlaceGuards_11


PakLast_EventScript_Bridge::
# 155 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_BRIDGE
	goto_if 1, PakLast_EventScript_Bridge_2
# 159 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_BILLS, PakLast_EventScript_Bridge_5
# 167 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Bridge_Text_1
# 168 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_no_intro TRAINER_PAK_GUARD_BRIDGE, PakLast_Text_BridgeDefeat
# 169 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_0, 1
# 170 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Bridge_Text_2
	return

PakLast_EventScript_Bridge_2:
# 156 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Bridge_Text_0
	return

PakLast_EventScript_Bridge_5:
# 160 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_Text_NoVisitors
# 161 "data/scripts/tycoon_pak_last.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq PakLast_EventScript_Bridge_8
PakLast_EventScript_Bridge_7:
	return

PakLast_EventScript_Bridge_8:
# 162 "data/scripts/tycoon_pak_last.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PakLast_Movement_WalkRight
# 163 "data/scripts/tycoon_pak_last.pory"
	waitmovement 0
	goto PakLast_EventScript_Bridge_7


PakLast_EventScript_Steps::
# 176 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_STEPS
	goto_if 1, PakLast_EventScript_Steps_2
# 180 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_BILLS, PakLast_EventScript_Steps_5
# 188 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Steps_Text_2
# 189 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_no_intro TRAINER_PAK_GUARD_STEPS, PakLast_Text_StepsDefeat
# 190 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_2, 1
# 191 "data/scripts/tycoon_pak_last.pory"
	callnative Villa_OpenDoors
# 192 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Steps_Text_3
	return

PakLast_EventScript_Steps_2:
# 177 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Steps_Text_0
	return

PakLast_EventScript_Steps_5:
# 181 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Steps_Text_1
# 182 "data/scripts/tycoon_pak_last.pory"
	compare VAR_0x8004, TRUE
	goto_if_eq PakLast_EventScript_Steps_8
PakLast_EventScript_Steps_7:
	return

PakLast_EventScript_Steps_8:
# 183 "data/scripts/tycoon_pak_last.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PakLast_Movement_WalkDown
# 184 "data/scripts/tycoon_pak_last.pory"
	waitmovement 0
	goto PakLast_EventScript_Steps_7


PakLast_EventScript_Garden::
# 198 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_single TRAINER_PAK_GUARD_GARDEN, PakLast_Text_GardenIntro, PakLast_Text_GardenDefeat
# 199 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Garden_Text_0, MSGBOX_AUTOCLOSE
	return


PakLast_EventScript_Pool::
# 204 "data/scripts/tycoon_pak_last.pory"
	lock
# 205 "data/scripts/tycoon_pak_last.pory"
	faceplayer
# 206 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_POOL
	goto_if 1, PakLast_EventScript_Pool_2
# 211 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pool_Text_1, MSGBOX_YESNO
# 212 "data/scripts/tycoon_pak_last.pory"
	compare VAR_RESULT, NO
	goto_if_eq PakLast_EventScript_Pool_5
# 217 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pool_Text_3
# 218 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_no_intro TRAINER_PAK_GUARD_POOL, PakLast_Text_PoolDefeat
# 219 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pool_Text_4
# 220 "data/scripts/tycoon_pak_last.pory"
	release
	end

PakLast_EventScript_Pool_2:
# 207 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pool_Text_0
# 208 "data/scripts/tycoon_pak_last.pory"
	release
	end

PakLast_EventScript_Pool_5:
# 213 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pool_Text_2
# 214 "data/scripts/tycoon_pak_last.pory"
	release
	end


# 231 "data/scripts/tycoon_pak_last.pory"
PakLast_Movement_WalkRight:
# 231 "data/scripts/tycoon_pak_last.pory"
	walk_right
	step_end

# 232 "data/scripts/tycoon_pak_last.pory"
PakLast_Movement_WalkDown:
# 232 "data/scripts/tycoon_pak_last.pory"
	walk_down
	step_end

# 233 "data/scripts/tycoon_pak_last.pory"
PakLast_Movement_FaceUp:
# 233 "data/scripts/tycoon_pak_last.pory"
	walk_in_place_faster_up
	step_end

# 234 "data/scripts/tycoon_pak_last.pory"
PakLast_Movement_FaceDown:
# 234 "data/scripts/tycoon_pak_last.pory"
	walk_in_place_faster_down
	step_end

# 235 "data/scripts/tycoon_pak_last.pory"
PakLast_Movement_FaceLeft:
# 235 "data/scripts/tycoon_pak_last.pory"
	walk_in_place_faster_left
	step_end

# 236 "data/scripts/tycoon_pak_last.pory"
PakLast_Movement_FaceRight:
# 236 "data/scripts/tycoon_pak_last.pory"
	walk_in_place_faster_right
	step_end

PakLast_EventScript_PlaceHall::
# 242 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_VILLA_KEYS, PakLast_EventScript_PlaceHall_2
PakLast_EventScript_PlaceHall_1:
	return

PakLast_EventScript_PlaceHall_2:
# 243 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_1, 1
	goto PakLast_EventScript_PlaceHall_1


PakLast_EventScript_HallTrigger::
# 249 "data/scripts/tycoon_pak_last.pory"
	lockall
# 250 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_HALL_1
	goto_if 0, PakLast_EventScript_HallTrigger_2
# 250 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_HALL_2
	goto_if 0, PakLast_EventScript_HallTrigger_2
PakLast_EventScript_HallTrigger_1:
# 256 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_LOUNGE
	goto_if 1, PakLast_EventScript_HallTrigger_8
PakLast_EventScript_HallTrigger_6:
# 263 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_LOUNGE
	goto_if 1, PakLast_EventScript_HallTrigger_12
# 263 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_BEDROOM
	goto_if 1, PakLast_EventScript_HallTrigger_12
# 266 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_HallTrigger_Text_2
PakLast_EventScript_HallTrigger_11:
# 268 "data/scripts/tycoon_pak_last.pory"
	closemessage
# 269 "data/scripts/tycoon_pak_last.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PakLast_Movement_WalkDown
# 270 "data/scripts/tycoon_pak_last.pory"
	waitmovement 0
# 271 "data/scripts/tycoon_pak_last.pory"
	releaseall
	end

PakLast_EventScript_HallTrigger_2:
# 251 "data/scripts/tycoon_pak_last.pory"
	applymovement LOCALID_VILLA_HALL_GUARD_1, PakLast_Movement_FaceRight
# 252 "data/scripts/tycoon_pak_last.pory"
	applymovement LOCALID_VILLA_HALL_GUARD_2, PakLast_Movement_FaceLeft
# 253 "data/scripts/tycoon_pak_last.pory"
	waitmovement 0
# 254 "data/scripts/tycoon_pak_last.pory"
	call PakLast_EventScript_HallBattle
	goto PakLast_EventScript_HallTrigger_1

PakLast_EventScript_HallTrigger_7:
# 257 "data/scripts/tycoon_pak_last.pory"
	playse SE_UNLOCK
# 258 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_HallTrigger_Text_0
# 259 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_1, 1
# 260 "data/scripts/tycoon_pak_last.pory"
	releaseall
	end

PakLast_EventScript_HallTrigger_8:
# 256 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_BEDROOM
	goto_if 1, PakLast_EventScript_HallTrigger_7
	goto PakLast_EventScript_HallTrigger_6

PakLast_EventScript_HallTrigger_12:
# 264 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_HallTrigger_Text_1
	goto PakLast_EventScript_HallTrigger_11


PakLast_EventScript_HallGuard::
# 276 "data/scripts/tycoon_pak_last.pory"
	lockall
# 277 "data/scripts/tycoon_pak_last.pory"
	faceplayer
# 278 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_HALL_1
	goto_if 0, PakLast_EventScript_HallGuard_2
# 278 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_HALL_2
	goto_if 0, PakLast_EventScript_HallGuard_2
# 280 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_LOUNGE
	goto_if 1, PakLast_EventScript_HallGuard_5
PakLast_EventScript_HallGuard_4:
# 283 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_HallGuard_Text_1
PakLast_EventScript_HallGuard_1:
# 285 "data/scripts/tycoon_pak_last.pory"
	releaseall
	end

PakLast_EventScript_HallGuard_2:
# 279 "data/scripts/tycoon_pak_last.pory"
	call PakLast_EventScript_HallBattle
	goto PakLast_EventScript_HallGuard_1

PakLast_EventScript_HallGuard_3:
# 281 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_HallGuard_Text_0
	goto PakLast_EventScript_HallGuard_1

PakLast_EventScript_HallGuard_5:
# 280 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_BEDROOM
	goto_if 1, PakLast_EventScript_HallGuard_3
	goto PakLast_EventScript_HallGuard_4


PakLast_EventScript_HallBattle:
# 291 "data/scripts/tycoon_pak_last.pory"
	special HasEnoughMonsForDoubleBattle
# 292 "data/scripts/tycoon_pak_last.pory"
	copyvar VAR_0x8005, VAR_RESULT
# 293 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_HallBattle_Text_0
# 294 "data/scripts/tycoon_pak_last.pory"
	compare VAR_0x8005, PLAYER_HAS_TWO_USABLE_MONS
	goto_if_eq PakLast_EventScript_HallBattle_5
PakLast_EventScript_HallBattle_3:
# 297 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_HALL_1
	goto_if 0, PakLast_EventScript_HallBattle_10
PakLast_EventScript_HallBattle_9:
# 300 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_HALL_2
	goto_if 0, PakLast_EventScript_HallBattle_12
PakLast_EventScript_HallBattle_1:
# 304 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_HallBattle_Text_1
	return

PakLast_EventScript_HallBattle_2:
# 295 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_two_trainers TRAINER_PAK_GUARD_HALL_1, PakLast_Text_Hall1Defeat, TRAINER_PAK_GUARD_HALL_2, PakLast_Text_Hall2Defeat
	goto PakLast_EventScript_HallBattle_1

PakLast_EventScript_HallBattle_4:
# 294 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_HALL_2
	goto_if 0, PakLast_EventScript_HallBattle_2
	goto PakLast_EventScript_HallBattle_3

PakLast_EventScript_HallBattle_5:
# 294 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_HALL_1
	goto_if 0, PakLast_EventScript_HallBattle_4
	goto PakLast_EventScript_HallBattle_3

PakLast_EventScript_HallBattle_10:
# 298 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_no_intro TRAINER_PAK_GUARD_HALL_1, PakLast_Text_Hall1Defeat
	goto PakLast_EventScript_HallBattle_9

PakLast_EventScript_HallBattle_12:
# 301 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_no_intro TRAINER_PAK_GUARD_HALL_2, PakLast_Text_Hall2Defeat
	goto PakLast_EventScript_HallBattle_1


PakLast_EventScript_PlaceLounge::
# 315 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_VILLA_KEYS, PakLast_EventScript_PlaceLounge_2
# 317 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_LOUNGE
	goto_if 0, PakLast_EventScript_PlaceLounge_3
PakLast_EventScript_PlaceLounge_1:
	return

PakLast_EventScript_PlaceLounge_2:
# 316 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_TEMP_2
	goto PakLast_EventScript_PlaceLounge_1

PakLast_EventScript_PlaceLounge_3:
# 318 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_TEMP_2
# 319 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_1, 1
	goto PakLast_EventScript_PlaceLounge_1


PakLast_EventScript_LoungeTrigger::
# 325 "data/scripts/tycoon_pak_last.pory"
	lockall
# 326 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_1, 0
# 327 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_LoungeTrigger_Text_0
# 328 "data/scripts/tycoon_pak_last.pory"
	closemessage
# 329 "data/scripts/tycoon_pak_last.pory"
	delay 30
# 330 "data/scripts/tycoon_pak_last.pory"
	playse SE_M_VITAL_THROW2
# 331 "data/scripts/tycoon_pak_last.pory"
	callnative Villa_UncoverGuard
# 332 "data/scripts/tycoon_pak_last.pory"
	addobject LOCALID_VILLA_LOUNGE_GUARD
# 333 "data/scripts/tycoon_pak_last.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 334 "data/scripts/tycoon_pak_last.pory"
	compare VAR_0x8005, 10
	goto_if_eq PakLast_EventScript_LoungeTrigger_2
# 337 "data/scripts/tycoon_pak_last.pory"
	compare VAR_0x8005, 7
	goto_if_eq PakLast_EventScript_LoungeTrigger_3
# 340 "data/scripts/tycoon_pak_last.pory"
	compare VAR_0x8004, 5
	goto_if_eq PakLast_EventScript_LoungeTrigger_4
# 344 "data/scripts/tycoon_pak_last.pory"
	turnobject LOCALID_VILLA_LOUNGE_GUARD, DIR_EAST
# 345 "data/scripts/tycoon_pak_last.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PakLast_Movement_FaceLeft
PakLast_EventScript_LoungeTrigger_1:
# 347 "data/scripts/tycoon_pak_last.pory"
	waitmovement 0
# 348 "data/scripts/tycoon_pak_last.pory"
	call PakLast_EventScript_LoungeBattle
# 349 "data/scripts/tycoon_pak_last.pory"
	releaseall
	end

PakLast_EventScript_LoungeTrigger_2:
# 335 "data/scripts/tycoon_pak_last.pory"
	turnobject LOCALID_VILLA_LOUNGE_GUARD, DIR_SOUTH
# 336 "data/scripts/tycoon_pak_last.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PakLast_Movement_FaceUp
	goto PakLast_EventScript_LoungeTrigger_1

PakLast_EventScript_LoungeTrigger_3:
# 338 "data/scripts/tycoon_pak_last.pory"
	turnobject LOCALID_VILLA_LOUNGE_GUARD, DIR_NORTH
# 339 "data/scripts/tycoon_pak_last.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PakLast_Movement_FaceDown
	goto PakLast_EventScript_LoungeTrigger_1

PakLast_EventScript_LoungeTrigger_4:
# 341 "data/scripts/tycoon_pak_last.pory"
	turnobject LOCALID_VILLA_LOUNGE_GUARD, DIR_WEST
# 342 "data/scripts/tycoon_pak_last.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PakLast_Movement_FaceRight
	goto PakLast_EventScript_LoungeTrigger_1


PakLast_EventScript_LoungeBattle:
# 354 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_LoungeBattle_Text_0
# 355 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_no_intro TRAINER_PAK_GUARD_LOUNGE, PakLast_Text_LoungeDefeat
# 356 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_LoungeBattle_Text_1
# 357 "data/scripts/tycoon_pak_last.pory"
	goto PakLast_EventScript_GotKey
	return


PakLast_EventScript_LoungeGuard::
# 361 "data/scripts/tycoon_pak_last.pory"
	lock
# 362 "data/scripts/tycoon_pak_last.pory"
	faceplayer
# 363 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_LOUNGE
	goto_if 0, PakLast_EventScript_LoungeGuard_2
# 366 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_LoungeGuard_Text_0
PakLast_EventScript_LoungeGuard_1:
# 368 "data/scripts/tycoon_pak_last.pory"
	release
	end

PakLast_EventScript_LoungeGuard_2:
# 364 "data/scripts/tycoon_pak_last.pory"
	call PakLast_EventScript_LoungeBattle
	goto PakLast_EventScript_LoungeGuard_1


PakLast_EventScript_GotKey:
# 373 "data/scripts/tycoon_pak_last.pory"
	playfanfare MUS_OBTAIN_ITEM
# 374 "data/scripts/tycoon_pak_last.pory"
	message PakLast_EventScript_GotKey_Text_0
# 375 "data/scripts/tycoon_pak_last.pory"
	waitmessage
# 376 "data/scripts/tycoon_pak_last.pory"
	waitfanfare
# 377 "data/scripts/tycoon_pak_last.pory"
	closemessage
	return


PakLast_EventScript_BedroomGuard::
# 386 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_single TRAINER_PAK_GUARD_BEDROOM, PakLast_Text_BedroomIntro, PakLast_Text_BedroomDefeat, PakLast_EventScript_BedroomDefeated
# 387 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_BedroomGuard_Text_0, MSGBOX_AUTOCLOSE
	return


PakLast_EventScript_BedroomDefeated:
# 391 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_BedroomDefeated_Text_0
# 392 "data/scripts/tycoon_pak_last.pory"
	call PakLast_EventScript_GotKey
# 393 "data/scripts/tycoon_pak_last.pory"
	release
	end


PakLast_EventScript_Pak::
# 403 "data/scripts/tycoon_pak_last.pory"
	lock
# 404 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_0
# 405 "data/scripts/tycoon_pak_last.pory"
	faceplayer
# 406 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_1
# 407 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_2
# 408 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_3, MSGBOX_YESNO
# 409 "data/scripts/tycoon_pak_last.pory"
	compare VAR_RESULT, NO
	goto_if_eq PakLast_EventScript_Pak_2
# 416 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_5
# 417 "data/scripts/tycoon_pak_last.pory"
	trainerbattle_no_intro TRAINER_PAK_LAST, PakLast_Text_PakDefeat
# 418 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_6
# 419 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_7
# 420 "data/scripts/tycoon_pak_last.pory"
	closemessage
# 421 "data/scripts/tycoon_pak_last.pory"
	playfanfare MUS_OBTAIN_ITEM
# 422 "data/scripts/tycoon_pak_last.pory"
	message PakLast_EventScript_Pak_Text_8
# 423 "data/scripts/tycoon_pak_last.pory"
	waitmessage
# 424 "data/scripts/tycoon_pak_last.pory"
	waitfanfare
# 425 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_VILLA_KEYS
# 426 "data/scripts/tycoon_pak_last.pory"
	setvar VAR_TEMP_1, 1
# 427 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_9
# 428 "data/scripts/tycoon_pak_last.pory"
	closemessage
# 429 "data/scripts/tycoon_pak_last.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 430 "data/scripts/tycoon_pak_last.pory"
	removeobject VAR_LAST_TALKED
# 431 "data/scripts/tycoon_pak_last.pory"
	playse SE_DOOR
# 432 "data/scripts/tycoon_pak_last.pory"
	waitse
# 433 "data/scripts/tycoon_pak_last.pory"
	delay 40
# 434 "data/scripts/tycoon_pak_last.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 435 "data/scripts/tycoon_pak_last.pory"
	release
	end

PakLast_EventScript_Pak_2:
# 410 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Pak_Text_4
# 411 "data/scripts/tycoon_pak_last.pory"
	closemessage
# 412 "data/scripts/tycoon_pak_last.pory"
	turnobject VAR_LAST_TALKED, DIR_NORTH
# 413 "data/scripts/tycoon_pak_last.pory"
	release
	end


PakLast_EventScript_Doorkeeper::
# 444 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_Doorkeeper_Text_0, MSGBOX_NPC
	return


PakLast_EventScript_BeachGuard::
# 448 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_BeachGuard_Text_0, MSGBOX_NPC
	return


PakLast_EventScript_CafeGuard::
# 452 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_CafeGuard_Text_0, MSGBOX_NPC
	return


PakLast_EventScript_DebugNextStep::
# 460 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_PAPERS, PakLast_EventScript_DebugNextStep_2
# 463 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_PARK, PakLast_EventScript_DebugNextStep_3
# 466 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_PAK_LAST_BILLS, PakLast_EventScript_DebugNextStep_4
# 469 "data/scripts/tycoon_pak_last.pory"
	checktrainerflag TRAINER_PAK_GUARD_BEDROOM
	goto_if 0, PakLast_EventScript_DebugNextStep_7
PakLast_EventScript_DebugNextStep_6:
# 480 "data/scripts/tycoon_pak_last.pory"
	clearflag FLAG_PAK_LAST_PAPERS
# 481 "data/scripts/tycoon_pak_last.pory"
	clearflag FLAG_PAK_LAST_PARK
# 482 "data/scripts/tycoon_pak_last.pory"
	clearflag FLAG_PAK_LAST_BILLS
# 483 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_GUARD_BRIDGE
# 484 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_GUARD_STEPS
# 485 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_GUARD_GARDEN
# 486 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_GUARD_POOL
# 487 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_GUARD_HALL_1
# 488 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_GUARD_HALL_2
# 489 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_GUARD_LOUNGE
# 490 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_GUARD_BEDROOM
# 491 "data/scripts/tycoon_pak_last.pory"
	cleartrainerflag TRAINER_PAK_LAST
# 492 "data/scripts/tycoon_pak_last.pory"
	goto_if_set FLAG_VILLA_KEYS, PakLast_EventScript_DebugNextStep_14
PakLast_EventScript_DebugNextStep_13:
# 495 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_DebugNextStep_Text_4
PakLast_EventScript_DebugNextStep_1:
# 497 "data/scripts/tycoon_pak_last.pory"
	release
	end

PakLast_EventScript_DebugNextStep_2:
# 461 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_PAK_LAST_PAPERS
# 462 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_DebugNextStep_Text_0
	goto PakLast_EventScript_DebugNextStep_1

PakLast_EventScript_DebugNextStep_3:
# 464 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_PAK_LAST_PARK
# 465 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_DebugNextStep_Text_1
	goto PakLast_EventScript_DebugNextStep_1

PakLast_EventScript_DebugNextStep_4:
# 467 "data/scripts/tycoon_pak_last.pory"
	setflag FLAG_PAK_LAST_BILLS
# 468 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_DebugNextStep_Text_2
	goto PakLast_EventScript_DebugNextStep_1

PakLast_EventScript_DebugNextStep_5:
# 470 "data/scripts/tycoon_pak_last.pory"
	settrainerflag TRAINER_PAK_GUARD_BRIDGE
# 471 "data/scripts/tycoon_pak_last.pory"
	settrainerflag TRAINER_PAK_GUARD_STEPS
# 472 "data/scripts/tycoon_pak_last.pory"
	settrainerflag TRAINER_PAK_GUARD_GARDEN
# 473 "data/scripts/tycoon_pak_last.pory"
	settrainerflag TRAINER_PAK_GUARD_POOL
# 474 "data/scripts/tycoon_pak_last.pory"
	settrainerflag TRAINER_PAK_GUARD_HALL_1
# 475 "data/scripts/tycoon_pak_last.pory"
	settrainerflag TRAINER_PAK_GUARD_HALL_2
# 476 "data/scripts/tycoon_pak_last.pory"
	settrainerflag TRAINER_PAK_GUARD_LOUNGE
# 477 "data/scripts/tycoon_pak_last.pory"
	settrainerflag TRAINER_PAK_GUARD_BEDROOM
# 478 "data/scripts/tycoon_pak_last.pory"
	msgbox PakLast_EventScript_DebugNextStep_Text_3
	goto PakLast_EventScript_DebugNextStep_1

PakLast_EventScript_DebugNextStep_7:
# 469 "data/scripts/tycoon_pak_last.pory"
	goto_if_unset FLAG_VILLA_KEYS, PakLast_EventScript_DebugNextStep_5
	goto PakLast_EventScript_DebugNextStep_6

PakLast_EventScript_DebugNextStep_14:
# 493 "data/scripts/tycoon_pak_last.pory"
	callnative Villa_DebugKeys
	goto PakLast_EventScript_DebugNextStep_13


PakLast_EventScript_Stern_Text_0:
# 48 "data/scripts/tycoon_pak_last.pory"
	.string "So the banker had a house by the sea,\n"
	.string "and never once looked at it. I've met\l"
	.string "sailors like that.\p"
	.string "It's yours now? Then put a chair out for\n"
	.string "me. I won't need the pool.$"

PakLast_EventScript_Stern_Text_1:
# 50 "data/scripts/tycoon_pak_last.pory"
	.string "In the villa at Battle Resort? A whole\n"
	.string "headland, and he's indoors counting.\p"
	.string "Go carefully. Nobody hires that many\n"
	.string "guards to look after an abacus.$"

PakLast_EventScript_Stern_Text_2:
# 52 "data/scripts/tycoon_pak_last.pory"
	.string "All those bills go to Battle Resort?\n"
	.string "It's a small place. Try the inn. An\l"
	.string "innkeeper knows about everybody's\l"
	.string "post.$"

PakLast_EventScript_Stern_Text_3:
# 54 "data/scripts/tycoon_pak_last.pory"
	.string "It's the Battle Park on Pokétopia you\n"
	.string "want. Find out who pays for it.$"

PakLast_EventScript_SternPapers_Text_0:
# 60 "data/scripts/tycoon_pak_last.pory"
	.string "{PLAYER}! They tell me that tower's\n"
	.string "dark, and the ground's humming again.\l"
	.string "I'm glad.\p"
	.string "Now, I've had a parcel. Faba left in a\n"
	.string "hurry, and Holon's head of research has\l"
	.string "been through the desks in that tower.\p"
	.string "Machines, glass, three years of wages.\n"
	.string "One person paid for all of it, and\l"
	.string "stamped every page. Look at the corner.$"

PakLast_EventScript_SternPapers_Text_1:
# 61 "data/scripts/tycoon_pak_last.pory"
	.string "It's that little abacus again. The\n"
	.string "banker.$"

PakLast_EventScript_SternPapers_Text_2:
# 62 "data/scripts/tycoon_pak_last.pory"
	.string "But here's the odd thing. Some of\n"
	.string "another lot of bills got in with these\l"
	.string "by mistake. They're for balloons, wooden\l"
	.string "hoops and eleven hundred sticks of\l"
	.string "candyfloss.\p"
	.string "I've sailed a long way, and I only know\n"
	.string "one place that gets through that much\l"
	.string "candyfloss. It's the Battle Park, on\l"
	.string "Pokétopia.$"

PakLast_EventScript_SternPapers_Text_3:
# 63 "data/scripts/tycoon_pak_last.pory"
	.string "Go and ask who pays for it all.$"

PakLast_EventScript_ParkGuide_Text_0:
# 73 "data/scripts/tycoon_pak_last.pory"
	.string "Who pays for all this? The Tycoon, I\n"
	.string "suppose!\p"
	.string "Go up the main street to the big plaza.\n"
	.string "Then look straight up.$"

PakLast_EventScript_ParkGuide_Text_1:
# 76 "data/scripts/tycoon_pak_last.pory"
	.string "Welcome to the Battle Park! There are\n"
	.string "six attractions, and every one of them\l"
	.string "is a battle.\p"
	.string "Go up the main street to the big plaza.\n"
	.string "You can see the Spire from anywhere, so\l"
	.string "nobody stays lost for long.$"

PakLast_EventScript_ParkRichBoy_Text_0:
# 81 "data/scripts/tycoon_pak_last.pory"
	.string "Papa says every bill in this park has\n"
	.string "been paid, right up to the end of next\l"
	.string "year. He says whoever did it must be\l"
	.string "mad. He sounded quite jealous.$"

PakLast_EventScript_ParkRichBoy_Text_1:
# 85 "data/scripts/tycoon_pak_last.pory"
	.string "I got it out of Papa! The person who\n"
	.string "paid for the park is a Tycoon!\p"
	.string "And there's only one of those here,\n"
	.string "isn't there? Right at the top of the\l"
	.string "Spire!$"

PakLast_EventScript_ParkRichBoy_Text_2:
# 88 "data/scripts/tycoon_pak_last.pory"
	.string "Papa says one person paid for all of\n"
	.string "this. The park, the Spire, the lot. He\l"
	.string "won't tell me who.$"

PakLast_EventScript_ParkExpert_Text_0:
# 93 "data/scripts/tycoon_pak_last.pory"
	.string "The Tycoon? At the top of the Spire,\n"
	.string "dear. A hundred floors up.\p"
	.string "I should ask at the desk first, if I were\n"
	.string "you. I always do, and it's saved me a\l"
	.string "great many stairs.$"

PakLast_EventScript_ParkExpert_Text_1:
# 96 "data/scripts/tycoon_pak_last.pory"
	.string "I come for the flowers. My grandson\n"
	.string "comes for the Spire. He comes back down\l"
	.string "much faster than he goes up.$"

PakLast_EventScript_SpireGuide_Text_0:
# 106 "data/scripts/tycoon_pak_last.pory"
	.string "You want to see the Spire Tycoon?\n"
	.string "About money?$"

PakLast_EventScript_SpireGuide_Text_1:
# 107 "data/scripts/tycoon_pak_last.pory"
	.string "Oh, that's a good one! The Spire Tycoon\n"
	.string "hasn't got any money. It's only a title.\l"
	.string "It comes with a nice view and a packed\l"
	.string "lunch.$"

PakLast_EventScript_SpireGuide_Text_2:
# 108 "data/scripts/tycoon_pak_last.pory"
	.string "No, somebody else pays for everything\n"
	.string "here. I don't know who. We put the bills\l"
	.string "in a sack on Mondays, and the sack goes\l"
	.string "to Battle Resort.\p"
	.string "That's the little island at the end of\n"
	.string "the boardwalk, from Corral City.$"

PakLast_EventScript_SpireGuide_Text_3:
# 109 "data/scripts/tycoon_pak_last.pory"
	.string "If you find out who it is, would you\n"
	.string "mention that we'd like a lift?$"

PakLast_EventScript_InnBusinessman_Text_0:
# 121 "data/scripts/tycoon_pak_last.pory"
	.string "My own letters have started coming!\n"
	.string "They're all from my bank. I think I liked\l"
	.string "it better before.$"

PakLast_EventScript_InnBusinessman_Text_1:
# 123 "data/scripts/tycoon_pak_last.pory"
	.string "It all goes up to the villa on the\n"
	.string "headland, over the little bridge. To\l"
	.string "somebody called Pak.\p"
	.string "I'd take it back myself, but there are\n"
	.string "guards all the way up.$"

PakLast_EventScript_InnBusinessman_Text_2:
# 125 "data/scripts/tycoon_pak_last.pory"
	.string "Excuse me, would you read something for\n"
	.string "me? It came this morning, and my\l"
	.string "glasses are in my other suit.$"

PakLast_EventScript_InnBusinessman_Text_3:
# 127 "data/scripts/tycoon_pak_last.pory"
	.string "“Battle Park. Balloons, ¥4,000. Hoops,\n"
	.string "¥600. One new Drifloon, ours has gone.”\p"
	.string "There's a tiny abacus stamped in the\n"
	.string "corner!$"

PakLast_EventScript_InnBusinessman_Text_4:
# 128 "data/scripts/tycoon_pak_last.pory"
	.string "Oh, for goodness' sake. That's the\n"
	.string "villa's again. Everything with that\l"
	.string "little stamp on it goes up to the\l"
	.string "headland, to somebody called Pak.\p"
	.string "I'd take it back myself, but there are\n"
	.string "guards all the way up.$"

PakLast_EventScript_InnBusinessman_Text_5:
# 131 "data/scripts/tycoon_pak_last.pory"
	.string "My letters keep going to the villa by\n"
	.string "mistake. And I keep getting theirs.\p"
	.string "All bills, and every one of them\n"
	.string "enormous.$"

PakLast_EventScript_Bridge_Text_0:
# 156 "data/scripts/tycoon_pak_last.pory"
	.string "That's me finished for the day. There\n"
	.string "are seven more of us, all the way up to\l"
	.string "the inside of the house.\p"
	.string "I probably shouldn't have told you\n"
	.string "that.$"

PakLast_EventScript_Bridge_Text_1:
# 167 "data/scripts/tycoon_pak_last.pory"
	.string "The owner isn't receiving visitors.\p"
	.string "You've brought a bill? He isn't receiving\n"
	.string "those either. Not from you. They've\l"
	.string "sent me a picture of you, and it's quite\l"
	.string "a good likeness.$"

PakLast_EventScript_Bridge_Text_2:
# 170 "data/scripts/tycoon_pak_last.pory"
	.string "All right, all right. Cross the bridge.\n"
	.string "I'll say I was looking at a boat.$"

PakLast_EventScript_Steps_Text_0:
# 177 "data/scripts/tycoon_pak_last.pory"
	.string "The front door's open. Don't slam it.\n"
	.string "He'll charge you for it.$"

PakLast_EventScript_Steps_Text_1:
# 181 "data/scripts/tycoon_pak_last.pory"
	.string "How did you get past the bridge?\p"
	.string "Never mind. The owner isn't receiving\n"
	.string "visitors, wet or dry.$"

PakLast_EventScript_Steps_Text_2:
# 188 "data/scripts/tycoon_pak_last.pory"
	.string "Nobody gets up these steps. It's in my\n"
	.string "contract, in capitals.\p"
	.string "If you want to see him, you'll have to\n"
	.string "see me first.$"

PakLast_EventScript_Steps_Text_3:
# 192 "data/scripts/tycoon_pak_last.pory"
	.string "He did say that if anybody ever got\n"
	.string "past me, I might as well let them in. I\l"
	.string "didn't think he meant it.\p"
	.string "Here. I'll tell them to unlock the front\n"
	.string "door.$"

PakLast_EventScript_Garden_Text_0:
# 199 "data/scripts/tycoon_pak_last.pory"
	.string "There are stepping stones. They're\n"
	.string "there for stepping on. That's all I ask.$"

PakLast_EventScript_Pool_Text_0:
# 207 "data/scripts/tycoon_pak_last.pory"
	.string "Three years I've worked here, and I'm\n"
	.string "the only one who's ever been in this\l"
	.string "pool.$"

PakLast_EventScript_Pool_Text_1:
# 211 "data/scripts/tycoon_pak_last.pory"
	.string "I'm off duty. I haven't seen you, and\n"
	.string "you haven't seen me with my feet in the\l"
	.string "pool.\p"
	.string "I'd only get up for a really good battle.\n"
	.string "Is it going to be a really good battle?$"

PakLast_EventScript_Pool_Text_2:
# 213 "data/scripts/tycoon_pak_last.pory"
	.string "Then you're in my sun.$"

PakLast_EventScript_Pool_Text_3:
# 217 "data/scripts/tycoon_pak_last.pory"
	.string "Go on, then. One. And then I'm off duty\n"
	.string "again.$"

PakLast_EventScript_Pool_Text_4:
# 219 "data/scripts/tycoon_pak_last.pory"
	.string "That was worth getting up for. I'm going\n"
	.string "to lie down for a week.$"

PakLast_EventScript_HallTrigger_Text_0:
# 258 "data/scripts/tycoon_pak_last.pory"
	.string "Both keys turn. The inner doors are\n"
	.string "open!$"

PakLast_EventScript_HallTrigger_Text_1:
# 264 "data/scripts/tycoon_pak_last.pory"
	.string "One key turns, but the inner doors have\n"
	.string "a second lock. There's another key\l"
	.string "somewhere in the house.$"

PakLast_EventScript_HallTrigger_Text_2:
# 266 "data/scripts/tycoon_pak_last.pory"
	.string "The inner doors have two locks, and you\n"
	.string "haven't got a key for either of them.$"

PakLast_EventScript_HallGuard_Text_0:
# 281 "data/scripts/tycoon_pak_last.pory"
	.string "You've got both of them? Then he's all\n"
	.string "yours. Wipe your feet.$"

PakLast_EventScript_HallGuard_Text_1:
# 283 "data/scripts/tycoon_pak_last.pory"
	.string "We haven't got the keys. He doesn't\n"
	.string "trust us with them. One's in the lounge,\l"
	.string "and the other's in the bedroom.$"

PakLast_EventScript_HallBattle_Text_0:
# 293 "data/scripts/tycoon_pak_last.pory"
	.string "Marcus: That's far enough. He's through\n"
	.string "here, and these doors have two locks.\p"
	.string "Nadia: And two guards.\p"
	.string "Marcus: I was getting to that.$"

PakLast_EventScript_HallBattle_Text_1:
# 304 "data/scripts/tycoon_pak_last.pory"
	.string "Nadia: You still can't get in. We haven't\n"
	.string "got the keys.\p"
	.string "Marcus: He doesn't trust us with them.\n"
	.string "One's in the lounge, and the other's in\l"
	.string "the bedroom.\p"
	.string "Nadia: Marcus!$"

PakLast_EventScript_LoungeTrigger_Text_0:
# 327 "data/scripts/tycoon_pak_last.pory"
	.string "The dust sheet sneezed.$"

PakLast_EventScript_LoungeBattle_Text_0:
# 354 "data/scripts/tycoon_pak_last.pory"
	.string "Two days I've been under that sheet!\n"
	.string "Two days, pretending to be a chair, and\l"
	.string "I sneeze the minute you walk in!$"

PakLast_EventScript_LoungeBattle_Text_1:
# 356 "data/scripts/tycoon_pak_last.pory"
	.string "Take the key. I'm going to go and stand\n"
	.string "by a window.$"

PakLast_EventScript_LoungeGuard_Text_0:
# 366 "data/scripts/tycoon_pak_last.pory"
	.string "It's very dusty under there. You'd think\n"
	.string "a dust sheet would keep it off.$"

PakLast_EventScript_GotKey_Text_0:
# 374 "data/scripts/tycoon_pak_last.pory"
	.string "{PLAYER} got one of the two keys to\n"
	.string "the inner doors!$"

PakLast_EventScript_BedroomGuard_Text_0:
# 387 "data/scripts/tycoon_pak_last.pory"
	.string "Have a lie-down, if you like. It's a very\n"
	.string "good bed. He's never slept in it, not\l"
	.string "once.$"

PakLast_EventScript_BedroomDefeated_Text_0:
# 391 "data/scripts/tycoon_pak_last.pory"
	.string "Here, take the key. And have a lie-down\n"
	.string "first, if you like. It's a very good bed.\l"
	.string "He's never slept in it, not once.$"

PakLast_EventScript_Pak_Text_0:
# 404 "data/scripts/tycoon_pak_last.pory"
	.string "Four hundred and five. Four hundred and\n"
	.string "six…$"

PakLast_EventScript_Pak_Text_1:
# 406 "data/scripts/tycoon_pak_last.pory"
	.string "You've made me lose count again. I heard\n"
	.string "you coming, one guard at a time. I count\l"
	.string "those as well. I can't seem to help it.\p"
	.string "So you've found out who pays the bills.$"

PakLast_EventScript_Pak_Text_2:
# 407 "data/scripts/tycoon_pak_last.pory"
	.string "People come to me with ideas, and I lend\n"
	.string "them the money. A hotelier wanted a\l"
	.string "casino. A scientist wanted a tower. A\l"
	.string "very nice young Champion wanted a park,\l"
	.string "and still thinks the money came from a\l"
	.string "charity.\p"
	.string "Two of those went rather badly. I never\n"
	.string "hurt anybody, you understand. I only\l"
	.string "paid for it.$"

PakLast_EventScript_Pak_Text_3:
# 408 "data/scripts/tycoon_pak_last.pory"
	.string "And then there's you. You've never\n"
	.string "asked me for anything, and you've cost\l"
	.string "me more than all of them.\p"
	.string "Shall we settle the account?$"

PakLast_EventScript_Pak_Text_4:
# 410 "data/scripts/tycoon_pak_last.pory"
	.string "Take as long as you like. I'll only\n"
	.string "charge you interest.$"

PakLast_EventScript_Pak_Text_5:
# 416 "data/scripts/tycoon_pak_last.pory"
	.string "Good. I do like a thing to be finished.$"

PakLast_EventScript_Pak_Text_6:
# 418 "data/scripts/tycoon_pak_last.pory"
	.string "Do you know, that park has never made\n"
	.string "any money? Not one coin. People go in,\l"
	.string "they enjoy themselves, and they go\l"
	.string "home. It's a terrible investment.\p"
	.string "It's the only thing I ever paid for that\n"
	.string "I was glad about. And I've never once\l"
	.string "been through the gate.$"

PakLast_EventScript_Pak_Text_7:
# 419 "data/scripts/tycoon_pak_last.pory"
	.string "I bought this house for the view. I've\n"
	.string "never sat by the pool. I never even\l"
	.string "took the sheets off.\p"
	.string "It ought to belong to somebody who'll\n"
	.string "have people round. Hold out your hand.$"

PakLast_EventScript_Pak_Text_8:
# 422 "data/scripts/tycoon_pak_last.pory"
	.string "{PLAYER} got the keys to Villa de\n"
	.string "Pula!$"

PakLast_EventScript_Pak_Text_9:
# 427 "data/scripts/tycoon_pak_last.pory"
	.string "Don't thank me. It's on loan, until I'm\n"
	.string "back with a better offer. And I will be\l"
	.string "back.\p"
	.string "Keep the park open. And somebody there\n"
	.string "wants a lift, I believe. Let them have\l"
	.string "it.$"

PakLast_EventScript_Doorkeeper_Text_0:
# 444 "data/scripts/tycoon_pak_last.pory"
	.string "I've got a new contract. It says the\n"
	.string "owner is receiving visitors. I've read it\l"
	.string "twice, to make sure.$"

PakLast_EventScript_BeachGuard_Text_0:
# 448 "data/scripts/tycoon_pak_last.pory"
	.string "Fresh air! Sunshine! Nothing on top of\n"
	.string "my head! I'm never going indoors again.$"

PakLast_EventScript_CafeGuard_Text_0:
# 452 "data/scripts/tycoon_pak_last.pory"
	.string "I work here now. I'm meant to turn\n"
	.string "people away when it's full.\p"
	.string "It hasn't been full yet. I'm ready,\n"
	.string "though.$"

PakLast_EventScript_DebugNextStep_Text_0:
# 462 "data/scripts/tycoon_pak_last.pory"
	.string "Pak's end: Stern has shown you the\n"
	.string "papers. Ask at the Battle Park.$"

PakLast_EventScript_DebugNextStep_Text_1:
# 465 "data/scripts/tycoon_pak_last.pory"
	.string "Pak's end: the Spire's guide has sent\n"
	.string "you to Battle Resort. Try the inn.$"

PakLast_EventScript_DebugNextStep_Text_2:
# 468 "data/scripts/tycoon_pak_last.pory"
	.string "Pak's end: the guards will battle you.$"

PakLast_EventScript_DebugNextStep_Text_3:
# 478 "data/scripts/tycoon_pak_last.pory"
	.string "Pak's end: every guard's beaten. Pak's\n"
	.string "in the trophy room.$"

PakLast_EventScript_DebugNextStep_Text_4:
# 495 "data/scripts/tycoon_pak_last.pory"
	.string "Pak's end: back to the start. Any villa\n"
	.string "keys have been taken away, with the\l"
	.string "furniture in it.$"

PakLast_Text_NoVisitors::
# 224 "data/scripts/tycoon_pak_last.pory"
	.string "The owner isn't receiving visitors.$"

PakLast_Text_BridgeDefeat::
# 225 "data/scripts/tycoon_pak_last.pory"
	.string "The picture doesn't do you justice!$"

PakLast_Text_StepsDefeat::
# 226 "data/scripts/tycoon_pak_last.pory"
	.string "There's nothing in my contract about\n"
	.string "this.$"

PakLast_Text_GardenIntro::
# 227 "data/scripts/tycoon_pak_last.pory"
	.string "Stop! You're on the gravel! Do you know\n"
	.string "how long it takes to rake that?$"

PakLast_Text_GardenDefeat::
# 228 "data/scripts/tycoon_pak_last.pory"
	.string "Now look at it.$"

PakLast_Text_PoolDefeat::
# 229 "data/scripts/tycoon_pak_last.pory"
	.string "Oh, that was a good one!$"

PakLast_Text_Hall1Defeat::
# 308 "data/scripts/tycoon_pak_last.pory"
	.string "Marcus: That's one of us.$"

PakLast_Text_Hall2Defeat::
# 309 "data/scripts/tycoon_pak_last.pory"
	.string "Nadia: And that's the other one.$"

PakLast_Text_LoungeDefeat::
# 381 "data/scripts/tycoon_pak_last.pory"
	.string "And now my legs have gone to sleep.$"

PakLast_Text_BedroomIntro::
# 397 "data/scripts/tycoon_pak_last.pory"
	.string "Ssh! I'm guarding the bed.\p"
	.string "I do my best guarding lying down. For\n"
	.string "you, I suppose I'll have to stand up.$"

PakLast_Text_BedroomDefeat::
# 398 "data/scripts/tycoon_pak_last.pory"
	.string "I'll feel that in the morning.$"

PakLast_Text_PakDefeat::
# 439 "data/scripts/tycoon_pak_last.pory"
	.string "The account is closed.$"
